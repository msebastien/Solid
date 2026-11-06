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

BannerImage.qml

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
QtQuick.Layouts

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
QtQuick.Controls as QQC2

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
org.kde.kirigami.controls as KC

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>import
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> This Component is used as the header of
GlobalDrawer and as the header</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> of Card, It can be accessed there as a
grouped property but can never</span>

</div>

<div id="foldopen00018" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00018"></span><span class="lineno">
<a href="classBannerImage.html" class="line">18</a></span><span class="comment">
be instantiated directly.</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \internal</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span>Primitives.ShadowedImage {

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span> id: root

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment">//BEGIN
properties</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
<a href="classBannerImage.html#aef0717987c5ee5d9241c3479e87df2b0"
class="line">26</a></span><span class="comment"> \brief This property
holds an icon to be displayed alongside the title.</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> It can be a QIcon, a
FreeDesktop-compatible icon name, or any URL understood by
QtQuick.Image.</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> property alias
titleIcon: headingIcon.source

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
<a href="classBannerImage.html#a262423d4f5ab6585108097475ce18325"
class="line">32</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> \brief This property holds the minimum
size of the icon displayed alongside the title.</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> \default
Kirigami.Units.iconSizes.large</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
<a href="classBannerImage.html#a64061b225bad7f83aaa3cc2edd280453"
class="line">37</a></span> property real titleMinimumIconSize:
Platform.Units.iconSizes.large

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
40</span><span class="comment"> \brief This property holds the title's
text which is to be displayed on top.</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> of the image.</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
<a href="classBannerImage.html#af0fa61830b0e28819d2f0b98aa176041"
class="line">43</a></span> property alias title: heading.text

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> \brief This property holds the title's
position.</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> default: Qt.AlignTop \|
Qt.AlignLeft</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span> property int
titleAlignment: Qt.AlignTop \| Qt.AlignLeft

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
<a href="classBannerImage.html#a513b015e9f0af1cb4ac16f82320de0d2"
class="line">53</a></span><span class="comment"> \brief This property
holds the title's level.</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> Available text size values range from 1
(largest) to 5 (smallest).</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> default: 1</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> \sa Heading::level</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
<a href="classBannerImage.html#ad9c8fdcd223c9511dd2ee3b593010c15"
class="line">61</a></span> property alias titleLevel: heading.level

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
64</span><span class="comment"> \brief This property holds the title's
wrap mode.</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> default: Text.NoWrap</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> \sa Text::wrapMode</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
<a href="classBannerImage.html#a27f169c9e1b9921cc5e0f5ff6b8cdf3e"
class="line">70</a></span> property alias titleWrapMode:
heading.wrapMode

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \brief This property holds whether the
title is part of an item considered</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> checkable.</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> If true, a checkbox will appear in the
top-right corner of the title area.</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"> default: false</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> property bool
checkable: false

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
<a href="classBannerImage.html#ac611b200d606a0873612681f7bfc279f"
class="line">81</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> \brief This property holds whether the
title's checkbox is currently checked.</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> If using this outside of a GlobalDrawer
or a Card, you must manually bind</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"> this to the checked condition of the
parent item, or whatever else in your</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> UI signals checkability. You must also
handle the \`toggled\` signal when</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> the user manually clicks the
checkbox.</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> default: false</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> property bool
checked: false

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> property int
leftPadding: headingIcon.valid ? Platform.Units.smallSpacing \* 2 :
Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
<a href="classBannerImage.html#a8e73788dd755d969ca6b477150e27751"
class="line">95</a></span> property int topPadding: headingIcon.valid ?
Platform.Units.smallSpacing \* 2 : Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> property int
rightPadding: headingIcon.valid ? Platform.Units.smallSpacing \* 2 :
Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span> property int
bottomPadding: headingIcon.valid ? Platform.Units.smallSpacing \* 2 :
Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> implicitWidth:
Layout.preferredWidth

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> readonly
property bool empty: title.length === 0 && <span class="comment">//
string</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>
source.toString().length === 0 && <span class="comment">// QUrl</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span> !titleIcon
<span class="comment">// QVariant handled by Primitives.Icon</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment">//END properties</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span> signal
toggled(bool checked)

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
Layout.fillWidth: true

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>
Layout.preferredWidth: titleLayout.implicitWidth \|\| sourceSize.width

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>
Layout.preferredHeight: titleLayout.completed &&
source.toString().length \> 0 ? width/(sourceSize.width /
sourceSize.height) : Layout.minimumHeight

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>
Layout.minimumHeight: titleLayout.implicitHeight \> 0 ?
titleLayout.implicitHeight + Platform.Units.smallSpacing \* 2 : 0

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
onTitleAlignmentChanged: {

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>
<span class="comment">// VERTICAL ALIGNMENT</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>
titleLayout.anchors.top = undefined

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>
titleLayout.anchors.verticalCenter = undefined

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>
titleLayout.anchors.bottom = undefined

</div>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>
shadowedRectangle.anchors.top = undefined

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>
shadowedRectangle.anchors.verticalCenter = undefined

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>
shadowedRectangle.anchors.bottom = undefined

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span> if
(root.titleAlignment & Qt.AlignTop) {

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>
titleLayout.anchors.top = root.top

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>
shadowedRectangle.anchors.top = root.top

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span> }

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span> else if
(root.titleAlignment & Qt.AlignVCenter) {

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
titleLayout.anchors.verticalCenter = root.verticalCenter

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>
shadowedRectangle.anchors.verticalCenter = root.verticalCenter

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span> }

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span> else if
(root.titleAlignment & Qt.AlignBottom) {

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>
titleLayout.anchors.bottom = root.bottom

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>
shadowedRectangle.anchors.bottom = root.bottom

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span> }

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>
<span class="comment">// HORIZONTAL ALIGNMENT</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>
titleLayout.anchors.left = undefined

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>
titleLayout.anchors.horizontalCenter = undefined

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>
titleLayout.anchors.right = undefined

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span> if
(root.titleAlignment & Qt.AlignRight) {

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>
titleLayout.anchors.right = root.right

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span> }

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span> else if
(root.titleAlignment & Qt.AlignHCenter) {

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>
titleLayout.anchors.horizontalCenter = root.horizontalCenter

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span> }

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span> else if
(root.titleAlignment & Qt.AlignLeft) {

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>
titleLayout.anchors.left = root.left

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span> }

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span> }

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span> fillMode:
Image.PreserveAspectCrop

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span> asynchronous:
true

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span> color:
"transparent"

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>
Component.onCompleted: {

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>
titleLayout.completed = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span> }

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>
Primitives.ShadowedRectangle {

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span> id:
shadowedRectangle

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span> anchors {

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span> left:
parent.left

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span> right:
parent.right

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span> }

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span> height:
Math.min(parent.height, titleLayout.height \* 1.5)

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span> opacity: 0.5

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span> color:
<span class="stringliteral">"black"</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>
corners.topLeftRadius: root.titleAlignment & Qt.AlignTop ?
root.corners.topLeftRadius : 0

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>
corners.topRightRadius: root.titleAlignment & Qt.AlignTop ?
root.corners.topRightRadius : 0

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span>
corners.bottomLeftRadius: root.titleAlignment & Qt.AlignBottom ?
root.corners.bottomLeftRadius : 0

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>
corners.bottomRightRadius: root.titleAlignment & Qt.AlignBottom ?
root.corners.bottomRightRadius : 0

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span> visible:
root.source.toString().length !== 0 && root.title.length !== 0 &&
((root.titleAlignment & Qt.AlignTop) \|\| (root.titleAlignment &
Qt.AlignVCenter) \|\| (root.titleAlignment & Qt.AlignBottom))

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span> }

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span> RowLayout {

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span> id:
titleLayout

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span> completed:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span> anchors {

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span> leftMargin:
root.leftPadding

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span> topMargin:
root.topPadding

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span> rightMargin:
root.rightPadding

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span> bottomMargin:
root.bottomPadding

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span> }

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span> width:
Math.min(implicitWidth, parent.width -root.leftPadding
-root.rightPadding - (checkboxLoader.active ?
Platform.Units.largeSpacing : 0))

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span> height:
Math.min(implicitHeight, parent.height -root.topPadding
-root.bottomPadding)

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span>
Primitives.Icon {

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span> id:
headingIcon

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span>
Layout.minimumWidth: root.titleMinimumIconSize

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span>
Layout.minimumHeight: width

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span> visible: valid

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span> isMask:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span> }

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span> KC.Heading {

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span> id: heading

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span>
Layout.fillHeight: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>
verticalAlignment: Text.AlignVCenter

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span> visible:
text.length \> 0

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span> level: 1

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span> color:
root.source.toString().length \> 0 ?
<span class="stringliteral">"white"</span> : Platform.Theme.textColor

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span> wrapMode:
Text.NoWrap

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span> elide:
Text.ElideRight

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span> }

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span> }

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span>

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span> Loader {

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span> id:
checkboxLoader

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span> anchors {

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span> top:
parent.top

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span> right:
parent.right

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span> topMargin:
root.topPadding

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span> }

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span> active:
root.checkable

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span>
sourceComponent: QQC2.CheckBox {

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span> checked:
root.checked

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span> onToggled:
root.toggled(checked);

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span> }

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span> }

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span>}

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
