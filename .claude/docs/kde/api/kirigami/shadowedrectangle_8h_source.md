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

shadowedrectangle.h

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
7</span><span class="preprocessor">\#pragma once</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include \<QQuickItem\></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<memory\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include \<QQmlEngine\></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="keyword">class </span>ShaderNode;

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="keyword">class </span>BorderGroup :
<span class="keyword">public</span> QObject

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>{

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span> Q_OBJECT

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span> QML_ELEMENT

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>
QML_UNCREATABLE(<span class="stringliteral">""</span>)

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>
Q_PROPERTY(qreal width READ width WRITE setWidth NOTIFY changed FINAL)

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>
Q_PROPERTY(QColor color READ color WRITE setColor NOTIFY changed FINAL)

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>public:

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span> explicit
BorderGroup(QObject \*parent =
<span class="keywordtype">nullptr</span>);

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span> qreal width()
const;

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>
<span class="keywordtype">void</span> setWidth(qreal newWidth);

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> QColor color()
const;

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>
<span class="keywordtype">void</span> setColor(const QColor &newColor);

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> Q_SIGNAL
<span class="keywordtype">void</span> changed();

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> inline
<span class="keywordtype">bool</span> isEnabled()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="keyword"> </span>{

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>
<span class="keywordflow">return</span> !qFuzzyIsNull(m_width);

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span> }

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="keyword">private</span>:

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> qreal m_width =
0.0;

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> QColor m_color
= Qt::black;

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>};

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="keyword">class </span>ShadowGroup :
<span class="keyword">public</span> QObject

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>{

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> Q_OBJECT

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span> QML_ELEMENT

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
QML_UNCREATABLE(<span class="stringliteral">""</span>)

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>
Q_PROPERTY(qreal size READ size WRITE setSize NOTIFY changed FINAL)

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
Q_PROPERTY(qreal xOffset READ xOffset WRITE setXOffset NOTIFY changed
FINAL)

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
Q_PROPERTY(qreal yOffset READ yOffset WRITE setYOffset NOTIFY changed
FINAL)

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
Q_PROPERTY(QColor color READ color WRITE setColor NOTIFY changed FINAL)

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>public:

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span> explicit
ShadowGroup(QObject \*parent =
<span class="keywordtype">nullptr</span>);

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span> qreal size()
const;

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>
<span class="keywordtype">void</span> setSize(qreal newSize);

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> qreal xOffset()
const;

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>
<span class="keywordtype">void</span> setXOffset(qreal newXOffset);

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> qreal yOffset()
const;

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>
<span class="keywordtype">void</span> setYOffset(qreal newYOffset);

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> QColor color()
const;

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>
<span class="keywordtype">void</span> setColor(const QColor
&newShadowColor);

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span> Q_SIGNAL
<span class="keywordtype">void</span> changed();

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>private:

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> qreal m_size =
0.0;

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> qreal m_xOffset
= 0.0;

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> qreal m_yOffset
= 0.0;

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span> QColor m_color
= Qt::black;

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>};

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>class
CornersGroup : public QObject

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>{

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> Q_OBJECT

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span> QML_ELEMENT

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>
QML_UNCREATABLE(<span class="stringliteral">""</span>)

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>
Q_PROPERTY(qreal topLeftRadius READ topLeft WRITE setTopLeft NOTIFY
changed FINAL)

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>
Q_PROPERTY(qreal topRightRadius READ topRight WRITE setTopRight NOTIFY
changed FINAL)

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>
Q_PROPERTY(qreal bottomLeftRadius READ bottomLeft WRITE setBottomLeft
NOTIFY changed FINAL)

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>
Q_PROPERTY(qreal bottomRightRadius READ bottomRight WRITE setBottomRight
NOTIFY changed FINAL)

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>public:

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span> explicit
CornersGroup(QObject \*parent =
<span class="keywordtype">nullptr</span>);

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span> qreal
topLeft() const;

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>
<span class="keywordtype">void</span> setTopLeft(qreal newTopLeft);

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span> qreal
topRight() const;

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>
<span class="keywordtype">void</span> setTopRight(qreal newTopRight);

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span> qreal
bottomLeft() const;

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
<span class="keywordtype">void</span> setBottomLeft(qreal
newBottomLeft);

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span> qreal
bottomRight() const;

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>
<span class="keywordtype">void</span> setBottomRight(qreal
newBottomRight);

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span> Q_SIGNAL
<span class="keywordtype">void</span> changed();

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> QVector4D
toVector4D(<span class="keywordtype">float</span> all) const;

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>private:

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>
<span class="keywordtype">float</span> m_topLeft = -1.0;

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>
<span class="keywordtype">float</span> m_topRight = -1.0;

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>
<span class="keywordtype">float</span> m_bottomLeft = -1.0;

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>
<span class="keywordtype">float</span> m_bottomRight = -1.0;

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>};

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><span class="comment"> \* \qmltype ShadowedRectangle</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="comment"> \* \inqmlmodule
org.kde.kirigami.primitives</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><span class="comment"> \* \inherits Item</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"> \* \brief A rectangle with a shadow
behind it.</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="comment"> \* This item will render a rectangle,
with a shadow below it. The rendering is done</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"> \* using distance fields, which provide
greatly improved performance. The shadow is</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
134</span><span class="comment"> \* rendered outside of the item's
bounds, so the item's width and height are the</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
135</span><span class="comment"> \* rectangle's width and height.</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
136</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment"> \* \since 5.69</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00139" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00139"></span><span class="lineno">
<a href="classShadowedRectangle.html" class="line">139</a></span>class
ShadowedRectangle : public QQuickItem

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>{

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span> Q_OBJECT

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>
QML_ELEMENT<span class="comment"></span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
143</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
144</span><span class="comment"> \* \qmlproperty real
ShadowedRectangle::radius</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="comment"> \* \brief This property holds the radii
of the rectangle's corners.</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
148</span><span class="comment"> \* This is the amount of rounding to
apply to all of the rectangle's</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
149</span><span class="comment"> \* corners, in pixels. Each corner can
have a different radius.</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
150</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno">
151</span><span class="comment"> \* default: 0</span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno">
152</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno">
<a href="classShadowedRectangle.html#abde52493bc5335585e6cc91b4e341bf7"
class="line">153</a></span> Q_PROPERTY(qreal
<a href="classShadowedRectangle.html#abde52493bc5335585e6cc91b4e341bf7"
class="code hl_property">radius</a> READ
<a href="classShadowedRectangle.html#abde52493bc5335585e6cc91b4e341bf7"
class="code hl_property">radius</a> WRITE setRadius NOTIFY radiusChanged
FINAL)

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno">
156</span><span class="comment"> \* \qmlproperty color
ShadowedRectangle::color</span>

</div>

<div class="line">

<span id="l00157"></span><span class="lineno">
157</span><span class="comment"> \* \brief This property holds the
rectangle's color.</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno">
158</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno">
159</span><span class="comment"> \* Full RGBA colors are
supported.</span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno">
160</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno">
161</span><span class="comment"> \* default: Qt.white</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno">
162</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno">
<a href="classShadowedRectangle.html#a5404a2f8da1a19641bcd2a89956aa694"
class="line">163</a></span> Q_PROPERTY(QColor
<a href="classShadowedRectangle.html#a5404a2f8da1a19641bcd2a89956aa694"
class="code hl_property">color</a> READ
<a href="classShadowedRectangle.html#a5404a2f8da1a19641bcd2a89956aa694"
class="code hl_property">color</a> WRITE setColor NOTIFY colorChanged
FINAL)

</div>

<div class="line">

<span id="l00164"></span><span class="lineno">
164</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno">
165</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00166"></span><span class="lineno">
166</span><span class="comment"> \* \qmlproperty real
ShadowedRectangle::border.width</span>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno">
167</span><span class="comment"> \* \qmlproperty color
ShadowedRectangle::border.color</span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno">
168</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno">
169</span><span class="comment"> \* \brief This property holds the
border's grouped property.</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno">
170</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno">
171</span><span class="comment"> \* width: The border's width in pixels.
Default: 0</span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno">
172</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno">
173</span><span class="comment"> \* color: The border's color. Full RGBA
colors are supported. Default: Qt.black</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno">
174</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno">
175</span><span class="comment"> \* Example usage:</span>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno">
176</span><span class="comment"> \* \code</span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno">
177</span><span class="comment"> \* Kirigami.ShadowedRectangle {</span>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno">
178</span><span class="comment"> \* border.width: 2</span>

</div>

<div class="line">

<span id="l00179"></span><span class="lineno">
179</span><span class="comment"> \* border.color:
Kirigami.Theme.textColor</span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno">
180</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno">
181</span><span class="comment"> \* \endcode</span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno">
182</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno">
<a href="classShadowedRectangle.html#ada27707c0139391160206ce89a3fc490"
class="line">183</a></span> Q_PROPERTY(BorderGroup
\*<a href="classShadowedRectangle.html#ada27707c0139391160206ce89a3fc490"
class="code hl_property">border</a> READ
<a href="classShadowedRectangle.html#ada27707c0139391160206ce89a3fc490"
class="code hl_property">border</a> CONSTANT FINAL)

</div>

<div class="line">

<span id="l00184"></span><span class="lineno">
184</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00185"></span><span class="lineno">
185</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno">
186</span><span class="comment"> \* \qmlproperty real
ShadowedRectangle::shadow.size</span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno">
187</span><span class="comment"> \* \qmlproperty real
ShadowedRectangle::shadow.xOffset</span>

</div>

<div class="line">

<span id="l00188"></span><span class="lineno">
188</span><span class="comment"> \* \qmlproperty real
ShadowedRectangle::shadow.yOffset</span>

</div>

<div class="line">

<span id="l00189"></span><span class="lineno">
189</span><span class="comment"> \* \qmlproperty color
ShadowedRectangle::shadow.color</span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno">
190</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00191"></span><span class="lineno">
191</span><span class="comment"> \* \brief This property group holds the
shadow's properties.</span>

</div>

<div class="line">

<span id="l00192"></span><span class="lineno">
192</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno">
193</span><span class="comment"> \* size: The shadow's approximate size
in pixels. Note: The actual shadow size can be less than this value due
to falloff. Default: 0px</span>

</div>

<div class="line">

<span id="l00194"></span><span class="lineno">
194</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00195"></span><span class="lineno">
195</span><span class="comment"> \* xOffset: The shadow's offset in
pixels on the X axis. Default: 0px</span>

</div>

<div class="line">

<span id="l00196"></span><span class="lineno">
196</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno">
197</span><span class="comment"> \* yOffset: The shadow's offset in
pixels on the Y axis. Default: 0px</span>

</div>

<div class="line">

<span id="l00198"></span><span class="lineno">
198</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00199"></span><span class="lineno">
199</span><span class="comment"> \* color: The shadow's color. Full RGBA
colors are supported. Default: Qt.black</span>

</div>

<div class="line">

<span id="l00200"></span><span class="lineno">
200</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00201"></span><span class="lineno">
201</span><span class="comment"> \* Example usage:</span>

</div>

<div class="line">

<span id="l00202"></span><span class="lineno">
202</span><span class="comment"> \* \code</span>

</div>

<div class="line">

<span id="l00203"></span><span class="lineno">
203</span><span class="comment"> \* Kirigami.ShadowedRectangle {</span>

</div>

<div class="line">

<span id="l00204"></span><span class="lineno">
204</span><span class="comment"> \* shadow.size: 20</span>

</div>

<div class="line">

<span id="l00205"></span><span class="lineno">
205</span><span class="comment"> \* shadow.xOffset: 5</span>

</div>

<div class="line">

<span id="l00206"></span><span class="lineno">
206</span><span class="comment"> \* shadow.yOffset: 5</span>

</div>

<div class="line">

<span id="l00207"></span><span class="lineno">
207</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00208"></span><span class="lineno">
208</span><span class="comment"> \* \endcode</span>

</div>

<div class="line">

<span id="l00209"></span><span class="lineno">
209</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00210"></span><span class="lineno">
<a href="classShadowedRectangle.html#ae4668c4ff7ccbecef995bea74ace6ce7"
class="line">210</a></span> Q_PROPERTY(ShadowGroup
\*<a href="classShadowedRectangle.html#ae4668c4ff7ccbecef995bea74ace6ce7"
class="code hl_property">shadow</a> READ
<a href="classShadowedRectangle.html#ae4668c4ff7ccbecef995bea74ace6ce7"
class="code hl_property">shadow</a> CONSTANT FINAL)

</div>

<div class="line">

<span id="l00211"></span><span class="lineno">
211</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00212"></span><span class="lineno">
212</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00213"></span><span class="lineno">
213</span><span class="comment"> \* \qmlproperty real
ShadowedRectangle::corners.topLeftRadius</span>

</div>

<div class="line">

<span id="l00214"></span><span class="lineno">
214</span><span class="comment"> \* \qmlproperty real
ShadowedRectangle::corners.topRightRadius</span>

</div>

<div class="line">

<span id="l00215"></span><span class="lineno">
215</span><span class="comment"> \* \qmlproperty real
ShadowedRectangle::corners.bottomLeftRadius</span>

</div>

<div class="line">

<span id="l00216"></span><span class="lineno">
216</span><span class="comment"> \* \qmlproperty real
ShadowedRectangle::corners.bottomRightRadius</span>

</div>

<div class="line">

<span id="l00217"></span><span class="lineno">
217</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00218"></span><span class="lineno">
218</span><span class="comment"> \* \brief This property holds the
corners grouped property</span>

</div>

<div class="line">

<span id="l00219"></span><span class="lineno">
219</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00220"></span><span class="lineno">
220</span><span class="comment"> \* Note that the values from this group
override the radius property for the</span>

</div>

<div class="line">

<span id="l00221"></span><span class="lineno">
221</span><span class="comment"> \* corner they affect.</span>

</div>

<div class="line">

<span id="l00222"></span><span class="lineno">
222</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00223"></span><span class="lineno">
223</span><span class="comment"> \* Setting any value to -1 indicates
that the value should be ignored.</span>

</div>

<div class="line">

<span id="l00224"></span><span class="lineno">
224</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00225"></span><span class="lineno">
225</span><span class="comment"> \* The default value is -1</span>

</div>

<div class="line">

<span id="l00226"></span><span class="lineno">
226</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00227"></span><span class="lineno">
227</span><span class="comment"> \* Example usage:</span>

</div>

<div class="line">

<span id="l00228"></span><span class="lineno">
228</span><span class="comment"> \* \code</span>

</div>

<div class="line">

<span id="l00229"></span><span class="lineno">
229</span><span class="comment"> \* Kirigami.ShadowedRectangle {</span>

</div>

<div class="line">

<span id="l00230"></span><span class="lineno">
230</span><span class="comment"> \* corners.topLeftRadius: 4</span>

</div>

<div class="line">

<span id="l00231"></span><span class="lineno">
231</span><span class="comment"> \* corners.topRightRadius: 5</span>

</div>

<div class="line">

<span id="l00232"></span><span class="lineno">
232</span><span class="comment"> \* corners.bottomLeftRadius: 2</span>

</div>

<div class="line">

<span id="l00233"></span><span class="lineno">
233</span><span class="comment"> \* corners.bottomRightRadius: 10</span>

</div>

<div class="line">

<span id="l00234"></span><span class="lineno">
234</span><span class="comment"> \* \endcode</span>

</div>

<div class="line">

<span id="l00235"></span><span class="lineno">
235</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00236"></span><span class="lineno">
<a href="classShadowedRectangle.html#af30a7e15ab7675d9281b317ae3ec5126"
class="line">236</a></span> Q_PROPERTY(CornersGroup
\*<a href="classShadowedRectangle.html#af30a7e15ab7675d9281b317ae3ec5126"
class="code hl_property">corners</a> READ
<a href="classShadowedRectangle.html#af30a7e15ab7675d9281b317ae3ec5126"
class="code hl_property">corners</a> CONSTANT FINAL)

</div>

<div class="line">

<span id="l00237"></span><span class="lineno">
237</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00238"></span><span class="lineno">
238</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00239"></span><span class="lineno">
239</span><span class="comment"> \* \qmlproperty enumeration
ShadowedRectangle::renderType</span>

</div>

<div class="line">

<span id="l00240"></span><span class="lineno">
240</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00241"></span><span class="lineno">
241</span><span class="comment"> \* \brief This property holds the
rectangle's render mode.</span>

</div>

<div class="line">

<span id="l00242"></span><span class="lineno">
242</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00243"></span><span class="lineno">
243</span><span class="comment"> \* \qmlenumeratorsfrom
ShadowedRectangle::RenderType</span>

</div>

<div class="line">

<span id="l00244"></span><span class="lineno">
244</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00245"></span><span class="lineno">
245</span><span class="comment"> \* default: RenderType.Auto</span>

</div>

<div class="line">

<span id="l00246"></span><span class="lineno">
246</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00247"></span><span class="lineno">
<a href="classShadowedRectangle.html#a7e2799a0b14dbebf0fdbebbe02294fa3"
class="line">247</a></span>
Q_PROPERTY(<a href="classShadowedRectangle.html#a7f2ae825393449610c8a4def3407cf66"
class="code hl_enumeration">RenderType</a>
<a href="classShadowedRectangle.html#a7e2799a0b14dbebf0fdbebbe02294fa3"
class="code hl_property">renderType</a> READ
<a href="classShadowedRectangle.html#a7e2799a0b14dbebf0fdbebbe02294fa3"
class="code hl_property">renderType</a> WRITE setRenderType NOTIFY
renderTypeChanged FINAL)

</div>

<div class="line">

<span id="l00248"></span><span class="lineno">
248</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00249"></span><span class="lineno">
249</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00250"></span><span class="lineno">
250</span><span class="comment"> \* \qmlproperty bool
ShadowedRectangle::softwareRendering</span>

</div>

<div class="line">

<span id="l00251"></span><span class="lineno">
251</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00252"></span><span class="lineno">
252</span><span class="comment"> \* \brief This property tells whether
software rendering is being used.</span>

</div>

<div class="line">

<span id="l00253"></span><span class="lineno">
253</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00254"></span><span class="lineno">
254</span><span class="comment"> \* default: false</span>

</div>

<div class="line">

<span id="l00255"></span><span class="lineno">
255</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00256"></span><span class="lineno">
<a href="classShadowedRectangle.html#a538e50fcea1e1c44a028cee4c1744c0c"
class="line">256</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span>
<a href="classShadowedRectangle.html#a538e50fcea1e1c44a028cee4c1744c0c"
class="code hl_property">softwareRendering</a> READ isSoftwareRendering
NOTIFY softwareRenderingChanged FINAL)

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span>

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span>public:

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span>
ShadowedRectangle(QQuickItem \*parent =
<span class="keywordtype">nullptr</span>);

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span>
~ShadowedRectangle() override;

</div>

<div class="line">

<span id="l00261"></span><span class="lineno">
261</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00262"></span><span class="lineno">
262</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00263"></span><span class="lineno">
263</span><span class="comment"> \* \brief Available rendering types for
ShadowedRectangle.</span>

</div>

<div class="line">

<span id="l00264"></span><span class="lineno">
264</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00265"></span><span class="lineno">
265</span><span class="comment"> \* \value Auto Automatically determine
the optimal rendering type. This will use the highest rendering quality
possible, falling back to lower quality if</span>

</div>

<div class="line">

<span id="l00266"></span><span class="lineno">
266</span><span class="comment"> \* the hardware doesn't support it. It
will use software rendering if the QtQuick scene graph is set to use
software rendering.</span>

</div>

<div class="line">

<span id="l00267"></span><span class="lineno">
267</span><span class="comment"> \* \value HighQuality Use the highest
rendering quality possible, even if the hardware might not be able to
handle it normally.</span>

</div>

<div class="line">

<span id="l00268"></span><span class="lineno">
268</span><span class="comment"> \* \value LowQuality Use the lowest
rendering quality, even if the hardware could handle higher quality
rendering. This might result in certain effects</span>

</div>

<div class="line">

<span id="l00269"></span><span class="lineno">
269</span><span class="comment"> \* being omitted, like shadows.</span>

</div>

<div class="line">

<span id="l00270"></span><span class="lineno">
270</span><span class="comment"> \* \value Software Always use software
rendering for this rectangle. Software rendering is intended as a
fallback when the QtQuick scene graph is configured</span>

</div>

<div class="line">

<span id="l00271"></span><span class="lineno">
271</span><span class="comment"> \* to use software rendering. It will
result in a number of missing features, like shadows and multiple corner
radii.</span>

</div>

<div class="line">

<span id="l00272"></span><span class="lineno">
272</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00273" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00273"></span><span class="lineno">
<a href="classShadowedRectangle.html#a7f2ae825393449610c8a4def3407cf66"
class="line">273</a></span> enum
<a href="classShadowedRectangle.html#a7f2ae825393449610c8a4def3407cf66"
class="code hl_enumeration">RenderType</a> {

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span> Auto,

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span> HighQuality,

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span> LowQuality,

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span> Software

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span> };

</div>

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span>
Q_ENUM(RenderType)

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span>

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span> BorderGroup
\*border() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span> ShadowGroup
\*shadow() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span> CornersGroup
\*corners() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span>

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span> qreal radius()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span>
<span class="keywordtype">void</span> setRadius(qreal newRadius);

</div>

<div class="line">

<span id="l00287"></span><span class="lineno"> 287</span> Q_SIGNAL
<span class="keywordtype">void</span> radiusChanged();

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span>

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> 289</span> QColor color()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span>
<span class="keywordtype">void</span>
setColor(<span class="keyword">const</span> QColor &newColor);

</div>

<div class="line">

<span id="l00291"></span><span class="lineno"> 291</span> Q_SIGNAL
<span class="keywordtype">void</span> colorChanged();

</div>

<div class="line">

<span id="l00292"></span><span class="lineno"> 292</span>

</div>

<div class="line">

<span id="l00293"></span><span class="lineno"> 293</span> RenderType
renderType() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00294"></span><span class="lineno"> 294</span>
<span class="keywordtype">void</span> setRenderType(RenderType
renderType);

</div>

<div class="line">

<span id="l00295"></span><span class="lineno"> 295</span> Q_SIGNAL
<span class="keywordtype">void</span> renderTypeChanged();

</div>

<div class="line">

<span id="l00296"></span><span class="lineno"> 296</span>

</div>

<div class="line">

<span id="l00297"></span><span class="lineno"> 297</span>
<span class="keywordtype">void</span> componentComplete()
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00298"></span><span class="lineno"> 298</span>

</div>

<div class="line">

<span id="l00299"></span><span class="lineno"> 299</span>Q_SIGNALS:

</div>

<div class="line">

<span id="l00300"></span><span class="lineno"> 300</span>
<span class="keywordtype">void</span> softwareRenderingChanged();

</div>

<div class="line">

<span id="l00301"></span><span class="lineno"> 301</span>

</div>

<div class="line">

<span id="l00302"></span><span class="lineno">
302</span><span class="keyword">protected</span>:

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> 303</span>
<span class="keywordtype">bool</span> isSoftwareRendering()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00304"></span><span class="lineno"> 304</span>
<span class="keywordtype">bool</span> isLowPowerRendering()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span>

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span> QSGNode
\*updatePaintNode(QSGNode \*node, QQuickItem::UpdatePaintNodeData
\*data) <span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00307"></span><span class="lineno"> 307</span>
<span class="keywordtype">void</span> updateShaderNode(ShaderNode
\*shaderNode);

</div>

<div class="line">

<span id="l00308"></span><span class="lineno"> 308</span>

</div>

<div class="line">

<span id="l00309"></span><span class="lineno">
309</span><span class="keyword">private</span>:

</div>

<div class="line">

<span id="l00310"></span><span class="lineno"> 310</span>
<span class="keyword">const</span> std::unique_ptr\<BorderGroup\>
m_border;

</div>

<div class="line">

<span id="l00311"></span><span class="lineno"> 311</span>
<span class="keyword">const</span> std::unique_ptr\<ShadowGroup\>
m_shadow;

</div>

<div class="line">

<span id="l00312"></span><span class="lineno"> 312</span>
<span class="keyword">const</span> std::unique_ptr\<CornersGroup\>
m_corners;

</div>

<div class="line">

<span id="l00313"></span><span class="lineno"> 313</span> qreal m_radius
= 0.0;

</div>

<div class="line">

<span id="l00314"></span><span class="lineno"> 314</span> QColor m_color
= Qt::white;

</div>

<div class="line">

<span id="l00315"></span><span class="lineno"> 315</span> RenderType
m_renderType = RenderType::Auto;

</div>

<div class="line">

<span id="l00316"></span><span class="lineno"> 316</span>};

</div>

</div>

<div id="aclassShadowedRectangle_html_a538e50fcea1e1c44a028cee4c1744c0c"
class="ttc">

<div class="ttname">

[ShadowedRectangle::softwareRendering](classShadowedRectangle.html#a538e50fcea1e1c44a028cee4c1744c0c)

</div>

<div class="ttdeci">

bool softwareRendering

</div>

<div class="ttdoc">

This property tells whether software rendering is being used.

</div>

<div class="ttdef">

**Definition** [shadowedrectangle.h:256](#l00256)

</div>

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

**Definition** [shadowedrectangle.h:163](#l00163)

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

**Definition** [shadowedrectangle.h:247](#l00247)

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

**Definition** [shadowedrectangle.h:273](#l00273)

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

**Definition** [shadowedrectangle.h:153](#l00153)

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

**Definition** [shadowedrectangle.h:183](#l00183)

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

**Definition** [shadowedrectangle.h:210](#l00210)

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

**Definition** [shadowedrectangle.h:236](#l00236)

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
