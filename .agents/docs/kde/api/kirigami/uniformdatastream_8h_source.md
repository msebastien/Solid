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

uniformdatastream.h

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
9</span><span class="preprocessor">\#include \<span\></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include
\<QSGMaterialShader\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include \<QVariant\></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> \* A helper that simplifies writing
uniform data for QSGMaterialShader.</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="keyword">struct </span>UniformDataStream {

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>
<span class="keyword">inline</span> UniformDataStream(std::span\<char\>
data) noexcept

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span> :
bytes(data.data())

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span> ,
remainingSize(data.size())

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span> {

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span> }

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>
~UniformDataStream()

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> {

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> }

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>
<span class="keyword">template</span>\<<span class="keyword">typename</span>
Data\>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>
<span class="keyword">inline</span>
<span class="keywordtype">void</span>
skip(<span class="keyword">const</span> Data &data = {})

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> {

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>
<span class="keyword">constexpr</span>
<span class="keywordtype">int</span> dataSize =
<span class="keyword">sizeof</span>(Data);

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>
align(dataSize);

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> Q_UNUSED(data);

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>
Q_ASSERT(remainingSize - dataSize \>= 0);

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> bytes +=
dataSize;

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span> offset +=
dataSize;

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> remainingSize
-= dataSize;

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span> }

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>
<span class="keyword">inline</span>
<span class="keywordtype">void</span>
skipComponents(<span class="keywordtype">int</span> count)

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> {

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
<span class="keyword">const</span> <span class="keywordtype">int</span>
skipCount = count \* 4;

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> align(4);

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
Q_ASSERT(remainingSize - skipCount \>= 0);

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> bytes +=
skipCount;

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span> offset +=
skipCount;

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> remainingSize
-= skipCount;

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span> }

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>
<span class="keyword">inline</span>
<span class="keywordtype">void</span> skipMatrixOpacity()

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span> {

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>
align(Matrix4x4Size);

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
Q_ASSERT(remainingSize - Matrix4x4Size \>= 0);

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> bytes +=
Matrix4x4Size;

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> offset +=
Matrix4x4Size;

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> remainingSize
-= Matrix4x4Size;

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
align(FloatSize);

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>
Q_ASSERT(remainingSize - FloatSize \>= 0);

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span> bytes +=
FloatSize;

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span> offset +=
FloatSize;

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> remainingSize
-= FloatSize;

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> }

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>
<span class="keyword">template</span>\<<span class="keyword">typename</span>
Data\>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>
<span class="keyword">friend</span> <span class="keyword">inline</span>
UniformDataStream &operator\<\<(UniformDataStream &stream,
<span class="keyword">const</span> Data &data)

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> {

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>
<span class="keyword">constexpr</span> uint dataSize =
<span class="keyword">sizeof</span>(Data);

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>
stream.align(dataSize);

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>
Q_ASSERT(stream.remainingSize - dataSize \>= 0);

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>
memcpy(stream.bytes, &data, dataSize);

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> stream.bytes +=
dataSize;

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> stream.offset
+= dataSize;

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>
stream.remainingSize -= dataSize;

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>
<span class="keywordflow">return</span> stream;

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span> }

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>
<span class="keyword">friend</span> <span class="keyword">inline</span>
UniformDataStream &operator\<\<(UniformDataStream &stream,
<span class="keyword">const</span> QMatrix4x4 &m)

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> {

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
stream.align(Matrix4x4Size);

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>
Q_ASSERT(stream.remainingSize - Matrix4x4Size \>= 0);

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>
memcpy(stream.bytes, m.constData(), Matrix4x4Size);

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> stream.bytes +=
Matrix4x4Size;

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> stream.offset
+= Matrix4x4Size;

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>
stream.remainingSize -= Matrix4x4Size;

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>
<span class="keywordflow">return</span> stream;

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span> }

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>
<span class="keyword">friend</span> <span class="keyword">inline</span>
UniformDataStream &operator\<\<(UniformDataStream &stream,
<span class="keyword">const</span> QColor &color)

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> {

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>
stream.align(ColorSize);

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
Q_ASSERT(stream.remainingSize - ColorSize \>= 0);

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>
std::array\<float, 4\> colorArray;

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
color.getRgbF(&colorArray\[0\], &colorArray\[1\], &colorArray\[2\],
&colorArray\[3\]);

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
memcpy(stream.bytes, colorArray.data(), ColorSize);

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span> stream.bytes
+= ColorSize;

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span> stream.offset
+= ColorSize;

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>
stream.remainingSize -= ColorSize;

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
<span class="keywordflow">return</span> stream;

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span> }

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>
<span class="keyword">template</span>\<<span class="keyword">typename</span>
T\>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>
<span class="keyword">friend</span> <span class="keyword">inline</span>
UniformDataStream &operator\<\<(UniformDataStream &stream,
<span class="keyword">const</span> QList\<T\> &v)

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span> {

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
<span class="keyword">auto</span> &item : v) {

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span> stream \<\<
item;

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>
<span class="comment">// Using std140, array elements are padded to a
size of 16 bytes per element.</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>
stream.align(16);

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span> }

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>
<span class="keywordflow">return</span> stream;

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span> }

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
<span class="keywordtype">char</span> \*bytes;

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>
<span class="keywordtype">int</span> remainingSize;

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>
<span class="keywordtype">int</span> padding = 16;

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>
<span class="keywordtype">int</span> offset = 0;

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="keyword">private</span>:

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>
<span class="keyword">static</span>
<span class="keyword">constexpr</span>
<span class="keywordtype">int</span> FloatSize =
<span class="keyword">sizeof</span>(float);

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>
<span class="keyword">static</span>
<span class="keyword">constexpr</span>
<span class="keywordtype">int</span> ColorSize = FloatSize \* 4;

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>
<span class="keyword">static</span>
<span class="keyword">constexpr</span>
<span class="keywordtype">int</span> Matrix4x4Size = FloatSize \* 4 \*
4;

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>
<span class="comment">// Encode alignment rules for std140.</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>
<span class="comment">// Minimum alignment is 4 bytes.</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>
<span class="comment">// Vec2 alignment is 8 bytes.</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>
<span class="comment">// Vec3 and Vec4 alignment is 16 bytes.</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>
<span class="keyword">inline</span>
<span class="keywordtype">void</span> align(uint size)

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span> {

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>
<span class="keywordflow">if</span> (size \<= 4) {

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
padding = offset % 4 \> 0 ? 4 - offset % 4 : 0;

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>
Q_ASSERT(remainingSize - padding \>= 0);

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span> offset +=
padding;

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span> bytes +=
padding;

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span> remainingSize
-= padding;

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (size \<= 8) {

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>
<span class="keyword">auto</span> padding = offset % 8 \> 0 ? 8 - offset
% 8 : 0;

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>
Q_ASSERT(remainingSize - padding \>= 0);

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span> offset +=
padding;

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span> bytes +=
padding;

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span> remainingSize
-= padding;

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>
<span class="keyword">auto</span> padding = offset % 16 \> 0 ? 16 -
offset % 16 : 0;

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>
Q_ASSERT(remainingSize - padding \>= 0);

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span> offset +=
padding;

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span> bytes +=
padding;

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span> remainingSize
-= padding;

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span> }

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span> }

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>};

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
