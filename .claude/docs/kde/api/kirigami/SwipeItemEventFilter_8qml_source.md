<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# Kirigami2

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

SwipeItemEventFilter.qml

</div>

</div>

</div>

<div class="contents">

<div class="fragment">

<div class="line">

<span id="l00001"></span><span class="lineno">
1</span><span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00002"></span><span class="lineno">
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2016 Marco
Martin \<mart@kde.org\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="comment"> \* SPDX-License-Identifier:
LGPL-2.0-or-later</span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno">
5</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00006"></span><span class="lineno"> 6</span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno">
7</span><span class="keyword">import</span> QtQuick

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>MouseArea {

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span> id: swipeFilter

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span> anchors {

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span> right:
parent.right

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span> top: parent.top

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span> bottom:
parent.bottom

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span> }

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span> z: 99999

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span> property Item
currentItem

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span> property real
peek

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>
preventStealing: true

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span> width:
Platform.Units.gridUnit

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> onPressed:
mouse =\> {

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> const mapped =
mapToItem(parent.flickableItem.contentItem, mouse.x, mouse.y);

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span> currentItem =
parent.flickableItem.itemAt(mapped.x, mapped.y);

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> }

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>
onPositionChanged: mouse =\> {

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>
<span class="keyword">const</span> mapped =
mapToItem(parent.flickableItem.contentItem, mouse.x, mouse.y);

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> currentItem =
parent.flickableItem.itemAt(mapped.x, mapped.y);

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> peek = 1 -
mapped.x / parent.flickableItem.contentItem.width;

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> }

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>}

</div>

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
