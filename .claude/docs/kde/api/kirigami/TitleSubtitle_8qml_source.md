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

TitleSubtitle.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2010 Marco
Martin \<notmart@gmail.com\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment"> \* SPDX-FileCopyrightText: 2022 ivan
tkachenko \<me@ratijas.tk\></span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="comment"> \* SPDX-FileCopyrightText: 2023 Arjen
Hiemstra \<ahiemstra@heimr.nl\></span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno">
5</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00006"></span><span class="lineno">
6</span><span class="comment"> \* SPDX-License-Identifier:
LGPL-2.0-or-later</span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno">
7</span><span class="comment"> \*/</span>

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
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment"> \qmltype TitleSubtitle</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"> \inqmlmodule
org.kde.kirigami.delegates</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> \brief A simple item containing a title
and subtitle label.</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> This is mainly intended as a replacement
for a list delegate content item,</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> but can be used as a replacement for
other content items as well.</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> When using it as a contentItem, make
sure to bind the appropriate properties</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> to those of the Control. Prefer binding
to the Control's properties over</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> setting the properties directly, as the
Control's properties may affect other</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> things like setting accessible
names.</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> Example usage as contentItem of an
ItemDelegate:</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> \qml</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> ItemDelegate {</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> id: delegate</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> text: "Example"</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> contentItem: Kirigami.TitleSubtitle
{</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> title: delegate.text</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> subtitle: "This is an example."</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> font: delegate.font</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> selected: delegate.highlighted \|\|
delegate.down</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> \endqml</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> \sa IconTitleSubtitle</span>

</div>

<div id="foldopen00044" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00044"></span><span class="lineno">
<a href="classTitleSubtitle.html" class="line">44</a></span><span class="comment">
\sa ItemDelegate</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>Item {

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span> id: root

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
<a href="classTitleSubtitle.html#ababd7f124179c3f214cfbe242567face"
class="line">49</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> The title to display.</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span> required
property string title<span class="comment"></span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
<a href="classTitleSubtitle.html#a874f3f5434dbd9e13b8a3a4fe2cd5d67"
class="line">53</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> The subtitle to display.</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> property string
subtitle<span class="comment"></span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> The color to use for the title.</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
<a href="classTitleSubtitle.html#aa4f1db049a62e82acf1dff9d14aebc9b"
class="line">60</a></span><span class="comment"> By default this is
Kirigami.Theme.textColor unless selected is true</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> in which case this is
Kirigami.Theme.highlightedTextColor.</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span> property color
color: selected ? Platform.Theme.highlightedTextColor :
Platform.Theme.textColor<span class="comment"></span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> The color to use for the
subtitle.</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
<a href="classTitleSubtitle.html#aa66526876ec875acbbb9bb895ec4186a"
class="line">66</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> By default this is color mixed with the
background color.</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> property color
subtitleColor: selected

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
<a href="classTitleSubtitle.html#aca9814c9aa736fcdde09214027a7630e"
class="line">70</a></span> ? Platform.Theme.highlightedTextColor

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> :
Platform.ColorUtils.linearInterpolation(color,
Platform.Theme.backgroundColor, 0.25)<span class="comment"></span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> The font used to display the
title.</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
<a href="classTitleSubtitle.html#a95f60adf5d837b27120c2f5893bf3eb4"
class="line">74</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> property font
font: Platform.Theme.defaultFont<span class="comment"></span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> The font used to display the
subtitle.</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
<a href="classTitleSubtitle.html#a27d277ff950b321ddf053caa49efa61f"
class="line">78</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> property font
subtitleFont: Platform.Theme.smallFont<span class="comment"></span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> The text elision mode used for both the
title and subtitle.</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
<a href="classTitleSubtitle.html#a489e1e431547788e37fc5235acf893e4"
class="line">82</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span> property int
elide: Text.ElideRight<span class="comment"></span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> The text wrap mode used for both the
title and subtitle.</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
<a href="classTitleSubtitle.html#a070421897571256e531ce7b334534bfe"
class="line">86</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> property int
wrapMode: Text.NoWrap<span class="comment"></span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"> Make the implicit height use the
subtitle's height even if no subtitle is set.</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
<a href="classTitleSubtitle.html#a468473242ae2b87b9a40760e45ba1733"
class="line">90</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span> property bool
reserveSpaceForSubtitle: false<span class="comment"></span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> Should this item be displayed in a
selected style?</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
<a href="classTitleSubtitle.html#afb35ce47718628cee207204148c4ed30"
class="line">94</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span> property bool
selected: false<span class="comment"></span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"> The way the text property for the title
and subtitle should be displayed.</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> property int
textFormat: Text.AutoText<span class="comment"></span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> Is the subtitle visible?</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
<a href="classTitleSubtitle.html#a10a622e550e415becc376b26eec64a68"
class="line">102</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>
<span class="comment">// Note: Don't rely on subtitleItem.visible
because visibility is an</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
<span class="comment">// implicitly propagated property, and we don't
wanna re-layout on</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
<span class="comment">// hide/show events. Copy-paste its bound
expression instead.</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span> readonly
property bool subtitleVisible: subtitle.length \> 0 \|\|
reserveSpaceForSubtitle<span class="comment"></span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
<a href="classTitleSubtitle.html#a96b71bf7ebaea9b628c57e90ffc3d1cb"
class="line">107</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> Is the title or subtitle
truncated?</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span> readonly
property bool truncated: labelItem.truncated \|\| subtitleItem.truncated

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
<a href="classTitleSubtitle.html#a703dddfe13761b9f103c90a842d0e46e"
class="line">111</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"> \brief Emitted when the user clicks on
a \a link embedded in the text of the title or subtitle.</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
<a href="classTitleSubtitle.html#a0605f87cc3613808323eace767a9ed53"
class="line">115</a></span> signal linkActivated(string link)

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"> \brief Emitted when the user hovers on
a \a link embedded in the text of the title or subtitle.</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span> signal
linkHovered(string link)

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>

</div>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span> implicitWidth:
Math.max(labelItem.implicitWidth, subtitleItem.implicitWidth)

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>
implicitHeight: labelItem.implicitHeight + (subtitleVisible ?
subtitleItem.implicitHeight : 0)

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span> Text {

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span> id: labelItem

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span> anchors {

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span> left:
parent.left

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span> right:
parent.right

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>
verticalCenter: parent.verticalCenter

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span> }

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>
<span class="comment">// Switch off here as this is expected to be set
in the base component.</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>
Accessible.ignored: true

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span> text:
root.title

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span> color:
root.color

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span> font:
root.font

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span> elide:
root.elide

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span> wrapMode:
root.wrapMode

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span> textFormat:
root.textFormat

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>
onLinkActivated: link =\> root.linkActivated(link)

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span> onLinkHovered:
link =\> root.linkHovered(link)

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>
<span class="comment">// Work around Qt bug where left aligned text is
not right aligned</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>
<span class="comment">// in RTL mode unless horizontalAlignment is
explicitly set.</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span>
<span class="comment">//
https://bugreports.qt.io/browse/QTBUG-95873</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>
horizontalAlignment: Text.AlignLeft

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>
<span class="comment">// Note: Can't do this through ordinary bindings
as the order between</span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>
<span class="comment">// binding evaluation is not defined which leads
to incorrect sizing or</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>
<span class="comment">// the QML engine complaining about not being able
to anchor to null items.</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span> states: State
{

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>
<span class="comment">// Note: Same thing about visibility as in
subtitleVisible above.</span>

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span> when:
root.subtitle.length \> 0

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span> AnchorChanges
{

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span> target:
labelItem

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>
anchors.verticalCenter: undefined

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>
anchors.bottom: subtitleItem.top

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span> }

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span> }

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span> }

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span>

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span> Text {

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span> id:
subtitleItem

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span> anchors {

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span> left:
parent.left

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span> right:
parent.right

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span> bottom:
parent.bottom

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span> }

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span> text:
root.subtitle

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span> color:
root.subtitleColor

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span> font:
root.subtitleFont

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span> elide:
root.elide

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span> wrapMode:
root.wrapMode

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span> textFormat:
root.textFormat

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span> visible:
text.length \> 0

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span>
onLinkActivated: link =\> root.linkActivated(link)

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span> onLinkHovered:
link =\> root.linkHovered(link)

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span>
<span class="comment">// Work around Qt bug where left aligned text is
not right aligned</span>

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span>
<span class="comment">// in RTL mode unless horizontalAlignment is
explicitly set.</span>

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span>
<span class="comment">//
https://bugreports.qt.io/browse/QTBUG-95873</span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span>
horizontalAlignment: Text.AlignLeft

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span>

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span> renderType:
Text.NativeRendering

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span> }

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>}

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
