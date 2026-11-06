<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# ListSectionHeader

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=ListSectionHeader)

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

ListSectionHeader Class Reference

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
<tr id="r_a7175852485a8f274a23f2523c97109fb"
class="memitem:a7175852485a8f274a23f2523c97109fb">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a7175852485a8f274a23f2523c97109fb"
class="el">label</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

A section delegate for the primitive ListView component.

\qmltype <a href="classListSectionHeader.html" class="el"
title="A section delegate for the primitive ListView component.">ListSectionHeader</a>
\inqmlmodule org.kde.kirigami

It's intended to make all listviews look coherent.

Any additional content items will be positioned in a row at the trailing
side of this component.

Example usage:

<div class="fragment">

<div class="line">

<span class="keyword">import</span> QtQuick

</div>

<div class="line">

import QtQuick.Controls as QQC2

</div>

<div class="line">

import org.kde.kirigami as Kirigami

</div>

<div class="line">

</div>

<div class="line">

ListView {

</div>

<div class="line">

section.delegate: Kirigami.ListSectionHeader {

</div>

<div class="line">

text: section

</div>

<div class="line">

</div>

<div class="line">

QQC2.Button {

</div>

<div class="line">

text: "Button 1"

</div>

<div class="line">

}

</div>

<div class="line">

QQC2.Button {

</div>

<div class="line">

text: <span class="stringliteral">"Button 2"</span>

</div>

<div class="line">

}

</div>

<div class="line">

}

</div>

<div class="line">

}

</div>

</div>

Definition at line
<a href="ListSectionHeader_8qml_source.html#l00043" class="el">43</a> of
file <a href="ListSectionHeader_8qml_source.html"
class="el">ListSectionHeader.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a7175852485a8f274a23f2523c97109fb"></span>

## <span class="permalink">[◆ ](#a7175852485a8f274a23f2523c97109fb)</span>label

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
<td class="memname">alias ListSectionHeader::label</td>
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

This property sets the text of the ListView's section header.

*string* label

**<a href="deprecated.html#_deprecated000001" class="el">Deprecated</a>**  
\[6.2\] Use base type's AbstractButton::text property directly

Definition at line
<a href="ListSectionHeader_8qml_source.html#l00052" class="el">52</a> of
file <a href="ListSectionHeader_8qml_source.html"
class="el">ListSectionHeader.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="ListSectionHeader_8qml_source.html"
  class="el">ListSectionHeader.qml</a>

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
