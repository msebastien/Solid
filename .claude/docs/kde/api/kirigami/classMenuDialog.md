<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# MenuDialog

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=MenuDialog)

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

MenuDialog Class Reference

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
<tr id="r_a00749d1b00953c7fee6a844d9b5f781a"
class="memitem:a00749d1b00953c7fee6a844d9b5f781a">
<td class="memItemLeft">listTAction </td>
<td class="memItemRight"><a href="#a00749d1b00953c7fee6a844d9b5f781a"
class="el">actions</a></td>
</tr>
<tr id="r_ac68b9b3aba1e9a14363ce2a6d2ff2d96"
class="memitem:ac68b9b3aba1e9a14363ce2a6d2ff2d96">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#ac68b9b3aba1e9a14363ce2a6d2ff2d96"
class="el">contentHeader</a></td>
</tr>
<tr id="r_aa8ef523fe06294fc24670eea3b9f71ec"
class="memitem:aa8ef523fe06294fc24670eea3b9f71ec">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#aa8ef523fe06294fc24670eea3b9f71ec"
class="el">contentHeaderControl</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

A dialog that prompts users with a context menu, with list items that
perform actions.

\qmltype <a href="classMenuDialog.html" class="el"
title="A dialog that prompts users with a context menu, with list items that perform actions.">MenuDialog</a>
\inqmlmodule org.kde.kirigami.dialogs

Example usage: \qml Kirigami.MenuDialog { title: i18n("Track Options")

actions: \[ Kirigami.Action { icon.name: "media-playback-start" text:
i18nc("Start playback of the selected track", "Play") tooltip:
i18n("Start playback of the selected track") }, Kirigami.Action {
enabled: false icon.name: "document-open-folder" text: i18nc("Show the
file for this song in the file manager", "Show in folder") tooltip:
i18n("Show the file for this song in the file manager") },
Kirigami.Action { icon.name: "documentinfo" text: i18nc("Show track
metadata", "View details") tooltip: i18n("Show track metadata") },
Kirigami.Action { icon.name: "list-add" text: i18nc("Add the track to
the queue, right after the current track", "Play next") tooltip:
i18n("Add the track to the queue, right after the current track") },
Kirigami.Action { icon.name: "list-add" text: i18nc("Enqueue current
track", "Add to queue") tooltip: i18n("Enqueue current track") } \] }
\endqml

See also  
<a href="classDialog.html" class="el"
title="Popup dialog that is used for short tasks and user interaction.">Dialog</a>

<a href="classPromptDialog.html" class="el"
title="A simple dialog to quickly prompt a user with information, and possibly perform an action.">PromptDialog</a>

Definition at line
<a href="MenuDialog_8qml_source.html#l00059" class="el">59</a> of file
<a href="MenuDialog_8qml_source.html" class="el">MenuDialog.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a00749d1b00953c7fee6a844d9b5f781a"></span>

## <span class="permalink">[◆ ](#a00749d1b00953c7fee6a844d9b5f781a)</span>actions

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
<td class="memname">listTAction MenuDialog::actions</td>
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

This property holds the actions displayed in the context menu.

\qmlproperty list\<Action\> actions

Definition at line
<a href="MenuDialog_8qml_source.html#l00065" class="el">65</a> of file
<a href="MenuDialog_8qml_source.html" class="el">MenuDialog.qml</a>.

</div>

</div>

<span id="ac68b9b3aba1e9a14363ce2a6d2ff2d96"></span>

## <span class="permalink">[◆ ](#ac68b9b3aba1e9a14363ce2a6d2ff2d96)</span>contentHeader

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
<td class="memname">alias MenuDialog::contentHeader</td>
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

This property holds the content header, which appears above the actions.
but below the header bar.

\qmlproperty Item
<a href="#ac68b9b3aba1e9a14363ce2a6d2ff2d96" class="el"
title="This property holds the content header, which appears above the actions. but below the header bar.">MenuDialog::contentHeader</a>

Definition at line
<a href="MenuDialog_8qml_source.html#l00072" class="el">72</a> of file
<a href="MenuDialog_8qml_source.html" class="el">MenuDialog.qml</a>.

</div>

</div>

<span id="aa8ef523fe06294fc24670eea3b9f71ec"></span>

## <span class="permalink">[◆ ](#aa8ef523fe06294fc24670eea3b9f71ec)</span>contentHeaderControl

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
<td class="memname">alias MenuDialog::contentHeaderControl</td>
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

This property holds the content header.

\qmlproperty Control
<a href="#aa8ef523fe06294fc24670eea3b9f71ec" class="el"
title="This property holds the content header.">MenuDialog::contentHeaderControl</a>

This makes it possible to access its internal properties to, for
example, change its padding: contentHeaderControl.topPadding

Definition at line
<a href="MenuDialog_8qml_source.html#l00081" class="el">81</a> of file
<a href="MenuDialog_8qml_source.html" class="el">MenuDialog.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="MenuDialog_8qml_source.html" class="el">MenuDialog.qml</a>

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
