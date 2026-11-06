<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# ListItemDragHandle

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=ListItemDragHandle)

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

ListItemDragHandle Class Reference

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
<tr id="r_a9cc31d695c6493a63e6ac48c978d03e6"
class="memitem:a9cc31d695c6493a63e6ac48c978d03e6">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a9cc31d695c6493a63e6ac48c978d03e6"
class="el">dragActive</a></td>
</tr>
<tr id="r_a89642eb24d7e05934cb64fbe6d8bdf2b"
class="memitem:a89642eb24d7e05934cb64fbe6d8bdf2b">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a89642eb24d7e05934cb64fbe6d8bdf2b"
class="el">incrementalMoves</a></td>
</tr>
<tr id="r_ae8aa38932660276b66d033339a2b3afd"
class="memitem:ae8aa38932660276b66d033339a2b3afd">
<td class="memItemLeft">Item </td>
<td class="memItemRight"><a href="#ae8aa38932660276b66d033339a2b3afd"
class="el">listItem</a></td>
</tr>
<tr id="r_ace12ac658f1f1b0f7801e1eb5683b65a"
class="memitem:ace12ac658f1f1b0f7801e1eb5683b65a">
<td class="memItemLeft">ListView </td>
<td class="memItemRight"><a href="#ace12ac658f1f1b0f7801e1eb5683b65a"
class="el">listView</a></td>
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
<tr id="r_a8d1d753e9b6df9ae17014a384c2d1ac2"
class="memitem:a8d1d753e9b6df9ae17014a384c2d1ac2">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a8d1d753e9b6df9ae17014a384c2d1ac2"
class="el">dropped</a> (int oldIndex, int newIndex)</td>
</tr>
<tr id="r_a2d4d56cbc7e01cff49dac009d8af0c4a"
class="memitem:a2d4d56cbc7e01cff49dac009d8af0c4a">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a2d4d56cbc7e01cff49dac009d8af0c4a"
class="el">moveRequested</a> (int oldIndex, int newIndex)</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

A handle to reorder items in a view.

\qmltype <a href="classListItemDragHandle.html" class="el"
title="A handle to reorder items in a view.">ListItemDragHandle</a>
\inqmlmodule org.kde.kirigami

Implements a drag handle supposed to be in items in ListViews to reorder
items.

The ListView must visualize a model which supports item reordering, such
as ListModel.move() or QAbstractItemModel instances with moveRows()
correctly implemented.

In order for <a href="classListItemDragHandle.html" class="el"
title="A handle to reorder items in a view.">ListItemDragHandle</a> to
work correctly, the listItem that is being dragged should not directly
be the delegate of the ListView, but a child of it.

<div class="fragment">

<div class="line">

<span class="keyword">import</span> QtQuick

</div>

<div class="line">

import QtQuick.Layouts

</div>

<div class="line">

import QtQuick.Controls as QQC2

</div>

<div class="line">

import org.kde.kirigami as Kirigami

</div>

<div class="line">

...

</div>

<div class="line">

Component {

</div>

<div class="line">

id: delegateComponent

</div>

<div class="line">

QQC2.ItemDelegate {

</div>

<div class="line">

id: listItem

</div>

<div class="line">

contentItem: RowLayout {

</div>

<div class="line">

Kirigami.ListItemDragHandle {

</div>

<div class="line">

listItem: listItem

</div>

<div class="line">

listView: mainList

</div>

<div class="line">

onMoveRequested: (oldIndex, newIndex) =\> {

</div>

<div class="line">

listModel.move(oldIndex, newIndex, 1);

</div>

<div class="line">

}

</div>

<div class="line">

}

</div>

<div class="line">

QQC2.Label {

</div>

<div class="line">

text: model.label

</div>

<div class="line">

}

</div>

<div class="line">

}

</div>

<div class="line">

}

</div>

<div class="line">

}

</div>

<div class="line">

ListView {

</div>

<div class="line">

id: mainList

</div>

<div class="line">

</div>

<div class="line">

model: ListModel {

</div>

<div class="line">

id: listModel

</div>

<div class="line">

ListElement {

</div>

<div class="line">

label: <span class="stringliteral">"Item 1"</span>

</div>

<div class="line">

}

</div>

<div class="line">

ListElement {

</div>

<div class="line">

label: <span class="stringliteral">"Item 2"</span>

</div>

<div class="line">

}

</div>

<div class="line">

ListElement {

</div>

<div class="line">

label: <span class="stringliteral">"Item 3"</span>

</div>

<div class="line">

}

</div>

<div class="line">

}

</div>

<div class="line">

<span class="comment">//this is optional to make list items animated
when reordered</span>

</div>

<div class="line">

moveDisplaced: Transition {

</div>

<div class="line">

YAnimator {

</div>

<div class="line">

duration: Kirigami.Units.longDuration

</div>

<div class="line">

easing.type: Easing.InOutQuad

</div>

<div class="line">

}

</div>

<div class="line">

}

</div>

<div class="line">

delegate: Loader {

</div>

<div class="line">

width: mainList.width

</div>

<div class="line">

sourceComponent: delegateComponent

</div>

<div class="line">

}

</div>

<div class="line">

}

</div>

<div class="line">

...

</div>

</div>

Definition at line
<a href="ListItemDragHandle_8qml_source.html#l00078" class="el">78</a>
of file <a href="ListItemDragHandle_8qml_source.html"
class="el">ListItemDragHandle.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a9cc31d695c6493a63e6ac48c978d03e6"></span>

## <span class="permalink">[◆ ](#a9cc31d695c6493a63e6ac48c978d03e6)</span>dragActive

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
<td class="memname">alias ListItemDragHandle::dragActive</td>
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

This property holds the fact that the handle is being dragged.

Remarks  
This property is read-only

Definition at line
<a href="ListItemDragHandle_8qml_source.html#l00098" class="el">98</a>
of file <a href="ListItemDragHandle_8qml_source.html"
class="el">ListItemDragHandle.qml</a>.

</div>

</div>

<span id="a89642eb24d7e05934cb64fbe6d8bdf2b"></span>

## <span class="permalink">[◆ ](#a89642eb24d7e05934cb64fbe6d8bdf2b)</span>incrementalMoves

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
<td class="memname">bool ListItemDragHandle::incrementalMoves</td>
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

This property holds the fact that we are doing incremental move requests
or not.

Definition at line
<a href="ListItemDragHandle_8qml_source.html#l00093" class="el">93</a>
of file <a href="ListItemDragHandle_8qml_source.html"
class="el">ListItemDragHandle.qml</a>.

</div>

</div>

<span id="ae8aa38932660276b66d033339a2b3afd"></span>

## <span class="permalink">[◆ ](#ae8aa38932660276b66d033339a2b3afd)</span>listItem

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
<td class="memname">Item ListItemDragHandle::listItem</td>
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

This property holds the delegate that will be dragged around.

Note  
This item must be a child of the actual ListView's delegate.

Definition at line
<a href="ListItemDragHandle_8qml_source.html#l00085" class="el">85</a>
of file <a href="ListItemDragHandle_8qml_source.html"
class="el">ListItemDragHandle.qml</a>.

</div>

</div>

<span id="ace12ac658f1f1b0f7801e1eb5683b65a"></span>

## <span class="permalink">[◆ ](#ace12ac658f1f1b0f7801e1eb5683b65a)</span>listView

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
<td class="memname">ListView ListItemDragHandle::listView</td>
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

This property holds the ListView that the delegate belong to.

Definition at line
<a href="ListItemDragHandle_8qml_source.html#l00089" class="el">89</a>
of file <a href="ListItemDragHandle_8qml_source.html"
class="el">ListItemDragHandle.qml</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a8d1d753e9b6df9ae17014a384c2d1ac2"></span>

## <span class="permalink">[◆ ](#a8d1d753e9b6df9ae17014a384c2d1ac2)</span>dropped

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
<td class="memname">void ListItemDragHandle::dropped</td>
<td>(</td>
<td class="paramtype">int</td>
<td class="paramname"><span
class="paramname"><em>oldIndex</em></span>,</td>
</tr>
<tr>
<td class="paramkey"></td>
<td></td>
<td class="paramtype">int</td>
<td class="paramname"><span
class="paramname"><em>newIndex</em></span> )</td>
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

This signal is emitted when the drag operation is complete and the item
has been dropped in the new final position.

*oldIndex* The index the item is currently at.

*newIndex* The index we want to drop the item to.

</div>

</div>

<span id="a2d4d56cbc7e01cff49dac009d8af0c4a"></span>

## <span class="permalink">[◆ ](#a2d4d56cbc7e01cff49dac009d8af0c4a)</span>moveRequested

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
<td class="memname">void ListItemDragHandle::moveRequested</td>
<td>(</td>
<td class="paramtype">int</td>
<td class="paramname"><span
class="paramname"><em>oldIndex</em></span>,</td>
</tr>
<tr>
<td class="paramkey"></td>
<td></td>
<td class="paramtype">int</td>
<td class="paramname"><span
class="paramname"><em>newIndex</em></span> )</td>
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

This signal is emitted when the drag handle wants to move the item in
the model.

The following example does the move in the case a ListModel is used:

<div class="fragment">

<div class="line">

onMoveRequested: (oldIndex, newIndex) =\> {

</div>

<div class="line">

listModel.move(oldIndex, newIndex, 1);

</div>

<div class="line">

}

</div>

</div>

*oldIndex* The index the item is currently at.

*newIndex* The index we want to move the item to.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="ListItemDragHandle_8qml_source.html"
  class="el">ListItemDragHandle.qml</a>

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
