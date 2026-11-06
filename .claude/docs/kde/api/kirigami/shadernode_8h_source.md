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

shadernode.h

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
7</span><span class="preprocessor">\#pragma once</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include \<QSGGeometryNode\></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QSGMaterial\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include
\<QSGMaterialShader\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include
\<QSGTextureProvider\></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="preprocessor">\#include \<QVariant\></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="preprocessor">\#include
"uniformdatastream.h"</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="keyword">class </span>ShaderMaterial;

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \* A base class for scene graph nodes
that want to use a shader to render something.</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="keyword">class </span>ShaderNode :
<span class="keyword">public</span> QSGGeometryNode

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>{

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>
<span class="keyword">using </span>TextureChannel =
<span class="keywordtype">unsigned</span> char;

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>
<span class="keyword">struct </span>TextureInfo {

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> TextureChannel
channel = 0;

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>
QQuickWindow::CreateTextureOptions options;

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>
QSGTexture::Filtering filtering = QSGTexture::Linear;

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>
std::shared_ptr\<QSGTexture\> texture =
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>
QPointer\<QSGTextureProvider\> provider =
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>
QMetaObject::Connection providerConnection;

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> };

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> ShaderNode();

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> ~ShaderNode()
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>
<span class="keywordtype">void</span> preprocess()
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
<span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> \* The rectangle describing the geometry
of this node.</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> QRectF rect()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>
<span class="keywordtype">void</span>
setRect(<span class="keyword">const</span> QRectF &newRect);

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
<span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> \* The UV coordinates of the geometry of
this node.</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span> QRectF
uvs(TextureChannel channel) <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
<span class="keywordtype">void</span> setUVs(TextureChannel channel,
<span class="keyword">const</span> QRectF &newUvs);

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>
<span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \* The variant of the material used for
rendering.</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> \* This will be passed to
createMaterialVariant() to perform the actual</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> \* creation of the material.</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> QSGMaterialType
\*materialVariant() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>
<span class="keywordtype">void</span> setMaterialVariant(QSGMaterialType
\*variant);

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
<span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> \* Set the name of the shader to use for
rendering.</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> \* By default this will create and use
an instance of ShaderMaterial that</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> \* corresponds to the given
shader.</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>
<span class="keywordtype">void</span>
setShader(<span class="keyword">const</span> QString &shader);

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>
<span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> \* Set the size of buffer used by the
material for storing uniform values.</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \* The given size is in bytes. Note that
you should account for all uniforms</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> \* in your shader's uniform
buffer.</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>
<span class="keywordtype">void</span> setUniformBufferSize(qsizetype
size);

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>
<span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"> \* A writeable view of the material's
uniform data buffer.</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> \* This can be used in combination with
UniformDataStream to write the</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> \* values of your uniforms.</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
std::span\<char\> uniformData();

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>
<span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> \* Set the number of texture
channels.</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"> \* Each texture channel gets its own set
of UV coordinates and texture. By</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> \* default, the UVs will be set to (0,
0, 1, 1) unless the texture is an</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> \* atlas texture, in which case
coordinates matching the atlas will be used.</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> \* Use setTexture() to set the texture
to use for a channel.</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>
<span class="keywordtype">void</span>
setTextureChannels(<span class="keywordtype">unsigned</span>
<span class="keywordtype">char</span> count);

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>
<span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"> \* Set the texture for a channel to an
image.</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"> \* This will create a texture from \a
image using \a window and the options</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> \* specified by \a options, then assign
it to texture channel \a channel.</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> \* Textures created from images are
cached, if an image has the same cache</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> \* ID as a previous call to
setTexture(), no new texture will be created.</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
<span class="keywordtype">void</span> setTexture(TextureChannel channel,
<span class="keyword">const</span> QImage &image, QQuickWindow \*window,
QQuickWindow::CreateTextureOptions options = {});

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>
<span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"> \* Set the texture for a channel to a
texture provider.</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"> \* This will use \a provider to provide
the texture for channel \a channel.</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"> \* \a options will be used whenever a
new texture is created from</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"> \* \a provider.</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
<span class="keywordtype">void</span> setTexture(TextureChannel channel,
QSGTextureProvider \*provider, QQuickWindow::CreateTextureOptions
options = {});

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>
<span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"> \* Set the texture filtering mode for
texture \a channel to \a filtering.</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>
<span class="keywordtype">void</span> setTextureFiltering(TextureChannel
channel, QSGTexture::Filtering filtering);

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>
<span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment"> \* Update internal state based on
newly-set parameters.</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="comment"> \* This is done as an explicit step to
ensure we don't modify expensive GPU</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="comment"> \* resources like geometry multiple
times during a single update.</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>
<span class="keyword">virtual</span>
<span class="keywordtype">void</span> update();

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
<span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="comment"> \* Helper function that returns a
pre-multiplied version of a color.</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>
<span class="keyword">static</span> <span class="keyword">inline</span>
QColor toPremultiplied(<span class="keyword">const</span> QColor &value)

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span> {

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>
<span class="keywordflow">return</span> QColor::fromRgbF(value.redF() \*
value.alphaF(), <span class="comment">//</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span> value.greenF()
\* value.alphaF(),

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span> value.blueF()
\* value.alphaF(),

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>
value.alphaF());

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span> }

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
139</span><span class="keyword">protected</span>:

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>
<span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
141</span><span class="comment"> \* Create a new instance of a certain
material variant.</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
142</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
143</span><span class="comment"> \* This should return a new instance of
the material that matches \a variant,</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
144</span><span class="comment"> \* or nullptr if the specified variant
cannot be handled by the current node.</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>
<span class="keyword">virtual</span> QSGMaterial
\*createMaterialVariant(QSGMaterialType \*variant);

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
148</span><span class="keyword">private</span>:

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span>
<span class="keywordtype">void</span>
preprocessTexture(<span class="keyword">const</span> TextureInfo
&texture);

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span> QRectF m_rect;

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>
QVarLengthArray\<QRectF, 16\> m_uvs;

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>
<span class="keywordtype">bool</span> m_geometryUpdateNeeded =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>
<span class="keywordtype">unsigned</span>
<span class="keywordtype">char</span> m_textureChannels = 1;

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>
QSGMaterialType \*m_materialVariant =
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span> ShaderMaterial
\*m_shaderMaterial = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>
QList\<TextureInfo\> m_textures;

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>
QSGGeometry::AttributeSet \*m_attributeSet =
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span>};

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
