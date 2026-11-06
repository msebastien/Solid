<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# PasswordField

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=PasswordField)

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

PasswordField Class Reference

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
<tr id="r_a7c67b8999488e0dba50d860cd8070f5e"
class="memitem:a7c67b8999488e0dba50d860cd8070f5e">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a7c67b8999488e0dba50d860cd8070f5e"
class="el">showPassword</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

This is a standard password text field.

\qmltype <a href="classPasswordField.html" class="el"
title="This is a standard password text field.">PasswordField</a>
\inqmlmodule org.kde.kirigami \inherits
<a href="classActionTextField.html" class="el"
title="An advanced control to create custom textfields with inline buttons.">ActionTextField</a>

Example usage:

<div class="fragment">

<div class="line">

<span class="keyword">import</span> org.kde.kirigami as Kirigami

</div>

<div class="line">

</div>

<div class="line">

Kirigami.PasswordField {

</div>

<div class="line">

id: passwordField

</div>

<div class="line">

onAccepted: {

</div>

<div class="line">

<span class="comment">// check if passwordField.text is valid</span>

</div>

<div class="line">

}

</div>

<div class="line">

}

</div>

</div>

Since  
5.57

Definition at line
<a href="PasswordField_8qml_source.html#l00029" class="el">29</a> of
file <a href="PasswordField_8qml_source.html"
class="el">PasswordField.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a7c67b8999488e0dba50d860cd8070f5e"></span>

## <span class="permalink">[◆ ](#a7c67b8999488e0dba50d860cd8070f5e)</span>showPassword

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
<td class="memname">bool PasswordField::showPassword</td>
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

This property tells whether the password will be displayed in cleartext
rather than obfuscated.

default: `false`

Since  
5.57

Definition at line
<a href="PasswordField_8qml_source.html#l00038" class="el">38</a> of
file <a href="PasswordField_8qml_source.html"
class="el">PasswordField.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="PasswordField_8qml_source.html"
  class="el">PasswordField.qml</a>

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
