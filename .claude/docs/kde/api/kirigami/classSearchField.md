<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# SearchField

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=SearchField)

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

SearchField Class Reference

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
<tr id="r_ae4831729897017a6207724b08af3ba63"
class="memitem:ae4831729897017a6207724b08af3ba63">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#ae4831729897017a6207724b08af3ba63"
class="el">autoAccept</a></td>
</tr>
<tr id="r_a5a6e019b1b1b212633761d28c4253fef"
class="memitem:a5a6e019b1b1b212633761d28c4253fef">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a5a6e019b1b1b212633761d28c4253fef"
class="el">delaySearch</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

Standard TextField following the KDE HIG.

\qmltype <a href="classSearchField.html" class="el"
title="Standard TextField following the KDE HIG.">SearchField</a>
\inqmlmodule org.kde.kirigami \inherits
<a href="classActionTextField.html" class="el"
title="An advanced control to create custom textfields with inline buttons.">ActionTextField</a>

By default uses Ctrl+F as the focus keyboard shortcut and "Search…" as a
placeholder text.

Example usage for the search field component:

<div class="fragment">

<div class="line">

<span class="keyword">import</span> org.kde.kirigami as Kirigami

</div>

<div class="line">

</div>

<div class="line">

Kirigami.SearchField {

</div>

<div class="line">

id: searchField

</div>

<div class="line">

onAccepted: console.log("Search text is " + searchField.text)

</div>

<div class="line">

}

</div>

</div>

Definition at line
<a href="SearchField_8qml_source.html#l00031" class="el">31</a> of file
<a href="SearchField_8qml_source.html" class="el">SearchField.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="ae4831729897017a6207724b08af3ba63"></span>

## <span class="permalink">[◆ ](#ae4831729897017a6207724b08af3ba63)</span>autoAccept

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
<td class="memname">bool SearchField::autoAccept</td>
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

This property sets whether the accepted signal is fired automatically
when the text is changed.

Setting this to false will require that the user presses return or enter
(the same way a TextInput works).

default: `true`

Since  
5.81

Definition at line
<a href="SearchField_8qml_source.html#l00044" class="el">44</a> of file
<a href="SearchField_8qml_source.html" class="el">SearchField.qml</a>.

</div>

</div>

<span id="a5a6e019b1b1b212633761d28c4253fef"></span>

## <span class="permalink">[◆ ](#a5a6e019b1b1b212633761d28c4253fef)</span>delaySearch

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
<td class="memname">bool SearchField::delaySearch</td>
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

This property sets whether to delay automatic acceptance of the search
input.

Set this to true if your search is expensive (such as for online
operations or in exceptionally slow data sets) and want to delay it for
2.5 seconds.

Note  
If you must have immediate feedback (filter-style), use the text
property directly instead of accepted()

default: `false`

Since  
5.81

Definition at line
<a href="SearchField_8qml_source.html#l00059" class="el">59</a> of file
<a href="SearchField_8qml_source.html" class="el">SearchField.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="SearchField_8qml_source.html" class="el">SearchField.qml</a>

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
