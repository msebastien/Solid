<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# Page

[Search for usage in LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=Page)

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

Page Class Reference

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
<tr id="r_ac580fa560f9b41c0d4b449ed8bc3373b"
class="memitem:ac580fa560f9b41c0d4b449ed8bc3373b">
<td class="memItemLeft">listTAction </td>
<td class="memItemRight"><a href="#ac580fa560f9b41c0d4b449ed8bc3373b"
class="el">actions</a></td>
</tr>
<tr id="r_a08e842af757be7075c0919fa8617075c"
class="memitem:a08e842af757be7075c0919fa8617075c">
<td class="memItemLeft">Flickable </td>
<td class="memItemRight"><a href="#a08e842af757be7075c0919fa8617075c"
class="el">flickable</a></td>
</tr>
<tr id="r_a4df4872ee8da2103e2f36256dd019a7b"
class="memitem:a4df4872ee8da2103e2f36256dd019a7b">
<td class="memItemLeft">Item </td>
<td class="memItemRight"><a href="#a4df4872ee8da2103e2f36256dd019a7b"
class="el">globalToolBarItem</a></td>
</tr>
<tr id="r_a3b221a83b0e74df32d5c902b93325bad"
class="memitem:a3b221a83b0e74df32d5c902b93325bad">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#a3b221a83b0e74df32d5c902b93325bad"
class="el">globalToolBarStyle</a></td>
</tr>
<tr id="r_adb4426b34fded588a3d36973bf930d67"
class="memitem:adb4426b34fded588a3d36973bf930d67">
<td class="memItemLeft">PrimitivesIconPropertiesGroup </td>
<td class="memItemRight"><a href="#adb4426b34fded588a3d36973bf930d67"
class="el">icon</a></td>
</tr>
<tr id="r_a86dfffa7f266c089d245ebcfdf996344"
class="memitem:a86dfffa7f266c089d245ebcfdf996344">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a86dfffa7f266c089d245ebcfdf996344"
class="el">isCurrentPage</a></td>
</tr>
<tr id="r_ac03f16949a710dd3fe11671a553b92cf"
class="memitem:ac03f16949a710dd3fe11671a553b92cf">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#ac03f16949a710dd3fe11671a553b92cf"
class="el">overlay</a></td>
</tr>
<tr id="r_a1dcf639d04d38d8b76c8d4c3e7acd269"
class="memitem:a1dcf639d04d38d8b76c8d4c3e7acd269">
<td class="memItemLeft">var </td>
<td class="memItemRight"><a href="#a1dcf639d04d38d8b76c8d4c3e7acd269"
class="el">progress</a></td>
</tr>
<tr id="r_a68d8d377e87a6d762f3822794417091d"
class="memitem:a68d8d377e87a6d762f3822794417091d">
<td class="memItemLeft">Component </td>
<td class="memItemRight"><a href="#a68d8d377e87a6d762f3822794417091d"
class="el">titleDelegate</a></td>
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
<tr id="r_a6fb67b19d83b04db7414b2cc1d2ed985"
class="memitem:a6fb67b19d83b04db7414b2cc1d2ed985">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a6fb67b19d83b04db7414b2cc1d2ed985"
class="el">backRequested</a> (var event)</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

A container for all the app pages.

\qmltype <a href="classPage.html" class="el"
title="A container for all the app pages.">Page</a> \inqmlmodule
org.kde.kirigami

Everything pushed to the
<a href="classApplicationWindow.html" class="el"
title="A window that provides some basic features needed for all apps.">ApplicationWindow</a>'s
pageStack should be a <a href="classPage.html" class="el"
title="A container for all the app pages.">Page</a>.

See also  
<a href="classScrollablePage.html" class="el"
title="ScrollablePage is a Page that holds scrollable content, such as a ListView.">ScrollablePage</a>
For content that should be scrollable, such as ListViews, use
<a href="classScrollablePage.html" class="el"
title="ScrollablePage is a Page that holds scrollable content, such as a ListView.">ScrollablePage</a>
instead.

Definition at line
<a href="Page_8qml_source.html#l00025" class="el">25</a> of file
<a href="Page_8qml_source.html" class="el">Page.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="ac580fa560f9b41c0d4b449ed8bc3373b"></span>

## <span class="permalink">[◆ ](#ac580fa560f9b41c0d4b449ed8bc3373b)</span>actions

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
<td class="memname">listTAction Page::actions</td>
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

This property holds the actions for the page.

\qmlproperty list\<Action\> actions

These actions will be displayed in the toolbar on the desktop and inside
the <a href="classContextDrawer.html" class="el"
title="A specialized type of drawer that will show a list of actions relevant to the application&#39;s current p...">ContextDrawer</a>
on mobile.

<div class="fragment">

<div class="line">

<span class="keyword">import</span> org.kde.kirigami as Kirigami

</div>

<div class="line">

</div>

<div class="line">

Kirigami.Page {

</div>

<div class="line">

actions: \[

</div>

<div class="line">

Kirigami.Action {...},

</div>

<div class="line">

Kirigami.Action {...}

</div>

<div class="line">

}

</div>

<div class="line">

}

</div>

</div>

Definition at line
<a href="Page_8qml_source.html#l00063" class="el">63</a> of file
<a href="Page_8qml_source.html" class="el">Page.qml</a>.

</div>

</div>

<span id="a08e842af757be7075c0919fa8617075c"></span>

## <span class="permalink">[◆ ](#a08e842af757be7075c0919fa8617075c)</span>flickable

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
<td class="memname">Flickable Page::flickable</td>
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

If the central element of the page is a Flickable (ListView and Gridview
as well) you can set it there.

Normally, you wouldn't need to do that, but just use the
<a href="classScrollablePage.html" class="el"
title="ScrollablePage is a Page that holds scrollable content, such as a ListView.">ScrollablePage</a>
element instead.

Use this if your flickable has some non standard properties, such as not
covering the whole <a href="classPage.html" class="el"
title="A container for all the app pages.">Page</a>.

See also  
<a href="classScrollablePage.html" class="el"
title="ScrollablePage is a Page that holds scrollable content, such as a ListView.">ScrollablePage</a>

Definition at line
<a href="Page_8qml_source.html#l00044" class="el">44</a> of file
<a href="Page_8qml_source.html" class="el">Page.qml</a>.

</div>

</div>

<span id="a4df4872ee8da2103e2f36256dd019a7b"></span>

## <span class="permalink">[◆ ](#a4df4872ee8da2103e2f36256dd019a7b)</span>globalToolBarItem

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
<td class="memname">Item Page::globalToolBarItem</td>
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

The item used as global toolbar for the page present only if we are in a
<a href="classPageRow.html" class="el"
title="A row-based navigation model that can be used with a set of interlinked information pages.">PageRow</a>
as a page or as a layer, and the style is either Titles or ToolBar.

Since  
2.5

<!-- -->

Remarks  
This property is read-only

Definition at line
<a href="Page_8qml_source.html#l00122" class="el">122</a> of file
<a href="Page_8qml_source.html" class="el">Page.qml</a>.

</div>

</div>

<span id="a3b221a83b0e74df32d5c902b93325bad"></span>

## <span class="permalink">[◆ ](#a3b221a83b0e74df32d5c902b93325bad)</span>globalToolBarStyle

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
<td class="memname">int Page::globalToolBarStyle</td>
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

The style for the automatically generated global toolbar.

By default the <a href="classPage.html" class="el"
title="A container for all the app pages.">Page</a> toolbar is the one
set globally in the <a href="classPageRow.html" class="el"
title="A row-based navigation model that can be used with a set of interlinked information pages.">PageRow</a>
in its globalToolBar.style property.

A single page can override the application toolbar style for itself. It
is discouraged to use this, except very specific exceptions, like a chat
application which can't have controls on the bottom except the text
field.

If the <a href="classPage.html" class="el"
title="A container for all the app pages.">Page</a> is not in a
<a href="classPageRow.html" class="el"
title="A row-based navigation model that can be used with a set of interlinked information pages.">PageRow</a>,
by default the toolbar will be invisible, so has to be explicitly set to
Kirigami.ApplicationHeaderStyle.ToolBar if desired to be used in that
case.

Definition at line
<a href="Page_8qml_source.html#l00136" class="el">136</a> of file
<a href="Page_8qml_source.html" class="el">Page.qml</a>.

</div>

</div>

<span id="adb4426b34fded588a3d36973bf930d67"></span>

## <span class="permalink">[◆ ](#adb4426b34fded588a3d36973bf930d67)</span>icon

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
<td class="memname">PrimitivesIconPropertiesGroup Page::icon</td>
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

This holds the icon that represents this page.

\qmlproperty string Page::icon.name \qmlproperty string
Page::icon.source \qmlproperty int Page::icon.width \qmlproperty int
Page::icon.height \qmlproperty color Page::icon.color

Definition at line
<a href="Page_8qml_source.html#l00097" class="el">97</a> of file
<a href="Page_8qml_source.html" class="el">Page.qml</a>.

</div>

</div>

<span id="a86dfffa7f266c089d245ebcfdf996344"></span>

## <span class="permalink">[◆ ](#a86dfffa7f266c089d245ebcfdf996344)</span>isCurrentPage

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
<td class="memname">bool Page::isCurrentPage</td>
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

This property tells us if it is the currently active page.

Specifies if it's the currently selected page in the window's pages row,
or if layers are used whether this is the topmost item on the layers
stack. If the page is not attached to either a column view or a stack
view, expect this to be true.

Since  
2.1

<!-- -->

Remarks  
This property is read-only

Definition at line
<a href="Page_8qml_source.html#l00076" class="el">76</a> of file
<a href="Page_8qml_source.html" class="el">Page.qml</a>.

</div>

</div>

<span id="ac03f16949a710dd3fe11671a553b92cf"></span>

## <span class="permalink">[◆ ](#ac03f16949a710dd3fe11671a553b92cf)</span>overlay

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
<td class="memname">alias Page::overlay</td>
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

\qmlproperty Item overlay

An item which stays on top of every other item in the page, if you want
to make sure some elements are completely in a layer on top of the whole
content, parent items to this one. It's a "local" version of
<a href="classApplicationWindow.html" class="el"
title="A window that provides some basic features needed for all apps.">ApplicationWindow</a>'s
overlay

Remarks  
This property is read-only

Definition at line
<a href="Page_8qml_source.html#l00087" class="el">87</a> of file
<a href="Page_8qml_source.html" class="el">Page.qml</a>.

</div>

</div>

<span id="a1dcf639d04d38d8b76c8d4c3e7acd269"></span>

## <span class="permalink">[◆ ](#a1dcf639d04d38d8b76c8d4c3e7acd269)</span>progress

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
<td class="memname">var Page::progress</td>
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

Progress of a task this page is doing.

Set to undefined to indicate that there are no ongoing tasks.

default: `undefined`

Definition at line
<a href="Page_8qml_source.html#l00105" class="el">105</a> of file
<a href="Page_8qml_source.html" class="el">Page.qml</a>.

</div>

</div>

<span id="a68d8d377e87a6d762f3822794417091d"></span>

## <span class="permalink">[◆ ](#a68d8d377e87a6d762f3822794417091d)</span>titleDelegate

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
<td class="memname">Component Page::titleDelegate</td>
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

The delegate which will be used to draw the page title.

It can be customized to put any kind of Item in there.

Since  
2.7

Definition at line
<a href="Page_8qml_source.html#l00113" class="el">113</a> of file
<a href="Page_8qml_source.html" class="el">Page.qml</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a6fb67b19d83b04db7414b2cc1d2ed985"></span>

## <span class="permalink">[◆ ](#a6fb67b19d83b04db7414b2cc1d2ed985)</span>backRequested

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
<td class="memname">void Page::backRequested</td>
<td>(</td>
<td class="paramtype">var</td>
<td class="paramname"><span class="paramname"><em>event</em></span></td>
<td>)</td>
<td></td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel signal">signal</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Emitted when the application requests a Back action.

For instance a global "back" shortcut or the Android Back button has
been pressed. The page can manage the back event by itself, and if it
set event.accepted = true, it will stop the main application to manage
the back event.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="Page_8qml_source.html" class="el">Page.qml</a>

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
