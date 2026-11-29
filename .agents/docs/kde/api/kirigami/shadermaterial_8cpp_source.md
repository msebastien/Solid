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

shadermaterial.cpp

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
7</span><span class="preprocessor">\#include "shadermaterial.h"</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include \<QSGTexture\></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QVariant\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="keyword">using namespace
</span>Qt::StringLiterals;

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span>ShaderMaterial::ShaderMaterial(<span class="keyword">const</span>
QString &name)

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span> : m_name(name)

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>{

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span> m_type =
typeForName(name);

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>
setFlag(QSGMaterial::Blending, <span class="keyword">true</span>);

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>}

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span>ShaderMaterial::ShaderMaterial(QSGMaterialType \*type)

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span> : m_type(type)

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>{

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span> m_name =
nameForType(type);

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>
setFlag(QSGMaterial::Blending, <span class="keyword">true</span>);

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>}

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>QString
ShaderMaterial::name()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>
<span class="keywordflow">return</span> m_name;

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>}

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span>QSGMaterialShader
\*ShaderMaterial::createShader(QSGRendererInterface::RenderMode)<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>
<span class="keywordflow">return</span> <span class="keyword">new</span>
ShaderMaterialShader{m_name};

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>}

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>QSGMaterialType
\*ShaderMaterial::type()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>
<span class="keywordflow">return</span> m_type;

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>}

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="keywordtype">int</span>
ShaderMaterial::compare(<span class="keyword">const</span> QSGMaterial
\*other)<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>
<span class="keyword">auto</span> material =
<span class="keyword">static_cast\<</span><span class="keyword">const
</span>ShaderMaterial \*<span class="keyword">\></span>(other);

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>
<span class="keywordflow">if</span> (m_uniformData ==
material-\>m_uniformData && m_textures == material-\>m_textures) {

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
<span class="keywordflow">return</span> 0;

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> }

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
<span class="keywordflow">return</span> QSGMaterial::compare(other);

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>}

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="keywordtype">void</span>
ShaderMaterial::setUniformBufferSize(qsizetype size)

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>{

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
<span class="keywordflow">if</span> (size == m_uniformData.size()) {

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span> }

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> m_uniformData =
QByteArray{size, <span class="charliteral">'\0'</span>};

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>}

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span>std::span\<char\> ShaderMaterial::uniformData()

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>{

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>
<span class="keywordflow">return</span> std::span(m_uniformData.data(),
m_uniformData.size());

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>}

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>QSGTexture
\*ShaderMaterial::texture(<span class="keywordtype">int</span> binding)

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>{

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>
<span class="keywordflow">return</span> m_textures.value(binding,
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>}

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="keywordtype">void</span>
ShaderMaterial::setTexture(<span class="keywordtype">int</span> binding,
QSGTexture \*texture)

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>{

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>
m_textures\[binding\] = texture;

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>}

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span>QSGTexture::Filtering
ShaderMaterial::textureFiltering(<span class="keywordtype">int</span>
binding)<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>
<span class="keyword">auto</span> texture = m_textures.value(binding);

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>
<span class="keywordflow">if</span> (texture) {

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>
<span class="keywordflow">return</span> texture-\>filtering();

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span> }

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
<span class="keywordflow">return</span> QSGTexture::Linear;

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>}

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="keywordtype">void</span>
ShaderMaterial::setTextureFiltering(<span class="keywordtype">int</span>
binding, QSGTexture::Filtering filtering)

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>{

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>
<span class="keyword">auto</span> texture = m_textures.value(binding);

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>
<span class="keywordflow">if</span> (texture) {

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>
texture-\>setFiltering(filtering);

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> }

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>}

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="keywordtype">bool</span>
ShaderMaterial::updateRenderStateUniforms(QSGMaterialShader::RenderState
&state)

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>{

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>
Q_UNUSED(state);

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>}

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>QString
ShaderMaterial::nameForType(QSGMaterialType \*type)

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>{

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
&\[key, value\] : s_materialTypes) {

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
<span class="keywordflow">if</span> (value.get() == type) {

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
<span class="keywordflow">return</span> key;

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span> }

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span> }

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
<span class="keywordflow">return</span> QString();

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>}

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>QSGMaterialType
\*ShaderMaterial::typeForName(<span class="keyword">const</span> QString
&name)

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>{

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
<span class="keywordflow">if</span> (!s_materialTypes.contains(name)) {

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
s_materialTypes\[name\] = std::make_unique\<QSGMaterialType\>();

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span> }

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>
<span class="keywordflow">return</span> s_materialTypes\[name\].get();

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>}

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span>ShaderMaterialShader::ShaderMaterialShader(<span class="keyword">const</span>
QString &shaderName)

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>{

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>
<span class="keyword">static</span> <span class="keyword">const</span>
<span class="keyword">auto</span> shaderRoot =
QStringLiteral(<span class="stringliteral">":/qt/qml/org/kde/kirigami/primitives/shaders/"</span>);

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>
setShaderFileName(Stage::VertexStage, shaderRoot + shaderName +
u<span class="stringliteral">".vert.qsb"</span>);

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>
setShaderFileName(Stage::FragmentStage, shaderRoot + shaderName +
u<span class="stringliteral">".frag.qsb"</span>);

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>}

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="keywordtype">bool</span>
ShaderMaterialShader::updateUniformData(RenderState &state, QSGMaterial
\*newMaterial, QSGMaterial \*oldMaterial)

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>{

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>
<span class="keywordtype">bool</span> changed =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>
<span class="keyword">auto</span> data = state.uniformData()-\>data();

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>
<span class="keyword">auto</span> remainingSize =
std::size_t(state.uniformData()-\>size());

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>
<span class="keywordflow">if</span> (state.isMatrixDirty()) {

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>
<span class="keyword">auto</span> matrix = state.combinedMatrix();

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span> memcpy(data,
matrix.data(),
<span class="keyword">sizeof</span>(<span class="keywordtype">float</span>)
\* 16);

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span> changed =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span> }

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span> data +=
<span class="keyword">sizeof</span>(float) \* 16;

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span> remainingSize
-= <span class="keyword">sizeof</span>(float) \* 16;

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>
<span class="keywordflow">if</span> (state.isOpacityDirty()) {

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>
<span class="keyword">auto</span> opacity = state.opacity();

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span> memcpy(data,
&opacity,
<span class="keyword">sizeof</span>(<span class="keywordtype">float</span>));

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span> changed =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span> }

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span> data +=
<span class="keyword">sizeof</span>(float);

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span> remainingSize
-= <span class="keyword">sizeof</span>(float);

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>
<span class="keyword">auto</span> material =
<span class="keyword">static_cast\<</span>ShaderMaterial
\*<span class="keyword">\></span>(newMaterial);

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>
<span class="keywordflow">if</span> (!oldMaterial \|\|
newMaterial-\>compare(oldMaterial) != 0) {

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
uniformData = <span class="keyword">static_cast\<</span>ShaderMaterial
\*<span class="keyword">\></span>(newMaterial)-\>uniformData();

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span> memcpy(data,
uniformData.data() +
<span class="keyword">sizeof</span>(<span class="keywordtype">float</span>)
\* 17, remainingSize);

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span> changed =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span> }

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>
<span class="keywordflow">return</span>
material-\>updateRenderStateUniforms(state) \|\| changed;

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>}

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno">
161</span><span class="keywordtype">void</span>
ShaderMaterialShader::updateSampledImage(QSGMaterialShader::RenderState
&state,

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span>
<span class="keywordtype">int</span> binding,

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span> QSGTexture
\*\*texture,

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span> QSGMaterial
\*newMaterial,

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span> QSGMaterial
\*oldMaterial)

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>{

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>
Q_UNUSED(oldMaterial);

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>
<span class="keyword">auto</span> material =
<span class="keyword">static_cast\<</span>ShaderMaterial
\*<span class="keyword">\></span>(newMaterial);

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>
<span class="keyword">auto</span> source = material-\>texture(binding);

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>
<span class="keywordflow">if</span> (source) {

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span>
source-\>commitTextureOperations(state.rhi(),
state.resourceUpdateBatch());

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span> \*texture =
source;

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span> \*texture =
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span> }

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span>}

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
