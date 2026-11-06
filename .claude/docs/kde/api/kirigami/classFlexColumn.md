<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# FlexColumn

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=FlexColumn)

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

FlexColumn Class Reference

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
<tr id="r_a7263a8e34d60efc1cdee0f917119e043"
class="memitem:a7263a8e34d60efc1cdee0f917119e043">
<td class="memItemLeft">enum class  </td>
<td class="memItemRight"><strong>CrossAxis</strong> {
<strong>Left</strong> , <strong>Center</strong> , <strong>Right</strong>
}</td>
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
<tr id="r_aaaa3f24d60bf75e9b92e6ba68b52b14c"
class="memitem:aaaa3f24d60bf75e9b92e6ba68b52b14c">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#aaaa3f24d60bf75e9b92e6ba68b52b14c"
class="el">alignment</a></td>
</tr>
<tr id="r_a559895029d5eb65ec81db153c293ae65"
class="memitem:a559895029d5eb65ec81db153c293ae65">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a559895029d5eb65ec81db153c293ae65"
class="el">columnChildren</a></td>
</tr>
<tr id="r_a4ba8d27bfc58caa9936e886da0e72b43"
class="memitem:a4ba8d27bfc58caa9936e886da0e72b43">
<td class="memItemLeft">real </td>
<td class="memItemRight"><a href="#a4ba8d27bfc58caa9936e886da0e72b43"
class="el">innerWidth</a></td>
</tr>
<tr id="r_a9bf55e02b52acd52ea7b033913c5aa04"
class="memitem:a9bf55e02b52acd52ea7b033913c5aa04">
<td class="memItemLeft">real </td>
<td class="memItemRight"><a href="#a9bf55e02b52acd52ea7b033913c5aa04"
class="el">maximumWidth</a></td>
</tr>
<tr id="r_a963b54d643b163d89d7a7670594573b7"
class="memitem:a963b54d643b163d89d7a7670594573b7">
<td class="memItemLeft">real </td>
<td class="memItemRight"><a href="#a963b54d643b163d89d7a7670594573b7"
class="el">padding</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

<a href="classFlexColumn.html" class="el"
title="FlexColumn is a column that grows in width to a fixed cap.">FlexColumn</a>
is a column that grows in width to a fixed cap.

\qmltype <a href="classFlexColumn.html" class="el"
title="FlexColumn is a column that grows in width to a fixed cap.">FlexColumn</a>
\inqmlmodule org.kde.kirigami

Definition at line
<a href="FlexColumn_8qml_source.html#l00016" class="el">16</a> of file
<a href="FlexColumn_8qml_source.html" class="el">FlexColumn.qml</a>.

</div>

<span id="doc-enum-members"></span>

## Member Enumeration Documentation

<span id="a7263a8e34d60efc1cdee0f917119e043"></span>

## <span class="permalink">[◆ ](#a7263a8e34d60efc1cdee0f917119e043)</span>CrossAxis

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
<td class="memname">enum class FlexColumn::CrossAxis</td>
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

Definition at line
<a href="FlexColumn_8qml_source.html#l00052" class="el">52</a> of file
<a href="FlexColumn_8qml_source.html" class="el">FlexColumn.qml</a>.

</div>

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="aaaa3f24d60bf75e9b92e6ba68b52b14c"></span>

## <span class="permalink">[◆ ](#aaaa3f24d60bf75e9b92e6ba68b52b14c)</span>alignment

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
<td class="memname">int FlexColumn::alignment</td>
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

This property sets column's alignment when it hits its maximum width.

default: Qt.AlignHCenter \| Qt.AlignTop

See also  
Qt.Alignment

Definition at line
<a href="FlexColumn_8qml_source.html#l00043" class="el">43</a> of file
<a href="FlexColumn_8qml_source.html" class="el">FlexColumn.qml</a>.

</div>

</div>

<span id="a559895029d5eb65ec81db153c293ae65"></span>

## <span class="permalink">[◆ ](#a559895029d5eb65ec81db153c293ae65)</span>columnChildren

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
<td class="memname">alias FlexColumn::columnChildren</td>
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

Remarks  
This is the default property

Definition at line
<a href="FlexColumn_8qml_source.html#l00020" class="el">20</a> of file
<a href="FlexColumn_8qml_source.html" class="el">FlexColumn.qml</a>.

</div>

</div>

<span id="a4ba8d27bfc58caa9936e886da0e72b43"></span>

## <span class="permalink">[◆ ](#a4ba8d27bfc58caa9936e886da0e72b43)</span>innerWidth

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
<td class="memname">real FlexColumn::innerWidth</td>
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

This property holds the inner column's width.

Definition at line
<a href="FlexColumn_8qml_source.html#l00047" class="el">47</a> of file
<a href="FlexColumn_8qml_source.html" class="el">FlexColumn.qml</a>.

</div>

</div>

<span id="a9bf55e02b52acd52ea7b033913c5aa04"></span>

## <span class="permalink">[◆ ](#a9bf55e02b52acd52ea7b033913c5aa04)</span>maximumWidth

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
<td class="memname">real FlexColumn::maximumWidth</td>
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

This property holds maximum column width.

default: Kirigami.Units.gridUnit \* 50

Definition at line
<a href="FlexColumn_8qml_source.html#l00035" class="el">35</a> of file
<a href="FlexColumn_8qml_source.html" class="el">FlexColumn.qml</a>.

</div>

</div>

<span id="a963b54d643b163d89d7a7670594573b7"></span>

## <span class="permalink">[◆ ](#a963b54d643b163d89d7a7670594573b7)</span>padding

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
<td class="memname">real FlexColumn::padding</td>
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

This property holds the column's offset from the cross axis.

Note that padding is applied on both sides when the column is aligned to
a centered cross axis.

default: Kirigami.Units.largeSpacing

Definition at line
<a href="FlexColumn_8qml_source.html#l00029" class="el">29</a> of file
<a href="FlexColumn_8qml_source.html" class="el">FlexColumn.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="FlexColumn_8qml_source.html" class="el">FlexColumn.qml</a>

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
