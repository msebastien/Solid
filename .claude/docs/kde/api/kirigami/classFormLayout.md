<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# FormLayout

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=FormLayout)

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

FormLayout Class Reference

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
<tr id="r_a4de05de0a130907d8a495ca92457ce62"
class="memitem:a4de05de0a130907d8a495ca92457ce62">
<td class="memItemLeft">KirigamiControlsScrollablePage </td>
<td class="memItemRight"><a href="#a4de05de0a130907d8a495ca92457ce62"
class="el">scrollablePage</a></td>
</tr>
<tr id="r_a0909bc18b1d8e661ab8343fe6aaaffc2"
class="memitem:a0909bc18b1d8e661ab8343fe6aaaffc2">
<td class="memItemLeft">list&lt; Item &gt; </td>
<td class="memItemRight"><a href="#a0909bc18b1d8e661ab8343fe6aaaffc2"
class="el">twinFormLayouts</a></td>
</tr>
<tr id="r_a29acfe57de3fd75b770d4aa4293be9c4"
class="memitem:a29acfe57de3fd75b770d4aa4293be9c4">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a29acfe57de3fd75b770d4aa4293be9c4"
class="el">wideMode</a></td>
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
<tr id="r_a102871f8e9b8db96886152f90b948566"
class="memitem:a102871f8e9b8db96886152f90b948566">
<td class="memItemLeft"><span
id="a102871f8e9b8db96886152f90b948566"></span> void </td>
<td class="memItemRight"><strong>ensureVisible</strong> (Item item)</td>
</tr>
<tr id="r_a11c8f88efe19e515dbd7a851a285dfc4"
class="memitem:a11c8f88efe19e515dbd7a851a285dfc4">
<td class="memItemLeft"><span
id="a11c8f88efe19e515dbd7a851a285dfc4"></span> void </td>
<td class="memItemRight"><strong>findAncestor</strong> (Item item, var
predicate)</td>
</tr>
<tr id="r_a952849090b60019c8cb64b4fc229421e"
class="memitem:a952849090b60019c8cb64b4fc229421e">
<td class="memItemLeft"><span
id="a952849090b60019c8cb64b4fc229421e"></span> void </td>
<td class="memItemRight"><strong>relayout</strong> ()</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

The base class for <a href="classForm.html" class="el"
title="The base class for Form conforming to the Kirigami Human Interface Guidelines.">Form</a>
layouts conforming to the Kirigami Human Interface Guidelines.

\qmltype <a href="classFormLayout.html" class="el"
title="The base class for Form layouts conforming to the Kirigami Human Interface Guidelines.">FormLayout</a>
\inqmlmodule org.kde.kirigami.layouts

The layout consists of two columns: the left column contains only
right-aligned labels provided by a FormData attached property, the right
column contains left-aligned child types.

Child types can be sectioned using an QtQuick.Item or Kirigami.Separator
with a FormData attached property, see
<a href="classFormLayoutAttached.html#aaf2c3dc4d250291feaa2572e4e1488e1"
class="el">FormLayoutAttached::isSection</a> for details.

Example usage: \qml import QtQuick.Controls as QQC2 import
org.kde.kirigami as Kirigami

Kirigami.FormLayout { QQC2.TextField { Kirigami.FormData.label: "Label:"
} Kirigami.Separator { Kirigami.FormData.label: "Section Title"
Kirigami.FormData.isSection: true } QQC2.TextField {
Kirigami.FormData.label: "Label:" } QQC2.TextField { } } \endqml

See also  
FormData

<!-- -->

Since  
2.3

Definition at line
<a href="FormLayout_8qml_source.html#l00053" class="el">53</a> of file
<a href="FormLayout_8qml_source.html" class="el">FormLayout.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a4de05de0a130907d8a495ca92457ce62"></span>

## <span class="permalink">[◆ ](#a4de05de0a130907d8a495ca92457ce62)</span>scrollablePage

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
<td class="memname">KirigamiControlsScrollablePage
FormLayout::scrollablePage</td>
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
<a href="FormLayout_8qml_source.html#l00083" class="el">83</a> of file
<a href="FormLayout_8qml_source.html" class="el">FormLayout.qml</a>.

</div>

</div>

<span id="a0909bc18b1d8e661ab8343fe6aaaffc2"></span>

## <span class="permalink">[◆ ](#a0909bc18b1d8e661ab8343fe6aaaffc2)</span>twinFormLayouts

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
<td class="memname">list&lt;Item&gt; FormLayout::twinFormLayouts</td>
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

If for some implementation reason multiple FormLayouts have to appear on
the same page, they can have each other in twinFormLayouts, so they will
vertically align with each other perfectly

Since  
5.53

Definition at line
<a href="FormLayout_8qml_source.html#l00077" class="el">77</a> of file
<a href="FormLayout_8qml_source.html" class="el">FormLayout.qml</a>.

</div>

</div>

<span id="a29acfe57de3fd75b770d4aa4293be9c4"></span>

## <span class="permalink">[◆ ](#a29acfe57de3fd75b770d4aa4293be9c4)</span>wideMode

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
<td class="memname">bool FormLayout::wideMode</td>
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

This property tells whether the form layout is in wide mode.

If true, the layout will be optimized for a wide screen, such as a
desktop machine (the labels will be on a left column, the fields on a
right column beside it), if false (such as on a phone) everything is
laid out in a single column.

By default this property automatically adjusts the layout if there is
enough screen space.

Set this to `true` for a convergent design, set this to `false` for a
mobile-only design.

Definition at line
<a href="FormLayout_8qml_source.html#l00069" class="el">69</a> of file
<a href="FormLayout_8qml_source.html" class="el">FormLayout.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="FormLayout_8qml_source.html" class="el">FormLayout.qml</a>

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
