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

LoadingPlaceholder.qml

</div>

</div>

</div>

<div class="contents">

<div class="fragment">

<div class="line">

<span id="l00001"></span><span class="lineno">
1</span><span class="comment">// SPDX-FileCopyrightText: 2022 Felipe
Kinoshita \<kinofhek@gmail.com\></span>

</div>

<div class="line">

<span id="l00002"></span><span class="lineno">
2</span><span class="comment">// SPDX-License-Identifier:
LGPL-2.0-or-later</span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno"> 3</span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="keyword">import</span> QtQuick

</div>

<div class="line">

<span id="l00005"></span><span class="lineno"> 5</span>import
QtQuick.Controls as QQC2

</div>

<div class="line">

<span id="l00006"></span><span class="lineno"> 6</span>import
QtQuick.Layouts

</div>

<div class="line">

<span id="l00007"></span><span class="lineno"> 7</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>import
org.kde.kirigami.controls as KC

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
11</span><span class="comment"> \qmltype LoadingPlaceholder</span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment"> \inherits PlaceholderMessage</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> \brief A placeholder for loading
pages.</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> Example usage:</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \qml</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> Kirigami.Page {</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> Kirigami.LoadingPlaceholder {</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> anchors.centerIn: parent</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \endqml</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> \qml</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> Kirigami.Page {</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> Kirigami.LoadingPlaceholder {</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> anchors.centerIn: parent</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> determinate: true</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> progressBar.value: loadingValue</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> }</span>

</div>

<div id="foldopen00034" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00034"></span><span class="lineno">
<a href="classLoadingPlaceholder.html" class="line">34</a></span><span class="comment">
\endqml</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span>KC.PlaceholderMessage {

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> id:
loadingPlaceholder

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> \brief This property holds whether the
loading message shows a</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> determinate progress bar or not.</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> This should be true if you want to
display the actual</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> percentage when it's loading.</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
<a href="classLoadingPlaceholder.html#afdc5224f05b1d66adf530031dd12ed7f"
class="line">45</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> \default false</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> property bool
determinate: false

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> \qmlproperty ProgressBar
LoadingPlaceholder::progressBar</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
<a href="classLoadingPlaceholder.html#a316662263112dc7a18c335f4b7488969"
class="line">53</a></span><span class="comment"> \brief This property
holds a progress bar.</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> This should be used to access the
progress bar to change its value.</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span> property alias
progressBar: \_progressBar

</div>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> text:
qsTr("Loading…")

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>
QQC2.ProgressBar {

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
<span class="keywordtype">id</span>: \_progressBar

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>
Layout.alignment: Qt.AlignHCenter

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>
Layout.fillWidth: true

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>
Layout.maximumWidth: Platform.Units.gridUnit \* 20

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> indeterminate:
!loadingPlaceholder.<a href="classLoadingPlaceholder.html#afdc5224f05b1d66adf530031dd12ed7f"
class="code hl_property">determinate</a>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> from: 0

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> to: 100

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> }

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>}

</div>

<div id="aclassLoadingPlaceholder_html_afdc5224f05b1d66adf530031dd12ed7f"
class="ttc">

<div class="ttname">

[LoadingPlaceholder::determinate](classLoadingPlaceholder.html#afdc5224f05b1d66adf530031dd12ed7f)

</div>

<div class="ttdeci">

bool determinate

</div>

<div class="ttdoc">

This property holds whether the loading message shows a determinate
progress bar or not.

</div>

<div class="ttdef">

**Definition** [LoadingPlaceholder.qml:45](#l00045)

</div>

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
