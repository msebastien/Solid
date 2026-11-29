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

units.h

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2021 Jonah
Brüchert \<jbb@kaidan.im\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment"> \* SPDX-FileCopyrightText: 2015 Marco
Martin \<mart@kde.org\></span>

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
8</span><span class="preprocessor">\#ifndef KIRIGAMI_UNITS_H</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#define KIRIGAMI_UNITS_H</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<memory\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="preprocessor">\#include \<QObject\></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="preprocessor">\#include \<QQmlEngine\></span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="preprocessor">\#include
"kirigamiplatform_export.h"</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="keyword">class </span>QQmlEngine;

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="keyword">namespace </span>Kirigami

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>{

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="keyword">namespace </span>Platform

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>{

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="keyword">class
</span><a href="classKirigami_1_1Platform_1_1Units.html"
class="code hl_class">Units</a>;

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="keyword">class </span>UnitsPrivate;

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment">// TODO qdoc should this be documented as
C++ API?</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="keyword">class </span>KIRIGAMIPLATFORM_EXPORT
IconSizes : <span class="keyword">public</span> QObject

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>{

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> Q_OBJECT

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> QML_ELEMENT

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>
QML_UNCREATABLE(<span class="stringliteral">"Grouped Property"</span>)

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>
Q_PROPERTY(<span class="keywordtype">int</span> sizeForLabels READ
sizeForLabels NOTIFY sizeForLabelsChanged FINAL)

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>
Q_PROPERTY(<span class="keywordtype">int</span> small READ small NOTIFY
smallChanged FINAL)

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>
Q_PROPERTY(<span class="keywordtype">int</span> smallMedium READ
smallMedium NOTIFY smallMediumChanged FINAL)

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>
Q_PROPERTY(<span class="keywordtype">int</span> medium READ medium
NOTIFY mediumChanged FINAL)

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
Q_PROPERTY(<span class="keywordtype">int</span> large READ large NOTIFY
largeChanged FINAL)

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>
Q_PROPERTY(<span class="keywordtype">int</span> huge READ huge NOTIFY
hugeChanged FINAL)

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>
Q_PROPERTY(<span class="keywordtype">int</span> enormous READ enormous
NOTIFY enormousChanged FINAL)

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>public:

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> IconSizes(Units
\*units);

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>
<span class="keywordtype">int</span> sizeForLabels() const;

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>
<span class="keywordtype">int</span> small() const;

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
<span class="keywordtype">int</span> smallMedium() const;

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>
<span class="keywordtype">int</span> medium() const;

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>
<span class="keywordtype">int</span> large() const;

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
<span class="keywordtype">int</span> huge() const;

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
<span class="keywordtype">int</span> enormous() const;

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span> Q_INVOKABLE
<span class="keywordtype">int</span>
roundedIconSize(<span class="keywordtype">int</span> size) const;

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>private:

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> Units
\*m_units;

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>Q_SIGNALS:

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
<span class="keywordtype">void</span> sizeForLabelsChanged();

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>
<span class="keywordtype">void</span> smallChanged();

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>
<span class="keywordtype">void</span> smallMediumChanged();

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
<span class="keywordtype">void</span> mediumChanged();

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>
<span class="keywordtype">void</span> largeChanged();

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>
<span class="keywordtype">void</span> hugeChanged();

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>
<span class="keywordtype">void</span> enormousChanged();

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>};

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> \* \qmlsingletontype Units</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> \* \inqmlmodule
org.kde.kirigami.platform</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> \* \nativetype
Kirigami::Platform::Units</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \* \brief A set of values to define
semantically sizes and durations.</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> \* \class
Kirigami::Platform::Units</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> \* \inheaderfile
Kirigami/Platform/Units</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"> \* \inmodule KirigamiPlatform</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> \* \brief A set of values to define
semantically sizes and durations.</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00082" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00082"></span><span class="lineno">
<a href="classKirigami_1_1Platform_1_1Units.html" class="line">82</a></span>class
KIRIGAMIPLATFORM_EXPORT Units : public QObject

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>{

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span> Q_OBJECT

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span> QML_ELEMENT

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> QML_SINGLETON

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
<span class="keyword">friend</span> <span class="keyword">class
</span>IconSizes;

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> \* \qmlproperty int
Units::gridUnit</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> \* The fundamental unit of space that
should be used for sizes, expressed in pixels.</span>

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
Kirigami::Platform::Units::gridUnit</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"> \* The fundamental unit of space that
should be used for sizes, expressed in pixels.</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1Units.html#a5895d10b4e4ef1cc4a01c2d22a0c0bc7"
class="line">100</a></span>
Q_PROPERTY(<span class="keywordtype">int</span> <a
href="classKirigami_1_1Platform_1_1Units.html#a5895d10b4e4ef1cc4a01c2d22a0c0bc7"
class="code hl_property">gridUnit</a> READ <a
href="classKirigami_1_1Platform_1_1Units.html#a5895d10b4e4ef1cc4a01c2d22a0c0bc7"
class="code hl_property">gridUnit</a> NOTIFY gridUnitChanged FINAL)

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"> \* \qmlproperty int
Units::iconSizes.sizeForLabels</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"> \* \qmlproperty int
Units::iconSizes.small</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="comment"> \* \qmlproperty int
Units::iconSizes.smallMedium</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"> \* \qmlproperty int
Units::iconSizes.medium</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"> \* \qmlproperty int
Units::iconSizes.large</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> \* \qmlproperty int
Units::iconSizes.huge</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"> \* \qmlproperty int
Units::iconSizes.enormous</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"> \* The units.iconSizes group provides
access to platform-dependent icon sizing.</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"> \* The icon sizes provided are
normalized for different DPI, so icons</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"> \* will scale depending on the
DPI.</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"> \* \list</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"> \* \li sizeForLabels (the largest icon
size that fits within fontMetrics.height)</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"> \* \li small</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"> \* \li smallMedium</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"> \* \li medium</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment"> \* \li large</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span><span class="comment"> \* \li huge</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="comment"> \* \li enormous</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="comment"> \* \endlist</span>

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
Kirigami::Platform::Units::iconSizes</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1Units.html#a7e729a19d3cdd6107828dcfc14950706"
class="line">129</a></span> Q_PROPERTY(Kirigami::Platform::IconSizes
\*<a
href="classKirigami_1_1Platform_1_1Units.html#a7e729a19d3cdd6107828dcfc14950706"
class="code hl_property">iconSizes</a> READ <a
href="classKirigami_1_1Platform_1_1Units.html#a7e729a19d3cdd6107828dcfc14950706"
class="code hl_property">iconSizes</a> CONSTANT FINAL)

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="comment"> \* \qmlproperty int
Units::smallSpacing</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
134</span><span class="comment"> \* This property holds the amount of
spacing that should be used between smaller UI elements,</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
135</span><span class="comment"> \* such as a small icon and a label in
a button.</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
136</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="comment"> \* \property
Kirigami::Platform::Units::smallSpacing</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
139</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
140</span><span class="comment"> \* This property holds the amount of
spacing that should be used between smaller UI elements,</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
141</span><span class="comment"> \* such as a small icon and a label in
a button.</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
142</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1Units.html#ab05463c4e6cedd3b811aef8ff0b2cae9"
class="line">143</a></span>
Q_PROPERTY(<span class="keywordtype">int</span> <a
href="classKirigami_1_1Platform_1_1Units.html#ab05463c4e6cedd3b811aef8ff0b2cae9"
class="code hl_property">smallSpacing</a> READ <a
href="classKirigami_1_1Platform_1_1Units.html#ab05463c4e6cedd3b811aef8ff0b2cae9"
class="code hl_property">smallSpacing</a> NOTIFY smallSpacingChanged
FINAL)

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
144</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="comment"> \* \qmlproperty int
Units::mediumSpacing</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
148</span><span class="comment"> \* This property holds the amount of
spacing that should be used between medium UI elements,</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
149</span><span class="comment"> \* such as buttons and text fields in a
toolbar.</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
150</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno">
151</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno">
152</span><span class="comment"> \* \property
Kirigami::Platform::Units::mediumSpacing</span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno">
153</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno">
154</span><span class="comment"> \* This property holds the amount of
spacing that should be used between medium UI elements,</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno">
155</span><span class="comment"> \* such as buttons and text fields in a
toolbar.</span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno">
156</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1Units.html#a877887171e6877153f80e25039d24f91"
class="line">157</a></span>
Q_PROPERTY(<span class="keywordtype">int</span> <a
href="classKirigami_1_1Platform_1_1Units.html#a877887171e6877153f80e25039d24f91"
class="code hl_property">mediumSpacing</a> READ <a
href="classKirigami_1_1Platform_1_1Units.html#a877887171e6877153f80e25039d24f91"
class="code hl_property">mediumSpacing</a> NOTIFY mediumSpacingChanged
FINAL)

</div>

<div class="line">

<span id="l00158"></span><span class="lineno">
158</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno">
159</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno">
160</span><span class="comment"> \* \qmlproperty int
Units::largeSpacing</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno">
161</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno">
162</span><span class="comment"> \* This property holds the amount of
spacing that should be used between bigger UI elements,</span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno">
163</span><span class="comment"> \* such as a large icon and a heading
in a card.</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno">
164</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno">
165</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00166"></span><span class="lineno">
166</span><span class="comment"> \* \property
Kirigami::Platform::Units::largeSpacing</span>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno">
167</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno">
168</span><span class="comment"> \* This property holds the amount of
spacing that should be used between bigger UI elements,</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno">
169</span><span class="comment"> \* such as a large icon and a heading
in a card.</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno">
170</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1Units.html#af5bdaf37b2d980fb443a68f82a9a48bc"
class="line">171</a></span>
Q_PROPERTY(<span class="keywordtype">int</span> <a
href="classKirigami_1_1Platform_1_1Units.html#af5bdaf37b2d980fb443a68f82a9a48bc"
class="code hl_property">largeSpacing</a> READ <a
href="classKirigami_1_1Platform_1_1Units.html#af5bdaf37b2d980fb443a68f82a9a48bc"
class="code hl_property">largeSpacing</a> NOTIFY largeSpacingChanged
FINAL)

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
174</span><span class="comment"> \* \qmlproperty int
Units::veryLongDuration</span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno">
175</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno">
176</span><span class="comment"> \* units.veryLongDuration should be
used for specialty animations that benefit</span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno">
177</span><span class="comment"> \* from being even longer than
longDuration.</span>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno">
178</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00179"></span><span class="lineno">
179</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno">
180</span><span class="comment"> \* \property
Kirigami::Platform::Units::veryLongDuration</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno">
181</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno">
182</span><span class="comment"> \* units.veryLongDuration should be
used for specialty animations that benefit</span>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno">
183</span><span class="comment"> \* from being even longer than
longDuration.</span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno">
184</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1Units.html#ad85d2430f4ed26da266ad354e641a739"
class="line">185</a></span>
Q_PROPERTY(<span class="keywordtype">int</span> <a
href="classKirigami_1_1Platform_1_1Units.html#ad85d2430f4ed26da266ad354e641a739"
class="code hl_property">veryLongDuration</a> READ <a
href="classKirigami_1_1Platform_1_1Units.html#ad85d2430f4ed26da266ad354e641a739"
class="code hl_property">veryLongDuration</a> NOTIFY
veryLongDurationChanged FINAL)

</div>

<div class="line">

<span id="l00186"></span><span class="lineno">
186</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno">
187</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00188"></span><span class="lineno">
188</span><span class="comment"> \* \qmlproperty int
Units::longDuration</span>

</div>

<div class="line">

<span id="l00189"></span><span class="lineno">
189</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno">
190</span><span class="comment"> \* units.longDuration should be used
for longer, screen-covering animations, for opening and</span>

</div>

<div class="line">

<span id="l00191"></span><span class="lineno">
191</span><span class="comment"> \* closing of dialogs and other "not
too small" animations</span>

</div>

<div class="line">

<span id="l00192"></span><span class="lineno">
192</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno">
193</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00194"></span><span class="lineno">
194</span><span class="comment"> \* \property
Kirigami::Platform::Units::longDuration</span>

</div>

<div class="line">

<span id="l00195"></span><span class="lineno">
195</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00196"></span><span class="lineno">
196</span><span class="comment"> \* units.longDuration should be used
for longer, screen-covering animations, for opening and</span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno">
197</span><span class="comment"> \* closing of dialogs and other "not
too small" animations</span>

</div>

<div class="line">

<span id="l00198"></span><span class="lineno">
198</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1Units.html#a35cef4114fd40bcc8a425dab44f5fedb"
class="line">199</a></span>
Q_PROPERTY(<span class="keywordtype">int</span> <a
href="classKirigami_1_1Platform_1_1Units.html#a35cef4114fd40bcc8a425dab44f5fedb"
class="code hl_property">longDuration</a> READ <a
href="classKirigami_1_1Platform_1_1Units.html#a35cef4114fd40bcc8a425dab44f5fedb"
class="code hl_property">longDuration</a> NOTIFY longDurationChanged
FINAL)

</div>

<div class="line">

<span id="l00200"></span><span class="lineno">
200</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00201"></span><span class="lineno">
201</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00202"></span><span class="lineno">
202</span><span class="comment"> \* \qmlproperty int
Units::shortDuration</span>

</div>

<div class="line">

<span id="l00203"></span><span class="lineno">
203</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00204"></span><span class="lineno">
204</span><span class="comment"> \* units.shortDuration should be used
for short animations, such as accentuating a UI event,</span>

</div>

<div class="line">

<span id="l00205"></span><span class="lineno">
205</span><span class="comment"> \* hover events, etc..</span>

</div>

<div class="line">

<span id="l00206"></span><span class="lineno">
206</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00207"></span><span class="lineno">
207</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00208"></span><span class="lineno">
208</span><span class="comment"> \* \property
Kirigami::Platform::Units::shortDuration</span>

</div>

<div class="line">

<span id="l00209"></span><span class="lineno">
209</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00210"></span><span class="lineno">
210</span><span class="comment"> \* units.shortDuration should be used
for short animations, such as accentuating a UI event,</span>

</div>

<div class="line">

<span id="l00211"></span><span class="lineno">
211</span><span class="comment"> \* hover events, etc..</span>

</div>

<div class="line">

<span id="l00212"></span><span class="lineno">
212</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1Units.html#a17b3319da8efd318447e8aacd78e68f2"
class="line">213</a></span>
Q_PROPERTY(<span class="keywordtype">int</span> <a
href="classKirigami_1_1Platform_1_1Units.html#a17b3319da8efd318447e8aacd78e68f2"
class="code hl_property">shortDuration</a> READ <a
href="classKirigami_1_1Platform_1_1Units.html#a17b3319da8efd318447e8aacd78e68f2"
class="code hl_property">shortDuration</a> NOTIFY shortDurationChanged
FINAL)

</div>

<div class="line">

<span id="l00214"></span><span class="lineno">
214</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00215"></span><span class="lineno">
215</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00216"></span><span class="lineno">
216</span><span class="comment"> \* \qmlproperty int
Units::veryShortDuration</span>

</div>

<div class="line">

<span id="l00217"></span><span class="lineno">
217</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00218"></span><span class="lineno">
218</span><span class="comment"> \* units.veryShortDuration should be
used for elements that should have a hint of smoothness,</span>

</div>

<div class="line">

<span id="l00219"></span><span class="lineno">
219</span><span class="comment"> \* but otherwise animate near
instantly.</span>

</div>

<div class="line">

<span id="l00220"></span><span class="lineno">
220</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00221"></span><span class="lineno">
221</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00222"></span><span class="lineno">
222</span><span class="comment"> \* \property
Kirigami::Platform::Units::veryShortDuration</span>

</div>

<div class="line">

<span id="l00223"></span><span class="lineno">
223</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00224"></span><span class="lineno">
224</span><span class="comment"> \* units.veryShortDuration should be
used for elements that should have a hint of smoothness,</span>

</div>

<div class="line">

<span id="l00225"></span><span class="lineno">
225</span><span class="comment"> \* but otherwise animate near
instantly.</span>

</div>

<div class="line">

<span id="l00226"></span><span class="lineno">
226</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1Units.html#a0a94972b6ce35680c8ab546bb60ab763"
class="line">227</a></span>
Q_PROPERTY(<span class="keywordtype">int</span> <a
href="classKirigami_1_1Platform_1_1Units.html#a0a94972b6ce35680c8ab546bb60ab763"
class="code hl_property">veryShortDuration</a> READ <a
href="classKirigami_1_1Platform_1_1Units.html#a0a94972b6ce35680c8ab546bb60ab763"
class="code hl_property">veryShortDuration</a> NOTIFY
veryShortDurationChanged FINAL)

</div>

<div class="line">

<span id="l00228"></span><span class="lineno">
228</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00229"></span><span class="lineno">
229</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00230"></span><span class="lineno">
230</span><span class="comment"> \* \qmlproperty int
Units::humanMoment</span>

</div>

<div class="line">

<span id="l00231"></span><span class="lineno">
231</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00232"></span><span class="lineno">
232</span><span class="comment"> \* Time in milliseconds equivalent to
the theoretical human moment, which can be used</span>

</div>

<div class="line">

<span id="l00233"></span><span class="lineno">
233</span><span class="comment"> \* to determine whether how long to
wait until the user should be informed of something,</span>

</div>

<div class="line">

<span id="l00234"></span><span class="lineno">
234</span><span class="comment"> \* or can be used as the limit for how
long something should wait before being</span>

</div>

<div class="line">

<span id="l00235"></span><span class="lineno">
235</span><span class="comment"> \* automatically initiated.</span>

</div>

<div class="line">

<span id="l00236"></span><span class="lineno">
236</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00237"></span><span class="lineno">
237</span><span class="comment"> \* Some examples:</span>

</div>

<div class="line">

<span id="l00238"></span><span class="lineno">
238</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00239"></span><span class="lineno">
239</span><span class="comment"> \* \list</span>

</div>

<div class="line">

<span id="l00240"></span><span class="lineno">
240</span><span class="comment"> \* \li When the user types text in a
search field, wait no longer than this duration after</span>

</div>

<div class="line">

<span id="l00241"></span><span class="lineno">
241</span><span class="comment"> \* the user completes typing before
starting the search.</span>

</div>

<div class="line">

<span id="l00242"></span><span class="lineno">
242</span><span class="comment"> \* \li When loading data which would
commonly arrive rapidly enough to not require interaction,</span>

</div>

<div class="line">

<span id="l00243"></span><span class="lineno">
243</span><span class="comment"> \* wait this long before showing a
spinner.</span>

</div>

<div class="line">

<span id="l00244"></span><span class="lineno">
244</span><span class="comment"> \* \endlist</span>

</div>

<div class="line">

<span id="l00245"></span><span class="lineno">
245</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00246"></span><span class="lineno">
246</span><span class="comment"> \* This might seem an arbitrary number,
but given the psychological effect that three</span>

</div>

<div class="line">

<span id="l00247"></span><span class="lineno">
247</span><span class="comment"> \* seconds seems to be what humans
consider a moment (and in the case of waiting for</span>

</div>

<div class="line">

<span id="l00248"></span><span class="lineno">
248</span><span class="comment"> \* something to happen, a moment is
that time when you think "this is taking a bit long,</span>

</div>

<div class="line">

<span id="l00249"></span><span class="lineno">
249</span><span class="comment"> \* isn't it?"), the idea is to postpone
for just before such a conceptual moment. The reason</span>

</div>

<div class="line">

<span id="l00250"></span><span class="lineno">
250</span><span class="comment"> \* for the two seconds, rather than
three, is to function as a middle ground: Not long enough</span>

</div>

<div class="line">

<span id="l00251"></span><span class="lineno">
251</span><span class="comment"> \* that the user would think that
something has taken too long, for also not so fast as to</span>

</div>

<div class="line">

<span id="l00252"></span><span class="lineno">
252</span><span class="comment"> \* happen too soon.</span>

</div>

<div class="line">

<span id="l00253"></span><span class="lineno">
253</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00254"></span><span class="lineno">
254</span><span class="comment"> \* See \l
{https://www.psychologytoday.com/blog/all-about-addiction/201101/tick-tock-tick-hugs-and-life-in-3-second-intervals}</span>

</div>

<div class="line">

<span id="l00255"></span><span class="lineno">
255</span><span class="comment"> \* {Tick, tock, tick - Hugs and life in
3 second intervals (Psychology Today)}</span>

</div>

<div class="line">

<span id="l00256"></span><span class="lineno">
256</span><span class="comment"> \* (the actual paper is hidden behind
an academic paywall and consequently not readily</span>

</div>

<div class="line">

<span id="l00257"></span><span class="lineno">
257</span><span class="comment"> \* available to us, so the source will
have to be the blog entry above).</span>

</div>

<div class="line">

<span id="l00258"></span><span class="lineno">
258</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00259"></span><span class="lineno">
259</span><span class="comment"> \* \note This should \_\_not\_\_ be
used as an animation duration, as it is deliberately not scaled
according</span>

</div>

<div class="line">

<span id="l00260"></span><span class="lineno">
260</span><span class="comment"> \* to the animation settings. This is
specifically for determining when something has taken too long
and</span>

</div>

<div class="line">

<span id="l00261"></span><span class="lineno">
261</span><span class="comment"> \* the user should expect some kind of
feedback. See veryShortDuration, shortDuration, longDuration, and</span>

</div>

<div class="line">

<span id="l00262"></span><span class="lineno">
262</span><span class="comment"> \* veryLongDuration for animation
duration choices.</span>

</div>

<div class="line">

<span id="l00263"></span><span class="lineno">
263</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00264"></span><span class="lineno">
264</span><span class="comment"> \* \since 5.81</span>

</div>

<div class="line">

<span id="l00265"></span><span class="lineno">
265</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00266"></span><span class="lineno">
266</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00267"></span><span class="lineno">
267</span><span class="comment"> \* \property
Kirigami::Platform::Units::humanMoment</span>

</div>

<div class="line">

<span id="l00268"></span><span class="lineno">
268</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00269"></span><span class="lineno">
269</span><span class="comment"> \* Time in milliseconds equivalent to
the theoretical human moment, which can be used</span>

</div>

<div class="line">

<span id="l00270"></span><span class="lineno">
270</span><span class="comment"> \* to determine whether how long to
wait until the user should be informed of something,</span>

</div>

<div class="line">

<span id="l00271"></span><span class="lineno">
271</span><span class="comment"> \* or can be used as the limit for how
long something should wait before being</span>

</div>

<div class="line">

<span id="l00272"></span><span class="lineno">
272</span><span class="comment"> \* automatically initiated.</span>

</div>

<div class="line">

<span id="l00273"></span><span class="lineno">
273</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00274"></span><span class="lineno">
274</span><span class="comment"> \* Some examples:</span>

</div>

<div class="line">

<span id="l00275"></span><span class="lineno">
275</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00276"></span><span class="lineno">
276</span><span class="comment"> \* \list</span>

</div>

<div class="line">

<span id="l00277"></span><span class="lineno">
277</span><span class="comment"> \* \li When the user types text in a
search field, wait no longer than this duration after</span>

</div>

<div class="line">

<span id="l00278"></span><span class="lineno">
278</span><span class="comment"> \* the user completes typing before
starting the search.</span>

</div>

<div class="line">

<span id="l00279"></span><span class="lineno">
279</span><span class="comment"> \* \li When loading data which would
commonly arrive rapidly enough to not require interaction,</span>

</div>

<div class="line">

<span id="l00280"></span><span class="lineno">
280</span><span class="comment"> \* wait this long before showing a
spinner.</span>

</div>

<div class="line">

<span id="l00281"></span><span class="lineno">
281</span><span class="comment"> \* \endlist</span>

</div>

<div class="line">

<span id="l00282"></span><span class="lineno">
282</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00283"></span><span class="lineno">
283</span><span class="comment"> \* This might seem an arbitrary number,
but given the psychological effect that three</span>

</div>

<div class="line">

<span id="l00284"></span><span class="lineno">
284</span><span class="comment"> \* seconds seems to be what humans
consider a moment (and in the case of waiting for</span>

</div>

<div class="line">

<span id="l00285"></span><span class="lineno">
285</span><span class="comment"> \* something to happen, a moment is
that time when you think "this is taking a bit long,</span>

</div>

<div class="line">

<span id="l00286"></span><span class="lineno">
286</span><span class="comment"> \* isn't it?"), the idea is to postpone
for just before such a conceptual moment. The reason</span>

</div>

<div class="line">

<span id="l00287"></span><span class="lineno">
287</span><span class="comment"> \* for the two seconds, rather than
three, is to function as a middle ground: Not long enough</span>

</div>

<div class="line">

<span id="l00288"></span><span class="lineno">
288</span><span class="comment"> \* that the user would think that
something has taken too long, for also not so fast as to</span>

</div>

<div class="line">

<span id="l00289"></span><span class="lineno">
289</span><span class="comment"> \* happen too soon.</span>

</div>

<div class="line">

<span id="l00290"></span><span class="lineno">
290</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00291"></span><span class="lineno">
291</span><span class="comment"> \* See \l
{https://www.psychologytoday.com/blog/all-about-addiction/201101/tick-tock-tick-hugs-and-life-in-3-second-intervals}</span>

</div>

<div class="line">

<span id="l00292"></span><span class="lineno">
292</span><span class="comment"> \* {Tick, tock, tick - Hugs and life in
3 second intervals (Psychology Today)}</span>

</div>

<div class="line">

<span id="l00293"></span><span class="lineno">
293</span><span class="comment"> \* (the actual paper is hidden behind
an academic paywall and consequently not readily</span>

</div>

<div class="line">

<span id="l00294"></span><span class="lineno">
294</span><span class="comment"> \* available to us, so the source will
have to be the blog entry above).</span>

</div>

<div class="line">

<span id="l00295"></span><span class="lineno">
295</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00296"></span><span class="lineno">
296</span><span class="comment"> \* \note This should \_\_not\_\_ be
used as an animation duration, as it is deliberately not scaled
according</span>

</div>

<div class="line">

<span id="l00297"></span><span class="lineno">
297</span><span class="comment"> \* to the animation settings. This is
specifically for determining when something has taken too long
and</span>

</div>

<div class="line">

<span id="l00298"></span><span class="lineno">
298</span><span class="comment"> \* the user should expect some kind of
feedback. See veryShortDuration, shortDuration, longDuration, and</span>

</div>

<div class="line">

<span id="l00299"></span><span class="lineno">
299</span><span class="comment"> \* veryLongDuration for animation
duration choices.</span>

</div>

<div class="line">

<span id="l00300"></span><span class="lineno">
300</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00301"></span><span class="lineno">
301</span><span class="comment"> \* \since 5.81</span>

</div>

<div class="line">

<span id="l00302"></span><span class="lineno">
302</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1Units.html#ae48a0838726d63705eed135e174cd634"
class="line">303</a></span>
Q_PROPERTY(<span class="keywordtype">int</span> <a
href="classKirigami_1_1Platform_1_1Units.html#ae48a0838726d63705eed135e174cd634"
class="code hl_property">humanMoment</a> READ <a
href="classKirigami_1_1Platform_1_1Units.html#ae48a0838726d63705eed135e174cd634"
class="code hl_property">humanMoment</a> NOTIFY humanMomentChanged
FINAL)

</div>

<div class="line">

<span id="l00304"></span><span class="lineno">
304</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00305"></span><span class="lineno">
305</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00306"></span><span class="lineno">
306</span><span class="comment"> \* \qmlproperty int
Units::toolTipDelay</span>

</div>

<div class="line">

<span id="l00307"></span><span class="lineno">
307</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00308"></span><span class="lineno">
308</span><span class="comment"> \* time in ms by which the display of
tooltips will be delayed.</span>

</div>

<div class="line">

<span id="l00309"></span><span class="lineno">
309</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00310"></span><span class="lineno">
310</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00311"></span><span class="lineno">
311</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00312"></span><span class="lineno">
312</span><span class="comment"> \* \property
Kirigami::Platform::Units::toolTipDelay</span>

</div>

<div class="line">

<span id="l00313"></span><span class="lineno">
313</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00314"></span><span class="lineno">
314</span><span class="comment"> \* time in ms by which the display of
tooltips will be delayed.</span>

</div>

<div class="line">

<span id="l00315"></span><span class="lineno">
315</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00316"></span><span class="lineno">
316</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00317"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1Units.html#a2d24d0536293a06078af5f2afdaee5ac"
class="line">317</a></span>
Q_PROPERTY(<span class="keywordtype">int</span> <a
href="classKirigami_1_1Platform_1_1Units.html#a2d24d0536293a06078af5f2afdaee5ac"
class="code hl_property">toolTipDelay</a> READ <a
href="classKirigami_1_1Platform_1_1Units.html#a2d24d0536293a06078af5f2afdaee5ac"
class="code hl_property">toolTipDelay</a> NOTIFY toolTipDelayChanged
FINAL)

</div>

<div class="line">

<span id="l00318"></span><span class="lineno">
318</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00319"></span><span class="lineno">
319</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00320"></span><span class="lineno">
320</span><span class="comment"> \* \qmlproperty real
Units::cornerRadius</span>

</div>

<div class="line">

<span id="l00321"></span><span class="lineno">
321</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00322"></span><span class="lineno">
322</span><span class="comment"> \* Corner radius value shared by
buttons and other rectangle elements.</span>

</div>

<div class="line">

<span id="l00323"></span><span class="lineno">
323</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00324"></span><span class="lineno">
324</span><span class="comment"> \* \since 6.2</span>

</div>

<div class="line">

<span id="l00325"></span><span class="lineno">
325</span><span class="comment"> \*/</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00326"></span><span class="lineno">
326</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00327"></span><span class="lineno">
327</span><span class="comment"> \* \property
Kirigami::Platform::Units::cornerRadius</span>

</div>

<div class="line">

<span id="l00328"></span><span class="lineno">
328</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00329"></span><span class="lineno">
329</span><span class="comment"> \* Corner radius value shared by
buttons and other rectangle elements</span>

</div>

<div class="line">

<span id="l00330"></span><span class="lineno">
330</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00331"></span><span class="lineno">
331</span><span class="comment"> \* \since 6.2</span>

</div>

<div class="line">

<span id="l00332"></span><span class="lineno">
332</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00333"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1Units.html#a4eee137888c0086238da5ffc629438fa"
class="line">333</a></span> Q_PROPERTY(qreal <a
href="classKirigami_1_1Platform_1_1Units.html#a4eee137888c0086238da5ffc629438fa"
class="code hl_property">cornerRadius</a> READ <a
href="classKirigami_1_1Platform_1_1Units.html#a4eee137888c0086238da5ffc629438fa"
class="code hl_property">cornerRadius</a> NOTIFY cornerRadiusChanged
FINAL)

</div>

<div class="line">

<span id="l00334"></span><span class="lineno"> 334</span>

</div>

<div class="line">

<span id="l00335"></span><span class="lineno"> 335</span>public:

</div>

<div class="line">

<span id="l00336"></span><span class="lineno"> 336</span> ~Units()
override;

</div>

<div class="line">

<span id="l00337"></span><span class="lineno"> 337</span>

</div>

<div class="line">

<span id="l00338"></span><span class="lineno"> 338</span>
<span class="comment">// TODO qdoc document setters for platform
integration plugins?</span>

</div>

<div class="line">

<span id="l00339"></span><span class="lineno"> 339</span>

</div>

<div class="line">

<span id="l00340"></span><span class="lineno"> 340</span>
<span class="keywordtype">int</span> <a
href="classKirigami_1_1Platform_1_1Units.html#a5895d10b4e4ef1cc4a01c2d22a0c0bc7"
class="code hl_property">gridUnit</a>() const;

</div>

<div class="line">

<span id="l00341"></span><span class="lineno"> 341</span>
<span class="keywordtype">void</span>
setGridUnit(<span class="keywordtype">int</span> size);

</div>

<div class="line">

<span id="l00342"></span><span class="lineno"> 342</span>

</div>

<div class="line">

<span id="l00343"></span><span class="lineno"> 343</span>
<span class="keywordtype">int</span> <a
href="classKirigami_1_1Platform_1_1Units.html#ab05463c4e6cedd3b811aef8ff0b2cae9"
class="code hl_property">smallSpacing</a>() const;

</div>

<div class="line">

<span id="l00344"></span><span class="lineno"> 344</span>
<span class="keywordtype">void</span>
setSmallSpacing(<span class="keywordtype">int</span> size);

</div>

<div class="line">

<span id="l00345"></span><span class="lineno"> 345</span>

</div>

<div class="line">

<span id="l00346"></span><span class="lineno"> 346</span>
<span class="keywordtype">int</span> <a
href="classKirigami_1_1Platform_1_1Units.html#a877887171e6877153f80e25039d24f91"
class="code hl_property">mediumSpacing</a>() const;

</div>

<div class="line">

<span id="l00347"></span><span class="lineno"> 347</span>
<span class="keywordtype">void</span>
setMediumSpacing(<span class="keywordtype">int</span> size);

</div>

<div class="line">

<span id="l00348"></span><span class="lineno"> 348</span>

</div>

<div class="line">

<span id="l00349"></span><span class="lineno"> 349</span>
<span class="keywordtype">int</span> <a
href="classKirigami_1_1Platform_1_1Units.html#af5bdaf37b2d980fb443a68f82a9a48bc"
class="code hl_property">largeSpacing</a>() const;

</div>

<div class="line">

<span id="l00350"></span><span class="lineno"> 350</span>
<span class="keywordtype">void</span>
setLargeSpacing(<span class="keywordtype">int</span> size);

</div>

<div class="line">

<span id="l00351"></span><span class="lineno"> 351</span>

</div>

<div class="line">

<span id="l00352"></span><span class="lineno"> 352</span>
<span class="keywordtype">int</span> <a
href="classKirigami_1_1Platform_1_1Units.html#ad85d2430f4ed26da266ad354e641a739"
class="code hl_property">veryLongDuration</a>() const;

</div>

<div class="line">

<span id="l00353"></span><span class="lineno"> 353</span>
<span class="keywordtype">void</span>
setVeryLongDuration(<span class="keywordtype">int</span> duration);

</div>

<div class="line">

<span id="l00354"></span><span class="lineno"> 354</span>

</div>

<div class="line">

<span id="l00355"></span><span class="lineno"> 355</span>
<span class="keywordtype">int</span> <a
href="classKirigami_1_1Platform_1_1Units.html#a35cef4114fd40bcc8a425dab44f5fedb"
class="code hl_property">longDuration</a>() const;

</div>

<div class="line">

<span id="l00356"></span><span class="lineno"> 356</span>
<span class="keywordtype">void</span>
setLongDuration(<span class="keywordtype">int</span> duration);

</div>

<div class="line">

<span id="l00357"></span><span class="lineno"> 357</span>

</div>

<div class="line">

<span id="l00358"></span><span class="lineno"> 358</span>
<span class="keywordtype">int</span> <a
href="classKirigami_1_1Platform_1_1Units.html#a17b3319da8efd318447e8aacd78e68f2"
class="code hl_property">shortDuration</a>() const;

</div>

<div class="line">

<span id="l00359"></span><span class="lineno"> 359</span>
<span class="keywordtype">void</span>
setShortDuration(<span class="keywordtype">int</span> duration);

</div>

<div class="line">

<span id="l00360"></span><span class="lineno"> 360</span>

</div>

<div class="line">

<span id="l00361"></span><span class="lineno"> 361</span>
<span class="keywordtype">int</span> <a
href="classKirigami_1_1Platform_1_1Units.html#a0a94972b6ce35680c8ab546bb60ab763"
class="code hl_property">veryShortDuration</a>() const;

</div>

<div class="line">

<span id="l00362"></span><span class="lineno"> 362</span>
<span class="keywordtype">void</span>
setVeryShortDuration(<span class="keywordtype">int</span> duration);

</div>

<div class="line">

<span id="l00363"></span><span class="lineno"> 363</span>

</div>

<div class="line">

<span id="l00364"></span><span class="lineno"> 364</span>
<span class="keywordtype">int</span> <a
href="classKirigami_1_1Platform_1_1Units.html#ae48a0838726d63705eed135e174cd634"
class="code hl_property">humanMoment</a>() const;

</div>

<div class="line">

<span id="l00365"></span><span class="lineno"> 365</span>
<span class="keywordtype">void</span>
setHumanMoment(<span class="keywordtype">int</span> duration);

</div>

<div class="line">

<span id="l00366"></span><span class="lineno"> 366</span>

</div>

<div class="line">

<span id="l00367"></span><span class="lineno"> 367</span>
<span class="keywordtype">int</span> <a
href="classKirigami_1_1Platform_1_1Units.html#a2d24d0536293a06078af5f2afdaee5ac"
class="code hl_property">toolTipDelay</a>() const;

</div>

<div class="line">

<span id="l00368"></span><span class="lineno"> 368</span>
<span class="keywordtype">void</span>
setToolTipDelay(<span class="keywordtype">int</span> delay);

</div>

<div class="line">

<span id="l00369"></span><span class="lineno"> 369</span>

</div>

<div class="line">

<span id="l00370"></span><span class="lineno"> 370</span> qreal <a
href="classKirigami_1_1Platform_1_1Units.html#a4eee137888c0086238da5ffc629438fa"
class="code hl_property">cornerRadius</a>() const;

</div>

<div class="line">

<span id="l00371"></span><span class="lineno"> 371</span>
<span class="keywordtype">void</span> setcornerRadius(qreal <a
href="classKirigami_1_1Platform_1_1Units.html#a4eee137888c0086238da5ffc629438fa"
class="code hl_property">cornerRadius</a>);

</div>

<div class="line">

<span id="l00372"></span><span class="lineno"> 372</span>

</div>

<div class="line">

<span id="l00373"></span><span class="lineno"> 373</span> IconSizes \*<a
href="classKirigami_1_1Platform_1_1Units.html#a7e729a19d3cdd6107828dcfc14950706"
class="code hl_property">iconSizes</a>() const;

</div>

<div class="line">

<span id="l00374"></span><span class="lineno"> 374</span>

</div>

<div class="line">

<span id="l00375"></span><span class="lineno"> 375</span> static Units
\*create(QQmlEngine \*qmlEngine, QJSEngine \*jsEngine);

</div>

<div class="line">

<span id="l00376"></span><span class="lineno"> 376</span>

</div>

<div class="line">

<span id="l00377"></span><span class="lineno"> 377</span>Q_SIGNALS:

</div>

<div class="line">

<span id="l00378"></span><span class="lineno"> 378</span>
<span class="keywordtype">void</span> gridUnitChanged();

</div>

<div class="line">

<span id="l00379"></span><span class="lineno"> 379</span>
<span class="keywordtype">void</span> smallSpacingChanged();

</div>

<div class="line">

<span id="l00380"></span><span class="lineno"> 380</span>
<span class="keywordtype">void</span> mediumSpacingChanged();

</div>

<div class="line">

<span id="l00381"></span><span class="lineno"> 381</span>
<span class="keywordtype">void</span> largeSpacingChanged();

</div>

<div class="line">

<span id="l00382"></span><span class="lineno"> 382</span>
<span class="keywordtype">void</span> veryLongDurationChanged();

</div>

<div class="line">

<span id="l00383"></span><span class="lineno"> 383</span>
<span class="keywordtype">void</span> longDurationChanged();

</div>

<div class="line">

<span id="l00384"></span><span class="lineno"> 384</span>
<span class="keywordtype">void</span> shortDurationChanged();

</div>

<div class="line">

<span id="l00385"></span><span class="lineno"> 385</span>
<span class="keywordtype">void</span> veryShortDurationChanged();

</div>

<div class="line">

<span id="l00386"></span><span class="lineno"> 386</span>
<span class="keywordtype">void</span> humanMomentChanged();

</div>

<div class="line">

<span id="l00387"></span><span class="lineno"> 387</span>
<span class="keywordtype">void</span> toolTipDelayChanged();

</div>

<div class="line">

<span id="l00388"></span><span class="lineno"> 388</span>
<span class="keywordtype">void</span> wheelScrollLinesChanged();

</div>

<div class="line">

<span id="l00389"></span><span class="lineno"> 389</span>
<span class="keywordtype">void</span> cornerRadiusChanged();

</div>

<div class="line">

<span id="l00390"></span><span class="lineno"> 390</span>

</div>

<div class="line">

<span id="l00391"></span><span class="lineno"> 391</span>protected:

</div>

<div class="line">

<span id="l00392"></span><span class="lineno"> 392</span> explicit
Units(QObject \*parent = <span class="keywordtype">nullptr</span>);

</div>

<div class="line">

<span id="l00393"></span><span class="lineno"> 393</span>
<span class="keywordtype">bool</span> eventFilter(QObject \*watched,
QEvent \*event) override;

</div>

<div class="line">

<span id="l00394"></span><span class="lineno"> 394</span>

</div>

<div class="line">

<span id="l00395"></span><span class="lineno"> 395</span>private:

</div>

<div class="line">

<span id="l00396"></span><span class="lineno"> 396</span>
std::unique_ptr\<UnitsPrivate\> d;

</div>

<div class="line">

<span id="l00397"></span><span class="lineno"> 397</span>};

</div>

</div>

<div class="line">

<span id="l00398"></span><span class="lineno"> 398</span>

</div>

<div class="line">

<span id="l00399"></span><span class="lineno"> 399</span>}

</div>

<div class="line">

<span id="l00400"></span><span class="lineno"> 400</span>}

</div>

<div class="line">

<span id="l00401"></span><span class="lineno"> 401</span>

</div>

<div class="line">

<span id="l00402"></span><span class="lineno">
402</span><span class="preprocessor">\#endif</span>

</div>

<div id="aclassKirigami_1_1Platform_1_1Units_html" class="ttc">

<div class="ttname">

[Kirigami::Platform::Units](classKirigami_1_1Platform_1_1Units.html)

</div>

<div class="ttdoc">

A set of values to define semantically sizes and durations.

</div>

<div class="ttdef">

**Definition** [units.h:83](#l00082)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1Units_html_a0a94972b6ce35680c8ab546bb60ab763"
class="ttc">

<div class="ttname">

[Kirigami::Platform::Units::veryShortDuration](classKirigami_1_1Platform_1_1Units.html#a0a94972b6ce35680c8ab546bb60ab763)

</div>

<div class="ttdeci">

int veryShortDuration

</div>

<div class="ttdef">

**Definition** [units.h:227](#l00227)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1Units_html_a17b3319da8efd318447e8aacd78e68f2"
class="ttc">

<div class="ttname">

[Kirigami::Platform::Units::shortDuration](classKirigami_1_1Platform_1_1Units.html#a17b3319da8efd318447e8aacd78e68f2)

</div>

<div class="ttdeci">

int shortDuration

</div>

<div class="ttdef">

**Definition** [units.h:213](#l00213)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1Units_html_a2d24d0536293a06078af5f2afdaee5ac"
class="ttc">

<div class="ttname">

[Kirigami::Platform::Units::toolTipDelay](classKirigami_1_1Platform_1_1Units.html#a2d24d0536293a06078af5f2afdaee5ac)

</div>

<div class="ttdeci">

int toolTipDelay

</div>

<div class="ttdef">

**Definition** [units.h:317](#l00317)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1Units_html_a35cef4114fd40bcc8a425dab44f5fedb"
class="ttc">

<div class="ttname">

[Kirigami::Platform::Units::longDuration](classKirigami_1_1Platform_1_1Units.html#a35cef4114fd40bcc8a425dab44f5fedb)

</div>

<div class="ttdeci">

int longDuration

</div>

<div class="ttdef">

**Definition** [units.h:199](#l00199)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1Units_html_a4eee137888c0086238da5ffc629438fa"
class="ttc">

<div class="ttname">

[Kirigami::Platform::Units::cornerRadius](classKirigami_1_1Platform_1_1Units.html#a4eee137888c0086238da5ffc629438fa)

</div>

<div class="ttdeci">

qreal cornerRadius

</div>

<div class="ttdef">

**Definition** [units.h:333](#l00333)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1Units_html_a5895d10b4e4ef1cc4a01c2d22a0c0bc7"
class="ttc">

<div class="ttname">

[Kirigami::Platform::Units::gridUnit](classKirigami_1_1Platform_1_1Units.html#a5895d10b4e4ef1cc4a01c2d22a0c0bc7)

</div>

<div class="ttdeci">

int gridUnit

</div>

<div class="ttdef">

**Definition** [units.h:100](#l00100)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1Units_html_a7e729a19d3cdd6107828dcfc14950706"
class="ttc">

<div class="ttname">

[Kirigami::Platform::Units::iconSizes](classKirigami_1_1Platform_1_1Units.html#a7e729a19d3cdd6107828dcfc14950706)

</div>

<div class="ttdeci">

Kirigami::Platform::IconSizes \* iconSizes

</div>

<div class="ttdef">

**Definition** [units.h:129](#l00129)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1Units_html_a877887171e6877153f80e25039d24f91"
class="ttc">

<div class="ttname">

[Kirigami::Platform::Units::mediumSpacing](classKirigami_1_1Platform_1_1Units.html#a877887171e6877153f80e25039d24f91)

</div>

<div class="ttdeci">

int mediumSpacing

</div>

<div class="ttdef">

**Definition** [units.h:157](#l00157)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1Units_html_ab05463c4e6cedd3b811aef8ff0b2cae9"
class="ttc">

<div class="ttname">

[Kirigami::Platform::Units::smallSpacing](classKirigami_1_1Platform_1_1Units.html#ab05463c4e6cedd3b811aef8ff0b2cae9)

</div>

<div class="ttdeci">

int smallSpacing

</div>

<div class="ttdef">

**Definition** [units.h:143](#l00143)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1Units_html_ad85d2430f4ed26da266ad354e641a739"
class="ttc">

<div class="ttname">

[Kirigami::Platform::Units::veryLongDuration](classKirigami_1_1Platform_1_1Units.html#ad85d2430f4ed26da266ad354e641a739)

</div>

<div class="ttdeci">

int veryLongDuration

</div>

<div class="ttdef">

**Definition** [units.h:185](#l00185)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1Units_html_ae48a0838726d63705eed135e174cd634"
class="ttc">

<div class="ttname">

[Kirigami::Platform::Units::humanMoment](classKirigami_1_1Platform_1_1Units.html#ae48a0838726d63705eed135e174cd634)

</div>

<div class="ttdeci">

int humanMoment

</div>

<div class="ttdef">

**Definition** [units.h:303](#l00303)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1Units_html_af5bdaf37b2d980fb443a68f82a9a48bc"
class="ttc">

<div class="ttname">

[Kirigami::Platform::Units::largeSpacing](classKirigami_1_1Platform_1_1Units.html#af5bdaf37b2d980fb443a68f82a9a48bc)

</div>

<div class="ttdeci">

int largeSpacing

</div>

<div class="ttdef">

**Definition** [units.h:171](#l00171)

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
