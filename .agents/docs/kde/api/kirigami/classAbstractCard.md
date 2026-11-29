<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# AbstractCard

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=AbstractCard)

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

AbstractCard Class Reference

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
<tr id="r_adb2ca584c4e4363f1aed250a44cfcf0b"
class="memitem:adb2ca584c4e4363f1aed250a44cfcf0b">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#adb2ca584c4e4363f1aed250a44cfcf0b"
class="el">footer</a></td>
</tr>
<tr id="r_aa6ad7e97ac40cdd11ef04e38e0a937a2"
class="memitem:aa6ad7e97ac40cdd11ef04e38e0a937a2">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#aa6ad7e97ac40cdd11ef04e38e0a937a2"
class="el">header</a></td>
</tr>
<tr id="r_a8d1328bcab476675be79d899286e1765"
class="memitem:a8d1328bcab476675be79d899286e1765">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#a8d1328bcab476675be79d899286e1765"
class="el">headerOrientation</a></td>
</tr>
<tr id="r_a43d80af4bc23baaa6512dce677b74971"
class="memitem:a43d80af4bc23baaa6512dce677b74971">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a43d80af4bc23baaa6512dce677b74971"
class="el">showClickFeedback</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

The base item for all kinds of cards.

\qmltype <a href="classAbstractCard.html" class="el"
title="The base item for all kinds of cards.">AbstractCard</a>
\inqmlmodule org.kde.kirigami \inherits ItemDelegate

A card is a visual object that groups its contents into a logical unit,
connecting them all together visually. Cards can be interactive and
clickable, or visual only, purely used for grouping.

<a href="classAbstractCard.html" class="el"
title="The base item for all kinds of cards.">AbstractCard</a> is an
empty card, providing just the styling and basic properties. Use an
<a href="classAbstractCard.html" class="el"
title="The base item for all kinds of cards.">AbstractCard</a> when you
want the visual styling and grouping of a card, but plan to fill it with
your own custom content layout. Content is organized into three
properties: `header`, `contentItem`, and `footer`.

The \l <a href="classCard.html" class="el"
title="Card with a standard layout.">Card</a> component provides a
standard layout if your needs are less custom.

Since  
2.4

Definition at line
<a href="controls_2AbstractCard_8qml_source.html#l00007"
class="el">7</a> of file
<a href="controls_2AbstractCard_8qml_source.html"
class="el">controls/AbstractCard.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="adb2ca584c4e4363f1aed250a44cfcf0b"></span>

## <span class="permalink">[◆ ](#adb2ca584c4e4363f1aed250a44cfcf0b)</span>footer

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
<td class="memname">alias AbstractCard::footer</td>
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

This property holds an item that serves as a footer.

\qmlproperty Item footer

This item will be positioned at the bottom if headerOrientation is
Qt.Vertical or on the right if it is Qt.Horizontal.

\default null

Definition at line
<a href="templates_2AbstractCard_8qml_source.html#l00063"
class="el">63</a> of file
<a href="templates_2AbstractCard_8qml_source.html"
class="el">templates/AbstractCard.qml</a>.

</div>

</div>

<span id="aa6ad7e97ac40cdd11ef04e38e0a937a2"></span>

## <span class="permalink">[◆ ](#aa6ad7e97ac40cdd11ef04e38e0a937a2)</span>header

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
<td class="memname">alias AbstractCard::header</td>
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

This property holds an item that serves as a header.

\qmlproperty Item header

This item will be positioned on top if headerOrientation is Qt.Vertical
or on the left if it is Qt.Horizontal.

\default null

Definition at line
<a href="templates_2AbstractCard_8qml_source.html#l00043"
class="el">43</a> of file
<a href="templates_2AbstractCard_8qml_source.html"
class="el">templates/AbstractCard.qml</a>.

</div>

</div>

<span id="a8d1328bcab476675be79d899286e1765"></span>

## <span class="permalink">[◆ ](#a8d1328bcab476675be79d899286e1765)</span>headerOrientation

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
<td class="memname">int AbstractCard::headerOrientation</td>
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

This property sets the card's orientation. \list.

- Qt.Vertical: the header will be positioned on top
- Qt.Horizontal: the header will be positioned on the leading side
  \endlist

\default Qt.Vertical

Definition at line
<a href="templates_2AbstractCard_8qml_source.html#l00053"
class="el">53</a> of file
<a href="templates_2AbstractCard_8qml_source.html"
class="el">templates/AbstractCard.qml</a>.

</div>

</div>

<span id="a43d80af4bc23baaa6512dce677b74971"></span>

## <span class="permalink">[◆ ](#a43d80af4bc23baaa6512dce677b74971)</span>showClickFeedback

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
<td class="memname">bool AbstractCard::showClickFeedback</td>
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

This property sets whether clicking or tapping on the card shows visual
click feedback.

Use this if you want the card to perform an action in its `onClicked`
signal handler.

\default false

Definition at line
<a href="templates_2AbstractCard_8qml_source.html#l00073"
class="el">73</a> of file
<a href="templates_2AbstractCard_8qml_source.html"
class="el">templates/AbstractCard.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="controls_2AbstractCard_8qml_source.html"
  class="el">controls/AbstractCard.qml</a>
- <a href="templates_2AbstractCard_8qml_source.html"
  class="el">templates/AbstractCard.qml</a>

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
