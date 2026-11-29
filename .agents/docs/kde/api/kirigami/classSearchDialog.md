<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# SearchDialog

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=SearchDialog)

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

SearchDialog Class Reference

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
<tr id="r_a95de4340c93e82229659e2ab675edcf8"
class="memitem:a95de4340c93e82229659e2ab675edcf8">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a95de4340c93e82229659e2ab675edcf8"
class="el">count</a></td>
</tr>
<tr id="r_a0ca0675f619c258d81e2ddc58de9ae5c"
class="memitem:a0ca0675f619c258d81e2ddc58de9ae5c">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a0ca0675f619c258d81e2ddc58de9ae5c"
class="el">currentItem</a></td>
</tr>
<tr id="r_a8bcc41bd879399ad531406a8a1d55f2d"
class="memitem:a8bcc41bd879399ad531406a8a1d55f2d">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a8bcc41bd879399ad531406a8a1d55f2d"
class="el">delegate</a></td>
</tr>
<tr id="r_acc648365380b33f6d5cf4af2a7ae2e26"
class="memitem:acc648365380b33f6d5cf4af2a7ae2e26">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#acc648365380b33f6d5cf4af2a7ae2e26"
class="el">emptyHelpfulAction</a></td>
</tr>
<tr id="r_a86b263ec88e13c3fd84055f787631a05"
class="memitem:a86b263ec88e13c3fd84055f787631a05">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a86b263ec88e13c3fd84055f787631a05"
class="el">emptyIcon</a></td>
</tr>
<tr id="r_a3b0e24b2a706fedd4477be4f0c4c2131"
class="memitem:a3b0e24b2a706fedd4477be4f0c4c2131">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a3b0e24b2a706fedd4477be4f0c4c2131"
class="el">emptyText</a></td>
</tr>
<tr id="r_a547a6be7e1d3ea8f7f5a1aa02df777b9"
class="memitem:a547a6be7e1d3ea8f7f5a1aa02df777b9">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a547a6be7e1d3ea8f7f5a1aa02df777b9"
class="el">model</a></td>
</tr>
<tr id="r_aed39245f50757ef1fa533e7a3ef800d9"
class="memitem:aed39245f50757ef1fa533e7a3ef800d9">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#aed39245f50757ef1fa533e7a3ef800d9"
class="el">searchFieldLeftActions</a></td>
</tr>
<tr id="r_a77d571e0d0543eff11842b13e77f138b"
class="memitem:a77d571e0d0543eff11842b13e77f138b">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a77d571e0d0543eff11842b13e77f138b"
class="el">searchFieldPlaceholderText</a></td>
</tr>
<tr id="r_ae211a275f220527e49623400bbd0f7f9"
class="memitem:ae211a275f220527e49623400bbd0f7f9">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#ae211a275f220527e49623400bbd0f7f9"
class="el">searchFieldRightActions</a></td>
</tr>
<tr id="r_a7116add1459cc19187b12d26bdce0d65"
class="memitem:a7116add1459cc19187b12d26bdce0d65">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a7116add1459cc19187b12d26bdce0d65"
class="el">section</a></td>
</tr>
<tr id="r_a51ea9d21cd19244be217ada86d6582ee"
class="memitem:a51ea9d21cd19244be217ada86d6582ee">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a51ea9d21cd19244be217ada86d6582ee"
class="el">text</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

A dialog to let's you do a global search across your applications
documents, chat rooms and more.

\qmltype <a href="classSearchDialog.html" class="el"
title="A dialog to let&#39;s you do a global search across your applications documents, chat rooms and more.">SearchDialog</a>
\inqmlmodule org.kde.kirigami.dialogs

Example usage for a chat app where we want to quickly search for a room.

\qml import QtQuick import org.kde.kitemmodels as KItemModels import
org.kde.kirigami as Kirigami

Kirigami.SearchDialog { id: root

onTextChanged: { sortModel.filterString = text; } onAccepted:
listView.currentItem.clicked()

emptyText: i18nc("Placeholder message", "No room found.")

model: KItemModels.KSortFilterProxyModel { id: sortModel

sourceModel: RoomModel { } }

delegate: RoomDelegate { onClicked: root.close() }

Shortcut { sequence: "Ctrl+K" onActivated: root.open() } } \endqml

Note  
This component is unsuitable on mobile. Instead on mobile prefer to use
a separate page for the search.

By default, the title and standardButtons property are ignored.

<!-- -->

Since  
6.3

Definition at line
<a href="SearchDialog_8qml_source.html#l00059" class="el">59</a> of file
<a href="SearchDialog_8qml_source.html" class="el">SearchDialog.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a95de4340c93e82229659e2ab675edcf8"></span>

## <span class="permalink">[◆ ](#a95de4340c93e82229659e2ab675edcf8)</span>count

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
<td class="memname">alias SearchDialog::count</td>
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

\qmlproperty int <a href="#a95de4340c93e82229659e2ab675edcf8"
class="el">SearchDialog::count</a> This property holds the number of
search results displayed in the internal ListView.

Definition at line
<a href="SearchDialog_8qml_source.html#l00113" class="el">113</a> of
file
<a href="SearchDialog_8qml_source.html" class="el">SearchDialog.qml</a>.

</div>

</div>

<span id="a0ca0675f619c258d81e2ddc58de9ae5c"></span>

## <span class="permalink">[◆ ](#a0ca0675f619c258d81e2ddc58de9ae5c)</span>currentItem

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
<td class="memname">alias SearchDialog::currentItem</td>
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

\qmlproperty Item <a href="#a0ca0675f619c258d81e2ddc58de9ae5c"
class="el">SearchDialog::currentItem</a> This property holds an alias to
the currentItem component of the internal ListView.

Definition at line
<a href="SearchDialog_8qml_source.html#l00075" class="el">75</a> of file
<a href="SearchDialog_8qml_source.html" class="el">SearchDialog.qml</a>.

</div>

</div>

<span id="a8bcc41bd879399ad531406a8a1d55f2d"></span>

## <span class="permalink">[◆ ](#a8bcc41bd879399ad531406a8a1d55f2d)</span>delegate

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
<td class="memname">alias SearchDialog::delegate</td>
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

\qmlproperty Component <a href="#a8bcc41bd879399ad531406a8a1d55f2d"
class="el">SearchDialog::delegate</a> This property holds an alias to
the delegate component of the internal ListView.

Definition at line
<a href="SearchDialog_8qml_source.html#l00070" class="el">70</a> of file
<a href="SearchDialog_8qml_source.html" class="el">SearchDialog.qml</a>.

</div>

</div>

<span id="acc648365380b33f6d5cf4af2a7ae2e26"></span>

## <span class="permalink">[◆ ](#acc648365380b33f6d5cf4af2a7ae2e26)</span>emptyHelpfulAction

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
<td class="memname">alias SearchDialog::emptyHelpfulAction</td>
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

Helpful action when the list is empty.

\qmlproperty <a href="classAction.html" class="el"
title="An item that represents an abstract Action.">Action</a>
<a href="#acc648365380b33f6d5cf4af2a7ae2e26" class="el"
title="Helpful action when the list is empty.">SearchDialog::emptyHelpfulAction</a>

This property holds an alias to the helpful action of the placeholder
message when the internal list view is empty.

Since  
6.10

Definition at line
<a href="SearchDialog_8qml_source.html#l00140" class="el">140</a> of
file
<a href="SearchDialog_8qml_source.html" class="el">SearchDialog.qml</a>.

</div>

</div>

<span id="a86b263ec88e13c3fd84055f787631a05"></span>

## <span class="permalink">[◆ ](#a86b263ec88e13c3fd84055f787631a05)</span>emptyIcon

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
<td class="memname">alias SearchDialog::emptyIcon</td>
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

\qmlproperty string SearchDialog::emptyIcon.name \qmlproperty string
SearchDialog::emptyIcon.source \qmlproperty int
SearchDialog::emptyIcon.width \qmlproperty int
SearchDialog::emptyIcon.height \qmlproperty color
SearchDialog::emptyIcon.color

This property holds an alias to the placeholder message icon displayed
when the internal list view is empty.

Definition at line
<a href="SearchDialog_8qml_source.html#l00130" class="el">130</a> of
file
<a href="SearchDialog_8qml_source.html" class="el">SearchDialog.qml</a>.

</div>

</div>

<span id="a3b0e24b2a706fedd4477be4f0c4c2131"></span>

## <span class="permalink">[◆ ](#a3b0e24b2a706fedd4477be4f0c4c2131)</span>emptyText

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
<td class="memname">alias SearchDialog::emptyText</td>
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

\qmlproperty string <a href="#a3b0e24b2a706fedd4477be4f0c4c2131"
class="el">SearchDialog::emptyText</a> This property holds an alias to
the placeholder message text displayed when the internal list view is
empty.

Definition at line
<a href="SearchDialog_8qml_source.html#l00119" class="el">119</a> of
file
<a href="SearchDialog_8qml_source.html" class="el">SearchDialog.qml</a>.

</div>

</div>

<span id="a547a6be7e1d3ea8f7f5a1aa02df777b9"></span>

## <span class="permalink">[◆ ](#a547a6be7e1d3ea8f7f5a1aa02df777b9)</span>model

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
<td class="memname">alias SearchDialog::model</td>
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

\qmlproperty model <a href="#a547a6be7e1d3ea8f7f5a1aa02df777b9"
class="el">SearchDialog::model</a> This property holds an alias to the
model of the internal ListView.

Definition at line
<a href="SearchDialog_8qml_source.html#l00065" class="el">65</a> of file
<a href="SearchDialog_8qml_source.html" class="el">SearchDialog.qml</a>.

</div>

</div>

<span id="aed39245f50757ef1fa533e7a3ef800d9"></span>

## <span class="permalink">[◆ ](#aed39245f50757ef1fa533e7a3ef800d9)</span>searchFieldLeftActions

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
<td class="memname">alias SearchDialog::searchFieldLeftActions</td>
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

\qmlproperty list\<Action\> <a href="#aed39245f50757ef1fa533e7a3ef800d9"
class="el">SearchDialog::searchFieldLeftActions</a> This property holds
an alias to the left actions of the search field.

See also  
<a href="classActionTextField.html#ae624fe7c70a653d73a609e9eac899b90"
class="el">ActionTextField::leftActions</a>

Definition at line
<a href="SearchDialog_8qml_source.html#l00096" class="el">96</a> of file
<a href="SearchDialog_8qml_source.html" class="el">SearchDialog.qml</a>.

</div>

</div>

<span id="a77d571e0d0543eff11842b13e77f138b"></span>

## <span class="permalink">[◆ ](#a77d571e0d0543eff11842b13e77f138b)</span>searchFieldPlaceholderText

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
<td class="memname">alias SearchDialog::searchFieldPlaceholderText</td>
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

\qmlproperty string <a href="#a77d571e0d0543eff11842b13e77f138b"
class="el">SearchDialog::searchFieldPlaceholderText</a> The placeholder
text shown in the (empty) search field.

Definition at line
<a href="SearchDialog_8qml_source.html#l00108" class="el">108</a> of
file
<a href="SearchDialog_8qml_source.html" class="el">SearchDialog.qml</a>.

</div>

</div>

<span id="ae211a275f220527e49623400bbd0f7f9"></span>

## <span class="permalink">[◆ ](#ae211a275f220527e49623400bbd0f7f9)</span>searchFieldRightActions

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
<td class="memname">alias SearchDialog::searchFieldRightActions</td>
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

\qmlproperty list\<Action\> <a href="#ae211a275f220527e49623400bbd0f7f9"
class="el">SearchDialog::searchFieldRightActions</a> This property holds
an alias to the right actions of the search field.

See also  
<a href="classActionTextField.html#adb76cba116b1db22f54ebc5408a17694"
class="el">ActionTextField::rightActions</a>

Definition at line
<a href="SearchDialog_8qml_source.html#l00103" class="el">103</a> of
file
<a href="SearchDialog_8qml_source.html" class="el">SearchDialog.qml</a>.

</div>

</div>

<span id="a7116add1459cc19187b12d26bdce0d65"></span>

## <span class="permalink">[◆ ](#a7116add1459cc19187b12d26bdce0d65)</span>section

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
<td class="memname">alias SearchDialog::section</td>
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

\qmlproperty enumeration SearchDialog::section.criteria \qmlproperty
Component SearchDialog::section.delegate \qmlproperty enumneration
SearchDialog::section.labelPositioning \qmlproperty string
SearchDialog::section.property

This property holds an alias to the section component of the internal
ListView.

Definition at line
<a href="SearchDialog_8qml_source.html#l00084" class="el">84</a> of file
<a href="SearchDialog_8qml_source.html" class="el">SearchDialog.qml</a>.

</div>

</div>

<span id="a51ea9d21cd19244be217ada86d6582ee"></span>

## <span class="permalink">[◆ ](#a51ea9d21cd19244be217ada86d6582ee)</span>text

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
<td class="memname">alias SearchDialog::text</td>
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

\qmlproperty string <a href="#a51ea9d21cd19244be217ada86d6582ee"
class="el">SearchDialog::text</a> This property holds an alias to the
content of the search field.

Definition at line
<a href="SearchDialog_8qml_source.html#l00089" class="el">89</a> of file
<a href="SearchDialog_8qml_source.html" class="el">SearchDialog.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="SearchDialog_8qml_source.html" class="el">SearchDialog.qml</a>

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
