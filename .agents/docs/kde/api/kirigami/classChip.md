<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# Chip

[Search for usage in LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=Chip)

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

Chip Class Reference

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
<tr id="r_a52d1f981b391bed04cbf0df6cf56186e"
class="memitem:a52d1f981b391bed04cbf0df6cf56186e">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a52d1f981b391bed04cbf0df6cf56186e"
class="el">closable</a></td>
</tr>
<tr id="r_a62da1517deb7cde4498aef5e9a7b2dcb"
class="memitem:a62da1517deb7cde4498aef5e9a7b2dcb">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a62da1517deb7cde4498aef5e9a7b2dcb"
class="el">iconMask</a></td>
</tr>
<tr id="r_ab5cc3dbc921c9368aeebc58aaf005279"
class="memitem:ab5cc3dbc921c9368aeebc58aaf005279">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#ab5cc3dbc921c9368aeebc58aaf005279"
class="el">interactive</a></td>
</tr>
<tr id="r_ade62db5eb5b873131cfe47974b7f7d9a"
class="memitem:ade62db5eb5b873131cfe47974b7f7d9a">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#ade62db5eb5b873131cfe47974b7f7d9a"
class="el">labelItem</a></td>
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
<tr id="r_a7cea992df440dd10c6a62b619bfc7128"
class="memitem:a7cea992df440dd10c6a62b619bfc7128">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a7cea992df440dd10c6a62b619bfc7128"
class="el">removed</a> ()</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

A compact element that represents an attribute, action, or filter.

\qmltype <a href="classChip.html" class="el"
title="A compact element that represents an attribute, action, or filter.">Chip</a>
\inqmlmodule org.kde.kirigami \inherits AbstractButton

Should be used in a group of multiple elements. e.g when displaying tags
in a image viewer.

Example usage:

\qml import QtQuick import org.kde.kirigami as Kirigami

Flow { spacing: Kirigami.Units.largeSpacing

ListModel { id: chipsModel ListElement { text: "One"; closable: true }
ListElement { text: "Two"; closable: true } ListElement { text: "Info
One"; closable: false; interactive: false } ListElement { text: "Info
Two"; closable: false; interactive: false } ListElement { text: "Option
One"; closable: false; interactive: true } ListElement { text: "Option
Two"; closable: false; interactive: true } }

Repeater { model: chipsModel

Kirigami.Chip { required property var model

text: model.text icon.name: "tag-symbolic" closable: model.closable
interactive: model.interactive onClicked: { ... } onRemoved: { ... } } }
} \endqml

Since  
2.19

Definition at line
<a href="controls_2Chip_8qml_source.html#l00009" class="el">9</a> of
file <a href="controls_2Chip_8qml_source.html"
class="el">controls/Chip.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a52d1f981b391bed04cbf0df6cf56186e"></span>

## <span class="permalink">[◆ ](#a52d1f981b391bed04cbf0df6cf56186e)</span>closable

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
<td class="memname">bool Chip::closable</td>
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

This property holds the label item; used for accessing the usual Text
properties.

\qmlproperty Label Chip::labelItem

This property holds whether or not to display a close button.

default: `true`

Definition at line
<a href="templates_2Chip_8qml_source.html#l00070" class="el">70</a> of
file <a href="templates_2Chip_8qml_source.html"
class="el">templates/Chip.qml</a>.

</div>

</div>

<span id="a62da1517deb7cde4498aef5e9a7b2dcb"></span>

## <span class="permalink">[◆ ](#a62da1517deb7cde4498aef5e9a7b2dcb)</span>iconMask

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
<td class="memname">bool Chip::iconMask</td>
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

This property holds whether the icon should be masked or not. This
controls the Kirigami.Icon.isMask property.

default: `false`

Definition at line
<a href="templates_2Chip_8qml_source.html#l00076" class="el">76</a> of
file <a href="templates_2Chip_8qml_source.html"
class="el">templates/Chip.qml</a>.

</div>

</div>

<span id="ab5cc3dbc921c9368aeebc58aaf005279"></span>

## <span class="permalink">[◆ ](#ab5cc3dbc921c9368aeebc58aaf005279)</span>interactive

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
<td class="memname">bool Chip::interactive</td>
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

This property holds whether the <a href="classChip.html" class="el"
title="A compact element that represents an attribute, action, or filter.">Chip</a>
should react to input or not. If set to false, click and hover events
will be ignored.

default: `true`

Definition at line
<a href="templates_2Chip_8qml_source.html#l00082" class="el">82</a> of
file <a href="templates_2Chip_8qml_source.html"
class="el">templates/Chip.qml</a>.

</div>

</div>

<span id="ade62db5eb5b873131cfe47974b7f7d9a"></span>

## <span class="permalink">[◆ ](#ade62db5eb5b873131cfe47974b7f7d9a)</span>labelItem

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
<td class="memname">alias Chip::labelItem</td>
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

Definition at line
<a href="controls_2Chip_8qml_source.html#l00017" class="el">17</a> of
file <a href="controls_2Chip_8qml_source.html"
class="el">controls/Chip.qml</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a7cea992df440dd10c6a62b619bfc7128"></span>

## <span class="permalink">[◆ ](#a7cea992df440dd10c6a62b619bfc7128)</span>removed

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
<td class="memname">void Chip::removed</td>
<td>(</td>
<td class="paramname"><span class="paramname"><em></em></span></td>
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

This signal is emitted when the close button has been clicked.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="controls_2Chip_8qml_source.html"
  class="el">controls/Chip.qml</a>
- <a href="templates_2Chip_8qml_source.html"
  class="el">templates/Chip.qml</a>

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
