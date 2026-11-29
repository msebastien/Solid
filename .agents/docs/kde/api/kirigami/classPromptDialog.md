<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# PromptDialog

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=PromptDialog)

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

PromptDialog Class Reference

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
<tr id="r_a89eb77b08b9b10c49e553c9d01c761c4"
class="memitem:a89eb77b08b9b10c49e553c9d01c761c4">
<td class="memItemLeft">enum class  </td>
<td class="memItemRight"><strong>DialogType</strong> {<br />
  <strong>Success</strong> , <strong>Warning</strong> ,
<strong>Error</strong> , <strong>Information</strong> ,<br />
  <strong>None</strong><br />
}</td>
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
<tr id="r_ab1f8dbdc85ecf2f37a95edb890878228"
class="memitem:ab1f8dbdc85ecf2f37a95edb890878228">
<td class="memItemLeft">real </td>
<td class="memItemRight"><a href="#ab1f8dbdc85ecf2f37a95edb890878228"
class="el">contentBottomPadding</a></td>
</tr>
<tr id="r_a819be0fe3dc8716a1b0bf5703dc21b63"
class="memitem:a819be0fe3dc8716a1b0bf5703dc21b63">
<td class="memItemLeft">real </td>
<td class="memItemRight"><a href="#a819be0fe3dc8716a1b0bf5703dc21b63"
class="el">contentLeftPadding</a></td>
</tr>
<tr id="r_a0abc214656f454774839afe525b004be"
class="memitem:a0abc214656f454774839afe525b004be">
<td class="memItemLeft">real </td>
<td class="memItemRight"><a href="#a0abc214656f454774839afe525b004be"
class="el">contentPadding</a></td>
</tr>
<tr id="r_afb407d405291f07d7e142485f766e9fc"
class="memitem:afb407d405291f07d7e142485f766e9fc">
<td class="memItemLeft">real </td>
<td class="memItemRight"><a href="#afb407d405291f07d7e142485f766e9fc"
class="el">contentRightPadding</a></td>
</tr>
<tr id="r_ab41f283b85687f68fd2980f6c83ffa46"
class="memitem:ab41f283b85687f68fd2980f6c83ffa46">
<td class="memItemLeft">real </td>
<td class="memItemRight"><a href="#ab41f283b85687f68fd2980f6c83ffa46"
class="el">contentTopPadding</a></td>
</tr>
<tr id="r_a1d131aa8a457773c688bb1aacd486342"
class="memitem:a1d131aa8a457773c688bb1aacd486342">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#a1d131aa8a457773c688bb1aacd486342"
class="el">dialogType</a></td>
</tr>
<tr id="r_aa877e4ea6a88fd8e8a50c842e22dfd52"
class="memitem:aa877e4ea6a88fd8e8a50c842e22dfd52">
<td class="memItemLeft">string </td>
<td class="memItemRight"><a href="#aa877e4ea6a88fd8e8a50c842e22dfd52"
class="el">iconName</a></td>
</tr>
<tr id="r_ad0302005db5a22d8f9af1664272ea668"
class="memitem:ad0302005db5a22d8f9af1664272ea668">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#ad0302005db5a22d8f9af1664272ea668"
class="el">mainItem</a></td>
</tr>
<tr id="r_a5ddc6160c2ab323b176fde65eb871df1"
class="memitem:a5ddc6160c2ab323b176fde65eb871df1">
<td class="memItemLeft">string </td>
<td class="memItemRight"><a href="#a5ddc6160c2ab323b176fde65eb871df1"
class="el">subtitle</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

A simple dialog to quickly prompt a user with information, and possibly
perform an action.

\qmltype <a href="classPromptDialog.html" class="el"
title="A simple dialog to quickly prompt a user with information, and possibly perform an action.">PromptDialog</a>
\inqmlmodule org.kde.kirigami.dialogs

Provides content padding (instead of padding outside of the scroll
area). Also has a default preferredWidth, as well as the subtitle
property.

Note  
If a mainItem is specified, it will replace the subtitle label, and so
the respective property will have no effect.

<!-- -->

See also  
<a href="classDialog.html" class="el"
title="Popup dialog that is used for short tasks and user interaction.">Dialog</a>

<a href="classMenuDialog.html" class="el"
title="A dialog that prompts users with a context menu, with list items that perform actions.">MenuDialog</a>

Example usage:

\qml Kirigami.PromptDialog { title: "Reset settings?" subtitle: "The
stored settings for the application will be deleted, with the defaults
restored." standardButtons: Kirigami.Dialog.Ok \| Kirigami.Dialog.Cancel

onAccepted: console.log("Accepted") onRejected: console.log("Rejected")
} \endqml

Text field prompt dialog:

\qml Kirigami.PromptDialog { id: textPromptDialog title: qsTr("New
Folder")

standardButtons: Kirigami.Dialog.NoButton customFooterActions: \[
Kirigami.Action { text: qsTr("Create Folder") icon.name: "dialog-ok"
onTriggered: { showPassiveNotification("Created");
textPromptDialog.close(); } }, Kirigami.Action { text: qsTr("Cancel")
icon.name: "dialog-cancel" onTriggered: { textPromptDialog.close(); } }
\]

QQC2.TextField { placeholderText: qsTr("Folder name…") } } \endqml

Definition at line
<a href="PromptDialog_8qml_source.html#l00074" class="el">74</a> of file
<a href="PromptDialog_8qml_source.html" class="el">PromptDialog.qml</a>.

</div>

<span id="doc-enum-members"></span>

## Member Enumeration Documentation

<span id="a89eb77b08b9b10c49e553c9d01c761c4"></span>

## <span class="permalink">[◆ ](#a89eb77b08b9b10c49e553c9d01c761c4)</span>DialogType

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
<td class="memname">enum class PromptDialog::DialogType</td>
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
<a href="PromptDialog_8qml_source.html#l00079" class="el">79</a> of file
<a href="PromptDialog_8qml_source.html" class="el">PromptDialog.qml</a>.

</div>

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="ab1f8dbdc85ecf2f37a95edb890878228"></span>

## <span class="permalink">[◆ ](#ab1f8dbdc85ecf2f37a95edb890878228)</span>contentBottomPadding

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
<td class="memname">real PromptDialog::contentBottomPadding</td>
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

The bottom padding of the content, within the scroll area.

Definition at line
<a href="PromptDialog_8qml_source.html#l00116" class="el">116</a> of
file
<a href="PromptDialog_8qml_source.html" class="el">PromptDialog.qml</a>.

</div>

</div>

<span id="a819be0fe3dc8716a1b0bf5703dc21b63"></span>

## <span class="permalink">[◆ ](#a819be0fe3dc8716a1b0bf5703dc21b63)</span>contentLeftPadding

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
<td class="memname">real PromptDialog::contentLeftPadding</td>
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

The left padding of the content, within the scroll area.

Definition at line
<a href="PromptDialog_8qml_source.html#l00121" class="el">121</a> of
file
<a href="PromptDialog_8qml_source.html" class="el">PromptDialog.qml</a>.

</div>

</div>

<span id="a0abc214656f454774839afe525b004be"></span>

## <span class="permalink">[◆ ](#a0abc214656f454774839afe525b004be)</span>contentPadding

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
<td class="memname">real PromptDialog::contentPadding</td>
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

The padding around the content, within the scroll area.

Default is Kirigami.Units.largeSpacing.

Definition at line
<a href="PromptDialog_8qml_source.html#l00108" class="el">108</a> of
file
<a href="PromptDialog_8qml_source.html" class="el">PromptDialog.qml</a>.

</div>

</div>

<span id="afb407d405291f07d7e142485f766e9fc"></span>

## <span class="permalink">[◆ ](#afb407d405291f07d7e142485f766e9fc)</span>contentRightPadding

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
<td class="memname">real PromptDialog::contentRightPadding</td>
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

The right padding of the content, within the scroll area.

Definition at line
<a href="PromptDialog_8qml_source.html#l00125" class="el">125</a> of
file
<a href="PromptDialog_8qml_source.html" class="el">PromptDialog.qml</a>.

</div>

</div>

<span id="ab41f283b85687f68fd2980f6c83ffa46"></span>

## <span class="permalink">[◆ ](#ab41f283b85687f68fd2980f6c83ffa46)</span>contentTopPadding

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
<td class="memname">real PromptDialog::contentTopPadding</td>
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

The top padding of the content, within the scroll area.

Definition at line
<a href="PromptDialog_8qml_source.html#l00112" class="el">112</a> of
file
<a href="PromptDialog_8qml_source.html" class="el">PromptDialog.qml</a>.

</div>

</div>

<span id="a1d131aa8a457773c688bb1aacd486342"></span>

## <span class="permalink">[◆ ](#a1d131aa8a457773c688bb1aacd486342)</span>dialogType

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
<td class="memname">int PromptDialog::dialogType</td>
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

This property holds the dialogType. It can be either: \list

- PromptDialog.Success: For a success message
- PromptDialog.Warning: For a warning message
- PromptDialog.Error: For an actual error
- PromptDialog.Information: For an informational message
- PromptDialog.None: No specific dialog type. \endlist

By default, the dialogType is PromptDialog.None

Definition at line
<a href="PromptDialog_8qml_source.html#l00098" class="el">98</a> of file
<a href="PromptDialog_8qml_source.html" class="el">PromptDialog.qml</a>.

</div>

</div>

<span id="aa877e4ea6a88fd8e8a50c842e22dfd52"></span>

## <span class="permalink">[◆ ](#aa877e4ea6a88fd8e8a50c842e22dfd52)</span>iconName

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
<td class="memname">string PromptDialog::iconName</td>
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

This property holds the icon name used by the
<a href="classPromptDialog.html" class="el"
title="A simple dialog to quickly prompt a user with information, and possibly perform an action.">PromptDialog</a>.

Definition at line
<a href="PromptDialog_8qml_source.html#l00129" class="el">129</a> of
file
<a href="PromptDialog_8qml_source.html" class="el">PromptDialog.qml</a>.

</div>

</div>

<span id="ad0302005db5a22d8f9af1664272ea668"></span>

## <span class="permalink">[◆ ](#ad0302005db5a22d8f9af1664272ea668)</span>mainItem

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
<td class="memname">alias PromptDialog::mainItem</td>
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
<a href="PromptDialog_8qml_source.html#l00078" class="el">78</a> of file
<a href="PromptDialog_8qml_source.html" class="el">PromptDialog.qml</a>.

</div>

</div>

<span id="a5ddc6160c2ab323b176fde65eb871df1"></span>

## <span class="permalink">[◆ ](#a5ddc6160c2ab323b176fde65eb871df1)</span>subtitle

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
<td class="memname">string PromptDialog::subtitle</td>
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

The text to use in the dialog's contents.

Definition at line
<a href="PromptDialog_8qml_source.html#l00102" class="el">102</a> of
file
<a href="PromptDialog_8qml_source.html" class="el">PromptDialog.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="PromptDialog_8qml_source.html" class="el">PromptDialog.qml</a>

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
