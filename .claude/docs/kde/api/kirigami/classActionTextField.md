<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# ActionTextField

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=ActionTextField)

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

ActionTextField Class Reference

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
<tr id="r_a166016003146f975e238435a419121f7"
class="memitem:a166016003146f975e238435a419121f7">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a166016003146f975e238435a419121f7"
class="el">focusSequence</a></td>
</tr>
<tr id="r_ac90adf37e4993ee7655a963a94485853"
class="memitem:ac90adf37e4993ee7655a963a94485853">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#ac90adf37e4993ee7655a963a94485853"
class="el">focusSequences</a></td>
</tr>
<tr id="r_ae624fe7c70a653d73a609e9eac899b90"
class="memitem:ae624fe7c70a653d73a609e9eac899b90">
<td class="memItemLeft">listTAction </td>
<td class="memItemRight"><a href="#ae624fe7c70a653d73a609e9eac899b90"
class="el">leftActions</a></td>
</tr>
<tr id="r_adb76cba116b1db22f54ebc5408a17694"
class="memitem:adb76cba116b1db22f54ebc5408a17694">
<td class="memItemLeft">listTAction </td>
<td class="memItemRight"><a href="#adb76cba116b1db22f54ebc5408a17694"
class="el">rightActions</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

An advanced control to create custom textfields with inline buttons.

\qmltype <a href="classActionTextField.html" class="el"
title="An advanced control to create custom textfields with inline buttons.">ActionTextField</a>
\inqmlmodule org.kde.kirigami

<a href="classActionTextField.html" class="el"
title="An advanced control to create custom textfields with inline buttons.">ActionTextField</a>
can display inline action buttons on the leading or trailing sides, and
is used as the base class for other kinds of specialized text fields,
including \l <a href="classSearchField.html" class="el"
title="Standard TextField following the KDE HIG.">SearchField</a> and \l
<a href="classPasswordField.html" class="el"
title="This is a standard password text field.">PasswordField</a>.

Each action's `{text}` property will be displayed in a tooltip on hover.

Example usage:

<div class="fragment">

<div class="line">

<span class="keyword">import</span> org.kde.kirigami as Kirigami

</div>

<div class="line">

</div>

<div class="line">

Kirigami.ActionTextField {

</div>

<div class="line">

id: inputField

</div>

<div class="line">

</div>

<div class="line">

placeholderText: i18n("Enter name")

</div>

<div class="line">

</div>

<div class="line">

<a href="#adb76cba116b1db22f54ebc5408a17694"
class="code hl_property">rightActions</a>: Kirigami.Action {

</div>

<div class="line">

icon.name: <span class="stringliteral">"edit-clear"</span>

</div>

<div class="line">

visible: inputField.text.length \> 0

</div>

<div class="line">

onTriggered: {

</div>

<div class="line">

inputField.clear();

</div>

<div class="line">

inputField.accepted();

</div>

<div class="line">

}

</div>

<div class="line">

}

</div>

<div class="line">

</div>

<div class="line">

onAccepted: console.log(<span class="stringliteral">"Entered text is
"</span> + inputField.text);

</div>

<div class="line">

}

</div>

<div id="aclassActionTextField_html_adb76cba116b1db22f54ebc5408a17694"
class="ttc">

<div class="ttname">

[ActionTextField::rightActions](#adb76cba116b1db22f54ebc5408a17694)

</div>

<div class="ttdeci">

listTAction rightActions

</div>

<div class="ttdef">

**Definition**
[ActionTextField.qml:87](ActionTextField_8qml_source.html#l00087)

</div>

</div>

</div>

Since  
5.56

Definition at line
<a href="ActionTextField_8qml_source.html#l00048" class="el">48</a> of
file <a href="ActionTextField_8qml_source.html"
class="el">ActionTextField.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a166016003146f975e238435a419121f7"></span>

## <span class="permalink">[◆ ](#a166016003146f975e238435a419121f7)</span>focusSequence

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
<td class="memname">alias ActionTextField::focusSequence</td>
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

\qmlproperty keysequence <a href="#a166016003146f975e238435a419121f7"
class="el">ActionTextField::focusSequence</a> This property holds a
shortcut sequence that will focus the text field.

Since  
5.56

By default no shortcut is set.

Definition at line
<a href="ActionTextField_8qml_source.html#l00057" class="el">57</a> of
file <a href="ActionTextField_8qml_source.html"
class="el">ActionTextField.qml</a>.

</div>

</div>

<span id="ac90adf37e4993ee7655a963a94485853"></span>

## <span class="permalink">[◆ ](#ac90adf37e4993ee7655a963a94485853)</span>focusSequences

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
<td class="memname">alias ActionTextField::focusSequences</td>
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

\qmlproperty list\<keysequence\>
<a href="#ac90adf37e4993ee7655a963a94485853"
class="el">ActionTextField::focusSequences</a> This property holds
multiple shortcut sequences that will focus the text field.

Since  
6.18

By default no shortcut is set.

Definition at line
<a href="ActionTextField_8qml_source.html#l00065" class="el">65</a> of
file <a href="ActionTextField_8qml_source.html"
class="el">ActionTextField.qml</a>.

</div>

</div>

<span id="ae624fe7c70a653d73a609e9eac899b90"></span>

## <span class="permalink">[◆ ](#ae624fe7c70a653d73a609e9eac899b90)</span>leftActions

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
<td class="memname">listTAction ActionTextField::leftActions</td>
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

\qmlproperty list\<Action\> leftActions

This property holds a list of actions that will be displayed on the
leading side of the text field.

By default this list is empty.

Since  
5.56

Definition at line
<a href="ActionTextField_8qml_source.html#l00076" class="el">76</a> of
file <a href="ActionTextField_8qml_source.html"
class="el">ActionTextField.qml</a>.

</div>

</div>

<span id="adb76cba116b1db22f54ebc5408a17694"></span>

## <span class="permalink">[◆ ](#adb76cba116b1db22f54ebc5408a17694)</span>rightActions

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
<td class="memname">listTAction ActionTextField::rightActions</td>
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

\qmlproperty list\<Action\> rightActions

This property holds a list of actions that will be displayed on the
trailing side of the text field.

By default this list is empty.

Since  
5.56

Definition at line
<a href="ActionTextField_8qml_source.html#l00087" class="el">87</a> of
file <a href="ActionTextField_8qml_source.html"
class="el">ActionTextField.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="ActionTextField_8qml_source.html"
  class="el">ActionTextField.qml</a>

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
