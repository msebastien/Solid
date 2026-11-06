<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# ContextualHelpButton

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=ContextualHelpButton)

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

ContextualHelpButton Class Reference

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
<tr id="r_a6ce4bb38955d34742fa44c61beb672e2"
class="memitem:a6ce4bb38955d34742fa44c61beb672e2">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a6ce4bb38955d34742fa44c61beb672e2"
class="el">toolTipText</a></td>
</tr>
<tr id="r_a055cc87ee98bafcdcb0ca7bd6ecf7d68"
class="memitem:a055cc87ee98bafcdcb0ca7bd6ecf7d68">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a055cc87ee98bafcdcb0ca7bd6ecf7d68"
class="el">toolTipVisible</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

An inline help button that shows a tooltip when clicked.

\qmltype <a href="classContextualHelpButton.html" class="el"
title="An inline help button that shows a tooltip when clicked.">ContextualHelpButton</a>
\inqmlmodule org.kde.kirigami

Use this component when you want to explain details or usage of a
feature of the UI, but the explanation is too long to fit in an inline
label, and too important to put in a hover tooltip and risk the user
missing it.

"Example of ContextualHelpButton usage"

Example usage: \qml import QtQuick.Controls as QQC2 import
QtQuick.Layouts import org.kde.kirigami as Kirigami

RowLayout { spacing: Kirigami.Units.smallSpacing

QQC2.CheckBox { text: i18n("Allow screen tearing in fullscreen windows")
}

Kirigami.ContextualHelpButton { toolTipText: i18n("With most displays,
screen tearing reduces latency at the cost of some visual fidelity at
high framerates. Note that not all graphics drivers support this
setting.") } }

\endqml

Definition at line
<a href="ContextualHelpButton_8qml_source.html#l00045" class="el">45</a>
of file <a href="ContextualHelpButton_8qml_source.html"
class="el">ContextualHelpButton.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a6ce4bb38955d34742fa44c61beb672e2"></span>

## <span class="permalink">[◆ ](#a6ce4bb38955d34742fa44c61beb672e2)</span>toolTipText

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
<td class="memname">alias ContextualHelpButton::toolTipText</td>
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

\qmlproperty string <a href="#a6ce4bb38955d34742fa44c61beb672e2"
class="el">ContextualHelpButton::toolTipText</a>

Definition at line
<a href="ContextualHelpButton_8qml_source.html#l00050" class="el">50</a>
of file <a href="ContextualHelpButton_8qml_source.html"
class="el">ContextualHelpButton.qml</a>.

</div>

</div>

<span id="a055cc87ee98bafcdcb0ca7bd6ecf7d68"></span>

## <span class="permalink">[◆ ](#a055cc87ee98bafcdcb0ca7bd6ecf7d68)</span>toolTipVisible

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
<td class="memname">bool ContextualHelpButton::toolTipVisible</td>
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

Definition at line
<a href="ContextualHelpButton_8qml_source.html#l00053" class="el">53</a>
of file <a href="ContextualHelpButton_8qml_source.html"
class="el">ContextualHelpButton.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="ContextualHelpButton_8qml_source.html"
  class="el">ContextualHelpButton.qml</a>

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
