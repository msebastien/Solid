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

alignedsizeattached.cpp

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
3</span><span class="comment"> \* SPDX-FileCopyrightText: 2023 ivan
tkachenko \<me@ratijas.tk\></span>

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
8</span><span class="preprocessor">\#include
"alignedsizeattached.h"</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include \<QDebug\></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QQuickItem\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span>AlignedSizeAttached::AlignedSizeAttached(QObject \*parent)

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span> :
QObject(parent)

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>{

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span> m_item =
qobject_cast\<QQuickItem \*\>(parent);

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>
<span class="keywordflow">if</span> (!m_item) {

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span> qWarning() \<\<
<span class="stringliteral">"AlignedSizeAttached attached to"</span>
\<\< parent \<\< <span class="stringliteral">"Attaching to a non
QQuickItem derived object won't work"</span>;

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span> }

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span> connect(m_item,
&QQuickItem::windowChanged, <span class="keyword">this</span>,
\[<span class="keyword">this</span>\](QQuickWindow \*window) {

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>
<span class="keywordflow">if</span> (m_window) {

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>
m_window-\>removeEventFilter(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> }

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> m_window =
qobject_cast\<QQuickWindow \*\>(m_item-\>window());

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>
<span class="keywordflow">if</span> (!m_window) {

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span> }

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>
m_window-\>installEventFilter(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> dprChanged();

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> });

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> m_window =
qobject_cast\<QQuickWindow \*\>(m_item-\>window());

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>
<span class="keywordflow">if</span> (!m_window) {

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> }

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> dprChanged();

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
m_window-\>installEventFilter(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>}

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span>AlignedSizeAttached::~AlignedSizeAttached()

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>{

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>}

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>qreal <a
href="classAlignedSizeAttached.html#ae8db6e9e628568a9ac8c7d54ccb8aca5"
class="code hl_property">AlignedSizeAttached::width</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
<span class="keywordflow">return</span> m_width;

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>}

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="keywordtype">void</span>
AlignedSizeAttached::setWidth(qreal width)

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>{

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
<span class="keywordflow">if</span> (<a
href="classAlignedSizeAttached.html#ae8db6e9e628568a9ac8c7d54ccb8aca5"
class="code hl_property">width</a> == m_width) {

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> }

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> m_width = <a
href="classAlignedSizeAttached.html#ae8db6e9e628568a9ac8c7d54ccb8aca5"
class="code hl_property">width</a>;

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>
<span class="keywordflow">if</span> (m_width \>= 0) {

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
m_item-\>setWidth(alignedWidth());

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> }

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span> Q_EMIT
widthChanged();

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>}

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="keywordtype">void</span>
AlignedSizeAttached::resetWidth()

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>{

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> m_width = -1.0;

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> Q_EMIT
widthChanged();

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>}

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>qreal <a
href="classAlignedSizeAttached.html#af472347844dea8816d203e19a6e3798d"
class="code hl_property">AlignedSizeAttached::height</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>
<span class="keywordflow">return</span> m_height;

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
AlignedSizeAttached::setHeight(qreal height)

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>{

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>
<span class="keywordflow">if</span> (<a
href="classAlignedSizeAttached.html#af472347844dea8816d203e19a6e3798d"
class="code hl_property">height</a> == m_height) {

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

<span id="l00082"></span><span class="lineno"> 82</span> m_height = <a
href="classAlignedSizeAttached.html#af472347844dea8816d203e19a6e3798d"
class="code hl_property">height</a>;

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
<span class="keywordflow">if</span> (m_height \>= 0) {

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>
m_item-\>setHeight(alignedHeight());

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> }

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span> Q_EMIT
heightChanged();

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>}

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="keywordtype">void</span>
AlignedSizeAttached::resetHeight()

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>{

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> m_height =
-1.0;

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> Q_EMIT
heightChanged();

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>}

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>qreal
AlignedSizeAttached::alignedWidth()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>
<span class="keywordflow">return</span> std::round(m_width \* m_dpr) /
m_dpr;

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>}

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>qreal
AlignedSizeAttached::alignedHeight()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
<span class="keywordflow">return</span> std::round(m_height \* m_dpr) /
m_dpr;

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>}

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="keywordtype">void</span>
AlignedSizeAttached::dprChanged()

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>{

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span> m_dpr =
m_window-\>effectiveDevicePixelRatio();

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>
<span class="keywordflow">if</span> (m_width \>= 0) {

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>
m_item-\>setWidth(alignedWidth());

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span> }

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
<span class="keywordflow">if</span> (m_height \>= 0) {

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
m_item-\>setHeight(alignedHeight());

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span> }

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>}

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="keywordtype">bool</span>
AlignedSizeAttached::eventFilter(QObject \*watched, QEvent \*event)

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>{

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>
<span class="keywordflow">if</span> (event-\>type() ==
QEvent::DevicePixelRatioChange) {

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span> dprChanged();

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span> }

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>
<span class="keywordflow">return</span> QObject::eventFilter(watched,
event);

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>}

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><a href="classAlignedSizeAttached.html"
class="code hl_class">AlignedSizeAttached</a>
\*AlignedSizeAttached::qmlAttachedProperties(QObject
\*<span class="keywordtype">object</span>)

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>{

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
<span class="keywordflow">return</span> <span class="keyword">new</span>
AlignedSizeAttached(<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>}

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span><span class="preprocessor">\#include
"moc_alignedsizeattached.cpp"</span>

</div>

<div id="aclassAlignedSizeAttached_html" class="ttc">

<div class="ttname">

[AlignedSizeAttached](classAlignedSizeAttached.html)

</div>

<div class="ttdoc">

An attached property that aligns a size on the physical pixel grid.

</div>

<div class="ttdef">

**Definition**
[alignedsizeattached.h:36](alignedsizeattached_8h_source.html#l00035)

</div>

</div>

<div id="aclassAlignedSizeAttached_html_ae8db6e9e628568a9ac8c7d54ccb8aca5"
class="ttc">

<div class="ttname">

[AlignedSizeAttached::width](classAlignedSizeAttached.html#ae8db6e9e628568a9ac8c7d54ccb8aca5)

</div>

<div class="ttdeci">

qreal width

</div>

<div class="ttdef">

**Definition**
[alignedsizeattached.h:48](alignedsizeattached_8h_source.html#l00048)

</div>

</div>

<div id="aclassAlignedSizeAttached_html_af472347844dea8816d203e19a6e3798d"
class="ttc">

<div class="ttname">

[AlignedSizeAttached::height](classAlignedSizeAttached.html#af472347844dea8816d203e19a6e3798d)

</div>

<div class="ttdeci">

qreal height

</div>

<div class="ttdef">

**Definition**
[alignedsizeattached.h:56](alignedsizeattached_8h_source.html#l00056)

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
