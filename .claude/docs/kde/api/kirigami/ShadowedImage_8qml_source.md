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

ShadowedImage.qml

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
3</span><span class="comment"> \* SPDX-FileCopyrightText: 2022 Carl
Schwan \<carl@carlschwan.eu\></span>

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
8</span><span class="keyword">import</span> QtQuick

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>import
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="comment"> \qmltype ShadowedImage</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment"> \inqmlmodule
org.kde.kirigami.primitives</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> \brief An image with a shadow.</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> This item will render a image, with a
shadow below it. The rendering is done</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> using distance fields, which provide
greatly improved performance. The shadow is</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> rendered outside of the item's bounds,
so the item's width and height are the</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> don't include the shadow.</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> Example usage:</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> \qml</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> import org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> ShadowedImage {</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> source:
'qrc:/myKoolGearPicture.png'</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> radius: 20</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> shadow.size: 20</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> shadow.xOffset: 5</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> shadow.yOffset: 5</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> border.width: 2</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> border.color:
Kirigami.Theme.textColor</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> corners.topLeftRadius: 4</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> corners.topRightRadius: 5</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> corners.bottomLeftRadius: 2</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> corners.bottomRightRadius: 10</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> \endqml</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"></span>

</div>

<div id="foldopen00045" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00045"></span><span class="lineno">
<a href="classShadowedImage.html" class="line">45</a></span><span class="comment">
\since 5.69</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>Item {

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> id: root

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment">//BEGIN
properties</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> \qmlproperty color
ShadowedImage::color</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> \brief This property holds the color
that will be underneath the image.</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> This will be visible if the image has
transparency.</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
<a href="classShadowedImage.html#ae8fd5d67d5ab7cc0fa5ca7590598393b"
class="line">56</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> \sa ShadowedRectangle::radius</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> property alias
color: shadowRectangle.color

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> \qmlproperty real
ShadowedImage::radius</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
<a href="classShadowedImage.html#a03b06a88d6c7bfc599ffabfc10eca7c2"
class="line">63</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> \brief This property holds the corner
radius of the image.</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> \sa ShadowedRectangle::radius</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> property alias
radius: shadowRectangle.radius

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> \qmlproperty real
ShadowedImage::shadow.size</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> \qmlproperty real
ShadowedImage::shadow.xOffset</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> \qmlproperty real
ShadowedImage::shadow.yOffset</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
<a href="classShadowedImage.html#a0a4f7debefa926e21eed32ac7bce218c"
class="line">73</a></span><span class="comment"> \qmlproperty real
ShadowedImage::shadow.color</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> \brief This property holds shadow's
properties group.</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> \sa ShadowedRectangle::shadow</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> property alias
shadow: shadowRectangle.shadow

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
<a href="classShadowedImage.html#af89edc5301b4ce9eb15505a0c22233bf"
class="line">80</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> \qmlproperty real
ShadowedImage::border.width</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> \qmlproperty real
ShadowedImage::border.color</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> \brief This property holds the border's
properties of the image.</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> \sa ShadowedRectangle::border</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> property alias
border: shadowRectangle.border

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
<a href="classShadowedImage.html#ab3ccdbc6cb8ec1e689567f18b88a93cb"
class="line">89</a></span><span class="comment"> \qmlproperty real
ShadowedImage::corners.topLeftRadius</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> \qmlproperty real
ShadowedImage::corners.topRightRadius</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> \qmlproperty real
ShadowedImage::corners.bottomLeftRadius</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> \qmlproperty real
ShadowedImage::corners.bottomRightRadius</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> \brief This property holds the corner
radius properties of the image.</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> \sa ShadowedRectangle::corners</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
<a href="classShadowedImage.html#a6f03084b92822765437e194c5b8891bc"
class="line">95</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> property alias
corners: shadowRectangle.corners

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"> \qmlproperty var
ShadowedImage::source</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> \brief This property holds the source
of the image.</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> \sa Image::source</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span> property alias
source: image.source

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"> \qmlproperty bool asynchronous</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
<a href="classShadowedImage.html#abf7468555347708fffe5210dc2cac507"
class="line">107</a></span><span class="comment"> \brief This property
sets whether this image should be loaded asynchronously.</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"> Set this to false if you want the main
thread to load the image, which</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"> blocks it until the image is loaded.
Setting this to true loads the</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"> image in a separate thread which is
useful when maintaining a responsive</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> user interface is more desirable than
having images immediately visible.</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
<a href="classShadowedImage.html#ab9366c864c7d8b79792d5ca3f9256d18"
class="line">114</a></span><span class="comment"> \sa
Image::asynchronous</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> property alias
asynchronous: image.asynchronous

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"> \qmlproperty int fillMode</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"> \brief This property defines what
happens when the source image has a different</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
<a href="classShadowedImage.html#aab8af42fc68681593ead6bf65236f7e2"
class="line">121</a></span><span class="comment"> size than the
item.</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span><span class="comment"> \sa Image::fillMode</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span> property alias
fillMode: image.fillMode

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
<a href="classShadowedImage.html#a7e3eec4378ff7e144074bf00684a37af"
class="line">126</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="comment"> \qmlproperty bool mipmap</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><span class="comment"> \brief This property holds whether the
image uses mipmap filtering when scaled</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="comment"> or transformed.</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"> \sa Image::mipmap</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span> property alias
mipmap: image.mipmap

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
<a href="classShadowedImage.html#ad97e7fb160ef275f3814976f20e9687f"
class="line">133</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
134</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
135</span><span class="comment"> \brief This property holds the scaled
width and height of the full-frame image.</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
136</span><span class="comment"> \sa Image::sourceSize</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span> property alias
sourceSize: image.sourceSize

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
139</span><span class="comment"></span>

</div>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
140</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
141</span><span class="comment"> \brief This property holds the status
of image loading.</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
142</span><span class="comment"> \sa Image::status</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
143</span><span class="comment"> \since 6.5</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
144</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span> readonly
property alias status: image.status

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="comment">//END properties</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span> Image {

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span> id: image

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span> anchors.fill:
parent

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span> }

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>
ShaderEffectSource {

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span> id:
textureSource

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span> sourceItem:
image

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span> hideSource:
true

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span> }

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>
Primitives.ShadowedTexture {

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span> id:
shadowRectangle

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span> anchors.fill:
parent

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span> source:
image.status === Image.Ready ? textureSource : null

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span> }

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span>}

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
