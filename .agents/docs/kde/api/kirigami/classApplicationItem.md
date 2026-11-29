<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# ApplicationItem

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=ApplicationItem)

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

ApplicationItem Class Reference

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
<tr id="r_ab57daa0fc52b535e8a812732d3a56bc9"
class="memitem:ab57daa0fc52b535e8a812732d3a56bc9">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#ab57daa0fc52b535e8a812732d3a56bc9"
class="el">pageStack</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

An item that provides the features of
<a href="classApplicationWindow.html" class="el"
title="A window that provides some basic features needed for all apps.">ApplicationWindow</a>
without the window itself.

\qmltype <a href="classApplicationItem.html" class="el"
title="An item that provides the features of ApplicationWindow without the window itself.">ApplicationItem</a>
\inqmlmodule org.kde.kirigami \inherits
<a href="classAbstractApplicationItem.html" class="el"
title="An item that provides the features of AbstractApplicationWindow without the window itself.">AbstractApplicationItem</a>

This allows embedding into a larger application. It's based around the
<a href="classPageRow.html" class="el"
title="A row-based navigation model that can be used with a set of interlinked information pages.">PageRow</a>
component that allows adding/removing of pages.

Example usage:

<div class="fragment">

<div class="line">

<span class="keyword">import</span> org.kde.kirigami as Kirigami

</div>

<div class="line">

</div>

<div class="line">

Kirigami.ApplicationItem {

</div>

<div class="line">

globalDrawer: Kirigami.GlobalDrawer {

</div>

<div class="line">

actions: \[

</div>

<div class="line">

Kirigami.Action {

</div>

<div class="line">

text: "View"

</div>

<div class="line">

icon.name: <span class="stringliteral">"view-list-icons"</span>

</div>

<div class="line">

Kirigami.Action {

</div>

<div class="line">

text: <span class="stringliteral">"action 1"</span>

</div>

<div class="line">

}

</div>

<div class="line">

Kirigami.Action {

</div>

<div class="line">

text: <span class="stringliteral">"action 2"</span>

</div>

<div class="line">

}

</div>

<div class="line">

Kirigami.Action {

</div>

<div class="line">

text: <span class="stringliteral">"action 3"</span>

</div>

<div class="line">

}

</div>

<div class="line">

},

</div>

<div class="line">

Kirigami.Action {

</div>

<div class="line">

text: <span class="stringliteral">"Sync"</span>

</div>

<div class="line">

icon.name: <span class="stringliteral">"folder-sync"</span>

</div>

<div class="line">

}

</div>

<div class="line">

\]

</div>

<div class="line">

}

</div>

<div class="line">

</div>

<div class="line">

contextDrawer: Kirigami.ContextDrawer {

</div>

<div class="line">

id: contextDrawer

</div>

<div class="line">

}

</div>

<div class="line">

</div>

<div class="line">

<a href="#ab57daa0fc52b535e8a812732d3a56bc9"
class="code hl_property">pageStack</a>.initialPage: Kirigami.Page {

</div>

<div class="line">

mainAction: Kirigami.Action {

</div>

<div class="line">

icon.name: <span class="stringliteral">"edit"</span>

</div>

<div class="line">

onTriggered: {

</div>

<div class="line">

<span class="comment">// do stuff</span>

</div>

<div class="line">

}

</div>

<div class="line">

}

</div>

<div class="line">

contextualActions: \[

</div>

<div class="line">

Kirigami.Action {

</div>

<div class="line">

icon.name: <span class="stringliteral">"edit"</span>

</div>

<div class="line">

text: <span class="stringliteral">"Action text"</span>

</div>

<div class="line">

onTriggered: {

</div>

<div class="line">

<span class="comment">// do stuff</span>

</div>

<div class="line">

}

</div>

<div class="line">

},

</div>

<div class="line">

Kirigami.Action {

</div>

<div class="line">

icon.name: <span class="stringliteral">"edit"</span>

</div>

<div class="line">

text: <span class="stringliteral">"Action text"</span>

</div>

<div class="line">

onTriggered: {

</div>

<div class="line">

<span class="comment">// do stuff</span>

</div>

<div class="line">

}

</div>

<div class="line">

}

</div>

<div class="line">

\]

</div>

<div class="line">

<span class="comment">// ...</span>

</div>

<div class="line">

}

</div>

<div class="line">

}

</div>

<div id="aclassApplicationItem_html_ab57daa0fc52b535e8a812732d3a56bc9"
class="ttc">

<div class="ttname">

[ApplicationItem::pageStack](#ab57daa0fc52b535e8a812732d3a56bc9)

</div>

<div class="ttdeci">

alias pageStack

</div>

<div class="ttdoc">

This property holds the PageRow used to allocate the pages and manage
the transitions between them.

</div>

<div class="ttdef">

**Definition**
[ApplicationItem.qml:92](ApplicationItem_8qml_source.html#l00092)

</div>

</div>

</div>

Definition at line
<a href="ApplicationItem_8qml_source.html#l00078" class="el">78</a> of
file <a href="ApplicationItem_8qml_source.html"
class="el">ApplicationItem.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="ab57daa0fc52b535e8a812732d3a56bc9"></span>

## <span class="permalink">[◆ ](#ab57daa0fc52b535e8a812732d3a56bc9)</span>pageStack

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
<td class="memname">alias ApplicationItem::pageStack</td>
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

This property holds the <a href="classPageRow.html" class="el"
title="A row-based navigation model that can be used with a set of interlinked information pages.">PageRow</a>
used to allocate the pages and manage the transitions between them.

\qmlproperty <a href="classPageRow.html" class="el"
title="A row-based navigation model that can be used with a set of interlinked information pages.">PageRow</a>
<a href="#ab57daa0fc52b535e8a812732d3a56bc9" class="el"
title="This property holds the PageRow used to allocate the pages and manage the transitions between them.">ApplicationItem::pageStack</a>

It's using a <a href="classPageRow.html" class="el"
title="A row-based navigation model that can be used with a set of interlinked information pages.">PageRow</a>,
while having the same API as PageStack, it positions the pages as
adjacent columns, with as many columns as can fit in the screen. An
handheld device would usually have a single fullscreen column, a tablet
device would have many tiled columns.

Remarks  
This property is read-only

Definition at line
<a href="ApplicationItem_8qml_source.html#l00092" class="el">92</a> of
file <a href="ApplicationItem_8qml_source.html"
class="el">ApplicationItem.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="ApplicationItem_8qml_source.html"
  class="el">ApplicationItem.qml</a>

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
