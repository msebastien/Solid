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

imagecolors.cpp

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
8</span><span class="preprocessor">\#include "imagecolors.h"</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QDebug\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<QFutureWatcher\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include \<QGuiApplication\></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="preprocessor">\#include \<QtConcurrentRun\></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="preprocessor">\#include "loggingcategory.h"</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="preprocessor">\#include \<cmath\></span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="preprocessor">\#include \<vector\></span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="preprocessor">\#include "config-OpenMP.h"</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="preprocessor">\#if HAVE_OpenMP</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="preprocessor">\#include \<omp.h\></span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="preprocessor">\#endif</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="preprocessor">\#include
"platform/platformtheme.h"</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="preprocessor">\#define return_fallback(value)
\\</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="preprocessor"> if (m_imageData.m_samples.size() ==
0) { \\</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="preprocessor"> return value; \\</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="preprocessor"> }</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="preprocessor">\#define
return_fallback_finally(value, finally) \\</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="preprocessor"> if (m_imageData.m_samples.size() ==
0) { \\</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="preprocessor"> return value.isValid() \\</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="preprocessor"> ? value \\</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="preprocessor"> :
static_cast\<Kirigami::Platform::PlatformTheme
\*\>(qmlAttachedPropertiesObject\<Kirigami::Platform::PlatformTheme\>(this,
true))-\>finally(); \\</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="preprocessor"> }</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span>PaletteSwatch::PaletteSwatch()

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>{

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>}

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span>PaletteSwatch::PaletteSwatch(qreal ratio,
<span class="keyword">const</span> QColor &color,
<span class="keyword">const</span> QColor &contrastColor)

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> :
m_ratio(ratio)

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> ,
m_color(color)

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> ,
m_contrastColor(contrastColor)

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>{

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>}

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>qreal
<a href="structPaletteSwatch.html#ae04ae2dd607bce6ab5b47c2f1fff411b"
class="code hl_property">PaletteSwatch::ratio</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
<span class="keywordflow">return</span> m_ratio;

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>}

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="keyword">const</span> QColor
&<a href="structPaletteSwatch.html#ad7d8427779809cdf0a4b9ee73f909054"
class="code hl_property">PaletteSwatch::color</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>
<span class="keywordflow">return</span> m_color;

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>}

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="keyword">const</span> QColor
&<a href="structPaletteSwatch.html#a64deb41e5be968d21917e15f098fef29"
class="code hl_property">PaletteSwatch::contrastColor</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>
<span class="keywordflow">return</span> m_contrastColor;

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>}

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="keywordtype">bool</span>
PaletteSwatch::operator==(<span class="keyword">const</span>
<a href="structPaletteSwatch.html"
class="code hl_struct">PaletteSwatch</a> &other)<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>
<span class="keywordflow">return</span> m_ratio == other.m_ratio
<span class="comment">//</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> && m_color ==
other.m_color <span class="comment">//</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> &&
m_contrastColor == other.m_contrastColor;

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>}

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span>ImageColors::ImageColors(QObject \*parent)

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span> :
QObject(parent)

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>{

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>}

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span>ImageColors::~ImageColors()

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>{

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>}

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="keywordtype">void</span>
ImageColors::setSource(<span class="keyword">const</span> QVariant
&source)

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>{

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>
<span class="keywordflow">if</span> (m_futureSourceImageData) {

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>
m_futureSourceImageData-\>cancel();

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
m_futureSourceImageData-\>deleteLater();

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>
m_futureSourceImageData = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> }

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
<span class="keywordflow">if</span>
(<a href="classImageColors.html#a346c26103088e25aea2e3883499ef030"
class="code hl_property">source</a>.canConvert\<QQuickItem \*\>()) {

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>
setSourceItem(<a href="classImageColors.html#a346c26103088e25aea2e3883499ef030"
class="code hl_property">source</a>.value\<QQuickItem \*\>());

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span>
(<a href="classImageColors.html#a346c26103088e25aea2e3883499ef030"
class="code hl_property">source</a>.canConvert\<QImage\>()) {

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>
setSourceImage(<a href="classImageColors.html#a346c26103088e25aea2e3883499ef030"
class="code hl_property">source</a>.value\<QImage\>());

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span>
(<a href="classImageColors.html#a346c26103088e25aea2e3883499ef030"
class="code hl_property">source</a>.canConvert\<QIcon\>()) {

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>
setSourceImage(<a href="classImageColors.html#a346c26103088e25aea2e3883499ef030"
class="code hl_property">source</a>.value\<QIcon\>().pixmap(128,
128).toImage());

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span>
(<a href="classImageColors.html#a346c26103088e25aea2e3883499ef030"
class="code hl_property">source</a>.canConvert\<QString\>()) {

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>
<span class="keyword">const</span> QString sourceString =
<a href="classImageColors.html#a346c26103088e25aea2e3883499ef030"
class="code hl_property">source</a>.toString();

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>
<span class="keywordflow">if</span> (QIcon::hasThemeIcon(sourceString))
{

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>
setSourceImage(QIcon::fromTheme(sourceString).pixmap(128,
128).toImage());

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>
QFuture\<QImage\> future = QtConcurrent::run(\[sourceString\]() {

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>
<span class="keywordflow">if</span> (<span class="keyword">auto</span>
url = QUrl(sourceString); url.isLocalFile()) {

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>
<span class="keywordflow">return</span> QImage(url.toLocalFile());

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span> }

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
<span class="keywordflow">return</span> QImage(sourceString);

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span> });

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>
m_futureSourceImageData = <span class="keyword">new</span>
QFutureWatcher\<QImage\>(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
connect(m_futureSourceImageData, &QFutureWatcher\<QImage\>::finished,
<span class="keyword">this</span>, \[<span class="keyword">this</span>,
<a href="classImageColors.html#a346c26103088e25aea2e3883499ef030"
class="code hl_property">source</a>\]() {

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
<span class="keyword">const</span> QImage image =
m_futureSourceImageData-\>future().result();

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
m_futureSourceImageData-\>deleteLater();

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>
m_futureSourceImageData = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>
setSourceImage(image);

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span> m_source =
<a href="classImageColors.html#a346c26103088e25aea2e3883499ef030"
class="code hl_property">source</a>;

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span> Q_EMIT
sourceChanged();

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span> });

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>
m_futureSourceImageData-\>setFuture(future);

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span> }

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span> }

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span> m_source =
<a href="classImageColors.html#a346c26103088e25aea2e3883499ef030"
class="code hl_property">source</a>;

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span> Q_EMIT
sourceChanged();

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>}

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>QVariant
<a href="classImageColors.html#a346c26103088e25aea2e3883499ef030"
class="code hl_property">ImageColors::source</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
<span class="keywordflow">return</span> m_source;

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>}

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span><span class="keywordtype">void</span>
ImageColors::setSourceImage(<span class="keyword">const</span> QImage
&image)

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>{

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>
<span class="keywordflow">if</span> (m_window) {

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>
disconnect(m_window.data(), <span class="keyword">nullptr</span>,
<span class="keyword">this</span>,
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span> }

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>
<span class="keywordflow">if</span> (m_sourceItem) {

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>
disconnect(m_sourceItem.data(), <span class="keyword">nullptr</span>,
<span class="keyword">this</span>,
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span> }

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>
<span class="keywordflow">if</span> (m_grabResult) {

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>
disconnect(m_grabResult.data(), <span class="keyword">nullptr</span>,
<span class="keyword">this</span>,
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>
m_grabResult.clear();

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span> }

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>
m_sourceItem.clear();

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span> m_sourceImage
= image;

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>
<a href="classImageColors.html#a807c3d0896aa61857214be0e738ce47c"
class="code hl_function">update</a>();

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>}

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>QImage
ImageColors::sourceImage()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno">
151</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>
<span class="keywordflow">return</span> m_sourceImage;

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>}

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno">
155</span><span class="keywordtype">void</span>
ImageColors::setSourceItem(QQuickItem \*source)

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>{

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>
<span class="keywordflow">if</span> (m_sourceItem ==
<a href="classImageColors.html#a346c26103088e25aea2e3883499ef030"
class="code hl_property">source</a>) {

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span> }

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>
<span class="keywordflow">if</span> (m_window) {

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span>
disconnect(m_window.data(), <span class="keyword">nullptr</span>,
<span class="keyword">this</span>,
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span> }

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span>
<span class="keywordflow">if</span> (m_sourceItem) {

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span>
disconnect(m_sourceItem, <span class="keyword">nullptr</span>,
<span class="keyword">this</span>,
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span> }

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span> m_sourceItem =
<a href="classImageColors.html#a346c26103088e25aea2e3883499ef030"
class="code hl_property">source</a>;

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>
<a href="classImageColors.html#a807c3d0896aa61857214be0e738ce47c"
class="code hl_function">update</a>();

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>
<span class="keywordflow">if</span> (m_sourceItem) {

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>
<span class="keyword">auto</span> syncWindow =
\[<span class="keyword">this</span>\]() {

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span>
<span class="keywordflow">if</span> (m_window) {

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>
disconnect(m_window.data(), <span class="keyword">nullptr</span>,
<span class="keyword">this</span>,
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span> }

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span> m_window =
m_sourceItem-\>window();

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span>
<span class="keywordflow">if</span> (m_window) {

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span>
connect(m_window, &QWindow::visibleChanged,
<span class="keyword">this</span>,
&<a href="classImageColors.html#a807c3d0896aa61857214be0e738ce47c"
class="code hl_function">ImageColors::update</a>);

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span> }

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span>
<a href="classImageColors.html#a807c3d0896aa61857214be0e738ce47c"
class="code hl_function">update</a>();

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span> };

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>
connect(m_sourceItem, &QQuickItem::windowChanged,
<span class="keyword">this</span>, syncWindow);

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span> syncWindow();

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span> }

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span>}

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span>QQuickItem
\*ImageColors::sourceItem()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00188"></span><span class="lineno">
188</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span>
<span class="keywordflow">return</span> m_sourceItem;

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span>}

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span>

</div>

<div id="foldopen00192" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00192"></span><span class="lineno">
<a href="classImageColors.html#a807c3d0896aa61857214be0e738ce47c"
class="line">192</a></span><span class="keywordtype">void</span>
<a href="classImageColors.html#a807c3d0896aa61857214be0e738ce47c"
class="code hl_function">ImageColors::update</a>()

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span>{

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>
<span class="keywordflow">if</span> (m_futureImageData) {

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span>
m_futureImageData-\>disconnect(<span class="keyword">this</span>,
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span>
m_futureImageData-\>cancel();

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span>
m_futureImageData-\>deleteLater();

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span>
m_futureImageData = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span> }

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span>
<span class="keyword">auto</span> runUpdate =
\[<span class="keyword">this</span>\]() {

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>
<span class="keyword">auto</span> sourceImage{m_sourceImage};

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span>
QFuture\<ImageData\> future = QtConcurrent::run(\[sourceImage =
std::move(sourceImage)\]() {

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span>
<span class="keywordflow">return</span> generatePalette(sourceImage);

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span> });

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span>
m_futureImageData = <span class="keyword">new</span>
QFutureWatcher\<ImageData\>(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span>
connect(m_futureImageData, &QFutureWatcher\<ImageData\>::finished,
<span class="keyword">this</span>,
\[<span class="keyword">this</span>\]() {

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span>
<span class="keywordflow">if</span> (!m_futureImageData) {

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span> }

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span> m_imageData =
m_futureImageData-\>future().result();

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span>
postProcess(m_imageData);

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span>
m_futureImageData-\>deleteLater();

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span>
m_futureImageData = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span>

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span> Q_EMIT
paletteChanged();

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span> });

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span>
m_futureImageData-\>setFuture(future);

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span> };

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span>

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>
<span class="keywordflow">if</span> (!m_sourceItem \|\|
!m_sourceItem-\>window() \|\| !m_sourceItem-\>window()-\>isVisible()) {

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span>
<span class="keywordflow">if</span> (!m_sourceImage.isNull()) {

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span> runUpdate();

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span> m_imageData =
{};

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span> Q_EMIT
paletteChanged();

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span> }

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span> }

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span>

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span>
<span class="keywordflow">if</span> (m_grabResult) {

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span>
disconnect(m_grabResult.data(), <span class="keyword">nullptr</span>,
<span class="keyword">this</span>,
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span>
m_grabResult.clear();

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span> }

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span>

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span> m_grabResult =
m_sourceItem-\>grabToImage(QSize(128, 128));

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span>

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span>
<span class="keywordflow">if</span> (m_grabResult) {

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span>
connect(m_grabResult.data(), &QQuickItemGrabResult::ready,
<span class="keyword">this</span>, \[<span class="keyword">this</span>,
runUpdate\]() {

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span> m_sourceImage
= m_grabResult-\>image();

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span> runUpdate();

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span> });

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span>
<span class="comment">// Workaround for QTBUG-144544</span>

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span>
connect(m_grabResult.data(), &QQuickItemGrabResult::ready,
m_grabResult.data(), \[grabResult = m_grabResult\] {},
Qt::SingleShotConnection);

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span> }

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>}

</div>

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span>

</div>

<div class="line">

<span id="l00248"></span><span class="lineno">
248</span><span class="keyword">static</span>
<span class="keyword">inline</span> <span class="keywordtype">int</span>
squareDistance(QRgb color1, QRgb color2)

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span>{

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span>
<span class="comment">//
https://en.wikipedia.org/wiki/Color_difference</span>

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span>
<span class="comment">// Using RGB distance for performance, as
CIEDE2000 is too complicated</span>

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span>
<span class="keywordflow">if</span> (qRed(color1) - qRed(color2) \< 128)
{

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span>
<span class="keywordflow">return</span> 2 \* pow(qRed(color1) -
qRed(color2), 2) <span class="comment">//</span>

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span> + 4 \*
pow(qGreen(color1) - qGreen(color2), 2) <span class="comment">//</span>

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span> + 3 \*
pow(qBlue(color1) - qBlue(color2), 2);

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span>
<span class="keywordflow">return</span> 3 \* pow(qRed(color1) -
qRed(color2), 2) <span class="comment">//</span>

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span> + 4 \*
pow(qGreen(color1) - qGreen(color2), 2) <span class="comment">//</span>

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span> + 2 \*
pow(qBlue(color1) - qBlue(color2), 2);

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span> }

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span>}

</div>

<div class="line">

<span id="l00262"></span><span class="lineno"> 262</span>

</div>

<div class="line">

<span id="l00263"></span><span class="lineno">
263</span><span class="keywordtype">void</span>
ImageColors::positionColor(QRgb rgb, QList\<ImageData::colorStat\>
&clusters)

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span>{

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
&stat : clusters) {

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span>
<span class="keywordflow">if</span> (squareDistance(rgb, stat.centroid)
\< s_minimumSquareDistance) {

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span>
stat.colors.append(rgb);

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span>
<span class="keywordflow">return</span>;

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

<span id="l00272"></span><span class="lineno"> 272</span>
ImageData::colorStat stat;

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span>
stat.colors.append(rgb);

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span> stat.centroid
= rgb;

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span> clusters \<\<
stat;

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span>}

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span>

</div>

<div class="line">

<span id="l00278"></span><span class="lineno">
278</span><span class="keywordtype">void</span>
ImageColors::positionColorMP(<span class="keyword">const</span>
<span class="keyword">decltype</span>(ImageData::m_samples) &samples,
<span class="keyword">decltype</span>(ImageData::m_clusters) &clusters,
<span class="keywordtype">int</span> numCore)

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span>{

</div>

<div class="line">

<span id="l00280"></span><span class="lineno">
280</span><span class="preprocessor">\#if HAVE_OpenMP</span>

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span>
<span class="keywordflow">if</span> (samples.size() \< 65536
<span class="comment">/\* 256^2 \*/</span> \|\| numCore \< 2) {

</div>

<div class="line">

<span id="l00282"></span><span class="lineno">
282</span><span class="preprocessor">\#else</span>

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span>
<span class="keywordflow">if</span> (<span class="keyword">true</span>)
{

</div>

<div class="line">

<span id="l00284"></span><span class="lineno">
284</span><span class="preprocessor">\#endif</span>

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span>
<span class="comment">// Fall back to single thread</span>

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
color : samples) {

</div>

<div class="line">

<span id="l00287"></span><span class="lineno"> 287</span>
positionColor(color, clusters);

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span> }

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> 289</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span> }

</div>

<div class="line">

<span id="l00291"></span><span class="lineno">
291</span><span class="preprocessor">\#if HAVE_OpenMP</span>

</div>

<div class="line">

<span id="l00292"></span><span class="lineno"> 292</span>
<span class="comment">// Split the whole samples into multiple
parts</span>

</div>

<div class="line">

<span id="l00293"></span><span class="lineno"> 293</span>
<span class="keyword">const</span> <span class="keywordtype">int</span>
numSamplesPerThread = samples.size() / numCore;

</div>

<div class="line">

<span id="l00294"></span><span class="lineno"> 294</span>
std::vector\<<span class="keyword">decltype</span>(ImageData::m_clusters)\>
tempClusters(numCore,
<span class="keyword">decltype</span>(ImageData::m_clusters){});

</div>

<div class="line">

<span id="l00295"></span><span class="lineno">
295</span><span class="preprocessor">\#pragma omp parallel for</span>

</div>

<div class="line">

<span id="l00296"></span><span class="lineno"> 296</span>
<span class="keywordflow">for</span>
(<span class="keywordtype">int</span> i = 0; i \< numCore; ++i) {

</div>

<div class="line">

<span id="l00297"></span><span class="lineno"> 297</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
beginIt = std::next(samples.begin(), numSamplesPerThread \* i);

</div>

<div class="line">

<span id="l00298"></span><span class="lineno"> 298</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
endIt = i \< numCore - 1 ? std::next(samples.begin(),
numSamplesPerThread \* (i + 1)) : samples.end();

</div>

<div class="line">

<span id="l00299"></span><span class="lineno"> 299</span>

</div>

<div class="line">

<span id="l00300"></span><span class="lineno"> 300</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
it = beginIt; it != endIt; it = std::next(it)) {

</div>

<div class="line">

<span id="l00301"></span><span class="lineno"> 301</span>
positionColor(\*it, tempClusters\[omp_get_thread_num()\]);

</div>

<div class="line">

<span id="l00302"></span><span class="lineno"> 302</span> }

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> 303</span> }
<span class="comment">// END omp parallel for</span>

</div>

<div class="line">

<span id="l00304"></span><span class="lineno"> 304</span>

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span>
<span class="comment">// Restore clusters</span>

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span>
<span class="comment">// Don't use std::as_const as memory will grow
significantly</span>

</div>

<div class="line">

<span id="l00307"></span><span class="lineno"> 307</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
<span class="keyword">auto</span> &clusterPart : tempClusters) {

</div>

<div class="line">

<span id="l00308"></span><span class="lineno"> 308</span> clusters \<\<
clusterPart;

</div>

<div class="line">

<span id="l00309"></span><span class="lineno"> 309</span> }

</div>

<div class="line">

<span id="l00310"></span><span class="lineno"> 310</span>
<span class="keywordflow">for</span>
(<span class="keywordtype">int</span> i = 0; i \< clusters.size() - 1;
++i) {

</div>

<div class="line">

<span id="l00311"></span><span class="lineno"> 311</span>
<span class="keyword">auto</span> &clusterA = clusters\[i\];

</div>

<div class="line">

<span id="l00312"></span><span class="lineno"> 312</span>
<span class="keywordflow">if</span> (clusterA.colors.empty()) {

</div>

<div class="line">

<span id="l00313"></span><span class="lineno"> 313</span>
<span class="keywordflow">continue</span>; <span class="comment">//
Already merged</span>

</div>

<div class="line">

<span id="l00314"></span><span class="lineno"> 314</span> }

</div>

<div class="line">

<span id="l00315"></span><span class="lineno"> 315</span>
<span class="keywordflow">for</span>
(<span class="keywordtype">int</span> j = i + 1; j \< clusters.size();
++j) {

</div>

<div class="line">

<span id="l00316"></span><span class="lineno"> 316</span>
<span class="keyword">auto</span> &clusterB = clusters\[j\];

</div>

<div class="line">

<span id="l00317"></span><span class="lineno"> 317</span>
<span class="keywordflow">if</span> (clusterB.colors.empty()) {

</div>

<div class="line">

<span id="l00318"></span><span class="lineno"> 318</span>
<span class="keywordflow">continue</span>; <span class="comment">//
Already merged</span>

</div>

<div class="line">

<span id="l00319"></span><span class="lineno"> 319</span> }

</div>

<div class="line">

<span id="l00320"></span><span class="lineno"> 320</span>
<span class="keywordflow">if</span> (squareDistance(clusterA.centroid,
clusterB.centroid) \< s_minimumSquareDistance) {

</div>

<div class="line">

<span id="l00321"></span><span class="lineno"> 321</span>
<span class="comment">// Merge colors in clusterB into clusterA</span>

</div>

<div class="line">

<span id="l00322"></span><span class="lineno"> 322</span>
clusterA.colors.append(clusterB.colors);

</div>

<div class="line">

<span id="l00323"></span><span class="lineno"> 323</span>
clusterB.colors.clear();

</div>

<div class="line">

<span id="l00324"></span><span class="lineno"> 324</span> }

</div>

<div class="line">

<span id="l00325"></span><span class="lineno"> 325</span> }

</div>

<div class="line">

<span id="l00326"></span><span class="lineno"> 326</span> }

</div>

<div class="line">

<span id="l00327"></span><span class="lineno"> 327</span>

</div>

<div class="line">

<span id="l00328"></span><span class="lineno"> 328</span>
<span class="keyword">auto</span> removeIt =
std::remove_if(clusters.begin(), clusters.end(),
\[\](<span class="keyword">const</span> ImageData::colorStat &stat) {

</div>

<div class="line">

<span id="l00329"></span><span class="lineno"> 329</span> return
stat.colors.empty();

</div>

<div class="line">

<span id="l00330"></span><span class="lineno"> 330</span> });

</div>

<div class="line">

<span id="l00331"></span><span class="lineno"> 331</span>
clusters.erase(removeIt, clusters.end());

</div>

<div class="line">

<span id="l00332"></span><span class="lineno">
332</span><span class="preprocessor">\#endif</span>

</div>

<div class="line">

<span id="l00333"></span><span class="lineno"> 333</span>}

</div>

<div class="line">

<span id="l00334"></span><span class="lineno"> 334</span>

</div>

<div class="line">

<span id="l00335"></span><span class="lineno"> 335</span>ImageData
ImageColors::generatePalette(<span class="keyword">const</span> QImage
&sourceImage)

</div>

<div class="line">

<span id="l00336"></span><span class="lineno"> 336</span>{

</div>

<div class="line">

<span id="l00337"></span><span class="lineno"> 337</span> ImageData
imageData;

</div>

<div class="line">

<span id="l00338"></span><span class="lineno"> 338</span>

</div>

<div class="line">

<span id="l00339"></span><span class="lineno"> 339</span>
<span class="keywordflow">if</span> (sourceImage.isNull() \|\|
sourceImage.width() == 0) {

</div>

<div class="line">

<span id="l00340"></span><span class="lineno"> 340</span>
<span class="keywordflow">return</span> imageData;

</div>

<div class="line">

<span id="l00341"></span><span class="lineno"> 341</span> }

</div>

<div class="line">

<span id="l00342"></span><span class="lineno"> 342</span>

</div>

<div class="line">

<span id="l00343"></span><span class="lineno"> 343</span>
imageData.m_clusters.clear();

</div>

<div class="line">

<span id="l00344"></span><span class="lineno"> 344</span>
imageData.m_samples.clear();

</div>

<div class="line">

<span id="l00345"></span><span class="lineno"> 345</span>

</div>

<div class="line">

<span id="l00346"></span><span class="lineno">
346</span><span class="preprocessor">\#if HAVE_OpenMP</span>

</div>

<div class="line">

<span id="l00347"></span><span class="lineno"> 347</span>
<span class="keyword">static</span> <span class="keyword">const</span>
<span class="keywordtype">int</span> numCore = std::min(8,
omp_get_num_procs());

</div>

<div class="line">

<span id="l00348"></span><span class="lineno"> 348</span>
omp_set_num_threads(numCore);

</div>

<div class="line">

<span id="l00349"></span><span class="lineno">
349</span><span class="preprocessor">\#else</span>

</div>

<div class="line">

<span id="l00350"></span><span class="lineno"> 350</span>
<span class="keyword">constexpr</span>
<span class="keywordtype">int</span> numCore = 1;

</div>

<div class="line">

<span id="l00351"></span><span class="lineno">
351</span><span class="preprocessor">\#endif</span>

</div>

<div class="line">

<span id="l00352"></span><span class="lineno"> 352</span>
<span class="keywordtype">int</span> r = 0;

</div>

<div class="line">

<span id="l00353"></span><span class="lineno"> 353</span>
<span class="keywordtype">int</span> g = 0;

</div>

<div class="line">

<span id="l00354"></span><span class="lineno"> 354</span>
<span class="keywordtype">int</span> b = 0;

</div>

<div class="line">

<span id="l00355"></span><span class="lineno"> 355</span>
<span class="keywordtype">int</span> c = 0;

</div>

<div class="line">

<span id="l00356"></span><span class="lineno"> 356</span>

</div>

<div class="line">

<span id="l00357"></span><span class="lineno">
357</span><span class="preprocessor">\#pragma omp parallel for
collapse(2) reduction(+ : r) reduction(+ : g) reduction(+ : b)
reduction(+ : c)</span>

</div>

<div class="line">

<span id="l00358"></span><span class="lineno"> 358</span>
<span class="keywordflow">for</span>
(<span class="keywordtype">int</span> x = 0; x \< sourceImage.width();
++x) {

</div>

<div class="line">

<span id="l00359"></span><span class="lineno"> 359</span>
<span class="keywordflow">for</span>
(<span class="keywordtype">int</span> y = 0; y \< sourceImage.height();
++y) {

</div>

<div class="line">

<span id="l00360"></span><span class="lineno"> 360</span>
<span class="keyword">const</span> QColor sampleColor =
sourceImage.pixelColor(x, y);

</div>

<div class="line">

<span id="l00361"></span><span class="lineno"> 361</span>
<span class="keywordflow">if</span> (sampleColor.alpha() == 0) {

</div>

<div class="line">

<span id="l00362"></span><span class="lineno"> 362</span>
<span class="keywordflow">continue</span>;

</div>

<div class="line">

<span id="l00363"></span><span class="lineno"> 363</span> }

</div>

<div class="line">

<span id="l00364"></span><span class="lineno"> 364</span>
<span class="keywordflow">if</span>
(<a href="classColorUtils.html#a6a583b25fdd30f8f71dbbed7f11305bb"
class="code hl_function">ColorUtils::chroma</a>(sampleColor) \< 20) {

</div>

<div class="line">

<span id="l00365"></span><span class="lineno"> 365</span>
<span class="keywordflow">continue</span>;

</div>

<div class="line">

<span id="l00366"></span><span class="lineno"> 366</span> }

</div>

<div class="line">

<span id="l00367"></span><span class="lineno"> 367</span> QRgb rgb =
sampleColor.rgb();

</div>

<div class="line">

<span id="l00368"></span><span class="lineno"> 368</span> ++c;

</div>

<div class="line">

<span id="l00369"></span><span class="lineno"> 369</span> r +=
qRed(rgb);

</div>

<div class="line">

<span id="l00370"></span><span class="lineno"> 370</span> g +=
qGreen(rgb);

</div>

<div class="line">

<span id="l00371"></span><span class="lineno"> 371</span> b +=
qBlue(rgb);

</div>

<div class="line">

<span id="l00372"></span><span class="lineno">
372</span><span class="preprocessor">\#pragma omp critical</span>

</div>

<div class="line">

<span id="l00373"></span><span class="lineno"> 373</span>
imageData.m_samples \<\< rgb;

</div>

<div class="line">

<span id="l00374"></span><span class="lineno"> 374</span> }

</div>

<div class="line">

<span id="l00375"></span><span class="lineno"> 375</span> }
<span class="comment">// END omp parallel for</span>

</div>

<div class="line">

<span id="l00376"></span><span class="lineno"> 376</span>

</div>

<div class="line">

<span id="l00377"></span><span class="lineno"> 377</span>
<span class="keywordflow">if</span> (imageData.m_samples.isEmpty()) {

</div>

<div class="line">

<span id="l00378"></span><span class="lineno"> 378</span>
<span class="keywordflow">return</span> imageData;

</div>

<div class="line">

<span id="l00379"></span><span class="lineno"> 379</span> }

</div>

<div class="line">

<span id="l00380"></span><span class="lineno"> 380</span>

</div>

<div class="line">

<span id="l00381"></span><span class="lineno"> 381</span>
positionColorMP(imageData.m_samples, imageData.m_clusters, numCore);

</div>

<div class="line">

<span id="l00382"></span><span class="lineno"> 382</span>

</div>

<div class="line">

<span id="l00383"></span><span class="lineno"> 383</span>
imageData.m_average = QColor(r / c, g / c, b / c, 255);

</div>

<div class="line">

<span id="l00384"></span><span class="lineno"> 384</span>

</div>

<div class="line">

<span id="l00385"></span><span class="lineno"> 385</span>
<span class="keywordflow">for</span>
(<span class="keywordtype">int</span> iteration = 0; iteration \< 5;
++iteration) {

</div>

<div class="line">

<span id="l00386"></span><span class="lineno">
386</span><span class="preprocessor">\#pragma omp parallel for
private(r, g, b, c)</span>

</div>

<div class="line">

<span id="l00387"></span><span class="lineno"> 387</span>
<span class="keywordflow">for</span>
(<span class="keywordtype">int</span> i = 0; i \<
imageData.m_clusters.size(); ++i) {

</div>

<div class="line">

<span id="l00388"></span><span class="lineno"> 388</span>
<span class="keyword">auto</span> &stat = imageData.m_clusters\[i\];

</div>

<div class="line">

<span id="l00389"></span><span class="lineno"> 389</span> r = 0;

</div>

<div class="line">

<span id="l00390"></span><span class="lineno"> 390</span> g = 0;

</div>

<div class="line">

<span id="l00391"></span><span class="lineno"> 391</span> b = 0;

</div>

<div class="line">

<span id="l00392"></span><span class="lineno"> 392</span> c = 0;

</div>

<div class="line">

<span id="l00393"></span><span class="lineno"> 393</span>

</div>

<div class="line">

<span id="l00394"></span><span class="lineno"> 394</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
color : std::as_const(stat.colors)) {

</div>

<div class="line">

<span id="l00395"></span><span class="lineno"> 395</span> c++;

</div>

<div class="line">

<span id="l00396"></span><span class="lineno"> 396</span> r +=
qRed(color);

</div>

<div class="line">

<span id="l00397"></span><span class="lineno"> 397</span> g +=
qGreen(color);

</div>

<div class="line">

<span id="l00398"></span><span class="lineno"> 398</span> b +=
qBlue(color);

</div>

<div class="line">

<span id="l00399"></span><span class="lineno"> 399</span> }

</div>

<div class="line">

<span id="l00400"></span><span class="lineno"> 400</span> r = r / c;

</div>

<div class="line">

<span id="l00401"></span><span class="lineno"> 401</span> g = g / c;

</div>

<div class="line">

<span id="l00402"></span><span class="lineno"> 402</span> b = b / c;

</div>

<div class="line">

<span id="l00403"></span><span class="lineno"> 403</span> stat.centroid
= qRgb(r, g, b);

</div>

<div class="line">

<span id="l00404"></span><span class="lineno"> 404</span> stat.ratio =
std::clamp(qreal(stat.colors.count()) /
qreal(imageData.m_samples.count()), 0.0, 1.0);

</div>

<div class="line">

<span id="l00405"></span><span class="lineno"> 405</span> stat.colors =
QList\<QRgb\>({stat.centroid});

</div>

<div class="line">

<span id="l00406"></span><span class="lineno"> 406</span> }
<span class="comment">// END omp parallel for</span>

</div>

<div class="line">

<span id="l00407"></span><span class="lineno"> 407</span>

</div>

<div class="line">

<span id="l00408"></span><span class="lineno"> 408</span>
positionColorMP(imageData.m_samples, imageData.m_clusters, numCore);

</div>

<div class="line">

<span id="l00409"></span><span class="lineno"> 409</span> }

</div>

<div class="line">

<span id="l00410"></span><span class="lineno"> 410</span>

</div>

<div class="line">

<span id="l00411"></span><span class="lineno"> 411</span>
std::sort(imageData.m_clusters.begin(), imageData.m_clusters.end(),
\[\](<span class="keyword">const</span> ImageData::colorStat &a,
<span class="keyword">const</span> ImageData::colorStat &b) {

</div>

<div class="line">

<span id="l00412"></span><span class="lineno"> 412</span> return
getClusterScore(a) \> getClusterScore(b);

</div>

<div class="line">

<span id="l00413"></span><span class="lineno"> 413</span> });

</div>

<div class="line">

<span id="l00414"></span><span class="lineno"> 414</span>

</div>

<div class="line">

<span id="l00415"></span><span class="lineno"> 415</span>
<span class="comment">// compress blocks that became too similar</span>

</div>

<div class="line">

<span id="l00416"></span><span class="lineno"> 416</span>
<span class="keyword">auto</span> sourceIt = imageData.m_clusters.end();

</div>

<div class="line">

<span id="l00417"></span><span class="lineno"> 417</span>
<span class="comment">// Use index instead of iterator, because
QList::erase may invalidate iterator.</span>

</div>

<div class="line">

<span id="l00418"></span><span class="lineno"> 418</span>
std::vector\<int\> itemsToDelete;

</div>

<div class="line">

<span id="l00419"></span><span class="lineno"> 419</span>
<span class="keywordflow">while</span> (sourceIt !=
imageData.m_clusters.begin()) {

</div>

<div class="line">

<span id="l00420"></span><span class="lineno"> 420</span> sourceIt--;

</div>

<div class="line">

<span id="l00421"></span><span class="lineno"> 421</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
destIt = imageData.m_clusters.begin(); destIt !=
imageData.m_clusters.end() && destIt != sourceIt; destIt++) {

</div>

<div class="line">

<span id="l00422"></span><span class="lineno"> 422</span>
<span class="keywordflow">if</span>
(squareDistance((\*sourceIt).centroid, (\*destIt).centroid) \<
s_minimumSquareDistance) {

</div>

<div class="line">

<span id="l00423"></span><span class="lineno"> 423</span>
<span class="keyword">const</span> qreal ratio = (\*sourceIt).ratio /
(\*destIt).ratio;

</div>

<div class="line">

<span id="l00424"></span><span class="lineno"> 424</span>
<span class="keyword">const</span> <span class="keywordtype">int</span>
r = ratio \* qreal(qRed((\*sourceIt).centroid)) + (1 - ratio) \*
qreal(qRed((\*destIt).centroid));

</div>

<div class="line">

<span id="l00425"></span><span class="lineno"> 425</span>
<span class="keyword">const</span> <span class="keywordtype">int</span>
g = ratio \* qreal(qGreen((\*sourceIt).centroid)) + (1 - ratio) \*
qreal(qGreen((\*destIt).centroid));

</div>

<div class="line">

<span id="l00426"></span><span class="lineno"> 426</span>
<span class="keyword">const</span> <span class="keywordtype">int</span>
b = ratio \* qreal(qBlue((\*sourceIt).centroid)) + (1 - ratio) \*
qreal(qBlue((\*destIt).centroid));

</div>

<div class="line">

<span id="l00427"></span><span class="lineno"> 427</span>
(\*destIt).ratio += (\*sourceIt).ratio;

</div>

<div class="line">

<span id="l00428"></span><span class="lineno"> 428</span>
(\*destIt).centroid = qRgb(r, g, b);

</div>

<div class="line">

<span id="l00429"></span><span class="lineno"> 429</span>
itemsToDelete.push_back(std::distance(imageData.m_clusters.begin(),
sourceIt));

</div>

<div class="line">

<span id="l00430"></span><span class="lineno"> 430</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00431"></span><span class="lineno"> 431</span> }

</div>

<div class="line">

<span id="l00432"></span><span class="lineno"> 432</span> }

</div>

<div class="line">

<span id="l00433"></span><span class="lineno"> 433</span> }

</div>

<div class="line">

<span id="l00434"></span><span class="lineno"> 434</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
i : std::as_const(itemsToDelete)) {

</div>

<div class="line">

<span id="l00435"></span><span class="lineno"> 435</span>
imageData.m_clusters.removeAt(i);

</div>

<div class="line">

<span id="l00436"></span><span class="lineno"> 436</span> }

</div>

<div class="line">

<span id="l00437"></span><span class="lineno"> 437</span>

</div>

<div class="line">

<span id="l00438"></span><span class="lineno"> 438</span>
imageData.m_highlight = QColor();

</div>

<div class="line">

<span id="l00439"></span><span class="lineno"> 439</span>
imageData.m_dominant = QColor(imageData.m_clusters.first().centroid);

</div>

<div class="line">

<span id="l00440"></span><span class="lineno"> 440</span>
imageData.m_closestToBlack = Qt::white;

</div>

<div class="line">

<span id="l00441"></span><span class="lineno"> 441</span>
imageData.m_closestToWhite = Qt::black;

</div>

<div class="line">

<span id="l00442"></span><span class="lineno"> 442</span>

</div>

<div class="line">

<span id="l00443"></span><span class="lineno"> 443</span>
imageData.m_palette.clear();

</div>

<div class="line">

<span id="l00444"></span><span class="lineno"> 444</span>

</div>

<div class="line">

<span id="l00445"></span><span class="lineno"> 445</span>
<span class="keywordtype">bool</span> first =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00446"></span><span class="lineno"> 446</span>

</div>

<div class="line">

<span id="l00447"></span><span class="lineno">
447</span><span class="preprocessor">\#pragma omp parallel for
ordered</span>

</div>

<div class="line">

<span id="l00448"></span><span class="lineno"> 448</span>
<span class="keywordflow">for</span>
(<span class="keywordtype">int</span> i = 0; i \<
imageData.m_clusters.size(); ++i) {

</div>

<div class="line">

<span id="l00449"></span><span class="lineno"> 449</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
&stat = imageData.m_clusters\[i\];

</div>

<div class="line">

<span id="l00450"></span><span class="lineno"> 450</span>
<span class="keyword">const</span> QColor color(stat.centroid);

</div>

<div class="line">

<span id="l00451"></span><span class="lineno"> 451</span>

</div>

<div class="line">

<span id="l00452"></span><span class="lineno"> 452</span> QColor
contrast = QColor(255 - color.red(), 255 - color.green(), 255 -
color.blue());

</div>

<div class="line">

<span id="l00453"></span><span class="lineno"> 453</span>
contrast.setHsl(contrast.hslHue(), <span class="comment">//</span>

</div>

<div class="line">

<span id="l00454"></span><span class="lineno"> 454</span>
contrast.hslSaturation(), <span class="comment">//</span>

</div>

<div class="line">

<span id="l00455"></span><span class="lineno"> 455</span> 128 + (128 -
contrast.lightness()));

</div>

<div class="line">

<span id="l00456"></span><span class="lineno"> 456</span> QColor
tempContrast;

</div>

<div class="line">

<span id="l00457"></span><span class="lineno"> 457</span>
<span class="keywordtype">int</span> minimumDistance = 4681800;
<span class="comment">// max distance: 4\*3\*2\*3\*255\*255</span>

</div>

<div class="line">

<span id="l00458"></span><span class="lineno"> 458</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
<span class="keyword">auto</span> &stat :
std::as_const(imageData.m_clusters)) {

</div>

<div class="line">

<span id="l00459"></span><span class="lineno"> 459</span>
<span class="keyword">const</span> <span class="keywordtype">int</span>
distance = squareDistance(contrast.rgb(), stat.centroid);

</div>

<div class="line">

<span id="l00460"></span><span class="lineno"> 460</span>

</div>

<div class="line">

<span id="l00461"></span><span class="lineno"> 461</span>
<span class="keywordflow">if</span> (distance \< minimumDistance) {

</div>

<div class="line">

<span id="l00462"></span><span class="lineno"> 462</span> tempContrast =
QColor(stat.centroid);

</div>

<div class="line">

<span id="l00463"></span><span class="lineno"> 463</span>
minimumDistance = distance;

</div>

<div class="line">

<span id="l00464"></span><span class="lineno"> 464</span> }

</div>

<div class="line">

<span id="l00465"></span><span class="lineno"> 465</span> }

</div>

<div class="line">

<span id="l00466"></span><span class="lineno"> 466</span>

</div>

<div class="line">

<span id="l00467"></span><span class="lineno"> 467</span>
<span class="keywordflow">if</span> (imageData.m_clusters.size() \<= 3)
{

</div>

<div class="line">

<span id="l00468"></span><span class="lineno"> 468</span>
<span class="keywordflow">if</span> (qGray(imageData.m_dominant.rgb())
\< 120) {

</div>

<div class="line">

<span id="l00469"></span><span class="lineno"> 469</span> contrast =
QColor(230, 230, 230);

</div>

<div class="line">

<span id="l00470"></span><span class="lineno"> 470</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00471"></span><span class="lineno"> 471</span> contrast =
QColor(20, 20, 20);

</div>

<div class="line">

<span id="l00472"></span><span class="lineno"> 472</span> }

</div>

<div class="line">

<span id="l00473"></span><span class="lineno"> 473</span>
<span class="comment">// TODO: replace m_clusters.size() \> 3 with
entropy calculation</span>

</div>

<div class="line">

<span id="l00474"></span><span class="lineno"> 474</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (squareDistance(contrast.rgb(),
tempContrast.rgb()) \< s_minimumSquareDistance \* 1.5) {

</div>

<div class="line">

<span id="l00475"></span><span class="lineno"> 475</span> contrast =
tempContrast;

</div>

<div class="line">

<span id="l00476"></span><span class="lineno"> 476</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00477"></span><span class="lineno"> 477</span> contrast =
tempContrast;

</div>

<div class="line">

<span id="l00478"></span><span class="lineno"> 478</span>
contrast.setHsl(contrast.hslHue(),

</div>

<div class="line">

<span id="l00479"></span><span class="lineno"> 479</span>
contrast.hslSaturation(),

</div>

<div class="line">

<span id="l00480"></span><span class="lineno"> 480</span>
contrast.lightness() \> 128 ? qMin(contrast.lightness() + 20, 255) :
qMax(0, contrast.lightness() - 20));

</div>

<div class="line">

<span id="l00481"></span><span class="lineno"> 481</span> }

</div>

<div class="line">

<span id="l00482"></span><span class="lineno"> 482</span>

</div>

<div class="line">

<span id="l00483"></span><span class="lineno">
483</span><span class="preprocessor">\#pragma omp ordered</span>

</div>

<div class="line">

<span id="l00484"></span><span class="lineno"> 484</span> {
<span class="comment">// BEGIN omp ordered</span>

</div>

<div class="line">

<span id="l00485"></span><span class="lineno"> 485</span>
<span class="keywordflow">if</span> (first) {

</div>

<div class="line">

<span id="l00486"></span><span class="lineno"> 486</span>
imageData.m_dominantContrast = contrast;

</div>

<div class="line">

<span id="l00487"></span><span class="lineno"> 487</span>
imageData.m_dominant = color;

</div>

<div class="line">

<span id="l00488"></span><span class="lineno"> 488</span> }

</div>

<div class="line">

<span id="l00489"></span><span class="lineno"> 489</span> first =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00490"></span><span class="lineno"> 490</span>

</div>

<div class="line">

<span id="l00491"></span><span class="lineno"> 491</span>
<span class="keywordflow">if</span> (!imageData.m_highlight.isValid()
\|\| <a href="classColorUtils.html#a6a583b25fdd30f8f71dbbed7f11305bb"
class="code hl_function">ColorUtils::chroma</a>(color) \>
<a href="classColorUtils.html#a6a583b25fdd30f8f71dbbed7f11305bb"
class="code hl_function">ColorUtils::chroma</a>(imageData.m_highlight))
{

</div>

<div class="line">

<span id="l00492"></span><span class="lineno"> 492</span>
imageData.m_highlight = color;

</div>

<div class="line">

<span id="l00493"></span><span class="lineno"> 493</span> }

</div>

<div class="line">

<span id="l00494"></span><span class="lineno"> 494</span>

</div>

<div class="line">

<span id="l00495"></span><span class="lineno"> 495</span>
<span class="keywordflow">if</span> (qGray(color.rgb()) \>
qGray(imageData.m_closestToWhite.rgb())) {

</div>

<div class="line">

<span id="l00496"></span><span class="lineno"> 496</span>
imageData.m_closestToWhite = color;

</div>

<div class="line">

<span id="l00497"></span><span class="lineno"> 497</span> }

</div>

<div class="line">

<span id="l00498"></span><span class="lineno"> 498</span>
<span class="keywordflow">if</span> (qGray(color.rgb()) \<
qGray(imageData.m_closestToBlack.rgb())) {

</div>

<div class="line">

<span id="l00499"></span><span class="lineno"> 499</span>
imageData.m_closestToBlack = color;

</div>

<div class="line">

<span id="l00500"></span><span class="lineno"> 500</span> }

</div>

<div class="line">

<span id="l00501"></span><span class="lineno"> 501</span>
imageData.m_palette \<\< PaletteSwatch(stat.ratio, color, contrast);

</div>

<div class="line">

<span id="l00502"></span><span class="lineno"> 502</span> }
<span class="comment">// END omp ordered</span>

</div>

<div class="line">

<span id="l00503"></span><span class="lineno"> 503</span> }

</div>

<div class="line">

<span id="l00504"></span><span class="lineno"> 504</span>

</div>

<div class="line">

<span id="l00505"></span><span class="lineno"> 505</span>
<span class="keywordflow">return</span> imageData;

</div>

<div class="line">

<span id="l00506"></span><span class="lineno"> 506</span>}

</div>

<div class="line">

<span id="l00507"></span><span class="lineno"> 507</span>

</div>

<div class="line">

<span id="l00508"></span><span class="lineno">
508</span><span class="keywordtype">double</span>
ImageColors::getClusterScore(<span class="keyword">const</span>
ImageData::colorStat &stat)

</div>

<div class="line">

<span id="l00509"></span><span class="lineno"> 509</span>{

</div>

<div class="line">

<span id="l00510"></span><span class="lineno"> 510</span>
<span class="keywordflow">return</span> stat.ratio \*
<a href="classColorUtils.html#a6a583b25fdd30f8f71dbbed7f11305bb"
class="code hl_function">ColorUtils::chroma</a>(QColor(stat.centroid));

</div>

<div class="line">

<span id="l00511"></span><span class="lineno"> 511</span>}

</div>

<div class="line">

<span id="l00512"></span><span class="lineno"> 512</span>

</div>

<div class="line">

<span id="l00513"></span><span class="lineno">
513</span><span class="keywordtype">void</span>
ImageColors::postProcess(ImageData &imageData)<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00514"></span><span class="lineno">
514</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00515"></span><span class="lineno"> 515</span>
<span class="keyword">constexpr</span>
<span class="keywordtype">short</span>
<span class="keywordtype">unsigned</span> WCAG_NON_TEXT_CONTRAST_RATIO =
3;

</div>

<div class="line">

<span id="l00516"></span><span class="lineno"> 516</span>
<span class="keyword">constexpr</span> qreal WCAG_TEXT_CONTRAST_RATIO =
4.5;

</div>

<div class="line">

<span id="l00517"></span><span class="lineno"> 517</span>

</div>

<div class="line">

<span id="l00518"></span><span class="lineno"> 518</span>
<span class="keyword">auto</span> platformTheme =
qmlAttachedPropertiesObject\<Kirigami::Platform::PlatformTheme\>(<span class="keyword">this</span>,
<span class="keyword">false</span>);

</div>

<div class="line">

<span id="l00519"></span><span class="lineno"> 519</span>
<span class="keywordflow">if</span> (!platformTheme) {

</div>

<div class="line">

<span id="l00520"></span><span class="lineno"> 520</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00521"></span><span class="lineno"> 521</span> }

</div>

<div class="line">

<span id="l00522"></span><span class="lineno"> 522</span>

</div>

<div class="line">

<span id="l00523"></span><span class="lineno"> 523</span>
<span class="keyword">const</span> QColor backgroundColor =
<span class="keyword">static_cast\<</span>Kirigami::Platform::PlatformTheme
\*<span class="keyword">\></span>(platformTheme)-\>backgroundColor();

</div>

<div class="line">

<span id="l00524"></span><span class="lineno"> 524</span>
<span class="keyword">const</span> qreal backgroundLum =
ColorUtils::luminance(backgroundColor);

</div>

<div class="line">

<span id="l00525"></span><span class="lineno"> 525</span> qreal
lowerLum, upperLum;

</div>

<div class="line">

<span id="l00526"></span><span class="lineno"> 526</span>
<span class="comment">// 192 is from kcm_colors</span>

</div>

<div class="line">

<span id="l00527"></span><span class="lineno"> 527</span>
<span class="keywordflow">if</span> (qGray(backgroundColor.rgb()) \<
192) {

</div>

<div class="line">

<span id="l00528"></span><span class="lineno"> 528</span>
<span class="comment">// (lowerLum + 0.05) / (backgroundLum + 0.05) \>=
3</span>

</div>

<div class="line">

<span id="l00529"></span><span class="lineno"> 529</span> lowerLum =
WCAG_NON_TEXT_CONTRAST_RATIO \* (backgroundLum + 0.05) - 0.05;

</div>

<div class="line">

<span id="l00530"></span><span class="lineno"> 530</span> upperLum =
0.95;

</div>

<div class="line">

<span id="l00531"></span><span class="lineno"> 531</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00532"></span><span class="lineno"> 532</span>
<span class="comment">// For light themes, still prefer lighter
colors</span>

</div>

<div class="line">

<span id="l00533"></span><span class="lineno"> 533</span>
<span class="comment">// (lowerLum + 0.05) / (textLum + 0.05) \>=
4.5</span>

</div>

<div class="line">

<span id="l00534"></span><span class="lineno"> 534</span>
<span class="keyword">const</span> QColor textColor =

</div>

<div class="line">

<span id="l00535"></span><span class="lineno"> 535</span>
<span class="keyword">static_cast\<</span>Kirigami::Platform::PlatformTheme
\*<span class="keyword">\></span>(qmlAttachedPropertiesObject\<Kirigami::Platform::PlatformTheme\>(<span class="keyword">this</span>,
<span class="keyword">true</span>))-\>textColor();

</div>

<div class="line">

<span id="l00536"></span><span class="lineno"> 536</span>
<span class="keyword">const</span> qreal textLum =
ColorUtils::luminance(textColor);

</div>

<div class="line">

<span id="l00537"></span><span class="lineno"> 537</span> lowerLum =
WCAG_TEXT_CONTRAST_RATIO \* (textLum + 0.05) - 0.05;

</div>

<div class="line">

<span id="l00538"></span><span class="lineno"> 538</span> upperLum =
backgroundLum;

</div>

<div class="line">

<span id="l00539"></span><span class="lineno"> 539</span> }

</div>

<div class="line">

<span id="l00540"></span><span class="lineno"> 540</span>

</div>

<div class="line">

<span id="l00541"></span><span class="lineno"> 541</span>
<span class="keyword">auto</span> adjustSaturation = \[\](QColor &color)
{

</div>

<div class="line">

<span id="l00542"></span><span class="lineno"> 542</span>
<span class="comment">// Adjust saturation to make the color more
vibrant</span>

</div>

<div class="line">

<span id="l00543"></span><span class="lineno"> 543</span>
<span class="keywordflow">if</span> (color.hsvSaturationF() \< 0.5) {

</div>

<div class="line">

<span id="l00544"></span><span class="lineno"> 544</span>
<span class="keyword">const</span> qreal h = color.hsvHueF();

</div>

<div class="line">

<span id="l00545"></span><span class="lineno"> 545</span>
<span class="keyword">const</span> qreal v = color.valueF();

</div>

<div class="line">

<span id="l00546"></span><span class="lineno"> 546</span>
color.setHsvF(h, 0.5, v);

</div>

<div class="line">

<span id="l00547"></span><span class="lineno"> 547</span> }

</div>

<div class="line">

<span id="l00548"></span><span class="lineno"> 548</span> };

</div>

<div class="line">

<span id="l00549"></span><span class="lineno"> 549</span>
adjustSaturation(imageData.m_dominant);

</div>

<div class="line">

<span id="l00550"></span><span class="lineno"> 550</span>
adjustSaturation(imageData.m_highlight);

</div>

<div class="line">

<span id="l00551"></span><span class="lineno"> 551</span>
adjustSaturation(imageData.m_average);

</div>

<div class="line">

<span id="l00552"></span><span class="lineno"> 552</span>

</div>

<div class="line">

<span id="l00553"></span><span class="lineno"> 553</span>
<span class="keyword">auto</span> adjustLightness = \[lowerLum,
upperLum\](QColor &color) {

</div>

<div class="line">

<span id="l00554"></span><span class="lineno"> 554</span>
<span class="keywordtype">short</span>
<span class="keywordtype">unsigned</span> colorOperationCount = 0;

</div>

<div class="line">

<span id="l00555"></span><span class="lineno"> 555</span>
<span class="keyword">const</span> qreal h = color.hslHueF();

</div>

<div class="line">

<span id="l00556"></span><span class="lineno"> 556</span>
<span class="keyword">const</span> qreal s = color.hslSaturationF();

</div>

<div class="line">

<span id="l00557"></span><span class="lineno"> 557</span>
<span class="keyword">const</span> qreal l = color.lightnessF();

</div>

<div class="line">

<span id="l00558"></span><span class="lineno"> 558</span>
<span class="keywordflow">while</span>
(ColorUtils::luminance(color.rgb()) \< lowerLum && colorOperationCount++
\< 10) {

</div>

<div class="line">

<span id="l00559"></span><span class="lineno"> 559</span>
color.setHslF(h, s, std::min(1.0, l + colorOperationCount \* 0.03));

</div>

<div class="line">

<span id="l00560"></span><span class="lineno"> 560</span> }

</div>

<div class="line">

<span id="l00561"></span><span class="lineno"> 561</span>
<span class="keywordflow">while</span>
(ColorUtils::luminance(color.rgb()) \> upperLum && colorOperationCount++
\< 10) {

</div>

<div class="line">

<span id="l00562"></span><span class="lineno"> 562</span>
color.setHslF(h, s, std::max(0.0, l - colorOperationCount \* 0.03));

</div>

<div class="line">

<span id="l00563"></span><span class="lineno"> 563</span> }

</div>

<div class="line">

<span id="l00564"></span><span class="lineno"> 564</span> };

</div>

<div class="line">

<span id="l00565"></span><span class="lineno"> 565</span>
adjustLightness(imageData.m_dominant);

</div>

<div class="line">

<span id="l00566"></span><span class="lineno"> 566</span>
adjustLightness(imageData.m_highlight);

</div>

<div class="line">

<span id="l00567"></span><span class="lineno"> 567</span>
adjustLightness(imageData.m_average);

</div>

<div class="line">

<span id="l00568"></span><span class="lineno"> 568</span>}

</div>

<div class="line">

<span id="l00569"></span><span class="lineno"> 569</span>

</div>

<div class="line">

<span id="l00570"></span><span class="lineno">
570</span>QList\<PaletteSwatch\>
<a href="classImageColors.html#ab7b14ae4e16b2e5fcab76855e2d81c67"
class="code hl_property">ImageColors::palette</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00571"></span><span class="lineno">
571</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00572"></span><span class="lineno"> 572</span>
<span class="keywordflow">if</span> (m_futureImageData) {

</div>

<div class="line">

<span id="l00573"></span><span class="lineno"> 573</span>
qCWarning(KirigamiLog) \<\< m_futureImageData-\>future().isFinished();

</div>

<div class="line">

<span id="l00574"></span><span class="lineno"> 574</span> }

</div>

<div class="line">

<span id="l00575"></span><span class="lineno"> 575</span>
return_fallback(m_fallbackPalette)
<span class="keywordflow">return</span> m_imageData.m_palette;

</div>

<div class="line">

<span id="l00576"></span><span class="lineno"> 576</span>}

</div>

<div class="line">

<span id="l00577"></span><span class="lineno"> 577</span>

</div>

<div class="line">

<span id="l00578"></span><span class="lineno">
578</span>ColorUtils::Brightness
<a href="classImageColors.html#ad135da55a2acca96d469ce7d9b1b8b12"
class="code hl_property">ImageColors::paletteBrightness</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00579"></span><span class="lineno">
579</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00580"></span><span class="lineno"> 580</span>
<span class="comment">/\* clang-format off \*/</span>

</div>

<div class="line">

<span id="l00581"></span><span class="lineno"> 581</span>
return_fallback(m_fallbackPaletteBrightness)

</div>

<div class="line">

<span id="l00582"></span><span class="lineno"> 582</span>

</div>

<div class="line">

<span id="l00583"></span><span class="lineno"> 583</span>
<span class="keywordflow">return</span>
qGray(m_imageData.m_dominant.rgb()) \< 128 ? ColorUtils::Dark :
ColorUtils::Light;

</div>

<div class="line">

<span id="l00584"></span><span class="lineno"> 584</span>
<span class="comment">/\* clang-format on \*/</span>

</div>

<div class="line">

<span id="l00585"></span><span class="lineno"> 585</span>}

</div>

<div class="line">

<span id="l00586"></span><span class="lineno"> 586</span>

</div>

<div class="line">

<span id="l00587"></span><span class="lineno"> 587</span>QColor
<a href="classImageColors.html#ae70270509d834ca976bddbd4e2e72502"
class="code hl_property">ImageColors::average</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00588"></span><span class="lineno">
588</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00589"></span><span class="lineno"> 589</span>
<span class="comment">/\* clang-format off \*/</span>

</div>

<div class="line">

<span id="l00590"></span><span class="lineno"> 590</span>
return_fallback_finally(m_fallbackAverage, linkBackgroundColor)

</div>

<div class="line">

<span id="l00591"></span><span class="lineno"> 591</span>

</div>

<div class="line">

<span id="l00592"></span><span class="lineno"> 592</span>
<span class="keywordflow">return</span> m_imageData.m_average;

</div>

<div class="line">

<span id="l00593"></span><span class="lineno"> 593</span>
<span class="comment">/\* clang-format on \*/</span>

</div>

<div class="line">

<span id="l00594"></span><span class="lineno"> 594</span>}

</div>

<div class="line">

<span id="l00595"></span><span class="lineno"> 595</span>

</div>

<div class="line">

<span id="l00596"></span><span class="lineno"> 596</span>QColor
<a href="classImageColors.html#a767762496f316c7907887eb53081257d"
class="code hl_property">ImageColors::dominant</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00597"></span><span class="lineno">
597</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00598"></span><span class="lineno"> 598</span>
<span class="comment">/\* clang-format off \*/</span>

</div>

<div class="line">

<span id="l00599"></span><span class="lineno"> 599</span>
return_fallback_finally(m_fallbackDominant, linkBackgroundColor)

</div>

<div class="line">

<span id="l00600"></span><span class="lineno"> 600</span>

</div>

<div class="line">

<span id="l00601"></span><span class="lineno"> 601</span>
<span class="keywordflow">return</span> m_imageData.m_dominant;

</div>

<div class="line">

<span id="l00602"></span><span class="lineno"> 602</span>
<span class="comment">/\* clang-format on \*/</span>

</div>

<div class="line">

<span id="l00603"></span><span class="lineno"> 603</span>}

</div>

<div class="line">

<span id="l00604"></span><span class="lineno"> 604</span>

</div>

<div class="line">

<span id="l00605"></span><span class="lineno"> 605</span>QColor
<a href="classImageColors.html#acef6e68a875fa5bd2e9fee99289465b1"
class="code hl_property">ImageColors::dominantContrast</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00606"></span><span class="lineno">
606</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00607"></span><span class="lineno"> 607</span>
<span class="comment">/\* clang-format off \*/</span>

</div>

<div class="line">

<span id="l00608"></span><span class="lineno"> 608</span>
return_fallback_finally(m_fallbackDominantContrasting,
linkBackgroundColor)

</div>

<div class="line">

<span id="l00609"></span><span class="lineno"> 609</span>

</div>

<div class="line">

<span id="l00610"></span><span class="lineno"> 610</span>
<span class="keywordflow">return</span> m_imageData.m_dominantContrast;

</div>

<div class="line">

<span id="l00611"></span><span class="lineno"> 611</span>
<span class="comment">/\* clang-format on \*/</span>

</div>

<div class="line">

<span id="l00612"></span><span class="lineno"> 612</span>}

</div>

<div class="line">

<span id="l00613"></span><span class="lineno"> 613</span>

</div>

<div class="line">

<span id="l00614"></span><span class="lineno"> 614</span>QColor
<a href="classImageColors.html#a37eb4b812c516aa86c2e95142462d859"
class="code hl_property">ImageColors::foreground</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00615"></span><span class="lineno">
615</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00616"></span><span class="lineno"> 616</span>
<span class="comment">/\* clang-format off \*/</span>

</div>

<div class="line">

<span id="l00617"></span><span class="lineno"> 617</span>
return_fallback_finally(m_fallbackForeground, textColor)

</div>

<div class="line">

<span id="l00618"></span><span class="lineno"> 618</span>

</div>

<div class="line">

<span id="l00619"></span><span class="lineno"> 619</span>
<span class="keywordflow">if</span>
(<a href="classImageColors.html#ad135da55a2acca96d469ce7d9b1b8b12"
class="code hl_property">paletteBrightness</a>() == ColorUtils::Dark)

</div>

<div class="line">

<span id="l00620"></span><span class="lineno"> 620</span> {

</div>

<div class="line">

<span id="l00621"></span><span class="lineno"> 621</span>
<span class="keywordflow">if</span>
(qGray(m_imageData.m_closestToWhite.rgb()) \< 200) {

</div>

<div class="line">

<span id="l00622"></span><span class="lineno"> 622</span>
<span class="keywordflow">return</span> QColor(230, 230, 230);

</div>

<div class="line">

<span id="l00623"></span><span class="lineno"> 623</span> }

</div>

<div class="line">

<span id="l00624"></span><span class="lineno"> 624</span>
<span class="keywordflow">return</span> m_imageData.m_closestToWhite;

</div>

<div class="line">

<span id="l00625"></span><span class="lineno"> 625</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00626"></span><span class="lineno"> 626</span>
<span class="keywordflow">if</span>
(qGray(m_imageData.m_closestToBlack.rgb()) \> 80) {

</div>

<div class="line">

<span id="l00627"></span><span class="lineno"> 627</span>
<span class="keywordflow">return</span> QColor(20, 20, 20);

</div>

<div class="line">

<span id="l00628"></span><span class="lineno"> 628</span> }

</div>

<div class="line">

<span id="l00629"></span><span class="lineno"> 629</span>
<span class="keywordflow">return</span> m_imageData.m_closestToBlack;

</div>

<div class="line">

<span id="l00630"></span><span class="lineno"> 630</span> }

</div>

<div class="line">

<span id="l00631"></span><span class="lineno"> 631</span>
<span class="comment">/\* clang-format on \*/</span>

</div>

<div class="line">

<span id="l00632"></span><span class="lineno"> 632</span>}

</div>

<div class="line">

<span id="l00633"></span><span class="lineno"> 633</span>

</div>

<div class="line">

<span id="l00634"></span><span class="lineno"> 634</span>QColor
<a href="classImageColors.html#aeb49c0b4a2083ce970f2ffaa06513bc9"
class="code hl_property">ImageColors::background</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00635"></span><span class="lineno">
635</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00636"></span><span class="lineno"> 636</span>
<span class="comment">/\* clang-format off \*/</span>

</div>

<div class="line">

<span id="l00637"></span><span class="lineno"> 637</span>
return_fallback_finally(m_fallbackBackground, backgroundColor)

</div>

<div class="line">

<span id="l00638"></span><span class="lineno"> 638</span>

</div>

<div class="line">

<span id="l00639"></span><span class="lineno"> 639</span>
<span class="keywordflow">if</span>
(<a href="classImageColors.html#ad135da55a2acca96d469ce7d9b1b8b12"
class="code hl_property">paletteBrightness</a>() == ColorUtils::Dark) {

</div>

<div class="line">

<span id="l00640"></span><span class="lineno"> 640</span>
<span class="keywordflow">if</span>
(qGray(m_imageData.m_closestToBlack.rgb()) \> 80) {

</div>

<div class="line">

<span id="l00641"></span><span class="lineno"> 641</span>
<span class="keywordflow">return</span> QColor(20, 20, 20);

</div>

<div class="line">

<span id="l00642"></span><span class="lineno"> 642</span> }

</div>

<div class="line">

<span id="l00643"></span><span class="lineno"> 643</span>
<span class="keywordflow">return</span> m_imageData.m_closestToBlack;

</div>

<div class="line">

<span id="l00644"></span><span class="lineno"> 644</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00645"></span><span class="lineno"> 645</span>
<span class="keywordflow">if</span>
(qGray(m_imageData.m_closestToWhite.rgb()) \< 200) {

</div>

<div class="line">

<span id="l00646"></span><span class="lineno"> 646</span>
<span class="keywordflow">return</span> QColor(230, 230, 230);

</div>

<div class="line">

<span id="l00647"></span><span class="lineno"> 647</span> }

</div>

<div class="line">

<span id="l00648"></span><span class="lineno"> 648</span>
<span class="keywordflow">return</span> m_imageData.m_closestToWhite;

</div>

<div class="line">

<span id="l00649"></span><span class="lineno"> 649</span> }

</div>

<div class="line">

<span id="l00650"></span><span class="lineno"> 650</span>
<span class="comment">/\* clang-format on \*/</span>

</div>

<div class="line">

<span id="l00651"></span><span class="lineno"> 651</span>}

</div>

<div class="line">

<span id="l00652"></span><span class="lineno"> 652</span>

</div>

<div class="line">

<span id="l00653"></span><span class="lineno"> 653</span>QColor
<a href="classImageColors.html#af54fd42ae72e78ffc7de9d91e346048c"
class="code hl_property">ImageColors::highlight</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00654"></span><span class="lineno">
654</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00655"></span><span class="lineno"> 655</span>
<span class="comment">/\* clang-format off \*/</span>

</div>

<div class="line">

<span id="l00656"></span><span class="lineno"> 656</span>
return_fallback_finally(m_fallbackHighlight, linkColor)

</div>

<div class="line">

<span id="l00657"></span><span class="lineno"> 657</span>

</div>

<div class="line">

<span id="l00658"></span><span class="lineno"> 658</span>
<span class="keywordflow">return</span> m_imageData.m_highlight;

</div>

<div class="line">

<span id="l00659"></span><span class="lineno"> 659</span>
<span class="comment">/\* clang-format on \*/</span>

</div>

<div class="line">

<span id="l00660"></span><span class="lineno"> 660</span>}

</div>

<div class="line">

<span id="l00661"></span><span class="lineno"> 661</span>

</div>

<div class="line">

<span id="l00662"></span><span class="lineno"> 662</span>QColor
<a href="classImageColors.html#a7302268b0951c97b61c8eac24fe479e6"
class="code hl_property">ImageColors::closestToWhite</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00663"></span><span class="lineno">
663</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00664"></span><span class="lineno"> 664</span>
<span class="comment">/\* clang-format off \*/</span>

</div>

<div class="line">

<span id="l00665"></span><span class="lineno"> 665</span>
return_fallback(Qt::white)

</div>

<div class="line">

<span id="l00666"></span><span class="lineno"> 666</span>
<span class="keywordflow">if</span>
(qGray(m_imageData.m_closestToWhite.rgb()) \< 200) {

</div>

<div class="line">

<span id="l00667"></span><span class="lineno"> 667</span>
<span class="keywordflow">return</span> QColor(230, 230, 230);

</div>

<div class="line">

<span id="l00668"></span><span class="lineno"> 668</span> }

</div>

<div class="line">

<span id="l00669"></span><span class="lineno"> 669</span>
<span class="comment">/\* clang-format on \*/</span>

</div>

<div class="line">

<span id="l00670"></span><span class="lineno"> 670</span>

</div>

<div class="line">

<span id="l00671"></span><span class="lineno"> 671</span>
<span class="keywordflow">return</span> m_imageData.m_closestToWhite;

</div>

<div class="line">

<span id="l00672"></span><span class="lineno"> 672</span>}

</div>

<div class="line">

<span id="l00673"></span><span class="lineno"> 673</span>

</div>

<div class="line">

<span id="l00674"></span><span class="lineno"> 674</span>QColor
<a href="classImageColors.html#a9f34a7aafd75a97a3f5310ed47f36ce0"
class="code hl_property">ImageColors::closestToBlack</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00675"></span><span class="lineno">
675</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00676"></span><span class="lineno"> 676</span>
<span class="comment">/\* clang-format off \*/</span>

</div>

<div class="line">

<span id="l00677"></span><span class="lineno"> 677</span>
return_fallback(Qt::black)

</div>

<div class="line">

<span id="l00678"></span><span class="lineno"> 678</span>
<span class="keywordflow">if</span>
(qGray(m_imageData.m_closestToBlack.rgb()) \> 80) {

</div>

<div class="line">

<span id="l00679"></span><span class="lineno"> 679</span>
<span class="keywordflow">return</span> QColor(20, 20, 20);

</div>

<div class="line">

<span id="l00680"></span><span class="lineno"> 680</span> }

</div>

<div class="line">

<span id="l00681"></span><span class="lineno"> 681</span>
<span class="comment">/\* clang-format on \*/</span>

</div>

<div class="line">

<span id="l00682"></span><span class="lineno"> 682</span>
<span class="keywordflow">return</span> m_imageData.m_closestToBlack;

</div>

<div class="line">

<span id="l00683"></span><span class="lineno"> 683</span>}

</div>

<div class="line">

<span id="l00684"></span><span class="lineno"> 684</span>

</div>

<div class="line">

<span id="l00685"></span><span class="lineno">
685</span><span class="preprocessor">\#include
"moc_imagecolors.cpp"</span>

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

<div id="aclassImageColors_html_a346c26103088e25aea2e3883499ef030"
class="ttc">

<div class="ttname">

[ImageColors::source](classImageColors.html#a346c26103088e25aea2e3883499ef030)

</div>

<div class="ttdeci">

QML_ELEMENTQVariant source

</div>

<div class="ttdef">

**Definition** [imagecolors.h:120](imagecolors_8h_source.html#l00120)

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

**Definition** [imagecolors.h:203](imagecolors_8h_source.html#l00203)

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

**Definition** [imagecolors.h:223](imagecolors_8h_source.html#l00223)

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

**Definition** [imagecolors.h:171](imagecolors_8h_source.html#l00171)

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

**Definition** [imagecolors.cpp:192](#l00192)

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

**Definition** [imagecolors.h:230](imagecolors_8h_source.html#l00230)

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

**Definition** [imagecolors.h:140](imagecolors_8h_source.html#l00140)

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

**Definition** [imagecolors.h:178](imagecolors_8h_source.html#l00178)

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

**Definition** [imagecolors.h:152](imagecolors_8h_source.html#l00152)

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

**Definition** [imagecolors.h:159](imagecolors_8h_source.html#l00159)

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

**Definition** [imagecolors.h:216](imagecolors_8h_source.html#l00216)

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

**Definition** [imagecolors.h:190](imagecolors_8h_source.html#l00190)

</div>

</div>

<div id="astructPaletteSwatch_html" class="ttc">

<div class="ttname">

[PaletteSwatch](structPaletteSwatch.html)

</div>

<div class="ttdef">

**Definition** [imagecolors.h:25](imagecolors_8h_source.html#l00025)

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

**Definition** [imagecolors.h:48](imagecolors_8h_source.html#l00048)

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

**Definition** [imagecolors.h:41](imagecolors_8h_source.html#l00041)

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

**Definition** [imagecolors.h:34](imagecolors_8h_source.html#l00034)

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
