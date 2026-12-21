# Toolchain image of the CI, built and pushed by .github/workflows/image.yml.
#
# Targets: base (lint, sanitizers, Doxygen), gtk and qt.
#
# This image is the reference for clang-format and for the package versions. Every package comes
# from one day of the Arch Linux Archive, so a rebuild gets the same versions, and a rolling update
# cannot turn main red through -Werror.
#
# The frontends have separate images, so that neither gets the other one's bindings (PyGObject) or
# libraries (Kirigami). The GTK and Qt libraries themselves are in all three: Arch's f3d depends on
# OpenUSD, which pulls in both.

# Only a starting point: every package is moved to the snapshot below.
FROM docker.io/library/archlinux:base-devel-20261108.0.623074@sha256:fa2d4ce3310ddd90a4208e5168be8ad367da5129af1245f38fd2d803bcbe3239 AS base

LABEL org.opencontainers.image.source="https://github.com/msebastien/Solid"

# Bumped every week by .github/workflows/arch-snapshot.yml, which rewrites this line.
ARG ARCH_SNAPSHOT=2026/12/20

# NoExtract goes first: the official image drops the locale sources, which the locale tests need,
# and glibc is reinstalled to get them back. The keyring is updated before the rest, so that a
# later snapshot signed with new keys still installs.
RUN sed -i '/^NoExtract/d' /etc/pacman.conf \
    && printf 'Server = https://archive.archlinux.org/repos/%s/$repo/os/$arch\n' "$ARCH_SNAPSHOT" \
        > /etc/pacman.d/mirrorlist \
    && pacman -Syy --noconfirm --needed --disable-download-timeout archlinux-keyring \
    && pacman -Suu --noconfirm --disable-download-timeout \
    && pacman -S --noconfirm --needed --disable-download-timeout \
        base-devel clang cmake ninja ccache git f3d libglvnd mesa nanobind python python-numpy \
        python-pydantic gtest uv doxygen desktop-file-utils appstream gettext glib2 \
        xorg-server-xvfb xorg-xauth \
    && pacman -S --noconfirm --disable-download-timeout glibc \
    && rm -rf /var/cache/pacman/pkg/*

# The install tests leave a check out, and still pass, when its tool is missing. One at a time:
# `command -v` with several names succeeds if any of them exists.
RUN for tool in readelf ldd pkg-config desktop-file-validate appstreamcli; do \
        command -v "$tool" || { echo "missing tool: $tool" >&2; exit 1; }; \
    done

# CommaLocaleTest needs a locale with a decimal comma.
RUN printf '%s UTF-8\n' en_US.UTF-8 fr_FR.UTF-8 de_DE.UTF-8 > /etc/locale.gen \
    && locale-gen \
    && locale -a | grep -x fr_FR.utf8
ENV LANG=en_US.UTF-8

# Several tests skip as root, so the jobs run as this user. Its UID is the one of the runner user on
# GitHub-hosted runners, which owns the files behind $GITHUB_ENV, $GITHUB_OUTPUT and
# $GITHUB_STEP_SUMMARY. No sudo rights, and /usr/local and /opt stay root's: install.scope needs it.
# The last check is that runuser keeps the environment, which those variables rely on.
RUN useradd --create-home --uid 1001 --user-group ci \
    && runuser -u ci -- test ! -w /usr/local \
    && runuser -u ci -- test ! -w /opt \
    && test "$(stat -c %U /usr/local /opt | sort -u)" = root \
    && PROBE=kept runuser -u ci -- sh -c 'test "$PROBE" = kept'

# No USER: the jobs start as root to check out the sources, then switch with runuser.

# -- GTK4 + libadwaita -------------------------------------------------------------------------
FROM base AS gtk

# glib2-devel has gresource, without which gtk.resources is not registered.
RUN pacman -S --noconfirm --needed --disable-download-timeout \
        python-gobject libadwaita glib2-devel \
    && rm -rf /var/cache/pacman/pkg/*

# The minimum versions are those of cmake/SolidPythonProbe.cmake. numpy and pydantic are what the
# install probe needs from the system interpreter.
RUN /usr/bin/python3 -I -c "\
import gi; \
gi.require_version('Gtk', '4.0'); \
gi.require_version('Adw', '1'); \
from gi.repository import Gtk, Adw; \
import numpy, pydantic; \
assert (Gtk.get_major_version(), Gtk.get_minor_version()) >= (4, 19), 'GTK is too old'; \
assert (Adw.get_major_version(), Adw.get_minor_version()) >= (1, 8), 'libadwaita is too old'" \
    && command -v gresource \
    && command -v glib-compile-resources \
    && ! pacman -Qq kirigami

# -- Qt6 + Kirigami ----------------------------------------------------------------------------
FROM base AS qt

# Arch installs the Qt 6 tools outside PATH. Without the link, find_program() does not see qmllint
# and qt.qmllint is not registered. A link rather than ENV PATH, which runuser may reset.
RUN pacman -S --noconfirm --needed --disable-download-timeout \
        dbus qt6-base qt6-declarative qt6-tools pyside6 kirigami kirigami-addons ki18n kcoreaddons kwindowsystem \
        qqc2-desktop-style \
    && ln -s /usr/lib/qt6/bin/qmllint /usr/local/bin/qmllint \
    && rm -rf /var/cache/pacman/pkg/*

# The same modules as the Qt probe of cmake/SolidPythonProbe.cmake.
RUN /usr/bin/python3 -I -c "\
import sys; \
from pathlib import Path; \
import numpy, pydantic; \
from PySide6 import QtCore, QtGui, QtNetwork, QtOpenGL, QtQml, QtQuick, QtQuickControls2, QtWidgets; \
base = Path(QtCore.QLibraryInfo.path(QtCore.QLibraryInfo.LibraryPath.QmlImportsPath)); \
missing = [m for m in sys.argv[1:] if not (base / m / 'qmldir').is_file()]; \
sys.exit('missing QML modules: ' + ' '.join(missing) if missing else 0)" \
        org/kde/kirigami org/kde/kirigamiaddons/formcard org/kde/kirigamiaddons/components \
        org/kde/coreaddons org/kde/ki18n \
    && runuser -u ci -- qmllint --version \
    && ! pacman -Qq python-gobject
