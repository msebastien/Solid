<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# PlaceholderMessage

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=PlaceholderMessage)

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

PlaceholderMessage Class Reference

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
<tr id="r_a33eecec5558dae9cd2c32a87fd97a7a0"
class="memitem:a33eecec5558dae9cd2c32a87fd97a7a0">
<td class="memItemLeft">enum class  </td>
<td class="memItemRight"><strong>Type</strong> {
<strong>Actionable</strong> , <strong>Informational</strong> }</td>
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
<tr id="r_a4f8340c4cc8323f962febe438417c3e2"
class="memitem:a4f8340c4cc8323f962febe438417c3e2">
<td class="memItemLeft">string </td>
<td class="memItemRight"><a href="#a4f8340c4cc8323f962febe438417c3e2"
class="el">explanation</a></td>
</tr>
<tr id="r_a17af9a42a037454a4d4e67689d169fc7"
class="memitem:a17af9a42a037454a4d4e67689d169fc7">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a17af9a42a037454a4d4e67689d169fc7"
class="el">helpfulAction</a></td>
</tr>
<tr id="r_a64150821b1782b240589012e5552d8fa"
class="memitem:a64150821b1782b240589012e5552d8fa">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a64150821b1782b240589012e5552d8fa"
class="el">hoveredLink</a></td>
</tr>
<tr id="r_ae063cecea338b28974561a1c3938226a"
class="memitem:ae063cecea338b28974561a1c3938226a">
<td class="memItemLeft">PrimitivesIconPropertiesGroup </td>
<td class="memItemRight"><a href="#ae063cecea338b28974561a1c3938226a"
class="el">icon</a></td>
</tr>
<tr id="r_adf30dbb0edab6c36eb566fa4df4a937c"
class="memitem:adf30dbb0edab6c36eb566fa4df4a937c">
<td class="memItemLeft">string </td>
<td class="memItemRight"><a href="#adf30dbb0edab6c36eb566fa4df4a937c"
class="el">text</a></td>
</tr>
<tr id="r_a9e328d43e2c6757b174fafd4a3900b51"
class="memitem:a9e328d43e2c6757b174fafd4a3900b51">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#a9e328d43e2c6757b174fafd4a3900b51"
class="el">type</a></td>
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
<tr id="r_a349415568681c6cace09623f2cee041d"
class="memitem:a349415568681c6cace09623f2cee041d">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a349415568681c6cace09623f2cee041d"
class="el">linkActivated</a> (string link)</td>
</tr>
<tr id="r_a87d2cdcd71239e2f7586d032f5066f26"
class="memitem:a87d2cdcd71239e2f7586d032f5066f26">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a87d2cdcd71239e2f7586d032f5066f26"
class="el">linkHovered</a> (string link)</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

A placeholder message indicating that a view is empty.

\qmltype <a href="classPlaceholderMessage.html" class="el"
title="A placeholder message indicating that a view is empty.">PlaceholderMessage</a>
\inqmlmodule org.kde.kirigami

The message comprises a label with text, an optional explanation below
the main text, an optional icon above all the text, and an optional
button below all the text which can be used to easily show the user what
to do next to add content to the view.

The explanatory text is selectable and can contain clickable links. In
this latter case, client code must implement an `onLinkactivated:`
signal handler or the links will not work.

The top-level component is a ColumnLayout, so additional components
items can simply be added as child items and they will be positioned
sanely.

Example usage:

Used as a "this view is empty" message: \qml import org.kde.kirigami as
Kirigami

ListView { id: listView model: \[...\] delegate: \[...\]

Kirigami.PlaceholderMessage { anchors.centerIn: parent width:
parent.width - (Kirigami.Units.largeSpacing \* 4)

visible: listView.count === 0

text: "There are no items in this list" } } \endqml

Used as a "here's how to proceed" message: \qml import org.kde.kirigami
as Kirigami

ListView { id: listView model: \[...\] delegate: \[...\]

Kirigami.PlaceholderMessage { anchors.centerIn: parent width:
parent.width - (Kirigami.Units.largeSpacing \* 4)

visible: listView.count === 0

text: "Add an item to proceed"

helpfulAction: Kirigami.Action { icon.name: "list-add" text: "Add
item..." onTriggered: { \[...\] } } } \[...\] } \endqml

Used as a "there was a problem here" message: \qml import
org.kde.kirigami as Kirigami

Kirigami.Page { id: root readonly property bool networkConnected:
\[...\]

Kirigami.PlaceholderMessage { anchors.centerIn: parent width:
parent.width - (Kirigami.Units.largeSpacing \* 4)

visible: root.networkConnected

icon.name: "network-disconnect" text: "Unable to load content"
explanation: "Please try again later." + " Visit \<a
href='https://foo.com/com'\>this link\</a\> for more details."
onLinkActivated: link =\> Qt.openUrlExternally(link) } } \endqml

Used as a "Here's what you do next" button: \qml import org.kde.kirigami
as Kirigami

Kirigami.Page { id: root

Kirigami.PlaceholderMessage { anchors.centerIn: parent width:
parent.width - (Kirigami.Units.largeSpacing \* 4)

visible: root.loading

helpfulAction: Kirigami.Action { icon.name: "list-add" text: "Add
item..." onTriggered: { \[...\] } } } } \endqml

Definition at line
<a href="PlaceholderMessage_8qml_source.html#l00127" class="el">127</a>
of file <a href="PlaceholderMessage_8qml_source.html"
class="el">PlaceholderMessage.qml</a>.

</div>

<span id="doc-enum-members"></span>

## Member Enumeration Documentation

<span id="a33eecec5558dae9cd2c32a87fd97a7a0"></span>

## <span class="permalink">[◆ ](#a33eecec5558dae9cd2c32a87fd97a7a0)</span>Type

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
<td class="memname">enum class PlaceholderMessage::Type</td>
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
<a href="PlaceholderMessage_8qml_source.html#l00129" class="el">129</a>
of file <a href="PlaceholderMessage_8qml_source.html"
class="el">PlaceholderMessage.qml</a>.

</div>

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a4f8340c4cc8323f962febe438417c3e2"></span>

## <span class="permalink">[◆ ](#a4f8340c4cc8323f962febe438417c3e2)</span>explanation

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
<td class="memname">string PlaceholderMessage::explanation</td>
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

This property holds the smaller explanatory text to show below the
larger title-style text.

Useful for providing a user-friendly explanation on how to proceed.

Optional; if not defined, the message will have no supplementary
explanatory text.

Since  
5.80

Definition at line
<a href="PlaceholderMessage_8qml_source.html#l00169" class="el">169</a>
of file <a href="PlaceholderMessage_8qml_source.html"
class="el">PlaceholderMessage.qml</a>.

</div>

</div>

<span id="a17af9a42a037454a4d4e67689d169fc7"></span>

## <span class="permalink">[◆ ](#a17af9a42a037454a4d4e67689d169fc7)</span>helpfulAction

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
<td class="memname">alias PlaceholderMessage::helpfulAction</td>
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

This property holds an action that helps the user proceed.

\qmlproperty QtQuick.Controls.Action
<a href="#a17af9a42a037454a4d4e67689d169fc7" class="el"
title="This property holds an action that helps the user proceed.">PlaceholderMessage::helpfulAction</a>

Typically used to guide the user to the next step for adding content or
items to an empty view.

Optional; if undefined, no button will appear below the text label.

Since  
5.70

Definition at line
<a href="PlaceholderMessage_8qml_source.html#l00201" class="el">201</a>
of file <a href="PlaceholderMessage_8qml_source.html"
class="el">PlaceholderMessage.qml</a>.

</div>

</div>

<span id="a64150821b1782b240589012e5552d8fa"></span>

## <span class="permalink">[◆ ](#a64150821b1782b240589012e5552d8fa)</span>hoveredLink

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
<td class="memname">alias PlaceholderMessage::hoveredLink</td>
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

\qmlproperty string <a href="#a64150821b1782b240589012e5552d8fa"
class="el">PlaceholderMessage::hoveredLink</a>

This property holds the link embedded in the explanatory message text
that the user is hovering over.

Remarks  
This property is read-only

Definition at line
<a href="PlaceholderMessage_8qml_source.html#l00209" class="el">209</a>
of file <a href="PlaceholderMessage_8qml_source.html"
class="el">PlaceholderMessage.qml</a>.

</div>

</div>

<span id="ae063cecea338b28974561a1c3938226a"></span>

## <span class="permalink">[◆ ](#ae063cecea338b28974561a1c3938226a)</span>icon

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
<td class="memname">PrimitivesIconPropertiesGroup
PlaceholderMessage::icon</td>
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

This property provides an icon to display above the top text label.

\qmlproperty string PlaceholderMessage::icon.name \qmlproperty string
PlaceholderMessage::icon.source \qmlproperty int
PlaceholderMessage::icon.width \qmlproperty int
PlaceholderMessage::icon.height \qmlproperty color
PlaceholderMessage::icon.color

Note  
It accepts icon.name and icon.source to set the icon source. It is
suggested to use icon.name.

Optional; if undefined, the message will have no icon. Falls back to
`undefined` if the specified icon is not valid or cannot be loaded.

Since  
5.70

Definition at line
<a href="PlaceholderMessage_8qml_source.html#l00188" class="el">188</a>
of file <a href="PlaceholderMessage_8qml_source.html"
class="el">PlaceholderMessage.qml</a>.

</div>

</div>

<span id="adf30dbb0edab6c36eb566fa4df4a937c"></span>

## <span class="permalink">[◆ ](#adf30dbb0edab6c36eb566fa4df4a937c)</span>text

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
<td class="memname">string PlaceholderMessage::text</td>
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

This property holds the text to show in the placeholder label.

Optional; if not defined, the message will have no large text label
text. If both text and explanation are omitted, the message will have no
text and only an icon, action button, and/or other custom content.

Since  
5.70

Definition at line
<a href="PlaceholderMessage_8qml_source.html#l00158" class="el">158</a>
of file <a href="PlaceholderMessage_8qml_source.html"
class="el">PlaceholderMessage.qml</a>.

</div>

</div>

<span id="a9e328d43e2c6757b174fafd4a3900b51"></span>

## <span class="permalink">[◆ ](#a9e328d43e2c6757b174fafd4a3900b51)</span>type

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
<td class="memname">int PlaceholderMessage::type</td>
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

This property holds the
<a href="classPlaceholderMessage.html" class="el"
title="A placeholder message indicating that a view is empty.">PlaceholderMessage</a>
type.

\qmlproperty enumeration
<a href="#a9e328d43e2c6757b174fafd4a3900b51" class="el"
title="This property holds the PlaceholderMessage type.">PlaceholderMessage::type</a>

The type of the message. This can be: \list

- Kirigami.PlaceholderMessage.Type.Actionable: Makes it more
  attention-getting. Useful when the user is expected to interact with
  the message.
- Kirigami.PlaceholderMessage.Type.Informational: Makes it less
  prominent. Useful when the message in only informational. \endlist
  default: if a helpfulAction is provided this will be of type
  Actionable otherwise of type Informational.

Since  
5.94

Definition at line
<a href="PlaceholderMessage_8qml_source.html#l00148" class="el">148</a>
of file <a href="PlaceholderMessage_8qml_source.html"
class="el">PlaceholderMessage.qml</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a349415568681c6cace09623f2cee041d"></span>

## <span class="permalink">[◆ ](#a349415568681c6cace09623f2cee041d)</span>linkActivated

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
<td class="memname">void PlaceholderMessage::linkActivated</td>
<td>(</td>
<td class="paramtype">string</td>
<td class="paramname"><span class="paramname"><em>link</em></span></td>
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

This signal is emitted when a link is clicked or tapped in the
explanatory message text.

*link* The clicked or tapped link.

</div>

</div>

<span id="a87d2cdcd71239e2f7586d032f5066f26"></span>

## <span class="permalink">[◆ ](#a87d2cdcd71239e2f7586d032f5066f26)</span>linkHovered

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
<td class="memname">void PlaceholderMessage::linkHovered</td>
<td>(</td>
<td class="paramtype">string</td>
<td class="paramname"><span class="paramname"><em>link</em></span></td>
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

This signal is emitted when a link is hovered in the explanatory message
text.

*link* The hovered link.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="PlaceholderMessage_8qml_source.html"
  class="el">PlaceholderMessage.qml</a>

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
