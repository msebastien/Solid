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

stylehints.h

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2026 Arjen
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
7</span><span class="preprocessor">\#ifndef
KIRIGAMI_PLATFORM_STYLEHINTS_H</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#define
KIRIGAMI_PLATFORM_STYLEHINTS_H</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QEvent\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<QObject\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include \<QUrl\></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="preprocessor">\#include
\<qqmlregistration.h\></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="preprocessor">\#include
"kirigamiplatform_export.h"</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="keyword">namespace </span>Kirigami

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>{

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="keyword">namespace </span>Platform

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span>{<span class="comment"></span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \* \qmltype StyleHints</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> \* \inqmlmodule
org.kde.kirigami.platform</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> \* \nativetype
Kirigami::Platform::StyleHints</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> \* \brief An attached type that contains
hints for styles to use.</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> \* The properties of StyleHints can be
used by QtQuick styles to adjust how</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> \* certain things look. Generally these
properties are used to supplement the</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> \* QtQuick Controls APIs is some
way.</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> \* \class
Kirigami::Platform::StyleHints</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> \* \inheaderfile
Kirigami/Platform/StyleHints</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> \* \inmodule KirigamiPlatform</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> \* \brief A class providing an attached
property to set hints for styles to use.</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> \* This is mostly a class for QtQuick
API. However, if you need to trigger</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> \* specific behaviour in a custom style,
you can call setMakeStyleHintsFunction()</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> \* with a custom factory function to
create a custom subclass of this class. The</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> \* subclass can then respond to property
changes of instances of this class.</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00046" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00046"></span><span class="lineno">
<a href="classKirigami_1_1Platform_1_1StyleHints.html"
class="line">46</a></span><span class="keyword">class
</span>KIRIGAMIPLATFORM_EXPORT StyleHints :
<span class="keyword">public</span> QObject

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>{

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> Q_OBJECT

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> QML_ELEMENT

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
QML_ATTACHED(<a href="classKirigami_1_1Platform_1_1StyleHints.html"
class="code hl_class">Kirigami::Platform::StyleHints</a>)

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
QML_UNCREATABLE(<span class="stringliteral">"Attached Property"</span>)

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>
<span class="keyword">enum class</span> ChangedProperty {

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
UseAlternateBackgroundColor,

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>
ShowFramedBackground,

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
TickMarkStepSize,

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> IconName,

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> IconSource,

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> };

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
<span class="keyword">explicit</span> StyleHints(QObject \*parent =
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span> ~StyleHints()
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> \* \qmlproperty bool
StyleHints::useAlternateBackgroundColor</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> \* Should the background color use an
alternating colors style.</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1StyleHints.html#a888db39c779e7e835334538a0b4bbe39"
class="line">70</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1StyleHints.html#a888db39c779e7e835334538a0b4bbe39"
class="code hl_property">useAlternateBackgroundColor</a> READ <a
href="classKirigami_1_1Platform_1_1StyleHints.html#a888db39c779e7e835334538a0b4bbe39"
class="code hl_property">useAlternateBackgroundColor</a> WRITE
setUseAlternateBackgroundColor NOTIFY
useAlternateBackgroundColorChanged)

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>
<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1StyleHints.html#a888db39c779e7e835334538a0b4bbe39"
class="code hl_property">useAlternateBackgroundColor</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>
<span class="keywordtype">void</span>
setUseAlternateBackgroundColor(<span class="keywordtype">bool</span>
newUseAlternateBackgroundColor);

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> Q_SIGNAL
<span class="keywordtype">void</span>
useAlternateBackgroundColorChanged();

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> \* \qmlproperty bool
StyleHints::showFramedBackground</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"> \* Should the background use a framed
rather than a plain style.</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> \* Primarily intended for ScrollViews to
indicate that the ScrollView should</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> \* draw a frame.</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1StyleHints.html#ada61bd4b9a45b013353d0e1c39c7a5f8"
class="line">83</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1StyleHints.html#ada61bd4b9a45b013353d0e1c39c7a5f8"
class="code hl_property">showFramedBackground</a> READ <a
href="classKirigami_1_1Platform_1_1StyleHints.html#ada61bd4b9a45b013353d0e1c39c7a5f8"
class="code hl_property">showFramedBackground</a> WRITE
setShowFramedBackground NOTIFY showFramedBackgroundChanged)

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1StyleHints.html#ada61bd4b9a45b013353d0e1c39c7a5f8"
class="code hl_property">showFramedBackground</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>
<span class="keywordtype">void</span>
setShowFramedBackground(<span class="keywordtype">bool</span>
newShowFramedBackground);

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> Q_SIGNAL
<span class="keywordtype">void</span> showFramedBackgroundChanged();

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
89</span><span class="comment"> \* \qmlproperty int
StyleHints::tickMarkStepSize</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> \* The step size to show tick marks
at.</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> \* A step size of 0 or less results in
no tick marks being shown.</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> \* This is mainly intended to be used by
sliders.</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1StyleHints.html#a776fd49e2121597c204d2d4c1ec5c9a2"
class="line">96</a></span>
Q_PROPERTY(<span class="keywordtype">int</span> <a
href="classKirigami_1_1Platform_1_1StyleHints.html#a776fd49e2121597c204d2d4c1ec5c9a2"
class="code hl_property">tickMarkStepSize</a> READ <a
href="classKirigami_1_1Platform_1_1StyleHints.html#a776fd49e2121597c204d2d4c1ec5c9a2"
class="code hl_property">tickMarkStepSize</a> WRITE setTickMarkStepSize
NOTIFY tickMarkStepSizeChanged)

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>
<span class="keywordtype">int</span> <a
href="classKirigami_1_1Platform_1_1StyleHints.html#a776fd49e2121597c204d2d4c1ec5c9a2"
class="code hl_property">tickMarkStepSize</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>
<span class="keywordtype">void</span>
setTickMarkStepSize(<span class="keywordtype">int</span>
newTickMarkStepSize);

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> Q_SIGNAL
<span class="keywordtype">void</span> tickMarkStepSizeChanged();

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> \* \qmlproperty string
StyleHints::iconName</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"> \* An icon theme name for an
icon.</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"> \* To be used for controls that lack
their own icon property, such as</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"> \* ComboBox.</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1StyleHints.html#af5f7ff64eb28a24830f3e2de3dedfa46"
class="line">109</a></span> Q_PROPERTY(QString <a
href="classKirigami_1_1Platform_1_1StyleHints.html#af5f7ff64eb28a24830f3e2de3dedfa46"
class="code hl_property">iconName</a> READ <a
href="classKirigami_1_1Platform_1_1StyleHints.html#af5f7ff64eb28a24830f3e2de3dedfa46"
class="code hl_property">iconName</a> WRITE setIconName NOTIFY
iconNameChanged)

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span> QString <a
href="classKirigami_1_1Platform_1_1StyleHints.html#af5f7ff64eb28a24830f3e2de3dedfa46"
class="code hl_property">iconName</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>
<span class="keywordtype">void</span>
setIconName(<span class="keyword">const</span> QString &newIconName);

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span> Q_SIGNAL
<span class="keywordtype">void</span> iconNameChanged();

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"> \* \qmlproperty url
StyleHints::iconSource</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"> \* An icon source URL for an
icon.</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"> \* To be used for controls that lack
their own icon property, such as</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"> \* ComboBox.</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1StyleHints.html#a1ff0e16013b7d271ce31898f68b9dca2"
class="line">122</a></span> Q_PROPERTY(QUrl <a
href="classKirigami_1_1Platform_1_1StyleHints.html#a1ff0e16013b7d271ce31898f68b9dca2"
class="code hl_property">iconSource</a> READ <a
href="classKirigami_1_1Platform_1_1StyleHints.html#a1ff0e16013b7d271ce31898f68b9dca2"
class="code hl_property">iconSource</a> WRITE setIconSource NOTIFY
iconSourceChanged)

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span> QUrl <a
href="classKirigami_1_1Platform_1_1StyleHints.html#a1ff0e16013b7d271ce31898f68b9dca2"
class="code hl_property">iconSource</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>
<span class="keywordtype">void</span>
setIconSource(<span class="keyword">const</span> QUrl &newIconSource);

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span> Q_SIGNAL
<span class="keywordtype">void</span> iconSourceChanged();

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>
<span class="keyword">static</span> StyleHints
\*qmlAttachedProperties(QObject
\*<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>
<span class="comment">// TODO KF7: This should really be part of
PlatformPluginFactory but we</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>
<span class="comment">// cannot add new virtuals to it due to binary
compatibility. Once we break</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>
<span class="comment">// binary compatibility, move this to
PlatformPluginFactory.</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"> \* Set a different function to be used
by qmlAttachedProperties() to create a StyleHints instance.</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
134</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
135</span><span class="comment"> \* This is provided to allow different
platform plugins to provide their own</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
136</span><span class="comment"> \* StyleHints subclass.</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>
<span class="keyword">static</span>
<span class="keywordtype">void</span> <a
href="classKirigami_1_1Platform_1_1StyleHints.html#a249dfa24635653417e5be5d7af5032a6"
class="code hl_function">setMakeStyleHintsFunction</a>(<span class="keyword">const</span>
std::function\<StyleHints \*(QObject \*)\> &function);

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
140</span><span class="keyword">protected</span>:<span class="comment"></span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
141</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
142</span><span class="comment"> \* Helper function to notify subclasses
of a property change.</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
143</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
144</span><span class="comment"> \* Reimplement this in a subclass to
handle a change to one of the</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="comment"> \* properties, without the overhead of
making separate signal connections</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="comment"> \* for each property.</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>
<span class="keyword">virtual</span>
<span class="keywordtype">void</span> <a
href="classKirigami_1_1Platform_1_1StyleHints.html#a02b196e3df2451b943e97fa50462e054"
class="code hl_function">propertyChanged</a>(ChangedProperty change);

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
150</span><span class="keyword">private</span>:

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>
<span class="keyword">class </span>Private;

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>
<span class="keyword">const</span> std::unique_ptr\<Private\> d;

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>};

</div>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>}

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>}

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno">
158</span><span class="preprocessor">\#endif
</span><span class="comment">// KIRIGAMI_PLATFORM_STYLEHINTS_H</span>

</div>

<div id="aclassKirigami_1_1Platform_1_1StyleHints_html" class="ttc">

<div class="ttname">

[Kirigami::Platform::StyleHints](classKirigami_1_1Platform_1_1StyleHints.html)

</div>

<div class="ttdoc">

An attached type that contains hints for styles to use.

</div>

<div class="ttdef">

**Definition** [stylehints.h:47](#l00046)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1StyleHints_html_a02b196e3df2451b943e97fa50462e054"
class="ttc">

<div class="ttname">

[Kirigami::Platform::StyleHints::propertyChanged](classKirigami_1_1Platform_1_1StyleHints.html#a02b196e3df2451b943e97fa50462e054)

</div>

<div class="ttdeci">

virtual void propertyChanged(ChangedProperty change)

</div>

<div class="ttdef">

**Definition** [stylehints.cpp:132](stylehints_8cpp_source.html#l00132)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1StyleHints_html_a1ff0e16013b7d271ce31898f68b9dca2"
class="ttc">

<div class="ttname">

[Kirigami::Platform::StyleHints::iconSource](classKirigami_1_1Platform_1_1StyleHints.html#a1ff0e16013b7d271ce31898f68b9dca2)

</div>

<div class="ttdeci">

QUrl iconSource

</div>

<div class="ttdef">

**Definition** [stylehints.h:122](#l00122)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1StyleHints_html_a249dfa24635653417e5be5d7af5032a6"
class="ttc">

<div class="ttname">

[Kirigami::Platform::StyleHints::setMakeStyleHintsFunction](classKirigami_1_1Platform_1_1StyleHints.html#a249dfa24635653417e5be5d7af5032a6)

</div>

<div class="ttdeci">

static void setMakeStyleHintsFunction(const std::function\< StyleHints
\*(QObject \*)\> &function)

</div>

<div class="ttdef">

**Definition** [stylehints.cpp:127](stylehints_8cpp_source.html#l00127)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1StyleHints_html_a776fd49e2121597c204d2d4c1ec5c9a2"
class="ttc">

<div class="ttname">

[Kirigami::Platform::StyleHints::tickMarkStepSize](classKirigami_1_1Platform_1_1StyleHints.html#a776fd49e2121597c204d2d4c1ec5c9a2)

</div>

<div class="ttdeci">

int tickMarkStepSize

</div>

<div class="ttdef">

**Definition** [stylehints.h:96](#l00096)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1StyleHints_html_a888db39c779e7e835334538a0b4bbe39"
class="ttc">

<div class="ttname">

[Kirigami::Platform::StyleHints::useAlternateBackgroundColor](classKirigami_1_1Platform_1_1StyleHints.html#a888db39c779e7e835334538a0b4bbe39)

</div>

<div class="ttdeci">

bool useAlternateBackgroundColor

</div>

<div class="ttdef">

**Definition** [stylehints.h:70](#l00070)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1StyleHints_html_ada61bd4b9a45b013353d0e1c39c7a5f8"
class="ttc">

<div class="ttname">

[Kirigami::Platform::StyleHints::showFramedBackground](classKirigami_1_1Platform_1_1StyleHints.html#ada61bd4b9a45b013353d0e1c39c7a5f8)

</div>

<div class="ttdeci">

bool showFramedBackground

</div>

<div class="ttdef">

**Definition** [stylehints.h:83](#l00083)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1StyleHints_html_af5f7ff64eb28a24830f3e2de3dedfa46"
class="ttc">

<div class="ttname">

[Kirigami::Platform::StyleHints::iconName](classKirigami_1_1Platform_1_1StyleHints.html#af5f7ff64eb28a24830f3e2de3dedfa46)

</div>

<div class="ttdeci">

QString iconName

</div>

<div class="ttdef">

**Definition** [stylehints.h:109](#l00109)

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
