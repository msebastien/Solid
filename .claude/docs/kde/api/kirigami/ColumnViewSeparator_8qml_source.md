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

ColumnViewSeparator.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2019 Marco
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

<span id="l00006"></span><span class="lineno"> 6</span>pragma
ComponentBehavior: Bound

</div>

<div class="line">

<span id="l00007"></span><span class="lineno"> 7</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="keyword">import</span> QtQuick

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>import
org.kde.kirigami.layouts as KirigamiLayouts

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>Item {

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span> id: separator

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span> anchors.fill:
parent

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span> readonly
property bool isSeparator: true

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span> property Item
previousColumn

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span> property Item
column

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span> property Item
nextColumn

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span> readonly
property bool inToolBar: parent !== column

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span> visible:
(column.KirigamiLayouts.ColumnView.view?.separatorVisible ?? false) &&
(column.KirigamiLayouts.ColumnView.view?.columnResizeMode !==
KirigamiLayouts.ColumnView.SingleColumn ?? false)

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> SeparatorHandle
{

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> id: leftHandle

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span> anchors {

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> left:
parent.left

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span> top: parent.top

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> bottom:
parent.bottom

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> }

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> leadingColumn:
LayoutMirroring.enabled ? separator.column : separator.previousColumn

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> trailingColumn:
LayoutMirroring.enabled ? separator.nextColumn : separator.column

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>
<span class="comment">// If this handle touched the left ColumnView
edge, hide it</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> visible:
leadingColumn && trailingColumn &&
separator.column.KirigamiLayouts.ColumnView.view?.leadingVisibleItem !==
separator.column

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> }

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span> SeparatorHandle
{

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> id: rightHandle

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span> anchors {

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span> right:
parent.right

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> top: parent.top

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> bottom:
parent.bottom

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> rightMargin: -1

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> }

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span> leadingColumn:
LayoutMirroring.enabled ? separator.previousColumn : separator.column

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span> trailingColumn:
LayoutMirroring.enabled ? separator.column : separator.nextColumn

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> visible:
leadingColumn && trailingColumn &&
separator.column.KirigamiLayouts.ColumnView.view?.leadingVisibleItem !==
separator.previousColumn

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> }

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> component
SeparatorHandle: Primitives.Separator {

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span> id: handle

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> property Item
leadingColumn

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span> property Item
trailingColumn

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
Platform.Theme.colorSet: Platform.Theme.Header

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>
Platform.Theme.inherit: false

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> visible:
leadingColumn && trailingColumn

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span> MouseArea {

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span> anchors {

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span> fill: parent

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span> leftMargin:
-Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> rightMargin:
-Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> }

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> visible: {

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> if
(!separator.column.KirigamiLayouts.ColumnView.view?.columnResizeMode ===
KirigamiLayouts.ColumnView.DynamicColumns ?? false) {

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> return false;

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span> }

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>
<span class="keywordflow">if</span>
(handle.leadingColumn?.KirigamiLayouts.ColumnView.interactiveResizeEnabled
?? <span class="keyword">false</span>) {

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>
<span class="keywordflow">return</span>
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> }

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>
<span class="keywordflow">if</span>
(handle.trailingColumn?.KirigamiLayouts.ColumnView.interactiveResizeEnabled
?? <span class="keyword">false</span>) {

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>
<span class="keywordflow">return</span>
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> }

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> }

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> cursorShape:
Qt.SplitHCursor

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span> onPressed:
mouse =\> {

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>
<span class="keywordflow">if</span> (handle.leadingColumn) {

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
handle.leadingColumn.KirigamiLayouts.ColumnView.interactiveResizing =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span> }

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>
<span class="keywordflow">if</span> (handle.trailingColumn) {

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>
handle.trailingColumn.KirigamiLayouts.ColumnView.interactiveResizing =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span> }

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span> }

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> onReleased: {

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>
<span class="keywordflow">if</span> (handle.leadingColumn) {

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>
handle.leadingColumn.KirigamiLayouts.ColumnView.interactiveResizing =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> }

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>
<span class="keywordflow">if</span> (handle.trailingColumn) {

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>
handle.trailingColumn.KirigamiLayouts.ColumnView.interactiveResizing =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> }

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span> }

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span> onCanceled: {

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>
<span class="keywordflow">if</span> (handle.leadingColumn) {

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>
handle.leadingColumn.KirigamiLayouts.ColumnView.interactiveResizing =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> }

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>
<span class="keywordflow">if</span> (handle.trailingColumn) {

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>
handle.trailingColumn.KirigamiLayouts.ColumnView.interactiveResizing =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span> }

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span> }

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>
onPositionChanged: mouse =\> {

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
<span class="keyword">const</span> newX = mapToItem(null, mouse.x, 0).x;

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
<span class="keyword">const</span> leadingX =
handle.leadingColumn?.mapToItem(null, 0, 0).x ?? 0;

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
<span class="keyword">const</span> trailingX =
handle.trailingColumn?.mapToItem(null, 0, 0).x ?? 0;

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>
<span class="keyword">const</span> view =
separator.column.KirigamiLayouts.ColumnView.view;

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span> let
leadingWidth = handle.leadingColumn.width;

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span> let
trailingWidth = handle.trailingColumn.width;

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>
<span class="comment">// Minimum and maximum widths for the leading
column</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> let
leadingMinimumWidth =
handle.leadingColumn.KirigamiLayouts.ColumnView.minimumWidth;

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>
<span class="keywordflow">if</span>
(handle.leadingColumn.KirigamiLayouts.ColumnView.fillWidth) {

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>
leadingMinimumWidth = view.columnWidth;

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span> }

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>
<span class="keywordflow">if</span> (leadingMinimumWidth \< 0) {

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>
leadingMinimumWidth = Platform.Units.gridUnit \* 8;

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span> }

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>
<span class="comment">// Minimum and maximum widths for the trailing
column</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span> let
trailingMinimumWidth =
handle.trailingColumn.KirigamiLayouts.ColumnView.minimumWidth;

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>
<span class="keywordflow">if</span>
(handle.trailingColumn.KirigamiLayouts.ColumnView.fillWidth) {

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>
trailingMinimumWidth = view.columnWidth;

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span> }

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>
<span class="keywordflow">if</span> (trailingMinimumWidth \< 0) {

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>
trailingMinimumWidth = Platform.Units.gridUnit \* 8;

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span> }

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span> let
leadingMaximumWidth =
handle.leadingColumn.KirigamiLayouts.ColumnView.maximumWidth;

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>
<span class="keywordflow">if</span> (leadingMaximumWidth \< 0) {

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>
leadingMaximumWidth = leadingWidth + trailingWidth -
trailingMinimumWidth;

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span> }

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span> let
trailingMaximumWidth =
handle.trailingColumn.KirigamiLayouts.ColumnView.maximumWidth;

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>
<span class="keywordflow">if</span> (trailingMaximumWidth \< 0) {

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>
trailingMaximumWidth = leadingWidth + trailingWidth -
leadingMinimumWidth;

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span> }

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span>
<span class="keywordflow">if</span>
(!handle.leadingColumn.KirigamiLayouts.ColumnView.fillWidth) {

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>
handle.leadingColumn.KirigamiLayouts.ColumnView.preferredWidth =
Math.max(leadingMinimumWidth,

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>
Math.min(leadingMaximumWidth,

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span> newX -
leadingX));

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span> }

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>
<span class="keywordflow">if</span>
(!handle.trailingColumn.KirigamiLayouts.ColumnView.fillWidth) {

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>
handle.trailingColumn.KirigamiLayouts.ColumnView.preferredWidth =
Math.max(trailingMinimumWidth,

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>
Math.min(trailingMaximumWidth,

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span> trailingX +
handle.trailingColumn.width - newX));

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span> }

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span> }

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span> }

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span> }

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>}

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
