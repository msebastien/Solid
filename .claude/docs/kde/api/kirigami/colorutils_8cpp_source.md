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

colorutils.cpp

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
7</span><span class="preprocessor">\#include "colorutils.h"</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include \<QIcon\></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QtMath\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<cmath\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include \<map\></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="preprocessor">\#include
"kirigamiplatform_logging.h"</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span>ColorUtils::ColorUtils(QObject \*parent)

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span> :
QObject(parent)

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>{

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>}

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>

</div>

<div id="foldopen00021" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00021"></span><span class="lineno">
<a href="classColorUtils.html#a81d7e5668dc0ffe091550f266ee883a1"
class="line">21</a></span>ColorUtils::Brightness
<a href="classColorUtils.html#a81d7e5668dc0ffe091550f266ee883a1"
class="code hl_function">ColorUtils::brightnessForColor</a>(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>{

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>
<span class="keyword">auto</span> luma =
\[\](<span class="keyword">const</span> QColor &color) {

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>
<span class="keywordflow">return</span> (0.299 \* color.red() + 0.587 \*
color.green() + 0.114 \* color.blue()) / 255;

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> };

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>
<span class="keywordflow">return</span> luma(color) \> 0.5 ?
ColorUtils::Brightness::Light : ColorUtils::Brightness::Dark;

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>}

</div>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>

</div>

<div id="foldopen00030" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00030"></span><span class="lineno">
<a href="classColorUtils.html#a18f6c01656a83caf6be5300e5d7cf8db"
class="line">30</a></span>qreal
<a href="classColorUtils.html#a18f6c01656a83caf6be5300e5d7cf8db"
class="code hl_function">ColorUtils::grayForColor</a>(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>{

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>
<span class="keywordflow">return</span> (0.299 \* color.red() + 0.587 \*
color.green() + 0.114 \* color.blue()) / 255;

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>}

</div>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>

</div>

<div id="foldopen00035" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00035"></span><span class="lineno">
<a href="classColorUtils.html#a31445933d984982533b1669a2e8e150e"
class="line">35</a></span>QColor
<a href="classColorUtils.html#a31445933d984982533b1669a2e8e150e"
class="code hl_function">ColorUtils::alphaBlend</a>(<span class="keyword">const</span>
QColor &foreground, <span class="keyword">const</span> QColor
&background)

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>{

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
foregroundAlpha = foreground.alpha();

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
inverseForegroundAlpha = 0xff - foregroundAlpha;

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
backgroundAlpha = background.alpha();

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
<span class="keywordflow">if</span> (foregroundAlpha == 0x00) {

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>
<span class="keywordflow">return</span> background;

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> }

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>
<span class="keywordflow">if</span> (backgroundAlpha == 0xff) {

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>
<span class="keywordflow">return</span> QColor::fromRgb((foregroundAlpha
\* foreground.red()) + (inverseForegroundAlpha \* background.red()),

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
(foregroundAlpha \* foreground.green()) + (inverseForegroundAlpha \*
background.green()),

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>
(foregroundAlpha \* foreground.blue()) + (inverseForegroundAlpha \*
background.blue()),

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> 0xff);

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
inverseBackgroundAlpha = (backgroundAlpha \* inverseForegroundAlpha) /
255;

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
finalAlpha = foregroundAlpha + inverseBackgroundAlpha;

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>
Q_ASSERT(finalAlpha != 0x00);

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>
<span class="keywordflow">return</span> QColor::fromRgb((foregroundAlpha
\* foreground.red()) + (inverseBackgroundAlpha \* background.red()),

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
(foregroundAlpha \* foreground.green()) + (inverseBackgroundAlpha \*
background.green()),

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>
(foregroundAlpha \* foreground.blue()) + (inverseBackgroundAlpha \*
background.blue()),

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span> finalAlpha);

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> }

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>}

</div>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>

</div>

<div id="foldopen00061" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00061"></span><span class="lineno">
<a href="classColorUtils.html#a7bce52f358f8b1ff63d9a00b8dfbfdea"
class="line">61</a></span>QColor
<a href="classColorUtils.html#a7bce52f358f8b1ff63d9a00b8dfbfdea"
class="code hl_function">ColorUtils::linearInterpolation</a>(<span class="keyword">const</span>
QColor &one, <span class="keyword">const</span> QColor &two,
<span class="keywordtype">double</span> balance)

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>{

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>
<span class="keyword">auto</span> linearlyInterpolateDouble =
\[\](<span class="keywordtype">double</span> one,
<span class="keywordtype">double</span> two,
<span class="keywordtype">double</span> factor) {

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>
<span class="keywordflow">return</span> one + (two - one) \* factor;

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span> };

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
<span class="comment">// QColor returns -1 when hue is undefined, which
happens whenever</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>
<span class="comment">// saturation is 0. When this happens,
interpolation can go wrong so handle</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>
<span class="comment">// it by first trying to use the other color's hue
and if that is also -1,</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>
<span class="comment">// just skip the hue interpolation by using 0 for
both.</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>
<span class="keyword">auto</span> sourceHue = std::max(one.hueF() \> 0.0
? one.hueF() : two.hueF(), 0.0f);

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>
<span class="keyword">auto</span> targetHue = std::max(two.hueF() \> 0.0
? two.hueF() : one.hueF(), 0.0f);

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>
<span class="keyword">auto</span> hue =
std::fmod(linearlyInterpolateDouble(sourceHue, targetHue, balance),
1.0);

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>
<span class="keyword">auto</span> saturation =
std::clamp(linearlyInterpolateDouble(one.saturationF(),
two.saturationF(), balance), 0.0, 1.0);

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>
<span class="keyword">auto</span> value =
std::clamp(linearlyInterpolateDouble(one.valueF(), two.valueF(),
balance), 0.0, 1.0);

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>
<span class="keyword">auto</span> alpha =
std::clamp(linearlyInterpolateDouble(one.alphaF(), two.alphaF(),
balance), 0.0, 1.0);

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>
<span class="keywordflow">return</span> QColor::fromHsvF(hue,
saturation, value, alpha);

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>}

</div>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment">// Some private things for the adjust,
change, and scale properties</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="keyword">struct </span>ParsedAdjustments {

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
<span class="keywordtype">double</span> red = 0.0;

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>
<span class="keywordtype">double</span> green = 0.0;

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>
<span class="keywordtype">double</span> blue = 0.0;

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
<span class="keywordtype">double</span> hue = 0.0;

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>
<span class="keywordtype">double</span> saturation = 0.0;

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>
<span class="keywordtype">double</span> value = 0.0;

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>
<span class="keywordtype">double</span> alpha = 0.0;

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>};

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span>ParsedAdjustments
parseAdjustments(<span class="keyword">const</span> QJSValue &value)

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>{

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>
ParsedAdjustments parsed;

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>
<span class="keyword">auto</span> checkProperty =
\[\](<span class="keyword">const</span> QJSValue &value,
<span class="keyword">const</span> QString &property) {

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>
<span class="keywordflow">if</span> (value.hasProperty(property)) {

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>
<span class="keyword">auto</span> val = value.property(property);

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>
<span class="keywordflow">if</span> (val.isNumber()) {

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>
<span class="keywordflow">return</span>
QVariant::fromValue(val.toNumber());

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span> }

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span> }

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>
<span class="keywordflow">return</span> QVariant();

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span> };

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
std::vector\<std::pair\<QString, double &\>\>
items{{QStringLiteral(<span class="stringliteral">"red"</span>),
parsed.red},

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>
{QStringLiteral(<span class="stringliteral">"green"</span>),
parsed.green},

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>
{QStringLiteral(<span class="stringliteral">"blue"</span>),
parsed.blue},

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>
<span class="comment">//</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
{QStringLiteral(<span class="stringliteral">"hue"</span>), parsed.hue},

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
{QStringLiteral(<span class="stringliteral">"saturation"</span>),
parsed.saturation},

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>
{QStringLiteral(<span class="stringliteral">"value"</span>),
parsed.value},

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>
<span class="comment">//</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>
{QStringLiteral(<span class="stringliteral">"alpha"</span>),
parsed.alpha}};

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
<span class="keyword">auto</span> &item : items) {

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>
<span class="keyword">auto</span> val = checkProperty(value,
item.first);

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>
<span class="keywordflow">if</span> (val.isValid()) {

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span> item.second =
val.toDouble();

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span> }

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span> }

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>
<span class="keywordflow">if</span> ((parsed.red \|\| parsed.green \|\|
parsed.blue) && (parsed.hue \|\| parsed.saturation \|\| parsed.value)) {

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>
qCCritical(KirigamiPlatform) \<\< <span class="stringliteral">"It is an
error to have both RGB and HSV values in an adjustment."</span>;

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span> }

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>
<span class="keywordflow">return</span> parsed;

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>}

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>

</div>

<div id="foldopen00133" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00133"></span><span class="lineno">
<a href="classColorUtils.html#a313b3a1fd29c5bbded8c2b424aa4ab4c"
class="line">133</a></span>QColor
<a href="classColorUtils.html#a313b3a1fd29c5bbded8c2b424aa4ab4c"
class="code hl_function">ColorUtils::adjustColor</a>(<span class="keyword">const</span>
QColor &color, <span class="keyword">const</span> QJSValue &adjustments)

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>{

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>
<span class="keyword">auto</span> adjusts =
parseAdjustments(adjustments);

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>
<span class="keywordflow">if</span> (qBound(-360.0, adjusts.hue, 360.0)
!= adjusts.hue) {

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>
qCCritical(KirigamiPlatform) \<\< <span class="stringliteral">"Hue is
out of bounds"</span>;

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span> }

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>
<span class="keywordflow">if</span> (qBound(-255.0, adjusts.red, 255.0)
!= adjusts.red) {

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>
qCCritical(KirigamiPlatform) \<\< <span class="stringliteral">"Red is
out of bounds"</span>;

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span> }

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>
<span class="keywordflow">if</span> (qBound(-255.0, adjusts.green,
255.0) != adjusts.green) {

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>
qCCritical(KirigamiPlatform) \<\< <span class="stringliteral">"Green is
out of bounds"</span>;

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span> }

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>
<span class="keywordflow">if</span> (qBound(-255.0, adjusts.blue, 255.0)
!= adjusts.blue) {

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>
qCCritical(KirigamiPlatform) \<\< <span class="stringliteral">"Green is
out of bounds"</span>;

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span> }

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span>
<span class="keywordflow">if</span> (qBound(-255.0, adjusts.saturation,
255.0) != adjusts.saturation) {

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>
qCCritical(KirigamiPlatform) \<\<
<span class="stringliteral">"Saturation is out of bounds"</span>;

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span> }

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>
<span class="keywordflow">if</span> (qBound(-255.0, adjusts.value,
255.0) != adjusts.value) {

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>
qCCritical(KirigamiPlatform) \<\< <span class="stringliteral">"Value is
out of bounds"</span>;

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span> }

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>
<span class="keywordflow">if</span> (qBound(-255.0, adjusts.alpha,
255.0) != adjusts.alpha) {

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>
qCCritical(KirigamiPlatform) \<\< <span class="stringliteral">"Alpha is
out of bounds"</span>;

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span> }

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>
<span class="keyword">auto</span> copy = color;

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>
<span class="keywordflow">if</span> (adjusts.alpha) {

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span>
copy.setAlpha(qBound(0.0, copy.alpha() + adjusts.alpha, 255.0));

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span> }

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span>
<span class="keywordflow">if</span> (adjusts.red \|\| adjusts.green \|\|
adjusts.blue) {

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>
copy.setRed(qBound(0.0, copy.red() + adjusts.red, 255.0));

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>
copy.setGreen(qBound(0.0, copy.green() + adjusts.green, 255.0));

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>
copy.setBlue(qBound(0.0, copy.blue() + adjusts.blue, 255.0));

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (adjusts.hue \|\| adjusts.saturation
\|\| adjusts.value) {

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>
copy.setHsv(std::fmod(copy.hue() + adjusts.hue, 360.0),

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span> qBound(0.0,
copy.saturation() + adjusts.saturation, 255.0),

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span> qBound(0.0,
copy.value() + adjusts.value, 255.0),

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span> copy.alpha());

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span> }

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span>
<span class="keywordflow">return</span> copy;

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span>}

</div>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span>

</div>

<div id="foldopen00179" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00179"></span><span class="lineno">
<a href="classColorUtils.html#a5a8816f200c8139090e4842603fdb596"
class="line">179</a></span>QColor
<a href="classColorUtils.html#a5a8816f200c8139090e4842603fdb596"
class="code hl_function">ColorUtils::scaleColor</a>(<span class="keyword">const</span>
QColor &color, <span class="keyword">const</span> QJSValue &adjustments)

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span>{

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>
<span class="keyword">auto</span> adjusts =
parseAdjustments(adjustments);

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>
<span class="keyword">auto</span> copy = color;

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span>
<span class="keywordflow">if</span> (qBound(-100.0, adjusts.red, 100.00)
!= adjusts.red) {

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span>
qCCritical(KirigamiPlatform) \<\< <span class="stringliteral">"Red is
out of bounds"</span>;

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span> }

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span>
<span class="keywordflow">if</span> (qBound(-100.0, adjusts.green,
100.00) != adjusts.green) {

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span>
qCCritical(KirigamiPlatform) \<\< <span class="stringliteral">"Green is
out of bounds"</span>;

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span> }

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span>
<span class="keywordflow">if</span> (qBound(-100.0, adjusts.blue,
100.00) != adjusts.blue) {

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span>
qCCritical(KirigamiPlatform) \<\< <span class="stringliteral">"Blue is
out of bounds"</span>;

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span> }

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span>
<span class="keywordflow">if</span> (qBound(-100.0, adjusts.saturation,
100.00) != adjusts.saturation) {

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>
qCCritical(KirigamiPlatform) \<\<
<span class="stringliteral">"Saturation is out of bounds"</span>;

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span> }

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span>
<span class="keywordflow">if</span> (qBound(-100.0, adjusts.value,
100.00) != adjusts.value) {

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span>
qCCritical(KirigamiPlatform) \<\< <span class="stringliteral">"Value is
out of bounds"</span>;

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span> }

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span>
<span class="keywordflow">if</span> (qBound(-100.0, adjusts.alpha,
100.00) != adjusts.alpha) {

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>
qCCritical(KirigamiPlatform) \<\< <span class="stringliteral">"Alpha is
out of bounds"</span>;

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span> }

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span>
<span class="keywordflow">if</span> (adjusts.hue != 0) {

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span>
qCCritical(KirigamiPlatform) \<\< <span class="stringliteral">"Hue
cannot be scaled"</span>;

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span> }

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span>

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span>
<span class="keyword">auto</span> shiftToAverage =
\[\](<span class="keywordtype">double</span> current,
<span class="keywordtype">double</span> factor) {

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span>
<span class="keyword">auto</span> scale = qBound(-100.0, factor, 100.0)
/ 100;

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span>
<span class="keywordflow">return</span> current + (scale \> 0 ? 255 -
current : current) \* scale;

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span> };

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span>

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span>
<span class="keywordflow">if</span> (adjusts.alpha) {

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span>
copy.setAlpha(qBound(0.0, shiftToAverage(copy.alpha(), adjusts.alpha),
255.0));

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span> }

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span>

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span>
<span class="keywordflow">if</span> (adjusts.red \|\| adjusts.green \|\|
adjusts.blue) {

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span>
copy.setRed(qBound(0.0, shiftToAverage(copy.red(), adjusts.red),
255.0));

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span>
copy.setGreen(qBound(0.0, shiftToAverage(copy.green(), adjusts.green),
255.0));

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span>
copy.setBlue(qBound(0.0, shiftToAverage(copy.blue(), adjusts.blue),
255.0));

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>
copy.setHsv(copy.hue(),

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span> qBound(0.0,
shiftToAverage(copy.saturation(), adjusts.saturation), 255.0),

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span> qBound(0.0,
shiftToAverage(copy.value(), adjusts.value), 255.0),

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span> copy.alpha());

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span> }

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span>
<span class="keywordflow">return</span> copy;

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span>}

</div>

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span>

</div>

<div id="foldopen00230" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00230"></span><span class="lineno">
<a href="classColorUtils.html#a79557e1fecee8997ffe75af668a1faeb"
class="line">230</a></span>QColor
<a href="classColorUtils.html#a79557e1fecee8997ffe75af668a1faeb"
class="code hl_function">ColorUtils::tintWithAlpha</a>(<span class="keyword">const</span>
QColor &targetColor, <span class="keyword">const</span> QColor
&tintColor, <span class="keywordtype">double</span> alpha)

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span>{

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span> qreal
tintAlpha = tintColor.alphaF() \* alpha;

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span> qreal
inverseAlpha = 1.0 - tintAlpha;

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span>

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span>
<span class="keywordflow">if</span> (qFuzzyCompare(tintAlpha, 1.0)) {

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span>
<span class="keywordflow">return</span> tintColor;

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (qFuzzyIsNull(tintAlpha)) {

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span>
<span class="keywordflow">return</span> targetColor;

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span> }

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span>

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span>
<span class="keywordflow">return</span>
QColor::fromRgbF(tintColor.redF() \* tintAlpha + targetColor.redF() \*
inverseAlpha,

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span>
tintColor.greenF() \* tintAlpha + targetColor.greenF() \* inverseAlpha,

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span>
tintColor.blueF() \* tintAlpha + targetColor.blueF() \* inverseAlpha,

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span> tintAlpha +
inverseAlpha \* targetColor.alphaF());

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span>}

</div>

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>

</div>

<div class="line">

<span id="l00247"></span><span class="lineno">
247</span>ColorUtils::XYZColor
ColorUtils::colorToXYZ(<span class="keyword">const</span> QColor &color)

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span>{

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span>
<span class="comment">//
http://wiki.nuaj.net/index.php/Color_Transforms#RGB\_.E2.86.92_XYZ</span>

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span> qreal r =
color.redF();

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span> qreal g =
color.greenF();

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span> qreal b =
color.blueF();

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span>
<span class="comment">// Apply gamma correction (i.e. conversion to
linear-space)</span>

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span>
<span class="keyword">auto</span> correct = \[\](qreal &v) {

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span>
<span class="keywordflow">if</span> (v \> 0.04045) {

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span> v =
std::pow((v + 0.055) / 1.055, 2.4);

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span> v = v / 12.92;

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span> }

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span> };

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span>

</div>

<div class="line">

<span id="l00262"></span><span class="lineno"> 262</span> correct(r);

</div>

<div class="line">

<span id="l00263"></span><span class="lineno"> 263</span> correct(g);

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span> correct(b);

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span>

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span>
<span class="comment">// Observer. = 2°, Illuminant = D65</span>

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span>
<span class="keyword">const</span> qreal x = r \* 0.4124 + g \* 0.3576 +
b \* 0.1805;

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span>
<span class="keyword">const</span> qreal y = r \* 0.2126 + g \* 0.7152 +
b \* 0.0722;

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span>
<span class="keyword">const</span> qreal z = r \* 0.0193 + g \* 0.1192 +
b \* 0.9505;

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span>

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span>
<span class="keywordflow">return</span> XYZColor{x, y, z};

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span>}

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span>

</div>

<div class="line">

<span id="l00274"></span><span class="lineno">
274</span>ColorUtils::LabColor
ColorUtils::colorToLab(<span class="keyword">const</span> QColor &color)

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span>{

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span>
<span class="comment">// First: convert to XYZ</span>

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span>
<span class="keyword">const</span> <span class="keyword">auto</span> xyz
= colorToXYZ(color);

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span>

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span>
<span class="comment">// Second: convert from XYZ to L\*a\*b</span>

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span> qreal x =
xyz.x / 0.95047; <span class="comment">// Observer= 2°, Illuminant=
D65</span>

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span> qreal y =
xyz.y / 1.0;

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span> qreal z =
xyz.z / 1.08883;

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span>

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span>
<span class="keyword">auto</span> pivot = \[\](qreal &v) {

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span>
<span class="keywordflow">if</span> (v \> 0.008856) {

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span> v =
std::pow(v, 1.0 / 3.0);

</div>

<div class="line">

<span id="l00287"></span><span class="lineno"> 287</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span> v = (7.787 \*
v) + (16.0 / 116.0);

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> 289</span> }

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span> };

</div>

<div class="line">

<span id="l00291"></span><span class="lineno"> 291</span>

</div>

<div class="line">

<span id="l00292"></span><span class="lineno"> 292</span> pivot(x);

</div>

<div class="line">

<span id="l00293"></span><span class="lineno"> 293</span> pivot(y);

</div>

<div class="line">

<span id="l00294"></span><span class="lineno"> 294</span> pivot(z);

</div>

<div class="line">

<span id="l00295"></span><span class="lineno"> 295</span>

</div>

<div class="line">

<span id="l00296"></span><span class="lineno"> 296</span> LabColor
labColor;

</div>

<div class="line">

<span id="l00297"></span><span class="lineno"> 297</span> labColor.l =
std::max(0.0, (116 \* y) - 16);

</div>

<div class="line">

<span id="l00298"></span><span class="lineno"> 298</span> labColor.a =
500 \* (x - y);

</div>

<div class="line">

<span id="l00299"></span><span class="lineno"> 299</span> labColor.b =
200 \* (y - z);

</div>

<div class="line">

<span id="l00300"></span><span class="lineno"> 300</span>

</div>

<div class="line">

<span id="l00301"></span><span class="lineno"> 301</span>
<span class="keywordflow">return</span> labColor;

</div>

<div class="line">

<span id="l00302"></span><span class="lineno"> 302</span>}

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> 303</span>

</div>

<div id="foldopen00304" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00304"></span><span class="lineno">
<a href="classColorUtils.html#a6a583b25fdd30f8f71dbbed7f11305bb"
class="line">304</a></span>qreal
<a href="classColorUtils.html#a6a583b25fdd30f8f71dbbed7f11305bb"
class="code hl_function">ColorUtils::chroma</a>(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span>{

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span> LabColor
labColor = colorToLab(color);

</div>

<div class="line">

<span id="l00307"></span><span class="lineno"> 307</span>

</div>

<div class="line">

<span id="l00308"></span><span class="lineno"> 308</span>
<span class="comment">// Chroma is hypotenuse of a and b</span>

</div>

<div class="line">

<span id="l00309"></span><span class="lineno"> 309</span>
<span class="keywordflow">return</span> sqrt(pow(labColor.a, 2) +
pow(labColor.b, 2));

</div>

<div class="line">

<span id="l00310"></span><span class="lineno"> 310</span>}

</div>

</div>

<div class="line">

<span id="l00311"></span><span class="lineno"> 311</span>

</div>

<div class="line">

<span id="l00312"></span><span class="lineno"> 312</span>qreal
ColorUtils::luminance(<span class="keyword">const</span> QColor &color)

</div>

<div class="line">

<span id="l00313"></span><span class="lineno"> 313</span>{

</div>

<div class="line">

<span id="l00314"></span><span class="lineno"> 314</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
&xyz = colorToXYZ(color);

</div>

<div class="line">

<span id="l00315"></span><span class="lineno"> 315</span>
<span class="comment">// Luminance is equal to Y</span>

</div>

<div class="line">

<span id="l00316"></span><span class="lineno"> 316</span>
<span class="keywordflow">return</span> xyz.y;

</div>

<div class="line">

<span id="l00317"></span><span class="lineno"> 317</span>}

</div>

<div class="line">

<span id="l00318"></span><span class="lineno"> 318</span>

</div>

<div class="line">

<span id="l00319"></span><span class="lineno">
319</span><span class="preprocessor">\#include
"moc_colorutils.cpp"</span>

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

**Definition** [colorutils.cpp:30](#l00030)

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

**Definition** [colorutils.cpp:133](#l00133)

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

**Definition** [colorutils.cpp:35](#l00035)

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

**Definition** [colorutils.cpp:179](#l00179)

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

**Definition** [colorutils.cpp:304](#l00304)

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

**Definition** [colorutils.cpp:230](#l00230)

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

**Definition** [colorutils.cpp:61](#l00061)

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

**Definition** [colorutils.cpp:21](#l00021)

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
