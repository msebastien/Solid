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

platformtheme.h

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2017 Marco
Martin \<mart@kde.org\></span>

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
7</span><span class="preprocessor">\#ifndef
KIRIGAMI_PLATFORMTHEME_H</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#define
KIRIGAMI_PLATFORMTHEME_H</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QColor\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<QIcon\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include \<QObject\></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="preprocessor">\#include \<QPalette\></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="preprocessor">\#include \<QQuickItem\></span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="preprocessor">\#include
\<qqmlregistration.h\></span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="preprocessor">\#include
"kirigamiplatform_export.h"</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="keyword">namespace </span>Kirigami

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>{

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="keyword">namespace </span>Platform

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>{

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="keyword">class </span>PlatformThemeData;

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="keyword">class </span>PlatformThemePrivate;

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> \* \qmltype Theme</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> \* \inqmlmodule
org.kde.kirigami.platform</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> \* \nativetype
Kirigami::Platform::PlatformTheme</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> \* \brief This class is the base for
color management in Kirigami,</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> \* different platforms can reimplement
this class to integrate</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> \* with system platform colors of a
given platform.</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> \* \class
Kirigami::Platform::PlatformTheme</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> \* \inheaderfile
Kirigami/Platform/PlatformTheme</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> \* \inmodule KirigamiPlatform</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> \* \brief This class is the base for
color management in Kirigami,</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> \* different platforms can reimplement
this class to integrate with</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> \* system platform colors of a given
platform.</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00046" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00046"></span><span class="lineno">
<a href="classKirigami_1_1Platform_1_1PlatformTheme.html"
class="line">46</a></span><span class="keyword">class
</span>KIRIGAMIPLATFORM_EXPORT PlatformTheme :
<span class="keyword">public</span> QObject

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>{

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> Q_OBJECT

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>
QML_NAMED_ELEMENT(Theme)

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
QML_ATTACHED(<a href="classKirigami_1_1Platform_1_1PlatformTheme.html"
class="code hl_class">Kirigami::Platform::PlatformTheme</a>)

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
QML_UNCREATABLE(<span class="stringliteral">"Attached Property"</span>)

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \* \qmlattachedproperty enumeration
Theme::colorSet</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> \* This enumeration describes the color
set for which a color is being selected.</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> \* Color sets define a color
"environment", suitable for drawing all parts of a</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> \* given region. Colors from different
sets should not be combined.</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::colorSet</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> \* This enumeration describes the color
set for which a color is being selected.</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> \* Color sets define a color
"environment", suitable for drawing all parts of a</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> \* given region. Colors from different
sets should not be combined.</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a70d7e0cea70c8b53040d1979c683c683"
class="line">67</a></span> Q_PROPERTY(<a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a6a8961179c585d484167de50013f57af"
class="code hl_enumeration">ColorSet</a> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a70d7e0cea70c8b53040d1979c683c683"
class="code hl_property">colorSet</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a70d7e0cea70c8b53040d1979c683c683"
class="code hl_property">colorSet</a> WRITE setColorSet NOTIFY
colorSetChanged FINAL)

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
70</span><span class="comment"> \* \qmlattachedproperty enumeration
Theme::colorGroup</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> \* This enumeration describes the color
group used to generate the colors.</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \* The enum value is based upon
QPalette::ColorGroup and has the same values.</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> \* It's redefined here in order to make
it work with QML.</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> \* \since 4.43</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::colorGroup</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> \* This enumeration describes the color
group used to generate the colors.</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> \* The enum value is based upon
QPalette::ColorGroup and has the same values.</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> \* It's redefined here in order to make
it work with QML.</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> \* \since 4.43</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a3813b4dd542d390a3c4f222ecec8eb05"
class="line">85</a></span> Q_PROPERTY(<a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#aed8705620e8e86f7f00d211653700837"
class="code hl_enumeration">ColorGroup</a> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a3813b4dd542d390a3c4f222ecec8eb05"
class="code hl_property">colorGroup</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a3813b4dd542d390a3c4f222ecec8eb05"
class="code hl_property">colorGroup</a> WRITE setColorGroup NOTIFY
colorGroupChanged FINAL)

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> \* \qmlattachedproperty bool
Theme::inherit</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> \* If true, the colorSet will be
inherited from the colorset of a theme of one</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> \* of the ancestor items.</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> \* default: true</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::inherit</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"> \* If true, the colorSet will be
inherited from the colorset of a theme of one</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"> \* of the ancestor items.</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> \* default: true</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a1f6d70bbb39e7af60606d4ffb0d8805d"
class="line">103</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a1f6d70bbb39e7af60606d4ffb0d8805d"
class="code hl_property">inherit</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a1f6d70bbb39e7af60606d4ffb0d8805d"
class="code hl_property">inherit</a> WRITE setInherit NOTIFY
inheritChanged FINAL)

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
<span class="comment">// foreground
colors</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"> \* \qmlattachedproperty color
Theme::textColor</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> \* Color for normal foregrounds,
usually text, but not limited to it,</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"> \* anything that should be painted with
a clear contrast should use this color.</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::textColor</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"> \* Color for normal foregrounds,
usually text, but not limited to it,</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"> \* anything that should be painted with
a clear contrast should use this color.</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a1525806d5409a0deedef4c857ef26893"
class="line">116</a></span> Q_PROPERTY(QColor <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a1525806d5409a0deedef4c857ef26893"
class="code hl_property">textColor</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a1525806d5409a0deedef4c857ef26893"
class="code hl_property">textColor</a> WRITE setCustomTextColor RESET
setCustomTextColor NOTIFY colorsChanged FINAL)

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
119</span><span class="comment"> \* \qmlattachedproperty color
Theme::disabledTextColor</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment"> \* Foreground color for disabled areas,
usually a mid-gray.</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span><span class="comment"> \* \note Depending on the
implementation, the color used for this property may not be</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="comment"> \* based on the disabled palette. For
example, for the Plasma implementation,</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="comment"> \* "Inactive Text Color" of the active
palette is used.</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::disabledTextColor</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="comment"> \* Foreground color for disabled areas,
usually a mid-gray.</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"> \* \note Depending on the
implementation, the color used for this property may not be</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span><span class="comment"> \* based on the disabled palette. For
example, for the Plasma implementation,</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="comment"> \* "Inactive Text Color" of the active
palette is used.</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a8bcd42eb003d2f28109a60599eebad8e"
class="line">134</a></span> Q_PROPERTY(QColor <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a8bcd42eb003d2f28109a60599eebad8e"
class="code hl_property">disabledTextColor</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a8bcd42eb003d2f28109a60599eebad8e"
class="code hl_property">disabledTextColor</a> WRITE
setCustomDisabledTextColor RESET setCustomDisabledTextColor NOTIFY
colorsChanged FINAL)

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
135</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
136</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment"> \* \qmlattachedproperty color
Theme::highlightedTextColor</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
139</span><span class="comment"> \* Color for text that has been
highlighted, often is a light color while normal text is dark.</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
140</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
141</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
142</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::highlightedTextColor</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
143</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
144</span><span class="comment"> \* Color for text that has been
highlighted, often is a light color while normal text is dark.</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#aaaa6079586261ff972afaa8d3495c66d"
class="line">146</a></span> Q_PROPERTY(

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span> QColor <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#aaaa6079586261ff972afaa8d3495c66d"
class="code hl_property">highlightedTextColor</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#aaaa6079586261ff972afaa8d3495c66d"
class="code hl_property">highlightedTextColor</a> WRITE
setCustomHighlightedTextColor RESET setCustomHighlightedTextColor NOTIFY
colorsChanged)

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
148</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
149</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
150</span><span class="comment"> \* \qmlattachedproperty color
Theme::activeTextColor</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno">
151</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno">
152</span><span class="comment"> \* Foreground for areas that are active
or requesting attention.</span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno">
153</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno">
154</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno">
155</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::activeTextColor</span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno">
156</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00157"></span><span class="lineno">
157</span><span class="comment"> \* Foreground for areas that are active
or requesting attention.</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a19ccb5d86c62e8dcaf4e5754113a0e71"
class="line">158</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>
Q_PROPERTY(QColor <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a19ccb5d86c62e8dcaf4e5754113a0e71"
class="code hl_property">activeTextColor</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a19ccb5d86c62e8dcaf4e5754113a0e71"
class="code hl_property">activeTextColor</a> WRITE
setCustomActiveTextColor RESET setCustomActiveTextColor NOTIFY
colorsChanged FINAL)

</div>

<div class="line">

<span id="l00160"></span><span class="lineno">
160</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno">
161</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno">
162</span><span class="comment"> \* \qmlattachedproperty color
Theme::linkColor</span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno">
163</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno">
164</span><span class="comment"> \* Color for links.</span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno">
165</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00166"></span><span class="lineno">
166</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno">
167</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::linkColor</span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno">
168</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno">
169</span><span class="comment"> \* Color for links.</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a4bfd538457ce2f0b78fa18f5ea3eade1"
class="line">170</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>
Q_PROPERTY(QColor <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a4bfd538457ce2f0b78fa18f5ea3eade1"
class="code hl_property">linkColor</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a4bfd538457ce2f0b78fa18f5ea3eade1"
class="code hl_property">linkColor</a> WRITE setCustomLinkColor RESET
setCustomLinkColor NOTIFY colorsChanged FINAL)

</div>

<div class="line">

<span id="l00172"></span><span class="lineno">
172</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno">
173</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno">
174</span><span class="comment"> \* \qmlattachedproperty color
Theme::visitedLinkColor</span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno">
175</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno">
176</span><span class="comment"> \* Color for visited links, usually a
bit darker than linkColor.</span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno">
177</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno">
178</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00179"></span><span class="lineno">
179</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::visitedLinkColor</span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno">
180</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno">
181</span><span class="comment"> \* Color for visited links, usually a
bit darker than linkColor.</span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a80602529408360908e381e164320d17e"
class="line">182</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>
Q_PROPERTY(QColor <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a80602529408360908e381e164320d17e"
class="code hl_property">visitedLinkColor</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a80602529408360908e381e164320d17e"
class="code hl_property">visitedLinkColor</a> WRITE
setCustomVisitedLinkColor RESET setCustomVisitedLinkColor NOTIFY
colorsChanged FINAL)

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
186</span><span class="comment"> \* \qmlattachedproperty color
Theme::negativeTextColor</span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno">
187</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00188"></span><span class="lineno">
188</span><span class="comment"> \* Foreground color for negative areas,
such as critical error text.</span>

</div>

<div class="line">

<span id="l00189"></span><span class="lineno">
189</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno">
190</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00191"></span><span class="lineno">
191</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::negativeTextColor</span>

</div>

<div class="line">

<span id="l00192"></span><span class="lineno">
192</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno">
193</span><span class="comment"> \* Foreground color for negative areas,
such as critical error text.</span>

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a49b47cb9e9ac3cade27e60a7d59fc3b9"
class="line">194</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span>
Q_PROPERTY(QColor <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a49b47cb9e9ac3cade27e60a7d59fc3b9"
class="code hl_property">negativeTextColor</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a49b47cb9e9ac3cade27e60a7d59fc3b9"
class="code hl_property">negativeTextColor</a> WRITE
setCustomNegativeTextColor RESET setCustomNegativeTextColor NOTIFY
colorsChanged FINAL)

</div>

<div class="line">

<span id="l00196"></span><span class="lineno">
196</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno">
197</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00198"></span><span class="lineno">
198</span><span class="comment"> \* \qmlattachedproperty color
Theme::neutralTextColor</span>

</div>

<div class="line">

<span id="l00199"></span><span class="lineno">
199</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00200"></span><span class="lineno">
200</span><span class="comment"> \* Foreground color for neutral areas,
such as warning texts (but not critical).</span>

</div>

<div class="line">

<span id="l00201"></span><span class="lineno">
201</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00202"></span><span class="lineno">
202</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00203"></span><span class="lineno">
203</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::neutralTextColor</span>

</div>

<div class="line">

<span id="l00204"></span><span class="lineno">
204</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00205"></span><span class="lineno">
205</span><span class="comment"> \* Foreground color for neutral areas,
such as warning texts (but not critical).</span>

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a0fff6168eb9642a245dfbc7cb7964350"
class="line">206</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span>
Q_PROPERTY(QColor <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a0fff6168eb9642a245dfbc7cb7964350"
class="code hl_property">neutralTextColor</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a0fff6168eb9642a245dfbc7cb7964350"
class="code hl_property">neutralTextColor</a> WRITE
setCustomNeutralTextColor RESET setCustomNeutralTextColor NOTIFY
colorsChanged FINAL)

</div>

<div class="line">

<span id="l00208"></span><span class="lineno">
208</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00209"></span><span class="lineno">
209</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00210"></span><span class="lineno">
210</span><span class="comment"> \* \qmlattachedproperty color
Theme::positiveTextColor</span>

</div>

<div class="line">

<span id="l00211"></span><span class="lineno">
211</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00212"></span><span class="lineno">
212</span><span class="comment"> \* Success messages, trusted
content.</span>

</div>

<div class="line">

<span id="l00213"></span><span class="lineno">
213</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00214"></span><span class="lineno">
214</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00215"></span><span class="lineno">
215</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::positiveTextColor</span>

</div>

<div class="line">

<span id="l00216"></span><span class="lineno">
216</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00217"></span><span class="lineno">
217</span><span class="comment"> \* Success messages, trusted
content.</span>

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#aed5e4fa3943d74e2d23b3efb262279b4"
class="line">218</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span>
Q_PROPERTY(QColor <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#aed5e4fa3943d74e2d23b3efb262279b4"
class="code hl_property">positiveTextColor</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#aed5e4fa3943d74e2d23b3efb262279b4"
class="code hl_property">positiveTextColor</a> WRITE
setCustomPositiveTextColor RESET setCustomPositiveTextColor NOTIFY
colorsChanged FINAL)

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span>

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>
<span class="comment">// background
colors</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00222"></span><span class="lineno">
222</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00223"></span><span class="lineno">
223</span><span class="comment"> \* \qmlattachedproperty color
Theme::backgroundColor</span>

</div>

<div class="line">

<span id="l00224"></span><span class="lineno">
224</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00225"></span><span class="lineno">
225</span><span class="comment"> \* The generic background color.</span>

</div>

<div class="line">

<span id="l00226"></span><span class="lineno">
226</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00227"></span><span class="lineno">
227</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00228"></span><span class="lineno">
228</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::backgroundColor</span>

</div>

<div class="line">

<span id="l00229"></span><span class="lineno">
229</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00230"></span><span class="lineno">
230</span><span class="comment"> \* The generic background color.</span>

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#aa7aa039410fe34382ea3d5cb9ea32414"
class="line">231</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span>
Q_PROPERTY(QColor <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#aa7aa039410fe34382ea3d5cb9ea32414"
class="code hl_property">backgroundColor</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#aa7aa039410fe34382ea3d5cb9ea32414"
class="code hl_property">backgroundColor</a> WRITE
setCustomBackgroundColor RESET setCustomBackgroundColor NOTIFY
colorsChanged FINAL)

</div>

<div class="line">

<span id="l00233"></span><span class="lineno">
233</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00234"></span><span class="lineno">
234</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00235"></span><span class="lineno">
235</span><span class="comment"> \* \qmlattachedproperty color
Theme::alternateBackgroundColor</span>

</div>

<div class="line">

<span id="l00236"></span><span class="lineno">
236</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00237"></span><span class="lineno">
237</span><span class="comment"> \* The generic background color.</span>

</div>

<div class="line">

<span id="l00238"></span><span class="lineno">
238</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00239"></span><span class="lineno">
239</span><span class="comment"> \* Alternate background; for example,
for use in lists.</span>

</div>

<div class="line">

<span id="l00240"></span><span class="lineno">
240</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00241"></span><span class="lineno">
241</span><span class="comment"> \* This color may be the same as
BackgroundNormal,</span>

</div>

<div class="line">

<span id="l00242"></span><span class="lineno">
242</span><span class="comment"> \* especially in sets other than View
and Window.</span>

</div>

<div class="line">

<span id="l00243"></span><span class="lineno">
243</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00244"></span><span class="lineno">
244</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00245"></span><span class="lineno">
245</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::alternateBackgroundColor</span>

</div>

<div class="line">

<span id="l00246"></span><span class="lineno">
246</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00247"></span><span class="lineno">
247</span><span class="comment"> \* The generic background color.</span>

</div>

<div class="line">

<span id="l00248"></span><span class="lineno">
248</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00249"></span><span class="lineno">
249</span><span class="comment"> \* Alternate background; for example,
for use in lists.</span>

</div>

<div class="line">

<span id="l00250"></span><span class="lineno">
250</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00251"></span><span class="lineno">
251</span><span class="comment"> \* This color may be the same as
BackgroundNormal,</span>

</div>

<div class="line">

<span id="l00252"></span><span class="lineno">
252</span><span class="comment"> \* especially in sets other than View
and Window.</span>

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a819e7cf475a8a5e5c4f96c00cdc2eaa2"
class="line">253</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span>
Q_PROPERTY(QColor <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a819e7cf475a8a5e5c4f96c00cdc2eaa2"
class="code hl_property">alternateBackgroundColor</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a819e7cf475a8a5e5c4f96c00cdc2eaa2"
class="code hl_property">alternateBackgroundColor</a> WRITE
setCustomAlternateBackgroundColor RESET
setCustomAlternateBackgroundColor

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span> NOTIFY
colorsChanged)

</div>

<div class="line">

<span id="l00256"></span><span class="lineno">
256</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00257"></span><span class="lineno">
257</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00258"></span><span class="lineno">
258</span><span class="comment"> \* \qmlattachedproperty color
Theme::highlightColor</span>

</div>

<div class="line">

<span id="l00259"></span><span class="lineno">
259</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00260"></span><span class="lineno">
260</span><span class="comment"> \* The background color for selected
areas.</span>

</div>

<div class="line">

<span id="l00261"></span><span class="lineno">
261</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00262"></span><span class="lineno">
262</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00263"></span><span class="lineno">
263</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::highlightColor</span>

</div>

<div class="line">

<span id="l00264"></span><span class="lineno">
264</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a2bd2ec37029686d63963d9a686889469"
class="line">265</a></span><span class="comment"> \* The background
color for selected areas.</span>

</div>

<div class="line">

<span id="l00266"></span><span class="lineno">
266</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span>
Q_PROPERTY(QColor <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a2bd2ec37029686d63963d9a686889469"
class="code hl_property">highlightColor</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a2bd2ec37029686d63963d9a686889469"
class="code hl_property">highlightColor</a> WRITE
setCustomHighlightColor RESET setCustomHighlightColor NOTIFY
colorsChanged FINAL)

</div>

<div class="line">

<span id="l00268"></span><span class="lineno">
268</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00269"></span><span class="lineno">
269</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00270"></span><span class="lineno">
270</span><span class="comment"> \* \qmlattachedproperty color
Theme::activeBackgroundColor</span>

</div>

<div class="line">

<span id="l00271"></span><span class="lineno">
271</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00272"></span><span class="lineno">
272</span><span class="comment"> \* Background for areas that are active
or requesting attention.</span>

</div>

<div class="line">

<span id="l00273"></span><span class="lineno">
273</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00274"></span><span class="lineno">
274</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00275"></span><span class="lineno">
275</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::activeBackgroundColor</span>

</div>

<div class="line">

<span id="l00276"></span><span class="lineno">
276</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a2a30e234b0f80f54c0e1b6ded3e2dde6"
class="line">277</a></span><span class="comment"> \* Background for
areas that are active or requesting attention.</span>

</div>

<div class="line">

<span id="l00278"></span><span class="lineno">
278</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span> Q_PROPERTY(

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span> QColor <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a2a30e234b0f80f54c0e1b6ded3e2dde6"
class="code hl_property">activeBackgroundColor</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a2a30e234b0f80f54c0e1b6ded3e2dde6"
class="code hl_property">activeBackgroundColor</a> WRITE
setCustomActiveBackgroundColor RESET setCustomActiveBackgroundColor
NOTIFY colorsChanged)

</div>

<div class="line">

<span id="l00281"></span><span class="lineno">
281</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00282"></span><span class="lineno">
282</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00283"></span><span class="lineno">
283</span><span class="comment"> \* \qmlattachedproperty color
Theme::linkBackgroundColor</span>

</div>

<div class="line">

<span id="l00284"></span><span class="lineno">
284</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00285"></span><span class="lineno">
285</span><span class="comment"> \* Background color for links.</span>

</div>

<div class="line">

<span id="l00286"></span><span class="lineno">
286</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00287"></span><span class="lineno">
287</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00288"></span><span class="lineno">
288</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::linkBackgroundColor</span>

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a33bb58cd4f14208b49d98a3818cf5fb1"
class="line">289</a></span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00290"></span><span class="lineno">
290</span><span class="comment"> \* Background color for links.</span>

</div>

<div class="line">

<span id="l00291"></span><span class="lineno">
291</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00292"></span><span class="lineno"> 292</span> Q_PROPERTY(

</div>

<div class="line">

<span id="l00293"></span><span class="lineno"> 293</span> QColor <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a33bb58cd4f14208b49d98a3818cf5fb1"
class="code hl_property">linkBackgroundColor</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a33bb58cd4f14208b49d98a3818cf5fb1"
class="code hl_property">linkBackgroundColor</a> WRITE
setCustomLinkBackgroundColor RESET setCustomLinkBackgroundColor NOTIFY
colorsChanged FINAL)

</div>

<div class="line">

<span id="l00294"></span><span class="lineno">
294</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00295"></span><span class="lineno">
295</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00296"></span><span class="lineno">
296</span><span class="comment"> \* \qmlattachedproperty color
Theme::visitedLinkBackgroundColor</span>

</div>

<div class="line">

<span id="l00297"></span><span class="lineno">
297</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00298"></span><span class="lineno">
298</span><span class="comment"> \* Background color for visited links,
usually a bit darker than linkBackgroundColor.</span>

</div>

<div class="line">

<span id="l00299"></span><span class="lineno">
299</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00300"></span><span class="lineno">
300</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00301"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a363809d50c3470ab89b4e9eec8c2ad25"
class="line">301</a></span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::visitedLinkBackgroundColor</span>

</div>

<div class="line">

<span id="l00302"></span><span class="lineno">
302</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00303"></span><span class="lineno">
303</span><span class="comment"> \* Background color for visited links,
usually a bit darker than linkBackgroundColor.</span>

</div>

<div class="line">

<span id="l00304"></span><span class="lineno">
304</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span>
Q_PROPERTY(QColor <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a363809d50c3470ab89b4e9eec8c2ad25"
class="code hl_property">visitedLinkBackgroundColor</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a363809d50c3470ab89b4e9eec8c2ad25"
class="code hl_property">visitedLinkBackgroundColor</a> WRITE
setCustomVisitedLinkBackgroundColor RESET

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span>
setCustomVisitedLinkBackgroundColor NOTIFY colorsChanged)

</div>

<div class="line">

<span id="l00307"></span><span class="lineno">
307</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00308"></span><span class="lineno">
308</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00309"></span><span class="lineno">
309</span><span class="comment"> \* \qmlattachedproperty color
Theme::negativeBackgroundColor</span>

</div>

<div class="line">

<span id="l00310"></span><span class="lineno">
310</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00311"></span><span class="lineno">
311</span><span class="comment"> \* Background color for negative areas,
such as critical errors and destructive actions.</span>

</div>

<div class="line">

<span id="l00312"></span><span class="lineno">
312</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00313"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a3dacef3051da2e210d2f65ac5e4b8863"
class="line">313</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00314"></span><span class="lineno">
314</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::negativeBackgroundColor</span>

</div>

<div class="line">

<span id="l00315"></span><span class="lineno">
315</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00316"></span><span class="lineno">
316</span><span class="comment"> \* Background color for negative areas,
such as critical errors and destructive actions.</span>

</div>

<div class="line">

<span id="l00317"></span><span class="lineno">
317</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00318"></span><span class="lineno"> 318</span>
Q_PROPERTY(QColor <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a3dacef3051da2e210d2f65ac5e4b8863"
class="code hl_property">negativeBackgroundColor</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a3dacef3051da2e210d2f65ac5e4b8863"
class="code hl_property">negativeBackgroundColor</a> WRITE
setCustomNegativeBackgroundColor RESET setCustomNegativeBackgroundColor
NOTIFY

</div>

<div class="line">

<span id="l00319"></span><span class="lineno"> 319</span> colorsChanged)

</div>

<div class="line">

<span id="l00320"></span><span class="lineno">
320</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00321"></span><span class="lineno">
321</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00322"></span><span class="lineno">
322</span><span class="comment"> \* \qmlattachedproperty color
Theme::neutralBackgroundColor</span>

</div>

<div class="line">

<span id="l00323"></span><span class="lineno">
323</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00324"></span><span class="lineno">
324</span><span class="comment"> \* Background color for neutral areas,
such as warnings (but not critical).</span>

</div>

<div class="line">

<span id="l00325"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a6eaafd30163a444f173cd82fc1356847"
class="line">325</a></span><span class="comment">
\*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00326"></span><span class="lineno">
326</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00327"></span><span class="lineno">
327</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::neutralBackgroundColor</span>

</div>

<div class="line">

<span id="l00328"></span><span class="lineno">
328</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00329"></span><span class="lineno">
329</span><span class="comment"> \* Background color for neutral areas,
such as warnings (but not critical).</span>

</div>

<div class="line">

<span id="l00330"></span><span class="lineno">
330</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00331"></span><span class="lineno"> 331</span>
Q_PROPERTY(QColor <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a6eaafd30163a444f173cd82fc1356847"
class="code hl_property">neutralBackgroundColor</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a6eaafd30163a444f173cd82fc1356847"
class="code hl_property">neutralBackgroundColor</a> WRITE
setCustomNeutralBackgroundColor RESET setCustomNeutralBackgroundColor
NOTIFY

</div>

<div class="line">

<span id="l00332"></span><span class="lineno"> 332</span> colorsChanged)

</div>

<div class="line">

<span id="l00333"></span><span class="lineno">
333</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00334"></span><span class="lineno">
334</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00335"></span><span class="lineno">
335</span><span class="comment"> \* \qmlattachedproperty color
Theme::positiveBackgroundColor</span>

</div>

<div class="line">

<span id="l00336"></span><span class="lineno">
336</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00337"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a41239a560f31c0e8ac309f276d016319"
class="line">337</a></span><span class="comment"> \* Background color
for positive areas, such as success messages and trusted content.</span>

</div>

<div class="line">

<span id="l00338"></span><span class="lineno">
338</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00339"></span><span class="lineno">
339</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00340"></span><span class="lineno">
340</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::positiveBackgroundColor</span>

</div>

<div class="line">

<span id="l00341"></span><span class="lineno">
341</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00342"></span><span class="lineno">
342</span><span class="comment"> \* Background color for positive areas,
such as success messages and trusted content.</span>

</div>

<div class="line">

<span id="l00343"></span><span class="lineno">
343</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00344"></span><span class="lineno"> 344</span>
Q_PROPERTY(QColor <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a41239a560f31c0e8ac309f276d016319"
class="code hl_property">positiveBackgroundColor</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a41239a560f31c0e8ac309f276d016319"
class="code hl_property">positiveBackgroundColor</a> WRITE
setCustomPositiveBackgroundColor RESET setCustomPositiveBackgroundColor
NOTIFY

</div>

<div class="line">

<span id="l00345"></span><span class="lineno"> 345</span> colorsChanged)

</div>

<div class="line">

<span id="l00346"></span><span class="lineno"> 346</span>

</div>

<div class="line">

<span id="l00347"></span><span class="lineno"> 347</span>
<span class="comment">// decoration
colors</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00348"></span><span class="lineno">
348</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00349"></span><span class="lineno">
349</span><span class="comment"> \* \qmlattachedproperty color
Theme::focusColor</span>

</div>

<div class="line">

<span id="l00350"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a969bf15351143cfdcd27236e763c89fe"
class="line">350</a></span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00351"></span><span class="lineno">
351</span><span class="comment"> \* A decoration color that indicates
active focus.</span>

</div>

<div class="line">

<span id="l00352"></span><span class="lineno">
352</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00353"></span><span class="lineno">
353</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00354"></span><span class="lineno">
354</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::focusColor</span>

</div>

<div class="line">

<span id="l00355"></span><span class="lineno">
355</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00356"></span><span class="lineno">
356</span><span class="comment"> \* A decoration color that indicates
active focus.</span>

</div>

<div class="line">

<span id="l00357"></span><span class="lineno">
357</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00358"></span><span class="lineno"> 358</span>
Q_PROPERTY(QColor <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a969bf15351143cfdcd27236e763c89fe"
class="code hl_property">focusColor</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a969bf15351143cfdcd27236e763c89fe"
class="code hl_property">focusColor</a> WRITE setCustomFocusColor RESET
setCustomFocusColor NOTIFY colorsChanged FINAL)

</div>

<div class="line">

<span id="l00359"></span><span class="lineno">
359</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00360"></span><span class="lineno">
360</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00361"></span><span class="lineno">
361</span><span class="comment"> \* \qmlattachedproperty color
Theme::hoverColor</span>

</div>

<div class="line">

<span id="l00362"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#afb17f70a7f6169535cf3b2e42f921c24"
class="line">362</a></span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00363"></span><span class="lineno">
363</span><span class="comment"> \* A decoration color that indicates
mouse hovering.</span>

</div>

<div class="line">

<span id="l00364"></span><span class="lineno">
364</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00365"></span><span class="lineno">
365</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00366"></span><span class="lineno">
366</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::hoverColor</span>

</div>

<div class="line">

<span id="l00367"></span><span class="lineno">
367</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00368"></span><span class="lineno">
368</span><span class="comment"> \* A decoration color that indicates
mouse hovering.</span>

</div>

<div class="line">

<span id="l00369"></span><span class="lineno">
369</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00370"></span><span class="lineno"> 370</span>
Q_PROPERTY(QColor <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#afb17f70a7f6169535cf3b2e42f921c24"
class="code hl_property">hoverColor</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#afb17f70a7f6169535cf3b2e42f921c24"
class="code hl_property">hoverColor</a> WRITE setCustomHoverColor RESET
setCustomHoverColor NOTIFY colorsChanged FINAL)

</div>

<div class="line">

<span id="l00371"></span><span class="lineno">
371</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00372"></span><span class="lineno">
372</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00373"></span><span class="lineno">
373</span><span class="comment"> \* \qmlattachedproperty bool
Theme::useAlternateBackgroundColor</span>

</div>

<div class="line">

<span id="l00374"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#afd4bbd60d2d32ff0c788e95b998889f2"
class="line">374</a></span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00375"></span><span class="lineno">
375</span><span class="comment"> \* Hint for item views to actually make
use of the alternate background color feature.</span>

</div>

<div class="line">

<span id="l00376"></span><span class="lineno">
376</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00377"></span><span class="lineno">
377</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00378"></span><span class="lineno">
378</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::useAlternateBackgroundColor</span>

</div>

<div class="line">

<span id="l00379"></span><span class="lineno">
379</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00380"></span><span class="lineno">
380</span><span class="comment"> \* Hint for item views to actually make
use of the alternate background color feature.</span>

</div>

<div class="line">

<span id="l00381"></span><span class="lineno">
381</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00382"></span><span class="lineno"> 382</span> Q_PROPERTY(

</div>

<div class="line">

<span id="l00383"></span><span class="lineno"> 383</span>
<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#afd4bbd60d2d32ff0c788e95b998889f2"
class="code hl_property">useAlternateBackgroundColor</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#afd4bbd60d2d32ff0c788e95b998889f2"
class="code hl_property">useAlternateBackgroundColor</a> WRITE
setUseAlternateBackgroundColor NOTIFY useAlternateBackgroundColorChanged
FINAL)

</div>

<div class="line">

<span id="l00384"></span><span class="lineno">
384</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00385"></span><span class="lineno">
385</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00386"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a5b040a721ea6ae507f962631713b5423"
class="line">386</a></span><span class="comment"> \*
\qmlattachedproperty font Theme::defaultFont</span>

</div>

<div class="line">

<span id="l00387"></span><span class="lineno">
387</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00388"></span><span class="lineno">
388</span><span class="comment"> \* The default font.</span>

</div>

<div class="line">

<span id="l00389"></span><span class="lineno">
389</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00390"></span><span class="lineno">
390</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00391"></span><span class="lineno">
391</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::defaultFont</span>

</div>

<div class="line">

<span id="l00392"></span><span class="lineno">
392</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00393"></span><span class="lineno">
393</span><span class="comment"> \* The default font.</span>

</div>

<div class="line">

<span id="l00394"></span><span class="lineno">
394</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00395"></span><span class="lineno"> 395</span>
Q_PROPERTY(QFont <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a5b040a721ea6ae507f962631713b5423"
class="code hl_property">defaultFont</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a5b040a721ea6ae507f962631713b5423"
class="code hl_property">defaultFont</a> NOTIFY defaultFontChanged
FINAL)

</div>

<div class="line">

<span id="l00396"></span><span class="lineno">
396</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00397"></span><span class="lineno">
397</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00398"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a4c18e53bc096a168127244f24a3017bd"
class="line">398</a></span><span class="comment"> \*
\qmlattachedproperty font Theme::smallFont</span>

</div>

<div class="line">

<span id="l00399"></span><span class="lineno">
399</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00400"></span><span class="lineno">
400</span><span class="comment"> \* Small font.</span>

</div>

<div class="line">

<span id="l00401"></span><span class="lineno">
401</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00402"></span><span class="lineno">
402</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00403"></span><span class="lineno">
403</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::smallFont</span>

</div>

<div class="line">

<span id="l00404"></span><span class="lineno">
404</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00405"></span><span class="lineno">
405</span><span class="comment"> \* Small font.</span>

</div>

<div class="line">

<span id="l00406"></span><span class="lineno">
406</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00407"></span><span class="lineno"> 407</span>
Q_PROPERTY(QFont <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a4c18e53bc096a168127244f24a3017bd"
class="code hl_property">smallFont</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a4c18e53bc096a168127244f24a3017bd"
class="code hl_property">smallFont</a> NOTIFY smallFontChanged FINAL)

</div>

<div class="line">

<span id="l00408"></span><span class="lineno">
408</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00409"></span><span class="lineno">
409</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00410"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a5dba29905b2878904500196a02a59c82"
class="line">410</a></span><span class="comment"> \*
\qmlattachedproperty font Theme::fixedWidthFont</span>

</div>

<div class="line">

<span id="l00411"></span><span class="lineno">
411</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00412"></span><span class="lineno">
412</span><span class="comment"> \* Fixed width font.</span>

</div>

<div class="line">

<span id="l00413"></span><span class="lineno">
413</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00414"></span><span class="lineno">
414</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00415"></span><span class="lineno">
415</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::fixedWidthFont</span>

</div>

<div class="line">

<span id="l00416"></span><span class="lineno">
416</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00417"></span><span class="lineno">
417</span><span class="comment"> \* Fixed width font.</span>

</div>

<div class="line">

<span id="l00418"></span><span class="lineno">
418</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00419"></span><span class="lineno"> 419</span>
Q_PROPERTY(QFont <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a5dba29905b2878904500196a02a59c82"
class="code hl_property">fixedWidthFont</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a5dba29905b2878904500196a02a59c82"
class="code hl_property">fixedWidthFont</a> NOTIFY fixedWidthFontChanged
FINAL)

</div>

<div class="line">

<span id="l00420"></span><span class="lineno"> 420</span>

</div>

<div class="line">

<span id="l00421"></span><span class="lineno"> 421</span>
<span class="comment">// Active
palette</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00422"></span><span class="lineno">
422</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00423"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a466c56b959f7ac1b43cd237b63f24e4a"
class="line">423</a></span><span class="comment"> \*
\qmlattachedproperty QPalette Theme::palette</span>

</div>

<div class="line">

<span id="l00424"></span><span class="lineno">
424</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00425"></span><span class="lineno">
425</span><span class="comment"> \* Palette.</span>

</div>

<div class="line">

<span id="l00426"></span><span class="lineno">
426</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00427"></span><span class="lineno">
427</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00428"></span><span class="lineno">
428</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::palette</span>

</div>

<div class="line">

<span id="l00429"></span><span class="lineno">
429</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00430"></span><span class="lineno">
430</span><span class="comment"> \* Palette.</span>

</div>

<div class="line">

<span id="l00431"></span><span class="lineno">
431</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00432"></span><span class="lineno"> 432</span>
Q_PROPERTY(QPalette <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a466c56b959f7ac1b43cd237b63f24e4a"
class="code hl_property">palette</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a466c56b959f7ac1b43cd237b63f24e4a"
class="code hl_property">palette</a> NOTIFY paletteChanged FINAL)

</div>

<div class="line">

<span id="l00433"></span><span class="lineno">
433</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00434"></span><span class="lineno">
434</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00435"></span><span class="lineno">
435</span><span class="comment"> \* \qmlattachedproperty real
Theme::frameContrast</span>

</div>

<div class="line">

<span id="l00436"></span><span class="lineno">
436</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00437"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a49faa69d6897ab218a4aec09b6ca8b5b"
class="line">437</a></span><span class="comment"> \* Frame contrast
value, usually used for separators and outlines</span>

</div>

<div class="line">

<span id="l00438"></span><span class="lineno">
438</span><span class="comment"> \* Value is between 0.0 and 1.0.</span>

</div>

<div class="line">

<span id="l00439"></span><span class="lineno">
439</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00440"></span><span class="lineno">
440</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00441"></span><span class="lineno">
441</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::frameContrast</span>

</div>

<div class="line">

<span id="l00442"></span><span class="lineno">
442</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00443"></span><span class="lineno">
443</span><span class="comment"> \* Frame contrast value, usually used
for separators and outlines</span>

</div>

<div class="line">

<span id="l00444"></span><span class="lineno">
444</span><span class="comment"> \* Value is between 0.0 and 1.0.</span>

</div>

<div class="line">

<span id="l00445"></span><span class="lineno">
445</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00446"></span><span class="lineno"> 446</span>
Q_PROPERTY(qreal <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a49faa69d6897ab218a4aec09b6ca8b5b"
class="code hl_property">frameContrast</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a49faa69d6897ab218a4aec09b6ca8b5b"
class="code hl_property">frameContrast</a> CONSTANT FINAL)

</div>

<div class="line">

<span id="l00447"></span><span class="lineno">
447</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00448"></span><span class="lineno">
448</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00449"></span><span class="lineno">
449</span><span class="comment"> \* \qmlattachedproperty real
Theme::lightFrameContrast</span>

</div>

<div class="line">

<span id="l00450"></span><span class="lineno">
450</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00451"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#ab653b84ebfe345801949157485161b46"
class="line">451</a></span><span class="comment"> \* Returns half of the
frameContrast value; used by Separator.Weight.Light</span>

</div>

<div class="line">

<span id="l00452"></span><span class="lineno">
452</span><span class="comment"> \* Value is between 0.0 and 1.0.</span>

</div>

<div class="line">

<span id="l00453"></span><span class="lineno">
453</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00454"></span><span class="lineno">
454</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00455"></span><span class="lineno">
455</span><span class="comment"> \* \property
Kirigami::Platform::PlatformTheme::lightFrameContrast</span>

</div>

<div class="line">

<span id="l00456"></span><span class="lineno">
456</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00457"></span><span class="lineno">
457</span><span class="comment"> \* Returns half of the frameContrast
value; used by Separator.Weight.Light</span>

</div>

<div class="line">

<span id="l00458"></span><span class="lineno">
458</span><span class="comment"> \* Value is between 0.0 and 1.0.</span>

</div>

<div class="line">

<span id="l00459"></span><span class="lineno">
459</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00460"></span><span class="lineno"> 460</span>
Q_PROPERTY(qreal <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#ab653b84ebfe345801949157485161b46"
class="code hl_property">lightFrameContrast</a> READ <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#ab653b84ebfe345801949157485161b46"
class="code hl_property">lightFrameContrast</a> CONSTANT FINAL)

</div>

<div class="line">

<span id="l00461"></span><span class="lineno"> 461</span>

</div>

<div class="line">

<span id="l00462"></span><span class="lineno">
462</span>public:<span class="comment"></span>

</div>

<div class="line">

<span id="l00463"></span><span class="lineno">
463</span><span class="comment"> /\*!</span>

</div>

<div id="foldopen00464" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00464"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a6a8961179c585d484167de50013f57af"
class="line">464</a></span><span class="comment"> \* \value View Color
set for item views, usually the lightest of all</span>

</div>

<div class="line">

<span id="l00465"></span><span class="lineno">
465</span><span class="comment"> \* \value Window Default Color set for
windows and "chrome" areas</span>

</div>

<div class="line">

<span id="l00466"></span><span class="lineno">
466</span><span class="comment"> \* \value Button Color set used by
buttons</span>

</div>

<div class="line">

<span id="l00467"></span><span class="lineno">
467</span><span class="comment"> \* \value Selection Color set used by
selected areas</span>

</div>

<div class="line">

<span id="l00468"></span><span class="lineno">
468</span><span class="comment"> \* \value Tooltip Color set used by
tooltips</span>

</div>

<div class="line">

<span id="l00469"></span><span class="lineno">
469</span><span class="comment"> \* \value Complementary Color set meant
to be complementary to Window: usually is a dark theme for light
themes</span>

</div>

<div class="line">

<span id="l00470"></span><span class="lineno">
470</span><span class="comment"> \* \value Header Color set to be used
by heading areas of applications, such as toolbars</span>

</div>

<div class="line">

<span id="l00471"></span><span class="lineno">
471</span><span class="comment"> \* \omitvalue ColorSetCount</span>

</div>

<div class="line">

<span id="l00472"></span><span class="lineno">
472</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00473"></span><span class="lineno"> 473</span> enum <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a6a8961179c585d484167de50013f57af"
class="code hl_enumeration">ColorSet</a> {

</div>

<div class="line">

<span id="l00474"></span><span class="lineno"> 474</span> View = 0,

</div>

</div>

<div class="line">

<span id="l00475"></span><span class="lineno"> 475</span> Window,

</div>

<div class="line">

<span id="l00476"></span><span class="lineno"> 476</span> Button,

</div>

<div class="line">

<span id="l00477"></span><span class="lineno"> 477</span> Selection,

</div>

<div class="line">

<span id="l00478"></span><span class="lineno"> 478</span> Tooltip,

</div>

<div class="line">

<span id="l00479"></span><span class="lineno"> 479</span> Complementary,

</div>

<div class="line">

<span id="l00480"></span><span class="lineno"> 480</span> Header,

</div>

<div class="line">

<span id="l00481"></span><span class="lineno"> 481</span>
<span class="comment">// Number of items in this enum, this should
always be the last item.</span>

</div>

<div class="line">

<span id="l00482"></span><span class="lineno"> 482</span> ColorSetCount,

</div>

<div class="line">

<span id="l00483"></span><span class="lineno"> 483</span> };

</div>

<div id="foldopen00484" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00484"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#aed8705620e8e86f7f00d211653700837"
class="line">484</a></span> Q_ENUM(<a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a6a8961179c585d484167de50013f57af"
class="code hl_enumeration">ColorSet</a>)

</div>

<div class="line">

<span id="l00485"></span><span class="lineno"> 485</span>

</div>

<div class="line">

<span id="l00486"></span><span class="lineno"> 486</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00487"></span><span class="lineno">
487</span><span class="comment"> \* \value Disabled</span>

</div>

<div class="line">

<span id="l00488"></span><span class="lineno">
488</span><span class="comment"> \* \value Active</span>

</div>

<div class="line">

<span id="l00489"></span><span class="lineno">
489</span><span class="comment"> \* \value Inactive</span>

</div>

<div class="line">

<span id="l00490"></span><span class="lineno">
490</span><span class="comment"> \* \value Normal</span>

</div>

<div class="line">

<span id="l00491"></span><span class="lineno">
491</span><span class="comment"> \* \omitvalue ColorGroupCount</span>

</div>

</div>

<div class="line">

<span id="l00492"></span><span class="lineno">
492</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00493"></span><span class="lineno"> 493</span>
<span class="keyword">enum</span> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#aed8705620e8e86f7f00d211653700837"
class="code hl_enumeration">ColorGroup</a> {

</div>

<div class="line">

<span id="l00494"></span><span class="lineno"> 494</span> Disabled =
QPalette::Disabled,

</div>

<div class="line">

<span id="l00495"></span><span class="lineno"> 495</span> Active =
QPalette::Active,

</div>

<div class="line">

<span id="l00496"></span><span class="lineno"> 496</span> Inactive =
QPalette::Inactive,

</div>

<div class="line">

<span id="l00497"></span><span class="lineno"> 497</span> Normal =
QPalette::Normal,

</div>

<div class="line">

<span id="l00498"></span><span class="lineno"> 498</span>

</div>

<div class="line">

<span id="l00499"></span><span class="lineno"> 499</span>
ColorGroupCount, <span class="comment">// Number of items in this enum,
this should always be the last item.</span>

</div>

<div class="line">

<span id="l00500"></span><span class="lineno"> 500</span> };

</div>

<div class="line">

<span id="l00501"></span><span class="lineno"> 501</span>
Q_ENUM(ColorGroup)

</div>

<div class="line">

<span id="l00502"></span><span class="lineno"> 502</span>

</div>

<div class="line">

<span id="l00503"></span><span class="lineno"> 503</span>
<span class="keyword">explicit</span>
<a href="classKirigami_1_1Platform_1_1PlatformTheme.html"
class="code hl_class">PlatformTheme</a>(QObject \*parent =
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00504"></span><span class="lineno"> 504</span>
<a href="classKirigami_1_1Platform_1_1PlatformTheme.html"
class="code hl_class">~PlatformTheme</a>()
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00505"></span><span class="lineno"> 505</span>

</div>

<div class="line">

<span id="l00506"></span><span class="lineno"> 506</span>
<span class="keywordtype">void</span> setColorSet(<a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a6a8961179c585d484167de50013f57af"
class="code hl_enumeration">PlatformTheme::ColorSet</a>);

</div>

<div class="line">

<span id="l00507"></span><span class="lineno"> 507</span> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a6a8961179c585d484167de50013f57af"
class="code hl_enumeration">PlatformTheme::ColorSet</a> colorSet()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00508"></span><span class="lineno"> 508</span>

</div>

<div class="line">

<span id="l00509"></span><span class="lineno"> 509</span>
<span class="keywordtype">void</span> setColorGroup(<a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#aed8705620e8e86f7f00d211653700837"
class="code hl_enumeration">PlatformTheme::ColorGroup</a>);

</div>

<div class="line">

<span id="l00510"></span><span class="lineno"> 510</span> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#aed8705620e8e86f7f00d211653700837"
class="code hl_enumeration">PlatformTheme::ColorGroup</a> colorGroup()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00511"></span><span class="lineno"> 511</span>

</div>

<div class="line">

<span id="l00512"></span><span class="lineno"> 512</span>
<span class="keywordtype">bool</span> inherit()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00513"></span><span class="lineno"> 513</span>
<span class="keywordtype">void</span>
setInherit(<span class="keywordtype">bool</span> inherit);

</div>

<div class="line">

<span id="l00514"></span><span class="lineno"> 514</span>

</div>

<div class="line">

<span id="l00515"></span><span class="lineno"> 515</span>
<span class="comment">// foreground colors</span>

</div>

<div class="line">

<span id="l00516"></span><span class="lineno"> 516</span> QColor
textColor() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00517"></span><span class="lineno"> 517</span> QColor
disabledTextColor() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00518"></span><span class="lineno"> 518</span> QColor
highlightedTextColor() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00519"></span><span class="lineno"> 519</span> QColor
activeTextColor() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00520"></span><span class="lineno"> 520</span> QColor
linkColor() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00521"></span><span class="lineno"> 521</span> QColor
visitedLinkColor() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00522"></span><span class="lineno"> 522</span> QColor
negativeTextColor() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00523"></span><span class="lineno"> 523</span> QColor
neutralTextColor() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00524"></span><span class="lineno"> 524</span> QColor
positiveTextColor() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00525"></span><span class="lineno"> 525</span>

</div>

<div class="line">

<span id="l00526"></span><span class="lineno"> 526</span>
<span class="comment">// background colors</span>

</div>

<div class="line">

<span id="l00527"></span><span class="lineno"> 527</span> QColor
backgroundColor() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00528"></span><span class="lineno"> 528</span> QColor
alternateBackgroundColor() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00529"></span><span class="lineno"> 529</span> QColor
highlightColor() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00530"></span><span class="lineno"> 530</span> QColor
activeBackgroundColor() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00531"></span><span class="lineno"> 531</span> QColor
linkBackgroundColor() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00532"></span><span class="lineno"> 532</span> QColor
visitedLinkBackgroundColor() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00533"></span><span class="lineno"> 533</span> QColor
negativeBackgroundColor() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00534"></span><span class="lineno"> 534</span> QColor
neutralBackgroundColor() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00535"></span><span class="lineno"> 535</span> QColor
positiveBackgroundColor() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00536"></span><span class="lineno"> 536</span>

</div>

<div class="line">

<span id="l00537"></span><span class="lineno"> 537</span>
<span class="comment">// decoration colors</span>

</div>

<div class="line">

<span id="l00538"></span><span class="lineno"> 538</span> QColor
focusColor() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00539"></span><span class="lineno"> 539</span> QColor
hoverColor() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00540"></span><span class="lineno"> 540</span>

</div>

<div class="line">

<span id="l00541"></span><span class="lineno"> 541</span> QFont
defaultFont() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00542"></span><span class="lineno"> 542</span> QFont
smallFont() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00543"></span><span class="lineno"> 543</span> QFont
fixedWidthFont() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00544"></span><span class="lineno"> 544</span>

</div>

<div class="line">

<span id="l00545"></span><span class="lineno"> 545</span>
<span class="comment">// this may is used by the desktop QQC2 to set the
styleoption palettes</span>

</div>

<div class="line">

<span id="l00546"></span><span class="lineno"> 546</span> QPalette
palette() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00547"></span><span class="lineno"> 547</span>

</div>

<div class="line">

<span id="l00548"></span><span class="lineno"> 548</span> qreal
frameContrast() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00549"></span><span class="lineno"> 549</span> qreal
lightFrameContrast() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00550"></span><span class="lineno">
550</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00551"></span><span class="lineno">
551</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00552"></span><span class="lineno">
552</span><span class="comment"> \* This will be used by desktopicon to
fetch icons with KIconLoader.</span>

</div>

<div class="line">

<span id="l00553"></span><span class="lineno">
553</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00554"></span><span class="lineno"> 554</span>
<span class="keyword">virtual</span> Q_INVOKABLE QIcon
iconFromTheme(<span class="keyword">const</span> QString &name,
<span class="keyword">const</span> QColor &customColor =
Qt::transparent);

</div>

<div class="line">

<span id="l00555"></span><span class="lineno"> 555</span>

</div>

<div class="line">

<span id="l00556"></span><span class="lineno"> 556</span>
<span class="keywordtype">bool</span> supportsIconColoring()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00557"></span><span class="lineno"> 557</span>

</div>

<div class="line">

<span id="l00558"></span><span class="lineno"> 558</span>
<span class="comment">// foreground colors</span>

</div>

<div class="line">

<span id="l00559"></span><span class="lineno"> 559</span>
<span class="keywordtype">void</span>
setCustomTextColor(<span class="keyword">const</span> QColor &color =
QColor());

</div>

<div class="line">

<span id="l00560"></span><span class="lineno"> 560</span>
<span class="keywordtype">void</span>
setCustomDisabledTextColor(<span class="keyword">const</span> QColor
&color = QColor());

</div>

<div class="line">

<span id="l00561"></span><span class="lineno"> 561</span>
<span class="keywordtype">void</span>
setCustomHighlightedTextColor(<span class="keyword">const</span> QColor
&color = QColor());

</div>

<div class="line">

<span id="l00562"></span><span class="lineno"> 562</span>
<span class="keywordtype">void</span>
setCustomActiveTextColor(<span class="keyword">const</span> QColor
&color = QColor());

</div>

<div class="line">

<span id="l00563"></span><span class="lineno"> 563</span>
<span class="keywordtype">void</span>
setCustomLinkColor(<span class="keyword">const</span> QColor &color =
QColor());

</div>

<div class="line">

<span id="l00564"></span><span class="lineno"> 564</span>
<span class="keywordtype">void</span>
setCustomVisitedLinkColor(<span class="keyword">const</span> QColor
&color = QColor());

</div>

<div class="line">

<span id="l00565"></span><span class="lineno"> 565</span>
<span class="keywordtype">void</span>
setCustomNegativeTextColor(<span class="keyword">const</span> QColor
&color = QColor());

</div>

<div class="line">

<span id="l00566"></span><span class="lineno"> 566</span>
<span class="keywordtype">void</span>
setCustomNeutralTextColor(<span class="keyword">const</span> QColor
&color = QColor());

</div>

<div class="line">

<span id="l00567"></span><span class="lineno"> 567</span>
<span class="keywordtype">void</span>
setCustomPositiveTextColor(<span class="keyword">const</span> QColor
&color = QColor());

</div>

<div class="line">

<span id="l00568"></span><span class="lineno"> 568</span>
<span class="comment">// background colors</span>

</div>

<div class="line">

<span id="l00569"></span><span class="lineno"> 569</span>
<span class="keywordtype">void</span>
setCustomBackgroundColor(<span class="keyword">const</span> QColor
&color = QColor());

</div>

<div class="line">

<span id="l00570"></span><span class="lineno"> 570</span>
<span class="keywordtype">void</span>
setCustomAlternateBackgroundColor(<span class="keyword">const</span>
QColor &color = QColor());

</div>

<div class="line">

<span id="l00571"></span><span class="lineno"> 571</span>
<span class="keywordtype">void</span>
setCustomHighlightColor(<span class="keyword">const</span> QColor &color
= QColor());

</div>

<div class="line">

<span id="l00572"></span><span class="lineno"> 572</span>
<span class="keywordtype">void</span>
setCustomActiveBackgroundColor(<span class="keyword">const</span> QColor
&color = QColor());

</div>

<div class="line">

<span id="l00573"></span><span class="lineno"> 573</span>
<span class="keywordtype">void</span>
setCustomLinkBackgroundColor(<span class="keyword">const</span> QColor
&color = QColor());

</div>

<div class="line">

<span id="l00574"></span><span class="lineno"> 574</span>
<span class="keywordtype">void</span>
setCustomVisitedLinkBackgroundColor(<span class="keyword">const</span>
QColor &color = QColor());

</div>

<div class="line">

<span id="l00575"></span><span class="lineno"> 575</span>
<span class="keywordtype">void</span>
setCustomNegativeBackgroundColor(<span class="keyword">const</span>
QColor &color = QColor());

</div>

<div class="line">

<span id="l00576"></span><span class="lineno"> 576</span>
<span class="keywordtype">void</span>
setCustomNeutralBackgroundColor(<span class="keyword">const</span>
QColor &color = QColor());

</div>

<div class="line">

<span id="l00577"></span><span class="lineno"> 577</span>
<span class="keywordtype">void</span>
setCustomPositiveBackgroundColor(<span class="keyword">const</span>
QColor &color = QColor());

</div>

<div class="line">

<span id="l00578"></span><span class="lineno"> 578</span>
<span class="comment">// decoration colors</span>

</div>

<div class="line">

<span id="l00579"></span><span class="lineno"> 579</span>
<span class="keywordtype">void</span>
setCustomFocusColor(<span class="keyword">const</span> QColor &color =
QColor());

</div>

<div class="line">

<span id="l00580"></span><span class="lineno"> 580</span>
<span class="keywordtype">void</span>
setCustomHoverColor(<span class="keyword">const</span> QColor &color =
QColor());

</div>

<div class="line">

<span id="l00581"></span><span class="lineno"> 581</span>

</div>

<div class="line">

<span id="l00582"></span><span class="lineno">
582</span><span class="preprocessor">\#if
KIRIGAMIPLATFORM_ENABLE_DEPRECATED_SINCE(6, 24)</span>

</div>

<div class="line">

<span id="l00583"></span><span class="lineno"> 583</span>
KIRIGAMIPLATFORM_DEPRECATED_VERSION(6, 24,
<span class="stringliteral">"Use StyleHints::useAlternateBackgroundColor
instead"</span>)

</div>

<div class="line">

<span id="l00584"></span><span class="lineno"> 584</span> bool
useAlternateBackgroundColor() const;

</div>

<div class="line">

<span id="l00585"></span><span class="lineno"> 585</span>
KIRIGAMIPLATFORM_DEPRECATED_VERSION(6, 24,
<span class="stringliteral">"Use
StyleHints::setUseAlternateBackgroundColor instead"</span>)

</div>

<div class="line">

<span id="l00586"></span><span class="lineno"> 586</span>
<span class="keywordtype">void</span>
setUseAlternateBackgroundColor(<span class="keywordtype">bool</span>
alternate);

</div>

<div class="line">

<span id="l00587"></span><span class="lineno">
587</span><span class="preprocessor">\#endif</span>

</div>

<div class="line">

<span id="l00588"></span><span class="lineno"> 588</span>

</div>

<div class="line">

<span id="l00589"></span><span class="lineno"> 589</span>
<span class="comment">// QML attached property</span>

</div>

<div class="line">

<span id="l00590"></span><span class="lineno"> 590</span>
<span class="keyword">static</span>
<a href="classKirigami_1_1Platform_1_1PlatformTheme.html"
class="code hl_class">PlatformTheme</a> \*qmlAttachedProperties(QObject
\*<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00591"></span><span class="lineno"> 591</span>

</div>

<div class="line">

<span id="l00592"></span><span class="lineno"> 592</span>Q_SIGNALS:

</div>

<div class="line">

<span id="l00593"></span><span class="lineno"> 593</span>
<span class="keywordtype">void</span> colorsChanged();

</div>

<div class="line">

<span id="l00594"></span><span class="lineno"> 594</span>
<span class="keywordtype">void</span>
defaultFontChanged(<span class="keyword">const</span> QFont &font);

</div>

<div class="line">

<span id="l00595"></span><span class="lineno"> 595</span>
<span class="keywordtype">void</span>
smallFontChanged(<span class="keyword">const</span> QFont &font);

</div>

<div class="line">

<span id="l00596"></span><span class="lineno"> 596</span>
<span class="keywordtype">void</span>
fixedWidthFontChanged(<span class="keyword">const</span> QFont &font);

</div>

<div class="line">

<span id="l00597"></span><span class="lineno"> 597</span>
<span class="keywordtype">void</span> colorSetChanged(<a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a6a8961179c585d484167de50013f57af"
class="code hl_enumeration">Kirigami::Platform::PlatformTheme::ColorSet</a>
colorSet);

</div>

<div class="line">

<span id="l00598"></span><span class="lineno"> 598</span>
<span class="keywordtype">void</span> colorGroupChanged(<a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#aed8705620e8e86f7f00d211653700837"
class="code hl_enumeration">Kirigami::Platform::PlatformTheme::ColorGroup</a>
colorGroup);

</div>

<div class="line">

<span id="l00599"></span><span class="lineno"> 599</span>
<span class="keywordtype">void</span>
paletteChanged(<span class="keyword">const</span> QPalette &pal);

</div>

<div class="line">

<span id="l00600"></span><span class="lineno"> 600</span>
<span class="keywordtype">void</span>
inheritChanged(<span class="keywordtype">bool</span> inherit);

</div>

<div class="line">

<span id="l00601"></span><span class="lineno"> 601</span>
<span class="keywordtype">void</span>
useAlternateBackgroundColorChanged(<span class="keywordtype">bool</span>
alternate);

</div>

<div class="line">

<span id="l00602"></span><span class="lineno"> 602</span>
<span class="keywordtype">void</span> frameContrastChanged(qreal
contrast);

</div>

<div class="line">

<span id="l00603"></span><span class="lineno"> 603</span>

</div>

<div class="line">

<span id="l00604"></span><span class="lineno">
604</span><span class="keyword">protected</span>:<span class="comment"></span>

</div>

<div class="line">

<span id="l00605"></span><span class="lineno">
605</span><span class="comment"> /// To set in the constructors so the
changes trackers can avoid emitting</span>

</div>

<div class="line">

<span id="l00606"></span><span class="lineno"> 606</span>
<span class="keywordtype">void</span>
setConstructing(<span class="keywordtype">bool</span> isConstructing);

</div>

<div class="line">

<span id="l00607"></span><span class="lineno"> 607</span>

</div>

<div class="line">

<span id="l00608"></span><span class="lineno"> 608</span>
<span class="comment">// Setters, not accessible from QML but from
implementations</span>

</div>

<div class="line">

<span id="l00609"></span><span class="lineno"> 609</span>
<span class="keywordtype">void</span>
setSupportsIconColoring(<span class="keywordtype">bool</span> support);

</div>

<div class="line">

<span id="l00610"></span><span class="lineno"> 610</span>

</div>

<div class="line">

<span id="l00611"></span><span class="lineno"> 611</span>
<span class="comment">// foreground colors</span>

</div>

<div class="line">

<span id="l00612"></span><span class="lineno"> 612</span>
<span class="keywordtype">void</span>
setTextColor(<span class="keyword">const</span> QColor &color);

</div>

<div class="line">

<span id="l00613"></span><span class="lineno"> 613</span>
<span class="keywordtype">void</span>
setDisabledTextColor(<span class="keyword">const</span> QColor &color);

</div>

<div class="line">

<span id="l00614"></span><span class="lineno"> 614</span>
<span class="keywordtype">void</span>
setHighlightedTextColor(<span class="keyword">const</span> QColor
&color);

</div>

<div class="line">

<span id="l00615"></span><span class="lineno"> 615</span>
<span class="keywordtype">void</span>
setActiveTextColor(<span class="keyword">const</span> QColor &color);

</div>

<div class="line">

<span id="l00616"></span><span class="lineno"> 616</span>
<span class="keywordtype">void</span>
setLinkColor(<span class="keyword">const</span> QColor &color);

</div>

<div class="line">

<span id="l00617"></span><span class="lineno"> 617</span>
<span class="keywordtype">void</span>
setVisitedLinkColor(<span class="keyword">const</span> QColor &color);

</div>

<div class="line">

<span id="l00618"></span><span class="lineno"> 618</span>
<span class="keywordtype">void</span>
setNegativeTextColor(<span class="keyword">const</span> QColor &color);

</div>

<div class="line">

<span id="l00619"></span><span class="lineno"> 619</span>
<span class="keywordtype">void</span>
setNeutralTextColor(<span class="keyword">const</span> QColor &color);

</div>

<div class="line">

<span id="l00620"></span><span class="lineno"> 620</span>
<span class="keywordtype">void</span>
setPositiveTextColor(<span class="keyword">const</span> QColor &color);

</div>

<div class="line">

<span id="l00621"></span><span class="lineno"> 621</span>

</div>

<div class="line">

<span id="l00622"></span><span class="lineno"> 622</span>
<span class="comment">// background colors</span>

</div>

<div class="line">

<span id="l00623"></span><span class="lineno"> 623</span>
<span class="keywordtype">void</span>
setBackgroundColor(<span class="keyword">const</span> QColor &color);

</div>

<div class="line">

<span id="l00624"></span><span class="lineno"> 624</span>
<span class="keywordtype">void</span>
setAlternateBackgroundColor(<span class="keyword">const</span> QColor
&color);

</div>

<div class="line">

<span id="l00625"></span><span class="lineno"> 625</span>
<span class="keywordtype">void</span>
setHighlightColor(<span class="keyword">const</span> QColor &color);

</div>

<div class="line">

<span id="l00626"></span><span class="lineno"> 626</span>
<span class="keywordtype">void</span>
setActiveBackgroundColor(<span class="keyword">const</span> QColor
&color);

</div>

<div class="line">

<span id="l00627"></span><span class="lineno"> 627</span>
<span class="keywordtype">void</span>
setLinkBackgroundColor(<span class="keyword">const</span> QColor
&color);

</div>

<div class="line">

<span id="l00628"></span><span class="lineno"> 628</span>
<span class="keywordtype">void</span>
setVisitedLinkBackgroundColor(<span class="keyword">const</span> QColor
&color);

</div>

<div class="line">

<span id="l00629"></span><span class="lineno"> 629</span>
<span class="keywordtype">void</span>
setNegativeBackgroundColor(<span class="keyword">const</span> QColor
&color);

</div>

<div class="line">

<span id="l00630"></span><span class="lineno"> 630</span>
<span class="keywordtype">void</span>
setNeutralBackgroundColor(<span class="keyword">const</span> QColor
&color);

</div>

<div class="line">

<span id="l00631"></span><span class="lineno"> 631</span>
<span class="keywordtype">void</span>
setPositiveBackgroundColor(<span class="keyword">const</span> QColor
&color);

</div>

<div class="line">

<span id="l00632"></span><span class="lineno"> 632</span>

</div>

<div class="line">

<span id="l00633"></span><span class="lineno"> 633</span>
<span class="comment">// decoration colors</span>

</div>

<div class="line">

<span id="l00634"></span><span class="lineno"> 634</span>
<span class="keywordtype">void</span>
setFocusColor(<span class="keyword">const</span> QColor &color);

</div>

<div class="line">

<span id="l00635"></span><span class="lineno"> 635</span>
<span class="keywordtype">void</span>
setHoverColor(<span class="keyword">const</span> QColor &color);

</div>

<div class="line">

<span id="l00636"></span><span class="lineno"> 636</span>

</div>

<div class="line">

<span id="l00637"></span><span class="lineno"> 637</span>
<span class="keywordtype">void</span>
setDefaultFont(<span class="keyword">const</span> QFont &defaultFont);

</div>

<div class="line">

<span id="l00638"></span><span class="lineno"> 638</span>
<span class="keywordtype">void</span>
setSmallFont(<span class="keyword">const</span> QFont &smallFont);

</div>

<div class="line">

<span id="l00639"></span><span class="lineno"> 639</span>
<span class="keywordtype">void</span>
setFixedWidthFont(<span class="keyword">const</span> QFont
&fixedWidthFont);

</div>

<div class="line">

<span id="l00640"></span><span class="lineno"> 640</span>
<span class="keywordtype">void</span> setFrameContrast(qreal contrast);

</div>

<div class="line">

<span id="l00641"></span><span class="lineno"> 641</span>

</div>

<div class="line">

<span id="l00642"></span><span class="lineno"> 642</span>
<span class="keywordtype">bool</span> event(QEvent \*event)
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00643"></span><span class="lineno"> 643</span>

</div>

<div class="line">

<span id="l00644"></span><span class="lineno">
644</span><span class="keyword">private</span>:

</div>

<div class="line">

<span id="l00645"></span><span class="lineno"> 645</span>
KIRIGAMIPLATFORM_NO_EXPORT <span class="keywordtype">void</span>
update();

</div>

<div class="line">

<span id="l00646"></span><span class="lineno"> 646</span>
KIRIGAMIPLATFORM_NO_EXPORT <span class="keywordtype">void</span>
updateChildren(QObject \*item);

</div>

<div class="line">

<span id="l00647"></span><span class="lineno"> 647</span>
KIRIGAMIPLATFORM_NO_EXPORT QObject \*determineParent(QObject
\*<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00648"></span><span class="lineno"> 648</span>
KIRIGAMIPLATFORM_NO_EXPORT <span class="keywordtype">void</span>
emitSignalsForChanges(<span class="keywordtype">int</span> changes);

</div>

<div class="line">

<span id="l00649"></span><span class="lineno"> 649</span>

</div>

<div class="line">

<span id="l00650"></span><span class="lineno"> 650</span>
PlatformThemePrivate \*d;

</div>

<div class="line">

<span id="l00651"></span><span class="lineno"> 651</span>
<span class="keyword">friend</span> <span class="keyword">class
</span>PlatformThemePrivate;

</div>

<div class="line">

<span id="l00652"></span><span class="lineno"> 652</span>
<span class="keyword">friend</span> <span class="keyword">class
</span>PlatformThemeData;

</div>

<div class="line">

<span id="l00653"></span><span class="lineno"> 653</span>
<span class="keyword">friend</span> <span class="keyword">class
</span><a href="classKirigami_1_1Platform_1_1PlatformThemeChangeTracker.html"
class="code hl_class">PlatformThemeChangeTracker</a>;

</div>

<div class="line">

<span id="l00654"></span><span class="lineno"> 654</span>};

</div>

</div>

<div class="line">

<span id="l00655"></span><span class="lineno">
655</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00656"></span><span class="lineno">
656</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00657"></span><span class="lineno">
657</span><span class="comment"> \* \brief A class that tracks changes
to PlatformTheme properties and emits signals at the right
moment.</span>

</div>

<div class="line">

<span id="l00658"></span><span class="lineno">
658</span><span class="comment"> \* \inheaderfile
Kirigami/Platform/PlatformTheme</span>

</div>

<div class="line">

<span id="l00659"></span><span class="lineno">
659</span><span class="comment"> \* \inmodule KirigamiPlatform</span>

</div>

<div class="line">

<span id="l00660"></span><span class="lineno">
660</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00661"></span><span class="lineno">
661</span><span class="comment"> \* This should be used by PlatformTheme
implementations to ensure that multiple</span>

</div>

<div class="line">

<span id="l00662"></span><span class="lineno">
662</span><span class="comment"> \* changes to a PlatformTheme's
properties do not emit multiple change signals,</span>

</div>

<div class="line">

<span id="l00663"></span><span class="lineno">
663</span><span class="comment"> \* instead batching all of them into a
single signal emission. This then ensures</span>

</div>

<div class="line">

<span id="l00664"></span><span class="lineno">
664</span><span class="comment"> \* things making use of PlatformTheme
aren't needlessly redrawn or redrawn in a</span>

</div>

<div class="line">

<span id="l00665"></span><span class="lineno">
665</span><span class="comment"> \* partially changed state.</span>

</div>

<div class="line">

<span id="l00666"></span><span class="lineno">
666</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00667"></span><span class="lineno">
667</span><span class="comment"> \* \since 6.7</span>

</div>

<div class="line">

<span id="l00668"></span><span class="lineno">
668</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00669"></span><span class="lineno">
669</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00670" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00670"></span><span class="lineno">
<a href="classKirigami_1_1Platform_1_1PlatformThemeChangeTracker.html"
class="line">670</a></span><span class="keyword">class
</span>KIRIGAMIPLATFORM_EXPORT PlatformThemeChangeTracker

</div>

<div class="line">

<span id="l00671"></span><span class="lineno"> 671</span>{

</div>

<div class="line">

<span id="l00672"></span><span class="lineno">
672</span><span class="keyword">public</span>:<span class="comment"></span>

</div>

<div class="line">

<span id="l00673"></span><span class="lineno">
673</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00674"></span><span class="lineno">
674</span><span class="comment"> \* \enum
Kirigami::Platform::PlatformThemeChangeTracker::PropertyChange</span>

</div>

<div class="line">

<span id="l00675"></span><span class="lineno">
675</span><span class="comment"> \* \brief Flags used to indicate
changes made to certain properties.</span>

</div>

<div class="line">

<span id="l00676"></span><span class="lineno">
676</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00677"></span><span class="lineno">
677</span><span class="comment"> \* \value None</span>

</div>

<div class="line">

<span id="l00678"></span><span class="lineno">
678</span><span class="comment"> \* \value ColorSet</span>

</div>

<div class="line">

<span id="l00679"></span><span class="lineno">
679</span><span class="comment"> \* \value ColorGroup</span>

</div>

<div class="line">

<span id="l00680"></span><span class="lineno">
680</span><span class="comment"> \* \value Color</span>

</div>

<div class="line">

<span id="l00681"></span><span class="lineno">
681</span><span class="comment"> \* \value Palette</span>

</div>

<div class="line">

<span id="l00682"></span><span class="lineno">
682</span><span class="comment"> \* \value Font</span>

</div>

<div class="line">

<span id="l00683"></span><span class="lineno">
683</span><span class="comment"> \* \value Data</span>

</div>

<div class="line">

<span id="l00684"></span><span class="lineno">
684</span><span class="comment"> \* \value FrameContrast</span>

</div>

<div class="line">

<span id="l00685"></span><span class="lineno">
685</span><span class="comment"> \* \value All</span>

</div>

<div class="line">

<span id="l00686"></span><span class="lineno">
686</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00687"></span><span class="lineno"> 687</span>
<span class="keyword">enum class</span> PropertyChange : uint8_t {

</div>

<div class="line">

<span id="l00688"></span><span class="lineno"> 688</span> None = 0,

</div>

<div class="line">

<span id="l00689"></span><span class="lineno"> 689</span> ColorSet = 1
\<\< 0,

</div>

<div class="line">

<span id="l00690"></span><span class="lineno"> 690</span> ColorGroup = 1
\<\< 1,

</div>

<div class="line">

<span id="l00691"></span><span class="lineno"> 691</span> Color = 1 \<\<
2,

</div>

<div class="line">

<span id="l00692"></span><span class="lineno"> 692</span> Palette = 1
\<\< 3,

</div>

<div class="line">

<span id="l00693"></span><span class="lineno"> 693</span> Font = 1 \<\<
4,

</div>

<div class="line">

<span id="l00694"></span><span class="lineno"> 694</span> Data = 1 \<\<
5,

</div>

<div class="line">

<span id="l00695"></span><span class="lineno"> 695</span> FrameContrast
= 1 \<\< 6,

</div>

<div class="line">

<span id="l00696"></span><span class="lineno"> 696</span> All = ColorSet
\| ColorGroup \| Color \| Palette \| Font \| Data \| FrameContrast,

</div>

<div class="line">

<span id="l00697"></span><span class="lineno"> 697</span> };

</div>

<div class="line">

<span id="l00698"></span><span class="lineno"> 698</span>
Q_DECLARE_FLAGS(PropertyChanges, PropertyChange)

</div>

<div class="line">

<span id="l00699"></span><span class="lineno"> 699</span>

</div>

<div class="line">

<span id="l00700"></span><span class="lineno"> 700</span>
PlatformThemeChangeTracker(<a href="classKirigami_1_1Platform_1_1PlatformTheme.html"
class="code hl_class">PlatformTheme</a> \*theme, PropertyChanges changes
= PropertyChange::None);

</div>

<div class="line">

<span id="l00701"></span><span class="lineno"> 701</span>
~PlatformThemeChangeTracker();

</div>

<div class="line">

<span id="l00702"></span><span class="lineno"> 702</span>

</div>

<div class="line">

<span id="l00703"></span><span class="lineno"> 703</span>
<span class="keywordtype">void</span> markDirty(PropertyChanges
changes);

</div>

<div class="line">

<span id="l00704"></span><span class="lineno"> 704</span>

</div>

<div class="line">

<span id="l00705"></span><span class="lineno">
705</span><span class="keyword">private</span>:

</div>

<div class="line">

<span id="l00706"></span><span class="lineno"> 706</span>
<a href="classKirigami_1_1Platform_1_1PlatformTheme.html"
class="code hl_class">PlatformTheme</a> \*m_theme;

</div>

<div class="line">

<span id="l00707"></span><span class="lineno"> 707</span>

</div>

<div class="line">

<span id="l00708"></span><span class="lineno"> 708</span>
<span class="comment">// Per-PlatformTheme data that we need for
PlatformThemeChangeBlocker.</span>

</div>

<div class="line">

<span id="l00709"></span><span class="lineno"> 709</span>
<span class="comment">// We don't want to store this in PlatformTheme
since that would increase the</span>

</div>

<div class="line">

<span id="l00710"></span><span class="lineno"> 710</span>
<span class="comment">// size of every instance of PlatformTheme while
it's only used when we want to</span>

</div>

<div class="line">

<span id="l00711"></span><span class="lineno"> 711</span>
<span class="comment">// block property change signal emissions. So
instead we store it in a separate</span>

</div>

<div class="line">

<span id="l00712"></span><span class="lineno"> 712</span>
<span class="comment">// hash using the PlatformTheme as key.</span>

</div>

<div class="line">

<span id="l00713"></span><span class="lineno"> 713</span>
<span class="keyword">struct </span>Data {

</div>

<div class="line">

<span id="l00714"></span><span class="lineno"> 714</span>
PropertyChanges changes;

</div>

<div class="line">

<span id="l00715"></span><span class="lineno"> 715</span> };

</div>

<div class="line">

<span id="l00716"></span><span class="lineno"> 716</span>

</div>

<div class="line">

<span id="l00717"></span><span class="lineno"> 717</span>
std::shared_ptr\<Data\> m_data;

</div>

<div class="line">

<span id="l00718"></span><span class="lineno"> 718</span>

</div>

<div class="line">

<span id="l00719"></span><span class="lineno"> 719</span>
<span class="keyword">inline</span> <span class="keyword">static</span>
QHash\<PlatformTheme \*, std::weak_ptr\<Data\>\> s_blockedChanges;

</div>

<div class="line">

<span id="l00720"></span><span class="lineno"> 720</span>};

</div>

</div>

<div class="line">

<span id="l00721"></span><span class="lineno"> 721</span>

</div>

<div class="line">

<span id="l00722"></span><span class="lineno">
722</span><span class="keyword">namespace </span>PlatformThemeEvents

</div>

<div class="line">

<span id="l00723"></span><span class="lineno"> 723</span>{

</div>

<div class="line">

<span id="l00724"></span><span class="lineno">
724</span><span class="comment">// TODO qdoc document this?</span>

</div>

<div class="line">

<span id="l00725"></span><span class="lineno">
725</span><span class="comment">// To avoid the overhead of Qt's
signal/slot connections, we use custom events</span>

</div>

<div class="line">

<span id="l00726"></span><span class="lineno">
726</span><span class="comment">// to communicate with subclasses. This
way, we can indicate what actually</span>

</div>

<div class="line">

<span id="l00727"></span><span class="lineno">
727</span><span class="comment">// changed without needing to add new
virtual functions to PlatformTheme which</span>

</div>

<div class="line">

<span id="l00728"></span><span class="lineno">
728</span><span class="comment">// would break binary
compatibility.</span>

</div>

<div class="line">

<span id="l00729"></span><span class="lineno">
729</span><span class="comment">//</span>

</div>

<div class="line">

<span id="l00730"></span><span class="lineno">
730</span><span class="comment">// To handle these events in your
subclass, override QObject::event() and check</span>

</div>

<div class="line">

<span id="l00731"></span><span class="lineno">
731</span><span class="comment">// if you receive one of these events,
then do what is needed. Finally, make</span>

</div>

<div class="line">

<span id="l00732"></span><span class="lineno">
732</span><span class="comment">// sure to call PlatformTheme::event()
since that will also do some processing</span>

</div>

<div class="line">

<span id="l00733"></span><span class="lineno">
733</span><span class="comment">// of these events.</span>

</div>

<div class="line">

<span id="l00734"></span><span class="lineno"> 734</span>

</div>

<div class="line">

<span id="l00735"></span><span class="lineno">
735</span><span class="keyword">template</span>\<<span class="keyword">typename</span>
T\>

</div>

<div class="line">

<span id="l00736"></span><span class="lineno">
736</span><span class="keyword">class </span>KIRIGAMIPLATFORM_EXPORT
PropertyChangedEvent : <span class="keyword">public</span> QEvent

</div>

<div class="line">

<span id="l00737"></span><span class="lineno"> 737</span>{

</div>

<div class="line">

<span id="l00738"></span><span class="lineno">
738</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00739"></span><span class="lineno"> 739</span>
PropertyChangedEvent(<a href="classKirigami_1_1Platform_1_1PlatformTheme.html"
class="code hl_class">PlatformTheme</a> \*theme,
<span class="keyword">const</span> T &previous,
<span class="keyword">const</span> T &current)

</div>

<div class="line">

<span id="l00740"></span><span class="lineno"> 740</span> :
QEvent(PropertyChangedEvent\<T\>::type)

</div>

<div class="line">

<span id="l00741"></span><span class="lineno"> 741</span> ,
sender(theme)

</div>

<div class="line">

<span id="l00742"></span><span class="lineno"> 742</span> ,
oldValue(previous)

</div>

<div class="line">

<span id="l00743"></span><span class="lineno"> 743</span> ,
newValue(current)

</div>

<div class="line">

<span id="l00744"></span><span class="lineno"> 744</span> {

</div>

<div class="line">

<span id="l00745"></span><span class="lineno"> 745</span> }

</div>

<div class="line">

<span id="l00746"></span><span class="lineno"> 746</span>

</div>

<div class="line">

<span id="l00747"></span><span class="lineno"> 747</span> PlatformTheme
\*sender;

</div>

<div class="line">

<span id="l00748"></span><span class="lineno"> 748</span> T oldValue;

</div>

<div class="line">

<span id="l00749"></span><span class="lineno"> 749</span> T newValue;

</div>

<div class="line">

<span id="l00750"></span><span class="lineno"> 750</span>

</div>

<div class="line">

<span id="l00751"></span><span class="lineno"> 751</span>
<span class="keyword">static</span> QEvent::Type type;

</div>

<div class="line">

<span id="l00752"></span><span class="lineno"> 752</span>};

</div>

<div class="line">

<span id="l00753"></span><span class="lineno"> 753</span>

</div>

<div class="line">

<span id="l00754"></span><span class="lineno">
754</span><span class="keyword">using </span>DataChangedEvent =
PropertyChangedEvent\<std::shared_ptr\<PlatformThemeData\>\>;

</div>

<div class="line">

<span id="l00755"></span><span class="lineno">
755</span><span class="keyword">using </span>ColorSetChangedEvent =
PropertyChangedEvent\<PlatformTheme::ColorSet\>;

</div>

<div class="line">

<span id="l00756"></span><span class="lineno">
756</span><span class="keyword">using </span>ColorGroupChangedEvent =
PropertyChangedEvent\<PlatformTheme::ColorGroup\>;

</div>

<div class="line">

<span id="l00757"></span><span class="lineno">
757</span><span class="keyword">using </span>ColorChangedEvent =
PropertyChangedEvent\<QColor\>;

</div>

<div class="line">

<span id="l00758"></span><span class="lineno">
758</span><span class="keyword">using </span>FontChangedEvent =
PropertyChangedEvent\<QFont\>;

</div>

<div class="line">

<span id="l00759"></span><span class="lineno">
759</span><span class="keyword">using </span>FrameContrastChangedEvent =
PropertyChangedEvent\<qreal\>;

</div>

<div class="line">

<span id="l00760"></span><span class="lineno"> 760</span>}

</div>

<div class="line">

<span id="l00761"></span><span class="lineno"> 761</span>

</div>

<div class="line">

<span id="l00762"></span><span class="lineno"> 762</span>}

</div>

<div class="line">

<span id="l00763"></span><span class="lineno"> 763</span>}
<span class="comment">// namespace Kirigami</span>

</div>

<div class="line">

<span id="l00764"></span><span class="lineno"> 764</span>

</div>

<div class="line">

<span id="l00765"></span><span class="lineno">
765</span>Q_DECLARE_OPERATORS_FOR_FLAGS(Kirigami::Platform::PlatformThemeChangeTracker::PropertyChanges)

</div>

<div class="line">

<span id="l00766"></span><span class="lineno"> 766</span>

</div>

<div class="line">

<span id="l00767"></span><span class="lineno">
767</span><span class="preprocessor">\#endif
</span><span class="comment">// PLATFORMTHEME_H</span>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformThemeChangeTracker_html"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformThemeChangeTracker](classKirigami_1_1Platform_1_1PlatformThemeChangeTracker.html)

</div>

<div class="ttdoc">

A class that tracks changes to PlatformTheme properties and emits
signals at the right moment....

</div>

<div class="ttdef">

**Definition** [platformtheme.h:671](#l00670)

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

**Definition** [platformtheme.h:47](#l00046)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_a0fff6168eb9642a245dfbc7cb7964350"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::neutralTextColor](classKirigami_1_1Platform_1_1PlatformTheme.html#a0fff6168eb9642a245dfbc7cb7964350)

</div>

<div class="ttdeci">

QColor neutralTextColor

</div>

<div class="ttdef">

**Definition** [platformtheme.h:206](#l00206)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_a1525806d5409a0deedef4c857ef26893"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::textColor](classKirigami_1_1Platform_1_1PlatformTheme.html#a1525806d5409a0deedef4c857ef26893)

</div>

<div class="ttdeci">

QColor textColor

</div>

<div class="ttdef">

**Definition** [platformtheme.h:116](#l00116)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_a19ccb5d86c62e8dcaf4e5754113a0e71"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::activeTextColor](classKirigami_1_1Platform_1_1PlatformTheme.html#a19ccb5d86c62e8dcaf4e5754113a0e71)

</div>

<div class="ttdeci">

QColor activeTextColor

</div>

<div class="ttdef">

**Definition** [platformtheme.h:158](#l00158)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_a1f6d70bbb39e7af60606d4ffb0d8805d"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::inherit](classKirigami_1_1Platform_1_1PlatformTheme.html#a1f6d70bbb39e7af60606d4ffb0d8805d)

</div>

<div class="ttdeci">

bool inherit

</div>

<div class="ttdef">

**Definition** [platformtheme.h:103](#l00103)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_a2a30e234b0f80f54c0e1b6ded3e2dde6"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::activeBackgroundColor](classKirigami_1_1Platform_1_1PlatformTheme.html#a2a30e234b0f80f54c0e1b6ded3e2dde6)

</div>

<div class="ttdeci">

QColor activeBackgroundColor

</div>

<div class="ttdef">

**Definition** [platformtheme.h:277](#l00277)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_a2bd2ec37029686d63963d9a686889469"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::highlightColor](classKirigami_1_1Platform_1_1PlatformTheme.html#a2bd2ec37029686d63963d9a686889469)

</div>

<div class="ttdeci">

QColor highlightColor

</div>

<div class="ttdef">

**Definition** [platformtheme.h:265](#l00265)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_a33bb58cd4f14208b49d98a3818cf5fb1"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::linkBackgroundColor](classKirigami_1_1Platform_1_1PlatformTheme.html#a33bb58cd4f14208b49d98a3818cf5fb1)

</div>

<div class="ttdeci">

QColor linkBackgroundColor

</div>

<div class="ttdef">

**Definition** [platformtheme.h:289](#l00289)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_a363809d50c3470ab89b4e9eec8c2ad25"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::visitedLinkBackgroundColor](classKirigami_1_1Platform_1_1PlatformTheme.html#a363809d50c3470ab89b4e9eec8c2ad25)

</div>

<div class="ttdeci">

QColor visitedLinkBackgroundColor

</div>

<div class="ttdef">

**Definition** [platformtheme.h:301](#l00301)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_a3813b4dd542d390a3c4f222ecec8eb05"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::colorGroup](classKirigami_1_1Platform_1_1PlatformTheme.html#a3813b4dd542d390a3c4f222ecec8eb05)

</div>

<div class="ttdeci">

ColorGroup colorGroup

</div>

<div class="ttdef">

**Definition** [platformtheme.h:85](#l00085)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_a3dacef3051da2e210d2f65ac5e4b8863"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::negativeBackgroundColor](classKirigami_1_1Platform_1_1PlatformTheme.html#a3dacef3051da2e210d2f65ac5e4b8863)

</div>

<div class="ttdeci">

QColor negativeBackgroundColor

</div>

<div class="ttdef">

**Definition** [platformtheme.h:313](#l00313)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_a41239a560f31c0e8ac309f276d016319"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::positiveBackgroundColor](classKirigami_1_1Platform_1_1PlatformTheme.html#a41239a560f31c0e8ac309f276d016319)

</div>

<div class="ttdeci">

QColor positiveBackgroundColor

</div>

<div class="ttdef">

**Definition** [platformtheme.h:337](#l00337)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_a466c56b959f7ac1b43cd237b63f24e4a"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::palette](classKirigami_1_1Platform_1_1PlatformTheme.html#a466c56b959f7ac1b43cd237b63f24e4a)

</div>

<div class="ttdeci">

QPalette palette

</div>

<div class="ttdef">

**Definition** [platformtheme.h:423](#l00423)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_a49b47cb9e9ac3cade27e60a7d59fc3b9"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::negativeTextColor](classKirigami_1_1Platform_1_1PlatformTheme.html#a49b47cb9e9ac3cade27e60a7d59fc3b9)

</div>

<div class="ttdeci">

QColor negativeTextColor

</div>

<div class="ttdef">

**Definition** [platformtheme.h:194](#l00194)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_a49faa69d6897ab218a4aec09b6ca8b5b"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::frameContrast](classKirigami_1_1Platform_1_1PlatformTheme.html#a49faa69d6897ab218a4aec09b6ca8b5b)

</div>

<div class="ttdeci">

qreal frameContrast

</div>

<div class="ttdef">

**Definition** [platformtheme.h:437](#l00437)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_a4bfd538457ce2f0b78fa18f5ea3eade1"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::linkColor](classKirigami_1_1Platform_1_1PlatformTheme.html#a4bfd538457ce2f0b78fa18f5ea3eade1)

</div>

<div class="ttdeci">

QColor linkColor

</div>

<div class="ttdef">

**Definition** [platformtheme.h:170](#l00170)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_a4c18e53bc096a168127244f24a3017bd"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::smallFont](classKirigami_1_1Platform_1_1PlatformTheme.html#a4c18e53bc096a168127244f24a3017bd)

</div>

<div class="ttdeci">

QFont smallFont

</div>

<div class="ttdef">

**Definition** [platformtheme.h:398](#l00398)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_a5b040a721ea6ae507f962631713b5423"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::defaultFont](classKirigami_1_1Platform_1_1PlatformTheme.html#a5b040a721ea6ae507f962631713b5423)

</div>

<div class="ttdeci">

QFont defaultFont

</div>

<div class="ttdef">

**Definition** [platformtheme.h:386](#l00386)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_a5dba29905b2878904500196a02a59c82"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::fixedWidthFont](classKirigami_1_1Platform_1_1PlatformTheme.html#a5dba29905b2878904500196a02a59c82)

</div>

<div class="ttdeci">

QFont fixedWidthFont

</div>

<div class="ttdef">

**Definition** [platformtheme.h:410](#l00410)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_a6a8961179c585d484167de50013f57af"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::ColorSet](classKirigami_1_1Platform_1_1PlatformTheme.html#a6a8961179c585d484167de50013f57af)

</div>

<div class="ttdeci">

ColorSet

</div>

<div class="ttdef">

**Definition** [platformtheme.h:464](#l00464)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_a6eaafd30163a444f173cd82fc1356847"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::neutralBackgroundColor](classKirigami_1_1Platform_1_1PlatformTheme.html#a6eaafd30163a444f173cd82fc1356847)

</div>

<div class="ttdeci">

QColor neutralBackgroundColor

</div>

<div class="ttdef">

**Definition** [platformtheme.h:325](#l00325)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_a70d7e0cea70c8b53040d1979c683c683"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::colorSet](classKirigami_1_1Platform_1_1PlatformTheme.html#a70d7e0cea70c8b53040d1979c683c683)

</div>

<div class="ttdeci">

ColorSet colorSet

</div>

<div class="ttdef">

**Definition** [platformtheme.h:67](#l00067)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_a80602529408360908e381e164320d17e"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::visitedLinkColor](classKirigami_1_1Platform_1_1PlatformTheme.html#a80602529408360908e381e164320d17e)

</div>

<div class="ttdeci">

QColor visitedLinkColor

</div>

<div class="ttdef">

**Definition** [platformtheme.h:182](#l00182)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_a819e7cf475a8a5e5c4f96c00cdc2eaa2"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::alternateBackgroundColor](classKirigami_1_1Platform_1_1PlatformTheme.html#a819e7cf475a8a5e5c4f96c00cdc2eaa2)

</div>

<div class="ttdeci">

QColor alternateBackgroundColor

</div>

<div class="ttdef">

**Definition** [platformtheme.h:253](#l00253)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_a8bcd42eb003d2f28109a60599eebad8e"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::disabledTextColor](classKirigami_1_1Platform_1_1PlatformTheme.html#a8bcd42eb003d2f28109a60599eebad8e)

</div>

<div class="ttdeci">

QColor disabledTextColor

</div>

<div class="ttdef">

**Definition** [platformtheme.h:134](#l00134)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_a969bf15351143cfdcd27236e763c89fe"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::focusColor](classKirigami_1_1Platform_1_1PlatformTheme.html#a969bf15351143cfdcd27236e763c89fe)

</div>

<div class="ttdeci">

QColor focusColor

</div>

<div class="ttdef">

**Definition** [platformtheme.h:350](#l00350)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_aa7aa039410fe34382ea3d5cb9ea32414"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::backgroundColor](classKirigami_1_1Platform_1_1PlatformTheme.html#aa7aa039410fe34382ea3d5cb9ea32414)

</div>

<div class="ttdeci">

QColor backgroundColor

</div>

<div class="ttdef">

**Definition** [platformtheme.h:231](#l00231)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_aaaa6079586261ff972afaa8d3495c66d"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::highlightedTextColor](classKirigami_1_1Platform_1_1PlatformTheme.html#aaaa6079586261ff972afaa8d3495c66d)

</div>

<div class="ttdeci">

QColor highlightedTextColor

</div>

<div class="ttdef">

**Definition** [platformtheme.h:146](#l00146)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_ab653b84ebfe345801949157485161b46"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::lightFrameContrast](classKirigami_1_1Platform_1_1PlatformTheme.html#ab653b84ebfe345801949157485161b46)

</div>

<div class="ttdeci">

qreal lightFrameContrast

</div>

<div class="ttdef">

**Definition** [platformtheme.h:451](#l00451)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_aed5e4fa3943d74e2d23b3efb262279b4"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::positiveTextColor](classKirigami_1_1Platform_1_1PlatformTheme.html#aed5e4fa3943d74e2d23b3efb262279b4)

</div>

<div class="ttdeci">

QColor positiveTextColor

</div>

<div class="ttdef">

**Definition** [platformtheme.h:218](#l00218)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_aed8705620e8e86f7f00d211653700837"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::ColorGroup](classKirigami_1_1Platform_1_1PlatformTheme.html#aed8705620e8e86f7f00d211653700837)

</div>

<div class="ttdeci">

ColorGroup

</div>

<div class="ttdef">

**Definition** [platformtheme.h:484](#l00484)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_afb17f70a7f6169535cf3b2e42f921c24"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::hoverColor](classKirigami_1_1Platform_1_1PlatformTheme.html#afb17f70a7f6169535cf3b2e42f921c24)

</div>

<div class="ttdeci">

QColor hoverColor

</div>

<div class="ttdef">

**Definition** [platformtheme.h:362](#l00362)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_afd4bbd60d2d32ff0c788e95b998889f2"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::useAlternateBackgroundColor](classKirigami_1_1Platform_1_1PlatformTheme.html#afd4bbd60d2d32ff0c788e95b998889f2)

</div>

<div class="ttdeci">

bool useAlternateBackgroundColor

</div>

<div class="ttdef">

**Definition** [platformtheme.h:374](#l00374)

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
