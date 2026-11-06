<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# InlineViewHeader

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=InlineViewHeader)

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

InlineViewHeader Class Reference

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
<tr id="r_a50330a66b583f87906492cf86b615d4c"
class="memitem:a50330a66b583f87906492cf86b615d4c">
<td class="memItemLeft">listTAction </td>
<td class="memItemRight"><a href="#a50330a66b583f87906492cf86b615d4c"
class="el">actions</a></td>
</tr>
<tr id="r_a3dbcfee15348f8237489d6a9fd1fa281"
class="memitem:a3dbcfee15348f8237489d6a9fd1fa281">
<td class="memItemLeft">string </td>
<td class="memItemRight"><a href="#a3dbcfee15348f8237489d6a9fd1fa281"
class="el">text</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

A fancy inline view header showing a title and optional actions.

\qmltype <a href="classInlineViewHeader.html" class="el"
title="A fancy inline view header showing a title and optional actions.">InlineViewHeader</a>
\inqmlmodule org.kde.kirigami \inherits ToolBar

Designed to be set as the header: property of a ListView or GridView,
this component provides a fancy inline header suitable for explaining
the contents of its view to the user in an attractive and standardized
way.

Actions globally relevant to the view can be defined using the \l
actions property. They will appear on the trailing side of the header as
buttons, and collapse into an overflow menu when there isn't room to
show them all.

The width property must be manually set to the parent view's width.

Example usage:

<div class="fragment">

<div class="line">

<span class="keyword">import</span> org.kde.kirigami as Kirigami

</div>

<div class="line">

</div>

<div class="line">

ListView {

</div>

<div class="line">

id: listView

</div>

<div class="line">

</div>

<div class="line">

headerPositioning: ListView.OverlayHeader

</div>

<div class="line">

header: InlineViewHeader {

</div>

<div class="line">

width: listView.width

</div>

<div class="line">

text: "My amazing view"

</div>

<div class="line">

<a href="#a50330a66b583f87906492cf86b615d4c"
class="code hl_property">actions</a>: \[

</div>

<div class="line">

Kirigami.Action {

</div>

<div class="line">

icon.name: <span class="stringliteral">"list-add-symbolic"</span>

</div>

<div class="line">

<a href="#a3dbcfee15348f8237489d6a9fd1fa281"
class="code hl_property">text</a>: <span class="stringliteral">"Add
item"</span>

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

}

</div>

<div class="line">

</div>

<div class="line">

model: \[...\]

</div>

<div class="line">

delegate: \[...\]

</div>

<div class="line">

}

</div>

<div id="aclassInlineViewHeader_html_a3dbcfee15348f8237489d6a9fd1fa281"
class="ttc">

<div class="ttname">

[InlineViewHeader::text](#a3dbcfee15348f8237489d6a9fd1fa281)

</div>

<div class="ttdeci">

string text

</div>

<div class="ttdoc">

This property holds the title text.

</div>

<div class="ttdef">

**Definition**
[templates/InlineViewHeader.qml:58](templates_2InlineViewHeader_8qml_source.html#l00058)

</div>

</div>

<div id="aclassInlineViewHeader_html_a50330a66b583f87906492cf86b615d4c"
class="ttc">

<div class="ttname">

[InlineViewHeader::actions](#a50330a66b583f87906492cf86b615d4c)

</div>

<div class="ttdeci">

listTAction actions

</div>

<div class="ttdef">

**Definition**
[templates/InlineViewHeader.qml:66](templates_2InlineViewHeader_8qml_source.html#l00066)

</div>

</div>

</div>

Definition at line
<a href="controls_2InlineViewHeader_8qml_source.html#l00013"
class="el">13</a> of file
<a href="controls_2InlineViewHeader_8qml_source.html"
class="el">controls/InlineViewHeader.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a50330a66b583f87906492cf86b615d4c"></span>

## <span class="permalink">[◆ ](#a50330a66b583f87906492cf86b615d4c)</span>actions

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
<td class="memname">listTAction InlineViewHeader::actions</td>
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

\qmlproperty list\<Action\> <a href="#a50330a66b583f87906492cf86b615d4c"
class="el">InlineViewHeader::actions</a>

This property holds the list of actions to show on the header. Actions
are added from left to right. If more actions are set than can fit, an
overflow menu is provided.

Definition at line
<a href="templates_2InlineViewHeader_8qml_source.html#l00066"
class="el">66</a> of file
<a href="templates_2InlineViewHeader_8qml_source.html"
class="el">templates/InlineViewHeader.qml</a>.

</div>

</div>

<span id="a3dbcfee15348f8237489d6a9fd1fa281"></span>

## <span class="permalink">[◆ ](#a3dbcfee15348f8237489d6a9fd1fa281)</span>text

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
<td class="memname">string InlineViewHeader::text</td>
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

This property holds the title text.

Definition at line
<a href="templates_2InlineViewHeader_8qml_source.html#l00058"
class="el">58</a> of file
<a href="templates_2InlineViewHeader_8qml_source.html"
class="el">templates/InlineViewHeader.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="controls_2InlineViewHeader_8qml_source.html"
  class="el">controls/InlineViewHeader.qml</a>
- <a href="templates_2InlineViewHeader_8qml_source.html"
  class="el">templates/InlineViewHeader.qml</a>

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
