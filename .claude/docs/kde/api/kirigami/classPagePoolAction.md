<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# PagePoolAction

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=PagePoolAction)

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

PagePoolAction Class Reference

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
<tr id="r_aa7cd5fec92c18c2aa65330e921de085a"
class="memitem:aa7cd5fec92c18c2aa65330e921de085a">
<td class="memItemLeft">TPage </td>
<td class="memItemRight"><a href="#aa7cd5fec92c18c2aa65330e921de085a"
class="el">basePage</a></td>
</tr>
<tr id="r_a39c68cc2ba31b29e1f503be703be37a9"
class="memitem:a39c68cc2ba31b29e1f503be703be37a9">
<td class="memItemLeft">var </td>
<td class="memItemRight"><a href="#a39c68cc2ba31b29e1f503be703be37a9"
class="el">initialProperties</a></td>
</tr>
<tr id="r_a007ddf5d943c73205a64550f3ff8bc7c"
class="memitem:a007ddf5d943c73205a64550f3ff8bc7c">
<td class="memItemLeft">string </td>
<td class="memItemRight"><a href="#a007ddf5d943c73205a64550f3ff8bc7c"
class="el">page</a></td>
</tr>
<tr id="r_a24a00bceac6ab58e3bc24045143b08f2"
class="memitem:a24a00bceac6ab58e3bc24045143b08f2">
<td class="memItemLeft">KCPagePool </td>
<td class="memItemRight"><a href="#a24a00bceac6ab58e3bc24045143b08f2"
class="el">pagePool</a></td>
</tr>
<tr id="r_ac59602391a913e476152d136e55e98b0"
class="memitem:ac59602391a913e476152d136e55e98b0">
<td class="memItemLeft">Item </td>
<td class="memItemRight"><a href="#ac59602391a913e476152d136e55e98b0"
class="el">pageStack</a></td>
</tr>
<tr id="r_a1a082ec63041be0d513e041a25878a65"
class="memitem:a1a082ec63041be0d513e041a25878a65">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a1a082ec63041be0d513e041a25878a65"
class="el">useLayers</a></td>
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
<tr id="r_a52ede9d9b9c72d397beef2d036616ced"
class="memitem:a52ede9d9b9c72d397beef2d036616ced">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a52ede9d9b9c72d397beef2d036616ced"
class="el">layerContainsPage</a> ()</td>
</tr>
<tr id="r_a39b385d0637fd635aa6534b1c12cb9f5"
class="memitem:a39b385d0637fd635aa6534b1c12cb9f5">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a39b385d0637fd635aa6534b1c12cb9f5"
class="el">pageItem</a> ()</td>
</tr>
<tr id="r_ac6646d4030864399e789d3e430e647ea"
class="memitem:ac6646d4030864399e789d3e430e647ea">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#ac6646d4030864399e789d3e430e647ea"
class="el">stackContainsPage</a> ()</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

An action used to load Pages coming from a common
<a href="classPagePool.html" class="el"
title="A pool of Page items.">PagePool</a> in a
<a href="classPageRow.html" class="el"
title="A row-based navigation model that can be used with a set of interlinked information pages.">PageRow</a>
or QtQuickControls2 StackView.

\qmltype <a href="classPagePoolAction.html" class="el"
title="An action used to load Pages coming from a common PagePool in a PageRow or QtQuickControls2 StackView...">PagePoolAction</a>
\inqmlmodule org.kde.kirigami \inherits
<a href="classAction.html" class="el"
title="An item that represents an abstract Action.">Action</a>

See also  
<a href="classPagePool.html" class="el"
title="A pool of Page items.">PagePool</a>

Definition at line
<a href="PagePoolAction_8qml_source.html#l00020" class="el">20</a> of
file <a href="PagePoolAction_8qml_source.html"
class="el">PagePoolAction.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="aa7cd5fec92c18c2aa65330e921de085a"></span>

## <span class="permalink">[◆ ](#aa7cd5fec92c18c2aa65330e921de085a)</span>basePage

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
<td class="memname">TPage PagePoolAction::basePage</td>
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

This property sets the page in the pageStack after which new pages will
be pushed.

\qmlproperty <a href="classPage.html" class="el"
title="A container for all the app pages.">Page</a> basePage

All pages present after the given basePage will be removed from the
pageStack

Definition at line
<a href="PagePoolAction_8qml_source.html#l00052" class="el">52</a> of
file <a href="PagePoolAction_8qml_source.html"
class="el">PagePoolAction.qml</a>.

</div>

</div>

<span id="a39c68cc2ba31b29e1f503be703be37a9"></span>

## <span class="permalink">[◆ ](#a39c68cc2ba31b29e1f503be703be37a9)</span>initialProperties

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
<td class="memname">var PagePoolAction::initialProperties</td>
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

This property holds a function that generate the property values for the
created page when it is pushed onto the Kirigami.PagePool.

Example usage: \qml Kirigami.PagePoolAction { text: i18n("Security")
icon.name: "security-low" page: Qt.resolvedUrl("Security.qml")
initialProperties: { return { room: root.room } } } \endqml

Definition at line
<a href="PagePoolAction_8qml_source.html#l00071" class="el">71</a> of
file <a href="PagePoolAction_8qml_source.html"
class="el">PagePoolAction.qml</a>.

</div>

</div>

<span id="a007ddf5d943c73205a64550f3ff8bc7c"></span>

## <span class="permalink">[◆ ](#a007ddf5d943c73205a64550f3ff8bc7c)</span>page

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
<td class="memname">string PagePoolAction::page</td>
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

This property holds the url or filename of the page that this action
will load.

Definition at line
<a href="PagePoolAction_8qml_source.html#l00026" class="el">26</a> of
file <a href="PagePoolAction_8qml_source.html"
class="el">PagePoolAction.qml</a>.

</div>

</div>

<span id="a24a00bceac6ab58e3bc24045143b08f2"></span>

## <span class="permalink">[◆ ](#a24a00bceac6ab58e3bc24045143b08f2)</span>pagePool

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
<td class="memname">KCPagePool PagePoolAction::pagePool</td>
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

This property holds the <a href="classPagePool.html" class="el"
title="A pool of Page items.">PagePool</a> object used by this
<a href="classPagePoolAction.html" class="el"
title="An action used to load Pages coming from a common PagePool in a PageRow or QtQuickControls2 StackView...">PagePoolAction</a>.

<a href="classPagePool.html" class="el"
title="A pool of Page items.">PagePool</a> will make sure only one
instance of the page identified by the page url will be created and
reused.

<a href="classPagePool.html" class="el"
title="A pool of Page items.">PagePool</a>'s lastLoaderUrl property will
be used to control the mutual exclusivity of the checked state of the
<a href="classPagePoolAction.html" class="el"
title="An action used to load Pages coming from a common PagePool in a PageRow or QtQuickControls2 StackView...">PagePoolAction</a>
instances sharing the same <a href="classPagePool.html" class="el"
title="A pool of Page items.">PagePool</a>.

Definition at line
<a href="PagePoolAction_8qml_source.html#l00035" class="el">35</a> of
file <a href="PagePoolAction_8qml_source.html"
class="el">PagePoolAction.qml</a>.

</div>

</div>

<span id="ac59602391a913e476152d136e55e98b0"></span>

## <span class="permalink">[◆ ](#ac59602391a913e476152d136e55e98b0)</span>pageStack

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
<td class="memname">Item PagePoolAction::pageStack</td>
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

The pageStack property accepts either a Kirigami.PageRow or a
QtQuickControls2 StackView; the component that will instantiate the
pages, which has to work with a stack logic.

Kirigami.PageRow is recommended, but will work with QtQuicControls2
StackView as well.

default: bound to <a href="classApplicationWindow.html" class="el"
title="A window that provides some basic features needed for all apps.">ApplicationWindow</a>'s
global pageStack, which is a <a href="classPageRow.html" class="el"
title="A row-based navigation model that can be used with a set of interlinked information pages.">PageRow</a>
by default

Definition at line
<a href="PagePoolAction_8qml_source.html#l00044" class="el">44</a> of
file <a href="PagePoolAction_8qml_source.html"
class="el">PagePoolAction.qml</a>.

</div>

</div>

<span id="a1a082ec63041be0d513e041a25878a65"></span>

## <span class="permalink">[◆ ](#a1a082ec63041be0d513e041a25878a65)</span>useLayers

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
<td class="memname">bool PagePoolAction::useLayers</td>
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

This property sets whether <a href="classPagePoolAction.html" class="el"
title="An action used to load Pages coming from a common PagePool in a PageRow or QtQuickControls2 StackView...">PagePoolAction</a>
will use the layers property implemented by the pageStack.

This is intended for use with <a href="classPageRow.html" class="el"
title="A row-based navigation model that can be used with a set of interlinked information pages.">PageRow</a>
layers to allow PagePoolActions to push context-specific pages onto the
layers stack.

default: `false`

Since  
5.70

Definition at line
<a href="PagePoolAction_8qml_source.html#l00083" class="el">83</a> of
file <a href="PagePoolAction_8qml_source.html"
class="el">PagePoolAction.qml</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a52ede9d9b9c72d397beef2d036616ced"></span>

## <span class="permalink">[◆ ](#a52ede9d9b9c72d397beef2d036616ced)</span>layerContainsPage()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| void PagePoolAction::layerContainsPage | ( | <span class="paramname"></span> | ) |  |

</div>

<div class="memdoc">

\qmlmethod bool <a href="#a52ede9d9b9c72d397beef2d036616ced"
class="el">PagePoolAction::layerContainsPage()</a> Returns `true` if the
page has been loaded and placed on `pageStack.layers` and useLayers is
true, otherwise returns `null`.

</div>

</div>

<span id="a39b385d0637fd635aa6534b1c12cb9f5"></span>

## <span class="permalink">[◆ ](#a39b385d0637fd635aa6534b1c12cb9f5)</span>pageItem()

<div class="memitem">

<div class="memproto">

|                               |     |                                 |     |     |
|-------------------------------|-----|---------------------------------|-----|-----|
| void PagePoolAction::pageItem | (   | <span class="paramname"></span> | )   |     |

</div>

<div class="memdoc">

\qmlmethod Item <a href="#a39b385d0637fd635aa6534b1c12cb9f5"
class="el">PagePoolAction::pageItem()</a>

Returns the page item held in the
<a href="classPagePool.html" class="el"
title="A pool of Page items.">PagePool</a> or null if it has not been
loaded yet.

</div>

</div>

<span id="ac6646d4030864399e789d3e430e647ea"></span>

## <span class="permalink">[◆ ](#ac6646d4030864399e789d3e430e647ea)</span>stackContainsPage()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| void PagePoolAction::stackContainsPage | ( | <span class="paramname"></span> | ) |  |

</div>

<div class="memdoc">

\qmlmethod bool <a href="#ac6646d4030864399e789d3e430e647ea"
class="el">PagePoolAction::stackContainsPage()</a>

Returns `true` if the page has been loaded and placed on the pageStack,
otherwise returns `null`.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="PagePoolAction_8qml_source.html"
  class="el">PagePoolAction.qml</a>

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
