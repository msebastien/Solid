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

stylehints.cpp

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
7</span><span class="preprocessor">\#include "stylehints.h"</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include \<QCoreApplication\></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="keyword">namespace </span>Kirigami

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>{

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="keyword">namespace </span>Platform

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>{

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="keyword">class </span>KIRIGAMIPLATFORM_NO_EXPORT
<a href="classKirigami_1_1Platform_1_1StyleHints.html"
class="code hl_class">StyleHints</a>::Private

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>{

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>
<span class="keywordtype">bool</span> useAlternateBackgroundColor =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>
<span class="keywordtype">bool</span> showFramedBackground =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>
<span class="keywordtype">int</span> tickMarkStepSize = 0;

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span> QString
iconName;

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span> QUrl
iconSource;

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>
<span class="keyword">inline</span> <span class="keyword">static</span>
std::function\<StyleHints \*(QObject \*)\> s_makeStyleHintsFunction;

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>};

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span>StyleHints::StyleHints(QObject \*parent)

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> :
QObject(parent)

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> ,
d(std::make_unique\<Private\>())

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>{

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>}

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span>StyleHints::~StyleHints() noexcept

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>{

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>}

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="keywordtype">bool</span>
StyleHints::useAlternateBackgroundColor()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
<span class="keywordflow">return</span> d-\>useAlternateBackgroundColor;

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>}

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="keywordtype">void</span>
StyleHints::setUseAlternateBackgroundColor(<span class="keywordtype">bool</span>
newUseAlternateBackgroundColor)

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>{

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>
<span class="keywordflow">if</span> (newUseAlternateBackgroundColor ==
d-\>useAlternateBackgroundColor) {

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> }

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
d-\>useAlternateBackgroundColor = newUseAlternateBackgroundColor;

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
propertyChanged(ChangedProperty::UseAlternateBackgroundColor);

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span> Q_EMIT
useAlternateBackgroundColorChanged();

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>}

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="keywordtype">bool</span>
StyleHints::showFramedBackground()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
<span class="keywordflow">return</span> d-\>showFramedBackground;

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>}

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="keywordtype">void</span>
StyleHints::setShowFramedBackground(<span class="keywordtype">bool</span>
newShowFramedBackground)

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>{

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
<span class="keywordflow">if</span> (newShowFramedBackground ==
d-\>showFramedBackground) {

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span> }

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>
d-\>showFramedBackground = newShowFramedBackground;

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
propertyChanged(ChangedProperty::ShowFramedBackground);

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> Q_EMIT
showFramedBackgroundChanged();

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>}

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="keywordtype">int</span>
StyleHints::tickMarkStepSize()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>
<span class="keywordflow">return</span> d-\>tickMarkStepSize;

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>}

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="keywordtype">void</span>
StyleHints::setTickMarkStepSize(<span class="keywordtype">int</span>
newTickMarkStepSize)

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>{

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>
<span class="keywordflow">if</span> (newTickMarkStepSize ==
d-\>tickMarkStepSize) {

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> }

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>
d-\>tickMarkStepSize = newTickMarkStepSize;

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>
propertyChanged(ChangedProperty::TickMarkStepSize);

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span> Q_EMIT
tickMarkStepSizeChanged();

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>}

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>QString
StyleHints::iconName()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>
<span class="keywordflow">return</span> d-\>iconName;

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
StyleHints::setIconName(<span class="keyword">const</span> QString
&newIconName)

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>{

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>
<span class="keywordflow">if</span> (newIconName == d-\>iconName) {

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

<span id="l00098"></span><span class="lineno"> 98</span> d-\>iconName =
newIconName;

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>
propertyChanged(ChangedProperty::IconName);

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span> Q_EMIT
iconNameChanged();

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>}

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>QUrl
StyleHints::iconSource()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
<span class="keywordflow">return</span> d-\>iconSource;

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
StyleHints::setIconSource(<span class="keyword">const</span> QUrl
&newIconSource)

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>{

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>
<span class="keywordflow">if</span> (newIconSource == d-\>iconSource) {

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span> }

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span> d-\>iconSource
= newIconSource;

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span> Q_EMIT
iconSourceChanged();

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>}

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>StyleHints
\*StyleHints::qmlAttachedProperties(QObject
\*<span class="keywordtype">object</span>)

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>{

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>
<span class="keywordflow">if</span> (Private::s_makeStyleHintsFunction)
{

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>
<span class="keywordflow">return</span>
Private::s_makeStyleHintsFunction(<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span> }

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>
<span class="keywordflow">return</span> <span class="keyword">new</span>
StyleHints(<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>}

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>

</div>

<div id="foldopen00127" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00127"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1StyleHints.html#a249dfa24635653417e5be5d7af5032a6"
class="line">127</a></span><span class="keywordtype">void</span> <a
href="classKirigami_1_1Platform_1_1StyleHints.html#a249dfa24635653417e5be5d7af5032a6"
class="code hl_function">StyleHints::setMakeStyleHintsFunction</a>(<span class="keyword">const</span>
std::function\<StyleHints \*(QObject \*)\> &function)

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>{

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>
Private::s_makeStyleHintsFunction = function;

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>}

</div>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>

</div>

<div id="foldopen00132" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00132"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1StyleHints.html#a02b196e3df2451b943e97fa50462e054"
class="line">132</a></span><span class="keywordtype">void</span> <a
href="classKirigami_1_1Platform_1_1StyleHints.html#a02b196e3df2451b943e97fa50462e054"
class="code hl_function">StyleHints::propertyChanged</a>(\[\[maybe_unused\]\]
ChangedProperty change)

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>{

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>}

</div>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>}

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>}

</div>

<div id="aclassKirigami_1_1Platform_1_1StyleHints_html" class="ttc">

<div class="ttname">

[Kirigami::Platform::StyleHints](classKirigami_1_1Platform_1_1StyleHints.html)

</div>

<div class="ttdoc">

An attached type that contains hints for styles to use.

</div>

<div class="ttdef">

**Definition** [stylehints.h:47](stylehints_8h_source.html#l00046)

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

**Definition** [stylehints.cpp:132](#l00132)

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

**Definition** [stylehints.cpp:127](#l00127)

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
