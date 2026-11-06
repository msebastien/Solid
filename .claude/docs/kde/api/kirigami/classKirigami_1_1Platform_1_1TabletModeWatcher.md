<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# Kirigami::Platform::TabletModeWatcher

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=TabletModeWatcher)

<div id="top">

</div>

<div id="side-nav" class="ui-resizable side-nav-resizable">

<div id="nav-tree">

<div id="nav-tree-contents">

<div id="nav-sync" class="sync">

</div>

</div>

</div>

<div id="splitbar" class="ui-resizable-handle">

</div>

</div>

<div id="container">

<div id="doc-content">

<div class="header">

<div class="headertitle">

<div class="title">

Kirigami::Platform::TabletModeWatcher Class Reference

</div>

</div>

</div>

<div class="contents">

`#include <`<a href="tabletmodewatcher_8h_source.html"
class="el"><code>tabletmodewatcher.h</code></a>`>`

<table class="memberdecls">
<colgroup>
<col style="width: 50%" />
<col style="width: 50%" />
</colgroup>
<tbody>
<tr class="heading">
<td colspan="2"><h2 id="header-properties" class="groupheader"><span
id="properties"></span> Properties</h2></td>
</tr>
<tr id="r_a8f4ef71c91e2d0fd5c75e7894bac4145"
class="memitem:a8f4ef71c91e2d0fd5c75e7894bac4145">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a8f4ef71c91e2d0fd5c75e7894bac4145"
class="el">tabletMode</a></td>
</tr>
<tr id="r_adbd6583d119afb4bb19fee4ca65888b9"
class="memitem:adbd6583d119afb4bb19fee4ca65888b9">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#adbd6583d119afb4bb19fee4ca65888b9"
class="el">tabletModeAvailable</a></td>
</tr>
</tbody>
</table>

<table class="memberdecls">
<colgroup>
<col style="width: 50%" />
<col style="width: 50%" />
</colgroup>
<tbody>
<tr class="heading">
<td colspan="2"><h2 id="header-signals" class="groupheader"><span
id="signals"></span> Signals</h2></td>
</tr>
<tr id="r_a04f29eeea67b2e2dd04e88d693dcd2a1"
class="memitem:a04f29eeea67b2e2dd04e88d693dcd2a1">
<td class="memItemLeft"><span
id="a04f29eeea67b2e2dd04e88d693dcd2a1"></span> void </td>
<td class="memItemRight"><strong>tabletModeAvailableChanged</strong>
(bool tabletModeAvailable)</td>
</tr>
<tr id="r_a69723a53d8ec4a647ba236e1fb9ff600"
class="memitem:a69723a53d8ec4a647ba236e1fb9ff600">
<td class="memItemLeft"><span
id="a69723a53d8ec4a647ba236e1fb9ff600"></span> void </td>
<td class="memItemRight"><strong>tabletModeChanged</strong> (bool
tabletMode)</td>
</tr>
</tbody>
</table>

<table class="memberdecls">
<colgroup>
<col style="width: 50%" />
<col style="width: 50%" />
</colgroup>
<tbody>
<tr class="heading">
<td colspan="2"><h2 id="header-pub-methods" class="groupheader"><span
id="pub-methods"></span> Public Member Functions</h2></td>
</tr>
<tr id="r_a3698be3816b1cdb8406eb094a163bb1f"
class="memitem:a3698be3816b1cdb8406eb094a163bb1f">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a3698be3816b1cdb8406eb094a163bb1f"
class="el">addWatcher</a> (QObject *watcher)</td>
</tr>
<tr id="r_a1b08db8be3141192904061f74667eeba"
class="memitem:a1b08db8be3141192904061f74667eeba">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a1b08db8be3141192904061f74667eeba"
class="el">isTabletMode</a> () const</td>
</tr>
<tr id="r_a743e4236e90fb16f7b67595a191b7794"
class="memitem:a743e4236e90fb16f7b67595a191b7794">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a743e4236e90fb16f7b67595a191b7794"
class="el">isTabletModeAvailable</a> () const</td>
</tr>
<tr id="r_a55be4aa7160cbca22a4851e2060cef11"
class="memitem:a55be4aa7160cbca22a4851e2060cef11">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a55be4aa7160cbca22a4851e2060cef11"
class="el">removeWatcher</a> (QObject *watcher)</td>
</tr>
</tbody>
</table>

<table class="memberdecls">
<colgroup>
<col style="width: 50%" />
<col style="width: 50%" />
</colgroup>
<tbody>
<tr class="heading">
<td colspan="2"><h2 id="header-pub-static-methods"
class="groupheader"><span id="pub-static-methods"></span> Static Public
Member Functions</h2></td>
</tr>
<tr id="r_a07761bbd42762fff71f75e3214d9c019"
class="memitem:a07761bbd42762fff71f75e3214d9c019">
<td class="memItemLeft">static TabletModeWatcher * </td>
<td class="memItemRight"><a href="#a07761bbd42762fff71f75e3214d9c019"
class="el">self</a> ()</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

This class reports on the status of certain transformable devices which
can be both tablets and laptops at the same time, with a detachable
keyboard.

\inmodule KirigamiPlatform \inheaderfile
Kirigami/Platform/TabletModeWatcher

It reports whether the device supports a tablet mode and if the device
is currently in such mode or not, emitting a signal when the user
switches.

Definition at line
<a href="tabletmodewatcher_8h_source.html#l00057" class="el">57</a> of
file <a href="tabletmodewatcher_8h_source.html"
class="el">tabletmodewatcher.h</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a8f4ef71c91e2d0fd5c75e7894bac4145"></span>

## <span class="permalink">[◆ ](#a8f4ef71c91e2d0fd5c75e7894bac4145)</span>tabletMode

<div class="memitem">

<div class="memproto">

<table class="mlabels">
<colgroup>
<col style="width: 50%" />
<col style="width: 50%" />
</colgroup>
<tbody>
<tr>
<td class="mlabels-left"><table class="memname">
<tbody>
<tr>
<td class="memname">bool
Kirigami::Platform::TabletModeWatcher::tabletMode</td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel read">read</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

`true` if the machine is now in tablet mode, such as the laptop keyboard
flipped away or detached.

Note that this doesn't mean exactly a tablet form factor, but that the
preferred input mode for the device is the touch screen and that pointer
and keyboard are either secondary or not available.

For debug purposes, if either the environment variable
QT_QUICK_CONTROLS_MOBILE or KDE_KIRIGAMI_TABLET_MODE are set to true,
tabletMode will be true

Definition at line
<a href="tabletmodewatcher_8h_source.html#l00085" class="el">85</a> of
file <a href="tabletmodewatcher_8h_source.html"
class="el">tabletmodewatcher.h</a>.

</div>

</div>

<span id="adbd6583d119afb4bb19fee4ca65888b9"></span>

## <span class="permalink">[◆ ](#adbd6583d119afb4bb19fee4ca65888b9)</span>tabletModeAvailable

<div class="memitem">

<div class="memproto">

<table class="mlabels">
<colgroup>
<col style="width: 50%" />
<col style="width: 50%" />
</colgroup>
<tbody>
<tr>
<td class="mlabels-left"><table class="memname">
<tbody>
<tr>
<td class="memname">bool
Kirigami::Platform::TabletModeWatcher::tabletModeAvailable</td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel read">read</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

`true` if the device supports a tablet mode and has a switch to report
when the device has been transformed.

For debug purposes, if either the environment variable
QT_QUICK_CONTROLS_MOBILE or KDE_KIRIGAMI_TABLET_MODE are set to true,
tabletModeAvailable will be true

Definition at line
<a href="tabletmodewatcher_8h_source.html#l00070" class="el">70</a> of
file <a href="tabletmodewatcher_8h_source.html"
class="el">tabletmodewatcher.h</a>.

</div>

</div>

<span id="doc-constructors"></span>

## Constructor & Destructor Documentation

<span id="acc86b8829f21acf5c4f686937bf54268"></span>

## <span class="permalink">[◆ ](#acc86b8829f21acf5c4f686937bf54268)</span>~TabletModeWatcher()

<div class="memitem">

<div class="memproto">

<table class="mlabels">
<colgroup>
<col style="width: 50%" />
<col style="width: 50%" />
</colgroup>
<tbody>
<tr>
<td class="mlabels-left"><table class="memname">
<tbody>
<tr>
<td
class="memname">Kirigami::Platform::TabletModeWatcher::~TabletModeWatcher</td>
<td>(</td>
<td class="paramname"><span class="paramname"><em></em></span></td>
<td>)</td>
<td></td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel override">override</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Definition at line
<a href="tabletmodewatcher_8cpp_source.html#l00131" class="el">131</a>
of file <a href="tabletmodewatcher_8cpp_source.html"
class="el">tabletmodewatcher.cpp</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a3698be3816b1cdb8406eb094a163bb1f"></span>

## <span class="permalink">[◆ ](#a3698be3816b1cdb8406eb094a163bb1f)</span>addWatcher()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::TabletModeWatcher::addWatcher | ( | QObject \* | <span class="paramname">*watcher*</span> | ) |  |

</div>

<div class="memdoc">

Register an arbitrary QObject to send events from this. At the moment
only one event will be sent:
<a href="classKirigami_1_1Platform_1_1TabletModeChangedEvent.html"
class="el"
title="Event sent by TabletModeWatcher when the tablet mode changes.">TabletModeChangedEvent</a>

Definition at line
<a href="tabletmodewatcher_8cpp_source.html#l00151" class="el">151</a>
of file <a href="tabletmodewatcher_8cpp_source.html"
class="el">tabletmodewatcher.cpp</a>.

</div>

</div>

<span id="a1b08db8be3141192904061f74667eeba"></span>

## <span class="permalink">[◆ ](#a1b08db8be3141192904061f74667eeba)</span>isTabletMode()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool Kirigami::Platform::TabletModeWatcher::isTabletMode | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="tabletmodewatcher_8cpp_source.html#l00146" class="el">146</a>
of file <a href="tabletmodewatcher_8cpp_source.html"
class="el">tabletmodewatcher.cpp</a>.

</div>

</div>

<span id="a743e4236e90fb16f7b67595a191b7794"></span>

## <span class="permalink">[◆ ](#a743e4236e90fb16f7b67595a191b7794)</span>isTabletModeAvailable()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool Kirigami::Platform::TabletModeWatcher::isTabletModeAvailable | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="tabletmodewatcher_8cpp_source.html#l00141" class="el">141</a>
of file <a href="tabletmodewatcher_8cpp_source.html"
class="el">tabletmodewatcher.cpp</a>.

</div>

</div>

<span id="a55be4aa7160cbca22a4851e2060cef11"></span>

## <span class="permalink">[◆ ](#a55be4aa7160cbca22a4851e2060cef11)</span>removeWatcher()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::TabletModeWatcher::removeWatcher | ( | QObject \* | <span class="paramname">*watcher*</span> | ) |  |

</div>

<div class="memdoc">

Unsubscribe watcher from receiving events from
<a href="classKirigami_1_1Platform_1_1TabletModeWatcher.html" class="el"
title="This class reports on the status of certain transformable devices which can be both tablets and lapto...">TabletModeWatcher</a>.

Definition at line
<a href="tabletmodewatcher_8cpp_source.html#l00156" class="el">156</a>
of file <a href="tabletmodewatcher_8cpp_source.html"
class="el">tabletmodewatcher.cpp</a>.

</div>

</div>

<span id="a07761bbd42762fff71f75e3214d9c019"></span>

## <span class="permalink">[◆ ](#a07761bbd42762fff71f75e3214d9c019)</span>self()

<div class="memitem">

<div class="memproto">

<table class="mlabels">
<colgroup>
<col style="width: 50%" />
<col style="width: 50%" />
</colgroup>
<tbody>
<tr>
<td class="mlabels-left"><table class="memname">
<tbody>
<tr>
<td class="memname">TabletModeWatcher *
Kirigami::Platform::TabletModeWatcher::self</td>
<td>(</td>
<td class="paramname"><span class="paramname"><em></em></span></td>
<td>)</td>
<td></td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel static">static</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Definition at line
<a href="tabletmodewatcher_8cpp_source.html#l00136" class="el">136</a>
of file <a href="tabletmodewatcher_8cpp_source.html"
class="el">tabletmodewatcher.cpp</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="tabletmodewatcher_8h_source.html"
  class="el">tabletmodewatcher.h</a>
- <a href="tabletmodewatcher_8cpp_source.html"
  class="el">tabletmodewatcher.cpp</a>

</div>

</div>

<div id="page-nav" class="page-nav-panel">

<div id="page-nav-resize-handle">

</div>

<div id="page-nav-tree">

<div id="page-nav-contents">

</div>

</div>

</div>

</div>

<div class="copyrights mt-5">

This file is part of the KDE documentation.\
Documentation copyright © 1996-2026 The KDE developers.\
Generated on <span class="datetime"></span> by
[doxygen](https://www.doxygen.org/) 1.18.0 written by [Dimitri van
Heesch](mailto:dimitri@stack.nl), © 1997-2006

KDE's [Doxygen
guidelines](https://community.kde.org/Frameworks/Frameworks_Documentation_Policy)
are available online.

</div>

</div>

</div>
