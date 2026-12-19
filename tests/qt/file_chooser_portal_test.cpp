// Tests of FileChooserPortal: the pure parts of the protocol, then the whole exchange against a
// mock of the portal on a private D-Bus daemon (the session bus of the user is never touched).
#include "file_chooser_portal.hpp"
#include "portal_wire.hpp"

#include <gtest/gtest.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QElapsedTimer>
#include <QtCore/QProcess>
#include <QtCore/QStandardPaths>
#include <QtCore/QTemporaryDir>
#include <QtCore/QThread>
#include <QtDBus/QDBusConnection>
#include <QtDBus/QDBusMessage>
#include <QtDBus/QDBusObjectPath>
#include <QtDBus/QDBusVirtualObject>
#include <functional>
#include <memory>

using solid::qt::FileChooserPortal;
using solid::qt::PortalCondition;
using solid::qt::PortalFilter;
using solid::qt::PortalResponse;

namespace {

PortalFilter globFilter(const QString& name, const QStringList& patterns) {
    PortalFilter filter;
    filter.name = name;
    for (const QString& pattern : patterns) {
        filter.conditions.append({PortalCondition::kGlob, pattern});
    }
    return filter;
}

QVariantMap filterObject(const QString& name, const QStringList& patterns) {
    return {{QStringLiteral("name"), name}, {QStringLiteral("patterns"), patterns}};
}

} // namespace

// -- pure parts ------------------------------------------------------------------------------

TEST(PortalWire, FiltersMarshalAsTheSignatureOfTheProtocol) {
    solid::qt::registerPortalMetaTypes();
    const QList<PortalFilter> filters{
        globFilter(QStringLiteral("Models"), {QStringLiteral("*.glb")}),
        globFilter(QStringLiteral("All"), {QStringLiteral("*")})};
    QDBusArgument argument;
    argument << filters;
    EXPECT_EQ(argument.currentSignature(), QStringLiteral("a(sa(us))"));

    QDBusArgument single;
    single << filters.first();
    EXPECT_EQ(single.currentSignature(), QStringLiteral("(sa(us))"));
}

TEST(PortalWire, FiltersComeFromQmlObjects) {
    const QVariantList input{
        filterObject(QStringLiteral("Models"),
                     {QStringLiteral("*.[gG][lL][bB]"), QStringLiteral("*.obj")}),
        filterObject(QString(), {QStringLiteral("*")}), // no name: dropped
        filterObject(QStringLiteral("Empty"), {}),      // no pattern: dropped
        QVariant(QStringLiteral("not an object")),      // dropped
        filterObject(QStringLiteral("All"), {QStringLiteral("*")})};
    const QList<PortalFilter> filters = solid::qt::portalFiltersFromVariant(input);
    ASSERT_EQ(filters.size(), 2);
    EXPECT_EQ(filters.at(0), globFilter(QStringLiteral("Models"), {QStringLiteral("*.[gG][lL][bB]"),
                                                                   QStringLiteral("*.obj")}));
    EXPECT_EQ(filters.at(1), globFilter(QStringLiteral("All"), {QStringLiteral("*")}));
}

TEST(PortalWire, RequestPathFollowsTheSpecification) {
    EXPECT_EQ(solid::qt::portalRequestPath(QStringLiteral(":1.42"), QStringLiteral("solidab")),
              QStringLiteral("/org/freedesktop/portal/desktop/request/1_42/solidab"));
}

TEST(PortalWire, ParentIdentifiers) {
    EXPECT_EQ(solid::qt::x11ParentIdentifier(0x3a00007), QStringLiteral("x11:3a00007"));
    EXPECT_EQ(solid::qt::waylandParentIdentifier(QStringLiteral("abc")),
              QStringLiteral("wayland:abc"));
    EXPECT_TRUE(solid::qt::waylandParentIdentifier(QString()).isEmpty());
}

TEST(PortalWire, FolderIsAPathWithTheTerminatingNul) {
    EXPECT_EQ(solid::qt::portalFolderBytes(QUrl::fromLocalFile(QStringLiteral("/tmp/models"))),
              QByteArray("/tmp/models\0", 12));
    EXPECT_TRUE(
        solid::qt::portalFolderBytes(QUrl(QStringLiteral("https://example.org/a"))).isEmpty());
    EXPECT_TRUE(solid::qt::portalFolderBytes(QUrl()).isEmpty());
}

TEST(PortalWire, ResponseCodes) {
    const QVariantMap chosen{
        {QStringLiteral("uris"), QStringList{QStringLiteral("file:///tmp/a%20b.glb")}}};
    const PortalResponse accepted = solid::qt::parsePortalResponse(0, chosen);
    EXPECT_EQ(accepted.outcome, PortalResponse::Outcome::Accepted);
    EXPECT_EQ(accepted.url.toLocalFile(), QStringLiteral("/tmp/a b.glb"));

    EXPECT_EQ(solid::qt::parsePortalResponse(1, chosen).outcome,
              PortalResponse::Outcome::Cancelled);
    EXPECT_EQ(solid::qt::parsePortalResponse(2, chosen).outcome,
              PortalResponse::Outcome::Cancelled);
    EXPECT_EQ(solid::qt::parsePortalResponse(0, {}).outcome, PortalResponse::Outcome::Cancelled);
}

// -- the exchange, against a mock of the portal -----------------------------------------------

namespace {

/// What the mock saw, and what it answers.
struct MockPortal final : QDBusVirtualObject {
    QString parent;
    QString title;
    QVariantMap options;
    QList<PortalFilter> filters;
    PortalFilter currentFilter;
    int requests = 0;
    int closes = 0;
    bool answer = true;       ///< Send Response after the reply.
    bool olderPortal = false; ///< Reply with a path other than the expected one.
    QString lastPath;         ///< Where the last request publishes its Response.
    QString closedPath;       ///< The request that was closed.
    QDBusConnection lastConnection{QStringLiteral("unset")};
    uint responseCode = 0;
    QStringList uris;

    [[nodiscard]] QString introspect(const QString& /*path*/) const override {
        return {};
    }

    bool handleMessage(const QDBusMessage& message, const QDBusConnection& connection) override {
        if (message.member() == QStringLiteral("Close")) {
            ++closes;
            closedPath = message.path();
            connection.send(message.createReply());
            return true;
        }
        if (message.member() != QStringLiteral("OpenFile")) {
            return false;
        }
        ++requests;
        const QVariantList arguments = message.arguments();
        parent = arguments.at(0).toString();
        title = arguments.at(1).toString();
        options = qdbus_cast<QVariantMap>(arguments.at(2));
        filters = qdbus_cast<QList<PortalFilter>>(options.value(QStringLiteral("filters")));
        currentFilter = qdbus_cast<PortalFilter>(options.value(QStringLiteral("current_filter")));

        QString path = solid::qt::portalRequestPath(
            message.service(), options.value(QStringLiteral("handle_token")).toString());
        if (olderPortal) {
            path += QStringLiteral("_other");
        }
        lastPath = path;
        lastConnection = connection;
        connection.send(message.createReply(QVariant::fromValue(QDBusObjectPath(path))));
        if (answer) {
            sendResponse();
        }
        return true;
    }

    /// Publishes the answer of the last request, wherever the dialog stands.
    void sendResponse() const {
        QDBusMessage response = QDBusMessage::createSignal(
            lastPath, QStringLiteral("org.freedesktop.portal.Request"), QStringLiteral("Response"));
        response << responseCode << QVariantMap{{QStringLiteral("uris"), uris}};
        lastConnection.send(response);
    }
};

bool spinUntil(const std::function<bool()>& done, int timeoutMs = 5000) {
    QElapsedTimer timer;
    timer.start();
    while (!done() && timer.elapsed() < timeoutMs) {
        QCoreApplication::processEvents();
        QThread::msleep(2);
    }
    return done();
}

} // namespace

class PortalExchange : public ::testing::Test {
protected:
    static void SetUpTestSuite() {
        solid::qt::registerPortalMetaTypes();
        const QString daemonPath = QStandardPaths::findExecutable(QStringLiteral("dbus-daemon"));
        ASSERT_FALSE(daemonPath.isEmpty()) << "dbus-daemon is needed (package dbus)";
        directory_ = std::make_unique<QTemporaryDir>();
        ASSERT_TRUE(directory_->isValid());
        // No service directory: a name nobody owns is not activated by a real portal.
        const QString config = directory_->filePath(QStringLiteral("bus.conf"));
        QFile file(config);
        ASSERT_TRUE(file.open(QIODevice::WriteOnly));
        file.write("<busconfig><type>session</type><listen>unix:tmpdir=");
        file.write(directory_->path().toUtf8());
        file.write("</listen><auth>EXTERNAL</auth><policy context=\"default\">"
                   "<allow send_destination=\"*\" eavesdrop=\"true\"/><allow eavesdrop=\"true\"/>"
                   "<allow own=\"*\"/></policy></busconfig>");
        file.close();

        daemon_ = std::make_unique<QProcess>();
        daemon_->start(daemonPath,
                       {QStringLiteral("--config-file=") + config, QStringLiteral("--nofork"),
                        QStringLiteral("--print-address=1")});
        ASSERT_TRUE(daemon_->waitForStarted(5000));
        ASSERT_TRUE(daemon_->waitForReadyRead(5000));
        address_ = QString::fromUtf8(daemon_->readLine()).trimmed();
        ASSERT_FALSE(address_.isEmpty());
    }

    static void TearDownTestSuite() {
        if (daemon_) {
            daemon_->terminate();
            daemon_->waitForFinished(5000);
            daemon_.reset();
        }
        directory_.reset();
    }

    void SetUp() override {
        // Connections are named after the test: each test starts from nothing.
        const QString suffix =
            QString::fromLatin1(::testing::UnitTest::GetInstance()->current_test_info()->name());
        client_ = QDBusConnection::connectToBus(address_, QStringLiteral("client-") + suffix);
        mockBus_ = QDBusConnection::connectToBus(address_, QStringLiteral("mock-") + suffix);
        ASSERT_TRUE(client_.isConnected());
        ASSERT_TRUE(mockBus_.isConnected());
        portal_.setBus(client_);
        portal_.setTitle(QStringLiteral("Open 3D Model"));
        portal_.setFilters(
            {filterObject(QStringLiteral("3D Models"), {QStringLiteral("*.[gG][lL][bB]")}),
             filterObject(QStringLiteral("All Files"), {QStringLiteral("*")})});
        QObject::connect(&portal_, &FileChooserPortal::accepted, &portal_, [this](const QUrl& url) {
            accepted_ = url;
            ++answers_;
        });
        QObject::connect(&portal_, &FileChooserPortal::rejected, &portal_, [this] {
            ++rejected_;
            ++answers_;
        });
        QObject::connect(&portal_, &FileChooserPortal::unavailable, &portal_, [this] {
            ++unavailable_;
            ++answers_;
        });
    }

    void TearDown() override {
        portal_.cancel();
        mockBus_.unregisterObject(QStringLiteral("/org/freedesktop/portal/desktop"));
        mockBus_.unregisterService(QStringLiteral("org.freedesktop.portal.Desktop"));
        QDBusConnection::disconnectFromBus(client_.name());
        QDBusConnection::disconnectFromBus(mockBus_.name());
    }

    void startMock() {
        ASSERT_TRUE(mockBus_.registerVirtualObject(
            QStringLiteral("/org/freedesktop/portal/desktop"), &mock_, QDBusConnection::SubPath));
        ASSERT_TRUE(mockBus_.registerService(QStringLiteral("org.freedesktop.portal.Desktop")));
    }

    inline static std::unique_ptr<QProcess> daemon_;
    inline static std::unique_ptr<QTemporaryDir> directory_;
    inline static QString address_;

    // NOLINTBEGIN(cppcoreguidelines-non-private-member-variables-in-classes): GoogleTest fixture
    QDBusConnection client_{QStringLiteral("unset")};
    QDBusConnection mockBus_{QStringLiteral("unset")};
    MockPortal mock_;
    FileChooserPortal portal_;
    QUrl accepted_;
    int answers_ = 0;
    int rejected_ = 0;
    int unavailable_ = 0;
    // NOLINTEND(cppcoreguidelines-non-private-member-variables-in-classes)
};

TEST_F(PortalExchange, AcceptedFileIsReported) {
    startMock();
    mock_.uris = {QStringLiteral("file:///tmp/models/chair.GLB")};
    portal_.setCurrentFolder(QUrl::fromLocalFile(QStringLiteral("/tmp/models")));

    portal_.open(nullptr);
    EXPECT_TRUE(portal_.busy());
    EXPECT_EQ(answers_, 0) << "the answer never comes before open() returns";
    ASSERT_TRUE(spinUntil([this] { return answers_ > 0; }));

    EXPECT_EQ(answers_, 1);
    EXPECT_EQ(accepted_, QUrl(QStringLiteral("file:///tmp/models/chair.GLB")));
    EXPECT_FALSE(portal_.busy());
    EXPECT_EQ(mock_.title, QStringLiteral("Open 3D Model"));
    EXPECT_TRUE(mock_.parent.isEmpty()) << "no window: no parent";
    EXPECT_EQ(mock_.options.value(QStringLiteral("modal")).toBool(), true);
    EXPECT_EQ(mock_.options.value(QStringLiteral("multiple")).toBool(), false);
    EXPECT_EQ(mock_.options.value(QStringLiteral("current_folder")).toByteArray(),
              QByteArray("/tmp/models\0", 12));
}

TEST_F(PortalExchange, DefaultFilterIsExactlyTheFirstOne) {
    startMock();
    mock_.uris = {QStringLiteral("file:///tmp/a.glb")};
    portal_.open(nullptr);
    ASSERT_TRUE(spinUntil([this] { return answers_ > 0; }));

    ASSERT_EQ(mock_.filters.size(), 2);
    EXPECT_EQ(mock_.filters.at(0).name, QStringLiteral("3D Models"));
    EXPECT_EQ(mock_.filters.at(0).conditions.first().pattern, QStringLiteral("*.[gG][lL][bB]"));
    EXPECT_EQ(mock_.filters.at(1).name, QStringLiteral("All Files"));
    // Nautilus compares whole values, xdg-desktop-portal-gtk compares names.
    EXPECT_EQ(mock_.currentFilter, mock_.filters.first());
}

TEST_F(PortalExchange, DismissedDialogIsReported) {
    startMock();
    mock_.responseCode = 1;
    mock_.uris = {QStringLiteral("file:///tmp/ignored.glb")}; // a dismissed dialog gives no file
    portal_.open(nullptr);
    ASSERT_TRUE(spinUntil([this] { return answers_ > 0; }));
    EXPECT_EQ(rejected_, 1);
    EXPECT_FALSE(accepted_.isValid());
    EXPECT_FALSE(portal_.busy());
}

TEST_F(PortalExchange, OlderPortalWithAnotherRequestPathIsFollowed) {
    startMock();
    mock_.olderPortal = true;
    mock_.answer = false; // like a real dialog, the answer comes once the user acted
    mock_.uris = {QStringLiteral("file:///tmp/a.glb")};
    portal_.open(nullptr);
    ASSERT_TRUE(spinUntil([this] { return mock_.requests > 0; }));
    spinUntil([] { return false; }, 300); // the client moves its subscription to the reply's path
    mock_.sendResponse();
    ASSERT_TRUE(spinUntil([this] { return answers_ > 0; }));
    // The answer went out on the path of the reply, not on the first guess.
    EXPECT_EQ(accepted_, QUrl(QStringLiteral("file:///tmp/a.glb")));
}

TEST_F(PortalExchange, PortalGoingAwayWhileTheDialogIsOpenIsReported) {
    startMock();
    mock_.answer = false;
    portal_.open(nullptr);
    ASSERT_TRUE(spinUntil([this] { return mock_.requests > 0; }));
    ASSERT_TRUE(mockBus_.unregisterService(QStringLiteral("org.freedesktop.portal.Desktop")));
    ASSERT_TRUE(spinUntil([this] { return answers_ > 0; }));
    EXPECT_EQ(unavailable_, 1);
    EXPECT_FALSE(portal_.busy()) << "the window must not stay blocked";
}

TEST_F(PortalExchange, MissingPortalIsReported) {
    // Nobody owns org.freedesktop.portal.Desktop on this bus.
    portal_.open(nullptr);
    ASSERT_TRUE(spinUntil([this] { return answers_ > 0; }));
    EXPECT_EQ(unavailable_, 1);
    EXPECT_FALSE(portal_.busy());
}

TEST_F(PortalExchange, SecondOpenWhileBusyIsIgnored) {
    startMock();
    mock_.answer = false; // the dialog stays open
    portal_.open(nullptr);
    portal_.open(nullptr);
    ASSERT_TRUE(spinUntil([this] { return mock_.requests > 0; }));
    spinUntil([] { return false; }, 100);
    EXPECT_EQ(mock_.requests, 1);
    EXPECT_TRUE(portal_.busy());
}

TEST_F(PortalExchange, CancelClosesTheRequestAndStaysSilent) {
    startMock();
    mock_.answer = false;
    portal_.open(nullptr);
    ASSERT_TRUE(spinUntil([this] { return mock_.requests > 0; }));

    portal_.cancel();
    EXPECT_FALSE(portal_.busy());
    ASSERT_TRUE(spinUntil([this] { return mock_.closes > 0; }));
    EXPECT_EQ(mock_.closedPath, mock_.lastPath) << "Close goes to the request in flight";

    // The portal may still answer: nobody is listening any more.
    mock_.uris = {QStringLiteral("file:///tmp/late.glb")};
    mock_.sendResponse();
    spinUntil([] { return false; }, 200);
    EXPECT_EQ(answers_, 0);
}
