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

IconTitleSubtitle.qml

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

<span id="l00011"></span><span class="lineno"> 11</span>import
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"> \qmltype IconTitleSubtitle</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> \inqmlmodule
org.kde.kirigami.delegates</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \brief A simple item containing an icon,
title and subtitle.</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> This is an extension of TitleSubtitle
that adds an icon to the side.</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> It is intended as a contentItem for
ItemDelegate and related controls.</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> When using it as a contentItem, make
sure to bind the appropriate properties</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> to those of the Control. Prefer binding
to the Control's properties over</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> setting the properties directly, as the
Control's properties may affect other</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> things like setting accessible
names.</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> This (and TitleSubtitle) can be combined
with other controls in a layout to</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> create complex content items for
controls.</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> Example usage creating a CheckDelegate
with an extra button on the side:</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> \qml</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> CheckDelegate {</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> id: delegate</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> text: "Example"</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> icon.name: "document-new"</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> contentItem: RowLayout {</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> spacing:
Kirigami.Units.smallSpacing</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> Kirigami.IconTitleSubtitle {</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> Layout.fillWidth: true</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> icon:
icon.fromControlsIcon(delegate.icon)</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> title: delegate.text</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> selected: delegate.highlighted \|\|
delegate.down</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> font: delegate.font</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> Button {</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> icon.name: "document-open"</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> text: "Extra Action"</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> \endqml</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> \sa TitleSubtitle</span>

</div>

<div id="foldopen00060" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00060"></span><span class="lineno">
<a href="classIconTitleSubtitle.html" class="line">60</a></span><span class="comment">
\sa ItemDelegate</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>Item {

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span> id: root

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
<a href="classIconTitleSubtitle.html#ace0949c7eabc929ef15bd55e8cd204cd"
class="line">65</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> The title to display.</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> required
property string title<span class="comment"></span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
<a href="classIconTitleSubtitle.html#a50d960490422335c74e175a4cb0c47a8"
class="line">70</a></span><span class="comment"> \qmlproperty string
subtitle</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> The subtitle to display.</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> property alias
subtitle: titleSubtitle.subtitle<span class="comment"></span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> \qmlproperty color color</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> The color to use for the title.</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
<a href="classIconTitleSubtitle.html#a378e1049ff902edfaca0871d09255806"
class="line">78</a></span><span class="comment"> By default this is
\`Kirigami.Theme.textColor\` unless \`selected\` is true</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"> in which case this is
\`Kirigami.Theme.highlightedTextColor\`.</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> property alias
color: titleSubtitle.color<span class="comment"></span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> \qmlproperty color subtitleColor</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> The color to use for the
subtitle.</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
<a href="classIconTitleSubtitle.html#ac02c787599acc97f3a3a09db63816ea0"
class="line">86</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> By default this is color mixed with the
background color.</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span> property alias
subtitleColor: titleSubtitle.subtitleColor<span class="comment"></span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
<a href="classIconTitleSubtitle.html#a98968c61f850c98b1391306273427bcb"
class="line">91</a></span><span class="comment"> \qmlproperty font
font</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> The font used to display the
title.</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> property alias
font: titleSubtitle.font<span class="comment"></span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
<a href="classIconTitleSubtitle.html#aebcbc90f925e5bdcec66f8a32e0a372d"
class="line">96</a></span><span class="comment"> \qmlproperty font
subtitleFont</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"> The font used to display the
subtitle.</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> property alias
subtitleFont: titleSubtitle.subtitleFont<span class="comment"></span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
<a href="classIconTitleSubtitle.html#ace225b48efe74bb8dd4b627135f45b56"
class="line">101</a></span><span class="comment"> \qmlproperty bool
reserveSpaceForSubtitle</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> Make the implicit height use the
subtitle's height even if no subtitle is set.</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span> property alias
reserveSpaceForSubtitle:
titleSubtitle.reserveSpaceForSubtitle<span class="comment"></span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
<a href="classIconTitleSubtitle.html#a68c36770f7d8f1b4b850d801542c5ab2"
class="line">106</a></span><span class="comment"> \qmlproperty bool
selected</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"> Should this item be displayed in a
selected style?</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span> property alias
selected: titleSubtitle.selected<span class="comment"></span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
<a href="classIconTitleSubtitle.html#a0265cb6a5520239af4d2cdad08e0f28d"
class="line">111</a></span><span class="comment"> \qmlproperty int
elide</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> The text elision mode used for both the
title and subtitle.</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span> property alias
elide: titleSubtitle.elide<span class="comment"></span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
<a href="classIconTitleSubtitle.html#afb82692d17556a3dffc6b7f95ba413f1"
class="line">116</a></span><span class="comment"> \qmlproperty int
wrapMode</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"> The text wrap mode used for both the
title and subtitle.</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span> property alias
wrapMode: titleSubtitle.wrapMode<span class="comment"></span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
<a href="classIconTitleSubtitle.html#a9b0afb76addf70e7ed3312e0a7d0cd7d"
class="line">121</a></span><span class="comment"> \qmlproperty bool
truncated</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span><span class="comment"> Is the title or subtitle
truncated?</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span> property alias
truncated: titleSubtitle.truncated

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="comment"> \qmlproperty string icon.name</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><span class="comment"> \qmlproperty var icon.source</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="comment"> \qmlproperty color icon.color</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"> \qmlproperty real icon.width</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span><span class="comment"> \qmlproperty real icon.height</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="comment"> \qmlproperty function
icon.fromControlsIcon</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
134</span><span class="comment"> Grouped property for icon
properties.</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
135</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
136</span><span class="comment"> \note By default, IconTitleSubtitle
will reserve the space for the icon,</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
<a href="classIconTitleSubtitle.html#ad339d55016a6242b1b5e9a1a3a741451"
class="line">137</a></span><span class="comment"> even if it is not set.
To remove that space, set \`icon.width\` to 0.</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
139</span><span class="comment"> \include iconpropertiesgroup.qdocinc
grouped-properties</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
140</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span> property
Primitives.IconPropertiesGroup icon: Primitives.IconPropertiesGroup {

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
<a href="classIconTitleSubtitle.html#a31c997b08aa251ce2ebf0083798368b2"
class="line">142</a></span> width: titleSubtitle.subtitleVisible ?
Platform.Units.iconSizes.medium : Platform.Units.iconSizes.smallMedium

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span> height: width

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span> }

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
<a href="classIconTitleSubtitle.html#a68a9f720a124f41bffc9815c6010ca7b"
class="line">146</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="comment"> \* The way the text property for the
title and subtitle should be displayed.</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
148</span><span class="comment"> \* \since 6.31</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
149</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
<a href="classIconTitleSubtitle.html#aed1b45ecc38551bc5e1f2347565db1ac"
class="line">150</a></span> property alias textFormat:
titleSubtitle.textFormat

</div>

<div class="line">

<span id="l00151"></span><span class="lineno">
151</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno">
152</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno">
153</span><span class="comment"> \brief Emitted when the user clicks on
a \a link embedded in the text of the title or subtitle.</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno">
154</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span> signal
linkActivated(string link)

</div>

<div class="line">

<span id="l00156"></span><span class="lineno">
156</span><span class="comment"></span>

</div>

</div>

<div class="line">

<span id="l00157"></span><span class="lineno">
157</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno">
158</span><span class="comment"> \brief Emitted when the user hovers on
a \a link embedded in the text of the title or subtitle.</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno">
159</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span> signal
linkHovered(string link)

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span> implicitWidth:
iconItem.implicitWidth + titleSubtitle.anchors.leftMargin +
titleSubtitle.implicitWidth

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>
implicitHeight: Math.max(iconItem.implicitHeight,
titleSubtitle.implicitHeight)

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span>
Primitives.Icon {

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span> id: iconItem

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span> anchors {

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span> left:
parent.left

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span> top:
parent.top

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span> bottom:
parent.bottom

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span> }

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span> source:
root.icon.name.length \> 0 ? root.icon.name : root.icon.source

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span> implicitWidth:
root.icon.width

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span>
implicitHeight: root.icon.height

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span> selected:
root.selected

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span> color:
root.icon.color

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span> }

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span> TitleSubtitle
{

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span> id:
titleSubtitle

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span> anchors {

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span> left:
iconItem.right

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span> leftMargin:
root.icon.width \> 0 ? Platform.Units.mediumSpacing : 0

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span> top:
parent.top

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span> bottom:
parent.bottom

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

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span> title:
root.title

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span>

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>
onLinkActivated: link =\> root.linkActivated(link)

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span> onLinkHovered:
link =\> root.linkHovered(link)

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span> }

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span>}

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
