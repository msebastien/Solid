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

templates/AbstractApplicationHeader.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2015 Marco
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
QtQuick.Controls as QQC2

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
org.kde.kirigami.controls as KirigamiControls

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>import
org.kde.kirigami.layouts as KirigamiLayouts

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> \qmltype
AbstractApplicationHeader</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \brief An item that can be used as a
title for the application.</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> Scrolling the main page will make it
taller or shorter (through the point of going away)</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> It's a behavior similar to the typical
mobile web browser addressbar</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> the minimum, preferred and maximum
heights of the item can be controlled with:</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> \list</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \li minimumHeight: default is 0, i.e.
hidden</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> \li preferredHeight: default is
Units.gridUnit \* 1.6</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> \li maximumHeight: default is
Units.gridUnit \* 3</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> \endlist</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> To achieve a titlebar that stays
completely fixed just set the 3 sizes as the same.</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>Item {

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> id: root

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> z: 90

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> property real
minimumHeight: {

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> const window =
QQC2.ApplicationWindow.window as KirigamiControls.ApplicationWindow

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span> if (window) {

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> return
window.pageStack.globalToolBar.minimumHeight;

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (mainItem.applicationItem) {

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
<span class="keywordflow">return</span> (mainItem.applicationItem as
KirigamiControls.ApplicationItem).pageStack.globalToolBar.minimumHeight;

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> }

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
<span class="keywordflow">return</span> 0

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> }

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
<span class="comment">// Use an inline arrow function, referring to an
external normal function makes QV4 crash, see
https://bugreports.qt.io/browse/QTBUG-119395</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
<span class="keyword">property</span> real preferredHeight: {

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
<span class="keyword">const</span> window =
QQC2.ApplicationWindow.window as KirigamiControls.ApplicationWindow

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
<span class="keywordflow">if</span> (window) {

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> <a
href="classAbstractApplicationHeader.html#a9f28d5d099d7d5339b6988f5a3b2507e"
class="line">53</a></span> <span class="keywordflow">return</span>
window.pageStack.globalToolBar.preferredHeight;

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (mainItem.applicationItem) {

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
<span class="keywordflow">return</span> (mainItem.applicationItem as
KirigamiControls.ApplicationItem).pageStack.globalToolBar.preferredHeight;

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> }

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> <a
href="classAbstractApplicationHeader.html#a10d85a35bf5a3b384f75a18c33e2b076"
class="line">57</a></span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>
<span class="keywordflow">return</span>
mainItem.children.reduce((accumulator, item) =\> {

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
<span class="keywordflow">return</span> Math.max(accumulator,
item.implicitHeight);

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> }, 0) +
topPadding + bottomPadding

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span> }

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>
<span class="keyword">property</span> real maximumHeight: {

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>
<span class="keyword">const</span> window =
QQC2.ApplicationWindow.window as KirigamiControls.ApplicationWindow

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
<span class="keywordflow">if</span> (window) {

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>
<span class="keywordflow">return</span>
window.pageStack.globalToolBar.maximumHeight;

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (mainItem.applicationItem) {

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>
<span class="keywordflow">return</span> (mainItem.applicationItem as
KirigamiControls.ApplicationItem).pageStack.globalToolBar.maximumHeight;

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> }

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>
<span class="keywordflow">return</span> Platform.Units.gridUnit \* 3 +
topPadding + bottomPadding;

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> }

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> <a
href="classAbstractApplicationHeader.html#a972f632530ce1f57e4e542cd1d84e177"
class="line">77</a></span> <span class="keyword">property</span>
<span class="keywordtype">int</span> position: QQC2.ToolBar.Header

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>
<span class="keyword">property</span> KirigamiControls.PageRow pageRow:
\_\_appWindow?.pageStack ?? null

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>
<span class="keyword">property</span> KirigamiControls.Page page:
pageRow?.currentItem as KirigamiControls.Page ?? null

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> <a
href="classAbstractApplicationHeader.html#a4331b2634729a074843782cdd9176f58"
class="line">89</a></span> <span class="keywordflow">default</span>
<span class="keyword">property</span> alias <a
href="classAbstractApplicationHeader.html#a9f28d5d099d7d5339b6988f5a3b2507e"
class="code hl_property">contentItem</a>: mainItem.data

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> readonly
<span class="keyword">property</span>
<span class="keywordtype">int</span> <a
href="classAbstractApplicationHeader.html#a10d85a35bf5a3b384f75a18c33e2b076"
class="code hl_property">paintedHeight</a>: headerItem.y +
headerItem.height - 1

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>
<span class="keyword">property</span>
<span class="keywordtype">int</span> leftPadding:
Platform.Units.mediumSpacing

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>
<span class="keyword">property</span>
<span class="keywordtype">int</span> topPadding:
Platform.Units.mediumSpacing + (pageRow ? pageRow.SafeArea.margins.top :
0)

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span> property
<span class="keywordtype">int</span> rightPadding:
Platform.Units.mediumSpacing

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span> property int
bottomPadding: Platform.Units.mediumSpacing

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span> property bool
separatorVisible: true

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"> This property specifies whether the
header should be pushed back when</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"> scrolling using the touch
screen.</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span> property bool
<a
href="classAbstractApplicationHeader.html#a972f632530ce1f57e4e542cd1d84e177"
class="code hl_property">hideWhenTouchScrolling</a>:
root.pageRow?.globalToolBar.<a
href="classAbstractApplicationHeader.html#a972f632530ce1f57e4e542cd1d84e177"
class="code hl_property">hideWhenTouchScrolling</a> ?? false

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>
LayoutMirroring.enabled: Application.layoutDirection === Qt.RightToLeft

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>
LayoutMirroring.childrenInherit: true

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>
Platform.Theme.inherit: true

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>
<span class="comment">// FIXME: remove</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span> property
QtObject \_\_appWindow: typeof applicationWindow !==
<span class="stringliteral">"undefined"</span> ? applicationWindow() :
null

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
implicitHeight: preferredHeight

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>
Primitives.AlignedSize.height: preferredHeight

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="comment"> \brief This property holds the
background item.</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"> \note The background will be
automatically sized to fill the whole control.</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
134</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span> property Item
background

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>
onBackgroundChanged: {

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span> background.z =
-1;

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>
background.parent = headerItem;

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>
background.anchors.fill = headerItem;

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span> }

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>
Component.onCompleted: {

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>
<a href="classAppHeaderSizeGroup.html"
class="code hl_class">AppHeaderSizeGroup</a>.items.push(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span> let candidate
= parent;

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>
<span class="keywordflow">while</span> (candidate) {

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>
mainItem.applicationItem = candidate as
KirigamiControls.ApplicationItem;

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span>
<span class="keywordflow">if</span> (mainItem.applicationItem) {

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span> }

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span> candidate =
candidate.parent;

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span> }

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span> }

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>
onMinimumHeightChanged: implicitHeight = preferredHeight;

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>
onPreferredHeightChanged: implicitHeight = preferredHeight;

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>
NumberAnimation {

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span> id: heightAnim

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span> target: root

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span> property:
<span class="stringliteral">"implicitHeight"</span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span> easing.type:
Easing.InOutQuad

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span> }

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span> Connections {

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span> target:
root.\_\_appWindow

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span> function
onControlsVisibleChanged() {

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>
heightAnim.from = root.implicitHeight;

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span> heightAnim.to
= root.\_\_appWindow.controlsVisible ? root.preferredHeight : 0;

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>
heightAnim.restart();

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span> }

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span> }

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span> Connections {

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span> target:
root.page?.KirigamiLayouts.ColumnView ?? null

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span> function
onScrollIntention(event) {

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>
headerItem.scrollIntentHandler(event);

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span> }

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span> }

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span>

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span>
Primitives.Separator {

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span> anchors {

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span> left:
parent.left

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span> top:
parent.top

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span> right:
parent.right

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span> }

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span>
<span class="comment">// Ideally also not visible when 'No Titlebar and
Frame', but window flags are not bindable</span>

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span> visible:
Window.window?.visibility !== Window.FullScreen ??
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span> opacity:
root.\_\_appWindow?.controlsVisible ? 0 : 1

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span> Behavior on
opacity {

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span>
NumberAnimation {

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span> easing.type:
Easing.InOutQuad

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span> }

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span> }

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span> }

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span>

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span> Item {

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span> id: headerItem

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span> anchors {

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span> left:
parent.left

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span> right:
parent.right

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span> bottom:
!Platform.Settings.isMobile \|\| root.position === QQC2.ToolBar.Header ?
parent.bottom : undefined

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span> top:
!Platform.Settings.isMobile \|\| root.position === QQC2.ToolBar.Footer ?
parent.top : undefined

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span> }

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span>

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span> height:
Math.max(root.height, root.minimumHeight \> 0 ? root.minimumHeight :
root.preferredHeight)

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span> visible:
root.height \> 0

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span>

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span> function
scrollIntentHandler(event) {

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span>
<span class="keywordflow">if</span> (!root.hideWhenTouchScrolling) {

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span>
<span class="keywordflow">return</span>

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span> }

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span>

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span>
<span class="keywordflow">if</span> (root.pageRow

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span> &&
root.pageRow.globalToolBar.actualStyle !==
KirigamiControls.ApplicationHeaderStyle.Breadcrumb) {

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span> }

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span>
<span class="keywordflow">if</span> (!root.page.flickable \|\|
(root.page.flickable.atYBeginning && root.page.flickable.atYEnd)) {

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span> }

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span>
root.implicitHeight = Math.max(0, Math.min(root.preferredHeight,
root.implicitHeight + event.delta.y))

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span>
<span class="keyword">event</span>.accepted = root.implicitHeight \> 0
&& root.implicitHeight \< root.preferredHeight;

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span>
slideResetTimer.restart();

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span>
<span class="keywordflow">if</span> ((root.page.flickable instanceof
ListView) && root.page.flickable.verticalLayoutDirection ===
ListView.BottomToTop) {

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span>
root.page.flickable.contentY -=
<span class="keyword">event</span>.delta.y;

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span> }

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span> }

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span>

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span> Connections {

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span> target:
root.page?.globalToolBarItem ?? null

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span> enabled:
target

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span> function
onImplicitHeightChanged() {

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span>
root.implicitHeight = root.page.globalToolBarItem.implicitHeight;

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span> }

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span> }

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span>

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span> Timer {

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span> id:
slideResetTimer

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span> interval: 500

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span> onTriggered: {

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span>
<span class="keywordflow">if</span> ((root.pageRow?.wideMode ??
(root.\_\_appWindow?.wideScreen ?? <span class="keyword">false</span>))
\|\| !Platform.Settings.isMobile) {

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span> }

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span>
<span class="keywordflow">if</span> (root.height \> root.minimumHeight +
(root.preferredHeight - root.minimumHeight) / 2) {

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span> heightAnim.to
= root.preferredHeight;

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span> heightAnim.to
= root.minimumHeight;

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span> }

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span>
heightAnim.from = root.implicitHeight

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span>
heightAnim.restart();

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span> }

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span> }

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span>

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span> Item {

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span> id: mainItem

</div>

<div class="line">

<span id="l00262"></span><span class="lineno"> 262</span> clip:
childrenRect.width \> width

</div>

<div class="line">

<span id="l00263"></span><span class="lineno"> 263</span>
<span class="comment">// Can't be a Kirigami.ApplicationItem due to
recursive type registration</span>

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span>
<span class="keyword">property</span> Item applicationItem

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span>

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span>
onChildrenChanged: {

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
child of children) {

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span>
child.anchors.verticalCenter = verticalCenter;

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span> }

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span> }

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span>

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span> height:
heightAnim.running ? root.preferredHeight : root.height -
root.topPadding - root.bottomPadding

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span> anchors {

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span> left:
parent.left

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span> right:
parent.right

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span> bottom:
parent.bottom

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span>

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span> leftMargin:
root.leftPadding

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span> rightMargin:
root.rightPadding

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span> bottomMargin:
root.bottomPadding

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span> }

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span> }

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span> }

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span>}

</div>

<div id="aclassAbstractApplicationHeader_html_a10d85a35bf5a3b384f75a18c33e2b076"
class="ttc">

<div class="ttname">

[AbstractApplicationHeader::paintedHeight](classAbstractApplicationHeader.html#a10d85a35bf5a3b384f75a18c33e2b076)

</div>

<div class="ttdeci">

int paintedHeight

</div>

<div class="ttdef">

**Definition** [templates/AbstractApplicationHeader.qml:57](#l00057)

</div>

</div>

<div id="aclassAbstractApplicationHeader_html_a972f632530ce1f57e4e542cd1d84e177"
class="ttc">

<div class="ttname">

[AbstractApplicationHeader::hideWhenTouchScrolling](classAbstractApplicationHeader.html#a972f632530ce1f57e4e542cd1d84e177)

</div>

<div class="ttdeci">

bool hideWhenTouchScrolling

</div>

<div class="ttdef">

**Definition** [templates/AbstractApplicationHeader.qml:77](#l00077)

</div>

</div>

<div id="aclassAbstractApplicationHeader_html_a9f28d5d099d7d5339b6988f5a3b2507e"
class="ttc">

<div class="ttname">

[AbstractApplicationHeader::contentItem](classAbstractApplicationHeader.html#a9f28d5d099d7d5339b6988f5a3b2507e)

</div>

<div class="ttdeci">

alias contentItem

</div>

<div class="ttdef">

**Definition** [templates/AbstractApplicationHeader.qml:53](#l00053)

</div>

</div>

<div id="aclassAppHeaderSizeGroup_html" class="ttc">

<div class="ttname">

[AppHeaderSizeGroup](classAppHeaderSizeGroup.html)

</div>

<div class="ttdef">

**Definition**
[AppHeaderSizeGroup.qml:8](AppHeaderSizeGroup_8qml_source.html#l00008)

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
