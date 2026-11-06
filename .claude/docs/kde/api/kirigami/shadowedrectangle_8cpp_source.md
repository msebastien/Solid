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

shadowedrectangle.cpp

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2020 Arjen
Hiemstra \<ahiemstra@heimr.nl\></span>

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
7</span><span class="preprocessor">\#include
"shadowedrectangle.h"</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include \<QQuickWindow\></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include
\<QSGRectangleNode\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include
\<QSGRendererInterface\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="preprocessor">\#include
"scenegraph/shadernode.h"</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="preprocessor">\#include
"scenegraph/softwarerectanglenode.h"</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="keyword">using namespace
</span>Qt::StringLiterals;

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="keyword">inline</span> QVector2D
calculateAspect(<span class="keyword">const</span> QRectF &rect)

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>{

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>
<span class="keyword">auto</span> aspect = QVector2D{1.0, 1.0};

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>
<span class="keywordflow">if</span> (rect.width() \>= rect.height()) {

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>
aspect.setX(rect.width() / rect.height());

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>
aspect.setY(rect.height() / rect.width());

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> }

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>
<span class="keywordflow">return</span> aspect;

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>}

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="keyword">inline</span> QRectF
adjustRectForShadow(<span class="keyword">const</span> QRectF &rect,
<span class="keywordtype">float</span> shadowSize,
<span class="keyword">const</span> QVector2D &offsets,
<span class="keyword">const</span> QVector2D &aspect)

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>{

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>
<span class="keyword">auto</span> adjusted = rect.adjusted(-shadowSize
\* aspect.x(), -shadowSize \* aspect.y(), shadowSize \* aspect.x(),
shadowSize \* aspect.y());

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>
<span class="keyword">auto</span> offsetLength = offsets.length();

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>
adjusted.adjust(-offsetLength \* aspect.x(), -offsetLength \*
aspect.y(), offsetLength \* aspect.x(), offsetLength \* aspect.y());

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>
<span class="keywordflow">return</span> adjusted;

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>}

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span>BorderGroup::BorderGroup(QObject \*parent)

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span> :
QObject(parent)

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

<span id="l00042"></span><span class="lineno"> 42</span>qreal
BorderGroup::width()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
<span class="keywordflow">return</span> m_width;

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>}

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="keywordtype">void</span>
BorderGroup::setWidth(qreal newWidth)

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>{

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>
<span class="keywordflow">if</span> (newWidth == m_width) {

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> }

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span> m_width =
newWidth;

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> Q_EMIT
changed();

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>}

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>QColor
BorderGroup::color()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
<span class="keywordflow">return</span> m_color;

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>}

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="keywordtype">void</span>
BorderGroup::setColor(<span class="keyword">const</span> QColor
&newColor)

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>{

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>
<span class="keywordflow">if</span> (newColor == m_color) {

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> }

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> m_color =
newColor;

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> Q_EMIT
changed();

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>}

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span>ShadowGroup::ShadowGroup(QObject \*parent)

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> :
QObject(parent)

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>{

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>}

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>qreal
ShadowGroup::size()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>
<span class="keywordflow">return</span> m_size;

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>}

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="keywordtype">void</span>
ShadowGroup::setSize(qreal newSize)

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>{

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
<span class="keywordflow">if</span> (newSize == m_size) {

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> }

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span> m_size =
newSize;

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span> Q_EMIT
changed();

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>}

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>qreal
ShadowGroup::xOffset()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>
<span class="keywordflow">return</span> m_xOffset;

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>}

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="keywordtype">void</span>
ShadowGroup::setXOffset(qreal newXOffset)

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>{

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>
<span class="keywordflow">if</span> (newXOffset == m_xOffset) {

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> }

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span> m_xOffset =
newXOffset;

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span> Q_EMIT
changed();

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>}

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>qreal
ShadowGroup::yOffset()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
<span class="keywordflow">return</span> m_yOffset;

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>}

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="keywordtype">void</span>
ShadowGroup::setYOffset(qreal newYOffset)

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>{

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
<span class="keywordflow">if</span> (newYOffset == m_yOffset) {

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> }

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span> m_yOffset =
newYOffset;

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span> Q_EMIT
changed();

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>}

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>QColor
ShadowGroup::color()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>
<span class="keywordflow">return</span> m_color;

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>}

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="keywordtype">void</span>
ShadowGroup::setColor(<span class="keyword">const</span> QColor
&newColor)

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>{

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>
<span class="keywordflow">if</span> (newColor == m_color) {

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span> }

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span> m_color =
newColor;

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span> Q_EMIT
changed();

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>}

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span>CornersGroup::CornersGroup(QObject \*parent)

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span> :
QObject(parent)

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>{

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>}

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>qreal
CornersGroup::topLeft()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
143</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>
<span class="keywordflow">return</span> m_topLeft;

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span>}

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="keywordtype">void</span>
CornersGroup::setTopLeft(qreal newTopLeft)

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>{

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span>
<span class="keywordflow">if</span> (newTopLeft == m_topLeft) {

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span> }

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span> m_topLeft =
newTopLeft;

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span> Q_EMIT
changed();

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>}

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>qreal
CornersGroup::topRight()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno">
158</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>
<span class="keywordflow">return</span> m_topRight;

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
CornersGroup::setTopRight(qreal newTopRight)

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>{

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span>
<span class="keywordflow">if</span> (newTopRight == m_topRight) {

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

<span id="l00168"></span><span class="lineno"> 168</span> m_topRight =
newTopRight;

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span> Q_EMIT
changed();

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>}

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span>qreal
CornersGroup::bottomLeft()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno">
173</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>
<span class="keywordflow">return</span> m_bottomLeft;

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span>}

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno">
177</span><span class="keywordtype">void</span>
CornersGroup::setBottomLeft(qreal newBottomLeft)

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span>{

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span>
<span class="keywordflow">if</span> (newBottomLeft == m_bottomLeft) {

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span> }

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span> m_bottomLeft =
newBottomLeft;

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span> Q_EMIT
changed();

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span>}

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span>qreal
CornersGroup::bottomRight()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00188"></span><span class="lineno">
188</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span>
<span class="keywordflow">return</span> m_bottomRight;

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span>}

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span>

</div>

<div class="line">

<span id="l00192"></span><span class="lineno">
192</span><span class="keywordtype">void</span>
CornersGroup::setBottomRight(qreal newBottomRight)

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span>{

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>
<span class="keywordflow">if</span> (newBottomRight == m_bottomRight) {

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span> }

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span>

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span> m_bottomRight
= newBottomRight;

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span> Q_EMIT
changed();

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>}

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span>

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>QVector4D
CornersGroup::toVector4D(<span class="keywordtype">float</span>
all)<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00203"></span><span class="lineno">
203</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span>
<span class="keywordflow">return</span> QVector4D{m_bottomRight \< 0.0 ?
all : m_bottomRight,

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span> m_topRight \<
0.0 ? all : m_topRight,

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span> m_bottomLeft
\< 0.0 ? all : m_bottomLeft,

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span> m_topLeft \<
0.0 ? all : m_topLeft};

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span>}

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span>

</div>

<div class="line">

<span id="l00210"></span><span class="lineno">
210</span>ShadowedRectangle::ShadowedRectangle(QQuickItem \*parentItem)

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span> :
QQuickItem(parentItem)

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span> ,
m_border(std::make_unique\<BorderGroup\>())

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span> ,
m_shadow(std::make_unique\<ShadowGroup\>())

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span> ,
m_corners(std::make_unique\<CornersGroup\>())

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span>{

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span>
setFlag(QQuickItem::ItemHasContents, <span class="keyword">true</span>);

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span>

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span>
connect(m_border.get(), &BorderGroup::changed,
<span class="keyword">this</span>, &ShadowedRectangle::update);

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span>
connect(m_shadow.get(), &ShadowGroup::changed,
<span class="keyword">this</span>, &ShadowedRectangle::update);

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span>
connect(m_corners.get(), &CornersGroup::changed,
<span class="keyword">this</span>, &ShadowedRectangle::update);

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>}

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span>

</div>

<div class="line">

<span id="l00223"></span><span class="lineno">
223</span>ShadowedRectangle::~ShadowedRectangle()

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span>{

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span>}

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span>BorderGroup
\*<a href="classShadowedRectangle.html#ada27707c0139391160206ce89a3fc490"
class="code hl_property">ShadowedRectangle::border</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00228"></span><span class="lineno">
228</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span>
<span class="keywordflow">return</span> m_border.get();

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span>}

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span>

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span>ShadowGroup
\*<a href="classShadowedRectangle.html#ae4668c4ff7ccbecef995bea74ace6ce7"
class="code hl_property">ShadowedRectangle::shadow</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00233"></span><span class="lineno">
233</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span>
<span class="keywordflow">return</span> m_shadow.get();

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span>}

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span>

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span>CornersGroup
\*<a href="classShadowedRectangle.html#af30a7e15ab7675d9281b317ae3ec5126"
class="code hl_property">ShadowedRectangle::corners</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00238"></span><span class="lineno">
238</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span>
<span class="keywordflow">return</span> m_corners.get();

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span>}

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span>

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span>qreal
<a href="classShadowedRectangle.html#abde52493bc5335585e6cc91b4e341bf7"
class="code hl_property">ShadowedRectangle::radius</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00243"></span><span class="lineno">
243</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span>
<span class="keywordflow">return</span> m_radius;

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span>}

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>

</div>

<div class="line">

<span id="l00247"></span><span class="lineno">
247</span><span class="keywordtype">void</span>
ShadowedRectangle::setRadius(qreal newRadius)

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span>{

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span>
<span class="keywordflow">if</span> (newRadius == m_radius) {

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span> }

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span>

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span> m_radius =
newRadius;

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span> update();

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span> Q_EMIT
radiusChanged();

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span>}

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span>

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span>QColor
<a href="classShadowedRectangle.html#a5404a2f8da1a19641bcd2a89956aa694"
class="code hl_property">ShadowedRectangle::color</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00259"></span><span class="lineno">
259</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span>
<span class="keywordflow">return</span> m_color;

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
ShadowedRectangle::setColor(<span class="keyword">const</span> QColor
&newColor)

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span>{

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span>
<span class="keywordflow">if</span> (newColor == m_color) {

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span> }

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span>

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span> m_color =
newColor;

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span> update();

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span> Q_EMIT
colorChanged();

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span>}

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span>

</div>

<div class="line">

<span id="l00274"></span><span class="lineno">
274</span><a href="classShadowedRectangle.html#a7f2ae825393449610c8a4def3407cf66"
class="code hl_enumeration">ShadowedRectangle::RenderType</a>
<a href="classShadowedRectangle.html#a7e2799a0b14dbebf0fdbebbe02294fa3"
class="code hl_property">ShadowedRectangle::renderType</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00275"></span><span class="lineno">
275</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span>
<span class="keywordflow">return</span> m_renderType;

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
ShadowedRectangle::setRenderType(RenderType renderType)

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span>{

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span>
<span class="keywordflow">if</span>
(<a href="classShadowedRectangle.html#a7e2799a0b14dbebf0fdbebbe02294fa3"
class="code hl_property">renderType</a> == m_renderType) {

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span> }

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span> m_renderType =
<a href="classShadowedRectangle.html#a7e2799a0b14dbebf0fdbebbe02294fa3"
class="code hl_property">renderType</a>;

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span> update();

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span> Q_EMIT
renderTypeChanged();

</div>

<div class="line">

<span id="l00287"></span><span class="lineno"> 287</span>}

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span>

</div>

<div class="line">

<span id="l00289"></span><span class="lineno">
289</span><span class="keywordtype">void</span>
ShadowedRectangle::componentComplete()

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span>{

</div>

<div class="line">

<span id="l00291"></span><span class="lineno"> 291</span>
QQuickItem::componentComplete();

</div>

<div class="line">

<span id="l00292"></span><span class="lineno"> 292</span>}

</div>

<div class="line">

<span id="l00293"></span><span class="lineno"> 293</span>

</div>

<div class="line">

<span id="l00294"></span><span class="lineno">
294</span><span class="keywordtype">bool</span>
ShadowedRectangle::isSoftwareRendering()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00295"></span><span class="lineno">
295</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00296"></span><span class="lineno"> 296</span>
<span class="keywordflow">return</span> (window() &&
window()-\>rendererInterface()-\>graphicsApi() ==
QSGRendererInterface::Software) \|\| m_renderType ==
RenderType::Software;

</div>

<div class="line">

<span id="l00297"></span><span class="lineno"> 297</span>}

</div>

<div class="line">

<span id="l00298"></span><span class="lineno"> 298</span>

</div>

<div class="line">

<span id="l00299"></span><span class="lineno">
299</span><span class="keywordtype">bool</span>
ShadowedRectangle::isLowPowerRendering()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00300"></span><span class="lineno">
300</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00301"></span><span class="lineno"> 301</span>
<span class="keyword">static</span>
<span class="keywordtype">bool</span> lowPower =
QByteArrayList{<span class="stringliteral">"1"</span>,
<span class="stringliteral">"true"</span>}.contains(qgetenv(<span class="stringliteral">"KIRIGAMI_LOWPOWER_HARDWARE"</span>).toLower());

</div>

<div class="line">

<span id="l00302"></span><span class="lineno"> 302</span>
<span class="keywordflow">return</span> (m_renderType ==
ShadowedRectangle::RenderType::Auto && lowPower) \|\| m_renderType ==
ShadowedRectangle::RenderType::LowQuality;

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> 303</span>}

</div>

<div class="line">

<span id="l00304"></span><span class="lineno"> 304</span>

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span>QSGNode
\*ShadowedRectangle::updatePaintNode(QSGNode \*node,
QQuickItem::UpdatePaintNodeData \*data)

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span>{

</div>

<div class="line">

<span id="l00307"></span><span class="lineno"> 307</span>
Q_UNUSED(data);

</div>

<div class="line">

<span id="l00308"></span><span class="lineno"> 308</span>

</div>

<div class="line">

<span id="l00309"></span><span class="lineno"> 309</span>
<span class="keywordflow">if</span> (boundingRect().isEmpty()) {

</div>

<div class="line">

<span id="l00310"></span><span class="lineno"> 310</span>
<span class="keyword">delete</span> node;

</div>

<div class="line">

<span id="l00311"></span><span class="lineno"> 311</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00312"></span><span class="lineno"> 312</span> }

</div>

<div class="line">

<span id="l00313"></span><span class="lineno"> 313</span>

</div>

<div class="line">

<span id="l00314"></span><span class="lineno"> 314</span>
<span class="keywordflow">if</span> (isSoftwareRendering()) {

</div>

<div class="line">

<span id="l00315"></span><span class="lineno"> 315</span>
<span class="keyword">auto</span> rectangleNode =
<span class="keyword">static_cast\<</span>SoftwareRectangleNode
\*<span class="keyword">\></span>(node);

</div>

<div class="line">

<span id="l00316"></span><span class="lineno"> 316</span>
<span class="keywordflow">if</span> (!rectangleNode) {

</div>

<div class="line">

<span id="l00317"></span><span class="lineno"> 317</span> rectangleNode
= <span class="keyword">new</span> SoftwareRectangleNode{};

</div>

<div class="line">

<span id="l00318"></span><span class="lineno"> 318</span> }

</div>

<div class="line">

<span id="l00319"></span><span class="lineno"> 319</span>

</div>

<div class="line">

<span id="l00320"></span><span class="lineno"> 320</span>
rectangleNode-\>setRect(boundingRect());

</div>

<div class="line">

<span id="l00321"></span><span class="lineno"> 321</span>
rectangleNode-\>setWindow(window());

</div>

<div class="line">

<span id="l00322"></span><span class="lineno"> 322</span>
rectangleNode-\>setColor(m_color);

</div>

<div class="line">

<span id="l00323"></span><span class="lineno"> 323</span>
rectangleNode-\>setRadius(m_radius);

</div>

<div class="line">

<span id="l00324"></span><span class="lineno"> 324</span>
rectangleNode-\>setBorderWidth(m_border-\>width());

</div>

<div class="line">

<span id="l00325"></span><span class="lineno"> 325</span>
rectangleNode-\>setBorderColor(m_border-\>color());

</div>

<div class="line">

<span id="l00326"></span><span class="lineno"> 326</span>
<span class="keywordflow">return</span> rectangleNode;

</div>

<div class="line">

<span id="l00327"></span><span class="lineno"> 327</span> }

</div>

<div class="line">

<span id="l00328"></span><span class="lineno"> 328</span>

</div>

<div class="line">

<span id="l00329"></span><span class="lineno"> 329</span>
<span class="keyword">auto</span> shaderNode =
<span class="keyword">static_cast\<</span>ShaderNode
\*<span class="keyword">\></span>(node);

</div>

<div class="line">

<span id="l00330"></span><span class="lineno"> 330</span>
<span class="keywordflow">if</span> (!shaderNode) {

</div>

<div class="line">

<span id="l00331"></span><span class="lineno"> 331</span> shaderNode =
<span class="keyword">new</span> ShaderNode{};

</div>

<div class="line">

<span id="l00332"></span><span class="lineno"> 332</span> }

</div>

<div class="line">

<span id="l00333"></span><span class="lineno"> 333</span>

</div>

<div class="line">

<span id="l00334"></span><span class="lineno"> 334</span> QString
shader;

</div>

<div class="line">

<span id="l00335"></span><span class="lineno"> 335</span>
<span class="keywordflow">if</span> (m_border-\>isEnabled()) {

</div>

<div class="line">

<span id="l00336"></span><span class="lineno"> 336</span> shader =
u<span class="stringliteral">"shadowed_border_rectangle"</span>\_s;

</div>

<div class="line">

<span id="l00337"></span><span class="lineno"> 337</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00338"></span><span class="lineno"> 338</span> shader =
u<span class="stringliteral">"shadowed_rectangle"</span>\_s;

</div>

<div class="line">

<span id="l00339"></span><span class="lineno"> 339</span> }

</div>

<div class="line">

<span id="l00340"></span><span class="lineno"> 340</span>

</div>

<div class="line">

<span id="l00341"></span><span class="lineno"> 341</span>
<span class="keywordflow">if</span> (isLowPowerRendering()) {

</div>

<div class="line">

<span id="l00342"></span><span class="lineno"> 342</span> shader +=
u<span class="stringliteral">"\_lowpower"</span>\_s;

</div>

<div class="line">

<span id="l00343"></span><span class="lineno"> 343</span> }

</div>

<div class="line">

<span id="l00344"></span><span class="lineno"> 344</span>

</div>

<div class="line">

<span id="l00345"></span><span class="lineno"> 345</span>
shaderNode-\>setShader(shader);

</div>

<div class="line">

<span id="l00346"></span><span class="lineno"> 346</span>
shaderNode-\>setUniformBufferSize(<span class="keyword">sizeof</span>(<span class="keywordtype">float</span>)
\* 40);

</div>

<div class="line">

<span id="l00347"></span><span class="lineno"> 347</span>

</div>

<div class="line">

<span id="l00348"></span><span class="lineno"> 348</span>
updateShaderNode(shaderNode);

</div>

<div class="line">

<span id="l00349"></span><span class="lineno"> 349</span>

</div>

<div class="line">

<span id="l00350"></span><span class="lineno"> 350</span>
shaderNode-\>update();

</div>

<div class="line">

<span id="l00351"></span><span class="lineno"> 351</span>

</div>

<div class="line">

<span id="l00352"></span><span class="lineno"> 352</span>
<span class="keywordflow">return</span> shaderNode;

</div>

<div class="line">

<span id="l00353"></span><span class="lineno"> 353</span>}

</div>

<div class="line">

<span id="l00354"></span><span class="lineno"> 354</span>

</div>

<div class="line">

<span id="l00355"></span><span class="lineno">
355</span><span class="keywordtype">void</span>
ShadowedRectangle::updateShaderNode(ShaderNode \*shaderNode)

</div>

<div class="line">

<span id="l00356"></span><span class="lineno"> 356</span>{

</div>

<div class="line">

<span id="l00357"></span><span class="lineno"> 357</span>
<span class="keyword">auto</span> rect = boundingRect();

</div>

<div class="line">

<span id="l00358"></span><span class="lineno"> 358</span>
<span class="keyword">auto</span> aspect = calculateAspect(rect);

</div>

<div class="line">

<span id="l00359"></span><span class="lineno"> 359</span>
<span class="keyword">auto</span> minDimension =
float(std::min(rect.width(), rect.height()));

</div>

<div class="line">

<span id="l00360"></span><span class="lineno"> 360</span>
<span class="keyword">auto</span> shadowSize = m_shadow-\>size();

</div>

<div class="line">

<span id="l00361"></span><span class="lineno"> 361</span>
<span class="keyword">auto</span> offset =
QVector2D{float(m_shadow-\>xOffset()), float(m_shadow-\>yOffset())};

</div>

<div class="line">

<span id="l00362"></span><span class="lineno"> 362</span>

</div>

<div class="line">

<span id="l00363"></span><span class="lineno"> 363</span>
<span class="keywordflow">if</span> (isLowPowerRendering()) {

</div>

<div class="line">

<span id="l00364"></span><span class="lineno"> 364</span>
shaderNode-\>setRect(rect);

</div>

<div class="line">

<span id="l00365"></span><span class="lineno"> 365</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00366"></span><span class="lineno"> 366</span>
shaderNode-\>setRect(adjustRectForShadow(rect, shadowSize, offset,
aspect));

</div>

<div class="line">

<span id="l00367"></span><span class="lineno"> 367</span> }

</div>

<div class="line">

<span id="l00368"></span><span class="lineno"> 368</span>

</div>

<div class="line">

<span id="l00369"></span><span class="lineno"> 369</span>
UniformDataStream stream(shaderNode-\>uniformData());

</div>

<div class="line">

<span id="l00370"></span><span class="lineno"> 370</span>
stream.skipMatrixOpacity();

</div>

<div class="line">

<span id="l00371"></span><span class="lineno"> 371</span> stream \<\<
float(shadowSize / minDimension) \* 2.0f <span class="comment">//
size</span>

</div>

<div class="line">

<span id="l00372"></span><span class="lineno"> 372</span> \<\<
float(m_border-\>width()) / minDimension <span class="comment">//
border_width</span>

</div>

<div class="line">

<span id="l00373"></span><span class="lineno"> 373</span> \<\< aspect
<span class="comment">// aspect</span>

</div>

<div class="line">

<span id="l00374"></span><span class="lineno"> 374</span> \<\< offset /
minDimension <span class="comment">// offset</span>

</div>

<div class="line">

<span id="l00375"></span><span class="lineno"> 375</span> \<\<
m_corners-\>toVector4D(m_radius) / minDimension <span class="comment">//
radius</span>

</div>

<div class="line">

<span id="l00376"></span><span class="lineno"> 376</span> \<\<
ShaderNode::toPremultiplied(m_color) <span class="comment">//
color</span>

</div>

<div class="line">

<span id="l00377"></span><span class="lineno"> 377</span> \<\<
ShaderNode::toPremultiplied(m_shadow-\>color()) <span class="comment">//
shadow_color</span>

</div>

<div class="line">

<span id="l00378"></span><span class="lineno"> 378</span> \<\<
ShaderNode::toPremultiplied(m_border-\>color());
<span class="comment">// border_color</span>

</div>

<div class="line">

<span id="l00379"></span><span class="lineno"> 379</span>
shaderNode-\>markDirty(QSGNode::DirtyMaterial);

</div>

<div class="line">

<span id="l00380"></span><span class="lineno"> 380</span>}

</div>

<div class="line">

<span id="l00381"></span><span class="lineno"> 381</span>

</div>

<div class="line">

<span id="l00382"></span><span class="lineno">
382</span><span class="preprocessor">\#include
"moc_shadowedrectangle.cpp"</span>

</div>

<div id="aclassShadowedRectangle_html_a5404a2f8da1a19641bcd2a89956aa694"
class="ttc">

<div class="ttname">

[ShadowedRectangle::color](classShadowedRectangle.html#a5404a2f8da1a19641bcd2a89956aa694)

</div>

<div class="ttdeci">

QColor color

</div>

<div class="ttdoc">

This property holds the rectangle's color.

</div>

<div class="ttdef">

**Definition**
[shadowedrectangle.h:163](shadowedrectangle_8h_source.html#l00163)

</div>

</div>

<div id="aclassShadowedRectangle_html_a7e2799a0b14dbebf0fdbebbe02294fa3"
class="ttc">

<div class="ttname">

[ShadowedRectangle::renderType](classShadowedRectangle.html#a7e2799a0b14dbebf0fdbebbe02294fa3)

</div>

<div class="ttdeci">

RenderType renderType

</div>

<div class="ttdoc">

This property holds the rectangle's render mode.

</div>

<div class="ttdef">

**Definition**
[shadowedrectangle.h:247](shadowedrectangle_8h_source.html#l00247)

</div>

</div>

<div id="aclassShadowedRectangle_html_a7f2ae825393449610c8a4def3407cf66"
class="ttc">

<div class="ttname">

[ShadowedRectangle::RenderType](classShadowedRectangle.html#a7f2ae825393449610c8a4def3407cf66)

</div>

<div class="ttdeci">

RenderType

</div>

<div class="ttdoc">

Available rendering types for ShadowedRectangle.

</div>

<div class="ttdef">

**Definition**
[shadowedrectangle.h:273](shadowedrectangle_8h_source.html#l00273)

</div>

</div>

<div id="aclassShadowedRectangle_html_abde52493bc5335585e6cc91b4e341bf7"
class="ttc">

<div class="ttname">

[ShadowedRectangle::radius](classShadowedRectangle.html#abde52493bc5335585e6cc91b4e341bf7)

</div>

<div class="ttdeci">

QML_ELEMENTqreal radius

</div>

<div class="ttdoc">

This property holds the radii of the rectangle's corners.

</div>

<div class="ttdef">

**Definition**
[shadowedrectangle.h:153](shadowedrectangle_8h_source.html#l00153)

</div>

</div>

<div id="aclassShadowedRectangle_html_ada27707c0139391160206ce89a3fc490"
class="ttc">

<div class="ttname">

[ShadowedRectangle::border](classShadowedRectangle.html#ada27707c0139391160206ce89a3fc490)

</div>

<div class="ttdeci">

BorderGroup \* border

</div>

<div class="ttdoc">

This property holds the border's grouped property.

</div>

<div class="ttdef">

**Definition**
[shadowedrectangle.h:183](shadowedrectangle_8h_source.html#l00183)

</div>

</div>

<div id="aclassShadowedRectangle_html_ae4668c4ff7ccbecef995bea74ace6ce7"
class="ttc">

<div class="ttname">

[ShadowedRectangle::shadow](classShadowedRectangle.html#ae4668c4ff7ccbecef995bea74ace6ce7)

</div>

<div class="ttdeci">

ShadowGroup \* shadow

</div>

<div class="ttdoc">

This property group holds the shadow's properties.

</div>

<div class="ttdef">

**Definition**
[shadowedrectangle.h:210](shadowedrectangle_8h_source.html#l00210)

</div>

</div>

<div id="aclassShadowedRectangle_html_af30a7e15ab7675d9281b317ae3ec5126"
class="ttc">

<div class="ttname">

[ShadowedRectangle::corners](classShadowedRectangle.html#af30a7e15ab7675d9281b317ae3ec5126)

</div>

<div class="ttdeci">

CornersGroup \* corners

</div>

<div class="ttdoc">

This property holds the corners grouped property.

</div>

<div class="ttdef">

**Definition**
[shadowedrectangle.h:236](shadowedrectangle_8h_source.html#l00236)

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
