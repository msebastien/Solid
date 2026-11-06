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

BreadcrumbControl.qml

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
3</span><span class="comment"> \* SPDX-FileCopyrightText: 2023 ivan
tkachenko \<me@ratijas.tk\></span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno">
5</span><span class="comment"> \* SPDX-License-Identifier:
LGPL-2.0-or-later</span>

</div>

<div class="line">

<span id="l00006"></span><span class="lineno">
6</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno"> 7</span>pragma
ComponentBehavior: Bound

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="keyword">import</span> QtQuick

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
QtQuick.Controls as QQC

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
QtQuick.Layouts

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>import
org.kde.kirigami.controls as KC

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>import
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>RowLayout {

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span> id: root

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span> readonly
property KC.PageRow pageRow: {

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>
<span class="comment">// This is fetched from breadcrumbLoader in
PageRowGlobalToolBarUI.qml</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span> const pr =
parent?.pageRow ?? null;

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>
<span class="keywordflow">return</span> pr as KC.PageRow;

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span> }

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>
<span class="comment">// No spacing as the separator will be the thing
that visually clips the ListView</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> spacing: 0

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> HandleButton {

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span> drawer:
QQC.ApplicationWindow.window?.globalDrawer

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> visible: drawer
!== null

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> }

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>
NavigationButtons {

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> id: navButtons

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> pageStack:
root.pageRow

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> page:
root.pageRow.currentItem

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> }

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>
Primitives.Separator {

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>
Layout.fillHeight: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
Layout.topMargin: Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>
Layout.bottomMargin: Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>
Platform.Theme.colorSet: Platform.Theme.Header

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
Platform.Theme.inherit: <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> visible:
navButtons.visible

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span> }

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> ListView {

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> id: list

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
Layout.fillHeight: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span> currentIndex: {

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>
<span class="keywordflow">if</span> (!root.pageRow) {

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
<span class="keywordflow">return</span> -1;

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> }

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
<span class="comment">// This ListView is eventually consistent with
PageRow, so it has to</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>
<span class="comment">// force-refresh currentIndex when its count
finally catches up,</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
<span class="comment">// otherwise currentIndex might get reset and
stuck at -1.</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>
<span class="keywordtype">void</span> count;

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>
<span class="comment">// TODO: This "eventual consistency" causes
Behavior on contentX to</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
<span class="comment">// scroll from the start each time a page is
added. Besides, simple</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>
<span class="comment">// number is not the most efficient model, because
ListView</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>
<span class="comment">// recreates all delegates when number
changes.</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>
<span class="keywordflow">if</span> (root.pageRow.layers.depth \> 1) {

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
<span class="comment">// First layer (index 0) is the main
columnView.</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>
<span class="comment">// Since it is ignored, depth has to be adjusted
by 1.</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>
<span class="comment">// In case of layers, current index is always the
last one,</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>
<span class="comment">// which is one less than their count, thus minus
another 1.</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>
<span class="keywordflow">return</span> root.pageRow.layers.depth - 2;

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>
<span class="keywordflow">return</span> root.pageRow.currentIndex;

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span> }

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> }

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>
<span class="comment">// This function exists outside of delegate, so
that when popping layers</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>
<span class="comment">// the JavaScript execution context won't be
destroyed along with delegate.</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> function
selectIndex(index: <span class="keywordtype">int</span>) {

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>
<span class="keywordflow">if</span> (!root.pageRow) {

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span> }

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>
<span class="keywordflow">if</span> (root.pageRow.layers.depth \> 1) {

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
<span class="comment">// First layer (index 0) is the main
columnView.</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>
<span class="comment">// Since it is ignored, index has to be adjusted
by 1.</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>
<span class="comment">// We want to pop anything after selected
index,</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>
<span class="comment">// turning selected layer into current one, thus
plus another 1.</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
<span class="keywordflow">while</span> (root.pageRow.layers.depth \>
index + 2) {

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>
root.pageRow.layers.pop();

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> }

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>
root.pageRow.currentIndex = index;

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> }

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> }

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> contentHeight:
height

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span> clip:
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span> orientation:
ListView.Horizontal

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> boundsBehavior:
Flickable.StopAtBounds

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span> interactive:
Platform.Settings.hasTransientTouchInput

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span> contentX: {

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>
<span class="keywordflow">if</span> (!currentItem) {

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
<span class="keywordflow">return</span> 0;

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span> }

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>
<span class="comment">// preferred position: current item is centered
within viewport</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
<span class="keyword">const</span> preferredPosition = currentItem.x +
(currentItem.width - width) / 2;

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
<span class="comment">// Note: Order of min/max is important. Make sure
to test on all sorts</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>
<span class="comment">// and sizes before committing changes to this
formula.</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>
<span class="keywordflow">if</span> (LayoutMirroring.enabled) {

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>
<span class="comment">// In a mirrored ListView contentX starts from
left edge and increases to the left.</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
<span class="keyword">const</span> maxLeftPosition = -contentWidth;

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
<span class="keyword">const</span> minRightPosition = -width;

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>
<span class="keywordflow">return</span>
Math.round(Math.min(minRightPosition, Math.max(preferredPosition,
maxLeftPosition)));

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>
<span class="keyword">const</span> minLeftPosition = 0;

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>
<span class="keyword">const</span> maxRightPosition = contentWidth -
width;

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>
<span class="keywordflow">return</span>
Math.round(Math.max(minLeftPosition, Math.min(preferredPosition,
maxRightPosition)));

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span> }

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span> }

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span> Behavior on
contentX {

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>
NumberAnimation {

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span> easing.type:
Easing.InOutQuad

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span> }

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span> }

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span> model: {

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>
<span class="keywordflow">if</span> (!root.pageRow) {

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>
<span class="keywordflow">return</span> null;

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span> }

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>
<span class="keywordflow">if</span> (root.pageRow.layers.depth \> 1) {

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>
<span class="comment">// First layer (index 0) is the main columnView;
ignore it.</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>
<span class="keywordflow">return</span> root.pageRow.layers.depth - 1;

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>
<span class="keywordflow">return</span> root.pageRow.depth;

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span> }

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span> }

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span> delegate:
MouseArea {

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span> id: delegate

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span> required
<span class="keyword">property</span>
<span class="keywordtype">int</span> index

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>
<span class="comment">// We can't use KC.Page here instead of Item since
we now accept</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>
<span class="comment">// pushing PageRow to a new layer.</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span> readonly
<span class="keyword">property</span> Item page: {

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>
<span class="keywordflow">if</span> (!root.pageRow) {

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>
<span class="keywordflow">return</span> null;

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span> }

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>
<span class="keywordflow">if</span> (root.pageRow.layers.depth \> 1) {

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>
<span class="comment">// First layer (index 0) is the main
columnView.</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>
<span class="comment">// Since it is ignored, index has to be adjusted
by 1.</span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>
<span class="keywordflow">return</span> root.pageRow.layers.get(index +
1);

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>
<span class="keywordflow">return</span> root.pageRow.get(index);

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span> }

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span> }

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span> width:
Math.ceil(layout.implicitWidth)

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span> height:
ListView.view?.height ?? 0

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span>

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span> hoverEnabled:
!Platform.Settings.tabletMode

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span> onClicked:
mouse =\> {

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>
list.selectIndex(index);

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span> }

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span>
<span class="comment">// background</span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span> Rectangle {

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span> color:
Platform.Theme.highlightColor

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span> anchors.fill:
parent

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span> radius:
Platform.Units.cornerRadius

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span> opacity:
list.count \> 1 && parent.containsMouse ? 0.1 : 0

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span> }

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span>
<span class="comment">// content</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span> RowLayout {

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span> id: layout

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span> anchors.fill:
parent

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span> spacing: 0

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span>
Primitives.Icon {

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span> visible:
delegate.index \> 0

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span>
Layout.alignment: Qt.AlignVCenter

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span>
Layout.preferredHeight: Platform.Units.iconSizes.small

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span>
Layout.preferredWidth: Platform.Units.iconSizes.small

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span> isMask:
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span> color:
Platform.Theme.textColor

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span> source:
LayoutMirroring.enabled ?
<span class="stringliteral">"go-next-symbolic-rtl"</span> :
<span class="stringliteral">"go-next-symbolic"</span>

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span> }

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span> KC.Heading {

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span>
Layout.leftMargin: Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span>
Layout.rightMargin: Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span> color:
Platform.Theme.textColor

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span>
verticalAlignment: Text.AlignVCenter

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span> wrapMode:
Text.NoWrap

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span> text:
delegate.page?.title ?? <span class="stringliteral">""</span>

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span> opacity:
delegate.ListView.isCurrentItem ? 1 : 0.4

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span> }

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span> }

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span> }

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span> }

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span>

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span> HandleButton {

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span> drawer:
QQC.ApplicationWindow.window?.contextDrawer

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span> visible:
drawer !== null

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span> }

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span>}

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
