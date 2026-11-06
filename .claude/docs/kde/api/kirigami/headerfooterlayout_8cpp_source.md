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

headerfooterlayout.cpp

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2023 Marco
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
"headerfooterlayout.h"</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QDebug\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<QTimer\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span>HeaderFooterLayout::HeaderFooterLayout(QQuickItem \*parent)

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span> :
QQuickItem(parent)

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span> ,
m_isDirty(false)

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span> ,
m_performingLayout(false)

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>{

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>}

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span>HeaderFooterLayout::~HeaderFooterLayout()

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>{

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>
disconnectItem(m_header);

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>
disconnectItem(m_contentItem);

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>
disconnectItem(m_footer);

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>};

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="keywordtype">void</span>
HeaderFooterLayout::setHeader(QQuickItem \*item)

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>{

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>
<span class="keywordflow">if</span> (m_header == item) {

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> }

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>
<span class="keywordflow">if</span> (m_header) {

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>
disconnectItem(m_header);

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>
m_header-\>setParentItem(<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> }

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span> m_header =
item;

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>
<span class="keywordflow">if</span> (m_header) {

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
m_header-\>setParentItem(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>
<span class="keywordflow">if</span> (m_header-\>z() == 0) {

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>
m_header-\>setZ(1);

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> }

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>
connect(m_header, &QQuickItem::implicitWidthChanged,
<span class="keyword">this</span>, &HeaderFooterLayout::markAsDirty);

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
connect(m_header, &QQuickItem::implicitHeightChanged,
<span class="keyword">this</span>, &HeaderFooterLayout::markAsDirty);

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>
connect(m_header, &QQuickItem::visibleChanged,
<span class="keyword">this</span>, &HeaderFooterLayout::markAsDirty);

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
<span class="keywordflow">if</span>
(m_header-\>inherits(<span class="stringliteral">"QQuickTabBar"</span>)
\|\|
m_header-\>inherits(<span class="stringliteral">"QQuickToolBar"</span>)
\|\|
m_header-\>inherits(<span class="stringliteral">"QQuickDialogButtonBox"</span>))
{

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
<span class="comment">// Assume 0 is Header for all 3 types</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
m_header-\>setProperty(<span class="stringliteral">"position"</span>,
0);

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span> }

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> }

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> markAsDirty();

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> Q_EMIT
headerChanged();

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>}

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>QQuickItem
\*<a href="classHeaderFooterLayout.html#a2c3ae6e92a86ad101cfd1df975f2f468"
class="code hl_property">HeaderFooterLayout::header</a>()

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>{

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>
<span class="keywordflow">return</span> m_header;

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>}

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="keywordtype">void</span>
HeaderFooterLayout::setContentItem(QQuickItem \*item)

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>{

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>
<span class="keywordflow">if</span> (m_contentItem == item) {

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> }

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>
<span class="keywordflow">if</span> (m_contentItem) {

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>
disconnectItem(m_contentItem);

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>
m_contentItem-\>setParentItem(<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> }

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> m_contentItem =
item;

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>
<span class="keywordflow">if</span> (m_contentItem) {

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>
m_contentItem-\>setParentItem(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>
connect(m_contentItem, &QQuickItem::implicitWidthChanged,
<span class="keyword">this</span>, &HeaderFooterLayout::markAsDirty);

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>
connect(m_contentItem, &QQuickItem::implicitHeightChanged,
<span class="keyword">this</span>, &HeaderFooterLayout::markAsDirty);

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>
connect(m_contentItem, &QQuickItem::visibleChanged,
<span class="keyword">this</span>, &HeaderFooterLayout::markAsDirty);

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span> }

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> markAsDirty();

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span> Q_EMIT
contentItemChanged();

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>}

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>QQuickItem
\*<a href="classHeaderFooterLayout.html#ad4db1d9a9c3325acc664e7da47515adb"
class="code hl_property">HeaderFooterLayout::contentItem</a>()

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>{

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>
<span class="keywordflow">return</span> m_contentItem;

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>}

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="keywordtype">void</span>
HeaderFooterLayout::setFooter(QQuickItem \*item)

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>{

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>
<span class="keywordflow">if</span> (m_footer == item) {

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span> }

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>
<span class="keywordflow">if</span> (m_footer) {

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>
disconnectItem(m_footer);

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
m_footer-\>setParentItem(<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span> }

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span> m_footer =
item;

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
<span class="keywordflow">if</span> (m_footer) {

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>
m_footer-\>setParentItem(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>
<span class="keywordflow">if</span> (m_footer-\>z() == 0) {

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>
m_footer-\>setZ(1);

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span> }

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>
connect(m_footer, &QQuickItem::implicitWidthChanged,
<span class="keyword">this</span>, &HeaderFooterLayout::markAsDirty);

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>
connect(m_footer, &QQuickItem::implicitHeightChanged,
<span class="keyword">this</span>, &HeaderFooterLayout::markAsDirty);

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>
connect(m_footer, &QQuickItem::visibleChanged,
<span class="keyword">this</span>, &HeaderFooterLayout::markAsDirty);

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>
<span class="keywordflow">if</span>
(m_footer-\>inherits(<span class="stringliteral">"QQuickTabBar"</span>)
\|\|
m_footer-\>inherits(<span class="stringliteral">"QQuickToolBar"</span>)
\|\|
m_footer-\>inherits(<span class="stringliteral">"QQuickDialogButtonBox"</span>))
{

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>
<span class="comment">// Assume 1 is Footer for all 3 types</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>
m_footer-\>setProperty(<span class="stringliteral">"position"</span>,
1);

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span> }

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span> }

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span> markAsDirty();

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span> Q_EMIT
footerChanged();

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>}

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>QQuickItem
\*<a href="classHeaderFooterLayout.html#a22deea68389a13ff62567cb2c25a1f6f"
class="code hl_property">HeaderFooterLayout::footer</a>()

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>{

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>
<span class="keywordflow">return</span> m_footer;

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>}

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
135</span><span class="keywordtype">void</span>
HeaderFooterLayout::setSpacing(qreal spacing)

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>{

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>
<span class="keywordflow">if</span>
(<a href="classHeaderFooterLayout.html#aa27b40c5524e95c195eaaf651b627cd4"
class="code hl_property">spacing</a> == m_spacing) {

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span> }

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span> m_spacing =
<a href="classHeaderFooterLayout.html#aa27b40c5524e95c195eaaf651b627cd4"
class="code hl_property">spacing</a>;

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span> markAsDirty();

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span> Q_EMIT
spacingChanged();

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>}

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>qreal
<a href="classHeaderFooterLayout.html#aa27b40c5524e95c195eaaf651b627cd4"
class="code hl_property">HeaderFooterLayout::spacing</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
149</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>
<span class="keywordflow">return</span> m_spacing;

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>}

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>

</div>

<div id="foldopen00153" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00153"></span><span class="lineno">
<a href="classHeaderFooterLayout.html#a6e75eccf5b268f858853cc9136b0a005"
class="line">153</a></span><span class="keywordtype">void</span>
<a href="classHeaderFooterLayout.html#a6e75eccf5b268f858853cc9136b0a005"
class="code hl_function">HeaderFooterLayout::forceLayout</a>()

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>{

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>
updatePolish();

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>}

</div>

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno">
158</span><span class="keywordtype">void</span>
HeaderFooterLayout::geometryChange(<span class="keyword">const</span>
QRectF &newGeometry, <span class="keyword">const</span> QRectF
&oldGeometry)

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>{

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>
<span class="keywordflow">if</span> (newGeometry != oldGeometry) {

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span> markAsDirty();

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span> }

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span>
QQuickItem::geometryChange(newGeometry, oldGeometry);

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span>}

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno">
167</span><span class="keywordtype">void</span>
HeaderFooterLayout::componentComplete()

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>{

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>
QQuickItem::componentComplete();

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>
<span class="keywordflow">if</span> (m_isDirty) {

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>
performLayout();

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span> }

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>}

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno">
175</span><span class="keywordtype">void</span>
HeaderFooterLayout::updatePolish()

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span>{

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span>
<span class="keywordflow">if</span> (m_isDirty) {

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span>
performLayout();

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span> }

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span>}

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno">
182</span><span class="keywordtype">void</span>
HeaderFooterLayout::markAsDirty()

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>{

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span>
<span class="keywordflow">if</span> (!m_isDirty) {

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span> m_isDirty =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span> polish();

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span> }

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span>}

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno">
190</span><span class="keywordtype">void</span>
HeaderFooterLayout::performLayout()

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span>{

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span>
<span class="keywordflow">if</span> (!isComponentComplete() \|\|
m_performingLayout) {

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span> }

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span>

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span> m_isDirty =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span>
m_performingLayout = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span>

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span>
<span class="comment">// Implicit size has to be updated first, as it
may propagate to the</span>

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>
<span class="comment">// actual size which will be used below during
layouting.</span>

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span>
updateImplicitSize();

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span>
<span class="keyword">const</span> QSizeF newSize = size();

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span> qreal
headerHeight = 0;

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span> qreal
footerHeight = 0;

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span>

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span>
<span class="keywordflow">if</span> (m_header) {

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span>
m_header-\>setWidth(newSize.width());

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span>
<span class="keywordflow">if</span> (m_header-\>isVisible()) {

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span> headerHeight =
m_header-\>height() + m_spacing;

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span> }

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span> }

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span>
<span class="keywordflow">if</span> (m_footer) {

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span>
m_footer-\>setY(newSize.height() - m_footer-\>height());

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span>
m_footer-\>setWidth(newSize.width());

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span>
<span class="keywordflow">if</span> (m_footer-\>isVisible()) {

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span> footerHeight =
m_footer-\>height() + m_spacing;

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span> }

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span> }

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span>
<span class="keywordflow">if</span> (m_contentItem) {

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>
m_contentItem-\>setY(headerHeight);

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span>
m_contentItem-\>setWidth(newSize.width());

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span>
m_contentItem-\>setHeight(newSize.height() - headerHeight -
footerHeight);

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span> }

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span>

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>
m_performingLayout = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span>}

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span>

</div>

<div class="line">

<span id="l00229"></span><span class="lineno">
229</span><span class="keywordtype">void</span>
HeaderFooterLayout::updateImplicitSize()

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span>{

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span> qreal impWidth
= 0;

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span> qreal
impHeight = 0;

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span>

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span>
<span class="keywordflow">if</span> (m_header && m_header-\>isVisible())
{

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span> impWidth =
std::max(impWidth, m_header-\>implicitWidth());

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span> impHeight +=
m_header-\>implicitHeight() + m_spacing;

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span> }

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span>
<span class="keywordflow">if</span> (m_footer && m_footer-\>isVisible())
{

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span> impWidth =
std::max(impWidth, m_footer-\>implicitWidth());

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span> impHeight +=
m_footer-\>implicitHeight() + m_spacing;

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span> }

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span>
<span class="keywordflow">if</span> (m_contentItem &&
m_contentItem-\>isVisible()) {

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span> impWidth =
std::max(impWidth, m_contentItem-\>implicitWidth());

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span> impHeight +=
m_contentItem-\>implicitHeight();

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span> }

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>
setImplicitSize(impWidth, impHeight);

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span>}

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span>

</div>

<div class="line">

<span id="l00249"></span><span class="lineno">
249</span><span class="keywordtype">void</span>
HeaderFooterLayout::disconnectItem(QQuickItem \*item)

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span>{

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span>
<span class="keywordflow">if</span> (item) {

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span>
disconnect(item, &QQuickItem::implicitWidthChanged,
<span class="keyword">this</span>, &HeaderFooterLayout::markAsDirty);

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span>
disconnect(item, &QQuickItem::implicitHeightChanged,
<span class="keyword">this</span>, &HeaderFooterLayout::markAsDirty);

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span>
disconnect(item, &QQuickItem::visibleChanged,
<span class="keyword">this</span>, &HeaderFooterLayout::markAsDirty);

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span> }

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span>}

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span>

</div>

<div class="line">

<span id="l00258"></span><span class="lineno">
258</span><span class="preprocessor">\#include
"moc_headerfooterlayout.cpp"</span>

</div>

<div id="aclassHeaderFooterLayout_html_a22deea68389a13ff62567cb2c25a1f6f"
class="ttc">

<div class="ttname">

[HeaderFooterLayout::footer](classHeaderFooterLayout.html#a22deea68389a13ff62567cb2c25a1f6f)

</div>

<div class="ttdeci">

QQuickItem \* footer

</div>

<div class="ttdoc">

This property holds the page footer item.

</div>

<div class="ttdef">

**Definition**
[headerfooterlayout.h:57](headerfooterlayout_8h_source.html#l00057)

</div>

</div>

<div id="aclassHeaderFooterLayout_html_a2c3ae6e92a86ad101cfd1df975f2f468"
class="ttc">

<div class="ttname">

[HeaderFooterLayout::header](classHeaderFooterLayout.html#a2c3ae6e92a86ad101cfd1df975f2f468)

</div>

<div class="ttdeci">

QML_ELEMENTQQuickItem \* header

</div>

<div class="ttdoc">

This property holds the page header item.

</div>

<div class="ttdef">

**Definition**
[headerfooterlayout.h:39](headerfooterlayout_8h_source.html#l00039)

</div>

</div>

<div id="aclassHeaderFooterLayout_html_a6e75eccf5b268f858853cc9136b0a005"
class="ttc">

<div class="ttname">

[HeaderFooterLayout::forceLayout](classHeaderFooterLayout.html#a6e75eccf5b268f858853cc9136b0a005)

</div>

<div class="ttdeci">

Q_INVOKABLE void forceLayout()

</div>

<div class="ttdoc">

HeaderFooterLayout normally positions its header, footer and contentItem
once per frame (at polish ev...

</div>

<div class="ttdef">

**Definition** [headerfooterlayout.cpp:153](#l00153)

</div>

</div>

<div id="aclassHeaderFooterLayout_html_aa27b40c5524e95c195eaaf651b627cd4"
class="ttc">

<div class="ttname">

[HeaderFooterLayout::spacing](classHeaderFooterLayout.html#aa27b40c5524e95c195eaaf651b627cd4)

</div>

<div class="ttdeci">

qreal spacing

</div>

<div class="ttdoc">

Space between contentItem and the header and footer items.

</div>

<div class="ttdef">

**Definition**
[headerfooterlayout.h:68](headerfooterlayout_8h_source.html#l00068)

</div>

</div>

<div id="aclassHeaderFooterLayout_html_ad4db1d9a9c3325acc664e7da47515adb"
class="ttc">

<div class="ttname">

[HeaderFooterLayout::contentItem](classHeaderFooterLayout.html#ad4db1d9a9c3325acc664e7da47515adb)

</div>

<div class="ttdeci">

QQuickItem \* contentItem

</div>

<div class="ttdoc">

This property holds the visual content Item.

</div>

<div class="ttdef">

**Definition**
[headerfooterlayout.h:48](headerfooterlayout_8h_source.html#l00048)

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
