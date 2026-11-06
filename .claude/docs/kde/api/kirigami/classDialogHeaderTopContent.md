<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# DialogHeaderTopContent

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=DialogHeaderTopContent)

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

DialogHeaderTopContent Class Reference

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
<tr id="r_a53e356e7ad36481360e53806c7b74a29"
class="memitem:a53e356e7ad36481360e53806c7b74a29">
<td class="memItemLeft">TDialog </td>
<td class="memItemRight"><a href="#a53e356e7ad36481360e53806c7b74a29"
class="el">dialog</a></td>
</tr>
<tr id="r_a415d664cfaf6f73cb70a2ca6df99cd1d"
class="memitem:a415d664cfaf6f73cb70a2ca6df99cd1d">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a415d664cfaf6f73cb70a2ca6df99cd1d"
class="el">showCloseButton</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

Standard top content for a <a href="classDialog.html" class="el"
title="Popup dialog that is used for short tasks and user interaction.">Dialog</a>,
including header text and an optional close button.

\qmltype <a href="classDialogHeaderTopContent.html" class="el"
title="Standard top content for a Dialog, including header text and an optional close button.">DialogHeaderTopContent</a>
\inqmlmodule org.kde.kirigami.dialogs

Provides appropriate padding and a bottom separator when the dialog's
content is scrollable.

Chiefly useful as the first item in a
<span class="tt">ColumnLayout</span> inside a custom header, for when
you want a custom header that only consists of extra content, and does
not need to override the standard content. Example usage for a this:

\qml import QtQuick import QtQuick.Layouts import org.kde.kirigami as
Kirigami import org.kde.kirigami.dialogs as KDialogs

Kirigami.Dialog { id: myDialog

title: i18n("My Dialog")

standardButtons: Kirigami.Dialog.Ok \| Kirigami.Dialog.Cancel

header: KDialogs.DialogHeader { dialog: myDialog

contentItem: ColumnLayout { Spacing: Kirigami.Units.smallSpacing

KDialogs.DialogHeaderTopContent { dialog: myDialog }

\[...\] } } \[...\] } \endqml

Definition at line
<a href="DialogHeaderTopContent_8qml_source.html#l00058"
class="el">58</a> of file
<a href="DialogHeaderTopContent_8qml_source.html"
class="el">DialogHeaderTopContent.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a53e356e7ad36481360e53806c7b74a29"></span>

## <span class="permalink">[◆ ](#a53e356e7ad36481360e53806c7b74a29)</span>dialog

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
<td class="memname">TDialog DialogHeaderTopContent::dialog</td>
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
<a href="#a53e356e7ad36481360e53806c7b74a29"
class="el">DialogHeaderTopContent::dialog</a>

This property points to the parent dialog, some of whose properties need
to be available here.

Definition at line
<a href="DialogHeaderTopContent_8qml_source.html#l00066"
class="el">66</a> of file
<a href="DialogHeaderTopContent_8qml_source.html"
class="el">DialogHeaderTopContent.qml</a>.

</div>

</div>

<span id="a415d664cfaf6f73cb70a2ca6df99cd1d"></span>

## <span class="permalink">[◆ ](#a415d664cfaf6f73cb70a2ca6df99cd1d)</span>showCloseButton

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
<td class="memname">alias DialogHeaderTopContent::showCloseButton</td>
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

\qmlproperty bool <a href="#a415d664cfaf6f73cb70a2ca6df99cd1d"
class="el">DialogHeaderTopContent::showCloseButton</a>

Whether the close button should be visible.

Defaults to `true`.

Definition at line
<a href="DialogHeaderTopContent_8qml_source.html#l00074"
class="el">74</a> of file
<a href="DialogHeaderTopContent_8qml_source.html"
class="el">DialogHeaderTopContent.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="DialogHeaderTopContent_8qml_source.html"
  class="el">DialogHeaderTopContent.qml</a>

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
