// nanobind binding of libsolid: the extension module libsolid._core.
//
// Layout. All code lives in namespace solid. Functions are static. Types cannot be, so every
// binding-only type is named Py* and no libsolid type is: the module and libsolid.so share one
// process, and a same-named type with another definition would be a silent ODR violation. Two
// things stay outside the namespace because the toolchain requires it: the NB_MODULE entry
// point, which only calls initializeModule(), and the nanobind type_caster of OptionValue.
//
// GIL and locks. A thread never waits for a lock while holding the GIL if the lock holder may
// need the GIL. A call that waits, runs long or reaches f3d releases the GIL first and takes
// the lock afterwards: the gil_scoped_release is declared before the lock, so it is destroyed
// after it. The binding locks, PyEngineState::mutex and PyViewer::gl, are always acquired with
// the GIL released and held only by code that does not touch Python, except that a notifier
// may be called by an attach, with gl held: gl is recursive, so that it may call close(), and
// a second call has by then dropped the GIL while it waits for gl. solid::Viewer calls the
// notifier with none of its own locks held (see viewer.hpp). Viewer.wait_until_idle() and
// Viewer.snapshot() wait for the render thread of libsolid, which may itself be waiting for the
// GIL in a notifier, so they release it, as Runtime.join_render_threads() does. No Python
// callable is ever called under a libsolid lock, which is why ModelNavigator offers no Python
// filter: it would run under the navigator mutex, and a callback may release the GIL while
// holding it.
//
// f3d is never entered with the GIL held, except for the directory listing of ModelNavigator,
// which loads the formats first, with the GIL released. Calls that cannot reach f3d keep the
// GIL: the Viewer queues and queries, which only take short Viewer mutexes, and
// Runtime.is_initialized.
//
// Engine ownership. solid::Engine is not thread-safe and is confined to the thread owning its
// OpenGL context. A Python Engine holds a shared PyEngineState, which owns the C++ engine
// behind a mutex. Engine.camera and Engine.settings return proxies sharing that state, so that
// they raise libsolid.Error, instead of dereferencing a dead engine, once the engine is closed
// or handed to a Viewer. The mutex protects against use after close(), not against use from
// another thread.
//
// Notifier. The Viewer notifier is called from arbitrary threads, the render threads of
// libsolid in particular. The C++ side only holds a shared PyNotifierSlot, whose callable is
// read and written with the GIL held; its `closing` flag lets a closed or collected viewer be
// left alone without taking the GIL at all. The Python callable is
// owned by the PyViewer and exposed to the garbage collector through tp_traverse and tp_clear,
// so that a Viewer -> callable -> Viewer cycle can be collected. At interpreter shutdown the
// render threads are joined by atexit (see libsolid/__init__.py); a notification that comes
// later is dropped, nanobind refusing to enter Python.
//
// Error translation. The exception classes live in libsolid/_errors.py and are resolved when
// the module is imported. A Result<T> failure is thrown as PyLoadException and becomes
// libsolid.LoadError (with .kind). ContextError and OptionError map to their Python classes,
// std::bad_alloc to MemoryError, and every other exception to libsolid.Error, so that nothing
// leaves the module as a bare RuntimeError. The translator never throws: a failure inside it
// ends as a libsolid.Error with a fixed message.
//
// Strings. File names are bytes on POSIX and not always UTF-8. Every std::string that may hold
// one (messages, reprs, paths in events) becomes a Python str through decodeText(), which
// decodes like os.fsdecode: undecodable bytes become lone surrogates, so that os.fsencode
// recovers the name, instead of raising UnicodeDecodeError. Paths use the nanobind path
// caster, which does the same.

#include "solid/engine.hpp"
#include "solid/model_navigator.hpp"
#include "solid/runtime.hpp"
#include "solid/viewer.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <exception>
#include <filesystem>
#include <format>
#include <functional>
#include <limits>
#include <memory>
#include <mutex>
#include <nanobind/nanobind.h>
#include <nanobind/ndarray.h>
#include <nanobind/stl/array.h>
#include <nanobind/stl/filesystem.h>
#include <nanobind/stl/map.h>
#include <nanobind/stl/optional.h>
#include <nanobind/stl/string.h>
#include <nanobind/stl/string_view.h>
#include <nanobind/stl/variant.h>
#include <nanobind/stl/vector.h>
#include <new>
#include <optional>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>
#include <variant>
#include <vector>

namespace solid {

namespace nb = nanobind;
using nb::literals::operator""_a;

// --- Text ---

/// A new reference to a str made of @p bytes, decoded like os.fsdecode. Bytes that the file
/// system encoding cannot hold are replaced: it never raises UnicodeDecodeError. Null only if
/// no memory is left (MemoryError is set).
static PyObject* decodeText(std::string_view bytes) noexcept {
    const auto size = static_cast<Py_ssize_t>(bytes.size());
    // NOLINTNEXTLINE(bugprone-suspicious-stringview-data-usage): the size is passed explicitly.
    PyObject* text = PyUnicode_DecodeFSDefaultAndSize(bytes.data(), size);
    if (text == nullptr) {
        PyErr_Clear();
        // NOLINTNEXTLINE(bugprone-suspicious-stringview-data-usage): the size is passed explicitly.
        text = PyUnicode_DecodeUTF8(bytes.data(), size, "replace");
    }
    return text;
}

/// The bytes of the str @p object: UTF-8 if it has a UTF-8 form, else the file system encoding,
/// which turns the lone surrogates of decodeText() back into the original bytes (os.fsencode).
/// @return false, with no Python error set, if @p object has neither form.
static bool encodeText(PyObject* object, std::string& bytes) noexcept {
    Py_ssize_t size = 0;
    if (const char* text = PyUnicode_AsUTF8AndSize(object, &size); text != nullptr) {
        bytes.assign(text, static_cast<std::size_t>(size));
        return true;
    }
    PyErr_Clear();
    PyObject* encoded = PyUnicode_EncodeFSDefault(object);
    if (encoded == nullptr) {
        PyErr_Clear();
        return false;
    }
    bytes.assign(PyBytes_AsString(encoded), static_cast<std::size_t>(PyBytes_Size(encoded)));
    Py_DECREF(encoded);
    return true;
}

// --- OptionValue <-> Python ---

// The conversion is explicit and deterministic: bool is tested before int (it is a subclass of
// int in Python), floats never become ints, ints that do not fit an int become floats, and a
// list is a list[int] only if every element is an int. None of these functions raises: a value
// that cannot be converted is reported as a failure and nanobind raises the TypeError.

/// A Python integer as an int, or nothing if it does not fit (the Python error is cleared).
static std::optional<int> asInt(PyObject* object) noexcept {
    int overflow = 0;
    const long number = PyLong_AsLongAndOverflow(object, &overflow);
    if (number == -1 && PyErr_Occurred() != nullptr) {
        PyErr_Clear();
        return std::nullopt;
    }
    if (overflow != 0 || number < std::numeric_limits<int>::min() ||
        number > std::numeric_limits<int>::max()) {
        return std::nullopt;
    }
    return static_cast<int>(number);
}

/// A list or tuple of numbers: a list[int] if every element is an int that fits, else a
/// list[float]. @p value is only assigned on success.
static bool optionFromSequence(PyObject* sequence, OptionValue& value) noexcept {
    const Py_ssize_t size = PySequence_Size(sequence);
    if (size < 0) {
        PyErr_Clear();
        return false;
    }
    std::vector<double> numbers;
    std::vector<int> integers;
    bool allIntegers = true;
    numbers.reserve(static_cast<std::size_t>(size));
    for (Py_ssize_t index = 0; index < size; ++index) {
        PyObject* item = PySequence_GetItem(sequence, index);
        if (item == nullptr) {
            PyErr_Clear();
            return false;
        }
        const bool isBool = PyBool_Check(item) != 0;
        const bool isInt = !isBool && PyLong_Check(item) != 0;
        const bool isFloat = PyFloat_Check(item) != 0;
        bool accepted = false;
        if (isInt) {
            const auto integer = asInt(item);
            allIntegers = allIntegers && integer.has_value();
            if (integer) {
                integers.push_back(*integer);
            }
            const double number = PyLong_AsDouble(item);
            if (number == -1.0 && PyErr_Occurred() != nullptr) {
                PyErr_Clear();
            } else {
                numbers.push_back(number);
                accepted = true;
            }
        } else if (isFloat) {
            allIntegers = false;
            numbers.push_back(PyFloat_AsDouble(item));
            accepted = true;
        }
        Py_DECREF(item);
        if (!accepted) {
            return false;
        }
    }
    if (allIntegers && !integers.empty()) {
        value = std::move(integers);
    } else {
        value = std::move(numbers);
    }
    return true;
}

/// Converts @p object to an OptionValue. @return false, with no Python error set, if there is
/// no conversion; @p value is then unspecified.
static bool optionFromPython(PyObject* object, OptionValue& value) noexcept {
    if (PyBool_Check(object) != 0) {
        value = (object == Py_True);
        return true;
    }
    if (PyLong_Check(object) != 0 || (PyIndex_Check(object) != 0 && PyFloat_Check(object) == 0)) {
        if (const auto integer = asInt(object)) {
            value = *integer;
            return true;
        }
        const double number = PyLong_AsDouble(object);
        if (number == -1.0 && PyErr_Occurred() != nullptr) {
            PyErr_Clear();
            return false;
        }
        value = number;
        return true;
    }
    if (PyFloat_Check(object) != 0) {
        value = PyFloat_AsDouble(object);
        return true;
    }
    if (PyUnicode_Check(object) != 0) {
        std::string text;
        if (!encodeText(object, text)) {
            return false;
        }
        value = std::move(text);
        return true;
    }
    if (PyList_Check(object) != 0 || PyTuple_Check(object) != 0) {
        return optionFromSequence(object, value);
    }
    return false;
}

/// A new Python list holding @p items converted by @p make, or null with a Python error set.
template <typename Vector, typename Make>
static PyObject* makeList(const Vector& items, Make make) {
    PyObject* result = PyList_New(static_cast<Py_ssize_t>(items.size()));
    if (result == nullptr) {
        return nullptr;
    }
    Py_ssize_t index = 0;
    for (const auto& item : items) {
        PyObject* element = make(item);
        if (element == nullptr) {
            Py_DECREF(result);
            return nullptr;
        }
        PyList_SetItem(result, index++, element); // steals the reference
    }
    return result;
}

/// A new reference to the Python object for @p option, or null with a Python error set.
// NOLINTNEXTLINE(bugprone-exception-escape): std::visit cannot throw, never valueless.
static PyObject* optionToPython(const OptionValue& option) noexcept {
    struct Visitor {
        PyObject* operator()(bool flag) const {
            return PyBool_FromLong(flag ? 1 : 0);
        }
        PyObject* operator()(int number) const {
            return PyLong_FromLong(number);
        }
        PyObject* operator()(double number) const {
            return PyFloat_FromDouble(number);
        }
        PyObject* operator()(const std::string& text) const {
            return decodeText(text);
        }
        PyObject* operator()(const std::vector<double>& numbers) const {
            return makeList(numbers, [](double number) { return PyFloat_FromDouble(number); });
        }
        PyObject* operator()(const std::vector<int>& numbers) const {
            return makeList(numbers, [](int number) { return PyLong_FromLong(number); });
        }
    };
    return std::visit(Visitor{}, option);
}

} // namespace solid

// --- nanobind type caster ---

// Outside namespace solid because nanobind looks converters up by specializing
// nanobind::detail::type_caster. The block only forwards to optionFromPython() and
// optionToPython(). This full specialization of OptionValue (a std::variant) takes precedence
// over the generic variant caster of nanobind/stl/variant.h whatever the include order. The
// functions it calls have internal linkage, which is sound because the specialization exists in
// this translation unit only.
namespace nanobind::detail {

template <> struct type_caster<solid::OptionValue> {
    NB_TYPE_CASTER(solid::OptionValue,
                   const_name("bool | int | float | str | list[float] | list[int]"))

    bool from_python(handle src, uint32_t /*flags*/, cleanup_list* /*cleanup*/) noexcept {
        return solid::optionFromPython(src.ptr(), value);
    }

    static handle from_cpp(const solid::OptionValue& option, rv_policy /*policy*/,
                           cleanup_list* /*cleanup*/) noexcept {
        return handle{solid::optionToPython(option)};
    }
};

} // namespace nanobind::detail

namespace solid {

// --- Exceptions ---

/// The Python classes of libsolid/_errors.py, as borrowed handles. The references taken by
/// initializeModule() are intentionally never released: they must stay valid during static
/// destruction, which can run after the interpreter is gone.
struct PyErrorClasses final {
    nb::handle error;
    nb::handle context;
    nb::handle option;
    nb::handle load;
};

/// The Python exception classes, resolved once by initializeModule() and kept for the process.
static PyErrorClasses& errorClasses() {
    static PyErrorClasses classes;
    return classes;
}

/// Thrown by unwrap() when a Result<T> holds a LoadError, and translated into
/// libsolid.LoadError.
class PyLoadException final : public Error {
public:
    explicit PyLoadException(LoadError failure)
        : Error(failure.message), failure_(std::move(failure)) {}

    [[nodiscard]] const LoadError& failure() const noexcept {
        return failure_;
    }

private:
    LoadError failure_;
};

/// A Python str from raw bytes, see decodeText(). Throws nb::python_error if out of memory.
static nb::str toStr(std::string_view bytes) {
    PyObject* text = decodeText(bytes);
    if (text == nullptr) {
        throw nb::python_error();
    }
    return nb::steal<nb::str>(text);
}

/// A libsolid.LoadError instance, not raised.
static nb::object makeLoadError(const LoadError& failure) {
    return nb::borrow(errorClasses().load)(toStr(failure.message), failure.kind);
}

/// The value of @p result, or throws PyLoadException.
template <typename T> static T unwrap(Result<T>&& result) {
    if (!result) {
        throw PyLoadException(std::move(result).error());
    }
    return *std::move(result);
}

/// Throws PyLoadException if @p result holds a LoadError.
static void unwrap(Result<void>&& result) {
    if (!result) {
        throw PyLoadException(std::move(result).error());
    }
}

/// Sets the Python error @p type(message). Leaves MemoryError if there is no memory left.
static void raiseWithMessage(nb::handle type, std::string_view message) noexcept {
    PyObject* text = decodeText(message);
    if (text != nullptr) {
        PyErr_SetObject(type.ptr(), text);
        Py_DECREF(text);
    }
}

/// Translates a C++ exception into a Python error. Never throws: a translator that threw would
/// leave the caller with a bare RuntimeError.
static void translateException(const std::exception_ptr& pointer, void* /*payload*/) noexcept {
    const PyErrorClasses& classes = errorClasses();
    try {
        try {
            std::rethrow_exception(pointer);
        } catch (const PyLoadException& exception) {
            const nb::object instance = makeLoadError(exception.failure());
            PyErr_SetObject(classes.load.ptr(), instance.ptr());
        } catch (const ContextError& exception) {
            raiseWithMessage(classes.context, exception.what());
        } catch (const OptionError& exception) {
            raiseWithMessage(classes.option, exception.what());
        } catch (const std::bad_alloc&) {
            PyErr_NoMemory();
        } catch (const std::exception& exception) {
            // solid::Error and anything else (std::filesystem::filesystem_error, ...).
            raiseWithMessage(classes.error, exception.what());
        } catch (...) {
            PyErr_SetString(classes.error.ptr(), "libsolid: unknown C++ exception");
        }
    } catch (...) {
        // Building the Python exception failed (for example a Python error while creating the
        // LoadError): the original error is lost, but it stays a libsolid error.
        PyErr_SetString(classes.error.ptr(),
                        "libsolid: an error occurred while translating a C++ exception");
    }
}

// --- Engine and proxies ---

/// State shared by a Python Engine and the proxies returned by Engine.camera and .settings.
struct PyEngineState final {
    std::mutex mutex; ///< Serializes every use of `engine`. Acquired with the GIL released.
    std::unique_ptr<Engine> engine;
    const char* goneReason = "closed"; ///< Why `engine` is empty. Guarded by `mutex`.
};

/// Runs @p operation on the engine with the GIL released, and throws libsolid.Error if the
/// engine is gone. The operation must not touch Python.
template <typename Operation>
static auto withEngine(const std::shared_ptr<PyEngineState>& state, Operation&& operation) {
    const nb::gil_scoped_release release; // declared before the lock: destroyed after it
    const std::scoped_lock lock{state->mutex};
    if (!state->engine) {
        throw Error(std::string("the engine is ") + state->goneReason);
    }
    return std::forward<Operation>(operation)(*state->engine);
}

/// The plain function type `R(A...)` of a pointer to member function.
template <typename F> struct PyMemberSignature;
template <typename R, typename C, typename... A> struct PyMemberSignature<R (C::*)(A...)> {
    using Type = R(A...);
};
template <typename R, typename C, typename... A> struct PyMemberSignature<R (C::*)(A...) const> {
    using Type = R(A...);
};
template <typename R, typename C, typename... A> struct PyMemberSignature<R (C::*)(A...) noexcept> {
    using Type = R(A...);
};
template <typename R, typename C, typename... A>
struct PyMemberSignature<R (C::*)(A...) const noexcept> {
    using Type = R(A...);
};

/// Builds the callable `(Proxy&, A...) -> R` that runs the member `Member` on the target of a
/// proxy, through Proxy::invoke. The argument only carries the signature.
template <typename Proxy, auto Member, typename R, typename... A>
static auto makeForwarder(R (* /*signature*/)(A...)) {
    return [](Proxy& proxy, A... arguments) -> R {
        return Proxy::invoke(proxy, [&](auto& target) -> R {
            return (target.*Member)(std::forward<A>(arguments)...);
        });
    };
}

/// The callable of the member `Member`, bound to the proxy type `Proxy`. A proxy provides
/// `static invoke(Proxy&, Operation)`, which calls the operation with the target object.
template <typename Proxy, auto Member> static auto bound() {
    using Signature = typename PyMemberSignature<decltype(Member)>::Type;
    return makeForwarder<Proxy, Member>(static_cast<Signature*>(nullptr));
}

/// Python Engine: the target is the engine itself.
struct PyEngine final {
    std::shared_ptr<PyEngineState> state;

    template <typename Operation> static auto invoke(PyEngine& handle, Operation&& operation) {
        return withEngine(handle.state, std::forward<Operation>(operation));
    }
};

/// Python CameraController: a view on the camera of an engine.
struct PyCameraProxy final {
    std::shared_ptr<PyEngineState> state;

    template <typename Operation> static auto invoke(PyCameraProxy& proxy, Operation&& operation) {
        return withEngine(proxy.state, [&operation](Engine& engine) {
            return std::forward<Operation>(operation)(engine.camera());
        });
    }
};

/// Python RenderSettings: a view on the settings of an engine.
struct PySettingsProxy final {
    std::shared_ptr<PyEngineState> state;

    template <typename Operation>
    static auto invoke(PySettingsProxy& proxy, Operation&& operation) {
        return withEngine(proxy.state, [&operation](Engine& engine) {
            return std::forward<Operation>(operation)(engine.settings());
        });
    }
};

// --- Viewer ---

/// Holder of the Python notifier.
struct PyNotifierSlot final {
    nb::object callable; ///< Only read or written with the GIL held.
    /// Set once the viewer is closed or gone: no thread takes the GIL for it any more.
    std::atomic<bool> closing{false};
};

/// Calls the notifier from any thread. Never throws, and does nothing at interpreter shutdown.
static void callNotifier(PyNotifierSlot& slot) noexcept {
    if (slot.closing.load()) {
        return;
    }
    // Attaches (or reuses) a Python thread state and takes the GIL. The guard is invalid, and
    // the call skipped, when the interpreter is finalizing or already gone.
    const nb::detail::cleanup_guard guard{};
    if (!guard) {
        return;
    }
    try {
        const nb::object callable = slot.callable; // keeps it alive if the callback replaces it
        if (callable.is_valid()) {
            callable();
        }
    } catch (nb::python_error& error) {
        error.discard_as_unraisable("libsolid.Viewer notifier"); // prints, never propagates
    } catch (const std::exception& error) {
        std::fputs("libsolid: error: the viewer notifier failed: ", stderr);
        std::fputs(error.what(), stderr);
        std::fputs("\n", stderr);
    } catch (...) {
        std::fputs("libsolid: error: the viewer notifier failed\n", stderr);
    }
}

/// Python Viewer.
struct PyViewer final {
    Viewer viewer;
    /// Serializes the GL thread calls (attach, present, release), so that misuse from several
    /// Python threads is an ordered sequence instead of a data race. Recursive: a notifier
    /// called by an attach may call close(). Acquired with the GIL released.
    std::recursive_mutex gl;
    std::shared_ptr<PyNotifierSlot> slot = std::make_shared<PyNotifierSlot>();
    /// Set, with `gl` held, before the graphics are released, and read under `gl` by the attach
    /// functions: a close() racing with an attach never leaves an engine in a closed viewer.
    /// The `closed` property reads it without a lock.
    std::atomic<bool> closed{false};

    PyViewer() = default;
    PyViewer(const PyViewer&) = delete;
    PyViewer& operator=(const PyViewer&) = delete;
    PyViewer(PyViewer&&) = delete;
    PyViewer& operator=(PyViewer&&) = delete;
    ~PyViewer() {
        // The render thread is not waited for: it must not come for the GIL on our behalf.
        slot->closing.store(true);
        // The GIL is held (instance deallocation). The callable is released here so that the
        // slot, which a notifier running on another thread may still reference, never owns a
        // Python object without the GIL.
        slot->callable.reset();
    }

    template <typename Operation> static auto invoke(PyViewer& self, Operation&& operation) {
        return std::forward<Operation>(operation)(self.viewer);
    }
};

/// tp_traverse of Viewer: reports the notifier, so that reference cycles through it are found.
static int viewerTraverse(PyObject* self, visitproc visit, void* arg) {
    Py_VISIT(Py_TYPE(self));
    if (!nb::inst_ready(self)) {
        return 0;
    }
    const PyViewer* viewer = nb::inst_ptr<PyViewer>(self);
    Py_VISIT(viewer->slot->callable.ptr());
    return 0;
}

/// tp_clear of Viewer: drops the notifier to break reference cycles.
static int viewerClear(PyObject* self) {
    auto* const viewer = nb::inst_ptr<PyViewer>(self);
    viewer->slot->callable.reset();
    return 0;
}

/// Viewer.set_notifier. Keeps the GIL: nothing here waits for a lock that needs it.
static void setNotifier(PyViewer& self, const nb::object& callable) {
    if (callable.is_none()) {
        self.viewer.setNotifier({});
        self.slot->callable.reset();
        return;
    }
    if (PyCallable_Check(callable.ptr()) == 0) {
        throw nb::type_error("the notifier must be callable or None");
    }
    // Set by close() before it drops the GIL, and never cleared.
    if (self.slot->closing.load()) {
        throw Error("the viewer is closed");
    }
    self.slot->callable = callable;
    self.viewer.setNotifier([slot = self.slot] { callNotifier(*slot); });
}

/// Viewer.close.
static void closeViewer(PyViewer& self) {
    self.slot->closing.store(true); // first: the release must not wake a closing viewer
    {
        const nb::gil_scoped_release release;
        const std::scoped_lock lock{self.gl};
        // Under `gl`: an attach that starts later sees the flag and refuses, one that started
        // earlier has finished and its engine is released just below.
        self.closed.store(true);
        self.viewer.releaseGraphics();
    }
    self.viewer.setNotifier({});
    self.slot->callable.reset();
}

/// Viewer.attach_graphics.
static void attachGraphics(PyViewer& self, GlBackend backend) {
    if (self.closed.load()) {
        throw Error("the viewer is closed");
    }
    const nb::gil_scoped_release release;
    const std::scoped_lock lock{self.gl};
    if (self.closed.load()) { // closed while this call was waiting for the lock
        throw Error("the viewer is closed");
    }
    self.viewer.attachGraphics(backend);
}

/// Throws if @p self cannot take graphics now. The caller holds self.gl.
static void requireAttachable(const PyViewer& self) {
    if (self.closed.load()) {
        throw Error("the viewer is closed");
    }
    if (const std::optional<std::string> failure = self.viewer.graphicsError()) {
        throw Error("the graphics of this viewer have failed: " + *failure);
    }
    if (self.viewer.hasGraphics() && !self.viewer.releaseRequested()) {
        throw Error("graphics are already attached");
    }
}

/// Viewer.attach_engine. On success the engine of @p handle is moved into the viewer.
static void attachEngine(PyViewer& self, PyEngine& handle) {
    if (self.closed.load()) {
        throw Error("the viewer is closed");
    }
    const nb::gil_scoped_release release;
    const std::scoped_lock lock{self.gl, handle.state->mutex};
    // Every check comes before the engine is moved: a refused call must not consume it.
    requireAttachable(self);
    if (!handle.state->engine) {
        throw Error(std::string("the engine is ") + handle.state->goneReason);
    }
    if (!handle.state->engine->isHeadless()) {
        throw Error("only a headless engine can be handed to a viewer: the OpenGL context of "
                    "another one belongs to this thread (see attach_offscreen)");
    }
    // The engine is gone from the handle whatever happens next, a throw included.
    handle.state->goneReason = "destroyed: the viewer could not attach it";
    self.viewer.attachEngine(std::move(handle.state->engine));
    // Without a throw, a viewer may still have destroyed it, as after join_render_threads().
    handle.state->goneReason = self.viewer.graphicsError()
                                   ? "destroyed: the graphics of the viewer failed "
                                     "(see Viewer.graphics_error)"
                                   : "owned by a viewer";
}

/// Viewer.attach_offscreen.
static void attachOffscreen(PyViewer& self, int widthPx, int heightPx) {
    if (self.closed.load()) {
        throw Error("the viewer is closed");
    }
    const nb::gil_scoped_release release;
    const std::scoped_lock lock{self.gl};
    requireAttachable(self);
    self.viewer.attachEngine(
        [widthPx, heightPx] { return Engine::createOffscreen(widthPx, heightPx); });
}

/// Viewer.present_frame.
static bool presentFrame(PyViewer& self) {
    const nb::gil_scoped_release release;
    const std::scoped_lock lock{self.gl};
    return self.viewer.presentFrame();
}

/// Viewer.release_graphics.
static void releaseGraphics(PyViewer& self) {
    const nb::gil_scoped_release release;
    const std::scoped_lock lock{self.gl};
    self.viewer.releaseGraphics();
}

/// Viewer.graphics_error.
static std::optional<nb::str> graphicsError(const PyViewer& self) {
    const std::optional<std::string> failure = self.viewer.graphicsError();
    if (!failure) {
        return std::nullopt;
    }
    return toStr(*failure);
}

/// Viewer.wait_until_idle.
static bool waitUntilIdle(const PyViewer& self, double timeoutSeconds) {
    if (!(timeoutSeconds >= 0.0)) { // negative or NaN
        throw nb::value_error("timeout_s must be a non-negative number of seconds");
    }
    // About 30 years: enough for "forever", and it fits the integer of the duration.
    constexpr double longestSeconds = 1.0e9;
    const std::chrono::duration<double> seconds{std::min(timeoutSeconds, longestSeconds)};
    const nb::gil_scoped_release release;
    return self.viewer.waitUntilIdle(std::chrono::ceil<std::chrono::milliseconds>(seconds));
}

// --- Image ---

/// A numpy array of shape (height, width, 4), dtype uint8 (RGBA), first row on top.
using ImageArray = nb::ndarray<nb::numpy, std::uint8_t, nb::shape<-1, -1, 4>, nb::c_contig>;

/// Wraps @p image without copying: the capsule owns the pixels for as long as the array lives.
static ImageArray toArray(Image&& image) {
    auto owned = std::make_unique<Image>(std::move(image));
    const nb::capsule owner{owned.get(), [](void* pointer) noexcept {
                                std::unique_ptr<Image> release{static_cast<Image*>(pointer)};
                            }};
    Image* const raw = owned.release(); // the capsule owns it from here on
    const std::array<std::size_t, 3> shape{static_cast<std::size_t>(raw->height),
                                           static_cast<std::size_t>(raw->width), Image::channels};
    return ImageArray{raw->pixels.data(), shape.size(), shape.data(), owner};
}

/// Viewer.snapshot: waits for the render thread.
static ImageArray viewerSnapshot(PyViewer& self, bool transparentBackground) {
    Image image;
    {
        const nb::gil_scoped_release release;
        image = self.viewer.requestSnapshot(transparentBackground).get();
    }
    return toArray(std::move(image));
}

// --- Value type helpers ---

/// Value equality with any object: False for another type, as for Python value types.
template <typename T> static bool equals(const T& self, const nb::object& other) {
    T candidate;
    return nb::try_cast(other, candidate, false) && self == candidate;
}

/// The path between quotes, as raw bytes: a repr as a whole goes through toStr().
static std::string quote(const std::filesystem::path& path) {
    return std::format("'{}'", path.native());
}

/// Like quote(), or `None` without a path.
static std::string optionalQuote(const std::optional<std::filesystem::path>& path) {
    return path ? quote(*path) : std::string("None");
}

// --- Registration ---

/// Registers the enumerations (GlBackend, LogLevel, Skybox, ...) with their upper case members.
static void bindEnums(nb::module_& m) {
    nb::enum_<GlBackend>(m, "GlBackend", "OpenGL context flavor of an externally owned context.")
        .value("AUTO", GlBackend::Auto)
        .value("EGL", GlBackend::EGL)
        .value("GLX", GlBackend::GLX);
    nb::enum_<LogLevel>(m, "LogLevel", "Verbosity of the underlying f3d log.")
        .value("DEBUG", LogLevel::Debug)
        .value("INFO", LogLevel::Info)
        .value("WARNING", LogLevel::Warning)
        .value("ERROR", LogLevel::Error)
        .value("QUIET", LogLevel::Quiet);
    nb::enum_<Skybox>(m, "Skybox", "How the HDRI environment is drawn behind the model.")
        .value("DISABLED", Skybox::Disabled)
        .value("ENABLED", Skybox::Enabled)
        .value("BLURRED", Skybox::Blurred);
    nb::enum_<Antialiasing>(m, "Antialiasing", "Anti-aliasing technique.")
        .value("NONE", Antialiasing::None)
        .value("FXAA", Antialiasing::Fxaa)
        .value("SSAA", Antialiasing::Ssaa)
        .value("TAA", Antialiasing::Taa);
    nb::enum_<OptionType>(m, "OptionType", "Declared type of a generic engine option.")
        .value("BOOL", OptionType::Bool)
        .value("INT", OptionType::Int)
        .value("DOUBLE", OptionType::Double)
        .value("RATIO", OptionType::Ratio)
        .value("STRING", OptionType::String)
        .value("PATH", OptionType::Path)
        .value("COLOR", OptionType::Color)
        .value("DIRECTION", OptionType::Direction)
        .value("COLORMAP", OptionType::Colormap)
        .value("TRANSFORM_2D", OptionType::Transform2D)
        .value("DOUBLE_VECTOR", OptionType::DoubleVector)
        .value("INT_VECTOR", OptionType::IntVector);
    nb::enum_<LightType>(m, "LightType", "Kind of a light.")
        .value("HEADLIGHT", LightType::Headlight)
        .value("CAMERA_LIGHT", LightType::CameraLight)
        .value("SCENE_LIGHT", LightType::SceneLight);
    nb::enum_<LoadErrorKind>(m, "LoadErrorKind", "Reason why a model could not be loaded.")
        .value("NOT_FOUND", LoadErrorKind::NotFound)
        .value("UNSUPPORTED_FORMAT", LoadErrorKind::UnsupportedFormat)
        .value("UNSUPPORTED_CONTENT", LoadErrorKind::UnsupportedContent)
        .value("READER_FAILED", LoadErrorKind::ReaderFailed)
        .value("MODEL_CLEARED", LoadErrorKind::ModelCleared);
    nb::enum_<GestureKind>(m, "GestureKind", "Pointer drag behavior.")
        .value("ORBIT", GestureKind::Orbit)
        .value("PAN", GestureKind::Pan)
        .value("DOLLY", GestureKind::Dolly);
    nb::enum_<StandardView>(m, "StandardView", "Predefined viewing directions.")
        .value("FRONT", StandardView::Front)
        .value("BACK", StandardView::Back)
        .value("LEFT", StandardView::Left)
        .value("RIGHT", StandardView::Right)
        .value("TOP", StandardView::Top)
        .value("BOTTOM", StandardView::Bottom)
        .value("ISOMETRIC", StandardView::Isometric);
}

/// Registers the plain value types: model, image, format and option descriptions, lights.
static void bindValueTypes(nb::module_& m) {
    nb::class_<ModelInfo>(m, "ModelInfo", "Information about the loaded model.")
        .def_ro("path", &ModelInfo::path, "Absolute path of the model file.")
        .def_ro("number_of_files", &ModelInfo::numberOfFiles)
        .def_ro("number_of_actors", &ModelInfo::numberOfActors)
        .def_ro("number_of_points", &ModelInfo::numberOfPoints)
        .def_ro("number_of_cells", &ModelInfo::numberOfCells)
        .def("__eq__", &equals<ModelInfo>, "other"_a)
        .def("__repr__", [](const ModelInfo& info) {
            return toStr(std::format("ModelInfo(path={}, number_of_files={}, number_of_actors={}, "
                                     "number_of_points={}, number_of_cells={})",
                                     quote(info.path), info.numberOfFiles, info.numberOfActors,
                                     info.numberOfPoints, info.numberOfCells));
        });

    nb::class_<FormatInfo>(m, "FormatInfo", "One file format that can be loaded.")
        .def_ro("name", &FormatInfo::name)
        .def_ro("description", &FormatInfo::description)
        .def_ro("extensions", &FormatInfo::extensions, "Extensions without the leading dot.")
        .def_ro("mime_types", &FormatInfo::mimeTypes);

    nb::class_<LibraryInfo>(m, "LibraryInfo", "Versions and plugins of the running libraries.")
        .def_ro("solid_version", &LibraryInfo::solidVersion)
        .def_ro("f3d_version", &LibraryInfo::f3dVersion)
        .def_ro("vtk_version", &LibraryInfo::vtkVersion)
        .def_ro("plugins", &LibraryInfo::plugins);

    nb::class_<RangeDomain>(m, "RangeDomain",
                            "Suggested numeric range of an option (a UI hint, not enforced).")
        .def_ro("minimum", &RangeDomain::minimum)
        .def_ro("maximum", &RangeDomain::maximum)
        .def_ro("increment", &RangeDomain::increment);

    nb::class_<IndexDomain>(m, "IndexDomain", "Domain of an option holding an index.")
        .def_ro("maximum", &IndexDomain::maximum, "Largest valid index, if known.");

    nb::class_<OptionDescription>(m, "OptionDescription",
                                  "Metadata of a generic option. At most one domain is set.")
        .def_ro("name", &OptionDescription::name)
        .def_ro("type", &OptionDescription::type)
        .def_ro("optional", &OptionDescription::optional, "Whether it may be unset.")
        .def_ro("range", &OptionDescription::range)
        .def_ro("enumeration", &OptionDescription::enumeration, "Allowed values (enforced).")
        .def_ro("index", &OptionDescription::index);

    nb::class_<LightState>(m, "LightState",
                           "Parameters of a light added on top of the model lighting.")
        .def(
            "__init__",
            [](LightState* self, LightType type, const Vec3& position, const Color& color,
               const Vec3& direction, bool positional, double intensity, bool enabled) {
                new (self)
                    LightState{type, position, color, direction, positional, intensity, enabled};
            },
            "type"_a = LightType::SceneLight, "position"_a = Vec3{0.0, 0.0, 0.0},
            "color"_a = Color{1.0, 1.0, 1.0}, "direction"_a = Vec3{1.0, 0.0, 0.0},
            "positional"_a = false, "intensity"_a = 1.0, "enabled"_a = true)
        .def_rw("type", &LightState::type)
        .def_rw("position", &LightState::position)
        .def_rw("color", &LightState::color)
        .def_rw("direction", &LightState::direction)
        .def_rw("positional", &LightState::positional)
        .def_rw("intensity", &LightState::intensity)
        .def_rw("enabled", &LightState::enabled)
        .def("__eq__", &equals<LightState>, "other"_a);

    nb::class_<Light>(m, "Light", "A light together with its stable identifier.")
        .def(
            "__init__",
            [](Light* self, LightId id, const LightState& state) { new (self) Light{id, state}; },
            "id"_a, "state"_a)
        .def_rw("id", &Light::id)
        .def_rw("state", &Light::state)
        .def("__eq__", &equals<Light>, "other"_a);

    nb::class_<CameraPose>(m, "CameraPose", "Turntable camera pose around the world up direction.")
        .def(
            "__init__",
            [](CameraPose* self, const Vec3& focalPoint, double distance, double azimuthDeg,
               double elevationDeg, double viewAngleDeg,
               std::optional<double> orthographicHalfHeight) {
                new (self) CameraPose{focalPoint,   distance,     azimuthDeg,
                                      elevationDeg, viewAngleDeg, orthographicHalfHeight};
            },
            "focal_point"_a = Vec3{0.0, 0.0, 0.0}, "distance"_a = 1.0, "azimuth_deg"_a = 0.0,
            "elevation_deg"_a = 0.0, "view_angle_deg"_a = 30.0,
            "orthographic_half_height"_a = nb::none())
        .def_rw("focal_point", &CameraPose::focalPoint)
        .def_rw("distance", &CameraPose::distance)
        .def_rw("azimuth_deg", &CameraPose::azimuthDeg)
        .def_rw("elevation_deg", &CameraPose::elevationDeg)
        .def_rw("view_angle_deg", &CameraPose::viewAngleDeg)
        .def_rw("orthographic_half_height", &CameraPose::orthographicHalfHeight)
        .def("__eq__", &equals<CameraPose>, "other"_a);

    nb::class_<SceneModel>(
        m, "SceneModel", "Everything needed to rebuild an engine: model, options, camera, lights.")
        .def(
            "__init__",
            [](SceneModel* self, std::optional<std::filesystem::path> modelPath,
               std::map<std::string, OptionValue> options, std::optional<CameraPose> camera,
               std::vector<Light> lights) {
                new (self)
                    SceneModel{std::move(modelPath), std::move(options), camera, std::move(lights)};
            },
            "model_path"_a = nb::none(), "options"_a = std::map<std::string, OptionValue>{},
            "camera"_a = nb::none(), "lights"_a = std::vector<Light>{})
        .def_rw("model_path", &SceneModel::modelPath)
        .def_rw("options", &SceneModel::options)
        .def_rw("camera", &SceneModel::camera)
        .def_rw("lights", &SceneModel::lights)
        .def("__eq__", &equals<SceneModel>, "other"_a);

    nb::class_<RuntimeConfig>(m, "RuntimeConfig", "Options of Runtime.initialize.")
        .def(
            "__init__",
            [](RuntimeConfig* self, std::vector<std::filesystem::path> directories,
               std::optional<LogLevel> level) {
                new (self) RuntimeConfig{std::move(directories), level};
            },
            "plugin_directories"_a = std::vector<std::filesystem::path>{},
            "log_level"_a = nb::none())
        .def_rw("plugin_directories", &RuntimeConfig::pluginDirectories)
        .def_rw("log_level", &RuntimeConfig::logLevel);

    nb::class_<NavigatorState>(m, "NavigatorState", "Position inside the current directory.")
        .def_ro("current", &NavigatorState::current)
        .def_ro("index", &NavigatorState::index, "Zero based position.")
        .def_ro("count", &NavigatorState::count, "Number of files.")
        .def("__eq__", &equals<NavigatorState>, "other"_a)
        .def("__repr__", [](const NavigatorState& state) {
            return toStr(std::format("NavigatorState(current={}, index={}, count={})",
                                     optionalQuote(state.current), state.index, state.count));
        });
}

/// Registers the viewer events, which are what Viewer.drain_events() returns.
static void bindEvents(nb::module_& m) {
    nb::class_<LoadStarted>(m, "LoadStarted",
                            "A model is about to be loaded: published, and the notifier called, "
                            "before the load starts.")
        .def_ro("path", &LoadStarted::path, "The file being loaded.")
        .def("__repr__",
             [](const LoadStarted& event) {
                 return toStr(std::format("LoadStarted(path={})", quote(event.path)));
             })
        .attr("__match_args__") = nb::make_tuple("path");

    nb::class_<ModelLoaded>(m, "ModelLoaded",
                            "A model was loaded (or reloaded after a graphics re-attach).")
        .def_ro("info", &ModelLoaded::info)
        .def("__repr__",
             [](const ModelLoaded& event) {
                 return toStr(std::format("ModelLoaded(info={})", quote(event.info.path)));
             })
        .attr("__match_args__") = nb::make_tuple("info");

    nb::class_<LoadFailed>(m, "LoadFailed", "A model could not be loaded.")
        .def_ro("path", &LoadFailed::path, "The requested file.")
        .def_prop_ro(
            "error", [](const LoadFailed& event) { return makeLoadError(event.error); },
            nb::sig("def error(self) -> libsolid._errors.LoadError"),
            "Why it failed, as an (unraised) libsolid.LoadError.")
        .def("__repr__",
             [](const LoadFailed& event) {
                 return toStr(std::format("LoadFailed(path={}, kind={}, message='{}')",
                                          quote(event.path), toString(event.error.kind),
                                          event.error.message));
             })
        .attr("__match_args__") = nb::make_tuple("path", "error");

    nb::class_<NavigatorChanged>(m, "NavigatorChanged",
                                 "The navigator moved or listed its directory again.")
        .def_ro("state", &NavigatorChanged::state)
        .def("__repr__",
             [](const NavigatorChanged& event) {
                 return std::format("NavigatorChanged(state=NavigatorState(index={}, count={}))",
                                    event.state.index, event.state.count);
             })
        .attr("__match_args__") = nb::make_tuple("state");

    nb::class_<OperationFailed>(m, "OperationFailed", "A queued operation, or a frame, failed.")
        .def_prop_ro("message", [](const OperationFailed& event) { return toStr(event.message); })
        .def("__repr__",
             [](const OperationFailed& event) {
                 return toStr(std::format("OperationFailed(message='{}')", event.message));
             })
        .attr("__match_args__") = nb::make_tuple("message");

    nb::class_<GraphicsFailed>(m, "GraphicsFailed",
                               "The engine could not be created; the viewer accepts no other "
                               "graphics. Same text as Viewer.graphics_error.")
        .def_prop_ro("message", [](const GraphicsFailed& event) { return toStr(event.message); })
        .def("__repr__",
             [](const GraphicsFailed& event) {
                 return toStr(std::format("GraphicsFailed(message='{}')", event.message));
             })
        .attr("__match_args__") = nb::make_tuple("message");
}

/// Loads the f3d formats, initializing f3d on the first call, with the GIL released. The default
/// filter of a navigator needs them, and f3d must not be entered under the GIL.
static void primeFormats() {
    const nb::gil_scoped_release release;
    static_cast<void>(Runtime::supportedFormats());
}

/// Registers Runtime, a static facade over solid::Runtime: calls that can reach f3d run with the
/// GIL released.
static void bindRuntime(nb::module_& m) {
    nb::class_<Runtime>(m, "Runtime", "Process-wide initialization: plugins, logging, formats.")
        .def_static(
            "initialize",
            [](const std::optional<RuntimeConfig>& config) {
                const nb::gil_scoped_release release;
                Runtime::initialize(config.value_or(RuntimeConfig{}));
            },
            "config"_a = nb::none(),
            "Loads the plugins and sets the log level. Only the first call has an effect.")
        .def_static("is_initialized", &Runtime::isInitialized)
        .def_static(
            "join_render_threads",
            [] {
                const nb::gil_scoped_release release; // they may be waiting for it
                Runtime::joinRenderThreads();
            },
            "Stops and joins the render thread of every Viewer, and refuses new ones. Blocks "
            "until the loads in progress end. Call it before the toolkit application or its "
            "display is destroyed; atexit calls it too. Idempotent. From a notifier running on "
            "a render thread it only requests the stop.")
        .def_static(
            "supported_formats",
            [] {
                primeFormats();
                return Runtime::supportedFormats();
            },
            "All formats that can be loaded.")
        .def_static(
            "is_supported_file_name",
            [](std::string_view fileName) {
                primeFormats();
                return Runtime::isSupportedFileName(fileName);
            },
            "file_name"_a, "Case-insensitive suffix match against every supported extension.")
        .def_static(
            "is_navigable_file_name",
            [](std::string_view fileName) {
                primeFormats();
                return Runtime::isNavigableFileName(fileName);
            },
            "file_name"_a, "Like is_supported_file_name, excluding raster image formats.")
        .def_static("library_info",
                    [] {
                        const nb::gil_scoped_release release; // queries f3d on every call
                        return Runtime::libraryInfo();
                    })
        .def_static("failed_plugins", [] {
            const nb::gil_scoped_release release; // initializes f3d on the first call
            return Runtime::failedPlugins();
        });
}

/// Registers ModelNavigator (default filter only: see the note on locks at the top of the file).
static void bindNavigator(nb::module_& m) {
    nb::class_<ModelNavigator>(m, "ModelNavigator",
                               "Walks through the models of the directory of the current file.")
        .def(nb::init<>())
        .def(
            "set_current",
            [](ModelNavigator& self, const std::filesystem::path& file) {
                primeFormats();
                self.setCurrent(file);
            },
            "file"_a)
        .def("refresh",
             [](ModelNavigator& self) {
                 primeFormats();
                 self.refresh();
             })
        .def("clear", &ModelNavigator::clear)
        .def_prop_ro("current", &ModelNavigator::current)
        .def(
            "next",
            [](ModelNavigator& self) {
                primeFormats();
                return self.next();
            },
            "Moves to the following file, wrapping around.")
        .def(
            "previous",
            [](ModelNavigator& self) {
                primeFormats();
                return self.previous();
            },
            "Moves to the preceding file, wrapping around.")
        .def_prop_ro("index", &ModelNavigator::index)
        .def_prop_ro("count", &ModelNavigator::count);
}

/// Registers the camera proxy that Engine.camera returns.
static void bindCamera(nb::module_& m) {
    using Camera = CameraController;
    nb::class_<PyCameraProxy>(m, "CameraController",
                              "Turntable camera of an Engine (obtained through Engine.camera). "
                              "Raises libsolid.Error once the engine is closed.")
        .def("begin_gesture", bound<PyCameraProxy, &Camera::beginGesture>(), "kind"_a, "x"_a, "y"_a)
        .def("update_gesture", bound<PyCameraProxy, &Camera::updateGesture>(), "x"_a, "y"_a)
        .def("end_gesture", bound<PyCameraProxy, &Camera::endGesture>())
        .def("scroll", bound<PyCameraProxy, &Camera::scroll>(), "steps"_a)
        .def("pinch", bound<PyCameraProxy, &Camera::pinch>(), "scale_factor"_a, "center_x"_a,
             "center_y"_a)
        .def("rotate", bound<PyCameraProxy, &Camera::rotate>(), "degrees"_a)
        .def("reset_view", bound<PyCameraProxy, &Camera::resetView>())
        .def("set_standard_view", bound<PyCameraProxy, &Camera::setStandardView>(), "view"_a)
        .def_prop_rw("orthographic", bound<PyCameraProxy, &Camera::isOrthographic>(),
                     bound<PyCameraProxy, &Camera::setOrthographic>())
        .def_prop_rw("pose", bound<PyCameraProxy, &Camera::pose>(),
                     bound<PyCameraProxy, &Camera::setPose>());
}

/// Registers the settings proxy that Engine.settings returns.
static void bindSettings(nb::module_& m) {
    using Settings = RenderSettings;
    using Proxy = PySettingsProxy;
    nb::class_<Proxy>(
        m, "RenderSettings",
        "Rendering options and lights of an Engine (obtained through Engine.settings). "
        "Raises libsolid.Error once the engine is closed.")
        .def_prop_rw("hdri_file", bound<Proxy, &Settings::hdriFile>(),
                     bound<Proxy, &Settings::setHdriFile>())
        .def_prop_rw("hdri_ambient", bound<Proxy, &Settings::hdriAmbient>(),
                     bound<Proxy, &Settings::setHdriAmbient>())
        .def_prop_rw("skybox", bound<Proxy, &Settings::skybox>(),
                     bound<Proxy, &Settings::setSkybox>())
        .def_prop_rw("background_color", bound<Proxy, &Settings::backgroundColor>(),
                     bound<Proxy, &Settings::setBackgroundColor>())
        .def_prop_rw("light_intensity", bound<Proxy, &Settings::lightIntensity>(),
                     bound<Proxy, &Settings::setLightIntensity>())
        .def_prop_rw("tone_mapping", bound<Proxy, &Settings::toneMapping>(),
                     bound<Proxy, &Settings::setToneMapping>())
        .def_prop_rw("antialiasing", bound<Proxy, &Settings::antialiasing>(),
                     bound<Proxy, &Settings::setAntialiasing>())
        .def_prop_rw("ambient_occlusion", bound<Proxy, &Settings::ambientOcclusion>(),
                     bound<Proxy, &Settings::setAmbientOcclusion>())
        .def_prop_rw("grid", bound<Proxy, &Settings::grid>(), bound<Proxy, &Settings::setGrid>())
        .def_prop_rw("edges", bound<Proxy, &Settings::edges>(), bound<Proxy, &Settings::setEdges>(),
                     "Edge display; None lets the model decide.")
        .def_prop_rw("up_direction", bound<Proxy, &Settings::upDirection>(),
                     bound<Proxy, &Settings::setUpDirection>())
        .def("get", bound<Proxy, &Settings::get>(), "name"_a,
             "Value of an option, or None if an optional option is unset.")
        .def("set", bound<Proxy, &Settings::set>(), "name"_a, "value"_a.none(),
             "Sets an option, or unsets an optional option when value is None.")
        .def(
            "get_string",
            [](Proxy& proxy, std::string_view name) -> std::optional<nb::str> {
                const std::optional<std::string> text =
                    Proxy::invoke(proxy, [name](auto& target) { return target.getString(name); });
                if (!text) {
                    return std::nullopt;
                }
                return toStr(*text); // a file name need not be UTF-8
            },
            "name"_a)
        .def(
            "set_string",
            [](Proxy& proxy, std::string_view name, const nb::str& value) {
                std::string text;
                if (!encodeText(value.ptr(), text)) {
                    throw nb::type_error("the value cannot be encoded");
                }
                Proxy::invoke(proxy, [name, &text](auto& target) { target.setString(name, text); });
            },
            "name"_a, "value"_a)
        .def("describe", bound<Proxy, &Settings::describe>(), "name"_a)
        .def_static(
            "names",
            [] {
                const nb::gil_scoped_release release; // reaches f3d
                return Settings::names();
            },
            "All option names.")
        .def("add_light", bound<Proxy, &Settings::addLight>(), "state"_a, "id"_a = nb::none())
        .def("update_light", bound<Proxy, &Settings::updateLight>(), "id"_a, "state"_a)
        .def("remove_light", bound<Proxy, &Settings::removeLight>(), "id"_a)
        .def("remove_all_lights", bound<Proxy, &Settings::removeAllLights>())
        .def_prop_ro("light_count", bound<Proxy, &Settings::lightCount>())
        .def_prop_ro("lights", bound<Proxy, &Settings::lights>());
}

/// Registers Engine, whose state is shared with its proxies (see "Engine ownership" above).
static void bindEngine(nb::module_& m) {
    using E = Engine;
    nb::class_<PyEngine>(
        m, "Engine",
        "A scene with its settings and, unless headless, a camera and an offscreen rendering "
        "window.\n\n"
        "An engine is confined to the thread that created it (the owner of its OpenGL "
        "context): create it, use it and close it on that thread. Calls release the GIL and "
        "are serialized, which only protects against use after close(), not against use from "
        "another thread.\n\n"
        "Engines drawing into a toolkit context exist only inside a Viewer.",
        nb::is_weak_referenceable())
        .def_static(
            "create_offscreen",
            [](int width, int height) {
                const nb::gil_scoped_release release;
                auto state = std::make_shared<PyEngineState>();
                state->engine = Engine::createOffscreen(width, height);
                return PyEngine{std::move(state)};
            },
            "width"_a, "height"_a,
            "Engine with its own offscreen EGL context. Raises ContextError if EGL is unavailable.")
        .def_static(
            "create_headless",
            [] {
                const nb::gil_scoped_release release;
                auto state = std::make_shared<PyEngineState>();
                state->engine = Engine::createHeadless();
                return PyEngine{std::move(state)};
            },
            "Engine without window nor camera, for metadata and options.")
        .def_prop_ro("is_headless", bound<PyEngine, &E::isHeadless>())
        .def(
            "open",
            [](PyEngine& self, const std::filesystem::path& path) {
                return unwrap(
                    withEngine(self.state, [&path](Engine& engine) { return engine.open(path); }));
            },
            "path"_a,
            "Loads a model. Raises LoadError (with .kind) on failure; the previous model is kept "
            "except for LoadErrorKind.MODEL_CLEARED.")
        .def_prop_ro("model_info", bound<PyEngine, &E::modelInfo>())
        .def("resize", bound<PyEngine, &E::resize>(), "width_px"_a, "height_px"_a)
        .def("render", bound<PyEngine, &E::render>())
        .def(
            "snapshot",
            [](PyEngine& self, bool transparentBackground) {
                Image image = withEngine(self.state, [transparentBackground](Engine& engine) {
                    return engine.snapshot(transparentBackground);
                });
                return toArray(std::move(image));
            },
            "transparent_background"_a = false,
            "Renders an image as a numpy array of shape (height, width, 4), dtype uint8 "
            "(RGBA), whose first row is the top of the picture.")
        .def("save_snapshot", bound<PyEngine, &E::saveSnapshot>(), "path"_a,
             "transparent_background"_a = false)
        .def("scene_model", bound<PyEngine, &E::sceneModel>())
        .def(
            "restore",
            [](PyEngine& self, const SceneModel& model) {
                // Copied because the GIL is released while the model is used: Python code on
                // another thread must not be able to change it meanwhile.
                // NOLINTNEXTLINE(performance-unnecessary-copy-initialization): see above.
                const SceneModel copy = model;
                unwrap(withEngine(self.state,
                                  [&copy](Engine& engine) { return engine.restore(copy); }));
            },
            "model"_a,
            "Replaces the whole state. Raises LoadError if the model file cannot be loaded; "
            "options, lights and camera are restored anyway.")
        .def_prop_ro("camera",
                     [](PyEngine& self) {
                         withEngine(self.state, [](Engine& engine) {
                             static_cast<void>(engine.camera()); // throws if headless
                         });
                         return PyCameraProxy{self.state};
                     })
        .def_prop_ro("settings", [](PyEngine& self) { return PySettingsProxy{self.state}; })
        .def(
            "close",
            [](PyEngine& self) {
                const nb::gil_scoped_release release;
                const std::scoped_lock lock{self.state->mutex};
                self.state->engine.reset();
                self.state->goneReason = "closed";
            },
            "Destroys the engine. Idempotent; the camera and settings proxies then raise Error.")
        .def_prop_ro("closed",
                     [](PyEngine& self) {
                         const nb::gil_scoped_release release;
                         const std::scoped_lock lock{self.state->mutex};
                         return !self.state->engine;
                     })
        .def(
            "__enter__", [](PyEngine& self) -> PyEngine& { return self; }, nb::rv_policy::none)
        .def(
            "__exit__",
            [](nb::handle self, const nb::object&, const nb::object&, const nb::object&) {
                self.attr("close")();
            },
            "exc_type"_a.none(), "exc_value"_a.none(), "traceback"_a.none());
}

/// Registers Viewer and its notifier (see "Notifier" above).
static void bindViewer(nb::module_& m) {
    using V = Viewer;
    using P = PyViewer;
    // NOLINTBEGIN(cppcoreguidelines-pro-type-reinterpret-cast): slot tables hold void*.
    static const std::array<PyType_Slot, 3> slots{
        {{Py_tp_traverse, reinterpret_cast<void*>(viewerTraverse)},
         {Py_tp_clear, reinterpret_cast<void*>(viewerClear)},
         {0, nullptr}}};
    // NOLINTEND(cppcoreguidelines-pro-type-reinterpret-cast)
    nb::class_<PyViewer>(
        m, "Viewer",
        "Thread-safe facade over an Engine, used by the graphical frontends.\n\n"
        "The engine runs on a render thread owned by the viewer, so that loading a model "
        "blocks nobody. Requests, input, events and queries may be called from any thread. "
        "attach_graphics, present_frame and release_graphics belong to the GL thread of the "
        "toolkit, with its context current. Call release_graphics() (or close()) with that "
        "context current before dropping the viewer, else a few OpenGL objects are leaked, "
        "with a warning. Neither of them, nor dropping the viewer, waits for the render "
        "thread; Runtime.join_render_threads() does.",
        nb::type_slots(slots.data()), nb::is_weak_referenceable())
        .def(nb::init<>())
        // Requests (any thread, no GL). They keep the GIL, except request_open, request_next
        // and request_previous, which may initialize f3d and list a directory.
        .def(
            "request_open",
            [](PyViewer& self, const std::filesystem::path& path) {
                const nb::gil_scoped_release release;
                self.viewer.requestOpen(path);
            },
            "path"_a)
        .def("request_next",
             [](PyViewer& self) {
                 const nb::gil_scoped_release release;
                 return self.viewer.requestNext();
             })
        .def("request_previous",
             [](PyViewer& self) {
                 const nb::gil_scoped_release release;
                 return self.viewer.requestPrevious();
             })
        .def("request_resize", bound<P, &V::requestResize>(), "width_px"_a, "height_px"_a)
        .def("begin_gesture", bound<P, &V::beginGesture>(), "kind"_a, "x"_a, "y"_a)
        .def("update_gesture", bound<P, &V::updateGesture>(), "x"_a, "y"_a)
        .def("end_gesture", bound<P, &V::endGesture>())
        .def("scroll", bound<P, &V::scroll>(), "steps"_a)
        .def("pinch", bound<P, &V::pinch>(), "scale_factor"_a, "center_x"_a, "center_y"_a)
        .def("rotate", bound<P, &V::rotate>(), "degrees"_a)
        .def("reset_view", bound<P, &V::resetView>())
        .def("set_standard_view", bound<P, &V::setStandardView>(), "view"_a)
        .def("set_orthographic", bound<P, &V::setOrthographic>(), "enabled"_a)
        .def("request_set_option", bound<P, &V::requestSetOption>(), "name"_a, "value"_a.none())
        .def("request_set_option_string", bound<P, &V::requestSetOptionString>(), "name"_a,
             "value"_a)
        .def("request_add_light", bound<P, &V::requestAddLight>(), "state"_a)
        .def("request_update_light", bound<P, &V::requestUpdateLight>(), "id"_a, "state"_a)
        .def("request_remove_light", bound<P, &V::requestRemoveLight>(), "id"_a)
        .def("request_remove_all_lights", bound<P, &V::requestRemoveAllLights>())
        // Graphics (toolkit GL thread, context current). The GIL is released.
        .def("attach_graphics", &attachGraphics, "backend"_a = GlBackend::Auto,
             "Starts a render thread drawing for the current OpenGL context, with a context "
             "shared with it, and returns. Does nothing while an attach is pending. Raises "
             "ContextError if there is no current context; a later failure arrives as a "
             "GraphicsFailed event.")
        .def("present_frame", &presentFrame,
             "Copies the newest frame into the framebuffer bound for drawing, scaled to the "
             "last requested size. Returns False, drawing nothing, without a frame. Never "
             "waits for a load.")
        .def("release_graphics", &releaseGraphics,
             "Frees the toolkit side OpenGL objects, whose context MUST be current, and asks "
             "the render thread to save the scene and destroy the engine, without waiting: "
             "has_graphics turns False once it has, and the notifier is called. Idempotent.")
        // Graphics without a toolkit context (any thread). The GIL is released.
        .def("attach_engine", &attachEngine, "engine"_a,
             "Adopts a headless Engine on a render thread; it then raises Error when used "
             "directly. Any other engine raises Error and is kept. After "
             "Runtime.join_render_threads() the engine is destroyed and graphics_error says why.")
        .def("attach_offscreen", &attachOffscreen, "width_px"_a, "height_px"_a,
             "Starts a render thread with its own offscreen engine. A failure to create it "
             "arrives as a GraphicsFailed event.")
        .def_prop_ro("has_graphics", bound<P, &V::hasGraphics>(),
                     "True from an attach until the release is complete.")
        .def_prop_ro("release_requested", bound<P, &V::releaseRequested>(),
                     "True once release_graphics() was called for the latest attach.")
        .def_prop_ro("graphics_error", &graphicsError,
                     "Why the engine could not be created, or None. Latched: no later attach "
                     "is accepted.")
        .def("wait_until_idle", &waitUntilIdle, "timeout_s"_a,
             "Waits until the requests are applied and their events published, or until a "
             "requested release is complete. Returns False without graphics, after a "
             "failure, or on timeout. Not from the notifier.")
        .def("snapshot", &viewerSnapshot, "transparent_background"_a = false,
             "Renders an image on the render thread, after the requests made before, and "
             "waits for it: an array of shape (height, width, 4), dtype uint8 (RGBA), first "
             "row on top. Raises Error without graphics or if they are released meanwhile. "
             "Not from the notifier.")
        // Events and state (any thread). They keep the GIL.
        .def("set_notifier", &setNotifier, "notifier"_a.none(),
             nb::sig("def set_notifier(self, notifier: collections.abc.Callable[[], object] | "
                     "None) -> None"),
             "Sets the function called, from any thread, whenever events are pending, a new "
             "frame is ready or a release is complete. It must only schedule that work on the "
             "GUI thread. Exceptions it raises are reported through sys.unraisablehook and "
             "swallowed. After close(), a callable raises Error; None is accepted.")
        .def("drain_events", bound<P, &V::drainEvents>(), "Takes the pending events.")
        .def_prop_ro("is_loading", bound<P, &V::isLoading>(),
                     "A model is being loaded or waits to be: from an accepted request (or an "
                     "attach with a model to restore) until the outcome of the last pending "
                     "load. False after release_graphics() until the next request or attach, "
                     "and after a graphics failure. Read it again after your own calls: they "
                     "do not all call the notifier.")
        .def_prop_ro("needs_redraw", bound<P, &V::needsRedraw>(),
                     "A frame newer than the last presented one is ready.")
        .def_prop_ro("navigator_state", bound<P, &V::navigatorState>())
        .def("scene_model", bound<P, &V::sceneModel>())
        .def("close", &closeViewer,
             "release_graphics() and drops the notifier: it is never called again. The "
             "OpenGL context MUST be current when toolkit graphics are attached. Does not wait "
             "for the render thread. Idempotent; attach_* and set_notifier(callable) raise "
             "Error afterwards.")
        .def_prop_ro("closed", [](const PyViewer& self) { return self.closed.load(); })
        .def(
            "__enter__", [](PyViewer& self) -> PyViewer& { return self; }, nb::rv_policy::none)
        .def(
            "__exit__",
            [](PyViewer& self, const nb::object&, const nb::object&, const nb::object&) {
                closeViewer(self);
            },
            "exc_type"_a.none(), "exc_value"_a.none(), "traceback"_a.none());
}

// --- Module ---

/// Body of the module initialization: resolves the Python exception classes, registers the
/// translator and binds every type.
static void initializeModule(nb::module_& m) {
    m.doc() = "Native core of libsolid. Import libsolid instead.";
    m.attr("__version__") = SOLID_PYTHON_VERSION;

    // The new references are never released, see PyErrorClasses.
    const nb::module_ errors = nb::module_::import_("libsolid._errors");
    PyErrorClasses& classes = errorClasses();
    classes.error = nb::object(errors.attr("Error")).release();
    classes.context = nb::object(errors.attr("ContextError")).release();
    classes.option = nb::object(errors.attr("OptionError")).release();
    classes.load = nb::object(errors.attr("LoadError")).release();
    nb::register_exception_translator(translateException);

    bindEnums(m);
    bindValueTypes(m);
    bindEvents(m);
    bindRuntime(m);
    bindNavigator(m);
    bindCamera(m);
    bindSettings(m);
    bindEngine(m);
    bindViewer(m);
}

} // namespace solid

// Entry point required by nanobind: its macro declares the module functions at global scope.
NB_MODULE(_core, m) {
    solid::initializeModule(m);
}
