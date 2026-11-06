<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# InlineMessage

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=InlineMessage)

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

InlineMessage Class Reference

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
<tr id="r_aea2927862f4c503595b16de9c55ab1a4"
class="memitem:aea2927862f4c503595b16de9c55ab1a4">
<td class="memItemLeft">enum class  </td>
<td class="memItemRight"><a href="#aea2927862f4c503595b16de9c55ab1a4"
class="el">Position</a> { <strong>Inline</strong> ,
<strong>Header</strong> , <strong>Footer</strong> }</td>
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
<tr id="r_aa77bfc2672bcc26d09a548c37179df56"
class="memitem:aa77bfc2672bcc26d09a548c37179df56">
<td class="memItemLeft">listTAction </td>
<td class="memItemRight"><a href="#aa77bfc2672bcc26d09a548c37179df56"
class="el">actions</a></td>
</tr>
<tr id="r_a8de1df9792863ef4796bcaa951dc32b7"
class="memitem:a8de1df9792863ef4796bcaa951dc32b7">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a8de1df9792863ef4796bcaa951dc32b7"
class="el">animating</a></td>
</tr>
<tr id="r_a2136d7dc55a8666842d4e3b0283284be"
class="memitem:a2136d7dc55a8666842d4e3b0283284be">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a2136d7dc55a8666842d4e3b0283284be"
class="el">hoveredLink</a></td>
</tr>
<tr id="r_ad37a07f6bde5908128936dde7b3d467c"
class="memitem:ad37a07f6bde5908128936dde7b3d467c">
<td class="memItemLeft">PrimitivesIconPropertiesGroup </td>
<td class="memItemRight"><a href="#ad37a07f6bde5908128936dde7b3d467c"
class="el">icon</a></td>
</tr>
<tr id="r_a9ce1e40b5cc046b8f5703b4afae4e3c3"
class="memitem:a9ce1e40b5cc046b8f5703b4afae4e3c3">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#a9ce1e40b5cc046b8f5703b4afae4e3c3"
class="el">position</a></td>
</tr>
<tr id="r_aa7f9c3e958c2b6fa277f65a2b6fd717b"
class="memitem:aa7f9c3e958c2b6fa277f65a2b6fd717b">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#aa7f9c3e958c2b6fa277f65a2b6fd717b"
class="el">showCloseButton</a></td>
</tr>
<tr id="r_a39e1b722687df29be0f14387d068a4d3"
class="memitem:a39e1b722687df29be0f14387d068a4d3">
<td class="memItemLeft">string </td>
<td class="memItemRight"><a href="#a39e1b722687df29be0f14387d068a4d3"
class="el">text</a></td>
</tr>
<tr id="r_a5c1fc50dd3d74d952caaba4b1aead6d2"
class="memitem:a5c1fc50dd3d74d952caaba4b1aead6d2">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#a5c1fc50dd3d74d952caaba4b1aead6d2"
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
<tr id="r_a4f41f123daa8e038b04bc78b4b446cdc"
class="memitem:a4f41f123daa8e038b04bc78b4b446cdc">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a4f41f123daa8e038b04bc78b4b446cdc"
class="el">linkActivated</a> (string link)</td>
</tr>
<tr id="r_ac3984aaf23cb3be36c6c611f9a67773b"
class="memitem:ac3984aaf23cb3be36c6c611f9a67773b">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#ac3984aaf23cb3be36c6c611f9a67773b"
class="el">linkHovered</a> (string link)</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

An inline message item with support for associated actions.

\qmltype <a href="classInlineMessage.html" class="el"
title="An inline message item with support for associated actions.">InlineMessage</a>
\inqmlmodule org.kde.kirigami \inherits Control

<a href="classInlineMessage.html" class="el"
title="An inline message item with support for associated actions.">InlineMessage</a>
can be used to provide non-modal information or interactivity without
requiring the use of a dialog. To learn when to use it, see
<https://develop.kde.org/hig/status_changes/#in-app-notifications>.

<a href="classInlineMessage.html" class="el"
title="An inline message item with support for associated actions.">InlineMessage</a>
has two visibility modes: inline (default) and borderless. The inline
version includes outer padding suitable for being displayed amidst page
content. The borderless version is best used used as a header or footer
where it is expected to touch the edges of its parent view, and is
activated using the \l position property.

The <a href="classInlineMessage.html" class="el"
title="An inline message item with support for associated actions.">InlineMessage</a>
item is hidden by default. It also manages its height (and
implicitHeight) during an animated reveal when shown. You should avoid
setting height on an <a href="classInlineMessage.html" class="el"
title="An inline message item with support for associated actions.">InlineMessage</a>
unless it is already visible.

The \l type property determines the message's coloration and default
icon. This icon can be overridden using the \l icon property.

No close button is shown by default, which means you're responsible for
hiding the message when it's no longer relevant. Optionally, a close
button can be added using the \l showCloseButton property.

Actions are added from leading to trailing, and aligned to the trailing
position. If more actions are set than can fit, an overflow menu is
provided.

Example displayed inline: \qml import org.kde.kirigami as Kirigami

Kirigami.InlineMessage { type: Kirigami.MessageType.Error

text: i18n("My error message")

actions: \[ Kirigami.Action { icon.name: "list-add" text: i18n("Add")
onTriggered: source =\> { do stuff } }, Kirigami.Action { icon.name:
"edit" text: i18n("Edit") onTriggered: source =\> { do stuff } } \] }
\endqml

Example displayed in the header position: \qml import org.kde.kirigami
as Kirigami

Kirigami.Page { header: Kirigami.InlineMessage { position:
Kirigami.InlineMessage.Position.Header type:
Kirigami.MessageType.Warning

text: i18n("My warning message")

actions: \[ Kirigami.Action { icon.name: "edit-undo" text: i18n("Undo")
onTriggered: source =\> { do stuff } } \] }

Add page content here } } \endqml

Since  
5.45

Definition at line
<a href="controls_2InlineMessage_8qml_source.html#l00012"
class="el">12</a> of file
<a href="controls_2InlineMessage_8qml_source.html"
class="el">controls/InlineMessage.qml</a>.

</div>

<span id="doc-enum-members"></span>

## Member Enumeration Documentation

<span id="aea2927862f4c503595b16de9c55ab1a4"></span>

## <span class="permalink">[◆ ](#aea2927862f4c503595b16de9c55ab1a4)</span>Position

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
<td class="memname">enum class <a
href="#aea2927862f4c503595b16de9c55ab1a4"
class="el">InlineMessage::Position</a></td>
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

Defines a position for the message: whether it's to be used as an inline
component inside the page, a page header, or a page footer.

Definition at line
<a href="templates_2InlineMessage_8qml_source.html#l00109"
class="el">109</a> of file
<a href="templates_2InlineMessage_8qml_source.html"
class="el">templates/InlineMessage.qml</a>.

</div>

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="aa77bfc2672bcc26d09a548c37179df56"></span>

## <span class="permalink">[◆ ](#aa77bfc2672bcc26d09a548c37179df56)</span>actions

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
<td class="memname">listTAction InlineMessage::actions</td>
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

\qmlproperty list\<Action\> actions

This property holds the list of actions to show. Actions are added from
leading to trailing. If more actions are set than can fit, an overflow
menu is provided.

Definition at line
<a href="templates_2InlineMessage_8qml_source.html#l00197"
class="el">197</a> of file
<a href="templates_2InlineMessage_8qml_source.html"
class="el">templates/InlineMessage.qml</a>.

</div>

</div>

<span id="a8de1df9792863ef4796bcaa951dc32b7"></span>

## <span class="permalink">[◆ ](#a8de1df9792863ef4796bcaa951dc32b7)</span>animating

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
<td class="memname">bool InlineMessage::animating</td>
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

This property holds whether the current message item is animating.

Remarks  
This property is read-only

Definition at line
<a href="templates_2InlineMessage_8qml_source.html#l00202"
class="el">202</a> of file
<a href="templates_2InlineMessage_8qml_source.html"
class="el">templates/InlineMessage.qml</a>.

</div>

</div>

<span id="a2136d7dc55a8666842d4e3b0283284be"></span>

## <span class="permalink">[◆ ](#a2136d7dc55a8666842d4e3b0283284be)</span>hoveredLink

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
<td class="memname">alias InlineMessage::hoveredLink</td>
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

\qmlproperty string <a href="#a2136d7dc55a8666842d4e3b0283284be"
class="el">InlineMessage::hoveredLink</a>

This property holds the link embedded in the message text that the user
is hovering over.

Remarks  
This property is read-only

Definition at line
<a href="templates_2InlineMessage_8qml_source.html#l00151"
class="el">151</a> of file
<a href="templates_2InlineMessage_8qml_source.html"
class="el">templates/InlineMessage.qml</a>.

</div>

</div>

<span id="ad37a07f6bde5908128936dde7b3d467c"></span>

## <span class="permalink">[◆ ](#ad37a07f6bde5908128936dde7b3d467c)</span>icon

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
InlineMessage::icon</td>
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

This grouped property holds the description of an optional icon.

<div class="fragment">

</div>

grouped-properties

Definition at line
<a href="templates_2InlineMessage_8qml_source.html#l00179"
class="el">179</a> of file
<a href="templates_2InlineMessage_8qml_source.html"
class="el">templates/InlineMessage.qml</a>.

</div>

</div>

<span id="a9ce1e40b5cc046b8f5703b4afae4e3c3"></span>

## <span class="permalink">[◆ ](#a9ce1e40b5cc046b8f5703b4afae4e3c3)</span>position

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
<td class="memname">int InlineMessage::position</td>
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

\qmlproperty enumeration <a href="#a9ce1e40b5cc046b8f5703b4afae4e3c3"
class="el">InlineMessage::position</a>

Adjust the look of the message based upon the position. If a message is
positioned in the header area or in the footer area of a page, it might
be desirable to not have borders but just a line separating it from the
content area. In this case, use the Header or Footer position.

Possible values are: \list

- InlineMessage.Position.Inline
- InlineMessage.Position.Header
- InlineMessage.Position.Footer \endlist

Default is InlineMessage.Position.Inline

Definition at line
<a href="templates_2InlineMessage_8qml_source.html#l00132"
class="el">132</a> of file
<a href="templates_2InlineMessage_8qml_source.html"
class="el">templates/InlineMessage.qml</a>.

</div>

</div>

<span id="aa7f9c3e958c2b6fa277f65a2b6fd717b"></span>

## <span class="permalink">[◆ ](#aa7f9c3e958c2b6fa277f65a2b6fd717b)</span>showCloseButton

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
<td class="memname">bool InlineMessage::showCloseButton</td>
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

This property holds whether the close button is displayed.

The default is `false`.

Definition at line
<a href="templates_2InlineMessage_8qml_source.html#l00189"
class="el">189</a> of file
<a href="templates_2InlineMessage_8qml_source.html"
class="el">templates/InlineMessage.qml</a>.

</div>

</div>

<span id="a39e1b722687df29be0f14387d068a4d3"></span>

## <span class="permalink">[◆ ](#a39e1b722687df29be0f14387d068a4d3)</span>text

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
<td class="memname">string InlineMessage::text</td>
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

This property holds the message text.

Definition at line
<a href="templates_2InlineMessage_8qml_source.html#l00183"
class="el">183</a> of file
<a href="templates_2InlineMessage_8qml_source.html"
class="el">templates/InlineMessage.qml</a>.

</div>

</div>

<span id="a5c1fc50dd3d74d952caaba4b1aead6d2"></span>

## <span class="permalink">[◆ ](#a5c1fc50dd3d74d952caaba4b1aead6d2)</span>type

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
<td class="memname">int InlineMessage::type</td>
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

\qmlproperty enumeration <a href="#a5c1fc50dd3d74d952caaba4b1aead6d2"
class="el">InlineMessage::type</a>

This property holds the message type. One of \list

- Information
- Positive
- Warning
- Error \endlist

The default is Kirigami.MessageType.Information.

Definition at line
<a href="templates_2InlineMessage_8qml_source.html#l00166"
class="el">166</a> of file
<a href="templates_2InlineMessage_8qml_source.html"
class="el">templates/InlineMessage.qml</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a4f41f123daa8e038b04bc78b4b446cdc"></span>

## <span class="permalink">[◆ ](#a4f41f123daa8e038b04bc78b4b446cdc)</span>linkActivated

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
<td class="memname">void InlineMessage::linkActivated</td>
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

This signal is emitted when a link is clicked or tapped in the message
text.

*link* The clicked or tapped link.

</div>

</div>

<span id="ac3984aaf23cb3be36c6c611f9a67773b"></span>

## <span class="permalink">[◆ ](#ac3984aaf23cb3be36c6c611f9a67773b)</span>linkHovered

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
<td class="memname">void InlineMessage::linkHovered</td>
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

This signal is emitted when a link is hovered in the message text.

*link* The hovered link.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="controls_2InlineMessage_8qml_source.html"
  class="el">controls/InlineMessage.qml</a>
- <a href="styles_2Material_2InlineMessage_8qml_source.html"
  class="el">styles/Material/InlineMessage.qml</a>
- <a href="templates_2InlineMessage_8qml_source.html"
  class="el">templates/InlineMessage.qml</a>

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
