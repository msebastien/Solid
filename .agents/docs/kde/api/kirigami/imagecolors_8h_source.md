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

imagecolors.h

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2020 Marco
Martin \<mart@kde.org\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment"> \* SPDX-FileCopyrightText: 2024 ivan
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

<span id="l00007"></span><span class="lineno"> 7</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#pragma once</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QColor\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<QFuture\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include \<QImage\></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="preprocessor">\#include \<QObject\></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="preprocessor">\#include \<QPointer\></span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="preprocessor">\#include \<QQuickItem\></span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="preprocessor">\#include
\<QQuickItemGrabResult\></span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="preprocessor">\#include \<QQuickWindow\></span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="preprocessor">\#include
\<platform/colorutils.h\></span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \* \qmlvaluetype
imageColorsPaletteSwatch</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> \* \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00025" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00025"></span><span class="lineno">
<a href="structPaletteSwatch.html" class="line">25</a></span><span class="keyword">struct
</span>PaletteSwatch {

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> Q_GADGET

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>
QML_VALUE_TYPE(imageColorsPaletteSwatch)

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> \* \qmlproperty real
imageColorsPaletteSwatch::ratio</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> \* How dominant the color is in the
source image.</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
<a href="structPaletteSwatch.html#ae04ae2dd607bce6ab5b47c2f1fff411b"
class="line">34</a></span> Q_PROPERTY(qreal
<a href="structPaletteSwatch.html#ae04ae2dd607bce6ab5b47c2f1fff411b"
class="code hl_property">ratio</a> READ
<a href="structPaletteSwatch.html#ae04ae2dd607bce6ab5b47c2f1fff411b"
class="code hl_property">ratio</a> FINAL)

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> \* \qmlproperty color
imageColorsPaletteSwatch::color</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> \* The color of the list item</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
<a href="structPaletteSwatch.html#ad7d8427779809cdf0a4b9ee73f909054"
class="line">41</a></span> Q_PROPERTY(QColor
<a href="structPaletteSwatch.html#ad7d8427779809cdf0a4b9ee73f909054"
class="code hl_property">color</a> READ
<a href="structPaletteSwatch.html#ad7d8427779809cdf0a4b9ee73f909054"
class="code hl_property">color</a> FINAL)

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> \* \qmlproperty color
imageColorsPaletteSwatch::contrastColor</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> \* The color from the source image
that's closest to the inverse of color.</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
<a href="structPaletteSwatch.html#a64deb41e5be968d21917e15f098fef29"
class="line">48</a></span> Q_PROPERTY(QColor
<a href="structPaletteSwatch.html#a64deb41e5be968d21917e15f098fef29"
class="code hl_property">contrastColor</a> READ
<a href="structPaletteSwatch.html#a64deb41e5be968d21917e15f098fef29"
class="code hl_property">contrastColor</a> FINAL)

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>public:

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> explicit
PaletteSwatch();

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span> explicit
PaletteSwatch(qreal
<a href="structPaletteSwatch.html#ae04ae2dd607bce6ab5b47c2f1fff411b"
class="code hl_property">ratio</a>, const QColor
&<a href="structPaletteSwatch.html#ad7d8427779809cdf0a4b9ee73f909054"
class="code hl_property">color</a>, const QColor
&<a href="structPaletteSwatch.html#a64deb41e5be968d21917e15f098fef29"
class="code hl_property">contrastColor</a>);

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> qreal
<a href="structPaletteSwatch.html#ae04ae2dd607bce6ab5b47c2f1fff411b"
class="code hl_property">ratio</a>() const;

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span> const QColor
&<a href="structPaletteSwatch.html#ad7d8427779809cdf0a4b9ee73f909054"
class="code hl_property">color</a>() const;

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> const QColor
&<a href="structPaletteSwatch.html#a64deb41e5be968d21917e15f098fef29"
class="code hl_property">contrastColor</a>() const;

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>
<span class="keywordtype">bool</span> operator==(const PaletteSwatch
&other) const;

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>private:

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span> qreal m_ratio;

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span> QColor m_color;

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span> QColor
m_contrastColor;

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>};

</div>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>struct ImageData
{

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
<span class="keyword">struct </span>colorStat {

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> QList\<QRgb\>
colors;

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> QRgb centroid =
0;

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> qreal
<a href="structPaletteSwatch.html#ae04ae2dd607bce6ab5b47c2f1fff411b"
class="code hl_property">ratio</a> = 0;

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> };

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>
<span class="keyword">struct </span>colorSet {

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span> QColor average;

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> QColor text;

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span> QColor
background;

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> QColor
highlight;

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> };

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> QList\<QRgb\>
m_samples;

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>
QList\<colorStat\> m_clusters;

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>
QList\<PaletteSwatch\> m_palette;

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
<span class="keywordtype">bool</span> m_darkPalette =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span> QColor
m_dominant = Qt::transparent;

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> QColor
m_dominantContrast;

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> QColor
m_average;

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span> QColor
m_highlight;

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> QColor
m_closestToBlack;

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span> QColor
m_closestToWhite;

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>};

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"> \* \qmltype ImageColors</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"> \* \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"> \* \brief Extracts the dominant colors
from an element or an image and exports it to a color palette.</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00100" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00100"></span><span class="lineno">
<a href="classImageColors.html" class="line">100</a></span><span class="keyword">class
</span>ImageColors : <span class="keyword">public</span> QObject

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>{

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span> Q_OBJECT

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>
QML_ELEMENT<span class="comment"></span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="comment"> \* \qmlproperty var
ImageColors::source</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"> \* The source from which colors should
be extracted from.</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"> \* source can be one of the
following:</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"> \* \list</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"> \* \li Item</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> \* \li QImage</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"> \* \li QIcon</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"> \* \li Icon name</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"> \* \endlist</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"> \* Note that an Item's color palette
will only be extracted once unless you</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"> \* call update(), regardless of how the
item hanges.</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
<a href="classImageColors.html#a346c26103088e25aea2e3883499ef030"
class="line">120</a></span> Q_PROPERTY(QVariant
<a href="classImageColors.html#a346c26103088e25aea2e3883499ef030"
class="code hl_property">source</a> READ
<a href="classImageColors.html#a346c26103088e25aea2e3883499ef030"
class="code hl_property">source</a> WRITE setSource NOTIFY sourceChanged
FINAL)

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="comment"> \* \qmlproperty
list\<imageColorsPaletteSwatch\> ImageColors::palette</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="comment"> \* A list of colors and related
information about then.</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="comment"> \* Each list item has the following
properties:</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><span class="comment"> \* \list</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="comment"> \* \li color: The color of the list
item.</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"> \* \li ratio: How dominant the color is
in the source image.</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span><span class="comment"> \* \li contrastingColor: The color from
the source image that's closest to the inverse of color.</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="comment"> \* \endlist</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
134</span><span class="comment"> \* The list is sorted by \c ratio; the
first element is the most</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
135</span><span class="comment"> \* dominant color in the source image
and the last element is the</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
136</span><span class="comment"> \* least dominant color of the
image.</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="comment"> \* \note K-means clustering is used to
extract these colors; see \l
{https://en.wikipedia.org/wiki/K-means_clustering} {K-Means Clustering
(Wikipedia)}.</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
139</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
<a href="classImageColors.html#ab7b14ae4e16b2e5fcab76855e2d81c67"
class="line">140</a></span>
Q_PROPERTY(QList\<<a href="structPaletteSwatch.html"
class="code hl_struct">PaletteSwatch</a>\>
<a href="classImageColors.html#ab7b14ae4e16b2e5fcab76855e2d81c67"
class="code hl_property">palette</a> READ
<a href="classImageColors.html#ab7b14ae4e16b2e5fcab76855e2d81c67"
class="code hl_property">palette</a> NOTIFY paletteChanged FINAL)

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
141</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
142</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
143</span><span class="comment"> \* \qmlproperty int
ImageColors::paletteBrightness</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
144</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="comment"> \* Information whether the palette is
towards a light or dark color</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="comment"> \* scheme, possible values are:</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="comment"> \* \list</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
148</span><span class="comment"> \* \li ColorUtils.Light</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
149</span><span class="comment"> \* \li ColorUtils.Dark</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
150</span><span class="comment"> \* \endlist</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno">
151</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno">
<a href="classImageColors.html#ad135da55a2acca96d469ce7d9b1b8b12"
class="line">152</a></span>
Q_PROPERTY(<a href="classColorUtils.html" class="code hl_class">ColorUtils</a>::Brightness
<a href="classImageColors.html#ad135da55a2acca96d469ce7d9b1b8b12"
class="code hl_property">paletteBrightness</a> READ
<a href="classImageColors.html#ad135da55a2acca96d469ce7d9b1b8b12"
class="code hl_property">paletteBrightness</a> NOTIFY paletteChanged
FINAL)

</div>

<div class="line">

<span id="l00153"></span><span class="lineno">
153</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno">
154</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno">
155</span><span class="comment"> \* \qmlproperty color
ImageColors::average</span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno">
156</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00157"></span><span class="lineno">
157</span><span class="comment"> \* The average color of the source
image.</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno">
158</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno">
<a href="classImageColors.html#ae70270509d834ca976bddbd4e2e72502"
class="line">159</a></span> Q_PROPERTY(QColor
<a href="classImageColors.html#ae70270509d834ca976bddbd4e2e72502"
class="code hl_property">average</a> READ
<a href="classImageColors.html#ae70270509d834ca976bddbd4e2e72502"
class="code hl_property">average</a> NOTIFY paletteChanged FINAL)

</div>

<div class="line">

<span id="l00160"></span><span class="lineno">
160</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno">
161</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno">
162</span><span class="comment"> \* \qmlproperty color
ImageColors::dominant</span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno">
163</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno">
164</span><span class="comment"> \* The dominant color of the source
image.</span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno">
165</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00166"></span><span class="lineno">
166</span><span class="comment"> \* The dominant color of the image is
the color of the largest</span>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno">
167</span><span class="comment"> \* cluster in the image.</span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno">
168</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno">
169</span><span class="comment"> \* See \l
{https://en.wikipedia.org/wiki/K-means_clustering} {K-Means Clustering
(Wikipedia)}</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno">
170</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno">
<a href="classImageColors.html#a767762496f316c7907887eb53081257d"
class="line">171</a></span> Q_PROPERTY(QColor
<a href="classImageColors.html#a767762496f316c7907887eb53081257d"
class="code hl_property">dominant</a> READ
<a href="classImageColors.html#a767762496f316c7907887eb53081257d"
class="code hl_property">dominant</a> NOTIFY paletteChanged FINAL)

</div>

<div class="line">

<span id="l00172"></span><span class="lineno">
172</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno">
173</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno">
174</span><span class="comment"> \* \qmlproperty color
ImageColors::dominantContrast</span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno">
175</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno">
176</span><span class="comment"> \* Suggested "contrasting" color to the
dominant one. It's the color in the palette nearest to the negative of
the dominant</span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno">
177</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno">
<a href="classImageColors.html#acef6e68a875fa5bd2e9fee99289465b1"
class="line">178</a></span> Q_PROPERTY(QColor
<a href="classImageColors.html#acef6e68a875fa5bd2e9fee99289465b1"
class="code hl_property">dominantContrast</a> READ
<a href="classImageColors.html#acef6e68a875fa5bd2e9fee99289465b1"
class="code hl_property">dominantContrast</a> NOTIFY paletteChanged
FINAL)

</div>

<div class="line">

<span id="l00179"></span><span class="lineno">
179</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno">
180</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno">
181</span><span class="comment"> \* \qmlproperty color
ImageColors::highlight</span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno">
182</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno">
183</span><span class="comment"> \* An accent color extracted from the
source image.</span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno">
184</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00185"></span><span class="lineno">
185</span><span class="comment"> \* The accent color is the color
cluster with the highest CIELAB</span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno">
186</span><span class="comment"> \* chroma in the source image.</span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno">
187</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00188"></span><span class="lineno">
188</span><span class="comment"> \* See \l
{https://en.wikipedia.org/wiki/Colorfulness#Chroma} {Chroma
(Wikipedia)}</span>

</div>

<div class="line">

<span id="l00189"></span><span class="lineno">
189</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno">
<a href="classImageColors.html#af54fd42ae72e78ffc7de9d91e346048c"
class="line">190</a></span> Q_PROPERTY(QColor
<a href="classImageColors.html#af54fd42ae72e78ffc7de9d91e346048c"
class="code hl_property">highlight</a> READ
<a href="classImageColors.html#af54fd42ae72e78ffc7de9d91e346048c"
class="code hl_property">highlight</a> NOTIFY paletteChanged FINAL)

</div>

<div class="line">

<span id="l00191"></span><span class="lineno">
191</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00192"></span><span class="lineno">
192</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno">
193</span><span class="comment"> \* \qmlproperty color
ImageColors::foreground</span>

</div>

<div class="line">

<span id="l00194"></span><span class="lineno">
194</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00195"></span><span class="lineno">
195</span><span class="comment"> \* A color suitable for rendering text
and other foreground</span>

</div>

<div class="line">

<span id="l00196"></span><span class="lineno">
196</span><span class="comment"> \* over the source image.</span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno">
197</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00198"></span><span class="lineno">
198</span><span class="comment"> \* On dark items, this will be the
color closest to white in</span>

</div>

<div class="line">

<span id="l00199"></span><span class="lineno">
199</span><span class="comment"> \* the image if it's light enough, or a
bright gray otherwise.</span>

</div>

<div class="line">

<span id="l00200"></span><span class="lineno">
200</span><span class="comment"> \* On light items, this will be the
color closest to black in</span>

</div>

<div class="line">

<span id="l00201"></span><span class="lineno">
201</span><span class="comment"> \* the image if it's dark enough, or a
dark gray otherwise.</span>

</div>

<div class="line">

<span id="l00202"></span><span class="lineno">
202</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00203"></span><span class="lineno">
<a href="classImageColors.html#a37eb4b812c516aa86c2e95142462d859"
class="line">203</a></span> Q_PROPERTY(QColor
<a href="classImageColors.html#a37eb4b812c516aa86c2e95142462d859"
class="code hl_property">foreground</a> READ
<a href="classImageColors.html#a37eb4b812c516aa86c2e95142462d859"
class="code hl_property">foreground</a> NOTIFY paletteChanged FINAL)

</div>

<div class="line">

<span id="l00204"></span><span class="lineno">
204</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00205"></span><span class="lineno">
205</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00206"></span><span class="lineno">
206</span><span class="comment"> \* \qmlproperty color
ImageColors::background</span>

</div>

<div class="line">

<span id="l00207"></span><span class="lineno">
207</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00208"></span><span class="lineno">
208</span><span class="comment"> \* A color suitable for rendering a
background behind the</span>

</div>

<div class="line">

<span id="l00209"></span><span class="lineno">
209</span><span class="comment"> \* source image.</span>

</div>

<div class="line">

<span id="l00210"></span><span class="lineno">
210</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00211"></span><span class="lineno">
211</span><span class="comment"> \* On dark items, this will be the
color closest to black in the</span>

</div>

<div class="line">

<span id="l00212"></span><span class="lineno">
212</span><span class="comment"> \* image if it's dark enough, or a dark
gray otherwise.</span>

</div>

<div class="line">

<span id="l00213"></span><span class="lineno">
213</span><span class="comment"> \* On light items, this will be the
color closest to white</span>

</div>

<div class="line">

<span id="l00214"></span><span class="lineno">
214</span><span class="comment"> \* in the image if it's light enough,
or a bright gray otherwise.</span>

</div>

<div class="line">

<span id="l00215"></span><span class="lineno">
215</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00216"></span><span class="lineno">
<a href="classImageColors.html#aeb49c0b4a2083ce970f2ffaa06513bc9"
class="line">216</a></span> Q_PROPERTY(QColor
<a href="classImageColors.html#aeb49c0b4a2083ce970f2ffaa06513bc9"
class="code hl_property">background</a> READ
<a href="classImageColors.html#aeb49c0b4a2083ce970f2ffaa06513bc9"
class="code hl_property">background</a> NOTIFY paletteChanged FINAL)

</div>

<div class="line">

<span id="l00217"></span><span class="lineno">
217</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00218"></span><span class="lineno">
218</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00219"></span><span class="lineno">
219</span><span class="comment"> \* \qmlproperty color
ImageColors::closestToWhite</span>

</div>

<div class="line">

<span id="l00220"></span><span class="lineno">
220</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00221"></span><span class="lineno">
221</span><span class="comment"> \* The lightest color of the source
image.</span>

</div>

<div class="line">

<span id="l00222"></span><span class="lineno">
222</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00223"></span><span class="lineno">
<a href="classImageColors.html#a7302268b0951c97b61c8eac24fe479e6"
class="line">223</a></span> Q_PROPERTY(QColor
<a href="classImageColors.html#a7302268b0951c97b61c8eac24fe479e6"
class="code hl_property">closestToWhite</a> READ
<a href="classImageColors.html#a7302268b0951c97b61c8eac24fe479e6"
class="code hl_property">closestToWhite</a> NOTIFY paletteChanged FINAL)

</div>

<div class="line">

<span id="l00224"></span><span class="lineno">
224</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00225"></span><span class="lineno">
225</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00226"></span><span class="lineno">
226</span><span class="comment"> \* \qmlproperty color
ImageColors::closestToBlack</span>

</div>

<div class="line">

<span id="l00227"></span><span class="lineno">
227</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00228"></span><span class="lineno">
228</span><span class="comment"> \* The darkest color of the source
image.</span>

</div>

<div class="line">

<span id="l00229"></span><span class="lineno">
229</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00230"></span><span class="lineno">
<a href="classImageColors.html#a9f34a7aafd75a97a3f5310ed47f36ce0"
class="line">230</a></span> Q_PROPERTY(QColor
<a href="classImageColors.html#a9f34a7aafd75a97a3f5310ed47f36ce0"
class="code hl_property">closestToBlack</a> READ
<a href="classImageColors.html#a9f34a7aafd75a97a3f5310ed47f36ce0"
class="code hl_property">closestToBlack</a> NOTIFY paletteChanged FINAL)

</div>

<div class="line">

<span id="l00231"></span><span class="lineno">
231</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00232"></span><span class="lineno">
232</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00233"></span><span class="lineno">
233</span><span class="comment"> \* \qmlproperty
list\<imageColorsPaletteSwatch\> ImageColors::fallbackPalette</span>

</div>

<div class="line">

<span id="l00234"></span><span class="lineno">
234</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00235"></span><span class="lineno">
235</span><span class="comment"> \* The value to return when palette is
not available, e.g. when</span>

</div>

<div class="line">

<span id="l00236"></span><span class="lineno">
236</span><span class="comment"> \* ImageColors is still computing it or
the source is invalid.</span>

</div>

<div class="line">

<span id="l00237"></span><span class="lineno">
237</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00238"></span><span class="lineno">
<a href="classImageColors.html#af20805bb23a7882b232f0fd003682725"
class="line">238</a></span>
Q_PROPERTY(QList\<<a href="structPaletteSwatch.html"
class="code hl_struct">PaletteSwatch</a>\>
<a href="classImageColors.html#af20805bb23a7882b232f0fd003682725"
class="code hl_property">fallbackPalette</a> MEMBER m_fallbackPalette
NOTIFY fallbackPaletteChanged FINAL)

</div>

<div class="line">

<span id="l00239"></span><span class="lineno">
239</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00240"></span><span class="lineno">
240</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00241"></span><span class="lineno">
241</span><span class="comment"> \* \qmlproperty int
ImageColors::fallbackPaletteBrightness</span>

</div>

<div class="line">

<span id="l00242"></span><span class="lineno">
242</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00243"></span><span class="lineno">
243</span><span class="comment"> \* The value to return when
paletteBrightness is not available, e.g. when</span>

</div>

<div class="line">

<span id="l00244"></span><span class="lineno">
244</span><span class="comment"> \* ImageColors is still computing it or
the source is invalid.</span>

</div>

<div class="line">

<span id="l00245"></span><span class="lineno">
245</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00246"></span><span class="lineno">
<a href="classImageColors.html#a170ffd53663310a4be88b8c26beb5471"
class="line">246</a></span>
Q_PROPERTY(<a href="classColorUtils.html" class="code hl_class">ColorUtils</a>::Brightness
<a href="classImageColors.html#a170ffd53663310a4be88b8c26beb5471"
class="code hl_property">fallbackPaletteBrightness</a> MEMBER
m_fallbackPaletteBrightness NOTIFY fallbackPaletteBrightnessChanged
FINAL)

</div>

<div class="line">

<span id="l00247"></span><span class="lineno">
247</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00248"></span><span class="lineno">
248</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00249"></span><span class="lineno">
249</span><span class="comment"> \* \qmlproperty color
ImageColors::fallbackAverage</span>

</div>

<div class="line">

<span id="l00250"></span><span class="lineno">
250</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00251"></span><span class="lineno">
251</span><span class="comment"> \* The value to return when average is
not available, e.g. when</span>

</div>

<div class="line">

<span id="l00252"></span><span class="lineno">
252</span><span class="comment"> \* ImageColors is still computing it or
the source is invalid.</span>

</div>

<div class="line">

<span id="l00253"></span><span class="lineno">
253</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00254"></span><span class="lineno">
<a href="classImageColors.html#a87dc17d00cd2ed1a4eb2be835f6fc1e8"
class="line">254</a></span> Q_PROPERTY(QColor
<a href="classImageColors.html#a87dc17d00cd2ed1a4eb2be835f6fc1e8"
class="code hl_property">fallbackAverage</a> MEMBER m_fallbackAverage
NOTIFY fallbackAverageChanged FINAL)

</div>

<div class="line">

<span id="l00255"></span><span class="lineno">
255</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00256"></span><span class="lineno">
256</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00257"></span><span class="lineno">
257</span><span class="comment"> \* \qmlproperty color
ImageColors::fallbackDominant</span>

</div>

<div class="line">

<span id="l00258"></span><span class="lineno">
258</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00259"></span><span class="lineno">
259</span><span class="comment"> \* The value to return when dominant is
not available, e.g. when</span>

</div>

<div class="line">

<span id="l00260"></span><span class="lineno">
260</span><span class="comment"> \* ImageColors is still computing it or
the source is invalid.</span>

</div>

<div class="line">

<span id="l00261"></span><span class="lineno">
261</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00262"></span><span class="lineno">
<a href="classImageColors.html#a142fd1fe2be4692acc620ee4c272db7a"
class="line">262</a></span> Q_PROPERTY(QColor
<a href="classImageColors.html#a142fd1fe2be4692acc620ee4c272db7a"
class="code hl_property">fallbackDominant</a> MEMBER m_fallbackDominant
NOTIFY fallbackDominantChanged FINAL)

</div>

<div class="line">

<span id="l00263"></span><span class="lineno">
263</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00264"></span><span class="lineno">
264</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00265"></span><span class="lineno">
265</span><span class="comment"> \* \qmlproperty color
ImageColors::fallbackDominantContrasting</span>

</div>

<div class="line">

<span id="l00266"></span><span class="lineno">
266</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00267"></span><span class="lineno">
267</span><span class="comment"> \* The value to return when
dominantContrasting is not available, e.g. when</span>

</div>

<div class="line">

<span id="l00268"></span><span class="lineno">
268</span><span class="comment"> \* ImageColors is still computing it or
the source is invalid.</span>

</div>

<div class="line">

<span id="l00269"></span><span class="lineno">
269</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00270"></span><span class="lineno">
<a href="classImageColors.html#ae583145c968a21b14826a8249db66da2"
class="line">270</a></span> Q_PROPERTY(QColor
<a href="classImageColors.html#ae583145c968a21b14826a8249db66da2"
class="code hl_property">fallbackDominantContrasting</a> MEMBER
m_fallbackDominantContrasting NOTIFY fallbackDominantContrastingChanged
FINAL)

</div>

<div class="line">

<span id="l00271"></span><span class="lineno">
271</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00272"></span><span class="lineno">
272</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00273"></span><span class="lineno">
273</span><span class="comment"> \* \qmlproperty color
ImageColors::fallbackHighlight</span>

</div>

<div class="line">

<span id="l00274"></span><span class="lineno">
274</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00275"></span><span class="lineno">
275</span><span class="comment"> \* The value to return when highlight
is not available, e.g. when</span>

</div>

<div class="line">

<span id="l00276"></span><span class="lineno">
276</span><span class="comment"> \* ImageColors is still computing it or
the source is invalid.</span>

</div>

<div class="line">

<span id="l00277"></span><span class="lineno">
277</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00278"></span><span class="lineno">
<a href="classImageColors.html#afe8cde01c1a2c5f3ea5943d35a7720af"
class="line">278</a></span> Q_PROPERTY(QColor
<a href="classImageColors.html#afe8cde01c1a2c5f3ea5943d35a7720af"
class="code hl_property">fallbackHighlight</a> MEMBER
m_fallbackHighlight NOTIFY fallbackHighlightChanged FINAL)

</div>

<div class="line">

<span id="l00279"></span><span class="lineno">
279</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00280"></span><span class="lineno">
280</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00281"></span><span class="lineno">
281</span><span class="comment"> \* \qmlproperty color
ImageColors::fallbackForeground</span>

</div>

<div class="line">

<span id="l00282"></span><span class="lineno">
282</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00283"></span><span class="lineno">
283</span><span class="comment"> \* The value to return when foreground
is not available, e.g. when</span>

</div>

<div class="line">

<span id="l00284"></span><span class="lineno">
284</span><span class="comment"> \* ImageColors is still computing it or
the source is invalid.</span>

</div>

<div class="line">

<span id="l00285"></span><span class="lineno">
285</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00286"></span><span class="lineno">
<a href="classImageColors.html#abd22ea0f9a85210ef3d2c26c3fba89da"
class="line">286</a></span> Q_PROPERTY(QColor
<a href="classImageColors.html#abd22ea0f9a85210ef3d2c26c3fba89da"
class="code hl_property">fallbackForeground</a> MEMBER
m_fallbackForeground NOTIFY fallbackForegroundChanged FINAL)

</div>

<div class="line">

<span id="l00287"></span><span class="lineno">
287</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00288"></span><span class="lineno">
288</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00289"></span><span class="lineno">
289</span><span class="comment"> \* \qmlproperty color
ImageColors::fallbackBackground</span>

</div>

<div class="line">

<span id="l00290"></span><span class="lineno">
290</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00291"></span><span class="lineno">
291</span><span class="comment"> \* The value to return when background
is not available, e.g. when</span>

</div>

<div class="line">

<span id="l00292"></span><span class="lineno">
292</span><span class="comment"> \* ImageColors is still computing it or
the source is invalid.</span>

</div>

<div class="line">

<span id="l00293"></span><span class="lineno">
293</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00294"></span><span class="lineno">
<a href="classImageColors.html#aa830e689e75955c3e3beb56dea46f5ae"
class="line">294</a></span> Q_PROPERTY(QColor
<a href="classImageColors.html#aa830e689e75955c3e3beb56dea46f5ae"
class="code hl_property">fallbackBackground</a> MEMBER
m_fallbackBackground NOTIFY fallbackBackgroundChanged FINAL)

</div>

<div class="line">

<span id="l00295"></span><span class="lineno"> 295</span>

</div>

<div class="line">

<span id="l00296"></span><span class="lineno"> 296</span>public:

</div>

<div class="line">

<span id="l00297"></span><span class="lineno"> 297</span> explicit
ImageColors(QObject \*parent =
<span class="keywordtype">nullptr</span>);

</div>

<div class="line">

<span id="l00298"></span><span class="lineno"> 298</span> ~ImageColors()
override;

</div>

<div class="line">

<span id="l00299"></span><span class="lineno"> 299</span>

</div>

<div class="line">

<span id="l00300"></span><span class="lineno"> 300</span>
<span class="keywordtype">void</span> setSource(const QVariant
&<a href="classImageColors.html#a346c26103088e25aea2e3883499ef030"
class="code hl_property">source</a>);

</div>

<div class="line">

<span id="l00301"></span><span class="lineno"> 301</span> QVariant
<a href="classImageColors.html#a346c26103088e25aea2e3883499ef030"
class="code hl_property">source</a>() const;

</div>

<div class="line">

<span id="l00302"></span><span class="lineno"> 302</span>

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> 303</span>
<span class="keywordtype">void</span> setSourceImage(const QImage
&image);

</div>

<div class="line">

<span id="l00304"></span><span class="lineno"> 304</span> QImage
sourceImage() const;

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span>

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span>
<span class="keywordtype">void</span> setSourceItem(QQuickItem
\*<a href="classImageColors.html#a346c26103088e25aea2e3883499ef030"
class="code hl_property">source</a>);

</div>

<div class="line">

<span id="l00307"></span><span class="lineno"> 307</span> QQuickItem
\*sourceItem() const;

</div>

<div class="line">

<span id="l00308"></span><span class="lineno">
308</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00309"></span><span class="lineno">
309</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00310"></span><span class="lineno">
310</span><span class="comment"> \* \qmlmethod void
ImageColors::update()</span>

</div>

<div class="line">

<span id="l00311"></span><span class="lineno">
311</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00312"></span><span class="lineno">
312</span><span class="comment"> \* Updates the colors</span>

</div>

<div class="line">

<span id="l00313"></span><span class="lineno">
313</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00314"></span><span class="lineno"> 314</span> Q_INVOKABLE
<span class="keywordtype">void</span>
<a href="classImageColors.html#a807c3d0896aa61857214be0e738ce47c"
class="code hl_function">update</a>();

</div>

<div class="line">

<span id="l00315"></span><span class="lineno"> 315</span>

</div>

<div class="line">

<span id="l00316"></span><span class="lineno"> 316</span>
QList\<<a href="structPaletteSwatch.html"
class="code hl_struct">PaletteSwatch</a>\>
<a href="classImageColors.html#ab7b14ae4e16b2e5fcab76855e2d81c67"
class="code hl_property">palette</a>() const;

</div>

<div class="line">

<span id="l00317"></span><span class="lineno"> 317</span>
<a href="classColorUtils.html" class="code hl_class">ColorUtils</a>::Brightness
<a href="classImageColors.html#ad135da55a2acca96d469ce7d9b1b8b12"
class="code hl_property">paletteBrightness</a>() const;

</div>

<div class="line">

<span id="l00318"></span><span class="lineno"> 318</span> QColor
<a href="classImageColors.html#ae70270509d834ca976bddbd4e2e72502"
class="code hl_property">average</a>() const;

</div>

<div class="line">

<span id="l00319"></span><span class="lineno"> 319</span> QColor
<a href="classImageColors.html#a767762496f316c7907887eb53081257d"
class="code hl_property">dominant</a>() const;

</div>

<div class="line">

<span id="l00320"></span><span class="lineno"> 320</span> QColor
<a href="classImageColors.html#acef6e68a875fa5bd2e9fee99289465b1"
class="code hl_property">dominantContrast</a>() const;

</div>

<div class="line">

<span id="l00321"></span><span class="lineno"> 321</span> QColor
<a href="classImageColors.html#af54fd42ae72e78ffc7de9d91e346048c"
class="code hl_property">highlight</a>() const;

</div>

<div class="line">

<span id="l00322"></span><span class="lineno"> 322</span> QColor
<a href="classImageColors.html#a37eb4b812c516aa86c2e95142462d859"
class="code hl_property">foreground</a>() const;

</div>

<div class="line">

<span id="l00323"></span><span class="lineno"> 323</span> QColor
<a href="classImageColors.html#aeb49c0b4a2083ce970f2ffaa06513bc9"
class="code hl_property">background</a>() const;

</div>

<div class="line">

<span id="l00324"></span><span class="lineno"> 324</span> QColor
<a href="classImageColors.html#a7302268b0951c97b61c8eac24fe479e6"
class="code hl_property">closestToWhite</a>() const;

</div>

<div class="line">

<span id="l00325"></span><span class="lineno"> 325</span> QColor
<a href="classImageColors.html#a9f34a7aafd75a97a3f5310ed47f36ce0"
class="code hl_property">closestToBlack</a>() const;

</div>

<div class="line">

<span id="l00326"></span><span class="lineno"> 326</span>

</div>

<div class="line">

<span id="l00327"></span><span class="lineno"> 327</span>Q_SIGNALS:

</div>

<div class="line">

<span id="l00328"></span><span class="lineno"> 328</span>
<span class="keywordtype">void</span> sourceChanged();

</div>

<div class="line">

<span id="l00329"></span><span class="lineno"> 329</span>
<span class="keywordtype">void</span> paletteChanged();

</div>

<div class="line">

<span id="l00330"></span><span class="lineno"> 330</span>
<span class="keywordtype">void</span> fallbackPaletteChanged();

</div>

<div class="line">

<span id="l00331"></span><span class="lineno"> 331</span>
<span class="keywordtype">void</span>
fallbackPaletteBrightnessChanged();

</div>

<div class="line">

<span id="l00332"></span><span class="lineno"> 332</span>
<span class="keywordtype">void</span> fallbackAverageChanged();

</div>

<div class="line">

<span id="l00333"></span><span class="lineno"> 333</span>
<span class="keywordtype">void</span> fallbackDominantChanged();

</div>

<div class="line">

<span id="l00334"></span><span class="lineno"> 334</span>
<span class="keywordtype">void</span>
fallbackDominantContrastingChanged();

</div>

<div class="line">

<span id="l00335"></span><span class="lineno"> 335</span>
<span class="keywordtype">void</span> fallbackHighlightChanged();

</div>

<div class="line">

<span id="l00336"></span><span class="lineno"> 336</span>
<span class="keywordtype">void</span> fallbackForegroundChanged();

</div>

<div class="line">

<span id="l00337"></span><span class="lineno"> 337</span>
<span class="keywordtype">void</span> fallbackBackgroundChanged();

</div>

<div class="line">

<span id="l00338"></span><span class="lineno"> 338</span>

</div>

<div class="line">

<span id="l00339"></span><span class="lineno"> 339</span>private:

</div>

<div class="line">

<span id="l00340"></span><span class="lineno"> 340</span> static inline
<span class="keywordtype">void</span> positionColor(QRgb rgb,
QList\<ImageData::colorStat\> &clusters);

</div>

<div class="line">

<span id="l00341"></span><span class="lineno"> 341</span> static
<span class="keywordtype">void</span> positionColorMP(const
decltype(ImageData::m_samples) &samples, decltype(ImageData::m_clusters)
&clusters, <span class="keywordtype">int</span> numCore = 0);

</div>

<div class="line">

<span id="l00342"></span><span class="lineno"> 342</span> static
ImageData generatePalette(const QImage &sourceImage);

</div>

<div class="line">

<span id="l00343"></span><span class="lineno"> 343</span>

</div>

<div class="line">

<span id="l00344"></span><span class="lineno"> 344</span> static
<span class="keywordtype">double</span> getClusterScore(const
ImageData::colorStat &stat);

</div>

<div class="line">

<span id="l00345"></span><span class="lineno"> 345</span>
<span class="keywordtype">void</span> postProcess(ImageData &imageData)
const;

</div>

<div class="line">

<span id="l00346"></span><span class="lineno"> 346</span>

</div>

<div class="line">

<span id="l00347"></span><span class="lineno"> 347</span>
<span class="comment">// Arbitrary number that seems to work well</span>

</div>

<div class="line">

<span id="l00348"></span><span class="lineno"> 348</span> static const
<span class="keywordtype">int</span> s_minimumSquareDistance = 32000;

</div>

<div class="line">

<span id="l00349"></span><span class="lineno"> 349</span>
QPointer\<QQuickWindow\> m_window;

</div>

<div class="line">

<span id="l00350"></span><span class="lineno"> 350</span> QVariant
m_source;

</div>

<div class="line">

<span id="l00351"></span><span class="lineno"> 351</span>
QPointer\<QQuickItem\> m_sourceItem;

</div>

<div class="line">

<span id="l00352"></span><span class="lineno"> 352</span>
QSharedPointer\<QQuickItemGrabResult\> m_grabResult;

</div>

<div class="line">

<span id="l00353"></span><span class="lineno"> 353</span> QImage
m_sourceImage;

</div>

<div class="line">

<span id="l00354"></span><span class="lineno"> 354</span>
QFutureWatcher\<QImage\> \*m_futureSourceImageData =
<span class="keywordtype">nullptr</span>;

</div>

<div class="line">

<span id="l00355"></span><span class="lineno"> 355</span>

</div>

<div class="line">

<span id="l00356"></span><span class="lineno"> 356</span>
QFutureWatcher\<ImageData\> \*m_futureImageData =
<span class="keywordtype">nullptr</span>;

</div>

<div class="line">

<span id="l00357"></span><span class="lineno"> 357</span> ImageData
m_imageData;

</div>

<div class="line">

<span id="l00358"></span><span class="lineno"> 358</span>

</div>

<div class="line">

<span id="l00359"></span><span class="lineno"> 359</span>
QList\<<a href="structPaletteSwatch.html"
class="code hl_struct">PaletteSwatch</a>\> m_fallbackPalette;

</div>

<div class="line">

<span id="l00360"></span><span class="lineno"> 360</span>
<a href="classColorUtils.html" class="code hl_class">ColorUtils</a>::Brightness
m_fallbackPaletteBrightness;

</div>

<div class="line">

<span id="l00361"></span><span class="lineno"> 361</span> QColor
m_fallbackAverage;

</div>

<div class="line">

<span id="l00362"></span><span class="lineno"> 362</span> QColor
m_fallbackDominant;

</div>

<div class="line">

<span id="l00363"></span><span class="lineno"> 363</span> QColor
m_fallbackDominantContrasting;

</div>

<div class="line">

<span id="l00364"></span><span class="lineno"> 364</span> QColor
m_fallbackHighlight;

</div>

<div class="line">

<span id="l00365"></span><span class="lineno"> 365</span> QColor
m_fallbackForeground;

</div>

<div class="line">

<span id="l00366"></span><span class="lineno"> 366</span> QColor
m_fallbackBackground;

</div>

<div class="line">

<span id="l00367"></span><span class="lineno"> 367</span>};

</div>

</div>

<div id="aclassColorUtils_html" class="ttc">

<div class="ttname">

[ColorUtils](classColorUtils.html)

</div>

<div class="ttdoc">

Utilities for processing items to obtain colors and information useful
for UIs that need to adjust to...

</div>

<div class="ttdef">

**Definition** [colorutils.h:24](colorutils_8h_source.html#l00023)

</div>

</div>

<div id="aclassImageColors_html_a142fd1fe2be4692acc620ee4c272db7a"
class="ttc">

<div class="ttname">

[ImageColors::fallbackDominant](classImageColors.html#a142fd1fe2be4692acc620ee4c272db7a)

</div>

<div class="ttdeci">

QColor fallbackDominant

</div>

<div class="ttdef">

**Definition** [imagecolors.h:262](#l00262)

</div>

</div>

<div id="aclassImageColors_html_a170ffd53663310a4be88b8c26beb5471"
class="ttc">

<div class="ttname">

[ImageColors::fallbackPaletteBrightness](classImageColors.html#a170ffd53663310a4be88b8c26beb5471)

</div>

<div class="ttdeci">

ColorUtils::Brightness fallbackPaletteBrightness

</div>

<div class="ttdef">

**Definition** [imagecolors.h:246](#l00246)

</div>

</div>

<div id="aclassImageColors_html_a346c26103088e25aea2e3883499ef030"
class="ttc">

<div class="ttname">

[ImageColors::source](classImageColors.html#a346c26103088e25aea2e3883499ef030)

</div>

<div class="ttdeci">

QML_ELEMENTQVariant source

</div>

<div class="ttdef">

**Definition** [imagecolors.h:120](#l00120)

</div>

</div>

<div id="aclassImageColors_html_a37eb4b812c516aa86c2e95142462d859"
class="ttc">

<div class="ttname">

[ImageColors::foreground](classImageColors.html#a37eb4b812c516aa86c2e95142462d859)

</div>

<div class="ttdeci">

QColor foreground

</div>

<div class="ttdef">

**Definition** [imagecolors.h:203](#l00203)

</div>

</div>

<div id="aclassImageColors_html_a7302268b0951c97b61c8eac24fe479e6"
class="ttc">

<div class="ttname">

[ImageColors::closestToWhite](classImageColors.html#a7302268b0951c97b61c8eac24fe479e6)

</div>

<div class="ttdeci">

QColor closestToWhite

</div>

<div class="ttdef">

**Definition** [imagecolors.h:223](#l00223)

</div>

</div>

<div id="aclassImageColors_html_a767762496f316c7907887eb53081257d"
class="ttc">

<div class="ttname">

[ImageColors::dominant](classImageColors.html#a767762496f316c7907887eb53081257d)

</div>

<div class="ttdeci">

QColor dominant

</div>

<div class="ttdef">

**Definition** [imagecolors.h:171](#l00171)

</div>

</div>

<div id="aclassImageColors_html_a807c3d0896aa61857214be0e738ce47c"
class="ttc">

<div class="ttname">

[ImageColors::update](classImageColors.html#a807c3d0896aa61857214be0e738ce47c)

</div>

<div class="ttdeci">

Q_INVOKABLE void update()

</div>

<div class="ttdef">

**Definition**
[imagecolors.cpp:192](imagecolors_8cpp_source.html#l00192)

</div>

</div>

<div id="aclassImageColors_html_a87dc17d00cd2ed1a4eb2be835f6fc1e8"
class="ttc">

<div class="ttname">

[ImageColors::fallbackAverage](classImageColors.html#a87dc17d00cd2ed1a4eb2be835f6fc1e8)

</div>

<div class="ttdeci">

QColor fallbackAverage

</div>

<div class="ttdef">

**Definition** [imagecolors.h:254](#l00254)

</div>

</div>

<div id="aclassImageColors_html_a9f34a7aafd75a97a3f5310ed47f36ce0"
class="ttc">

<div class="ttname">

[ImageColors::closestToBlack](classImageColors.html#a9f34a7aafd75a97a3f5310ed47f36ce0)

</div>

<div class="ttdeci">

QColor closestToBlack

</div>

<div class="ttdef">

**Definition** [imagecolors.h:230](#l00230)

</div>

</div>

<div id="aclassImageColors_html_aa830e689e75955c3e3beb56dea46f5ae"
class="ttc">

<div class="ttname">

[ImageColors::fallbackBackground](classImageColors.html#aa830e689e75955c3e3beb56dea46f5ae)

</div>

<div class="ttdeci">

QColor fallbackBackground

</div>

<div class="ttdef">

**Definition** [imagecolors.h:294](#l00294)

</div>

</div>

<div id="aclassImageColors_html_ab7b14ae4e16b2e5fcab76855e2d81c67"
class="ttc">

<div class="ttname">

[ImageColors::palette](classImageColors.html#ab7b14ae4e16b2e5fcab76855e2d81c67)

</div>

<div class="ttdeci">

QList\< PaletteSwatch \> palette

</div>

<div class="ttdef">

**Definition** [imagecolors.h:140](#l00140)

</div>

</div>

<div id="aclassImageColors_html_abd22ea0f9a85210ef3d2c26c3fba89da"
class="ttc">

<div class="ttname">

[ImageColors::fallbackForeground](classImageColors.html#abd22ea0f9a85210ef3d2c26c3fba89da)

</div>

<div class="ttdeci">

QColor fallbackForeground

</div>

<div class="ttdef">

**Definition** [imagecolors.h:286](#l00286)

</div>

</div>

<div id="aclassImageColors_html_acef6e68a875fa5bd2e9fee99289465b1"
class="ttc">

<div class="ttname">

[ImageColors::dominantContrast](classImageColors.html#acef6e68a875fa5bd2e9fee99289465b1)

</div>

<div class="ttdeci">

QColor dominantContrast

</div>

<div class="ttdef">

**Definition** [imagecolors.h:178](#l00178)

</div>

</div>

<div id="aclassImageColors_html_ad135da55a2acca96d469ce7d9b1b8b12"
class="ttc">

<div class="ttname">

[ImageColors::paletteBrightness](classImageColors.html#ad135da55a2acca96d469ce7d9b1b8b12)

</div>

<div class="ttdeci">

ColorUtils::Brightness paletteBrightness

</div>

<div class="ttdef">

**Definition** [imagecolors.h:152](#l00152)

</div>

</div>

<div id="aclassImageColors_html_ae583145c968a21b14826a8249db66da2"
class="ttc">

<div class="ttname">

[ImageColors::fallbackDominantContrasting](classImageColors.html#ae583145c968a21b14826a8249db66da2)

</div>

<div class="ttdeci">

QColor fallbackDominantContrasting

</div>

<div class="ttdef">

**Definition** [imagecolors.h:270](#l00270)

</div>

</div>

<div id="aclassImageColors_html_ae70270509d834ca976bddbd4e2e72502"
class="ttc">

<div class="ttname">

[ImageColors::average](classImageColors.html#ae70270509d834ca976bddbd4e2e72502)

</div>

<div class="ttdeci">

QColor average

</div>

<div class="ttdef">

**Definition** [imagecolors.h:159](#l00159)

</div>

</div>

<div id="aclassImageColors_html_aeb49c0b4a2083ce970f2ffaa06513bc9"
class="ttc">

<div class="ttname">

[ImageColors::background](classImageColors.html#aeb49c0b4a2083ce970f2ffaa06513bc9)

</div>

<div class="ttdeci">

QColor background

</div>

<div class="ttdef">

**Definition** [imagecolors.h:216](#l00216)

</div>

</div>

<div id="aclassImageColors_html_af20805bb23a7882b232f0fd003682725"
class="ttc">

<div class="ttname">

[ImageColors::fallbackPalette](classImageColors.html#af20805bb23a7882b232f0fd003682725)

</div>

<div class="ttdeci">

QList\< PaletteSwatch \> fallbackPalette

</div>

<div class="ttdef">

**Definition** [imagecolors.h:238](#l00238)

</div>

</div>

<div id="aclassImageColors_html_af54fd42ae72e78ffc7de9d91e346048c"
class="ttc">

<div class="ttname">

[ImageColors::highlight](classImageColors.html#af54fd42ae72e78ffc7de9d91e346048c)

</div>

<div class="ttdeci">

QColor highlight

</div>

<div class="ttdef">

**Definition** [imagecolors.h:190](#l00190)

</div>

</div>

<div id="aclassImageColors_html_afe8cde01c1a2c5f3ea5943d35a7720af"
class="ttc">

<div class="ttname">

[ImageColors::fallbackHighlight](classImageColors.html#afe8cde01c1a2c5f3ea5943d35a7720af)

</div>

<div class="ttdeci">

QColor fallbackHighlight

</div>

<div class="ttdef">

**Definition** [imagecolors.h:278](#l00278)

</div>

</div>

<div id="astructPaletteSwatch_html" class="ttc">

<div class="ttname">

[PaletteSwatch](structPaletteSwatch.html)

</div>

<div class="ttdef">

**Definition** [imagecolors.h:25](#l00025)

</div>

</div>

<div id="astructPaletteSwatch_html_a64deb41e5be968d21917e15f098fef29"
class="ttc">

<div class="ttname">

[PaletteSwatch::contrastColor](structPaletteSwatch.html#a64deb41e5be968d21917e15f098fef29)

</div>

<div class="ttdeci">

QColor contrastColor

</div>

<div class="ttdef">

**Definition** [imagecolors.h:48](#l00048)

</div>

</div>

<div id="astructPaletteSwatch_html_ad7d8427779809cdf0a4b9ee73f909054"
class="ttc">

<div class="ttname">

[PaletteSwatch::color](structPaletteSwatch.html#ad7d8427779809cdf0a4b9ee73f909054)

</div>

<div class="ttdeci">

QColor color

</div>

<div class="ttdef">

**Definition** [imagecolors.h:41](#l00041)

</div>

</div>

<div id="astructPaletteSwatch_html_ae04ae2dd607bce6ab5b47c2f1fff411b"
class="ttc">

<div class="ttname">

[PaletteSwatch::ratio](structPaletteSwatch.html#ae04ae2dd607bce6ab5b47c2f1fff411b)

</div>

<div class="ttdeci">

qreal ratio

</div>

<div class="ttdef">

**Definition** [imagecolors.h:34](#l00034)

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
