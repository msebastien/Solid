<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# Form

[Search for usage in LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=Form)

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

Form Class Reference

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
<tr id="r_a1ea59bd684a73169a5c661c676bbed68"
class="memitem:a1ea59bd684a73169a5c661c676bbed68">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a1ea59bd684a73169a5c661c676bbed68"
class="el">entries</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

The base class for <a href="classForm.html" class="el"
title="The base class for Form conforming to the Kirigami Human Interface Guidelines.">Form</a>
conforming to the Kirigami Human Interface Guidelines.

\qmltype <a href="classForm.html" class="el"
title="The base class for Form conforming to the Kirigami Human Interface Guidelines.">Form</a>
\inqmlmodule org.kde.kirigami.forms

This is the base element for forms, used for instance in settings pages.
We usually have a <a href="classPage.html" class="el"
title="A container for all the app pages.">Page</a> that contains a
single <a href="classForm.html" class="el"
title="The base class for Form conforming to the Kirigami Human Interface Guidelines.">Form</a>,
which in turn contains one or more
<a href="classFormGroup.html" class="el"
title="The container class that identifies a container of related controls in a form.">FormGroup</a>,
each formGroup containing one or more
<a href="classFormEntry.html" class="el"
title="The base type of all Form entries.">FormEntry</a>.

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
<a href="classFormGroup.html" class="el"
title="The container class that identifies a container of related controls in a form.">FormGroup</a>

<a href="classFormEntry.html" class="el"
title="The base type of all Form entries.">FormEntry</a>

<!-- -->

Since  
6.24

Definition at line
<a href="cards_2Form_8qml_source.html#l00008" class="el">8</a> of file
<a href="cards_2Form_8qml_source.html" class="el">cards/Form.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a1ea59bd684a73169a5c661c676bbed68"></span>

## <span class="permalink">[◆ ](#a1ea59bd684a73169a5c661c676bbed68)</span>entries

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
<td class="memname">alias Form::entries</td>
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
<a href="templates_2Form_8qml_source.html#l00066" class="el">66</a> of
file <a href="templates_2Form_8qml_source.html"
class="el">templates/Form.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="cards_2Form_8qml_source.html" class="el">cards/Form.qml</a>
- <a href="templates_2Form_8qml_source.html"
  class="el">templates/Form.qml</a>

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
