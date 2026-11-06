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

icon.h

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
4</span><span class="comment"> \* SPDX-FileCopyrightText: 2020 Carson
Black \<uhhadd@gmail.com\></span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno">
5</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00006"></span><span class="lineno">
6</span><span class="comment"> \* SPDX-License-Identifier:
LGPL-2.0-or-later</span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno">
7</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#pragma once</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<QIcon\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include \<QPointer\></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="preprocessor">\#include \<QQuickItem\></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="preprocessor">\#include \<QVariant\></span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="preprocessor">\#include \<QQmlEngine\></span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="keyword">class </span>QNetworkReply;

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="keyword">class </span>QQuickWindow;

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="keyword">class </span>QPropertyAnimation;

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="keyword">namespace </span>Kirigami

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>{

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="keyword">namespace </span>Platform

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>{

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="keyword">class
</span><a href="classKirigami_1_1Platform_1_1PlatformTheme.html"
class="code hl_class">PlatformTheme</a>;

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="keyword">class
</span><a href="classKirigami_1_1Platform_1_1Units.html"
class="code hl_class">Units</a>;

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>}

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>}

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> \* \qmltype Icon</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> \* \inqmlmodule
org.kde.kirigami.primitives</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> \* \inherits Item</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> \* \brief Class for rendering an icon
supporting many different sources.</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> \* \l source is the most important
property, and determines where to get the</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> \* icon from. It can be a
FreeDesktop-compatible icon name, a URL, a local</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> \* image file, or a bundled resource.
Use \l fallback to specify the name of an</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> \* icon from the current icon theme to
display if the requested icon is not</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> \* found.</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00044" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00044"></span><span class="lineno">
<a href="classIcon.html" class="line">44</a></span><span class="keyword">class
</span>Icon : <span class="keyword">public</span> QQuickItem

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>{

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span> Q_OBJECT

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span> QML_ELEMENT

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> \* \qmlproperty var Icon::source</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> \* The source of this icon. An Icon can
pull from:</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> \* \list</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \* \li The icon theme:</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> \* \quotefile
icon/IconThemeSource.qml</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> \* \li The filesystem:</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> \* \quotefile
icon/FilesystemSource.qml</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> \* \li Remote URIs:</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> \* \quotefile
icon/InternetSource.qml</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> \* \li Custom providers:</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> \* \quotefile
icon/CustomSource.qml</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> \* \li Your application's bundled
resources:</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> \* \quotefile
icon/ResourceSource.qml</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> \* \endlist</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> \* \note See
https://doc.qt.io/qt-5/qtquickcontrols2-icons.html for how to</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> \* bundle icon themes in your
application to refer to them by name instead of</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> \* by resource URL.</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> \* \note Use fallback to provide a
fallback icon from the current icon theme.</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> \* \note Cuttlefish is a KDE application
that lets you view all the icons that</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \* you can use for your application. It
offers a number of useful features such</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> \* as previews of their appearance
across different installed themes, previews</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> \* at different sizes, and more. You
might find it a useful tool when deciding</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> \* on which icons to use in your
application.</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
<a href="classIcon.html#aa76e1b8613ecdacadcdd827c53c480f1"
class="line">78</a></span> Q_PROPERTY(QVariant
<a href="classIcon.html#aa76e1b8613ecdacadcdd827c53c480f1"
class="code hl_property">source</a> READ
<a href="classIcon.html#aa76e1b8613ecdacadcdd827c53c480f1"
class="code hl_property">source</a> WRITE setSource NOTIFY sourceChanged
FINAL)

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> \* \qmlproperty string
Icon::fallback</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> \* The name of a fallback icon to load
from the icon theme when the source</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> \* cannot be found. The default fallback
icon is \c "unknown".</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"> \* \quotefile icon/Fallback.qml</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> \* \note This will only be loaded if
source is unavailable (e.g. it doesn't exist, or network issues have
prevented loading).</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
<a href="classIcon.html#a9525b29aa7f0ee6adf5f63903699fe7f"
class="line">90</a></span> Q_PROPERTY(QString
<a href="classIcon.html#a9525b29aa7f0ee6adf5f63903699fe7f"
class="code hl_property">fallback</a> READ
<a href="classIcon.html#a9525b29aa7f0ee6adf5f63903699fe7f"
class="code hl_property">fallback</a> WRITE setFallback NOTIFY
fallbackChanged FINAL)

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> \* \qmlproperty string
Icon::placeholder</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"> \* The name of an icon from the icon
theme to show while the icon set in \l source is</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"> \* being loaded. This is primarily
relevant for remote sources, or those using slow-</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"> \* loading image providers. The default
temporary icon is \c "image-x-icon"</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"> \* \note This will only be loaded if the
source is a type which can be so long-loading</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> \* that a temporary image makes sense
(e.g. a remote image, or from an ImageProvider</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> \* of the type
QQmlImageProviderBase::ImageResponse)</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"> \* \since 5.15</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
<a href="classIcon.html#a0a6e7f1caffa583a5a29c0a661d9f03a"
class="line">105</a></span> Q_PROPERTY(QString
<a href="classIcon.html#a0a6e7f1caffa583a5a29c0a661d9f03a"
class="code hl_property">placeholder</a> READ
<a href="classIcon.html#a0a6e7f1caffa583a5a29c0a661d9f03a"
class="code hl_property">placeholder</a> WRITE setPlaceholder NOTIFY
placeholderChanged FINAL)

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> \* \qmlproperty bool
Icon::active</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"> \* Whether this icon will use the
QIcon::Active mode when drawing the icon,</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"> \* resulting in a graphical effect
being applied to the icon to indicate that</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> \* it is currently active.</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"> \* This is typically used to indicate
when an item is being hovered or pressed.</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"> \* \image icon/active.png</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"> \* The color differences under the
default KDE color palette, Breeze. Note</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"> \* that a dull highlight background is
typically displayed behind active icons and</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"> \* it is recommended to add one if you
are creating a custom component.</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span><span class="comment"> \* The default is \c false.</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
<a href="classIcon.html#ad8aa9fec7250d7b1cb731a0393e5a30a"
class="line">124</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span>
<a href="classIcon.html#ad8aa9fec7250d7b1cb731a0393e5a30a"
class="code hl_property">active</a> READ
<a href="classIcon.html#ad8aa9fec7250d7b1cb731a0393e5a30a"
class="code hl_property">active</a> WRITE setActive NOTIFY activeChanged
FINAL)

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="comment"> \* \qmlproperty bool Icon::valid</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="comment"> \* Whether this icon's source is valid
and it is being used.</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
<a href="classIcon.html#a27777e5a978928712cf0608f42ab4922"
class="line">131</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span>
<a href="classIcon.html#a27777e5a978928712cf0608f42ab4922"
class="code hl_property">valid</a> READ
<a href="classIcon.html#a27777e5a978928712cf0608f42ab4922"
class="code hl_property">valid</a> NOTIFY validChanged FINAL)

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
134</span><span class="comment"> \* \qmlproperty bool
Icon::selected</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
135</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
136</span><span class="comment"> \* Whether this icon will use the
QIcon::Selected mode when drawing the icon,</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment"> \* resulting in a graphical effect
being applied to the icon to indicate that</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="comment"> \* it is currently selected.</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
139</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
140</span><span class="comment"> \* This is typically used to indicate
when a list item is currently selected.</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
141</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
142</span><span class="comment"> \* \image icon/selected.png</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
143</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
144</span><span class="comment"> \* The color differences under the
default KDE color palette, Breeze. Note</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="comment"> \* that a blue background is typically
displayed behind selected elements.</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="comment"> \* The default is \c false.</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
148</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
<a href="classIcon.html#a22d2a1dc1aeef0924aa27bfacbce8acc"
class="line">149</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span>
<a href="classIcon.html#a22d2a1dc1aeef0924aa27bfacbce8acc"
class="code hl_property">selected</a> READ
<a href="classIcon.html#a22d2a1dc1aeef0924aa27bfacbce8acc"
class="code hl_property">selected</a> WRITE setSelected NOTIFY
selectedChanged FINAL)

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
150</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno">
151</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno">
152</span><span class="comment"> \* \qmlproperty bool
Icon::isMask</span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno">
153</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno">
154</span><span class="comment"> \* Whether this icon will be treated as
a mask. When an icon is being used</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno">
155</span><span class="comment"> \* as a mask, all non-transparent
colors are replaced with the color provided in the Icon's</span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno">
156</span><span class="comment"> \* color property.</span>

</div>

<div class="line">

<span id="l00157"></span><span class="lineno">
157</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno">
158</span><span class="comment"> \* The default is \c false.</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno">
159</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno">
160</span><span class="comment"> \* \sa color</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno">
161</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno">
<a href="classIcon.html#acf5e18082b024de1066463419cd5ec68"
class="line">162</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span>
<a href="classIcon.html#acf5e18082b024de1066463419cd5ec68"
class="code hl_property">isMask</a> READ
<a href="classIcon.html#acf5e18082b024de1066463419cd5ec68"
class="code hl_property">isMask</a> WRITE setIsMask NOTIFY isMaskChanged
FINAL)

</div>

<div class="line">

<span id="l00163"></span><span class="lineno">
163</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno">
164</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno">
165</span><span class="comment"> \* \qmlproperty color
Icon::color</span>

</div>

<div class="line">

<span id="l00166"></span><span class="lineno">
166</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno">
167</span><span class="comment"> \* The color to draw this icon in when
\l isMask is true.</span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno">
168</span><span class="comment"> \* If this property is not set or is \c
Qt::transparent, the icon will use</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno">
169</span><span class="comment"> \* the text or the selected text color,
depending on if selected is set to</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno">
170</span><span class="comment"> \* true. This property has no effect if
\l isMask is \c false.</span>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno">
171</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno">
<a href="classIcon.html#a3d2456bbe8dd3ff3b43b4637591b6ed5"
class="line">172</a></span> Q_PROPERTY(QColor
<a href="classIcon.html#a3d2456bbe8dd3ff3b43b4637591b6ed5"
class="code hl_property">color</a> READ
<a href="classIcon.html#a3d2456bbe8dd3ff3b43b4637591b6ed5"
class="code hl_property">color</a> WRITE setColor NOTIFY colorChanged
FINAL)

</div>

<div class="line">

<span id="l00173"></span><span class="lineno">
173</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno">
174</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno">
175</span><span class="comment"> \* \qmlproperty enumeration
Icon::status</span>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno">
176</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno">
177</span><span class="comment"> \* \qmlenumeratorsfrom
Icon::Status</span>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno">
178</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00179"></span><span class="lineno">
179</span><span class="comment"> \* Whether the icon is correctly
loaded, is asynchronously loading, or there was an error.</span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno">
180</span><span class="comment"> \* Note that image loading will not be
initiated until the item is shown, so if the Icon is not visible,</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno">
181</span><span class="comment"> \* it can only have Null or Loading
states.</span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno">
182</span><span class="comment"> \* \since 5.15</span>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno">
183</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno">
<a href="classIcon.html#a41757d60338b966317b3dde5b206be72"
class="line">184</a></span>
Q_PROPERTY(Icon::<a href="classIcon.html#a949ab5c5641c48b09487ac2bdcad0f3c"
class="code hl_enumeration">Status</a>
<a href="classIcon.html#a41757d60338b966317b3dde5b206be72"
class="code hl_property">status</a> READ
<a href="classIcon.html#a41757d60338b966317b3dde5b206be72"
class="code hl_property">status</a> NOTIFY statusChanged FINAL)

</div>

<div class="line">

<span id="l00185"></span><span class="lineno">
185</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno">
186</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno">
187</span><span class="comment"> \* \qmlproperty real
Icon::paintedWidth</span>

</div>

<div class="line">

<span id="l00188"></span><span class="lineno">
188</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00189"></span><span class="lineno">
189</span><span class="comment"> \* The width of the painted area
measured in pixels. This will be smaller than or</span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno">
190</span><span class="comment"> \* equal to the width of the area taken
up by the Item itself. This can be 0.</span>

</div>

<div class="line">

<span id="l00191"></span><span class="lineno">
191</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00192"></span><span class="lineno">
192</span><span class="comment"> \* \since 5.15</span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno">
193</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00194"></span><span class="lineno">
<a href="classIcon.html#a0fdec912437319edf9c7693305d4b25e"
class="line">194</a></span> Q_PROPERTY(qreal
<a href="classIcon.html#a0fdec912437319edf9c7693305d4b25e"
class="code hl_property">paintedWidth</a> READ
<a href="classIcon.html#a0fdec912437319edf9c7693305d4b25e"
class="code hl_property">paintedWidth</a> NOTIFY paintedAreaChanged
FINAL)

</div>

<div class="line">

<span id="l00195"></span><span class="lineno">
195</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00196"></span><span class="lineno">
196</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno">
197</span><span class="comment"> \* \qmlproperty real
Icon::paintedHeight</span>

</div>

<div class="line">

<span id="l00198"></span><span class="lineno">
198</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00199"></span><span class="lineno">
199</span><span class="comment"> \* The height of the painted area
measured in pixels. This will be smaller than or</span>

</div>

<div class="line">

<span id="l00200"></span><span class="lineno">
200</span><span class="comment"> \* equal to the height of the area
taken up by the Item itself. This can be 0.</span>

</div>

<div class="line">

<span id="l00201"></span><span class="lineno">
201</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00202"></span><span class="lineno">
202</span><span class="comment"> \* \since 5.15</span>

</div>

<div class="line">

<span id="l00203"></span><span class="lineno">
203</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00204"></span><span class="lineno">
<a href="classIcon.html#a007f298945e8b551e7c516954a0fc816"
class="line">204</a></span> Q_PROPERTY(qreal
<a href="classIcon.html#a007f298945e8b551e7c516954a0fc816"
class="code hl_property">paintedHeight</a> READ
<a href="classIcon.html#a007f298945e8b551e7c516954a0fc816"
class="code hl_property">paintedHeight</a> NOTIFY paintedAreaChanged
FINAL)

</div>

<div class="line">

<span id="l00205"></span><span class="lineno">
205</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00206"></span><span class="lineno">
206</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00207"></span><span class="lineno">
207</span><span class="comment"> \* \qmlproperty bool
Icon::animated</span>

</div>

<div class="line">

<span id="l00208"></span><span class="lineno">
208</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00209"></span><span class="lineno">
209</span><span class="comment"> \* If set, icon will blend when the
source is changed.</span>

</div>

<div class="line">

<span id="l00210"></span><span class="lineno">
210</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00211"></span><span class="lineno">
<a href="classIcon.html#a38fa05e936c543597efcdaeb04db1381"
class="line">211</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span>
<a href="classIcon.html#a38fa05e936c543597efcdaeb04db1381"
class="code hl_property">animated</a> READ isAnimated WRITE setAnimated
NOTIFY animatedChanged FINAL)

</div>

<div class="line">

<span id="l00212"></span><span class="lineno">
212</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00213"></span><span class="lineno">
213</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00214"></span><span class="lineno">
214</span><span class="comment"> \* \qmlproperty bool
Icon::roundToIconSize</span>

</div>

<div class="line">

<span id="l00215"></span><span class="lineno">
215</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00216"></span><span class="lineno">
216</span><span class="comment"> \* If set, icon will round the painted
size to the nearest standard icon size.</span>

</div>

<div class="line">

<span id="l00217"></span><span class="lineno">
217</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00218"></span><span class="lineno">
218</span><span class="comment"> \* The default is \c true.</span>

</div>

<div class="line">

<span id="l00219"></span><span class="lineno">
219</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00220"></span><span class="lineno">
<a href="classIcon.html#a56afdcea56b5901ed3bd730cc26035b1"
class="line">220</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span>
<a href="classIcon.html#a56afdcea56b5901ed3bd730cc26035b1"
class="code hl_property">roundToIconSize</a> READ
<a href="classIcon.html#a56afdcea56b5901ed3bd730cc26035b1"
class="code hl_property">roundToIconSize</a> WRITE setRoundToIconSize
NOTIFY roundToIconSizeChanged FINAL)

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>

</div>

<div class="line">

<span id="l00222"></span><span class="lineno">
222</span>public:<span class="comment"></span>

</div>

<div class="line">

<span id="l00223"></span><span class="lineno">
223</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00224"></span><span class="lineno">
224</span><span class="comment"> \* \value Null No icon has been
set</span>

</div>

<div class="line">

<span id="l00225"></span><span class="lineno">
225</span><span class="comment"> \* \value Ready The icon loaded
correctly</span>

</div>

<div class="line">

<span id="l00226"></span><span class="lineno">
226</span><span class="comment"> \* \value Loading The icon is being
loaded, but not ready yet</span>

</div>

<div class="line">

<span id="l00227"></span><span class="lineno">
227</span><span class="comment"> \* \value Error There was an error
while loading the icon, for instance a non existent themed name, or an
invalid url</span>

</div>

<div class="line">

<span id="l00228"></span><span class="lineno">
228</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00229" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00229"></span><span class="lineno">
<a href="classIcon.html#a949ab5c5641c48b09487ac2bdcad0f3c"
class="line">229</a></span> enum
<a href="classIcon.html#a949ab5c5641c48b09487ac2bdcad0f3c"
class="code hl_enumeration">Status</a> {

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span> Null = 0,

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span> Ready,

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span> Loading,

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span> Error,

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span> };

</div>

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span> Q_ENUM(Status)

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span>

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span>
<a href="classIcon.html" class="code hl_class">Icon</a>(QQuickItem
\*parent = <span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span>
<a href="classIcon.html" class="code hl_class">~Icon</a>()
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span>

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span>
<span class="keywordtype">void</span> componentComplete()
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span>

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span>
<span class="keywordtype">void</span>
setSource(<span class="keyword">const</span> QVariant
&<a href="classIcon.html#aa76e1b8613ecdacadcdd827c53c480f1"
class="code hl_property">source</a>);

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span> QVariant
<a href="classIcon.html#aa76e1b8613ecdacadcdd827c53c480f1"
class="code hl_property">source</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span>

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span>
<span class="keywordtype">void</span>
setActive(<span class="keywordtype">bool</span>
<a href="classIcon.html#ad8aa9fec7250d7b1cb731a0393e5a30a"
class="code hl_property">active</a> =
<span class="keyword">true</span>);

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>
<span class="keywordtype">bool</span>
<a href="classIcon.html#ad8aa9fec7250d7b1cb731a0393e5a30a"
class="code hl_property">active</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span>

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span>
<span class="keywordtype">bool</span>
<a href="classIcon.html#a27777e5a978928712cf0608f42ab4922"
class="code hl_property">valid</a>() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span>

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span>
<span class="keywordtype">void</span>
setSelected(<span class="keywordtype">bool</span>
<a href="classIcon.html#a22d2a1dc1aeef0924aa27bfacbce8acc"
class="code hl_property">selected</a> =
<span class="keyword">true</span>);

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span>
<span class="keywordtype">bool</span>
<a href="classIcon.html#a22d2a1dc1aeef0924aa27bfacbce8acc"
class="code hl_property">selected</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span>

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span>
<span class="keywordtype">void</span>
setIsMask(<span class="keywordtype">bool</span> mask);

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span>
<span class="keywordtype">bool</span>
<a href="classIcon.html#acf5e18082b024de1066463419cd5ec68"
class="code hl_property">isMask</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span>

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span>
<span class="keywordtype">void</span>
setColor(<span class="keyword">const</span> QColor
&<a href="classIcon.html#a3d2456bbe8dd3ff3b43b4637591b6ed5"
class="code hl_property">color</a>);

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span> QColor
<a href="classIcon.html#a3d2456bbe8dd3ff3b43b4637591b6ed5"
class="code hl_property">color</a>() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span>

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span> QString
<a href="classIcon.html#a9525b29aa7f0ee6adf5f63903699fe7f"
class="code hl_property">fallback</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span>
<span class="keywordtype">void</span>
setFallback(<span class="keyword">const</span> QString
&<a href="classIcon.html#a9525b29aa7f0ee6adf5f63903699fe7f"
class="code hl_property">fallback</a>);

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span>

</div>

<div class="line">

<span id="l00262"></span><span class="lineno"> 262</span> QString
<a href="classIcon.html#a0a6e7f1caffa583a5a29c0a661d9f03a"
class="code hl_property">placeholder</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00263"></span><span class="lineno"> 263</span>
<span class="keywordtype">void</span>
setPlaceholder(<span class="keyword">const</span> QString
&<a href="classIcon.html#a0a6e7f1caffa583a5a29c0a661d9f03a"
class="code hl_property">placeholder</a>);

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span>

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span> Status
<a href="classIcon.html#a41757d60338b966317b3dde5b206be72"
class="code hl_property">status</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span>

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span> qreal
<a href="classIcon.html#a0fdec912437319edf9c7693305d4b25e"
class="code hl_property">paintedWidth</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span> qreal
<a href="classIcon.html#a007f298945e8b551e7c516954a0fc816"
class="code hl_property">paintedHeight</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span>

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span>
<span class="keywordtype">bool</span> isAnimated()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span>
<span class="keywordtype">void</span>
setAnimated(<span class="keywordtype">bool</span>
<a href="classIcon.html#a38fa05e936c543597efcdaeb04db1381"
class="code hl_property">animated</a>);

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span>

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span>
<span class="keywordtype">bool</span>
<a href="classIcon.html#a56afdcea56b5901ed3bd730cc26035b1"
class="code hl_property">roundToIconSize</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span>
<span class="keywordtype">void</span>
setRoundToIconSize(<span class="keywordtype">bool</span>
<a href="classIcon.html#a56afdcea56b5901ed3bd730cc26035b1"
class="code hl_property">roundToIconSize</a>);

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span>

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span> QSGNode
\*updatePaintNode(QSGNode \*node, UpdatePaintNodeData \*data)
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span>

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span>Q_SIGNALS:

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span>
<span class="keywordtype">void</span> sourceChanged();

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span>
<span class="keywordtype">void</span> activeChanged();

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span>
<span class="keywordtype">void</span> validChanged();

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span>
<span class="keywordtype">void</span> selectedChanged();

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span>
<span class="keywordtype">void</span> isMaskChanged();

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span>
<span class="keywordtype">void</span> colorChanged();

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span>
<span class="keywordtype">void</span>
fallbackChanged(<span class="keyword">const</span> QString
&<a href="classIcon.html#a9525b29aa7f0ee6adf5f63903699fe7f"
class="code hl_property">fallback</a>);

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span>
<span class="keywordtype">void</span>
placeholderChanged(<span class="keyword">const</span> QString
&<a href="classIcon.html#a0a6e7f1caffa583a5a29c0a661d9f03a"
class="code hl_property">placeholder</a>);

</div>

<div class="line">

<span id="l00287"></span><span class="lineno"> 287</span>
<span class="keywordtype">void</span> statusChanged();

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span>
<span class="keywordtype">void</span> paintedAreaChanged();

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> 289</span>
<span class="keywordtype">void</span> animatedChanged();

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span>
<span class="keywordtype">void</span> roundToIconSizeChanged();

</div>

<div class="line">

<span id="l00291"></span><span class="lineno"> 291</span>

</div>

<div class="line">

<span id="l00292"></span><span class="lineno">
292</span><span class="keyword">protected</span>:

</div>

<div class="line">

<span id="l00293"></span><span class="lineno"> 293</span>
<span class="keywordtype">void</span>
geometryChange(<span class="keyword">const</span> QRectF &newGeometry,
<span class="keyword">const</span> QRectF &oldGeometry)
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00294"></span><span class="lineno"> 294</span> QImage
findIcon(<span class="keyword">const</span> QSize &size);

</div>

<div class="line">

<span id="l00295"></span><span class="lineno"> 295</span>
<span class="keywordtype">void</span> handleFinished(QNetworkReply
\*reply);

</div>

<div class="line">

<span id="l00296"></span><span class="lineno"> 296</span>
<span class="keywordtype">void</span> handleRedirect(QNetworkReply
\*reply);

</div>

<div class="line">

<span id="l00297"></span><span class="lineno"> 297</span>
<span class="keywordtype">void</span> setStatus(Status
<a href="classIcon.html#a41757d60338b966317b3dde5b206be72"
class="code hl_property">status</a>);

</div>

<div class="line">

<span id="l00298"></span><span class="lineno"> 298</span>
<span class="keywordtype">void</span> updatePolish()
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00299"></span><span class="lineno"> 299</span>
<span class="keywordtype">void</span> updatePaintedGeometry();

</div>

<div class="line">

<span id="l00300"></span><span class="lineno"> 300</span>
<span class="keywordtype">void</span> itemChange(QQuickItem::ItemChange
change, <span class="keyword">const</span> QQuickItem::ItemChangeData
&value) <span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00301"></span><span class="lineno"> 301</span>

</div>

<div class="line">

<span id="l00302"></span><span class="lineno">
302</span><span class="keyword">private</span>:

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> 303</span>
<span class="keywordtype">void</span>
valueChanged(<span class="keyword">const</span> QVariant &value);

</div>

<div class="line">

<span id="l00304"></span><span class="lineno"> 304</span>
<span class="keywordtype">void</span>
windowVisibleChanged(<span class="keywordtype">bool</span> visible);

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span> QSize
iconSizeHint() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span>
<span class="keyword">inline</span> QImage
iconPixmap(<span class="keyword">const</span> QIcon &icon)
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00307"></span><span class="lineno"> 307</span> QIcon
loadFromTheme(<span class="keyword">const</span> QString &iconName)
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00308"></span><span class="lineno"> 308</span> QRectF
calculateNodeRect();

</div>

<div class="line">

<span id="l00309"></span><span class="lineno"> 309</span>
<span class="keywordtype">bool</span> isSoftwareRendering()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00310"></span><span class="lineno"> 310</span>

</div>

<div class="line">

<span id="l00311"></span><span class="lineno"> 311</span>
<a href="classKirigami_1_1Platform_1_1PlatformTheme.html"
class="code hl_class">Kirigami::Platform::PlatformTheme</a> \*m_theme =
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00312"></span><span class="lineno"> 312</span>
<a href="classKirigami_1_1Platform_1_1Units.html"
class="code hl_class">Kirigami::Platform::Units</a> \*m_units =
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00313"></span><span class="lineno"> 313</span>
QPointer\<QNetworkReply\> m_networkReply;

</div>

<div class="line">

<span id="l00314"></span><span class="lineno"> 314</span> QHash\<int,
bool\> m_monochromeHeuristics;

</div>

<div class="line">

<span id="l00315"></span><span class="lineno"> 315</span> QVariant
m_source;

</div>

<div class="line">

<span id="l00316"></span><span class="lineno"> 316</span> qreal
m_devicePixelRatio = 1.0;

</div>

<div class="line">

<span id="l00317"></span><span class="lineno"> 317</span> Status
m_status = Null;

</div>

<div class="line">

<span id="l00318"></span><span class="lineno"> 318</span>
<span class="keywordtype">bool</span> m_textureChanged =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00319"></span><span class="lineno"> 319</span>
<span class="keywordtype">bool</span> m_sizeChanged =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00320"></span><span class="lineno"> 320</span>
<span class="keywordtype">bool</span> m_active;

</div>

<div class="line">

<span id="l00321"></span><span class="lineno"> 321</span>
<span class="keywordtype">bool</span> m_selected;

</div>

<div class="line">

<span id="l00322"></span><span class="lineno"> 322</span>
<span class="keywordtype">bool</span> m_isMask;

</div>

<div class="line">

<span id="l00323"></span><span class="lineno"> 323</span>
<span class="keywordtype">bool</span> m_isMaskHeuristic =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00324"></span><span class="lineno"> 324</span> QImage
m_loadedImage;

</div>

<div class="line">

<span id="l00325"></span><span class="lineno"> 325</span> QColor m_color
= Qt::transparent;

</div>

<div class="line">

<span id="l00326"></span><span class="lineno"> 326</span> QString
m_fallback =
QStringLiteral(<span class="stringliteral">"unknown"</span>);

</div>

<div class="line">

<span id="l00327"></span><span class="lineno"> 327</span> QString
m_placeholder =
QStringLiteral(<span class="stringliteral">"image-png"</span>);

</div>

<div class="line">

<span id="l00328"></span><span class="lineno"> 328</span> QSizeF
m_paintedSize;

</div>

<div class="line">

<span id="l00329"></span><span class="lineno"> 329</span>

</div>

<div class="line">

<span id="l00330"></span><span class="lineno"> 330</span> QImage
m_oldIcon;

</div>

<div class="line">

<span id="l00331"></span><span class="lineno"> 331</span> QImage m_icon;

</div>

<div class="line">

<span id="l00332"></span><span class="lineno"> 332</span>

</div>

<div class="line">

<span id="l00333"></span><span class="lineno"> 333</span>
<span class="comment">// animation on image change</span>

</div>

<div class="line">

<span id="l00334"></span><span class="lineno"> 334</span>
QPropertyAnimation \*m_animation = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00335"></span><span class="lineno"> 335</span> qreal
m_animValue = 1.0;

</div>

<div class="line">

<span id="l00336"></span><span class="lineno"> 336</span>
<span class="keywordtype">bool</span> m_animated =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00337"></span><span class="lineno"> 337</span>
<span class="keywordtype">bool</span> m_roundToIconSize =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00338"></span><span class="lineno"> 338</span>
<span class="keywordtype">bool</span> m_blockNextAnimation =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00339"></span><span class="lineno"> 339</span>
QPointer\<QQuickWindow\> m_window;

</div>

<div class="line">

<span id="l00340"></span><span class="lineno"> 340</span>};

</div>

</div>

<div id="aclassIcon_html" class="ttc">

<div class="ttname">

[Icon](classIcon.html)

</div>

<div class="ttdoc">

Class for rendering an icon supporting many different sources.

</div>

<div class="ttdef">

**Definition** [icon.h:45](#l00044)

</div>

</div>

<div id="aclassIcon_html_a007f298945e8b551e7c516954a0fc816" class="ttc">

<div class="ttname">

[Icon::paintedHeight](classIcon.html#a007f298945e8b551e7c516954a0fc816)

</div>

<div class="ttdeci">

qreal paintedHeight

</div>

<div class="ttdef">

**Definition** [icon.h:204](#l00204)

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

**Definition** [icon.h:105](#l00105)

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

**Definition** [icon.h:194](#l00194)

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

**Definition** [icon.h:149](#l00149)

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

**Definition** [icon.h:131](#l00131)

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

**Definition** [icon.h:211](#l00211)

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

**Definition** [icon.h:172](#l00172)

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

**Definition** [icon.h:184](#l00184)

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

**Definition** [icon.h:220](#l00220)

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

**Definition** [icon.h:229](#l00229)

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

**Definition** [icon.h:90](#l00090)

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

**Definition** [icon.h:78](#l00078)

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

**Definition** [icon.h:162](#l00162)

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

**Definition** [icon.h:124](#l00124)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html" class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme](classKirigami_1_1Platform_1_1PlatformTheme.html)

</div>

<div class="ttdoc">

This class is the base for color management in Kirigami, different
platforms can reimplement this cla...

</div>

<div class="ttdef">

**Definition** [platformtheme.h:47](platformtheme_8h_source.html#l00046)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1Units_html" class="ttc">

<div class="ttname">

[Kirigami::Platform::Units](classKirigami_1_1Platform_1_1Units.html)

</div>

<div class="ttdoc">

A set of values to define semantically sizes and durations.

</div>

<div class="ttdef">

**Definition** [units.h:83](units_8h_source.html#l00082)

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
