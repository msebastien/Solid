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

FlexColumn.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2020 Carson
Black \<uhhadd@gmail.com\></span>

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
QtQuick.Layouts

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="comment">//TODO KF6: how much is this used? can be
removed?</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment"> \qmltype FlexColumn</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"></span>

</div>

<div id="foldopen00016" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00016"></span><span class="lineno">
<a href="classFlexColumn.html" class="line">16</a></span><span class="comment">
\brief FlexColumn is a column that grows in width to a fixed cap.</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>ColumnLayout {

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span> id: \_\_outer

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
<a href="classFlexColumn.html#a559895029d5eb65ec81db153c293ae65"
class="line">20</a></span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span> default
property alias columnChildren: \_\_inner.children

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \brief This property holds the column's
offset from the cross axis.</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> Note that padding is applied on both
sides</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> when the column is aligned to a centered
cross axis.</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
<a href="classFlexColumn.html#a963b54d643b163d89d7a7670594573b7"
class="line">29</a></span><span class="comment"> default:
Kirigami.Units.largeSpacing</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> property real
padding: Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> \brief This property holds maximum
column width.</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
<a href="classFlexColumn.html#a9bf55e02b52acd52ea7b033913c5aa04"
class="line">35</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> default: Kirigami.Units.gridUnit \*
50</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span> property real
maximumWidth: Platform.Units.gridUnit \* 50

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> \brief This property sets column's
alignment when it hits its maximum width.</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
<a href="classFlexColumn.html#aaaa3f24d60bf75e9b92e6ba68b52b14c"
class="line">43</a></span><span class="comment"> default:
Qt.AlignHCenter \| Qt.AlignTop</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> \sa Qt.Alignment</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
<a href="classFlexColumn.html#a4ba8d27bfc58caa9936e886da0e72b43"
class="line">47</a></span> property int alignment: Qt.AlignHCenter \|
Qt.AlignTop

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> \brief This property holds the inner
column's width.</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span> property real
innerWidth: \_\_inner.width

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>
Layout.fillWidth: true

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
Layout.fillHeight: true

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span> enum CrossAxis
{

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> Left,

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> Center,

</div>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> Right

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span> }

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span> ColumnLayout {

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span> id: \_\_inner

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span> spacing:
\_\_outer.spacing

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>
Layout.maximumWidth: \_\_outer.maximumWidth

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
Layout.leftMargin: \_\_outer.alignment & Qt.AlignLeft \|\|
\_\_outer.alignment & Qt.AlignHCenter ? \_\_outer.padding : 0

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>
Layout.rightMargin: \_\_outer.alignment & Qt.AlignRight \|\|
\_\_outer.alignment & Qt.AlignHCenter ? \_\_outer.padding : 0

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>
Layout.alignment: \_\_outer.alignment

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> }

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>}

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
