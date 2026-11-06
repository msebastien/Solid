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

CardsListView.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2018 Marco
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

<span id="l00009"></span><span class="lineno">
9</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="comment"> \qmltype CardsListView</span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"> \brief A ListView that can have
AbstractCard as its delegate.</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> This control will automatically assign
the proper spacings</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> and margins around the cards adhering to
the design guidelines.</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> CardsListView should be used only with
cards which can look good at any</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> horizontal size, so it is recommended to
directly use AbstractCard with an</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> appropriate layout inside, because they
are stretching for the whole list width.</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> Therefore, it is discouraged to use it
with the Card type.</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> The choice between using this view with
AbstractCard or a normal ListView</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> is purely a choice based on aesthetics
alone.</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> It is recommended to use default
values.</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"></span>

</div>

<div id="foldopen00030" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00030"></span><span class="lineno">
<a href="classCardsListView.html" class="line">30</a></span><span class="comment">
\since 2.4</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>ListView {

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> id: root

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> spacing:
Platform.Units.largeSpacing \* 2

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> topMargin:
headerPositioning !== ListView.InlineHeader ? spacing : 0

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> rightMargin:
Platform.Units.largeSpacing \* 2

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> leftMargin:
Platform.Units.largeSpacing \* 2

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span> contentWidth:
width - rightMargin - leftMargin

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> reuseItems:
true

</div>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
headerPositioning: ListView.OverlayHeader

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> Keys.onPressed:
event =\> {

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> if (event.key
=== Qt.Key_Home) {

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>
positionViewAtBeginning();

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span> currentIndex =
0;

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
<span class="keyword">event</span>.accepted =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> }

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (event.key === Qt.Key_End) {

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
positionViewAtEnd();

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> currentIndex =
count - 1;

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
<span class="keyword">event</span>.accepted =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span> }

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> }

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>}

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
