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

controls/OverlayDrawer.qml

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
QtQuick.Layouts

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>import
QtQuick.Templates as T

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import "private"
as KP

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="keyword">import</span> org.kde.kirigami.templates
as KT

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>import
org.kde.kirigami.platform as Platform

</div>

<div id="foldopen00013" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00013"></span><span class="lineno">
<a href="classOverlayDrawer.html" class="line">13</a></span>import
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>import
org.kde.kirigami.controls as KC

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>

</div>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>KT.OverlayDrawer
{

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span> id: root

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span> background:
Rectangle {

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span> color:
Platform.Theme.backgroundColor

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>
Primitives.Separator {

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span> id: separator

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>
LayoutMirroring.enabled: false

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span> anchors {

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> top: root.edge
=== Qt.TopEdge ? parent.bottom : (root.edge === Qt.BottomEdge ?
undefined : parent.top)

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span> left: root.edge
=== Qt.LeftEdge ? parent.right : (root.edge === Qt.RightEdge ? undefined
: parent.left)

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> right:
root.edge === Qt.RightEdge ? parent.left : (root.edge === Qt.LeftEdge ?
undefined : parent.right)

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> bottom:
root.edge === Qt.BottomEdge ? parent.top : (root.edge === Qt.TopEdge ?
undefined : parent.bottom)

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> topMargin:
segmentedSeparator.height

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> }

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> visible:
!root.modal

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>
Platform.Theme.inherit: false

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
Platform.Theme.colorSet: Platform.Theme.Header

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> }

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span> Item {

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> id:
segmentedSeparator

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
<span class="comment">// an alternative to segmented style is full
height</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> readonly
property bool shouldUseSegmentedStyle: {

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span> if (root.edge
!== Qt.LeftEdge && root.edge !== Qt.RightEdge) {

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span> return false;

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> }

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>
<span class="keywordflow">if</span> (root.collapsed) {

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> }

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
<span class="comment">// compatible header</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>
<span class="keyword">const</span> header = (root as
KC.GlobalDrawer)?.header ?? null;

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>
<span class="keywordflow">if</span> (header instanceof T.ToolBar \|\|
header instanceof KT.AbstractApplicationHeader) {

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
<span class="keywordflow">return</span>
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> }

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
<span class="comment">// or compatible content</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>
<span class="keywordflow">if</span> (root.contentItem instanceof
ColumnLayout && root.contentItem.children\[0\] instanceof T.ToolBar) {

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
<span class="keywordflow">return</span>
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> }

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span> }

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span> anchors {

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span> top: parent.top

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> left:
separator.left

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> right:
separator.right

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> }

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> height: {

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>
<span class="keywordflow">if</span> (root.edge !== Qt.LeftEdge &&
root.edge !== Qt.RightEdge) {

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>
<span class="keywordflow">return</span> 0;

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> }

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>
<span class="keywordflow">if</span> (typeof applicationWindow !==
<span class="stringliteral">"function"</span>) {

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>
<span class="keywordflow">return</span> 0;

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span> }

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>
<span class="keyword">const</span> window = applicationWindow();

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>
<span class="keyword">const</span> globalToolBar =
window.pageStack?.globalToolBar;

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>
<span class="keywordflow">if</span> (!globalToolBar) {

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>
<span class="keywordflow">return</span> 0;

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> }

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>
<span class="keywordflow">return</span> globalToolBar.preferredHeight;

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span> }

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> visible:
separator.visible

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
Primitives.Separator {

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>
LayoutMirroring.enabled: <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span> anchors {

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> fill: parent

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> topMargin:
segmentedSeparator.shouldUseSegmentedStyle ? Platform.Units.largeSpacing
: 0

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> bottomMargin:
segmentedSeparator.shouldUseSegmentedStyle ? Platform.Units.largeSpacing
: 0

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span> }

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span> Behavior on
anchors.topMargin {

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span> NumberAnimation
{

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span> easing.type:
Easing.InOutQuad

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> }

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span> }

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span> Behavior on
anchors.bottomMargin {

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
NumberAnimation {

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span> easing.type:
Easing.InOutQuad

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span> }

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span> }

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>
Platform.Theme.inherit: <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>
Platform.Theme.colorSet: Platform.Theme.Header

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span> }

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span> }

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> KP.EdgeShadow
{

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span> z: -2

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span> visible:
root.modal

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span> edge:
root.edge

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span> anchors {

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span> right:
root.edge === Qt.RightEdge ? parent.left : (root.edge === Qt.LeftEdge ?
undefined : parent.right)

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span> left:
root.edge === Qt.LeftEdge ? parent.right : (root.edge === Qt.RightEdge ?
undefined : parent.left)

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span> top: root.edge
=== Qt.TopEdge ? parent.bottom : (root.edge === Qt.BottomEdge ?
undefined : parent.top)

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span> bottom:
root.edge === Qt.BottomEdge ? parent.top : (root.edge === Qt.TopEdge ?
undefined : parent.bottom)

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span> }

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span> opacity:
root.position === 0 ? 0 : 1

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span> Behavior on
opacity {

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>
NumberAnimation {

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span> easing.type:
Easing.InOutQuad

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span> }

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span> }

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span> }

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span> }

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>}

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
