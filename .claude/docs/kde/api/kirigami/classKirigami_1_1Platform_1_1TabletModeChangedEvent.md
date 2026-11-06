<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# Kirigami::Platform::TabletModeChangedEvent

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=TabletModeChangedEvent)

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

Kirigami::Platform::TabletModeChangedEvent Class Reference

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
<td colspan="2"><h2 id="header-pub-methods" class="groupheader"><span
id="pub-methods"></span> Public Member Functions</h2></td>
</tr>
<tr id="r_a742b48c8f01741eb72d70f582d48c805"
class="memitem:a742b48c8f01741eb72d70f582d48c805">
<td class="memItemLeft"> </td>
<td class="memItemRight"><a href="#a742b48c8f01741eb72d70f582d48c805"
class="el">TabletModeChangedEvent</a> (bool tablet)</td>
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
<td colspan="2"><h2 id="header-pub-attribs" class="groupheader"><span
id="pub-attribs"></span> Public Attributes</h2></td>
</tr>
<tr id="r_add4421cd862103265c4a918862c0de9f"
class="memitem:add4421cd862103265c4a918862c0de9f">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#add4421cd862103265c4a918862c0de9f"
class="el">tabletMode</a> = false</td>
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
<td colspan="2"><h2 id="header-pub-static-attribs"
class="groupheader"><span id="pub-static-attribs"></span> Static Public
Attributes</h2></td>
</tr>
<tr id="r_a1b160a5120f370ae6238138395bd6123"
class="memitem:a1b160a5120f370ae6238138395bd6123">
<td class="memItemLeft">static QEvent::Type </td>
<td class="memItemRight"><a href="#a1b160a5120f370ae6238138395bd6123"
class="el">type</a> = QEvent::None</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

Event sent by
<a href="classKirigami_1_1Platform_1_1TabletModeWatcher.html" class="el"
title="This class reports on the status of certain transformable devices which can be both tablets and lapto...">TabletModeWatcher</a>
when the tablet mode changes.

\inmodule KirigamiPlatform \inheaderfile
Kirigami/Platform/TabletModeWatcher

See also  
<a href="classKirigami_1_1Platform_1_1TabletModeWatcher.html" class="el"
title="This class reports on the status of certain transformable devices which can be both tablets and lapto...">TabletModeWatcher</a>

Definition at line
<a href="tabletmodewatcher_8h_source.html#l00030" class="el">30</a> of
file <a href="tabletmodewatcher_8h_source.html"
class="el">tabletmodewatcher.h</a>.

</div>

<span id="doc-constructors"></span>

## Constructor & Destructor Documentation

<span id="a742b48c8f01741eb72d70f582d48c805"></span>

## <span class="permalink">[◆ ](#a742b48c8f01741eb72d70f582d48c805)</span>TabletModeChangedEvent()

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
class="memname">Kirigami::Platform::TabletModeChangedEvent::TabletModeChangedEvent</td>
<td>(</td>
<td class="paramtype">bool</td>
<td class="paramname"><span
class="paramname"><em>tablet</em></span></td>
<td>)</td>
<td></td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel inline">inline</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Definition at line
<a href="tabletmodewatcher_8h_source.html#l00033" class="el">33</a> of
file <a href="tabletmodewatcher_8h_source.html"
class="el">tabletmodewatcher.h</a>.

</div>

</div>

<span id="doc-variable-members"></span>

## Member Data Documentation

<span id="add4421cd862103265c4a918862c0de9f"></span>

## <span class="permalink">[◆ ](#add4421cd862103265c4a918862c0de9f)</span>tabletMode

<div class="memitem">

<div class="memproto">

|                                                                     |
|---------------------------------------------------------------------|
| bool Kirigami::Platform::TabletModeChangedEvent::tabletMode = false |

</div>

<div class="memdoc">

Definition at line
<a href="tabletmodewatcher_8h_source.html#l00039" class="el">39</a> of
file <a href="tabletmodewatcher_8h_source.html"
class="el">tabletmodewatcher.h</a>.

</div>

</div>

<span id="a1b160a5120f370ae6238138395bd6123"></span>

## <span class="permalink">[◆ ](#a1b160a5120f370ae6238138395bd6123)</span>type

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
<td class="memname">QEvent::Type
Kirigami::Platform::TabletModeChangedEvent::type = QEvent::None</td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel inline">inline</span><span
class="mlabel static">static</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Definition at line
<a href="tabletmodewatcher_8h_source.html#l00041" class="el">41</a> of
file <a href="tabletmodewatcher_8h_source.html"
class="el">tabletmodewatcher.h</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="tabletmodewatcher_8h_source.html"
  class="el">tabletmodewatcher.h</a>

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
