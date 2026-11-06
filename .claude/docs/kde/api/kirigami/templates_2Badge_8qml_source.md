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

templates/Badge.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2025-2026 Nate
Graham \<nate@kde.org\></span>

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
QtQuick.Templates as T

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
org.kde.kirigami.primitives as Primitives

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
13</span><span class="comment"> \qmltype Badge</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> \inherits Control</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \brief A badge with a colored
background.</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> Useful for badging something in an
attention-getting way to indicate a</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> non-default status. Supports both text
and an icon, both optional.</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> If the badge has no text or has
single-line text, it will have a highly</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> rounded, pill-shaped appearance.
Otherwise it will be a rounded rectangle.</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> \image BadgeExample.png</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> \qml</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> import QtQuick</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> Row {</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> spacing:
Kirigami.Units.smallSpacing</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> // Typical usage:</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> Kirigami.Badge {</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> text: i18nc("@info badge text",
"New!")</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> type:
Kirigami.Badge.Type.Positive</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> // Using as a number badge:</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> Kirigami.Badge {</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> text: "25"</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> // Using as a warning with a re-colored
icon:</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> Kirigami.Badge {</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> icon.name: "edit-bomb-symbolic"</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> text: i18nc("@info badge text", "The
computer is about to explode")</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> type: Kirigami.Badge.Type.Warning</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> // Using with a custom color and
non-recolored icon:</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> Kirigami.Badge {</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> icon.name: "applications-science"</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> text: i18nc("@info badge text",
"Science")</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> customColor:
Kirigami.Theme.visitedLinkColor</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> \endqml</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> \since 6.25</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>T.Control {

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span> id: root

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> enum Type {

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> Information,

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> Positive,

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> Warning,

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> Error

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span> }

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> \qmlproperty string icon.name</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> \qmlproperty var icon.source</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> \qmlproperty color icon.color</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"> \qmlproperty real icon.width</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"> \qmlproperty real icon.height</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> \qmlproperty function
icon.fromControlsIcon</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> This grouped property determines the
appearance of the optional icon.</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> If you set the \c color property or pass
an icon name ending in</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> "-symbolic", the icon will be masked and
re-colored to match the text</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"> color.</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
<a href="classBadge.html#adb2ff2316ce83048dfa8a7ebade0b656"
class="line">87</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> The default is to display no
icon.</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> \include iconpropertiesgroup.qdocinc
grouped-properties</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> property
Primitives.IconPropertiesGroup icon: Primitives.IconPropertiesGroup {

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> width:
Platform.Units.iconSizes.sizeForLabels

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> height:
Platform.Units.iconSizes.sizeForLabels

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span> color:
"transparent"

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> }

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
<a href="classBadge.html#a39e30515a7ccc2bf2dfa653560078601"
class="line">99</a></span><span class="comment"> \qmlproperty string
text</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> This property determines the label text
in the badge. Long text will</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> wrap, but try to minimize text length
anyway. The label is limited to</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"> plain text.</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="comment"> The default value is an empty string,
i.e. no text.</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"> \since 6.25</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
<span class="keyword">property</span>
<span class="keywordtype">string</span>
<a href="classBadge.html#a39e30515a7ccc2bf2dfa653560078601"
class="code hl_property">text</a>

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
112</span><span class="comment"> \qmlproperty enumeration
Badge::type</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"> This property holds the badge type,
which affects the badge's</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"> default background color.</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"> One of</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
<a href="classBadge.html#a6b9b5ccff45f8538d67d6c6a3c2bc041"
class="line">118</a></span><span class="comment"> \list</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"> \li Information</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"> \li Positive</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment"> \li Warning</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span><span class="comment"> \li Error</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="comment"> \endlist</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="comment"> The default is
Kirigami.Badge.Type.Information, which the implementation</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><span class="comment"> should use to produce a soft blue
background with the Breeze color</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="comment"> scheme.</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>
<span class="keyword">property</span>
<span class="keywordtype">int</span>
<a href="classBadge.html#a6b9b5ccff45f8538d67d6c6a3c2bc041"
class="code hl_property">type</a>:
<a href="classBadge.html" class="code hl_class">Badge</a>.Type.Information

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
<a href="classBadge.html#a070a8fd489c21a47f230dec94637b111"
class="line">131</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="comment"> \qmlproperty color customColor</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
134</span><span class="comment"> When set, this property overrides the
default background color that was</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
135</span><span class="comment"> chosen by the implementation based on
the \c type property.</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
136</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment"> The implementation should set a legible
text color for whatever</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="comment"> color is chosen here. For maximum
control over the text color,</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
139</span><span class="comment"> also set \c customTextColor.</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
140</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
<a href="classBadge.html#ad2456f1ad4c9e7823840aba90d5da6c2"
class="line">141</a></span><span class="comment"> \since 6.25</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
142</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>
<span class="keyword">property</span> color
<a href="classBadge.html#a070a8fd489c21a47f230dec94637b111"
class="code hl_property">customColor</a>:
<span class="stringliteral">"transparent"</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
144</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="comment"> \qmlproperty color
customTextColor</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
148</span><span class="comment"> When set, this property overrides the
default text color that was</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
149</span><span class="comment"> chosen by the implementation based on
the \c type or \c customTextColor</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
150</span><span class="comment"> properties.</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno">
151</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno">
152</span><span class="comment"> \since 6.25</span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno">
153</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>
<span class="keyword">property</span> color
<a href="classBadge.html#ad2456f1ad4c9e7823840aba90d5da6c2"
class="code hl_property">customTextColor</a>:
<span class="stringliteral">"transparent"</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>
implicitHeight: Math.round(implicitContentHeight + topPadding +
bottomPadding)

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>
<span class="comment">// Make sure it's a perfect square/circle if it
would be slightly shorter than that</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span> implicitWidth:
Math.round(Math.max(implicitContentHeight + topPadding + bottomPadding,
implicitContentWidth + leftPadding + rightPadding))

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>
Accessible.name:
<a href="classBadge.html#a39e30515a7ccc2bf2dfa653560078601"
class="code hl_property">text</a>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>}

</div>

<div id="aclassBadge_html" class="ttc">

<div class="ttname">

[Badge](classBadge.html)

</div>

<div class="ttdoc">

A badge with a colored background.

</div>

<div class="ttdef">

**Definition**
[controls/Badge.qml:12](controls_2Badge_8qml_source.html#l00012)

</div>

</div>

<div id="aclassBadge_html_a070a8fd489c21a47f230dec94637b111"
class="ttc">

<div class="ttname">

[Badge::customColor](classBadge.html#a070a8fd489c21a47f230dec94637b111)

</div>

<div class="ttdeci">

color customColor

</div>

<div class="ttdef">

**Definition** [templates/Badge.qml:131](#l00131)

</div>

</div>

<div id="aclassBadge_html_a39e30515a7ccc2bf2dfa653560078601"
class="ttc">

<div class="ttname">

[Badge::text](classBadge.html#a39e30515a7ccc2bf2dfa653560078601)

</div>

<div class="ttdeci">

string text

</div>

<div class="ttdef">

**Definition** [templates/Badge.qml:99](#l00099)

</div>

</div>

<div id="aclassBadge_html_a6b9b5ccff45f8538d67d6c6a3c2bc041"
class="ttc">

<div class="ttname">

[Badge::type](classBadge.html#a6b9b5ccff45f8538d67d6c6a3c2bc041)

</div>

<div class="ttdeci">

int type

</div>

<div class="ttdef">

**Definition** [templates/Badge.qml:118](#l00118)

</div>

</div>

<div id="aclassBadge_html_ad2456f1ad4c9e7823840aba90d5da6c2"
class="ttc">

<div class="ttname">

[Badge::customTextColor](classBadge.html#ad2456f1ad4c9e7823840aba90d5da6c2)

</div>

<div class="ttdeci">

color customTextColor

</div>

<div class="ttdef">

**Definition** [templates/Badge.qml:141](#l00141)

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
