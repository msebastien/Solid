<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# LinkButton

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=LinkButton)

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

LinkButton Class Reference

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
<tr id="r_a983440af4ac6070ef23bcf4c7b3b5578"
class="memitem:a983440af4ac6070ef23bcf4c7b3b5578">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a983440af4ac6070ef23bcf4c7b3b5578"
class="el">acceptedButtons</a></td>
</tr>
<tr id="r_abed9c7ab08e00eb9e93ba03eb6bf61cb"
class="memitem:abed9c7ab08e00eb9e93ba03eb6bf61cb">
<td class="memItemLeft">TAction </td>
<td class="memItemRight"><a href="#abed9c7ab08e00eb9e93ba03eb6bf61cb"
class="el">action</a></td>
</tr>
<tr id="r_ae2fcbfcbb77a31a85a506add5e5a3eb5"
class="memitem:ae2fcbfcbb77a31a85a506add5e5a3eb5">
<td class="memItemLeft">color </td>
<td class="memItemRight"><a href="#ae2fcbfcbb77a31a85a506add5e5a3eb5"
class="el">disabledColor</a></td>
</tr>
<tr id="r_af549990bf6ce0a72177e448d89830728"
class="memitem:af549990bf6ce0a72177e448d89830728">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#af549990bf6ce0a72177e448d89830728"
class="el">mouseArea</a></td>
</tr>
<tr id="r_a15dbd198d784b5369761341f132f94ca"
class="memitem:a15dbd198d784b5369761341f132f94ca">
<td class="memItemLeft">color </td>
<td class="memItemRight"><a href="#a15dbd198d784b5369761341f132f94ca"
class="el">normalColor</a></td>
</tr>
<tr id="r_acb2f7bcbc6fc2ebb2c5bd4ffb4d512c0"
class="memitem:acb2f7bcbc6fc2ebb2c5bd4ffb4d512c0">
<td class="memItemLeft">color </td>
<td class="memItemRight"><a href="#acb2f7bcbc6fc2ebb2c5bd4ffb4d512c0"
class="el">pressedColor</a></td>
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
<tr id="r_a5b8510221d43fd237e5d00b5b0dcd50f"
class="memitem:a5b8510221d43fd237e5d00b5b0dcd50f">
<td class="memItemLeft"><span
id="a5b8510221d43fd237e5d00b5b0dcd50f"></span> void </td>
<td class="memItemRight"><strong>clicked</strong> (var mouse)</td>
</tr>
<tr id="r_a72f3f05853a65a0c32795924903612a9"
class="memitem:a72f3f05853a65a0c32795924903612a9">
<td class="memItemLeft"><span
id="a72f3f05853a65a0c32795924903612a9"></span> void </td>
<td class="memItemRight"><strong>pressed</strong> (var mouse)</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

A button that looks like a link.

\qmltype <a href="classLinkButton.html" class="el"
title="A button that looks like a link.">LinkButton</a> \inqmlmodule
org.kde.kirigami

It uses the color scheme's link color, and triggers an action when
clicked.

This component should not be used directly; prefer an actual button to
navigate within the app or trigger actions, and prefer a \l
<a href="classUrlButton.html" class="el"
title="A link to a URL or other remote resource.">UrlButton</a> to
display a link to a web site or other remote resource. See also \l
<https://develop.kde.org/hig/getting_input/#signaling-interactivity>

Since  
5.52

Definition at line
<a href="controls_2LinkButton_8qml_source.html#l00008" class="el">8</a>
of file <a href="controls_2LinkButton_8qml_source.html"
class="el">controls/LinkButton.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a983440af4ac6070ef23bcf4c7b3b5578"></span>

## <span class="permalink">[◆ ](#a983440af4ac6070ef23bcf4c7b3b5578)</span>acceptedButtons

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
<td class="memname">alias LinkButton::acceptedButtons</td>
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

This property holds the mouse buttons that the mouse area reacts to.

\qmlproperty Qt::MouseButtons
<a href="#a983440af4ac6070ef23bcf4c7b3b5578" class="el"
title="This property holds the mouse buttons that the mouse area reacts to.">LinkButton::acceptedButtons</a>

See also  
MouseArea::acceptedButtons

default: `Qt.LeftButton`

Definition at line
<a href="templates_2LinkButton_8qml_source.html#l00041"
class="el">41</a> of file
<a href="templates_2LinkButton_8qml_source.html"
class="el">templates/LinkButton.qml</a>.

</div>

</div>

<span id="abed9c7ab08e00eb9e93ba03eb6bf61cb"></span>

## <span class="permalink">[◆ ](#abed9c7ab08e00eb9e93ba03eb6bf61cb)</span>action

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
<td class="memname">TAction LinkButton::action</td>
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

\qmlproperty <a href="classAction.html" class="el"
title="An item that represents an abstract Action.">Action</a> action An
action that will be triggered when the button is clicked

default: `null`; set an action to make it work.

Definition at line
<a href="templates_2LinkButton_8qml_source.html#l00033"
class="el">33</a> of file
<a href="templates_2LinkButton_8qml_source.html"
class="el">templates/LinkButton.qml</a>.

</div>

</div>

<span id="ae2fcbfcbb77a31a85a506add5e5a3eb5"></span>

## <span class="permalink">[◆ ](#ae2fcbfcbb77a31a85a506add5e5a3eb5)</span>disabledColor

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
<td class="memname">color LinkButton::disabledColor</td>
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

This property holds the color of the link when disabled.

default: `Kirigami.Theme.textColor`

Definition at line
<a href="templates_2LinkButton_8qml_source.html#l00065"
class="el">65</a> of file
<a href="templates_2LinkButton_8qml_source.html"
class="el">templates/LinkButton.qml</a>.

</div>

</div>

<span id="af549990bf6ce0a72177e448d89830728"></span>

## <span class="permalink">[◆ ](#af549990bf6ce0a72177e448d89830728)</span>mouseArea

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
<td class="memname">alias LinkButton::mouseArea</td>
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

This property holds the mouse area element covering the button.

\qmlproperty MouseArea
<a href="#af549990bf6ce0a72177e448d89830728" class="el"
title="This property holds the mouse area element covering the button.">LinkButton::mouseArea</a>

Definition at line
<a href="templates_2LinkButton_8qml_source.html#l00046"
class="el">46</a> of file
<a href="templates_2LinkButton_8qml_source.html"
class="el">templates/LinkButton.qml</a>.

</div>

</div>

<span id="a15dbd198d784b5369761341f132f94ca"></span>

## <span class="permalink">[◆ ](#a15dbd198d784b5369761341f132f94ca)</span>normalColor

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
<td class="memname">color LinkButton::normalColor</td>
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

This property holds the normal color of the link when not pressed or
disabled.

default: `Kirigami.Theme.linkColor`

Definition at line
<a href="templates_2LinkButton_8qml_source.html#l00053"
class="el">53</a> of file
<a href="templates_2LinkButton_8qml_source.html"
class="el">templates/LinkButton.qml</a>.

</div>

</div>

<span id="acb2f7bcbc6fc2ebb2c5bd4ffb4d512c0"></span>

## <span class="permalink">[◆ ](#acb2f7bcbc6fc2ebb2c5bd4ffb4d512c0)</span>pressedColor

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
<td class="memname">color LinkButton::pressedColor</td>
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

This property holds the color of the link while pressed.

default: Whatever the normal color is set to, but 200% darker.

Definition at line
<a href="templates_2LinkButton_8qml_source.html#l00059"
class="el">59</a> of file
<a href="templates_2LinkButton_8qml_source.html"
class="el">templates/LinkButton.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="controls_2LinkButton_8qml_source.html"
  class="el">controls/LinkButton.qml</a>
- <a href="templates_2LinkButton_8qml_source.html"
  class="el">templates/LinkButton.qml</a>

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
