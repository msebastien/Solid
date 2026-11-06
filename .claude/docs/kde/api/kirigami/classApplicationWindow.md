<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# ApplicationWindow

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=ApplicationWindow)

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

ApplicationWindow Class Reference

</div>

</div>

</div>

<div class="contents">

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
<tr id="r_af4967e13d8c5457ddf5196275e491f91"
class="memitem:af4967e13d8c5457ddf5196275e491f91">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#af4967e13d8c5457ddf5196275e491f91"
class="el">pageStack</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

A window that provides some basic features needed for all apps.

\qmltype <a href="classApplicationWindow.html" class="el"
title="A window that provides some basic features needed for all apps.">ApplicationWindow</a>
\inqmlmodule org.kde.kirigami \inherits
<a href="classAbstractApplicationWindow.html" class="el"
title="A window that provides some basic features needed for all apps.">AbstractApplicationWindow</a>

It's usually used as a root QML component for the application. It's
based around the <a href="classPageRow.html" class="el"
title="A row-based navigation model that can be used with a set of interlinked information pages.">PageRow</a>
component, the application will be about pages adding and removal. For
most of the usages, this class should be used instead of
<a href="classAbstractApplicationWindow.html" class="el"
title="A window that provides some basic features needed for all apps.">AbstractApplicationWindow</a>

Setting a width and height property on the
<a href="classApplicationWindow.html" class="el"
title="A window that provides some basic features needed for all apps.">ApplicationWindow</a>
will set its initial size, but it won't set it as an automatically
binding. to resize programmatically the
<a href="classApplicationWindow.html" class="el"
title="A window that provides some basic features needed for all apps.">ApplicationWindow</a>
they need to be assigned again in an imperative fashion

Example usage: \qml import org.kde.kirigami as Kirigami

Kirigami.ApplicationWindow { \[...\] globalDrawer: Kirigami.GlobalDrawer
{ actions: \[ Kirigami.Action { text: "View" icon.name:
"view-list-icons" Kirigami.Action { text: "action 1" } Kirigami.Action {
text: "action 2" } Kirigami.Action { text: "action 3" } },
Kirigami.Action { text: "Sync" icon.name: "folder-sync" } \] }

contextDrawer: Kirigami.ContextDrawer { id: contextDrawer }

pageStack.initialPage: Kirigami.Page { mainAction: Kirigami.Action {
icon.name: "edit" onTriggered: { do stuff } } contextualActions: \[
Kirigami.Action { icon.name: "edit" text: "Action text" onTriggered: {
do stuff } }, Kirigami.Action { icon.name: "edit" text: "Action text"
onTriggered: { do stuff } } \] \[...\] } \[...\] } \endqml

Definition at line
<a href="ApplicationWindow_8qml_source.html#l00088" class="el">88</a> of
file <a href="ApplicationWindow_8qml_source.html"
class="el">ApplicationWindow.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="af4967e13d8c5457ddf5196275e491f91"></span>

## <span class="permalink">[◆ ](#af4967e13d8c5457ddf5196275e491f91)</span>pageStack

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
<td class="memname">alias ApplicationWindow::pageStack</td>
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

This property holds the stack used to allocate the pages and to manage
the transitions between them.

\qmlproperty <a href="classPageRow.html" class="el"
title="A row-based navigation model that can be used with a set of interlinked information pages.">PageRow</a>
<a href="#af4967e13d8c5457ddf5196275e491f91" class="el"
title="This property holds the stack used to allocate the pages and to manage the transitions between them.">ApplicationWindow::pageStack</a>

It's using a <a href="classPageRow.html" class="el"
title="A row-based navigation model that can be used with a set of interlinked information pages.">PageRow</a>,
while having the same API as PageStack, it positions the pages as
adjacent columns, with as many columns as can fit in the screen. An
handheld device would usually have a single fullscreen column, a tablet
device would have many tiled columns.

Remarks  
This property is read-only

Definition at line
<a href="ApplicationWindow_8qml_source.html#l00102" class="el">102</a>
of file <a href="ApplicationWindow_8qml_source.html"
class="el">ApplicationWindow.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="ApplicationWindow_8qml_source.html"
  class="el">ApplicationWindow.qml</a>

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
