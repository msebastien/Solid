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

units.cpp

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2020 Jonah
Brüchert \<jbb@kaidan.im\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment"> \* SPDX-FileCopyrightText: 2015 Marco
Martin \<mart@kde.org\></span>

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
8</span><span class="preprocessor">\#include "units.h"</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QFont\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<QFontMetrics\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include \<QGuiApplication\></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="preprocessor">\#include \<QQmlComponent\></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="preprocessor">\#include \<QQuickStyle\></span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="preprocessor">\#include \<QStyleHints\></span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="preprocessor">\#include \<chrono\></span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="preprocessor">\#include \<cmath\></span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="preprocessor">\#include
"kirigamiplatform_logging.h"</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="preprocessor">\#include
"platformpluginfactory.h"</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="keyword">namespace </span>Kirigami

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>{

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="keyword">namespace </span>Platform

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>{

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="keyword">class </span>UnitsPrivate

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>{

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>
Q_DISABLE_COPY(UnitsPrivate)

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>
<span class="keyword">explicit</span> UnitsPrivate(Units \*units)

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>
<span class="comment">// Cache font so we don't have to go through
QVariant and property every time</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> :
fontMetrics(QFontMetricsF(QGuiApplication::font()))

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> , gridUnit(18)

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> ,
smallSpacing(4)

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span> ,
mediumSpacing(6)

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> ,
largeSpacing(8)

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span> ,
veryLongDuration(400)

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span> ,
longDuration(200)

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> ,
shortDuration(100)

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> ,
veryShortDuration(50)

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> ,
humanMoment(2000)

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> ,
toolTipDelay(700)

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span> ,
cornerRadius(5)

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span> , iconSizes(new
IconSizes(units))

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> {

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> }

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
<span class="comment">// Font metrics used for Units.</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
<span class="comment">// TextMetrics uses QFontMetricsF internally, so
this should do the same</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span> QFontMetricsF
fontMetrics;

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
<span class="comment">// units</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>
<span class="keywordtype">int</span> gridUnit;

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
<span class="keywordtype">int</span> smallSpacing;

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>
<span class="keywordtype">int</span> mediumSpacing;

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
<span class="keywordtype">int</span> largeSpacing;

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>
<span class="comment">// durations</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
<span class="keywordtype">int</span> veryLongDuration;

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>
<span class="keywordtype">int</span> longDuration;

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>
<span class="keywordtype">int</span> shortDuration;

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>
<span class="keywordtype">int</span> veryShortDuration;

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>
<span class="keywordtype">int</span> humanMoment;

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
<span class="keywordtype">int</span> toolTipDelay;

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> qreal
cornerRadius;

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> IconSizes
\*<span class="keyword">const</span> iconSizes;

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>
<span class="comment">// To prevent overriding custom set units if the
font changes</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>
<span class="keywordtype">bool</span> customUnitsSet =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>};

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>Units::~Units()
= <span class="keywordflow">default</span>;

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span>Units::Units(QObject \*parent)

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> :
QObject(parent)

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> ,
d(std::make_unique\<UnitsPrivate\>(this))

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>{

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>
qGuiApp-\>installEventFilter(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>}

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="keywordtype">int</span>
Units::gridUnit()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>
<span class="keywordflow">return</span> d-\>gridUnit;

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>}

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="keywordtype">void</span>
Units::setGridUnit(<span class="keywordtype">int</span> size)

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>{

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>
<span class="keywordflow">if</span> (d-\>gridUnit == size) {

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> }

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> d-\>gridUnit =
size;

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>
d-\>customUnitsSet = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span> Q_EMIT
gridUnitChanged();

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>}

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="keywordtype">int</span>
Units::smallSpacing()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>
<span class="keywordflow">return</span> d-\>smallSpacing;

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>}

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="keywordtype">void</span>
Units::setSmallSpacing(<span class="keywordtype">int</span> size)

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>{

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
<span class="keywordflow">if</span> (d-\>smallSpacing == size) {

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span> }

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>
d-\>smallSpacing = size;

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
d-\>customUnitsSet = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span> Q_EMIT
smallSpacingChanged();

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>}

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="keywordtype">int</span>
Units::mediumSpacing()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>
<span class="keywordflow">return</span> d-\>mediumSpacing;

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>}

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span><span class="keywordtype">void</span>
Units::setMediumSpacing(<span class="keywordtype">int</span> size)

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>{

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>
<span class="keywordflow">if</span> (d-\>mediumSpacing == size) {

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span> }

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
d-\>mediumSpacing = size;

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>
d-\>customUnitsSet = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span> Q_EMIT
mediumSpacingChanged();

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>}

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="keywordtype">int</span>
Units::largeSpacing()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
134</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>
<span class="keywordflow">return</span> d-\>largeSpacing;

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>}

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="keywordtype">void</span>
Units::setLargeSpacing(<span class="keywordtype">int</span> size)

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>{

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>
<span class="keywordflow">if</span> (d-\>largeSpacing) {

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span> }

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>
d-\>largeSpacing = size;

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span>
d-\>customUnitsSet = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span> Q_EMIT
largeSpacingChanged();

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>}

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
149</span><span class="keywordtype">int</span>
Units::veryLongDuration()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
150</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>
<span class="keywordflow">return</span> d-\>veryLongDuration;

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>}

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno">
154</span><span class="keywordtype">void</span>
Units::setVeryLongDuration(<span class="keywordtype">int</span>
duration)

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>{

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>
<span class="keywordflow">if</span> (d-\>veryLongDuration == duration) {

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span> }

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>
d-\>veryLongDuration = duration;

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span> Q_EMIT
veryLongDurationChanged();

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span>}

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno">
164</span><span class="keywordtype">int</span>
Units::longDuration()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno">
165</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>
<span class="keywordflow">return</span> d-\>longDuration;

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>}

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno">
169</span><span class="keywordtype">void</span>
Units::setLongDuration(<span class="keywordtype">int</span> duration)

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>{

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>
<span class="keywordflow">if</span> (d-\>longDuration == duration) {

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span> }

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span>
d-\>longDuration = duration;

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span> Q_EMIT
longDurationChanged();

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span>}

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span>

</div>

<div class="line">

<span id="l00179"></span><span class="lineno">
179</span><span class="keywordtype">int</span>
Units::shortDuration()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno">
180</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>
<span class="keywordflow">return</span> d-\>shortDuration;

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>}

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno">
184</span><span class="keywordtype">void</span>
Units::setShortDuration(<span class="keywordtype">int</span> duration)

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span>{

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span>
<span class="keywordflow">if</span> (d-\>shortDuration == duration) {

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span> }

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span>
d-\>shortDuration = duration;

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span> Q_EMIT
shortDurationChanged();

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span>}

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span>

</div>

<div class="line">

<span id="l00194"></span><span class="lineno">
194</span><span class="keywordtype">int</span>
Units::veryShortDuration()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00195"></span><span class="lineno">
195</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span>
<span class="keywordflow">return</span> d-\>veryShortDuration;

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span>}

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span>

</div>

<div class="line">

<span id="l00199"></span><span class="lineno">
199</span><span class="keywordtype">void</span>
Units::setVeryShortDuration(<span class="keywordtype">int</span>
duration)

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>{

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span>
<span class="keywordflow">if</span> (d-\>veryShortDuration == duration)
{

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span> }

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span>

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span>
d-\>veryShortDuration = duration;

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span> Q_EMIT
veryShortDurationChanged();

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span>}

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span>

</div>

<div class="line">

<span id="l00209"></span><span class="lineno">
209</span><span class="keywordtype">int</span>
Units::humanMoment()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00210"></span><span class="lineno">
210</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span>
<span class="keywordflow">return</span> d-\>humanMoment;

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span>}

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span>

</div>

<div class="line">

<span id="l00214"></span><span class="lineno">
214</span><span class="keywordtype">void</span>
Units::setHumanMoment(<span class="keywordtype">int</span> duration)

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span>{

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span>
<span class="keywordflow">if</span> (d-\>humanMoment == duration) {

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span> }

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span>

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span>
d-\>humanMoment = duration;

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span> Q_EMIT
humanMomentChanged();

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span>}

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span>

</div>

<div class="line">

<span id="l00224"></span><span class="lineno">
224</span><span class="keywordtype">int</span>
Units::toolTipDelay()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00225"></span><span class="lineno">
225</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>
<span class="keywordflow">return</span> d-\>toolTipDelay;

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span>}

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span>

</div>

<div class="line">

<span id="l00229"></span><span class="lineno">
229</span><span class="keywordtype">void</span>
Units::setToolTipDelay(<span class="keywordtype">int</span> delay)

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span>{

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span>
<span class="keywordflow">if</span> (d-\>toolTipDelay == delay) {

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span> }

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span>

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span>
d-\>toolTipDelay = delay;

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span> Q_EMIT
toolTipDelayChanged();

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span>}

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span>

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span>qreal
Units::cornerRadius()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00240"></span><span class="lineno">
240</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span>
<span class="keywordflow">return</span> d-\>cornerRadius;

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span>}

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span>

</div>

<div class="line">

<span id="l00244"></span><span class="lineno">
244</span><span class="keywordtype">void</span>
Units::setcornerRadius(qreal cornerRadius)

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span>{

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>
<span class="keywordflow">if</span> (d-\>cornerRadius == cornerRadius) {

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span> }

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span>

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span>
d-\>cornerRadius = cornerRadius;

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span> Q_EMIT
cornerRadiusChanged();

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span>}

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span>

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span>Units
\*Units::create(QQmlEngine \*qmlEngine, \[\[maybe_unused\]\] QJSEngine
\*jsEngine)

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span>{

</div>

<div class="line">

<span id="l00256"></span><span class="lineno">
256</span><span class="preprocessor">\#ifndef
KIRIGAMI_BUILD_TYPE_STATIC</span>

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span>
<span class="keyword">const</span> QString pluginName =
qmlEngine-\>property(<span class="stringliteral">"\_kirigamiTheme"</span>).toString();

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span>

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span>
<span class="keyword">auto</span> plugin =
PlatformPluginFactory::findPlugin(pluginName);

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span>
<span class="keywordflow">if</span> (!plugin && !pluginName.isEmpty()) {

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span> plugin =
PlatformPluginFactory::findPlugin();

</div>

<div class="line">

<span id="l00262"></span><span class="lineno"> 262</span> }

</div>

<div class="line">

<span id="l00263"></span><span class="lineno"> 263</span>

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span>
<span class="keywordflow">if</span> (plugin) {

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span>
<span class="keywordflow">return</span> plugin-\>createUnits(qmlEngine);

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span> }

</div>

<div class="line">

<span id="l00267"></span><span class="lineno">
267</span><span class="preprocessor">\#endif</span>

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span>
<span class="comment">// Fall back to the default units
implementation</span>

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span>
<span class="keywordflow">return</span> <span class="keyword">new</span>
Units(qmlEngine);

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span>}

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span>

</div>

<div class="line">

<span id="l00272"></span><span class="lineno">
272</span><span class="keywordtype">bool</span>
Units::eventFilter(\[\[maybe_unused\]\] QObject \*watched, QEvent
\*event)

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span>{

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span>
<span class="keywordflow">if</span> ((event-\>type() ==
QEvent::ApplicationFontChange) && (watched == qGuiApp)) {

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span>
d-\>fontMetrics = QFontMetricsF(qGuiApp-\>font());

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span>

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span>
<span class="keywordflow">if</span> (d-\>customUnitsSet) {

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span> }

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span>

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span> Q_EMIT
d-\>iconSizes-\>sizeForLabelsChanged();

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span> }

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span>}

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span>

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span>IconSizes
\*Units::iconSizes()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00287"></span><span class="lineno">
287</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span>
<span class="keywordflow">return</span> d-\>iconSizes;

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> 289</span>}

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span>

</div>

<div class="line">

<span id="l00291"></span><span class="lineno">
291</span>IconSizes::IconSizes(Units \*units)

</div>

<div class="line">

<span id="l00292"></span><span class="lineno"> 292</span> :
QObject(units)

</div>

<div class="line">

<span id="l00293"></span><span class="lineno"> 293</span> ,
m_units(units)

</div>

<div class="line">

<span id="l00294"></span><span class="lineno"> 294</span>{

</div>

<div class="line">

<span id="l00295"></span><span class="lineno"> 295</span>}

</div>

<div class="line">

<span id="l00296"></span><span class="lineno"> 296</span>

</div>

<div class="line">

<span id="l00297"></span><span class="lineno">
297</span><span class="keywordtype">int</span>
IconSizes::roundedIconSize(<span class="keywordtype">int</span>
size)<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00298"></span><span class="lineno">
298</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00299"></span><span class="lineno"> 299</span>
<span class="keywordflow">if</span> (size \< 16) {

</div>

<div class="line">

<span id="l00300"></span><span class="lineno"> 300</span>
<span class="keywordflow">return</span> size;

</div>

<div class="line">

<span id="l00301"></span><span class="lineno"> 301</span> }

</div>

<div class="line">

<span id="l00302"></span><span class="lineno"> 302</span>

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> 303</span>
<span class="keywordflow">if</span> (size \< 22) {

</div>

<div class="line">

<span id="l00304"></span><span class="lineno"> 304</span>
<span class="keywordflow">return</span> 16;

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span> }

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span>

</div>

<div class="line">

<span id="l00307"></span><span class="lineno"> 307</span>
<span class="keywordflow">if</span> (size \< 32) {

</div>

<div class="line">

<span id="l00308"></span><span class="lineno"> 308</span>
<span class="keywordflow">return</span> 22;

</div>

<div class="line">

<span id="l00309"></span><span class="lineno"> 309</span> }

</div>

<div class="line">

<span id="l00310"></span><span class="lineno"> 310</span>

</div>

<div class="line">

<span id="l00311"></span><span class="lineno"> 311</span>
<span class="keywordflow">if</span> (size \< 48) {

</div>

<div class="line">

<span id="l00312"></span><span class="lineno"> 312</span>
<span class="keywordflow">return</span> 32;

</div>

<div class="line">

<span id="l00313"></span><span class="lineno"> 313</span> }

</div>

<div class="line">

<span id="l00314"></span><span class="lineno"> 314</span>

</div>

<div class="line">

<span id="l00315"></span><span class="lineno"> 315</span>
<span class="keywordflow">if</span> (size \< 64) {

</div>

<div class="line">

<span id="l00316"></span><span class="lineno"> 316</span>
<span class="keywordflow">return</span> 48;

</div>

<div class="line">

<span id="l00317"></span><span class="lineno"> 317</span> }

</div>

<div class="line">

<span id="l00318"></span><span class="lineno"> 318</span>

</div>

<div class="line">

<span id="l00319"></span><span class="lineno"> 319</span>
<span class="keywordflow">return</span> size;

</div>

<div class="line">

<span id="l00320"></span><span class="lineno"> 320</span>}

</div>

<div class="line">

<span id="l00321"></span><span class="lineno"> 321</span>

</div>

<div class="line">

<span id="l00322"></span><span class="lineno">
322</span><span class="keywordtype">int</span>
IconSizes::sizeForLabels()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00323"></span><span class="lineno">
323</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00324"></span><span class="lineno"> 324</span>
<span class="comment">// gridUnit is the height of textMetrics</span>

</div>

<div class="line">

<span id="l00325"></span><span class="lineno"> 325</span>
<span class="keywordflow">return</span>
roundedIconSize(m_units-\>d-\>fontMetrics.height());

</div>

<div class="line">

<span id="l00326"></span><span class="lineno"> 326</span>}

</div>

<div class="line">

<span id="l00327"></span><span class="lineno"> 327</span>

</div>

<div class="line">

<span id="l00328"></span><span class="lineno">
328</span><span class="keywordtype">int</span>
IconSizes::small()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00329"></span><span class="lineno">
329</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00330"></span><span class="lineno"> 330</span>
<span class="keywordflow">return</span> 16;

</div>

<div class="line">

<span id="l00331"></span><span class="lineno"> 331</span>}

</div>

<div class="line">

<span id="l00332"></span><span class="lineno"> 332</span>

</div>

<div class="line">

<span id="l00333"></span><span class="lineno">
333</span><span class="keywordtype">int</span>
IconSizes::smallMedium()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00334"></span><span class="lineno">
334</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00335"></span><span class="lineno"> 335</span>
<span class="keywordflow">return</span> 22;

</div>

<div class="line">

<span id="l00336"></span><span class="lineno"> 336</span>}

</div>

<div class="line">

<span id="l00337"></span><span class="lineno"> 337</span>

</div>

<div class="line">

<span id="l00338"></span><span class="lineno">
338</span><span class="keywordtype">int</span>
IconSizes::medium()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00339"></span><span class="lineno">
339</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00340"></span><span class="lineno"> 340</span>
<span class="keywordflow">return</span> 32;

</div>

<div class="line">

<span id="l00341"></span><span class="lineno"> 341</span>}

</div>

<div class="line">

<span id="l00342"></span><span class="lineno"> 342</span>

</div>

<div class="line">

<span id="l00343"></span><span class="lineno">
343</span><span class="keywordtype">int</span>
IconSizes::large()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00344"></span><span class="lineno">
344</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00345"></span><span class="lineno"> 345</span>
<span class="keywordflow">return</span> 48;

</div>

<div class="line">

<span id="l00346"></span><span class="lineno"> 346</span>}

</div>

<div class="line">

<span id="l00347"></span><span class="lineno"> 347</span>

</div>

<div class="line">

<span id="l00348"></span><span class="lineno">
348</span><span class="keywordtype">int</span>
IconSizes::huge()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00349"></span><span class="lineno">
349</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00350"></span><span class="lineno"> 350</span>
<span class="keywordflow">return</span> 64;

</div>

<div class="line">

<span id="l00351"></span><span class="lineno"> 351</span>}

</div>

<div class="line">

<span id="l00352"></span><span class="lineno"> 352</span>

</div>

<div class="line">

<span id="l00353"></span><span class="lineno">
353</span><span class="keywordtype">int</span>
IconSizes::enormous()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00354"></span><span class="lineno">
354</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00355"></span><span class="lineno"> 355</span>
<span class="keywordflow">return</span> 128;

</div>

<div class="line">

<span id="l00356"></span><span class="lineno"> 356</span>}

</div>

<div class="line">

<span id="l00357"></span><span class="lineno"> 357</span>}

</div>

<div class="line">

<span id="l00358"></span><span class="lineno"> 358</span>}

</div>

<div class="line">

<span id="l00359"></span><span class="lineno"> 359</span>

</div>

<div class="line">

<span id="l00360"></span><span class="lineno">
360</span><span class="preprocessor">\#include "moc_units.cpp"</span>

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
