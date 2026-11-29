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

shadernode.cpp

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2025 Arjen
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
7</span><span class="preprocessor">\#include "shadernode.h"</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include "shadermaterial.h"</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include "texturecache.h"</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="keyword">struct </span>VertexLayout {

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>
<span class="keyword">using </span>RectPropertyFunction = qreal
(QRectF::\*)() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>
RectPropertyFunction x;

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>
RectPropertyFunction y;

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>};

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="keyword">static</span>
<span class="keyword">const</span> std::array\<VertexLayout, 4\>
Vertices = {

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span> VertexLayout{.x
= &QRectF::left, .y = &QRectF::top},

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span> VertexLayout{.x
= &QRectF::left, .y = &QRectF::bottom},

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span> VertexLayout{.x
= &QRectF::right, .y = &QRectF::top},

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span> VertexLayout{.x
= &QRectF::right, .y = &QRectF::bottom},

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>};

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span>ShaderNode::ShaderNode()

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span> :
m_rect(QRectF{0.0, 0.0, 1.0, 1.0})

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> , m_uvs(16,
QRectF{0.0, 0.0, 1.0, 1.0})

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>{

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>
setFlags(QSGNode::OwnsGeometry \| QSGNode::OwnsMaterial \|
QSGNode::UsePreprocess);

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>}

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span>ShaderNode::~ShaderNode() noexcept

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>{

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
texture : std::as_const(m_textures)) {

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>
<span class="keywordflow">if</span> (texture.provider) {

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>
texture.provider-\>disconnect(texture.providerConnection);

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span> }

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> }

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
<span class="keyword">delete</span>\[\] m_attributeSet-\>attributes;

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>
<span class="keyword">delete</span> m_attributeSet;

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>}

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="keywordtype">void</span> ShaderNode::preprocess()

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>{

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
<span class="keyword">auto</span> &info : std::as_const(m_textures)) {

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>
<span class="keywordflow">if</span> (info.provider) {

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>
preprocessTexture(info);

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span> }

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> }

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>}

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>QRectF
ShaderNode::rect()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>
<span class="keywordflow">return</span> m_rect;

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>}

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="keywordtype">void</span>
ShaderNode::setRect(<span class="keyword">const</span> QRectF &newRect)

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>{

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>
<span class="keywordflow">if</span> (newRect == m_rect) {

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span> }

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span> m_rect =
newRect;

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>
m_geometryUpdateNeeded = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>}

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>QRectF
ShaderNode::uvs(TextureChannel channel)<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>
Q_ASSERT(channel \< m_textureChannels);

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>
<span class="keywordflow">return</span> m_uvs\[channel\];

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>}

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="keywordtype">void</span>
ShaderNode::setUVs(TextureChannel channel,
<span class="keyword">const</span> QRectF &newUvs)

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>{

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>
Q_ASSERT(channel \< m_textureChannels);

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>
<span class="keywordflow">if</span> (newUvs == m_uvs\[channel\]) {

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> }

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>
m_uvs\[channel\] = newUvs;

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
m_geometryUpdateNeeded = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>}

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>QSGMaterialType
\*ShaderNode::materialVariant()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>
<span class="keywordflow">return</span> m_materialVariant;

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>}

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="keywordtype">void</span>
ShaderNode::setMaterialVariant(QSGMaterialType \*variant)

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>{

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>
<span class="keywordflow">if</span> (variant == m_materialVariant) {

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> }

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>
m_materialVariant = variant;

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>
<span class="keyword">auto</span> newMaterial =
createMaterialVariant(m_materialVariant);

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>
<span class="keywordflow">if</span> (newMaterial) {

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>
m_shaderMaterial =
<span class="keyword">dynamic_cast\<</span>ShaderMaterial
\*<span class="keyword">\></span>(newMaterial);

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>
setMaterial(newMaterial);

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
markDirty(QSGNode::DirtyMaterial);

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span> }

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>}

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="keywordtype">void</span>
ShaderNode::setShader(<span class="keyword">const</span> QString
&shader)

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>{

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>
setMaterialVariant(ShaderMaterial::typeForName(shader));

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>}

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="keywordtype">void</span>
ShaderNode::setUniformBufferSize(qsizetype size)

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>{

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>
<span class="keywordflow">if</span> (!m_shaderMaterial) {

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span> }

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>
m_shaderMaterial-\>setUniformBufferSize(size);

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>}

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span>std::span\<char\> ShaderNode::uniformData()

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>{

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>
<span class="keywordflow">if</span> (!m_shaderMaterial) {

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>
<span class="keywordflow">return</span> std::span\<char\>{};

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span> }

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
<span class="keywordflow">return</span>
m_shaderMaterial-\>uniformData();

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
ShaderNode::setTextureChannels(<span class="keywordtype">unsigned</span>
<span class="keywordtype">char</span> count)

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>{

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>
<span class="keywordflow">if</span> (count == m_textureChannels) {

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span> }

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>
m_textureChannels = std::clamp(count, uint8_t(1), uint8_t(16));

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>
<span class="keywordflow">if</span> (geometry()) {

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>
setGeometry(<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>
<span class="keyword">delete</span>\[\] m_attributeSet-\>attributes;

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>
<span class="keyword">delete</span> m_attributeSet;

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span> }

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span>
<span class="keywordflow">while</span> (m_textures.size() \> count) {

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>
m_textures.removeLast();

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span> }

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span>
m_geometryUpdateNeeded = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>}

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno">
152</span><span class="keywordtype">void</span>
ShaderNode::setTexture(TextureChannel channel,
<span class="keyword">const</span> QImage &image, QQuickWindow \*window,
QQuickWindow::CreateTextureOptions options)

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>{

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>
<span class="keywordflow">if</span> (!m_shaderMaterial) {

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span> }

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>
<span class="keyword">auto</span> texture =
TextureCache::loadTexture(window, image, options);

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>
<span class="keywordflow">if</span> (!texture) {

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span> }

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>
<span class="keyword">auto</span> info = TextureInfo{

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span> .channel =
channel,

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span> .options =
options,

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span> .texture =
texture,

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span> .provider =
<span class="keyword">nullptr</span>,

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>
.providerConnection = {},

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span> };

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>
<span class="keyword">auto</span> itr = std::find_if(m_textures.begin(),
m_textures.end(), \[channel\](<span class="keyword">auto</span> info) {

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span> return
info.channel == channel;

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span> });

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>
<span class="keywordflow">if</span> (itr != m_textures.end()) {

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span> \*itr = info;

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span>
m_textures.append(info);

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span> }

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span>
setUVs(channel, texture-\>normalizedTextureSubRect());

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>
texture-\>setFiltering(QSGTexture::Filtering::Linear);

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span>
m_shaderMaterial-\>setTexture(channel + 1, texture.get());

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span>
markDirty(QSGNode::DirtyMaterial);

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span>}

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span>

</div>

<div class="line">

<span id="l00188"></span><span class="lineno">
188</span><span class="keywordtype">void</span>
ShaderNode::setTexture(TextureChannel channel, QSGTextureProvider
\*provider, QQuickWindow::CreateTextureOptions options)

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span>{

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span>
<span class="keywordflow">if</span> (!m_shaderMaterial) {

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span> }

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span>

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>
<span class="keyword">auto</span> connection =
QObject::connect(provider, &QSGTextureProvider::textureChanged,
\[<span class="keyword">this</span>\]() {

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span>
markDirty(QSGNode::DirtyMaterial);

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span> });

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span>

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span>
<span class="keyword">auto</span> info = TextureInfo{

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span> .channel =
channel,

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span> .options =
options,

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span> .texture =
<span class="keyword">nullptr</span>,

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span> .provider =
provider,

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span>
.providerConnection = connection,

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span> };

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span>

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span>
<span class="keyword">auto</span> itr = std::find_if(m_textures.begin(),
m_textures.end(), \[channel\](<span class="keyword">auto</span> info) {

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span> return
info.channel == channel;

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span> });

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span>
<span class="keywordflow">if</span> (itr != m_textures.end()) {

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span>
<span class="keywordflow">if</span> (itr-\>provider) {

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span>
itr-\>provider-\>disconnect(itr-\>providerConnection);

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span> }

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span> \*itr = info;

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span>
m_textures.append(info);

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span> }

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span>}

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span>

</div>

<div class="line">

<span id="l00219"></span><span class="lineno">
219</span><span class="keywordtype">void</span>
ShaderNode::setTextureFiltering(TextureChannel channel,
QSGTexture::Filtering filtering)

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span>{

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>
<span class="keyword">auto</span> itr = std::find_if(m_textures.begin(),
m_textures.end(), \[channel\](<span class="keyword">auto</span> info) {

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span> return
info.channel == channel;

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span> });

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span>
<span class="keywordflow">if</span> (itr != m_textures.end()) {

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span>
itr-\>filtering = filtering;

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>
<span class="keywordflow">if</span> (itr-\>texture) {

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span>
itr-\>texture-\>setFiltering(filtering);

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span> }

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span> }

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span>}

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span>

</div>

<div class="line">

<span id="l00232"></span><span class="lineno">
232</span><span class="keywordtype">void</span> ShaderNode::update()

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span>{

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span>
<span class="keywordflow">if</span> (m_geometryUpdateNeeded) {

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
attributeCount = 1 + m_textureChannels;

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span>

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span>
<span class="keywordflow">if</span> (!geometry()) {

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span>
QSGGeometry::Attribute \*attributes = <span class="keyword">new</span>
QSGGeometry::Attribute\[attributeCount\];

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span>
attributes\[0\] = QSGGeometry::Attribute::createWithAttributeType(0, 2,
QSGGeometry::FloatType, QSGGeometry::PositionAttribute);

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span>

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span>
<span class="keywordflow">for</span>
(<span class="keywordtype">int</span> i = 0; i \< m_textureChannels;
++i) {

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span>
attributes\[i + 1\] =
QSGGeometry::Attribute::createWithAttributeType(i + 1, 2,
QSGGeometry::FloatType, QSGGeometry::TexCoordAttribute);

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span> }

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span>

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span> m_attributeSet
=

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>
<span class="keyword">new</span> QSGGeometry::AttributeSet{.count =
attributeCount, .stride =
int(<span class="keyword">sizeof</span>(<span class="keywordtype">float</span>))
\* 2 \* attributeCount, .attributes = attributes};

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span>

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span>
setGeometry(<span class="keyword">new</span>
QSGGeometry{\*m_attributeSet, Vertices.size()});

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span> }

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span>

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span>
<span class="keyword">auto</span> vertices =
<span class="keyword">static_cast\<</span><span class="keywordtype">float</span>
\*<span class="keyword">\></span>(geometry()-\>vertexData());

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span>

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span>
<span class="keyword">auto</span> index = 0;

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
layout : Vertices) {

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span>
vertices\[index++\] = (m_rect.\*layout.x)();

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span>
vertices\[index++\] = (m_rect.\*layout.y)();

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span>

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span>
<span class="keywordflow">for</span>
(<span class="keywordtype">int</span> channel = 0; channel \<
m_textureChannels; ++channel) {

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span>
<span class="keyword">auto</span> uv = uvs(channel);

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span>
vertices\[index++\] = (uv.\*layout.x)();

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span>
vertices\[index++\] = (uv.\*layout.y)();

</div>

<div class="line">

<span id="l00262"></span><span class="lineno"> 262</span> }

</div>

<div class="line">

<span id="l00263"></span><span class="lineno"> 263</span> }

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span>

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span>
markDirty(QSGNode::DirtyGeometry);

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span>
m_geometryUpdateNeeded = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span> }

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span>}

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span>

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span>QSGMaterial
\*ShaderNode::createMaterialVariant(QSGMaterialType \*variant)

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span>{

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span>
<span class="keywordflow">return</span> <span class="keyword">new</span>
ShaderMaterial(variant);

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span>}

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span>

</div>

<div class="line">

<span id="l00275"></span><span class="lineno">
275</span><span class="keywordtype">void</span>
ShaderNode::preprocessTexture(<span class="keyword">const</span>
TextureInfo &info)

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span>{

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span>
<span class="keyword">auto</span> provider = info.provider;

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span>
<span class="keywordflow">if</span> (!provider \|\|
!provider-\>texture() \|\| !m_shaderMaterial) {

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span> }

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span>

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span>
<span class="keywordflow">if</span>
(provider-\>texture()-\>isAtlasTexture() &&
!info.options.testFlag(QQuickWindow::TextureCanUseAtlas)) {

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span>
m_shaderMaterial-\>setTexture(info.channel + 1,
provider-\>texture()-\>removedFromAtlas());

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span>
m_shaderMaterial-\>setTexture(info.channel + 1, provider-\>texture());

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span> }

</div>

<div class="line">

<span id="l00287"></span><span class="lineno"> 287</span>
<span class="keywordflow">if</span> (QSGDynamicTexture \*dynamic_texture
= qobject_cast\<QSGDynamicTexture \*\>(provider-\>texture())) {

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span>
dynamic_texture-\>updateTexture();

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> 289</span> }

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span>
m_shaderMaterial-\>setTextureFiltering(info.channel + 1,
info.filtering);

</div>

<div class="line">

<span id="l00291"></span><span class="lineno"> 291</span>}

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
