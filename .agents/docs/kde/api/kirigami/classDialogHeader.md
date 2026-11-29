<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# DialogHeader

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=DialogHeader)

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

DialogHeader Class Reference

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
<tr id="r_a525dde368d36f8e32a900080da5921d3"
class="memitem:a525dde368d36f8e32a900080da5921d3">
<td class="memItemLeft">TDialog </td>
<td class="memItemRight"><a href="#a525dde368d36f8e32a900080da5921d3"
class="el">dialog</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

Base for a header, to be used as the header: item of a
<a href="classDialog.html" class="el"
title="Popup dialog that is used for short tasks and user interaction.">Dialog</a>.

\qmltype <a href="classDialogHeader.html" class="el"
title="Base for a header, to be used as the header: item of a Dialog.">DialogHeader</a>
\inqmlmodule org.kde.kirigami.dialogs \inherits Control

Provides appropriate padding and a bottom separator when the dialog's
content is scrollable.

Chiefly useful as the base element of a custom header. Example usage for
this:

\qml import QtQuick import org.kde.kirigami as Kirigami import
org.kde.kirigami.dialogs as KD

Kirigami.Dialog { id: myDialog

title: i18n("My Dialog")

standardButtons: Kirigami.Dialog.Ok \| Kirigami.Dialog.Cancel

header: KDialogs.DialogHeader { dialog: myDialog contentItem: \[...\] }
\[...\] } \endqml

Definition at line
<a href="DialogHeader_8qml_source.html#l00045" class="el">45</a> of file
<a href="DialogHeader_8qml_source.html" class="el">DialogHeader.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a525dde368d36f8e32a900080da5921d3"></span>

## <span class="permalink">[◆ ](#a525dde368d36f8e32a900080da5921d3)</span>dialog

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
<td class="memname">TDialog DialogHeader::dialog</td>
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

\qmlproperty <a href="classDialog.html" class="el"
title="Popup dialog that is used for short tasks and user interaction.">Dialog</a>
<a href="#a525dde368d36f8e32a900080da5921d3"
class="el">DialogHeader::dialog</a> This property points to the parent
dialog, some of whose properties need to be available here.

Definition at line
<a href="DialogHeader_8qml_source.html#l00052" class="el">52</a> of file
<a href="DialogHeader_8qml_source.html" class="el">DialogHeader.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="DialogHeader_8qml_source.html" class="el">DialogHeader.qml</a>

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
