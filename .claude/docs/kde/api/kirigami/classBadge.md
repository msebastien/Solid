<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# Badge

[Search for usage in LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=Badge)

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

Badge Class Reference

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
<tr id="r_a81cbf86d6be32a380f354bf18c952515"
class="memitem:a81cbf86d6be32a380f354bf18c952515">
<td class="memItemLeft">enum class  </td>
<td class="memItemRight"><strong>Type</strong> {
<strong>Information</strong> , <strong>Positive</strong> ,
<strong>Warning</strong> , <strong>Error</strong> }</td>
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
<tr id="r_a070a8fd489c21a47f230dec94637b111"
class="memitem:a070a8fd489c21a47f230dec94637b111">
<td class="memItemLeft">color </td>
<td class="memItemRight"><a href="#a070a8fd489c21a47f230dec94637b111"
class="el">customColor</a></td>
</tr>
<tr id="r_ad2456f1ad4c9e7823840aba90d5da6c2"
class="memitem:ad2456f1ad4c9e7823840aba90d5da6c2">
<td class="memItemLeft">color </td>
<td class="memItemRight"><a href="#ad2456f1ad4c9e7823840aba90d5da6c2"
class="el">customTextColor</a></td>
</tr>
<tr id="r_adb2ff2316ce83048dfa8a7ebade0b656"
class="memitem:adb2ff2316ce83048dfa8a7ebade0b656">
<td class="memItemLeft">PrimitivesIconPropertiesGroup </td>
<td class="memItemRight"><a href="#adb2ff2316ce83048dfa8a7ebade0b656"
class="el">icon</a></td>
</tr>
<tr id="r_a39e30515a7ccc2bf2dfa653560078601"
class="memitem:a39e30515a7ccc2bf2dfa653560078601">
<td class="memItemLeft">string </td>
<td class="memItemRight"><a href="#a39e30515a7ccc2bf2dfa653560078601"
class="el">text</a></td>
</tr>
<tr id="r_a6b9b5ccff45f8538d67d6c6a3c2bc041"
class="memitem:a6b9b5ccff45f8538d67d6c6a3c2bc041">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#a6b9b5ccff45f8538d67d6c6a3c2bc041"
class="el">type</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

A badge with a colored background.

\qmltype <a href="classBadge.html" class="el"
title="A badge with a colored background.">Badge</a> \inqmlmodule
org.kde.kirigami \inherits Control

Useful for badging something in an attention-getting way to indicate a
non-default status. Supports both text and an icon, both optional.

If the badge has no text or has single-line text, it will have a highly
rounded, pill-shaped appearance. Otherwise it will be a rounded
rectangle.

\qml import QtQuick import org.kde.kirigami as Kirigami

Row { spacing: Kirigami.Units.smallSpacing

Typical usage: Kirigami.Badge { text: i18nc("@info badge text", "New!")
type: Kirigami.Badge.Type.Positive }

Using as a number badge: Kirigami.Badge { text: "25" }

Using as a warning with a re-colored icon: Kirigami.Badge { icon.name:
"edit-bomb-symbolic" text: i18nc("@info badge text", "The computer is
about to explode") type: Kirigami.Badge.Type.Warning }

Using with a custom color and non-recolored icon: Kirigami.Badge {
icon.name: "applications-science" text: i18nc("@info badge text",
"Science") customColor: Kirigami.Theme.visitedLinkColor } } \endqml

Since  
6.25

Definition at line
<a href="controls_2Badge_8qml_source.html#l00012" class="el">12</a> of
file <a href="controls_2Badge_8qml_source.html"
class="el">controls/Badge.qml</a>.

</div>

<span id="doc-enum-members"></span>

## Member Enumeration Documentation

<span id="a81cbf86d6be32a380f354bf18c952515"></span>

## <span class="permalink">[◆ ](#a81cbf86d6be32a380f354bf18c952515)</span>Type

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
<td class="memname">enum class Badge::Type</td>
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
<a href="templates_2Badge_8qml_source.html#l00063" class="el">63</a> of
file <a href="templates_2Badge_8qml_source.html"
class="el">templates/Badge.qml</a>.

</div>

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a070a8fd489c21a47f230dec94637b111"></span>

## <span class="permalink">[◆ ](#a070a8fd489c21a47f230dec94637b111)</span>customColor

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
<td class="memname">color Badge::customColor</td>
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

\qmlproperty color customColor

When set, this property overrides the default background color that was
chosen by the implementation based on the `type` property.

The implementation should set a legible text color for whatever color is
chosen here. For maximum control over the text color, also set
`customTextColor`.

Since  
6.25

Definition at line
<a href="templates_2Badge_8qml_source.html#l00131" class="el">131</a> of
file <a href="templates_2Badge_8qml_source.html"
class="el">templates/Badge.qml</a>.

</div>

</div>

<span id="ad2456f1ad4c9e7823840aba90d5da6c2"></span>

## <span class="permalink">[◆ ](#ad2456f1ad4c9e7823840aba90d5da6c2)</span>customTextColor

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
<td class="memname">color Badge::customTextColor</td>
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

\qmlproperty color customTextColor

When set, this property overrides the default text color that was chosen
by the implementation based on the `type` or `customTextColor`
properties.

Since  
6.25

Definition at line
<a href="templates_2Badge_8qml_source.html#l00141" class="el">141</a> of
file <a href="templates_2Badge_8qml_source.html"
class="el">templates/Badge.qml</a>.

</div>

</div>

<span id="adb2ff2316ce83048dfa8a7ebade0b656"></span>

## <span class="permalink">[◆ ](#adb2ff2316ce83048dfa8a7ebade0b656)</span>icon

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
<td class="memname">PrimitivesIconPropertiesGroup Badge::icon</td>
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

\qmlproperty string icon.name \qmlproperty var icon.source \qmlproperty
color icon.color \qmlproperty real icon.width \qmlproperty real
icon.height \qmlproperty function icon.fromControlsIcon

This grouped property determines the appearance of the optional icon.

If you set the `color` property or pass an icon name ending in
"-symbolic", the icon will be masked and re-colored to match the text
color.

The default is to display no icon.

<div class="fragment">

</div>

grouped-properties

Definition at line
<a href="templates_2Badge_8qml_source.html#l00087" class="el">87</a> of
file <a href="templates_2Badge_8qml_source.html"
class="el">templates/Badge.qml</a>.

</div>

</div>

<span id="a39e30515a7ccc2bf2dfa653560078601"></span>

## <span class="permalink">[◆ ](#a39e30515a7ccc2bf2dfa653560078601)</span>text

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
<td class="memname">string Badge::text</td>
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

\qmlproperty string text

This property determines the label text in the badge. Long text will
wrap, but try to minimize text length anyway. The label is limited to
plain text.

The default value is an empty string, i.e. no text.

Since  
6.25

Definition at line
<a href="templates_2Badge_8qml_source.html#l00099" class="el">99</a> of
file <a href="templates_2Badge_8qml_source.html"
class="el">templates/Badge.qml</a>.

</div>

</div>

<span id="a6b9b5ccff45f8538d67d6c6a3c2bc041"></span>

## <span class="permalink">[◆ ](#a6b9b5ccff45f8538d67d6c6a3c2bc041)</span>type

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
<td class="memname">int Badge::type</td>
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

\qmlproperty enumeration
<a href="#a6b9b5ccff45f8538d67d6c6a3c2bc041" class="el">Badge::type</a>

This property holds the badge type, which affects the badge's default
background color.

One of \list

- Information
- Positive
- Warning
- Error \endlist

The default is Kirigami.Badge.Type.Information, which the implementation
should use to produce a soft blue background with the Breeze color
scheme.

Definition at line
<a href="templates_2Badge_8qml_source.html#l00118" class="el">118</a> of
file <a href="templates_2Badge_8qml_source.html"
class="el">templates/Badge.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="controls_2Badge_8qml_source.html"
  class="el">controls/Badge.qml</a>
- <a href="styles_2Material_2Badge_8qml_source.html"
  class="el">styles/Material/Badge.qml</a>
- <a href="templates_2Badge_8qml_source.html"
  class="el">templates/Badge.qml</a>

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
