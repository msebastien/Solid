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

shadowedtexture.cpp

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
7</span><span class="preprocessor">\#include "shadowedtexture.h"</span>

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
18</span>ShadowedTexture::ShadowedTexture(QQuickItem \*parentItem)

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span> :
<a href="classShadowedRectangle.html"
class="code hl_class">ShadowedRectangle</a>(parentItem)

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>{

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>}

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span>ShadowedTexture::~ShadowedTexture()

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>{

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>}

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>QQuickItem
\*<a href="classShadowedTexture.html#ab8c8217f59f95104af149e8d2562a089"
class="code hl_property">ShadowedTexture::source</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>
<span class="keywordflow">return</span> m_source;

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>}

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="keywordtype">void</span>
ShadowedTexture::setSource(QQuickItem \*newSource)

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>{

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>
<span class="keywordflow">if</span> (newSource == m_source) {

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> }

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span> m_source =
newSource;

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> m_sourceChanged
= <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>
<span class="keywordflow">if</span> (m_source &&
!m_source-\>parentItem()) {

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
m_source-\>setParentItem(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> }

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
<span class="keywordflow">if</span> (!isSoftwareRendering()) {

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> update();

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span> }

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span> Q_EMIT
sourceChanged();

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>}

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>QSGNode
\*ShadowedTexture::updatePaintNode(QSGNode \*node,
QQuickItem::UpdatePaintNodeData \*data)

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>{

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span> Q_UNUSED(data)

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>
<span class="keywordflow">if</span> (boundingRect().isEmpty()) {

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
<span class="keyword">delete</span> node;

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span> }

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
<span class="keywordflow">if</span> (isSoftwareRendering()) {

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>
<span class="keyword">auto</span> rectangleNode =
<span class="keyword">static_cast\<</span>SoftwareRectangleNode
\*<span class="keyword">\></span>(node);

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>
<span class="keywordflow">if</span> (!rectangleNode) {

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span> rectangleNode =
<span class="keyword">new</span> SoftwareRectangleNode{};

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span> }

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>
rectangleNode-\>setRect(boundingRect());

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>
rectangleNode-\>setWindow(window());

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
rectangleNode-\>setColor(<a href="classShadowedRectangle.html#a5404a2f8da1a19641bcd2a89956aa694"
class="code hl_property">color</a>());

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>
rectangleNode-\>setRadius(<a href="classShadowedRectangle.html#abde52493bc5335585e6cc91b4e341bf7"
class="code hl_property">radius</a>());

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>
rectangleNode-\>setBorderWidth(<a href="classShadowedRectangle.html#ada27707c0139391160206ce89a3fc490"
class="code hl_property">border</a>()-\>width());

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>
rectangleNode-\>setBorderColor(<a href="classShadowedRectangle.html#ada27707c0139391160206ce89a3fc490"
class="code hl_property">border</a>()-\><a href="classShadowedRectangle.html#a5404a2f8da1a19641bcd2a89956aa694"
class="code hl_property">color</a>());

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>
<span class="keywordflow">if</span> (m_source) {

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>
rectangleNode-\>setTextureProvider(m_source-\>textureProvider());

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span> }

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>
<span class="keywordflow">return</span> rectangleNode;

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> }

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>
<span class="keyword">auto</span> shaderNode =
<span class="keyword">static_cast\<</span>ShaderNode
\*<span class="keyword">\></span>(node);

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>
<span class="keywordflow">if</span> (!shaderNode) {

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> shaderNode =
<span class="keyword">new</span> ShaderNode{};

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span> }

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span> QString shader
= u<span class="stringliteral">"shadowed"</span>\_s;

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>
<span class="keywordflow">if</span>
(<a href="classShadowedRectangle.html#ada27707c0139391160206ce89a3fc490"
class="code hl_property">border</a>()-\>isEnabled()) {

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> shader +=
u<span class="stringliteral">"\_border"</span>\_s;

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> }

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>
<span class="keywordflow">if</span> (m_source) {

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> shader +=
u<span class="stringliteral">"\_texture"</span>\_s;

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> shader +=
u<span class="stringliteral">"\_rectangle"</span>\_s;

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> }

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>
<span class="keywordflow">if</span> (isLowPowerRendering()) {

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> shader +=
u<span class="stringliteral">"\_lowpower"</span>\_s;

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span> }

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>
shaderNode-\>setShader(shader);

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>
shaderNode-\>setUniformBufferSize(<span class="keyword">sizeof</span>(<span class="keywordtype">float</span>)
\* 40);

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>
updateShaderNode(shaderNode);

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
<span class="keywordflow">if</span> (m_source) {

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
shaderNode-\>setTexture(0, m_source-\>textureProvider());

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
<span class="keywordflow">if</span> (smooth()) {

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
shaderNode-\>setTextureFiltering(0, QSGTexture::Filtering::Linear);

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>
shaderNode-\>setTextureFiltering(0, QSGTexture::Filtering::Nearest);

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span> }

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span> }

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
shaderNode-\>update();

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>
<span class="keywordflow">return</span> shaderNode;

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>}

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="preprocessor">\#include
"moc_shadowedtexture.cpp"</span>

</div>

<div id="aclassShadowedRectangle_html" class="ttc">

<div class="ttname">

[ShadowedRectangle](classShadowedRectangle.html)

</div>

<div class="ttdoc">

A rectangle with a shadow behind it.

</div>

<div class="ttdef">

**Definition**
[shadowedrectangle.h:140](shadowedrectangle_8h_source.html#l00139)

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

**Definition**
[shadowedrectangle.h:163](shadowedrectangle_8h_source.html#l00163)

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

<div id="aclassShadowedTexture_html_ab8c8217f59f95104af149e8d2562a089"
class="ttc">

<div class="ttname">

[ShadowedTexture::source](classShadowedTexture.html#ab8c8217f59f95104af149e8d2562a089)

</div>

<div class="ttdeci">

QML_ELEMENTQQuickItem \* source

</div>

<div class="ttdef">

**Definition**
[shadowedtexture.h:37](shadowedtexture_8h_source.html#l00037)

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
