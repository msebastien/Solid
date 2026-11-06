<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# FormGroup

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=FormGroup)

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

FormGroup Class Reference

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
<tr id="r_a3a1ec00c77b987419626bca930c373dc"
class="memitem:a3a1ec00c77b987419626bca930c373dc">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a3a1ec00c77b987419626bca930c373dc"
class="el">entries</a></td>
</tr>
<tr id="r_ade23eb963606f21ae6eb0c48e648934a"
class="memitem:ade23eb963606f21ae6eb0c48e648934a">
<td class="memItemLeft">string </td>
<td class="memItemRight"><a href="#ade23eb963606f21ae6eb0c48e648934a"
class="el">title</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

The container class that identifies a container of related controls in a
form.

\qmltype <a href="classFormGroup.html" class="el"
title="The container class that identifies a container of related controls in a form.">FormGroup</a>
\inqmlmodule org.kde.kirigami.forms

This element should always be positioned in a
<a href="classForm.html" class="el"
title="The base class for Form conforming to the Kirigami Human Interface Guidelines.">Form</a>.
It is used to group together related form controls, to separate
different settings categories. Every form should always have at least
one <a href="classFormGroup.html" class="el"
title="The container class that identifies a container of related controls in a form.">FormGroup</a>.

A <a href="classFormGroup.html" class="el"
title="The container class that identifies a container of related controls in a form.">FormGroup</a>
should contain only elements of type
<a href="classFormEntry.html" class="el"
title="The base type of all Form entries.">FormEntry</a> or
<a href="classFormSeparator.html" class="el"
title="An item used to separate entries within a FormGroup.">FormSeparator</a>
(or derivates)

Example usage: \qml import QtQuick.Controls as QQC import
org.kde.kirigami as Kirigami

Kirigami.Form { Kirigami.FormGroup { title: "Global Settings"
Kirigami.FormEntry { contentItem: QQC.CheckBox { text: "Show Sidebar" }
} Kirigami.FormEntry { contentItem: QQC.CheckBox { text: "Auto Save" } }
} Kirigami.FormGroup { title: "Theme Options" Kirigami.FormEntry {
title: "Colors" contentItem: QQC.CheckBox { text: "Dark Theme" } }
Kirigami.FormSeparator {} Kirigami.FormEntry { contentItem: QQC.CheckBox
{ text: "High Contrast" } } ... } } \endqml

See also  
<a href="classForm.html" class="el"
title="The base class for Form conforming to the Kirigami Human Interface Guidelines.">Form</a>

<a href="classFormEntry.html" class="el"
title="The base type of all Form entries.">FormEntry</a>

<!-- -->

Since  
6.24

Definition at line
<a href="cards_2FormGroup_8qml_source.html#l00012" class="el">12</a> of
file <a href="cards_2FormGroup_8qml_source.html"
class="el">cards/FormGroup.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a3a1ec00c77b987419626bca930c373dc"></span>

## <span class="permalink">[◆ ](#a3a1ec00c77b987419626bca930c373dc)</span>entries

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
<td class="memname">alias FormGroup::entries</td>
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
<a href="cards_2FormGroup_8qml_source.html#l00017" class="el">17</a> of
file <a href="cards_2FormGroup_8qml_source.html"
class="el">cards/FormGroup.qml</a>.

</div>

</div>

<span id="ade23eb963606f21ae6eb0c48e648934a"></span>

## <span class="permalink">[◆ ](#ade23eb963606f21ae6eb0c48e648934a)</span>title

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
<td class="memname">string FormGroup::title</td>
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

Group title.

If set, a title will be displayed on top of the form section, useful for
semantically group different settings categories

Definition at line
<a href="templates_2FormGroup_8qml_source.html#l00068" class="el">68</a>
of file <a href="templates_2FormGroup_8qml_source.html"
class="el">templates/FormGroup.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="cards_2FormGroup_8qml_source.html"
  class="el">cards/FormGroup.qml</a>
- <a href="flat_2FormGroup_8qml_source.html"
  class="el">flat/FormGroup.qml</a>
- <a href="templates_2FormGroup_8qml_source.html"
  class="el">templates/FormGroup.qml</a>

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
