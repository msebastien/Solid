<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# Heading

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=Heading)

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

Heading Class Reference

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
<td colspan="2"><h2 id="header-pub-types" class="groupheader"><span
id="pub-types"></span> Public Types</h2></td>
</tr>
<tr id="r_a58dcdcbaa694ec8b177af747a1c9263b"
class="memitem:a58dcdcbaa694ec8b177af747a1c9263b">
<td class="memItemLeft">enum class  </td>
<td class="memItemRight"><a href="#a58dcdcbaa694ec8b177af747a1c9263b"
class="el">Type</a> { <strong>Normal</strong> , <strong>Primary</strong>
, <strong>Secondary</strong> }</td>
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
<td colspan="2"><h2 id="header-properties" class="groupheader"><span
id="properties"></span> Properties</h2></td>
</tr>
<tr id="r_a71f89c7dba2d3cd9159aba8583a5e5f7"
class="memitem:a71f89c7dba2d3cd9159aba8583a5e5f7">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#a71f89c7dba2d3cd9159aba8583a5e5f7"
class="el">level</a></td>
</tr>
<tr id="r_aad0b3b60fc153728c81c94e33fab0e77"
class="memitem:aad0b3b60fc153728c81c94e33fab0e77">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#aad0b3b60fc153728c81c94e33fab0e77"
class="el">type</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

A pre-formatted label used for titles and section headers.

\qmltype <a href="classHeading.html" class="el"
title="A pre-formatted label used for titles and section headers.">Heading</a>
\inqmlmodule org.kde.kirigami

Use this component for titles and section headers. The characteristics
of the text will be automatically set according to the `Kirigami.Theme`.

The most important property is \l text; use this to set the heading text
to be displayed.

Example usage:

<div class="fragment">

<div class="line">

<span class="keyword">import</span> QtQuick.Layouts

</div>

<div class="line">

import QtQuick.Controls as QQC2

</div>

<div class="line">

import org.kde.kirigami as Kirigami

</div>

<div class="line">

\[...\]

</div>

<div class="line">

ColumnLayout {

</div>

<div class="line">

spacing: 0

</div>

<div class="line">

</div>

<div class="line">

Kirigami.Heading {

</div>

<div class="line">

Layout.fillWidth: true

</div>

<div class="line">

wrapMode: Text.Wrap

</div>

<div class="line">

text: "Apples in the sunlight"

</div>

<div class="line">

<a href="#a71f89c7dba2d3cd9159aba8583a5e5f7"
class="code hl_property">level</a>: 2

</div>

<div class="line">

}

</div>

<div class="line">

QQC2.Label {

</div>

<div class="line">

Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

wrapMode: Text.Wrap

</div>

<div class="line">

text: <span class="stringliteral">"And this is why apples are amazing:
let me tell you a story about this one time I was napping below a
tree…"</span>

</div>

<div class="line">

}

</div>

<div class="line">

\[...\]

</div>

<div class="line">

}

</div>

<div id="aclassHeading_html_a71f89c7dba2d3cd9159aba8583a5e5f7"
class="ttc">

<div class="ttname">

[Heading::level](#a71f89c7dba2d3cd9159aba8583a5e5f7)

</div>

<div class="ttdeci">

int level

</div>

<div class="ttdoc">

This property holds the level of the heading, which determines its size.

</div>

<div class="ttdef">

**Definition**
[templates/Heading.qml:57](templates_2Heading_8qml_source.html#l00057)

</div>

</div>

</div>

Definition at line
<a href="controls_2Heading_8qml_source.html#l00009" class="el">9</a> of
file <a href="controls_2Heading_8qml_source.html"
class="el">controls/Heading.qml</a>.

</div>

<span id="doc-enum-members"></span>

## Member Enumeration Documentation

<span id="a58dcdcbaa694ec8b177af747a1c9263b"></span>

## <span class="permalink">[◆ ](#a58dcdcbaa694ec8b177af747a1c9263b)</span>Type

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
<td class="memname">enum class <a
href="#a58dcdcbaa694ec8b177af747a1c9263b"
class="el">Heading::Type</a></td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel strong">strong</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

This enumeration defines heading types.

This enum helps with heading visibility (making it less or more
important).

Definition at line
<a href="templates_2Heading_8qml_source.html#l00063" class="el">63</a>
of file <a href="templates_2Heading_8qml_source.html"
class="el">templates/Heading.qml</a>.

</div>

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a71f89c7dba2d3cd9159aba8583a5e5f7"></span>

## <span class="permalink">[◆ ](#a71f89c7dba2d3cd9159aba8583a5e5f7)</span>level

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
<td class="memname">int Heading::level</td>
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

This property holds the level of the heading, which determines its size.

This property holds the level, which determines how large the header is.

Acceptable values range from 1 (big) to 5 (small).

default: 1

Definition at line
<a href="templates_2Heading_8qml_source.html#l00057" class="el">57</a>
of file <a href="templates_2Heading_8qml_source.html"
class="el">templates/Heading.qml</a>.

</div>

</div>

<span id="aad0b3b60fc153728c81c94e33fab0e77"></span>

## <span class="permalink">[◆ ](#aad0b3b60fc153728c81c94e33fab0e77)</span>type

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
<td class="memname">int Heading::type</td>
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

This property holds the heading type.

\qmlproperty enumeration
<a href="#aad0b3b60fc153728c81c94e33fab0e77" class="el"
title="This property holds the heading type.">Heading::type</a>

The type of heading. This can be: \list

- Kirigami.Heading.Type.Normal: Create a normal heading.
- Kirigami.Heading.Type.Primary: Makes the heading more prominent.
  Useful when making the heading bigger is not enough.
- Kirigami.Heading.Type.Secondary: Makes the heading less prominent.
  Useful when an heading is for a less important section in an
  application. \endlist

default: Kirigami.Heading.Type.Normal

Since  
5.82

Definition at line
<a href="templates_2Heading_8qml_source.html#l00085" class="el">85</a>
of file <a href="templates_2Heading_8qml_source.html"
class="el">templates/Heading.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="controls_2Heading_8qml_source.html"
  class="el">controls/Heading.qml</a>
- <a href="templates_2Heading_8qml_source.html"
  class="el">templates/Heading.qml</a>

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
