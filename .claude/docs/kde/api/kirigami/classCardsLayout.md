<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# CardsLayout

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=CardsLayout)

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

CardsLayout Class Reference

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
<tr id="r_a5bc0f090d93506813c9ed74bf1230756"
class="memitem:a5bc0f090d93506813c9ed74bf1230756">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#a5bc0f090d93506813c9ed74bf1230756"
class="el">maximumColumns</a></td>
</tr>
<tr id="r_ac2e12ced0558afd9f2107458f4130dd8"
class="memitem:ac2e12ced0558afd9f2107458f4130dd8">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#ac2e12ced0558afd9f2107458f4130dd8"
class="el">maximumColumnWidth</a></td>
</tr>
<tr id="r_aa5d80b49c306e8e6d297ea8d05df31b2"
class="memitem:aa5d80b49c306e8e6d297ea8d05df31b2">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#aa5d80b49c306e8e6d297ea8d05df31b2"
class="el">minimumColumnWidth</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

A GridLayout optimized for showing one or two columns of cards,
depending on the available space.

\qmltype <a href="classCardsLayout.html" class="el"
title="A GridLayout optimized for showing one or two columns of cards, depending on the available space.">CardsLayout</a>
\inqmlmodule org.kde.kirigami

It Should be used when the cards are not instantiated by a model or by a
model which has always very few items.

They are presented as a grid of two columns which will remain centered
if the application is really wide, or become a single column if there is
not enough space for two columns, such as a mobile phone screen.

A <a href="classCardsLayout.html" class="el"
title="A GridLayout optimized for showing one or two columns of cards, depending on the available space.">CardsLayout</a>
should always be contained within a ColumnLayout.

Since  
2.4

Definition at line
<a href="CardsLayout_8qml_source.html#l00028" class="el">28</a> of file
<a href="CardsLayout_8qml_source.html" class="el">CardsLayout.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a5bc0f090d93506813c9ed74bf1230756"></span>

## <span class="permalink">[◆ ](#a5bc0f090d93506813c9ed74bf1230756)</span>maximumColumns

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
<td class="memname">int CardsLayout::maximumColumns</td>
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

This property holds the maximum number of columns.

This layout will never lay out the items in more columns than
maximumColumns

default: 2

Since  
2.5

Definition at line
<a href="CardsLayout_8qml_source.html#l00039" class="el">39</a> of file
<a href="CardsLayout_8qml_source.html" class="el">CardsLayout.qml</a>.

</div>

</div>

<span id="ac2e12ced0558afd9f2107458f4130dd8"></span>

## <span class="permalink">[◆ ](#ac2e12ced0558afd9f2107458f4130dd8)</span>maximumColumnWidth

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
<td class="memname">int CardsLayout::maximumColumnWidth</td>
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

This property holds the maximum width the columns may have.

The cards will never become wider than this size; when the GridLayout is
wider than maximumColumnWidth, it will switch from one to two columns.

If the default needs to be overridden for some reason, it is advised to
express this unit as a multiple of Kirigami.Units.gridUnit.

default: 20 \* Kirigami.Units.gridUnit

Definition at line
<a href="CardsLayout_8qml_source.html#l00052" class="el">52</a> of file
<a href="CardsLayout_8qml_source.html" class="el">CardsLayout.qml</a>.

</div>

</div>

<span id="aa5d80b49c306e8e6d297ea8d05df31b2"></span>

## <span class="permalink">[◆ ](#aa5d80b49c306e8e6d297ea8d05df31b2)</span>minimumColumnWidth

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
<td class="memname">int CardsLayout::minimumColumnWidth</td>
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

This property holds the minimum width the columns may have.

The layout will try to dispose of items in a number of columns that will
respect this size constraint.

default: 12 \* Kirigami.Units.gridUnit

Since  
2.5

Definition at line
<a href="CardsLayout_8qml_source.html#l00063" class="el">63</a> of file
<a href="CardsLayout_8qml_source.html" class="el">CardsLayout.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="CardsLayout_8qml_source.html" class="el">CardsLayout.qml</a>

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
