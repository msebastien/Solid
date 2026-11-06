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

colorutils.h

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
7</span><span class="preprocessor">\#pragma once</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include \<QColor\></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QJSValue\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<QObject\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include \<QQuickItem\></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="preprocessor">\#include
"kirigamiplatform_export.h"</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \* \qmlsingletontype ColorUtils</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \* \inqmlmodule
org.kde.kirigami.platform</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \* \brief Utilities for processing items
to obtain colors and information useful for</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> \* UIs that need to adjust to variable
elements.</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00023" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00023"></span><span class="lineno">
<a href="classColorUtils.html" class="line">23</a></span><span class="keyword">class
</span>KIRIGAMIPLATFORM_EXPORT ColorUtils :
<span class="keyword">public</span> QObject

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>{

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> Q_OBJECT

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> QML_ELEMENT

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span> QML_SINGLETON

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="keyword">public</span>:<span class="comment"></span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> \* \enum ColorUtils::Brightness</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> \* Describes the contrast of an
item.</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> \* \value Dark The item is dark and
requires a light foreground color to achieve readable contrast</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> \* \value Light The item is light and
requires a dark foreground color to achieve readable contrast</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
<span class="keyword">enum</span> Brightness {

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> Dark,

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span> Light,

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span> };

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>
Q_ENUM(Brightness)

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
<span class="keyword">explicit</span> ColorUtils(QObject \*parent =
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> \* \qmlmethod enumeration
ColorUtils::brightnessForColor(color color)</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> \* Returns whether \a color is bright or
dark.</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> \* \qml</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> \* import QtQuick</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> \* import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> \* Kirigami.Heading {</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> \* text: {</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> \* if
(Kirigami.ColorUtils.brightnessForColor("pink") ==
Kirigami.ColorUtils.Light) {</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> \* return "The color is light"</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> \* } else {</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> \* return "The color is dark"</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> \* \endqml</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> \* \since 5.69</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> Q_INVOKABLE
ColorUtils::Brightness
<a href="classColorUtils.html#a81d7e5668dc0ffe091550f266ee883a1"
class="code hl_function">brightnessForColor</a>(<span class="keyword">const</span>
QColor &color);

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> \* \qmlmethod real
ColorUtils::grayForColor(color color)</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \* Same Algorithm as brightnessForColor
but returns a 0 to 1 value for an</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> \* estimate of the equivalent gray light
value (luma).</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> \* 0 as full black, 1 as full white and
0.5 equivalent to a 50% gray.</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> \* \since 5.81</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> Q_INVOKABLE
qreal <a href="classColorUtils.html#a18f6c01656a83caf6be5300e5d7cf8db"
class="code hl_function">grayForColor</a>(<span class="keyword">const</span>
QColor &color);

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> \* \qmlmethod color
ColorUtils::alphaBlend(color foreground, color background)</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> \* Returns the result of overlaying the
foreground color on the background</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> \* color.</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> \* \a foreground The color to overlay on
the background.</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"> \* \a background The color to overlay
the foreground on.</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> \* \qml</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> \* import QtQuick</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> \* import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"> \* Rectangle {</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"> \* color:
Kirigami.ColorUtils.alphaBlend(Qt.rgba(0, 0, 0, 0.5), Qt.rgba(1, 1, 1,
1))</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"> \* \endqml</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> \* \since 5.69</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span> Q_INVOKABLE
QColor <a href="classColorUtils.html#a31445933d984982533b1669a2e8e150e"
class="code hl_function">alphaBlend</a>(<span class="keyword">const</span>
QColor &foreground, <span class="keyword">const</span> QColor
&background);

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="comment"> \* \qmlmethod color
ColorUtils::linearInterpolation(color one, color two, real
balance)</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"> \* Returns a linearly interpolated
color between color one and color two.</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"> \* \a one The color to linearly
interpolate from.</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"> \* \a two The color to linearly
interpolate to.</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"> \* \a balance The balance between the
two colors. 0.0 will return the</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"> \* first color, 1.0 will return the
second color. Values beyond these bounds</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"> \* are valid, and will result in
extrapolation.</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"> \* \qml</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"> \* import QtQuick</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"> \* import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment"> \* Rectangle {</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span><span class="comment"> \* color:
Kirigami.ColorUtils.linearInterpolation("black", "white", 0.5)</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="comment"> \* \endqml</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><span class="comment"> \* \since 5.69</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span> Q_INVOKABLE
QColor <a href="classColorUtils.html#a7bce52f358f8b1ff63d9a00b8dfbfdea"
class="code hl_function">linearInterpolation</a>(<span class="keyword">const</span>
QColor &one, <span class="keyword">const</span> QColor &two,
<span class="keywordtype">double</span> balance);

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span><span class="comment"> \* \qmlmethod color
ColorUtils::adjustColor(color color, var adjustments)</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"> \* Increases or decreases the
properties of color by fixed amounts.</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
134</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
135</span><span class="comment"> \* \a color The color to adjust.</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
136</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment"> \* \a adjustments The adjustments to
apply to the color.</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
139</span><span class="comment"> \* \qml</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
140</span><span class="comment"> \* {</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
141</span><span class="comment"> \* red: null, // Range: -255 to
255</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
142</span><span class="comment"> \* green: null, // Range: -255 to
255</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
143</span><span class="comment"> \* blue: null, // Range: -255 to
255</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
144</span><span class="comment"> \* hue: null, // Range: -360 to
360</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="comment"> \* saturation: null, // Range: -255 to
255</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="comment"> \* value: null // Range: -255 to
255</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="comment"> \* alpha: null, // Range: -255 to
255</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
148</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
149</span><span class="comment"> \* \endqml</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
150</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno">
151</span><span class="comment"> \* \warning It is an error to adjust
both RGB and HSV properties.</span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno">
152</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno">
153</span><span class="comment"> \* \since 5.69</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno">
154</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span> Q_INVOKABLE
QColor <a href="classColorUtils.html#a313b3a1fd29c5bbded8c2b424aa4ab4c"
class="code hl_function">adjustColor</a>(<span class="keyword">const</span>
QColor &color, <span class="keyword">const</span> QJSValue
&adjustments);

</div>

<div class="line">

<span id="l00156"></span><span class="lineno">
156</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00157"></span><span class="lineno">
157</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno">
158</span><span class="comment"> \* \qmlmethod color
ColorUtils::scaleColor(color color, var adjustments)</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno">
159</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno">
160</span><span class="comment"> \* Smoothly scales colors.</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno">
161</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno">
162</span><span class="comment"> \* \a color The color to adjust.</span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno">
163</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno">
164</span><span class="comment"> \* \a adjustments The adjustments to
apply to the color. Each value must</span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno">
165</span><span class="comment"> \* be between \`-100.0\` and \`100.0\`.
This indicates how far the property should</span>

</div>

<div class="line">

<span id="l00166"></span><span class="lineno">
166</span><span class="comment"> \* be scaled from its original to the
maximum if positive or to the minimum if</span>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno">
167</span><span class="comment"> \* negative.</span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno">
168</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno">
169</span><span class="comment"> \* \qml</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno">
170</span><span class="comment"> \* {</span>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno">
171</span><span class="comment"> \* red: null</span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno">
172</span><span class="comment"> \* green: null</span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno">
173</span><span class="comment"> \* blue: null</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno">
174</span><span class="comment"> \* saturation: null</span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno">
175</span><span class="comment"> \* value: null</span>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno">
176</span><span class="comment"> \* alpha: null</span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno">
177</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno">
178</span><span class="comment"> \* \endqml</span>

</div>

<div class="line">

<span id="l00179"></span><span class="lineno">
179</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno">
180</span><span class="comment"> \* \warning It is an error to scale
both RGB and HSV properties.</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno">
181</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno">
182</span><span class="comment"> \* \since 5.69</span>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno">
183</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span> Q_INVOKABLE
QColor <a href="classColorUtils.html#a5a8816f200c8139090e4842603fdb596"
class="code hl_function">scaleColor</a>(<span class="keyword">const</span>
QColor &color, <span class="keyword">const</span> QJSValue
&adjustments);

</div>

<div class="line">

<span id="l00185"></span><span class="lineno">
185</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno">
186</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno">
187</span><span class="comment"> \* \qmlmethod color
ColorUtils::tintWithAlpha(color targetColor, color tintColor, real
alpha)</span>

</div>

<div class="line">

<span id="l00188"></span><span class="lineno">
188</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00189"></span><span class="lineno">
189</span><span class="comment"> \* Tint a color using a separate alpha
value.</span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno">
190</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00191"></span><span class="lineno">
191</span><span class="comment"> \* This does the same as Qt.tint()
except that rather than using the tint</span>

</div>

<div class="line">

<span id="l00192"></span><span class="lineno">
192</span><span class="comment"> \* color's alpha value, it uses a
separate value that gets multiplied with</span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno">
193</span><span class="comment"> \* the tint color's alpha. This avoids
needing to create a new color just to</span>

</div>

<div class="line">

<span id="l00194"></span><span class="lineno">
194</span><span class="comment"> \* adjust an alpha value.</span>

</div>

<div class="line">

<span id="l00195"></span><span class="lineno">
195</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00196"></span><span class="lineno">
196</span><span class="comment"> \* \a targetColor The color to
tint.</span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno">
197</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00198"></span><span class="lineno">
198</span><span class="comment"> \* \a tintColor The color to tint
with.</span>

</div>

<div class="line">

<span id="l00199"></span><span class="lineno">
199</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00200"></span><span class="lineno">
200</span><span class="comment"> \* \a alpha The amount of tinting to
apply.</span>

</div>

<div class="line">

<span id="l00201"></span><span class="lineno">
201</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00202"></span><span class="lineno">
202</span><span class="comment"> \* \sa Qt.tint()</span>

</div>

<div class="line">

<span id="l00203"></span><span class="lineno">
203</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span> Q_INVOKABLE
QColor <a href="classColorUtils.html#a79557e1fecee8997ffe75af668a1faeb"
class="code hl_function">tintWithAlpha</a>(<span class="keyword">const</span>
QColor &targetColor, <span class="keyword">const</span> QColor
&tintColor, <span class="keywordtype">double</span> alpha);

</div>

<div class="line">

<span id="l00205"></span><span class="lineno">
205</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00206"></span><span class="lineno">
206</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00207"></span><span class="lineno">
207</span><span class="comment"> \* \qmlmethod real
ColorUtils::chroma(color color)</span>

</div>

<div class="line">

<span id="l00208"></span><span class="lineno">
208</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00209"></span><span class="lineno">
209</span><span class="comment"> \* Returns the CIELAB chroma of the
given color.</span>

</div>

<div class="line">

<span id="l00210"></span><span class="lineno">
210</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00211"></span><span class="lineno">
211</span><span class="comment"> \* CIELAB chroma may give a better
quantification of how vibrant a color is compared to HSV
saturation.</span>

</div>

<div class="line">

<span id="l00212"></span><span class="lineno">
212</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00213"></span><span class="lineno">
213</span><span class="comment"> \* \sa
{https://en.wikipedia.org/wiki/Colorfulness} {Colorfulness
(Wikipedia)}</span>

</div>

<div class="line">

<span id="l00214"></span><span class="lineno">
214</span><span class="comment"> \* \sa
{https://en.wikipedia.org/wiki/CIELAB_color_space} {CIELAB Color Space
(Wikipedia)}</span>

</div>

<div class="line">

<span id="l00215"></span><span class="lineno">
215</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span> Q_INVOKABLE
<span class="keyword">static</span> qreal
<a href="classColorUtils.html#a6a583b25fdd30f8f71dbbed7f11305bb"
class="code hl_function">chroma</a>(<span class="keyword">const</span>
QColor &color);

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span>

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span>
<span class="keyword">struct </span>XYZColor {

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span> qreal x = 0;

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span> qreal y = 0;

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span> qreal z = 0;

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span> };

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span>

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span>
<span class="keyword">struct </span>LabColor {

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span> qreal l = 0;

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span> qreal a = 0;

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span> qreal b = 0;

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span> };

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span>

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span>
<span class="comment">// Not for QML, returns the comvertion from srgb
of a QColor and XYZ colorspace</span>

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span>
<span class="keyword">static</span> ColorUtils::XYZColor
colorToXYZ(<span class="keyword">const</span> QColor &color);

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span>

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span>
<span class="comment">// Not for QML, returns the comvertion from srgb
of a QColor and Lab colorspace</span>

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span>
<span class="keyword">static</span> ColorUtils::LabColor
colorToLab(<span class="keyword">const</span> QColor &color);

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span>

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span>
<span class="keyword">static</span> qreal
luminance(<span class="keyword">const</span> QColor &color);

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span>};

</div>

</div>

<div id="aclassColorUtils_html_a18f6c01656a83caf6be5300e5d7cf8db"
class="ttc">

<div class="ttname">

[ColorUtils::grayForColor](classColorUtils.html#a18f6c01656a83caf6be5300e5d7cf8db)

</div>

<div class="ttdeci">

Q_INVOKABLE qreal grayForColor(const QColor &color)

</div>

<div class="ttdef">

**Definition** [colorutils.cpp:30](colorutils_8cpp_source.html#l00030)

</div>

</div>

<div id="aclassColorUtils_html_a313b3a1fd29c5bbded8c2b424aa4ab4c"
class="ttc">

<div class="ttname">

[ColorUtils::adjustColor](classColorUtils.html#a313b3a1fd29c5bbded8c2b424aa4ab4c)

</div>

<div class="ttdeci">

Q_INVOKABLE QColor adjustColor(const QColor &color, const QJSValue
&adjustments)

</div>

<div class="ttdef">

**Definition** [colorutils.cpp:133](colorutils_8cpp_source.html#l00133)

</div>

</div>

<div id="aclassColorUtils_html_a31445933d984982533b1669a2e8e150e"
class="ttc">

<div class="ttname">

[ColorUtils::alphaBlend](classColorUtils.html#a31445933d984982533b1669a2e8e150e)

</div>

<div class="ttdeci">

Q_INVOKABLE QColor alphaBlend(const QColor &foreground, const QColor
&background)

</div>

<div class="ttdef">

**Definition** [colorutils.cpp:35](colorutils_8cpp_source.html#l00035)

</div>

</div>

<div id="aclassColorUtils_html_a5a8816f200c8139090e4842603fdb596"
class="ttc">

<div class="ttname">

[ColorUtils::scaleColor](classColorUtils.html#a5a8816f200c8139090e4842603fdb596)

</div>

<div class="ttdeci">

Q_INVOKABLE QColor scaleColor(const QColor &color, const QJSValue
&adjustments)

</div>

<div class="ttdef">

**Definition** [colorutils.cpp:179](colorutils_8cpp_source.html#l00179)

</div>

</div>

<div id="aclassColorUtils_html_a6a583b25fdd30f8f71dbbed7f11305bb"
class="ttc">

<div class="ttname">

[ColorUtils::chroma](classColorUtils.html#a6a583b25fdd30f8f71dbbed7f11305bb)

</div>

<div class="ttdeci">

static Q_INVOKABLE qreal chroma(const QColor &color)

</div>

<div class="ttdef">

**Definition** [colorutils.cpp:304](colorutils_8cpp_source.html#l00304)

</div>

</div>

<div id="aclassColorUtils_html_a79557e1fecee8997ffe75af668a1faeb"
class="ttc">

<div class="ttname">

[ColorUtils::tintWithAlpha](classColorUtils.html#a79557e1fecee8997ffe75af668a1faeb)

</div>

<div class="ttdeci">

Q_INVOKABLE QColor tintWithAlpha(const QColor &targetColor, const QColor
&tintColor, double alpha)

</div>

<div class="ttdef">

**Definition** [colorutils.cpp:230](colorutils_8cpp_source.html#l00230)

</div>

</div>

<div id="aclassColorUtils_html_a7bce52f358f8b1ff63d9a00b8dfbfdea"
class="ttc">

<div class="ttname">

[ColorUtils::linearInterpolation](classColorUtils.html#a7bce52f358f8b1ff63d9a00b8dfbfdea)

</div>

<div class="ttdeci">

Q_INVOKABLE QColor linearInterpolation(const QColor &one, const QColor
&two, double balance)

</div>

<div class="ttdef">

**Definition** [colorutils.cpp:61](colorutils_8cpp_source.html#l00061)

</div>

</div>

<div id="aclassColorUtils_html_a81d7e5668dc0ffe091550f266ee883a1"
class="ttc">

<div class="ttname">

[ColorUtils::brightnessForColor](classColorUtils.html#a81d7e5668dc0ffe091550f266ee883a1)

</div>

<div class="ttdeci">

Q_INVOKABLE ColorUtils::Brightness brightnessForColor(const QColor
&color)

</div>

<div class="ttdef">

**Definition** [colorutils.cpp:21](colorutils_8cpp_source.html#l00021)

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
