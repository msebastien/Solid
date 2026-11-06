<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# LoadingPlaceholder

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=LoadingPlaceholder)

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

LoadingPlaceholder Class Reference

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
<tr id="r_afdc5224f05b1d66adf530031dd12ed7f"
class="memitem:afdc5224f05b1d66adf530031dd12ed7f">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#afdc5224f05b1d66adf530031dd12ed7f"
class="el">determinate</a></td>
</tr>
<tr id="r_a316662263112dc7a18c335f4b7488969"
class="memitem:a316662263112dc7a18c335f4b7488969">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a316662263112dc7a18c335f4b7488969"
class="el">progressBar</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

A placeholder for loading pages.

\qmltype <a href="classLoadingPlaceholder.html" class="el"
title="A placeholder for loading pages.">LoadingPlaceholder</a>
\inqmlmodule org.kde.kirigami \inherits
<a href="classPlaceholderMessage.html" class="el"
title="A placeholder message indicating that a view is empty.">PlaceholderMessage</a>

Example usage: \qml Kirigami.Page { Kirigami.LoadingPlaceholder {
anchors.centerIn: parent } } \endqml

\qml Kirigami.Page { Kirigami.LoadingPlaceholder { anchors.centerIn:
parent determinate: true progressBar.value: loadingValue } } \endqml

Definition at line
<a href="LoadingPlaceholder_8qml_source.html#l00034" class="el">34</a>
of file <a href="LoadingPlaceholder_8qml_source.html"
class="el">LoadingPlaceholder.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="afdc5224f05b1d66adf530031dd12ed7f"></span>

## <span class="permalink">[◆ ](#afdc5224f05b1d66adf530031dd12ed7f)</span>determinate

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
<td class="memname">bool LoadingPlaceholder::determinate</td>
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

This property holds whether the loading message shows a determinate
progress bar or not.

This should be true if you want to display the actual percentage when
it's loading.

\default false

Definition at line
<a href="LoadingPlaceholder_8qml_source.html#l00045" class="el">45</a>
of file <a href="LoadingPlaceholder_8qml_source.html"
class="el">LoadingPlaceholder.qml</a>.

</div>

</div>

<span id="a316662263112dc7a18c335f4b7488969"></span>

## <span class="permalink">[◆ ](#a316662263112dc7a18c335f4b7488969)</span>progressBar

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
<td class="memname">alias LoadingPlaceholder::progressBar</td>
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

This property holds a progress bar.

\qmlproperty ProgressBar
<a href="#a316662263112dc7a18c335f4b7488969" class="el"
title="This property holds a progress bar.">LoadingPlaceholder::progressBar</a>

This should be used to access the progress bar to change its value.

Definition at line
<a href="LoadingPlaceholder_8qml_source.html#l00053" class="el">53</a>
of file <a href="LoadingPlaceholder_8qml_source.html"
class="el">LoadingPlaceholder.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="LoadingPlaceholder_8qml_source.html"
  class="el">LoadingPlaceholder.qml</a>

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
