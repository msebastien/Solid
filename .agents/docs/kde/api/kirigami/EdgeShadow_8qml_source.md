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

EdgeShadow.qml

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

<span id="l00010"></span><span class="lineno"> 10</span>Item {

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span> id: shadow

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>
<span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment"> \brief This property holds the edge of
the shadow that will determine the direction of the gradient.</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"> The acceptable values are:</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> - Qt.TopEdge: the top edge of the
content item.</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> - Qt.LeftEdge: the left edge of the
content item</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> - Qt.RightEdge: the right edge of the
content item.</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> - Qt.BottomEdge: the bottom edge of the
content item.</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \sa Qt::Edges</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span> property int
edge: Qt.LeftEdge

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span> property int
radius: Platform.Units.cornerRadius

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> implicitWidth:
radius

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> implicitHeight:
radius

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> Rectangle {

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span> x: shadow.width
/ 2 - width / 2

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> y:
shadow.height / 2 - height / 2

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> width:
(shadow.edge === Qt.LeftEdge \|\| shadow.edge === Qt.RightEdge) ?
shadow.height : shadow.width

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> height:
(shadow.edge === Qt.LeftEdge \|\| shadow.edge === Qt.RightEdge) ?
shadow.width : shadow.height

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> rotation: {

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> switch
(shadow.edge) {

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> case
Qt.TopEdge: return 0;

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>
<span class="keywordflow">case</span> Qt.LeftEdge:
<span class="keywordflow">return</span> 270;

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>
<span class="keywordflow">case</span> Qt.RightEdge:
<span class="keywordflow">return</span> 90;

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
<span class="keywordflow">case</span> Qt.BottomEdge:
<span class="keywordflow">return</span> 180;

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> }

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span> }

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> gradient:
Gradient {

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> GradientStop {

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> position: 0.0

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> color:
Qt.rgba(0, 0, 0, 0.25)

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span> }

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span> GradientStop {

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> position: 0.20

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> color:
Qt.rgba(0, 0, 0, 0.1)

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span> }

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> GradientStop {

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span> position: 0.35

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span> color:
Qt.rgba(0, 0, 0, 0.02)

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> }

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span> GradientStop {

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> position: 1.0

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span> color:
<span class="stringliteral">"transparent"</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> }

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> }

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> }

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>}

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>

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
