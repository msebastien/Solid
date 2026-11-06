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

icon.cpp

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2011 Marco
Martin \<mart@kde.org\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment"> \* SPDX-FileCopyrightText: 2014 Aleix Pol
Gonzalez \<aleixpol@blue-systems.com\></span>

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
8</span><span class="preprocessor">\#include "icon.h"</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include
"scenegraph/iconnode.h"</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include
"scenegraph/shadernode.h"</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include
"scenegraph/softwarerectanglenode.h"</span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="preprocessor">\#include
"platform/platformtheme.h"</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="preprocessor">\#include "platform/units.h"</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="preprocessor">\#include \<QBitmap\></span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="preprocessor">\#include \<QDebug\></span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="preprocessor">\#include \<QGuiApplication\></span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="preprocessor">\#include \<QIcon\></span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="preprocessor">\#include \<QNetworkReply\></span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="preprocessor">\#include \<QPainter\></span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="preprocessor">\#include
\<QPropertyAnimation\></span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="preprocessor">\#include
\<QQuickImageProvider\></span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="preprocessor">\#include \<QQuickWindow\></span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="preprocessor">\#include \<QSGTexture\></span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="preprocessor">\#include \<QScreen\></span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="keyword">using namespace
</span>Qt::StringLiterals;

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span>Icon::Icon(QQuickItem \*parent)

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> :
QQuickItem(parent)

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> ,
m_active(false)

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> ,
m_selected(false)

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> ,
m_isMask(false)

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>{

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>
setFlag(ItemHasContents, <span class="keyword">true</span>);

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>
<span class="comment">// Using 32 because Icon used to redefine
implicitWidth and implicitHeight and hardcode them to 32</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
setImplicitSize(32, 32);

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>
connect(<span class="keyword">this</span>, &QQuickItem::smoothChanged,
<span class="keyword">this</span>, &QQuickItem::polish);

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
connect(<span class="keyword">this</span>, &QQuickItem::enabledChanged,
<span class="keyword">this</span>,
\[<span class="keyword">this</span>\]() {

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> polish();

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> });

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>}

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>Icon::~Icon()

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>{

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>}

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="keywordtype">void</span> Icon::componentComplete()

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>{

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
QQuickItem::componentComplete();

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> QQmlEngine
\*engine = qmlEngine(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
Q_ASSERT(engine);

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> m_units =
engine-\>singletonInstance\<Kirigami::Platform::Units
\*\>(<span class="stringliteral">"org.kde.kirigami.platform"</span>,
<span class="stringliteral">"Units"</span>);

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
Q_ASSERT(m_units);

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> m_animation =
<span class="keyword">new</span>
QPropertyAnimation(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
connect(m_animation, &QPropertyAnimation::valueChanged,
<span class="keyword">this</span>, &Icon::valueChanged);

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>
connect(m_animation, &QPropertyAnimation::finished,
<span class="keyword">this</span>,
\[<span class="keyword">this</span>\]() {

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span> m_oldIcon =
QImage();

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
m_textureChanged = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span> update();

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span> });

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>
m_animation-\>setTargetObject(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>
m_animation-\>setEasingCurve(QEasingCurve::InOutCubic);

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
m_animation-\>setDuration(m_units-\>longDuration());

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>
connect(m_units, &Kirigami::Platform::Units::longDurationChanged,
m_animation, \[<span class="keyword">this</span>\]() {

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>
m_animation-\>setDuration(m_units-\>longDuration());

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> });

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>
updatePaintedGeometry();

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>}

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="keywordtype">void</span>
Icon::setSource(<span class="keyword">const</span> QVariant &icon)

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>{

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>
<span class="keywordflow">if</span> (m_source == icon) {

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> }

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> m_source =
icon;

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>
<span class="keywordflow">if</span> (!m_theme) {

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span> m_theme =
<span class="keyword">static_cast\<</span>Kirigami::Platform::PlatformTheme
\*<span class="keyword">\></span>(qmlAttachedPropertiesObject\<Kirigami::Platform::PlatformTheme\>(<span class="keyword">this</span>,
<span class="keyword">true</span>));

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>
Q_ASSERT(m_theme);

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>
connect(m_theme, &Kirigami::Platform::PlatformTheme::colorsChanged,
<span class="keyword">this</span>, &QQuickItem::polish);

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> }

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
<span class="keywordflow">if</span> (m_networkReply) {

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>
<span class="comment">// if there was a network query going on,
interrupt it</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>
m_networkReply-\>close();

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span> }

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> m_loadedImage =
QImage();

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>
setStatus(Loading);

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span> polish();

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> Q_EMIT
sourceChanged();

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span> Q_EMIT
validChanged();

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>}

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>QVariant
<a href="classIcon.html#aa76e1b8613ecdacadcdd827c53c480f1"
class="code hl_property">Icon::source</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>
<span class="keywordflow">return</span> m_source;

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>}

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="keywordtype">void</span>
Icon::setActive(<span class="keyword">const</span>
<span class="keywordtype">bool</span> active)

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>{

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
<span class="keywordflow">if</span>
(<a href="classIcon.html#ad8aa9fec7250d7b1cb731a0393e5a30a"
class="code hl_property">active</a> == m_active) {

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span> }

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span> m_active =
<a href="classIcon.html#ad8aa9fec7250d7b1cb731a0393e5a30a"
class="code hl_property">active</a>;

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span> polish();

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span> Q_EMIT
activeChanged();

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>}

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="keywordtype">bool</span>
<a href="classIcon.html#ad8aa9fec7250d7b1cb731a0393e5a30a"
class="code hl_property">Icon::active</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>
<span class="keywordflow">return</span> m_active;

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>}

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="keywordtype">bool</span>
<a href="classIcon.html#a27777e5a978928712cf0608f42ab4922"
class="code hl_property">Icon::valid</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>
<span class="comment">// TODO: should this be return m_status ==
Ready?</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>
<span class="comment">// Consider an empty URL invalid, even though
isNull() will say false</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>
<span class="keywordflow">if</span> (m_source.canConvert\<QUrl\>() &&
m_source.toUrl().isEmpty()) {

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span> }

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
<span class="keywordflow">return</span> !m_source.isNull();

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
Icon::setSelected(<span class="keyword">const</span>
<span class="keywordtype">bool</span> selected)

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>{

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>
<span class="keywordflow">if</span>
(<a href="classIcon.html#a22d2a1dc1aeef0924aa27bfacbce8acc"
class="code hl_property">selected</a> == m_selected) {

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span> }

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span> m_selected =
<a href="classIcon.html#a22d2a1dc1aeef0924aa27bfacbce8acc"
class="code hl_property">selected</a>;

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span> polish();

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span> Q_EMIT
selectedChanged();

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>}

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
141</span><span class="keywordtype">bool</span>
<a href="classIcon.html#a22d2a1dc1aeef0924aa27bfacbce8acc"
class="code hl_property">Icon::selected</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
142</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>
<span class="keywordflow">return</span> m_selected;

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>}

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="keywordtype">void</span>
Icon::setIsMask(<span class="keywordtype">bool</span> mask)

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>{

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>
<span class="keywordflow">if</span> (m_isMask == mask) {

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span> }

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span> m_isMask =
mask;

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span> polish();

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span> Q_EMIT
isMaskChanged();

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>}

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>

</div>

<div class="line">

<span id="l00157"></span><span class="lineno">
157</span><span class="keywordtype">bool</span>
<a href="classIcon.html#acf5e18082b024de1066463419cd5ec68"
class="code hl_property">Icon::isMask</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno">
158</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>
<span class="keywordflow">return</span> m_isMask;

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>}

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno">
162</span><span class="keywordtype">void</span>
Icon::setColor(<span class="keyword">const</span> QColor &color)

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>{

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span>
<span class="keywordflow">if</span> (m_color ==
<a href="classIcon.html#a3d2456bbe8dd3ff3b43b4637591b6ed5"
class="code hl_property">color</a>) {

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span> }

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span> m_color =
<a href="classIcon.html#a3d2456bbe8dd3ff3b43b4637591b6ed5"
class="code hl_property">color</a>;

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span> polish();

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span> Q_EMIT
colorChanged();

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>}

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>QColor
<a href="classIcon.html#a3d2456bbe8dd3ff3b43b4637591b6ed5"
class="code hl_property">Icon::color</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno">
174</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span>
<span class="keywordflow">return</span> m_color;

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span>}

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span>QSGNode
\*Icon::updatePaintNode(QSGNode \*node, QQuickItem::UpdatePaintNodeData
\* <span class="comment">/\*data\*/</span>)

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span>{

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span>
<span class="keywordflow">if</span> (m_source.isNull() \|\|
qFuzzyIsNull(width()) \|\| qFuzzyIsNull(height())) {

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>
<span class="keyword">delete</span> node;

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span> }

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span>

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span> m_sizeChanged
= <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span>
<span class="keywordflow">if</span> (isSoftwareRendering()) {

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span>
<span class="keyword">auto</span> rectangleNode =
<span class="keyword">static_cast\<</span>SoftwareRectangleNode
\*<span class="keyword">\></span>(node);

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span>
<span class="keywordflow">if</span> (!rectangleNode) {

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span> rectangleNode
= <span class="keyword">new</span> SoftwareRectangleNode{};

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span> }

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span>
rectangleNode-\>setWindow(window());

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>
rectangleNode-\>setRect(calculateNodeRect());

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span>
rectangleNode-\>setImage(m_icon);

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span>
<span class="keywordflow">return</span> rectangleNode;

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span> }

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span>

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span>
<span class="keyword">auto</span> shaderNode =
<span class="keyword">static_cast\<</span>IconNode
\*<span class="keyword">\></span>(node);

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>
<span class="keywordflow">if</span> (!shaderNode) {

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span> shaderNode =
<span class="keyword">new</span> IconNode{};

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span> }

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span>

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span>
<span class="keywordtype">bool</span> shouldBeAnimated =
!m_oldIcon.isNull() && m_animated;

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span>

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span> QString
shaderName = u<span class="stringliteral">"icon\_"</span>\_s;

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span>
<span class="keywordflow">if</span>
(<a href="classIcon.html#acf5e18082b024de1066463419cd5ec68"
class="code hl_property">isMask</a>()) {

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span> shaderName +=
u<span class="stringliteral">"mask\_"</span>\_s;

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span> }

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span>
<span class="keywordflow">if</span> (shouldBeAnimated) {

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span> shaderName +=
u<span class="stringliteral">"mix"</span>\_s;

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span> shaderName +=
u<span class="stringliteral">"default"</span>\_s;

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span> }

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span>
shaderNode-\>setShader(shaderName);

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span>
shaderNode-\>setUniformBufferSize(<span class="keyword">sizeof</span>(<span class="keywordtype">float</span>)
\* 48);

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span>

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span>
<span class="keywordflow">if</span> (shouldBeAnimated) {

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span>
shaderNode-\>setTextureChannels(2);

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>
shaderNode-\>setTextureChannels(1);

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span> }

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span>

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span>
<span class="keyword">auto</span> maskColor = !m_color.isValid() \|\|
m_color == Qt::transparent ? (m_selected ?
m_theme-\>highlightedTextColor() : m_theme-\>textColor()) : m_color;

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span>

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>
UniformDataStream stream(shaderNode-\>uniformData());

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span>
stream.skipMatrixOpacity();

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span> stream \<\<
float(m_animValue) <span class="comment">// mix_amount</span>

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span> \<\< (m_active
? 0.7f : 0.0f) <span class="comment">// highlight_amount</span>

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span> \<\<
(isEnabled() ? 0.0f : 1.0f) <span class="comment">//
desaturate_amount</span>

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span> \<\<
ShaderNode::toPremultiplied(maskColor); <span class="comment">//
mask_color</span>

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span>

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span>
shaderNode-\>setTexture(0, m_icon, window(),
QQuickWindow::TextureCanUseAtlas);

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span>

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span>
<span class="keywordflow">if</span> (shouldBeAnimated) {

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span>
shaderNode-\>setTexture(1, m_oldIcon, window(),
QQuickWindow::TextureCanUseAtlas);

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span> }

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span>

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span>
shaderNode-\>setRect(calculateNodeRect());

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span>
shaderNode-\>update();

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span>

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span>
<span class="keywordflow">return</span> shaderNode;

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span>}

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span>

</div>

<div class="line">

<span id="l00245"></span><span class="lineno">
245</span><span class="keywordtype">void</span>
Icon::geometryChange(<span class="keyword">const</span> QRectF
&newGeometry, <span class="keyword">const</span> QRectF &oldGeometry)

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>{

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span>
QQuickItem::geometryChange(newGeometry, oldGeometry);

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span>
<span class="keywordflow">if</span> (newGeometry.size() !=
oldGeometry.size()) {

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span> m_sizeChanged
= <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span>
updatePaintedGeometry();

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span> polish();

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span> }

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span>}

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span>

</div>

<div class="line">

<span id="l00255"></span><span class="lineno">
255</span><span class="keywordtype">void</span>
Icon::handleRedirect(QNetworkReply \*reply)

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span>{

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span>
QNetworkAccessManager \*qnam = reply-\>manager();

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span>
<span class="keywordflow">if</span> (reply-\>error() !=
QNetworkReply::NoError) {

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span> }

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span>
<span class="keyword">const</span> QUrl possibleRedirectUrl =
reply-\>attribute(QNetworkRequest::RedirectionTargetAttribute).toUrl();

</div>

<div class="line">

<span id="l00262"></span><span class="lineno"> 262</span>
<span class="keywordflow">if</span> (!possibleRedirectUrl.isEmpty()) {

</div>

<div class="line">

<span id="l00263"></span><span class="lineno"> 263</span>
<span class="keyword">const</span> QUrl redirectUrl =
reply-\>url().resolved(possibleRedirectUrl);

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span>
<span class="keywordflow">if</span> (redirectUrl == reply-\>url()) {

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span>
<span class="comment">// no infinite redirections thank you very
much</span>

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span>
reply-\>deleteLater();

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span> }

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span>
reply-\>deleteLater();

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span>
QNetworkRequest request(possibleRedirectUrl);

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span>
request.setAttribute(QNetworkRequest::CacheLoadControlAttribute,
QNetworkRequest::PreferCache);

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span> m_networkReply
= qnam-\>get(request);

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span>
connect(m_networkReply.data(), &QNetworkReply::finished,
<span class="keyword">this</span>,
\[<span class="keyword">this</span>\]() {

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span>
handleFinished(m_networkReply);

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span> });

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span> }

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span>}

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span>

</div>

<div class="line">

<span id="l00279"></span><span class="lineno">
279</span><span class="keywordtype">void</span>
Icon::handleFinished(QNetworkReply \*reply)

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span>{

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span>
<span class="keywordflow">if</span> (!reply) {

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span> }

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span>

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span>
reply-\>deleteLater();

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span>
<span class="keywordflow">if</span>
(!reply-\>attribute(QNetworkRequest::RedirectionTargetAttribute).isNull())
{

</div>

<div class="line">

<span id="l00287"></span><span class="lineno"> 287</span>
handleRedirect(reply);

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> 289</span> }

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span>

</div>

<div class="line">

<span id="l00291"></span><span class="lineno"> 291</span> m_loadedImage
= QImage();

</div>

<div class="line">

<span id="l00292"></span><span class="lineno"> 292</span>

</div>

<div class="line">

<span id="l00293"></span><span class="lineno"> 293</span>
<span class="keyword">const</span> QString filename =
reply-\>url().fileName();

</div>

<div class="line">

<span id="l00294"></span><span class="lineno"> 294</span>
<span class="keywordflow">if</span> (!m_loadedImage.load(reply,
filename.mid(filename.indexOf(QLatin1Char(<span class="charliteral">'.'</span>))).toLatin1().constData()))
{

</div>

<div class="line">

<span id="l00295"></span><span class="lineno"> 295</span>
<span class="comment">// broken image from data, inform the user of this
with some useful broken-image thing...</span>

</div>

<div class="line">

<span id="l00296"></span><span class="lineno"> 296</span> m_loadedImage
= iconPixmap(QIcon::fromTheme(m_fallback));

</div>

<div class="line">

<span id="l00297"></span><span class="lineno"> 297</span> }

</div>

<div class="line">

<span id="l00298"></span><span class="lineno"> 298</span>

</div>

<div class="line">

<span id="l00299"></span><span class="lineno"> 299</span> polish();

</div>

<div class="line">

<span id="l00300"></span><span class="lineno"> 300</span>}

</div>

<div class="line">

<span id="l00301"></span><span class="lineno"> 301</span>

</div>

<div class="line">

<span id="l00302"></span><span class="lineno">
302</span><span class="keywordtype">void</span> Icon::updatePolish()

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> 303</span>{

</div>

<div class="line">

<span id="l00304"></span><span class="lineno"> 304</span>
QQuickItem::updatePolish();

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span>

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span>
<span class="keywordflow">if</span> (window()) {

</div>

<div class="line">

<span id="l00307"></span><span class="lineno"> 307</span>
m_devicePixelRatio = window()-\>effectiveDevicePixelRatio();

</div>

<div class="line">

<span id="l00308"></span><span class="lineno"> 308</span> }

</div>

<div class="line">

<span id="l00309"></span><span class="lineno"> 309</span>

</div>

<div class="line">

<span id="l00310"></span><span class="lineno"> 310</span>
<span class="keywordflow">if</span> (m_source.isNull()) {

</div>

<div class="line">

<span id="l00311"></span><span class="lineno"> 311</span>
setStatus(Ready);

</div>

<div class="line">

<span id="l00312"></span><span class="lineno"> 312</span>
updatePaintedGeometry();

</div>

<div class="line">

<span id="l00313"></span><span class="lineno"> 313</span> update();

</div>

<div class="line">

<span id="l00314"></span><span class="lineno"> 314</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00315"></span><span class="lineno"> 315</span> }

</div>

<div class="line">

<span id="l00316"></span><span class="lineno"> 316</span>

</div>

<div class="line">

<span id="l00317"></span><span class="lineno"> 317</span>
<span class="keyword">const</span> QSize itemSize(width(), height());

</div>

<div class="line">

<span id="l00318"></span><span class="lineno"> 318</span>
<span class="keywordflow">if</span> (itemSize.width() != 0 &&
itemSize.height() != 0) {

</div>

<div class="line">

<span id="l00319"></span><span class="lineno"> 319</span>
<span class="keyword">const</span> QSize size = itemSize;

</div>

<div class="line">

<span id="l00320"></span><span class="lineno"> 320</span>

</div>

<div class="line">

<span id="l00321"></span><span class="lineno"> 321</span>
<span class="keywordflow">if</span> (m_animation) {

</div>

<div class="line">

<span id="l00322"></span><span class="lineno"> 322</span>
m_animation-\>stop();

</div>

<div class="line">

<span id="l00323"></span><span class="lineno"> 323</span> m_oldIcon =
m_icon;

</div>

<div class="line">

<span id="l00324"></span><span class="lineno"> 324</span> }

</div>

<div class="line">

<span id="l00325"></span><span class="lineno"> 325</span>

</div>

<div class="line">

<span id="l00326"></span><span class="lineno"> 326</span>
<span class="keywordflow">switch</span> (m_source.userType()) {

</div>

<div class="line">

<span id="l00327"></span><span class="lineno"> 327</span>
<span class="keywordflow">case</span> QMetaType::QPixmap:

</div>

<div class="line">

<span id="l00328"></span><span class="lineno"> 328</span> m_icon =
m_source.value\<QPixmap\>().toImage();

</div>

<div class="line">

<span id="l00329"></span><span class="lineno"> 329</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00330"></span><span class="lineno"> 330</span>
<span class="keywordflow">case</span> QMetaType::QImage:

</div>

<div class="line">

<span id="l00331"></span><span class="lineno"> 331</span> m_icon =
m_source.value\<QImage\>();

</div>

<div class="line">

<span id="l00332"></span><span class="lineno"> 332</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00333"></span><span class="lineno"> 333</span>
<span class="keywordflow">case</span> QMetaType::QBitmap:

</div>

<div class="line">

<span id="l00334"></span><span class="lineno"> 334</span> m_icon =
m_source.value\<QBitmap\>().toImage();

</div>

<div class="line">

<span id="l00335"></span><span class="lineno"> 335</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00336"></span><span class="lineno"> 336</span>
<span class="keywordflow">case</span> QMetaType::QIcon: {

</div>

<div class="line">

<span id="l00337"></span><span class="lineno"> 337</span> m_icon =
iconPixmap(m_source.value\<QIcon\>());

</div>

<div class="line">

<span id="l00338"></span><span class="lineno"> 338</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00339"></span><span class="lineno"> 339</span> }

</div>

<div class="line">

<span id="l00340"></span><span class="lineno"> 340</span>
<span class="keywordflow">case</span> QMetaType::QUrl:

</div>

<div class="line">

<span id="l00341"></span><span class="lineno"> 341</span>
<span class="keywordflow">case</span> QMetaType::QString:

</div>

<div class="line">

<span id="l00342"></span><span class="lineno"> 342</span> m_icon =
findIcon(size);

</div>

<div class="line">

<span id="l00343"></span><span class="lineno"> 343</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00344"></span><span class="lineno"> 344</span>
<span class="keywordflow">case</span> QMetaType::QBrush:

</div>

<div class="line">

<span id="l00345"></span><span class="lineno"> 345</span>
<span class="comment">// todo: fill here too?</span>

</div>

<div class="line">

<span id="l00346"></span><span class="lineno"> 346</span>
<span class="keywordflow">case</span> QMetaType::QColor:

</div>

<div class="line">

<span id="l00347"></span><span class="lineno"> 347</span> m_icon =
QImage(size, QImage::Format_Alpha8);

</div>

<div class="line">

<span id="l00348"></span><span class="lineno"> 348</span>
m_icon.fill(m_source.value\<QColor\>());

</div>

<div class="line">

<span id="l00349"></span><span class="lineno"> 349</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00350"></span><span class="lineno"> 350</span>
<span class="keywordflow">default</span>:

</div>

<div class="line">

<span id="l00351"></span><span class="lineno"> 351</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00352"></span><span class="lineno"> 352</span> }

</div>

<div class="line">

<span id="l00353"></span><span class="lineno"> 353</span>

</div>

<div class="line">

<span id="l00354"></span><span class="lineno"> 354</span>
<span class="keywordflow">if</span> (m_icon.isNull()) {

</div>

<div class="line">

<span id="l00355"></span><span class="lineno"> 355</span> m_icon =
QImage(size, QImage::Format_Alpha8);

</div>

<div class="line">

<span id="l00356"></span><span class="lineno"> 356</span>
m_icon.fill(Qt::transparent);

</div>

<div class="line">

<span id="l00357"></span><span class="lineno"> 357</span> }

</div>

<div class="line">

<span id="l00358"></span><span class="lineno"> 358</span> }

</div>

<div class="line">

<span id="l00359"></span><span class="lineno"> 359</span>

</div>

<div class="line">

<span id="l00360"></span><span class="lineno"> 360</span>
<span class="comment">// don't animate initial setting</span>

</div>

<div class="line">

<span id="l00361"></span><span class="lineno"> 361</span>
<span class="keywordtype">bool</span>
<a href="classIcon.html#a38fa05e936c543597efcdaeb04db1381"
class="code hl_property">animated</a> = m_animated &&
!m_oldIcon.isNull() && !m_sizeChanged && !m_blockNextAnimation &&
!isSoftwareRendering();

</div>

<div class="line">

<span id="l00362"></span><span class="lineno"> 362</span>

</div>

<div class="line">

<span id="l00363"></span><span class="lineno"> 363</span>
<span class="keywordflow">if</span>
(<a href="classIcon.html#a38fa05e936c543597efcdaeb04db1381"
class="code hl_property">animated</a> && m_animation) {

</div>

<div class="line">

<span id="l00364"></span><span class="lineno"> 364</span> m_animValue =
0.0;

</div>

<div class="line">

<span id="l00365"></span><span class="lineno"> 365</span>
m_animation-\>setStartValue((qreal)0);

</div>

<div class="line">

<span id="l00366"></span><span class="lineno"> 366</span>
m_animation-\>setEndValue((qreal)1);

</div>

<div class="line">

<span id="l00367"></span><span class="lineno"> 367</span>
m_animation-\>start();

</div>

<div class="line">

<span id="l00368"></span><span class="lineno"> 368</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00369"></span><span class="lineno"> 369</span>
<span class="keywordflow">if</span> (m_animation) {

</div>

<div class="line">

<span id="l00370"></span><span class="lineno"> 370</span>
m_animation-\>stop();

</div>

<div class="line">

<span id="l00371"></span><span class="lineno"> 371</span> }

</div>

<div class="line">

<span id="l00372"></span><span class="lineno"> 372</span> m_animValue =
1.0;

</div>

<div class="line">

<span id="l00373"></span><span class="lineno"> 373</span>
m_blockNextAnimation = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00374"></span><span class="lineno"> 374</span> }

</div>

<div class="line">

<span id="l00375"></span><span class="lineno"> 375</span>
m_textureChanged = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00376"></span><span class="lineno"> 376</span>
updatePaintedGeometry();

</div>

<div class="line">

<span id="l00377"></span><span class="lineno"> 377</span> update();

</div>

<div class="line">

<span id="l00378"></span><span class="lineno"> 378</span>}

</div>

<div class="line">

<span id="l00379"></span><span class="lineno"> 379</span>

</div>

<div class="line">

<span id="l00380"></span><span class="lineno"> 380</span>QImage
Icon::findIcon(<span class="keyword">const</span> QSize &size)

</div>

<div class="line">

<span id="l00381"></span><span class="lineno"> 381</span>{

</div>

<div class="line">

<span id="l00382"></span><span class="lineno"> 382</span> QImage img;

</div>

<div class="line">

<span id="l00383"></span><span class="lineno"> 383</span> QString
iconSource = m_source.toString();

</div>

<div class="line">

<span id="l00384"></span><span class="lineno"> 384</span>

</div>

<div class="line">

<span id="l00385"></span><span class="lineno"> 385</span>
<span class="keywordflow">if</span>
(iconSource.startsWith(QLatin1String(<span class="stringliteral">"image://"</span>)))
{

</div>

<div class="line">

<span id="l00386"></span><span class="lineno"> 386</span> QUrl
iconUrl(iconSource);

</div>

<div class="line">

<span id="l00387"></span><span class="lineno"> 387</span> QString
iconProviderId = iconUrl.host();

</div>

<div class="line">

<span id="l00388"></span><span class="lineno"> 388</span>
<span class="comment">// QUrl path has the "/" prefix while iconId does
not</span>

</div>

<div class="line">

<span id="l00389"></span><span class="lineno"> 389</span> QString iconId
= iconUrl.path().remove(0, 1);

</div>

<div class="line">

<span id="l00390"></span><span class="lineno"> 390</span>

</div>

<div class="line">

<span id="l00391"></span><span class="lineno"> 391</span> QSize
actualSize;

</div>

<div class="line">

<span id="l00392"></span><span class="lineno"> 392</span>
<span class="keyword">auto</span> engine =
qmlEngine(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00393"></span><span class="lineno"> 393</span>
<span class="keywordflow">if</span> (!engine) {

</div>

<div class="line">

<span id="l00394"></span><span class="lineno"> 394</span>
<span class="keywordflow">return</span> img;

</div>

<div class="line">

<span id="l00395"></span><span class="lineno"> 395</span> }

</div>

<div class="line">

<span id="l00396"></span><span class="lineno"> 396</span>
QQuickImageProvider \*imageProvider =
<span class="keyword">dynamic_cast\<</span>QQuickImageProvider
\*<span class="keyword">\></span>(engine-\>imageProvider(iconProviderId));

</div>

<div class="line">

<span id="l00397"></span><span class="lineno"> 397</span>
<span class="keywordflow">if</span> (!imageProvider) {

</div>

<div class="line">

<span id="l00398"></span><span class="lineno"> 398</span>
<span class="keywordflow">return</span> img;

</div>

<div class="line">

<span id="l00399"></span><span class="lineno"> 399</span> }

</div>

<div class="line">

<span id="l00400"></span><span class="lineno"> 400</span>
<span class="keywordflow">switch</span> (imageProvider-\>imageType()) {

</div>

<div class="line">

<span id="l00401"></span><span class="lineno"> 401</span>
<span class="keywordflow">case</span> QQmlImageProviderBase::Image:

</div>

<div class="line">

<span id="l00402"></span><span class="lineno"> 402</span> img =
imageProvider-\>requestImage(iconId, &actualSize, size);

</div>

<div class="line">

<span id="l00403"></span><span class="lineno"> 403</span>
<span class="keywordflow">if</span> (!img.isNull()) {

</div>

<div class="line">

<span id="l00404"></span><span class="lineno"> 404</span>
setStatus(Ready);

</div>

<div class="line">

<span id="l00405"></span><span class="lineno"> 405</span> }

</div>

<div class="line">

<span id="l00406"></span><span class="lineno"> 406</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00407"></span><span class="lineno"> 407</span>
<span class="keywordflow">case</span> QQmlImageProviderBase::Pixmap:

</div>

<div class="line">

<span id="l00408"></span><span class="lineno"> 408</span> img =
imageProvider-\>requestPixmap(iconId, &actualSize, size).toImage();

</div>

<div class="line">

<span id="l00409"></span><span class="lineno"> 409</span>
<span class="keywordflow">if</span> (!img.isNull()) {

</div>

<div class="line">

<span id="l00410"></span><span class="lineno"> 410</span>
setStatus(Ready);

</div>

<div class="line">

<span id="l00411"></span><span class="lineno"> 411</span> }

</div>

<div class="line">

<span id="l00412"></span><span class="lineno"> 412</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00413"></span><span class="lineno"> 413</span>
<span class="keywordflow">case</span>
QQmlImageProviderBase::ImageResponse: {

</div>

<div class="line">

<span id="l00414"></span><span class="lineno"> 414</span>
<span class="keywordflow">if</span> (!m_loadedImage.isNull()) {

</div>

<div class="line">

<span id="l00415"></span><span class="lineno"> 415</span>
setStatus(Ready);

</div>

<div class="line">

<span id="l00416"></span><span class="lineno"> 416</span>
<span class="keywordflow">return</span> m_loadedImage.scaled(size,
Qt::KeepAspectRatio, smooth() ? Qt::SmoothTransformation :
Qt::FastTransformation);

</div>

<div class="line">

<span id="l00417"></span><span class="lineno"> 417</span> }

</div>

<div class="line">

<span id="l00418"></span><span class="lineno"> 418</span>
QQuickAsyncImageProvider \*provider =
<span class="keyword">dynamic_cast\<</span>QQuickAsyncImageProvider
\*<span class="keyword">\></span>(imageProvider);

</div>

<div class="line">

<span id="l00419"></span><span class="lineno"> 419</span>
<span class="keyword">auto</span> response =
provider-\>requestImageResponse(iconId, size);

</div>

<div class="line">

<span id="l00420"></span><span class="lineno"> 420</span>
connect(response, &QQuickImageResponse::finished,
<span class="keyword">this</span>, \[iconId, response,
<span class="keyword">this</span>\]() {

</div>

<div class="line">

<span id="l00421"></span><span class="lineno"> 421</span>
<span class="keywordflow">if</span> (response-\>errorString().isEmpty())
{

</div>

<div class="line">

<span id="l00422"></span><span class="lineno"> 422</span>
QQuickTextureFactory \*textureFactory = response-\>textureFactory();

</div>

<div class="line">

<span id="l00423"></span><span class="lineno"> 423</span>
<span class="keywordflow">if</span> (textureFactory) {

</div>

<div class="line">

<span id="l00424"></span><span class="lineno"> 424</span> m_loadedImage
= textureFactory-\>image();

</div>

<div class="line">

<span id="l00425"></span><span class="lineno"> 425</span>
<span class="keyword">delete</span> textureFactory;

</div>

<div class="line">

<span id="l00426"></span><span class="lineno"> 426</span> }

</div>

<div class="line">

<span id="l00427"></span><span class="lineno"> 427</span>
<span class="keywordflow">if</span> (m_loadedImage.isNull()) {

</div>

<div class="line">

<span id="l00428"></span><span class="lineno"> 428</span>
<span class="comment">// broken image from data, inform the user of this
with some useful broken-image thing...</span>

</div>

<div class="line">

<span id="l00429"></span><span class="lineno"> 429</span> m_loadedImage
= iconPixmap(QIcon::fromTheme(m_fallback));

</div>

<div class="line">

<span id="l00430"></span><span class="lineno"> 430</span>
setStatus(Error);

</div>

<div class="line">

<span id="l00431"></span><span class="lineno"> 431</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00432"></span><span class="lineno"> 432</span>
setStatus(Ready);

</div>

<div class="line">

<span id="l00433"></span><span class="lineno"> 433</span> }

</div>

<div class="line">

<span id="l00434"></span><span class="lineno"> 434</span> polish();

</div>

<div class="line">

<span id="l00435"></span><span class="lineno"> 435</span> }

</div>

<div class="line">

<span id="l00436"></span><span class="lineno"> 436</span>
response-\>deleteLater();

</div>

<div class="line">

<span id="l00437"></span><span class="lineno"> 437</span> });

</div>

<div class="line">

<span id="l00438"></span><span class="lineno"> 438</span>
<span class="comment">// Temporary icon while we wait for the real image
to load...</span>

</div>

<div class="line">

<span id="l00439"></span><span class="lineno"> 439</span> img =
iconPixmap(QIcon::fromTheme(m_placeholder));

</div>

<div class="line">

<span id="l00440"></span><span class="lineno"> 440</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00441"></span><span class="lineno"> 441</span> }

</div>

<div class="line">

<span id="l00442"></span><span class="lineno"> 442</span>
<span class="keywordflow">case</span> QQmlImageProviderBase::Texture: {

</div>

<div class="line">

<span id="l00443"></span><span class="lineno"> 443</span>
QQuickTextureFactory \*textureFactory =
imageProvider-\>requestTexture(iconId, &actualSize, size);

</div>

<div class="line">

<span id="l00444"></span><span class="lineno"> 444</span>
<span class="keywordflow">if</span> (textureFactory) {

</div>

<div class="line">

<span id="l00445"></span><span class="lineno"> 445</span> img =
textureFactory-\>image();

</div>

<div class="line">

<span id="l00446"></span><span class="lineno"> 446</span> }

</div>

<div class="line">

<span id="l00447"></span><span class="lineno"> 447</span>
<span class="keywordflow">if</span> (img.isNull()) {

</div>

<div class="line">

<span id="l00448"></span><span class="lineno"> 448</span>
<span class="comment">// broken image from data, or the texture factory
wasn't healthy, inform the user of this with some useful broken-image
thing...</span>

</div>

<div class="line">

<span id="l00449"></span><span class="lineno"> 449</span> img =
iconPixmap(QIcon::fromTheme(m_fallback));

</div>

<div class="line">

<span id="l00450"></span><span class="lineno"> 450</span>
setStatus(Error);

</div>

<div class="line">

<span id="l00451"></span><span class="lineno"> 451</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00452"></span><span class="lineno"> 452</span>
setStatus(Ready);

</div>

<div class="line">

<span id="l00453"></span><span class="lineno"> 453</span> }

</div>

<div class="line">

<span id="l00454"></span><span class="lineno"> 454</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00455"></span><span class="lineno"> 455</span> }

</div>

<div class="line">

<span id="l00456"></span><span class="lineno"> 456</span>
<span class="keywordflow">case</span> QQmlImageProviderBase::Invalid:

</div>

<div class="line">

<span id="l00457"></span><span class="lineno"> 457</span>
<span class="comment">// will have to investigate this more</span>

</div>

<div class="line">

<span id="l00458"></span><span class="lineno"> 458</span>
setStatus(Error);

</div>

<div class="line">

<span id="l00459"></span><span class="lineno"> 459</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00460"></span><span class="lineno"> 460</span> }

</div>

<div class="line">

<span id="l00461"></span><span class="lineno"> 461</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span>
(iconSource.startsWith(QLatin1String(<span class="stringliteral">"http://"</span>))
\|\|
iconSource.startsWith(QLatin1String(<span class="stringliteral">"https://"</span>)))
{

</div>

<div class="line">

<span id="l00462"></span><span class="lineno"> 462</span>
<span class="keywordflow">if</span> (!m_loadedImage.isNull()) {

</div>

<div class="line">

<span id="l00463"></span><span class="lineno"> 463</span>
setStatus(Ready);

</div>

<div class="line">

<span id="l00464"></span><span class="lineno"> 464</span>
<span class="keywordflow">return</span> m_loadedImage.scaled(size,
Qt::KeepAspectRatio, smooth() ? Qt::SmoothTransformation :
Qt::FastTransformation);

</div>

<div class="line">

<span id="l00465"></span><span class="lineno"> 465</span> }

</div>

<div class="line">

<span id="l00466"></span><span class="lineno"> 466</span>
<span class="keyword">const</span> <span class="keyword">auto</span> url
= m_source.toUrl();

</div>

<div class="line">

<span id="l00467"></span><span class="lineno"> 467</span> QQmlEngine
\*engine = qmlEngine(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00468"></span><span class="lineno"> 468</span>
QNetworkAccessManager \*qnam;

</div>

<div class="line">

<span id="l00469"></span><span class="lineno"> 469</span>
<span class="keywordflow">if</span> (engine && (qnam =
engine-\>networkAccessManager()) && (!m_networkReply \|\|
m_networkReply-\>url() != url)) {

</div>

<div class="line">

<span id="l00470"></span><span class="lineno"> 470</span>
QNetworkRequest request(url);

</div>

<div class="line">

<span id="l00471"></span><span class="lineno"> 471</span>
request.setAttribute(QNetworkRequest::CacheLoadControlAttribute,
QNetworkRequest::PreferCache);

</div>

<div class="line">

<span id="l00472"></span><span class="lineno"> 472</span> m_networkReply
= qnam-\>get(request);

</div>

<div class="line">

<span id="l00473"></span><span class="lineno"> 473</span>
connect(m_networkReply.data(), &QNetworkReply::finished,
<span class="keyword">this</span>,
\[<span class="keyword">this</span>\]() {

</div>

<div class="line">

<span id="l00474"></span><span class="lineno"> 474</span>
handleFinished(m_networkReply);

</div>

<div class="line">

<span id="l00475"></span><span class="lineno"> 475</span> });

</div>

<div class="line">

<span id="l00476"></span><span class="lineno"> 476</span> }

</div>

<div class="line">

<span id="l00477"></span><span class="lineno"> 477</span>
<span class="comment">// Temporary icon while we wait for the real image
to load...</span>

</div>

<div class="line">

<span id="l00478"></span><span class="lineno"> 478</span> img =
iconPixmap(QIcon::fromTheme(m_placeholder));

</div>

<div class="line">

<span id="l00479"></span><span class="lineno"> 479</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00480"></span><span class="lineno"> 480</span>
<span class="keywordflow">if</span>
(iconSource.startsWith(QLatin1String(<span class="stringliteral">"qrc:/"</span>)))
{

</div>

<div class="line">

<span id="l00481"></span><span class="lineno"> 481</span> iconSource =
iconSource.mid(3);

</div>

<div class="line">

<span id="l00482"></span><span class="lineno"> 482</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span>
(iconSource.startsWith(QLatin1String(<span class="stringliteral">"file:/"</span>)))
{

</div>

<div class="line">

<span id="l00483"></span><span class="lineno"> 483</span> iconSource =
QUrl(iconSource).toLocalFile();

</div>

<div class="line">

<span id="l00484"></span><span class="lineno"> 484</span> }

</div>

<div class="line">

<span id="l00485"></span><span class="lineno"> 485</span>

</div>

<div class="line">

<span id="l00486"></span><span class="lineno"> 486</span>
<span class="keyword">const</span> QIcon icon =
loadFromTheme(iconSource);

</div>

<div class="line">

<span id="l00487"></span><span class="lineno"> 487</span>

</div>

<div class="line">

<span id="l00488"></span><span class="lineno"> 488</span>
<span class="keywordflow">if</span> (!icon.isNull()) {

</div>

<div class="line">

<span id="l00489"></span><span class="lineno"> 489</span> img =
iconPixmap(icon);

</div>

<div class="line">

<span id="l00490"></span><span class="lineno"> 490</span>
setStatus(Ready);

</div>

<div class="line">

<span id="l00491"></span><span class="lineno"> 491</span> }

</div>

<div class="line">

<span id="l00492"></span><span class="lineno"> 492</span> }

</div>

<div class="line">

<span id="l00493"></span><span class="lineno"> 493</span>

</div>

<div class="line">

<span id="l00494"></span><span class="lineno"> 494</span>
<span class="keywordflow">if</span> (!iconSource.isEmpty() &&
img.isNull()) {

</div>

<div class="line">

<span id="l00495"></span><span class="lineno"> 495</span>
setStatus(Error);

</div>

<div class="line">

<span id="l00496"></span><span class="lineno"> 496</span>
<span class="comment">// Qt as of 6.11.1 will try accessing icon files
even when given an empty icon name.</span>

</div>

<div class="line">

<span id="l00497"></span><span class="lineno"> 497</span>
<span class="comment">// Reported upstream:
https://qt-project.atlassian.net/browse/QTBUG-149099</span>

</div>

<div class="line">

<span id="l00498"></span><span class="lineno"> 498</span> img =
m_fallback.isEmpty() ? QImage{} :
iconPixmap(QIcon::fromTheme(m_fallback));

</div>

<div class="line">

<span id="l00499"></span><span class="lineno"> 499</span> }

</div>

<div class="line">

<span id="l00500"></span><span class="lineno"> 500</span>
<span class="keywordflow">return</span> img;

</div>

<div class="line">

<span id="l00501"></span><span class="lineno"> 501</span>}

</div>

<div class="line">

<span id="l00502"></span><span class="lineno"> 502</span>

</div>

<div class="line">

<span id="l00503"></span><span class="lineno"> 503</span>QString
<a href="classIcon.html#a9525b29aa7f0ee6adf5f63903699fe7f"
class="code hl_property">Icon::fallback</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00504"></span><span class="lineno">
504</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00505"></span><span class="lineno"> 505</span>
<span class="keywordflow">return</span> m_fallback;

</div>

<div class="line">

<span id="l00506"></span><span class="lineno"> 506</span>}

</div>

<div class="line">

<span id="l00507"></span><span class="lineno"> 507</span>

</div>

<div class="line">

<span id="l00508"></span><span class="lineno">
508</span><span class="keywordtype">void</span>
Icon::setFallback(<span class="keyword">const</span> QString &fallback)

</div>

<div class="line">

<span id="l00509"></span><span class="lineno"> 509</span>{

</div>

<div class="line">

<span id="l00510"></span><span class="lineno"> 510</span>
<span class="keywordflow">if</span> (m_fallback !=
<a href="classIcon.html#a9525b29aa7f0ee6adf5f63903699fe7f"
class="code hl_property">fallback</a>) {

</div>

<div class="line">

<span id="l00511"></span><span class="lineno"> 511</span> m_fallback =
<a href="classIcon.html#a9525b29aa7f0ee6adf5f63903699fe7f"
class="code hl_property">fallback</a>;

</div>

<div class="line">

<span id="l00512"></span><span class="lineno"> 512</span> Q_EMIT
fallbackChanged(<a href="classIcon.html#a9525b29aa7f0ee6adf5f63903699fe7f"
class="code hl_property">fallback</a>);

</div>

<div class="line">

<span id="l00513"></span><span class="lineno"> 513</span> }

</div>

<div class="line">

<span id="l00514"></span><span class="lineno"> 514</span>}

</div>

<div class="line">

<span id="l00515"></span><span class="lineno"> 515</span>

</div>

<div class="line">

<span id="l00516"></span><span class="lineno"> 516</span>QString
<a href="classIcon.html#a0a6e7f1caffa583a5a29c0a661d9f03a"
class="code hl_property">Icon::placeholder</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00517"></span><span class="lineno">
517</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00518"></span><span class="lineno"> 518</span>
<span class="keywordflow">return</span> m_placeholder;

</div>

<div class="line">

<span id="l00519"></span><span class="lineno"> 519</span>}

</div>

<div class="line">

<span id="l00520"></span><span class="lineno"> 520</span>

</div>

<div class="line">

<span id="l00521"></span><span class="lineno">
521</span><span class="keywordtype">void</span>
Icon::setPlaceholder(<span class="keyword">const</span> QString
&placeholder)

</div>

<div class="line">

<span id="l00522"></span><span class="lineno"> 522</span>{

</div>

<div class="line">

<span id="l00523"></span><span class="lineno"> 523</span>
<span class="keywordflow">if</span> (m_placeholder !=
<a href="classIcon.html#a0a6e7f1caffa583a5a29c0a661d9f03a"
class="code hl_property">placeholder</a>) {

</div>

<div class="line">

<span id="l00524"></span><span class="lineno"> 524</span> m_placeholder
= <a href="classIcon.html#a0a6e7f1caffa583a5a29c0a661d9f03a"
class="code hl_property">placeholder</a>;

</div>

<div class="line">

<span id="l00525"></span><span class="lineno"> 525</span> Q_EMIT
placeholderChanged(<a href="classIcon.html#a0a6e7f1caffa583a5a29c0a661d9f03a"
class="code hl_property">placeholder</a>);

</div>

<div class="line">

<span id="l00526"></span><span class="lineno"> 526</span> }

</div>

<div class="line">

<span id="l00527"></span><span class="lineno"> 527</span>}

</div>

<div class="line">

<span id="l00528"></span><span class="lineno"> 528</span>

</div>

<div class="line">

<span id="l00529"></span><span class="lineno">
529</span><span class="keywordtype">void</span> Icon::setStatus(Status
status)

</div>

<div class="line">

<span id="l00530"></span><span class="lineno"> 530</span>{

</div>

<div class="line">

<span id="l00531"></span><span class="lineno"> 531</span>
<span class="keywordflow">if</span>
(<a href="classIcon.html#a41757d60338b966317b3dde5b206be72"
class="code hl_property">status</a> == m_status) {

</div>

<div class="line">

<span id="l00532"></span><span class="lineno"> 532</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00533"></span><span class="lineno"> 533</span> }

</div>

<div class="line">

<span id="l00534"></span><span class="lineno"> 534</span>

</div>

<div class="line">

<span id="l00535"></span><span class="lineno"> 535</span> m_status =
<a href="classIcon.html#a41757d60338b966317b3dde5b206be72"
class="code hl_property">status</a>;

</div>

<div class="line">

<span id="l00536"></span><span class="lineno"> 536</span> Q_EMIT
statusChanged();

</div>

<div class="line">

<span id="l00537"></span><span class="lineno"> 537</span>}

</div>

<div class="line">

<span id="l00538"></span><span class="lineno"> 538</span>

</div>

<div class="line">

<span id="l00539"></span><span class="lineno">
539</span><a href="classIcon.html#a949ab5c5641c48b09487ac2bdcad0f3c"
class="code hl_enumeration">Icon::Status</a>
<a href="classIcon.html#a41757d60338b966317b3dde5b206be72"
class="code hl_property">Icon::status</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00540"></span><span class="lineno">
540</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00541"></span><span class="lineno"> 541</span>
<span class="keywordflow">return</span> m_status;

</div>

<div class="line">

<span id="l00542"></span><span class="lineno"> 542</span>}

</div>

<div class="line">

<span id="l00543"></span><span class="lineno"> 543</span>

</div>

<div class="line">

<span id="l00544"></span><span class="lineno"> 544</span>qreal
<a href="classIcon.html#a0fdec912437319edf9c7693305d4b25e"
class="code hl_property">Icon::paintedWidth</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00545"></span><span class="lineno">
545</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00546"></span><span class="lineno"> 546</span>
<span class="keywordflow">return</span>
std::round(m_paintedSize.width());

</div>

<div class="line">

<span id="l00547"></span><span class="lineno"> 547</span>}

</div>

<div class="line">

<span id="l00548"></span><span class="lineno"> 548</span>

</div>

<div class="line">

<span id="l00549"></span><span class="lineno"> 549</span>qreal
<a href="classIcon.html#a007f298945e8b551e7c516954a0fc816"
class="code hl_property">Icon::paintedHeight</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00550"></span><span class="lineno">
550</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00551"></span><span class="lineno"> 551</span>
<span class="keywordflow">return</span>
std::round(m_paintedSize.height());

</div>

<div class="line">

<span id="l00552"></span><span class="lineno"> 552</span>}

</div>

<div class="line">

<span id="l00553"></span><span class="lineno"> 553</span>

</div>

<div class="line">

<span id="l00554"></span><span class="lineno"> 554</span>QSize
Icon::iconSizeHint()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00555"></span><span class="lineno">
555</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00556"></span><span class="lineno"> 556</span>
<span class="keywordflow">if</span> (!m_roundToIconSize) {

</div>

<div class="line">

<span id="l00557"></span><span class="lineno"> 557</span>
<span class="keywordflow">return</span> QSize(width(), height());

</div>

<div class="line">

<span id="l00558"></span><span class="lineno"> 558</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (m_units) {

</div>

<div class="line">

<span id="l00559"></span><span class="lineno"> 559</span>
<span class="keywordflow">return</span>
QSize(m_units-\>iconSizes()-\>roundedIconSize(std::min(width(),
height())), m_units-\>iconSizes()-\>roundedIconSize(std::min(width(),
height())));

</div>

<div class="line">

<span id="l00560"></span><span class="lineno"> 560</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00561"></span><span class="lineno"> 561</span>
<span class="keywordflow">return</span> QSize(std::min(width(),
height()), std::min(width(), height()));

</div>

<div class="line">

<span id="l00562"></span><span class="lineno"> 562</span> }

</div>

<div class="line">

<span id="l00563"></span><span class="lineno"> 563</span>}

</div>

<div class="line">

<span id="l00564"></span><span class="lineno"> 564</span>

</div>

<div class="line">

<span id="l00565"></span><span class="lineno"> 565</span>QImage
Icon::iconPixmap(<span class="keyword">const</span> QIcon
&icon)<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00566"></span><span class="lineno">
566</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00567"></span><span class="lineno"> 567</span>
<span class="keyword">const</span> QSize actualSize =
icon.actualSize(iconSizeHint());

</div>

<div class="line">

<span id="l00568"></span><span class="lineno"> 568</span> QIcon
sourceIcon = icon;

</div>

<div class="line">

<span id="l00569"></span><span class="lineno"> 569</span>

</div>

<div class="line">

<span id="l00570"></span><span class="lineno"> 570</span>
<span class="comment">// if we have a non-default theme we need to load
the icon with</span>

</div>

<div class="line">

<span id="l00571"></span><span class="lineno"> 571</span>
<span class="comment">// the right colors</span>

</div>

<div class="line">

<span id="l00572"></span><span class="lineno"> 572</span>
<span class="keyword">const</span> QQmlEngine \*engine =
qmlEngine(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00573"></span><span class="lineno"> 573</span>
<span class="keywordflow">if</span> (engine &&
!engine-\>property(<span class="stringliteral">"\_kirigamiTheme"</span>).toString().isEmpty())
{

</div>

<div class="line">

<span id="l00574"></span><span class="lineno"> 574</span>
<span class="keyword">const</span> QString iconName = icon.name();

</div>

<div class="line">

<span id="l00575"></span><span class="lineno"> 575</span>
<span class="keywordflow">if</span> (!iconName.isEmpty() &&
QIcon::hasThemeIcon(iconName)) {

</div>

<div class="line">

<span id="l00576"></span><span class="lineno"> 576</span> sourceIcon =
loadFromTheme(iconName);

</div>

<div class="line">

<span id="l00577"></span><span class="lineno"> 577</span> }

</div>

<div class="line">

<span id="l00578"></span><span class="lineno"> 578</span> }

</div>

<div class="line">

<span id="l00579"></span><span class="lineno"> 579</span>

</div>

<div class="line">

<span id="l00580"></span><span class="lineno"> 580</span>
<span class="keyword">auto</span> mode = QIcon::Mode::Normal;

</div>

<div class="line">

<span id="l00581"></span><span class="lineno"> 581</span>
<span class="keywordflow">if</span> (isSoftwareRendering()) {

</div>

<div class="line">

<span id="l00582"></span><span class="lineno"> 582</span>
<span class="keywordflow">if</span> (!isEnabled()) {

</div>

<div class="line">

<span id="l00583"></span><span class="lineno"> 583</span> mode =
QIcon::Mode::Disabled;

</div>

<div class="line">

<span id="l00584"></span><span class="lineno"> 584</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (m_active) {

</div>

<div class="line">

<span id="l00585"></span><span class="lineno"> 585</span> mode =
QIcon::Mode::Active;

</div>

<div class="line">

<span id="l00586"></span><span class="lineno"> 586</span> }

</div>

<div class="line">

<span id="l00587"></span><span class="lineno"> 587</span> }

</div>

<div class="line">

<span id="l00588"></span><span class="lineno"> 588</span>
<span class="keywordflow">return</span> sourceIcon.pixmap(actualSize,
m_devicePixelRatio, mode, QIcon::On).toImage();

</div>

<div class="line">

<span id="l00589"></span><span class="lineno"> 589</span>}

</div>

<div class="line">

<span id="l00590"></span><span class="lineno"> 590</span>

</div>

<div class="line">

<span id="l00591"></span><span class="lineno"> 591</span>QIcon
Icon::loadFromTheme(<span class="keyword">const</span> QString
&iconName)<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00592"></span><span class="lineno">
592</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00593"></span><span class="lineno"> 593</span>
<span class="keyword">const</span> QColor tintColor = !m_color.isValid()
\|\| m_color == Qt::transparent ? (m_selected ?
m_theme-\>highlightedTextColor() : m_theme-\>textColor()) : m_color;

</div>

<div class="line">

<span id="l00594"></span><span class="lineno"> 594</span>
<span class="keywordflow">return</span>
m_theme-\>iconFromTheme(iconName, tintColor);

</div>

<div class="line">

<span id="l00595"></span><span class="lineno"> 595</span>}

</div>

<div class="line">

<span id="l00596"></span><span class="lineno"> 596</span>

</div>

<div class="line">

<span id="l00597"></span><span class="lineno">
597</span><span class="keywordtype">void</span>
Icon::updatePaintedGeometry()

</div>

<div class="line">

<span id="l00598"></span><span class="lineno"> 598</span>{

</div>

<div class="line">

<span id="l00599"></span><span class="lineno"> 599</span> QSizeF
newSize;

</div>

<div class="line">

<span id="l00600"></span><span class="lineno"> 600</span>
<span class="keywordflow">if</span> (!m_icon.width() \|\|
!m_icon.height()) {

</div>

<div class="line">

<span id="l00601"></span><span class="lineno"> 601</span> newSize = {0,
0};

</div>

<div class="line">

<span id="l00602"></span><span class="lineno"> 602</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00603"></span><span class="lineno"> 603</span> qreal
roundedWidth = m_units ?
m_units-\>iconSizes()-\>roundedIconSize(std::min(width(), height())) :
32;

</div>

<div class="line">

<span id="l00604"></span><span class="lineno"> 604</span> roundedWidth =
std::round(roundedWidth \* m_devicePixelRatio) / m_devicePixelRatio;

</div>

<div class="line">

<span id="l00605"></span><span class="lineno"> 605</span>

</div>

<div class="line">

<span id="l00606"></span><span class="lineno"> 606</span>
<span class="keywordflow">if</span> (QSizeF roundedSize(roundedWidth,
roundedWidth); size() == roundedSize) {

</div>

<div class="line">

<span id="l00607"></span><span class="lineno"> 607</span> m_paintedSize
= roundedSize;

</div>

<div class="line">

<span id="l00608"></span><span class="lineno"> 608</span>
m_textureChanged = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00609"></span><span class="lineno"> 609</span> update();

</div>

<div class="line">

<span id="l00610"></span><span class="lineno"> 610</span> Q_EMIT
paintedAreaChanged();

</div>

<div class="line">

<span id="l00611"></span><span class="lineno"> 611</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00612"></span><span class="lineno"> 612</span> }

</div>

<div class="line">

<span id="l00613"></span><span class="lineno"> 613</span>
<span class="keywordflow">if</span> (m_roundToIconSize && m_units) {

</div>

<div class="line">

<span id="l00614"></span><span class="lineno"> 614</span>
<span class="keywordflow">if</span> (m_icon.width() \> m_icon.height())
{

</div>

<div class="line">

<span id="l00615"></span><span class="lineno"> 615</span>
<span class="comment">// landscape image</span>

</div>

<div class="line">

<span id="l00616"></span><span class="lineno"> 616</span> newSize =
QSizeF(roundedWidth, m_icon.height() \* (roundedWidth /
<span class="keyword">static_cast\<</span>qreal<span class="keyword">\></span>(m_icon.width())));

</div>

<div class="line">

<span id="l00617"></span><span class="lineno"> 617</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (m_icon.height() \> m_icon.width())
{

</div>

<div class="line">

<span id="l00618"></span><span class="lineno"> 618</span>
<span class="comment">// portrait image</span>

</div>

<div class="line">

<span id="l00619"></span><span class="lineno"> 619</span> newSize =
QSizeF(m_icon.width() \* (roundedWidth /
<span class="keyword">static_cast\<</span>qreal<span class="keyword">\></span>(m_icon.height())),
roundedWidth);

</div>

<div class="line">

<span id="l00620"></span><span class="lineno"> 620</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00621"></span><span class="lineno"> 621</span> newSize =
QSizeF(roundedWidth, roundedWidth);

</div>

<div class="line">

<span id="l00622"></span><span class="lineno"> 622</span> }

</div>

<div class="line">

<span id="l00623"></span><span class="lineno"> 623</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00624"></span><span class="lineno"> 624</span>
<span class="keyword">const</span> QSizeF iconPixSize(m_icon.width() /
m_devicePixelRatio, m_icon.height() / m_devicePixelRatio);

</div>

<div class="line">

<span id="l00625"></span><span class="lineno"> 625</span>

</div>

<div class="line">

<span id="l00626"></span><span class="lineno"> 626</span>
<span class="keyword">const</span> qreal w = widthValid() ? width() :
iconPixSize.width();

</div>

<div class="line">

<span id="l00627"></span><span class="lineno"> 627</span>
<span class="keyword">const</span> qreal widthScale = w /
iconPixSize.width();

</div>

<div class="line">

<span id="l00628"></span><span class="lineno"> 628</span>
<span class="keyword">const</span> qreal h = heightValid() ? height() :
iconPixSize.height();

</div>

<div class="line">

<span id="l00629"></span><span class="lineno"> 629</span>
<span class="keyword">const</span> qreal heightScale = h /
iconPixSize.height();

</div>

<div class="line">

<span id="l00630"></span><span class="lineno"> 630</span>

</div>

<div class="line">

<span id="l00631"></span><span class="lineno"> 631</span>
<span class="keywordflow">if</span> (widthScale \<= heightScale) {

</div>

<div class="line">

<span id="l00632"></span><span class="lineno"> 632</span> newSize =
QSizeF(w, widthScale \* iconPixSize.height());

</div>

<div class="line">

<span id="l00633"></span><span class="lineno"> 633</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (heightScale \< widthScale) {

</div>

<div class="line">

<span id="l00634"></span><span class="lineno"> 634</span> newSize =
QSizeF(heightScale \* iconPixSize.width(), h);

</div>

<div class="line">

<span id="l00635"></span><span class="lineno"> 635</span> }

</div>

<div class="line">

<span id="l00636"></span><span class="lineno"> 636</span>
<span class="comment">// Snap to whole device pixels so the texture
stays crisp at fractional DPR.</span>

</div>

<div class="line">

<span id="l00637"></span><span class="lineno"> 637</span> newSize =
QSizeF(std::round(newSize.width() \* m_devicePixelRatio) /
m_devicePixelRatio,

</div>

<div class="line">

<span id="l00638"></span><span class="lineno"> 638</span>
std::round(newSize.height() \* m_devicePixelRatio) /
m_devicePixelRatio);

</div>

<div class="line">

<span id="l00639"></span><span class="lineno"> 639</span> }

</div>

<div class="line">

<span id="l00640"></span><span class="lineno"> 640</span> }

</div>

<div class="line">

<span id="l00641"></span><span class="lineno"> 641</span>
<span class="keywordflow">if</span> (newSize != m_paintedSize) {

</div>

<div class="line">

<span id="l00642"></span><span class="lineno"> 642</span> m_paintedSize
= newSize;

</div>

<div class="line">

<span id="l00643"></span><span class="lineno"> 643</span>
m_textureChanged = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00644"></span><span class="lineno"> 644</span> update();

</div>

<div class="line">

<span id="l00645"></span><span class="lineno"> 645</span> Q_EMIT
paintedAreaChanged();

</div>

<div class="line">

<span id="l00646"></span><span class="lineno"> 646</span> }

</div>

<div class="line">

<span id="l00647"></span><span class="lineno"> 647</span>}

</div>

<div class="line">

<span id="l00648"></span><span class="lineno"> 648</span>

</div>

<div class="line">

<span id="l00649"></span><span class="lineno">
649</span><span class="keywordtype">bool</span>
Icon::isAnimated()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00650"></span><span class="lineno">
650</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00651"></span><span class="lineno"> 651</span>
<span class="keywordflow">return</span> m_animated;

</div>

<div class="line">

<span id="l00652"></span><span class="lineno"> 652</span>}

</div>

<div class="line">

<span id="l00653"></span><span class="lineno"> 653</span>

</div>

<div class="line">

<span id="l00654"></span><span class="lineno">
654</span><span class="keywordtype">void</span>
Icon::setAnimated(<span class="keywordtype">bool</span> animated)

</div>

<div class="line">

<span id="l00655"></span><span class="lineno"> 655</span>{

</div>

<div class="line">

<span id="l00656"></span><span class="lineno"> 656</span>
<span class="keywordflow">if</span> (m_animated ==
<a href="classIcon.html#a38fa05e936c543597efcdaeb04db1381"
class="code hl_property">animated</a>) {

</div>

<div class="line">

<span id="l00657"></span><span class="lineno"> 657</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00658"></span><span class="lineno"> 658</span> }

</div>

<div class="line">

<span id="l00659"></span><span class="lineno"> 659</span>

</div>

<div class="line">

<span id="l00660"></span><span class="lineno"> 660</span> m_animated =
<a href="classIcon.html#a38fa05e936c543597efcdaeb04db1381"
class="code hl_property">animated</a>;

</div>

<div class="line">

<span id="l00661"></span><span class="lineno"> 661</span> Q_EMIT
animatedChanged();

</div>

<div class="line">

<span id="l00662"></span><span class="lineno"> 662</span>}

</div>

<div class="line">

<span id="l00663"></span><span class="lineno"> 663</span>

</div>

<div class="line">

<span id="l00664"></span><span class="lineno">
664</span><span class="keywordtype">bool</span>
<a href="classIcon.html#a56afdcea56b5901ed3bd730cc26035b1"
class="code hl_property">Icon::roundToIconSize</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00665"></span><span class="lineno">
665</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00666"></span><span class="lineno"> 666</span>
<span class="keywordflow">return</span> m_roundToIconSize;

</div>

<div class="line">

<span id="l00667"></span><span class="lineno"> 667</span>}

</div>

<div class="line">

<span id="l00668"></span><span class="lineno"> 668</span>

</div>

<div class="line">

<span id="l00669"></span><span class="lineno">
669</span><span class="keywordtype">void</span>
Icon::setRoundToIconSize(<span class="keywordtype">bool</span>
roundToIconSize)

</div>

<div class="line">

<span id="l00670"></span><span class="lineno"> 670</span>{

</div>

<div class="line">

<span id="l00671"></span><span class="lineno"> 671</span>
<span class="keywordflow">if</span> (m_roundToIconSize ==
<a href="classIcon.html#a56afdcea56b5901ed3bd730cc26035b1"
class="code hl_property">roundToIconSize</a>) {

</div>

<div class="line">

<span id="l00672"></span><span class="lineno"> 672</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00673"></span><span class="lineno"> 673</span> }

</div>

<div class="line">

<span id="l00674"></span><span class="lineno"> 674</span>

</div>

<div class="line">

<span id="l00675"></span><span class="lineno"> 675</span>
<span class="keyword">const</span> QSizeF oldPaintedSize =
m_paintedSize;

</div>

<div class="line">

<span id="l00676"></span><span class="lineno"> 676</span>

</div>

<div class="line">

<span id="l00677"></span><span class="lineno"> 677</span>
m_roundToIconSize =
<a href="classIcon.html#a56afdcea56b5901ed3bd730cc26035b1"
class="code hl_property">roundToIconSize</a>;

</div>

<div class="line">

<span id="l00678"></span><span class="lineno"> 678</span> Q_EMIT
roundToIconSizeChanged();

</div>

<div class="line">

<span id="l00679"></span><span class="lineno"> 679</span>

</div>

<div class="line">

<span id="l00680"></span><span class="lineno"> 680</span>
updatePaintedGeometry();

</div>

<div class="line">

<span id="l00681"></span><span class="lineno"> 681</span>
<span class="keywordflow">if</span> (oldPaintedSize != m_paintedSize) {

</div>

<div class="line">

<span id="l00682"></span><span class="lineno"> 682</span> Q_EMIT
paintedAreaChanged();

</div>

<div class="line">

<span id="l00683"></span><span class="lineno"> 683</span>
m_textureChanged = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00684"></span><span class="lineno"> 684</span> update();

</div>

<div class="line">

<span id="l00685"></span><span class="lineno"> 685</span> }

</div>

<div class="line">

<span id="l00686"></span><span class="lineno"> 686</span>}

</div>

<div class="line">

<span id="l00687"></span><span class="lineno"> 687</span>

</div>

<div class="line">

<span id="l00688"></span><span class="lineno">
688</span><span class="keywordtype">void</span>
Icon::itemChange(QQuickItem::ItemChange change,
<span class="keyword">const</span> QQuickItem::ItemChangeData &value)

</div>

<div class="line">

<span id="l00689"></span><span class="lineno"> 689</span>{

</div>

<div class="line">

<span id="l00690"></span><span class="lineno"> 690</span>
<span class="keywordflow">if</span> (change ==
QQuickItem::ItemDevicePixelRatioHasChanged) {

</div>

<div class="line">

<span id="l00691"></span><span class="lineno"> 691</span>
m_blockNextAnimation = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00692"></span><span class="lineno"> 692</span>
<span class="keywordflow">if</span> (window()) {

</div>

<div class="line">

<span id="l00693"></span><span class="lineno"> 693</span>
m_devicePixelRatio = window()-\>effectiveDevicePixelRatio();

</div>

<div class="line">

<span id="l00694"></span><span class="lineno"> 694</span> }

</div>

<div class="line">

<span id="l00695"></span><span class="lineno"> 695</span> polish();

</div>

<div class="line">

<span id="l00696"></span><span class="lineno"> 696</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (change ==
QQuickItem::ItemSceneChange) {

</div>

<div class="line">

<span id="l00697"></span><span class="lineno"> 697</span>
<span class="keywordflow">if</span> (m_window) {

</div>

<div class="line">

<span id="l00698"></span><span class="lineno"> 698</span>
disconnect(m_window.data(), &QWindow::visibleChanged,
<span class="keyword">this</span>, &Icon::windowVisibleChanged);

</div>

<div class="line">

<span id="l00699"></span><span class="lineno"> 699</span> }

</div>

<div class="line">

<span id="l00700"></span><span class="lineno"> 700</span> m_window =
value.window;

</div>

<div class="line">

<span id="l00701"></span><span class="lineno"> 701</span>
<span class="keywordflow">if</span> (m_window) {

</div>

<div class="line">

<span id="l00702"></span><span class="lineno"> 702</span>
connect(m_window.data(), &QWindow::visibleChanged,
<span class="keyword">this</span>, &Icon::windowVisibleChanged);

</div>

<div class="line">

<span id="l00703"></span><span class="lineno"> 703</span>
m_devicePixelRatio = m_window-\>effectiveDevicePixelRatio();

</div>

<div class="line">

<span id="l00704"></span><span class="lineno"> 704</span> }

</div>

<div class="line">

<span id="l00705"></span><span class="lineno"> 705</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (change == ItemVisibleHasChanged &&
value.boolValue) {

</div>

<div class="line">

<span id="l00706"></span><span class="lineno"> 706</span>
m_blockNextAnimation = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00707"></span><span class="lineno"> 707</span> }

</div>

<div class="line">

<span id="l00708"></span><span class="lineno"> 708</span>
QQuickItem::itemChange(change, value);

</div>

<div class="line">

<span id="l00709"></span><span class="lineno"> 709</span>}

</div>

<div class="line">

<span id="l00710"></span><span class="lineno"> 710</span>

</div>

<div class="line">

<span id="l00711"></span><span class="lineno">
711</span><span class="keywordtype">void</span>
Icon::valueChanged(<span class="keyword">const</span> QVariant &value)

</div>

<div class="line">

<span id="l00712"></span><span class="lineno"> 712</span>{

</div>

<div class="line">

<span id="l00713"></span><span class="lineno"> 713</span> m_animValue =
value.toReal();

</div>

<div class="line">

<span id="l00714"></span><span class="lineno"> 714</span> update();

</div>

<div class="line">

<span id="l00715"></span><span class="lineno"> 715</span>}

</div>

<div class="line">

<span id="l00716"></span><span class="lineno"> 716</span>

</div>

<div class="line">

<span id="l00717"></span><span class="lineno">
717</span><span class="keywordtype">void</span>
Icon::windowVisibleChanged(<span class="keywordtype">bool</span>
visible)

</div>

<div class="line">

<span id="l00718"></span><span class="lineno"> 718</span>{

</div>

<div class="line">

<span id="l00719"></span><span class="lineno"> 719</span>
<span class="keywordflow">if</span> (visible) {

</div>

<div class="line">

<span id="l00720"></span><span class="lineno"> 720</span>
m_blockNextAnimation = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00721"></span><span class="lineno"> 721</span> }

</div>

<div class="line">

<span id="l00722"></span><span class="lineno"> 722</span>}

</div>

<div class="line">

<span id="l00723"></span><span class="lineno"> 723</span>

</div>

<div class="line">

<span id="l00724"></span><span class="lineno"> 724</span>QRectF
Icon::calculateNodeRect()

</div>

<div class="line">

<span id="l00725"></span><span class="lineno"> 725</span>{

</div>

<div class="line">

<span id="l00726"></span><span class="lineno"> 726</span>
<span class="comment">// m_paintedSize should have the correct size for
painting the icon already.</span>

</div>

<div class="line">

<span id="l00727"></span><span class="lineno"> 727</span>
<span class="comment">// So we just need to make sure the node is
centered.</span>

</div>

<div class="line">

<span id="l00728"></span><span class="lineno"> 728</span>
<span class="keyword">auto</span> position = QPointF{(width() -
m_paintedSize.width()) / 2.0, (height() - m_paintedSize.height()) /
2.0};

</div>

<div class="line">

<span id="l00729"></span><span class="lineno"> 729</span>
position.setX(std::round(position.x() \* m_devicePixelRatio) /
m_devicePixelRatio);

</div>

<div class="line">

<span id="l00730"></span><span class="lineno"> 730</span>
position.setY(std::round(position.y() \* m_devicePixelRatio) /
m_devicePixelRatio);

</div>

<div class="line">

<span id="l00731"></span><span class="lineno"> 731</span>
<span class="keywordflow">return</span> QRectF{position, m_paintedSize};

</div>

<div class="line">

<span id="l00732"></span><span class="lineno"> 732</span>}

</div>

<div class="line">

<span id="l00733"></span><span class="lineno"> 733</span>

</div>

<div class="line">

<span id="l00734"></span><span class="lineno">
734</span><span class="keywordtype">bool</span>
Icon::isSoftwareRendering()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00735"></span><span class="lineno">
735</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00736"></span><span class="lineno"> 736</span>
<span class="keywordflow">return</span> window() &&
window()-\>rendererInterface()-\>graphicsApi() ==
QSGRendererInterface::Software;

</div>

<div class="line">

<span id="l00737"></span><span class="lineno"> 737</span>}

</div>

<div class="line">

<span id="l00738"></span><span class="lineno"> 738</span>

</div>

<div class="line">

<span id="l00739"></span><span class="lineno">
739</span><span class="preprocessor">\#include "moc_icon.cpp"</span>

</div>

<div id="aclassIcon_html_a007f298945e8b551e7c516954a0fc816" class="ttc">

<div class="ttname">

[Icon::paintedHeight](classIcon.html#a007f298945e8b551e7c516954a0fc816)

</div>

<div class="ttdeci">

qreal paintedHeight

</div>

<div class="ttdef">

**Definition** [icon.h:204](icon_8h_source.html#l00204)

</div>

</div>

<div id="aclassIcon_html_a0a6e7f1caffa583a5a29c0a661d9f03a" class="ttc">

<div class="ttname">

[Icon::placeholder](classIcon.html#a0a6e7f1caffa583a5a29c0a661d9f03a)

</div>

<div class="ttdeci">

QString placeholder

</div>

<div class="ttdef">

**Definition** [icon.h:105](icon_8h_source.html#l00105)

</div>

</div>

<div id="aclassIcon_html_a0fdec912437319edf9c7693305d4b25e" class="ttc">

<div class="ttname">

[Icon::paintedWidth](classIcon.html#a0fdec912437319edf9c7693305d4b25e)

</div>

<div class="ttdeci">

qreal paintedWidth

</div>

<div class="ttdef">

**Definition** [icon.h:194](icon_8h_source.html#l00194)

</div>

</div>

<div id="aclassIcon_html_a22d2a1dc1aeef0924aa27bfacbce8acc" class="ttc">

<div class="ttname">

[Icon::selected](classIcon.html#a22d2a1dc1aeef0924aa27bfacbce8acc)

</div>

<div class="ttdeci">

bool selected

</div>

<div class="ttdef">

**Definition** [icon.h:149](icon_8h_source.html#l00149)

</div>

</div>

<div id="aclassIcon_html_a27777e5a978928712cf0608f42ab4922" class="ttc">

<div class="ttname">

[Icon::valid](classIcon.html#a27777e5a978928712cf0608f42ab4922)

</div>

<div class="ttdeci">

bool valid

</div>

<div class="ttdef">

**Definition** [icon.h:131](icon_8h_source.html#l00131)

</div>

</div>

<div id="aclassIcon_html_a38fa05e936c543597efcdaeb04db1381" class="ttc">

<div class="ttname">

[Icon::animated](classIcon.html#a38fa05e936c543597efcdaeb04db1381)

</div>

<div class="ttdeci">

bool animated

</div>

<div class="ttdef">

**Definition** [icon.h:211](icon_8h_source.html#l00211)

</div>

</div>

<div id="aclassIcon_html_a3d2456bbe8dd3ff3b43b4637591b6ed5" class="ttc">

<div class="ttname">

[Icon::color](classIcon.html#a3d2456bbe8dd3ff3b43b4637591b6ed5)

</div>

<div class="ttdeci">

QColor color

</div>

<div class="ttdef">

**Definition** [icon.h:172](icon_8h_source.html#l00172)

</div>

</div>

<div id="aclassIcon_html_a41757d60338b966317b3dde5b206be72" class="ttc">

<div class="ttname">

[Icon::status](classIcon.html#a41757d60338b966317b3dde5b206be72)

</div>

<div class="ttdeci">

Icon::Status status

</div>

<div class="ttdef">

**Definition** [icon.h:184](icon_8h_source.html#l00184)

</div>

</div>

<div id="aclassIcon_html_a56afdcea56b5901ed3bd730cc26035b1" class="ttc">

<div class="ttname">

[Icon::roundToIconSize](classIcon.html#a56afdcea56b5901ed3bd730cc26035b1)

</div>

<div class="ttdeci">

bool roundToIconSize

</div>

<div class="ttdef">

**Definition** [icon.h:220](icon_8h_source.html#l00220)

</div>

</div>

<div id="aclassIcon_html_a949ab5c5641c48b09487ac2bdcad0f3c" class="ttc">

<div class="ttname">

[Icon::Status](classIcon.html#a949ab5c5641c48b09487ac2bdcad0f3c)

</div>

<div class="ttdeci">

Status

</div>

<div class="ttdef">

**Definition** [icon.h:229](icon_8h_source.html#l00229)

</div>

</div>

<div id="aclassIcon_html_a9525b29aa7f0ee6adf5f63903699fe7f" class="ttc">

<div class="ttname">

[Icon::fallback](classIcon.html#a9525b29aa7f0ee6adf5f63903699fe7f)

</div>

<div class="ttdeci">

QString fallback

</div>

<div class="ttdef">

**Definition** [icon.h:90](icon_8h_source.html#l00090)

</div>

</div>

<div id="aclassIcon_html_aa76e1b8613ecdacadcdd827c53c480f1" class="ttc">

<div class="ttname">

[Icon::source](classIcon.html#aa76e1b8613ecdacadcdd827c53c480f1)

</div>

<div class="ttdeci">

QML_ELEMENTQVariant source

</div>

<div class="ttdef">

**Definition** [icon.h:78](icon_8h_source.html#l00078)

</div>

</div>

<div id="aclassIcon_html_acf5e18082b024de1066463419cd5ec68" class="ttc">

<div class="ttname">

[Icon::isMask](classIcon.html#acf5e18082b024de1066463419cd5ec68)

</div>

<div class="ttdeci">

bool isMask

</div>

<div class="ttdef">

**Definition** [icon.h:162](icon_8h_source.html#l00162)

</div>

</div>

<div id="aclassIcon_html_ad8aa9fec7250d7b1cb731a0393e5a30a" class="ttc">

<div class="ttname">

[Icon::active](classIcon.html#ad8aa9fec7250d7b1cb731a0393e5a30a)

</div>

<div class="ttdeci">

bool active

</div>

<div class="ttdef">

**Definition** [icon.h:124](icon_8h_source.html#l00124)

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
