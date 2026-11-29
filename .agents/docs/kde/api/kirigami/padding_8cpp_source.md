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

padding.cpp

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
3</span><span class="comment"> \* SPDX-FileCopyrightText: 2024 Harald
Sitter \<sitter@kde.org\></span>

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
8</span><span class="preprocessor">\#include "padding.h"</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QMarginsF\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<qnumeric.h\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include \<qtypes.h\></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="keyword">class </span>PaddingPrivate

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>{

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span> Padding
\*<span class="keyword">const</span> q;

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>
<span class="keyword">enum</span> Paddings {

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span> Left = 1 \<\<
0,

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span> Top = 1 \<\< 1,

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span> Right = 1 \<\<
2,

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span> Bottom = 1 \<\<
3,

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span> Horizontal =
Left \| Right,

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> Vertical = Top
\| Bottom,

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> All =
Horizontal \| Vertical

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span> };

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>
PaddingPrivate(Padding \*qq)

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> : q(qq)

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> {

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> }

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>
<span class="keywordtype">void</span> calculateImplicitSize();

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>
<span class="keywordtype">void</span>
signalPaddings(<span class="keyword">const</span> QMarginsF
&oldPaddings, Paddings paddings);

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> QMarginsF
paddings() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>
<span class="keywordtype">void</span> disconnect();

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>
QPointer\<QQuickItem\> m_contentItem;

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span> qreal m_padding
= 0;

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>
std::optional\<qreal\> m_horizontalPadding;

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
std::optional\<qreal\> m_verticalPadding;

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>
std::optional\<qreal\> m_leftPadding;

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
std::optional\<qreal\> m_topPadding;

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>
std::optional\<qreal\> m_rightPadding;

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>
std::optional\<qreal\> m_bottomPadding;

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>};

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="keywordtype">void</span>
PaddingPrivate::calculateImplicitSize()

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>{

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> qreal impWidth
= 0;

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span> qreal impHeight
= 0;

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
<span class="keywordflow">if</span> (m_contentItem) {

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> impWidth +=
m_contentItem-\>implicitWidth();

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> impHeight +=
m_contentItem-\>implicitHeight();

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> }

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span> impWidth +=
q-\>leftPadding() + q-\>rightPadding();

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span> impHeight +=
q-\>topPadding() + q-\>bottomPadding();

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>
q-\>setImplicitSize(impWidth, impHeight);

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>}

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>QMarginsF
PaddingPrivate::paddings()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>
<span class="keywordflow">return</span> {q-\>leftPadding(),
q-\>topPadding(), q-\>rightPadding(), q-\>bottomPadding()};

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>}

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="keywordtype">void</span>
PaddingPrivate::signalPaddings(<span class="keyword">const</span>
QMarginsF &oldPaddings, Paddings which)

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>{

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>
<span class="keywordflow">if</span> ((which & Left) &&
!qFuzzyCompare(q-\>leftPadding(), oldPaddings.left())) {

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span> Q_EMIT
q-\>leftPaddingChanged();

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> }

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>
<span class="keywordflow">if</span> ((which & Top) &&
!qFuzzyCompare(q-\>topPadding(), oldPaddings.top())) {

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> Q_EMIT
q-\>topPaddingChanged();

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> }

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>
<span class="keywordflow">if</span> ((which & Right) &&
!qFuzzyCompare(q-\>rightPadding(), oldPaddings.right())) {

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span> Q_EMIT
q-\>rightPaddingChanged();

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span> }

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
<span class="keywordflow">if</span> ((which & Bottom) &&
!qFuzzyCompare(q-\>bottomPadding(), oldPaddings.bottom())) {

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span> Q_EMIT
q-\>bottomPaddingChanged();

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> }

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>
<span class="keywordflow">if</span> ((which == Horizontal \|\| which ==
All)

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span> &&
(!qFuzzyCompare(q-\>leftPadding(), oldPaddings.left()) \|\|
!qFuzzyCompare(q-\>rightPadding(), oldPaddings.right()))) {

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span> Q_EMIT
q-\>horizontalPaddingChanged();

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> }

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>
<span class="keywordflow">if</span> ((which == Vertical \|\| which ==
All)

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> &&
(!qFuzzyCompare(q-\>topPadding(), oldPaddings.top()) \|\|
!qFuzzyCompare(q-\>bottomPadding(), oldPaddings.bottom()))) {

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> Q_EMIT
q-\>verticalPaddingChanged();

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> }

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>
<span class="keywordflow">if</span> (!qFuzzyCompare(q-\>leftPadding() +
q-\>rightPadding(), oldPaddings.left() + oldPaddings.right())) {

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> Q_EMIT
q-\>availableWidthChanged();

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span> }

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>
<span class="keywordflow">if</span> (!qFuzzyCompare(q-\>topPadding() +
q-\>bottomPadding(), oldPaddings.top() + oldPaddings.bottom())) {

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> Q_EMIT
q-\>availableHeightChanged();

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span> }

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>}

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="keywordtype">void</span>
PaddingPrivate::disconnect()

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>{

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
<span class="keywordflow">if</span> (m_contentItem) {

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>
QObject::disconnect(m_contentItem, &QQuickItem::implicitWidthChanged, q,
&Padding::polish);

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
QObject::disconnect(m_contentItem, &QQuickItem::implicitHeightChanged,
q, &Padding::polish);

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
QObject::disconnect(m_contentItem, &QQuickItem::visibleChanged, q,
&Padding::polish);

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
QObject::disconnect(m_contentItem, &QQuickItem::implicitWidthChanged, q,
&Padding::implicitContentWidthChanged);

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>
QObject::disconnect(m_contentItem, &QQuickItem::implicitHeightChanged,
q, &Padding::implicitContentHeightChanged);

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span> }

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>}

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span>Padding::Padding(QQuickItem \*parent)

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span> :
QQuickItem(parent)

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> ,
d(std::make_unique\<PaddingPrivate\>(this))

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>{

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>}

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span>Padding::~Padding()

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>{

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>
d-\>disconnect();

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>}

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="keywordtype">void</span>
Padding::setContentItem(QQuickItem \*item)

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>{

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>
<span class="keywordflow">if</span> (d-\>m_contentItem == item) {

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span> }

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>
<span class="comment">// Not hiding old contentItem unlike Control,
because we can't reliably</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>
<span class="comment">// restore it or force \`visible:\` binding
re-evaluation.</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>
<span class="keywordflow">if</span> (d-\>m_contentItem) {

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>
d-\>disconnect();

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>
<span class="comment">// Ideally, it should only unset the parent if old
item's parent is</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>
<span class="comment">// \`this\`. But QtQuick.Controls/Control doesn't
do that, and we don't</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>
<span class="comment">// want even more inconsistencies with
upstream.</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>
d-\>m_contentItem-\>setParentItem(<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span> }

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>
d-\>m_contentItem = item;

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>
<span class="keywordflow">if</span> (d-\>m_contentItem) {

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>
d-\>m_contentItem-\>setParentItem(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span>
connect(d-\>m_contentItem, &QQuickItem::implicitWidthChanged,
<span class="keyword">this</span>, &Padding::polish);

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>
connect(d-\>m_contentItem, &QQuickItem::implicitHeightChanged,
<span class="keyword">this</span>, &Padding::polish);

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>
connect(d-\>m_contentItem, &QQuickItem::visibleChanged,
<span class="keyword">this</span>, &Padding::polish);

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>
connect(d-\>m_contentItem, &QQuickItem::implicitWidthChanged,
<span class="keyword">this</span>,
&Padding::implicitContentWidthChanged);

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span>
connect(d-\>m_contentItem, &QQuickItem::implicitHeightChanged,
<span class="keyword">this</span>,
&Padding::implicitContentHeightChanged);

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span> }

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span> polish();

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span> Q_EMIT
contentItemChanged();

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span> Q_EMIT
implicitContentWidthChanged();

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span> Q_EMIT
implicitContentWidthChanged();

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>}

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>QQuickItem
\*<a href="classPadding.html#ad5a5842f15b1de95f68f86fee99bf8bd"
class="code hl_property">Padding::contentItem</a>()

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>{

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>
<span class="keywordflow">return</span> d-\>m_contentItem;

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span>}

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno">
164</span><span class="keywordtype">void</span>
Padding::setPadding(qreal padding)

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span>{

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>
<span class="keywordflow">if</span>
(qFuzzyCompare(<a href="classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca"
class="code hl_property">padding</a>, d-\>m_padding)) {

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span> }

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>
<span class="keyword">const</span> QMarginsF oldPadding =
d-\>paddings();

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span> d-\>m_padding
= <a href="classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca"
class="code hl_property">padding</a>;

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span> Q_EMIT
paddingChanged();

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span>
d-\>signalPaddings(oldPadding, PaddingPrivate::All);

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span> polish();

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span>}

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno">
180</span><span class="keywordtype">void</span> Padding::resetPadding()

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>{

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>
<span class="keywordflow">if</span> (qFuzzyCompare(d-\>m_padding, 0)) {

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span> }

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span>
<span class="keyword">const</span> QMarginsF oldPadding =
d-\>paddings();

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span> d-\>m_padding
= 0;

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span>

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span> Q_EMIT
paddingChanged();

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span>

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span>
d-\>signalPaddings(oldPadding, PaddingPrivate::All);

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span> polish();

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>}

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span>

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span>qreal
<a href="classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca"
class="code hl_property">Padding::padding</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno">
197</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span>
<span class="keywordflow">return</span> d-\>m_padding;

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span>}

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>

</div>

<div class="line">

<span id="l00201"></span><span class="lineno">
201</span><span class="keywordtype">void</span>
Padding::setHorizontalPadding(qreal padding)

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>{

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span>
<span class="keywordflow">if</span>
(qFuzzyCompare(<a href="classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca"
class="code hl_property">padding</a>,
<a href="classPadding.html#ad527028e1ae13971df99e82bfba1405a"
class="code hl_property">horizontalPadding</a>()) &&
d-\>m_horizontalPadding.has_value()) {

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span> }

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span>

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span>
<span class="keyword">const</span> QMarginsF oldPadding =
d-\>paddings();

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span>
d-\>m_horizontalPadding =
<a href="classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca"
class="code hl_property">padding</a>;

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span>

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span>
d-\>signalPaddings(oldPadding, PaddingPrivate::Horizontal);

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span>

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span> polish();

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span>}

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span>

</div>

<div class="line">

<span id="l00215"></span><span class="lineno">
215</span><span class="keywordtype">void</span>
Padding::resetHorizontalPadding()

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span>{

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span>
<span class="keywordflow">if</span>
(!d-\>m_horizontalPadding.has_value()) {

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span> }

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span>

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>
<span class="keyword">const</span> QMarginsF oldPadding =
d-\>paddings();

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span>
d-\>m_horizontalPadding.reset();

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span>

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span>
d-\>signalPaddings(oldPadding, PaddingPrivate::Horizontal);

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span>

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span> polish();

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span>}

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span>

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span>qreal
<a href="classPadding.html#ad527028e1ae13971df99e82bfba1405a"
class="code hl_property">Padding::horizontalPadding</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00230"></span><span class="lineno">
230</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span>
<span class="keywordflow">return</span>
d-\>m_horizontalPadding.value_or(d-\>m_padding);

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span>}

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span>

</div>

<div class="line">

<span id="l00234"></span><span class="lineno">
234</span><span class="keywordtype">void</span>
Padding::setVerticalPadding(qreal padding)

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span>{

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span>
<span class="keywordflow">if</span>
(qFuzzyCompare(<a href="classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca"
class="code hl_property">padding</a>,
<a href="classPadding.html#a5cfa4adde4ed052b6e691c7b6f0f1689"
class="code hl_property">verticalPadding</a>()) &&
d-\>m_verticalPadding.has_value()) {

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span> }

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span>

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span>
<span class="keyword">const</span> QMarginsF oldPadding =
d-\>paddings();

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span>
d-\>m_verticalPadding =
<a href="classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca"
class="code hl_property">padding</a>;

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span>

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span>
d-\>signalPaddings(oldPadding, PaddingPrivate::Vertical);

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span>

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span> polish();

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>}

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span>

</div>

<div class="line">

<span id="l00248"></span><span class="lineno">
248</span><span class="keywordtype">void</span>
Padding::resetVerticalPadding()

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span>{

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span>
<span class="keywordflow">if</span> (!d-\>m_verticalPadding.has_value())
{

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span> }

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span>

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span>
<span class="keyword">const</span> QMarginsF oldPadding =
d-\>paddings();

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span>
d-\>m_verticalPadding.reset();

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span>

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span>
d-\>signalPaddings(oldPadding, PaddingPrivate::Vertical);

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span>

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span> polish();

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span>}

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span>

</div>

<div class="line">

<span id="l00262"></span><span class="lineno"> 262</span>qreal
<a href="classPadding.html#a5cfa4adde4ed052b6e691c7b6f0f1689"
class="code hl_property">Padding::verticalPadding</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00263"></span><span class="lineno">
263</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span>
<span class="keywordflow">return</span>
d-\>m_verticalPadding.value_or(d-\>m_padding);

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span>}

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span>

</div>

<div class="line">

<span id="l00267"></span><span class="lineno">
267</span><span class="keywordtype">void</span>
Padding::setLeftPadding(qreal padding)

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span>{

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span>
<span class="keyword">const</span> QMarginsF oldPadding =
d-\>paddings();

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span>
<span class="keywordflow">if</span>
(qFuzzyCompare(<a href="classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca"
class="code hl_property">padding</a>, oldPadding.left()) &&
d-\>m_leftPadding.has_value()) {

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span> }

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span>

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span>
d-\>m_leftPadding =
<a href="classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca"
class="code hl_property">padding</a>;

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span>

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span>
d-\>signalPaddings(oldPadding, PaddingPrivate::Left);

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span>

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span> polish();

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span>}

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span>

</div>

<div class="line">

<span id="l00281"></span><span class="lineno">
281</span><span class="keywordtype">void</span>
Padding::resetLeftPadding()

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span>{

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span>
<span class="keywordflow">if</span> (!d-\>m_leftPadding.has_value()) {

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span> }

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span>

</div>

<div class="line">

<span id="l00287"></span><span class="lineno"> 287</span>
<span class="keyword">const</span> QMarginsF oldPadding =
d-\>paddings();

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span>
d-\>m_leftPadding.reset();

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> 289</span>

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span>
d-\>signalPaddings(oldPadding, PaddingPrivate::Left);

</div>

<div class="line">

<span id="l00291"></span><span class="lineno"> 291</span>

</div>

<div class="line">

<span id="l00292"></span><span class="lineno"> 292</span> polish();

</div>

<div class="line">

<span id="l00293"></span><span class="lineno"> 293</span>}

</div>

<div class="line">

<span id="l00294"></span><span class="lineno"> 294</span>

</div>

<div class="line">

<span id="l00295"></span><span class="lineno"> 295</span>qreal
<a href="classPadding.html#a73dbc36700a0d7c9a0e33bf293a947db"
class="code hl_property">Padding::leftPadding</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00296"></span><span class="lineno">
296</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00297"></span><span class="lineno"> 297</span>
<span class="keywordflow">if</span> (d-\>m_leftPadding.has_value()) {

</div>

<div class="line">

<span id="l00298"></span><span class="lineno"> 298</span>
<span class="keywordflow">return</span> d-\>m_leftPadding.value();

</div>

<div class="line">

<span id="l00299"></span><span class="lineno"> 299</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00300"></span><span class="lineno"> 300</span>
<span class="keywordflow">return</span>
<a href="classPadding.html#ad527028e1ae13971df99e82bfba1405a"
class="code hl_property">horizontalPadding</a>();

</div>

<div class="line">

<span id="l00301"></span><span class="lineno"> 301</span> }

</div>

<div class="line">

<span id="l00302"></span><span class="lineno"> 302</span>}

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> 303</span>

</div>

<div class="line">

<span id="l00304"></span><span class="lineno">
304</span><span class="keywordtype">void</span>
Padding::setTopPadding(qreal padding)

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span>{

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span>
<span class="keyword">const</span> QMarginsF oldPadding =
d-\>paddings();

</div>

<div class="line">

<span id="l00307"></span><span class="lineno"> 307</span>
<span class="keywordflow">if</span>
(qFuzzyCompare(<a href="classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca"
class="code hl_property">padding</a>, oldPadding.top()) &&
d-\>m_topPadding.has_value()) {

</div>

<div class="line">

<span id="l00308"></span><span class="lineno"> 308</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00309"></span><span class="lineno"> 309</span> }

</div>

<div class="line">

<span id="l00310"></span><span class="lineno"> 310</span>

</div>

<div class="line">

<span id="l00311"></span><span class="lineno"> 311</span>
d-\>m_topPadding =
<a href="classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca"
class="code hl_property">padding</a>;

</div>

<div class="line">

<span id="l00312"></span><span class="lineno"> 312</span>

</div>

<div class="line">

<span id="l00313"></span><span class="lineno"> 313</span>
d-\>signalPaddings(oldPadding, PaddingPrivate::Top);

</div>

<div class="line">

<span id="l00314"></span><span class="lineno"> 314</span>

</div>

<div class="line">

<span id="l00315"></span><span class="lineno"> 315</span> polish();

</div>

<div class="line">

<span id="l00316"></span><span class="lineno"> 316</span>}

</div>

<div class="line">

<span id="l00317"></span><span class="lineno"> 317</span>

</div>

<div class="line">

<span id="l00318"></span><span class="lineno">
318</span><span class="keywordtype">void</span>
Padding::resetTopPadding()

</div>

<div class="line">

<span id="l00319"></span><span class="lineno"> 319</span>{

</div>

<div class="line">

<span id="l00320"></span><span class="lineno"> 320</span>
<span class="keywordflow">if</span> (!d-\>m_topPadding.has_value()) {

</div>

<div class="line">

<span id="l00321"></span><span class="lineno"> 321</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00322"></span><span class="lineno"> 322</span> }

</div>

<div class="line">

<span id="l00323"></span><span class="lineno"> 323</span>

</div>

<div class="line">

<span id="l00324"></span><span class="lineno"> 324</span>
<span class="keyword">const</span> QMarginsF oldPadding =
d-\>paddings();

</div>

<div class="line">

<span id="l00325"></span><span class="lineno"> 325</span>
d-\>m_topPadding.reset();

</div>

<div class="line">

<span id="l00326"></span><span class="lineno"> 326</span>

</div>

<div class="line">

<span id="l00327"></span><span class="lineno"> 327</span>
d-\>signalPaddings(oldPadding, PaddingPrivate::Top);

</div>

<div class="line">

<span id="l00328"></span><span class="lineno"> 328</span>

</div>

<div class="line">

<span id="l00329"></span><span class="lineno"> 329</span> polish();

</div>

<div class="line">

<span id="l00330"></span><span class="lineno"> 330</span>}

</div>

<div class="line">

<span id="l00331"></span><span class="lineno"> 331</span>

</div>

<div class="line">

<span id="l00332"></span><span class="lineno"> 332</span>qreal
<a href="classPadding.html#aaf85322451aa283e6394833b43e56645"
class="code hl_property">Padding::topPadding</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00333"></span><span class="lineno">
333</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00334"></span><span class="lineno"> 334</span>
<span class="keywordflow">if</span> (d-\>m_topPadding.has_value()) {

</div>

<div class="line">

<span id="l00335"></span><span class="lineno"> 335</span>
<span class="keywordflow">return</span> d-\>m_topPadding.value();

</div>

<div class="line">

<span id="l00336"></span><span class="lineno"> 336</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00337"></span><span class="lineno"> 337</span>
<span class="keywordflow">return</span>
<a href="classPadding.html#a5cfa4adde4ed052b6e691c7b6f0f1689"
class="code hl_property">verticalPadding</a>();

</div>

<div class="line">

<span id="l00338"></span><span class="lineno"> 338</span> }

</div>

<div class="line">

<span id="l00339"></span><span class="lineno"> 339</span>}

</div>

<div class="line">

<span id="l00340"></span><span class="lineno"> 340</span>

</div>

<div class="line">

<span id="l00341"></span><span class="lineno">
341</span><span class="keywordtype">void</span>
Padding::setRightPadding(qreal padding)

</div>

<div class="line">

<span id="l00342"></span><span class="lineno"> 342</span>{

</div>

<div class="line">

<span id="l00343"></span><span class="lineno"> 343</span>
<span class="keyword">const</span> QMarginsF oldPadding =
d-\>paddings();

</div>

<div class="line">

<span id="l00344"></span><span class="lineno"> 344</span>
<span class="keywordflow">if</span>
(qFuzzyCompare(<a href="classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca"
class="code hl_property">padding</a>, oldPadding.right()) &&
d-\>m_rightPadding.has_value()) {

</div>

<div class="line">

<span id="l00345"></span><span class="lineno"> 345</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00346"></span><span class="lineno"> 346</span> }

</div>

<div class="line">

<span id="l00347"></span><span class="lineno"> 347</span>

</div>

<div class="line">

<span id="l00348"></span><span class="lineno"> 348</span>
d-\>m_rightPadding =
<a href="classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca"
class="code hl_property">padding</a>;

</div>

<div class="line">

<span id="l00349"></span><span class="lineno"> 349</span>

</div>

<div class="line">

<span id="l00350"></span><span class="lineno"> 350</span>
d-\>signalPaddings(oldPadding, PaddingPrivate::Right);

</div>

<div class="line">

<span id="l00351"></span><span class="lineno"> 351</span>

</div>

<div class="line">

<span id="l00352"></span><span class="lineno"> 352</span> polish();

</div>

<div class="line">

<span id="l00353"></span><span class="lineno"> 353</span>}

</div>

<div class="line">

<span id="l00354"></span><span class="lineno"> 354</span>

</div>

<div class="line">

<span id="l00355"></span><span class="lineno">
355</span><span class="keywordtype">void</span>
Padding::resetRightPadding()

</div>

<div class="line">

<span id="l00356"></span><span class="lineno"> 356</span>{

</div>

<div class="line">

<span id="l00357"></span><span class="lineno"> 357</span>
<span class="keywordflow">if</span> (!d-\>m_rightPadding.has_value()) {

</div>

<div class="line">

<span id="l00358"></span><span class="lineno"> 358</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00359"></span><span class="lineno"> 359</span> }

</div>

<div class="line">

<span id="l00360"></span><span class="lineno"> 360</span>

</div>

<div class="line">

<span id="l00361"></span><span class="lineno"> 361</span>
<span class="keyword">const</span> QMarginsF oldPadding =
d-\>paddings();

</div>

<div class="line">

<span id="l00362"></span><span class="lineno"> 362</span>
d-\>m_rightPadding.reset();

</div>

<div class="line">

<span id="l00363"></span><span class="lineno"> 363</span>

</div>

<div class="line">

<span id="l00364"></span><span class="lineno"> 364</span>
d-\>signalPaddings(oldPadding, PaddingPrivate::Right);

</div>

<div class="line">

<span id="l00365"></span><span class="lineno"> 365</span>

</div>

<div class="line">

<span id="l00366"></span><span class="lineno"> 366</span> polish();

</div>

<div class="line">

<span id="l00367"></span><span class="lineno"> 367</span>}

</div>

<div class="line">

<span id="l00368"></span><span class="lineno"> 368</span>

</div>

<div class="line">

<span id="l00369"></span><span class="lineno"> 369</span>qreal
<a href="classPadding.html#a11c4d6ed528d8d31c8b19ec40eb1b3e8"
class="code hl_property">Padding::rightPadding</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00370"></span><span class="lineno">
370</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00371"></span><span class="lineno"> 371</span>
<span class="keywordflow">if</span> (d-\>m_rightPadding.has_value()) {

</div>

<div class="line">

<span id="l00372"></span><span class="lineno"> 372</span>
<span class="keywordflow">return</span> d-\>m_rightPadding.value();

</div>

<div class="line">

<span id="l00373"></span><span class="lineno"> 373</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00374"></span><span class="lineno"> 374</span>
<span class="keywordflow">return</span>
<a href="classPadding.html#ad527028e1ae13971df99e82bfba1405a"
class="code hl_property">horizontalPadding</a>();

</div>

<div class="line">

<span id="l00375"></span><span class="lineno"> 375</span> }

</div>

<div class="line">

<span id="l00376"></span><span class="lineno"> 376</span>}

</div>

<div class="line">

<span id="l00377"></span><span class="lineno"> 377</span>

</div>

<div class="line">

<span id="l00378"></span><span class="lineno">
378</span><span class="keywordtype">void</span>
Padding::setBottomPadding(qreal padding)

</div>

<div class="line">

<span id="l00379"></span><span class="lineno"> 379</span>{

</div>

<div class="line">

<span id="l00380"></span><span class="lineno"> 380</span>
<span class="keyword">const</span> QMarginsF oldPadding =
d-\>paddings();

</div>

<div class="line">

<span id="l00381"></span><span class="lineno"> 381</span>
<span class="keywordflow">if</span>
(qFuzzyCompare(<a href="classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca"
class="code hl_property">padding</a>, oldPadding.bottom()) &&
d-\>m_bottomPadding.has_value()) {

</div>

<div class="line">

<span id="l00382"></span><span class="lineno"> 382</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00383"></span><span class="lineno"> 383</span> }

</div>

<div class="line">

<span id="l00384"></span><span class="lineno"> 384</span>

</div>

<div class="line">

<span id="l00385"></span><span class="lineno"> 385</span>
d-\>m_bottomPadding =
<a href="classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca"
class="code hl_property">padding</a>;

</div>

<div class="line">

<span id="l00386"></span><span class="lineno"> 386</span>

</div>

<div class="line">

<span id="l00387"></span><span class="lineno"> 387</span>
d-\>signalPaddings(oldPadding, PaddingPrivate::Bottom);

</div>

<div class="line">

<span id="l00388"></span><span class="lineno"> 388</span>

</div>

<div class="line">

<span id="l00389"></span><span class="lineno"> 389</span> polish();

</div>

<div class="line">

<span id="l00390"></span><span class="lineno"> 390</span>}

</div>

<div class="line">

<span id="l00391"></span><span class="lineno"> 391</span>

</div>

<div class="line">

<span id="l00392"></span><span class="lineno">
392</span><span class="keywordtype">void</span>
Padding::resetBottomPadding()

</div>

<div class="line">

<span id="l00393"></span><span class="lineno"> 393</span>{

</div>

<div class="line">

<span id="l00394"></span><span class="lineno"> 394</span>
<span class="keywordflow">if</span> (!d-\>m_bottomPadding.has_value()) {

</div>

<div class="line">

<span id="l00395"></span><span class="lineno"> 395</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00396"></span><span class="lineno"> 396</span> }

</div>

<div class="line">

<span id="l00397"></span><span class="lineno"> 397</span>

</div>

<div class="line">

<span id="l00398"></span><span class="lineno"> 398</span>
<span class="keyword">const</span> QMarginsF oldPadding =
d-\>paddings();

</div>

<div class="line">

<span id="l00399"></span><span class="lineno"> 399</span>
d-\>m_bottomPadding.reset();

</div>

<div class="line">

<span id="l00400"></span><span class="lineno"> 400</span>

</div>

<div class="line">

<span id="l00401"></span><span class="lineno"> 401</span>
d-\>signalPaddings(oldPadding, PaddingPrivate::Bottom);

</div>

<div class="line">

<span id="l00402"></span><span class="lineno"> 402</span>

</div>

<div class="line">

<span id="l00403"></span><span class="lineno"> 403</span> polish();

</div>

<div class="line">

<span id="l00404"></span><span class="lineno"> 404</span>}

</div>

<div class="line">

<span id="l00405"></span><span class="lineno"> 405</span>

</div>

<div class="line">

<span id="l00406"></span><span class="lineno"> 406</span>qreal
<a href="classPadding.html#a276ceeed7134e27dc408fb5d111cd2b4"
class="code hl_property">Padding::bottomPadding</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00407"></span><span class="lineno">
407</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00408"></span><span class="lineno"> 408</span>
<span class="keywordflow">if</span> (d-\>m_bottomPadding.has_value()) {

</div>

<div class="line">

<span id="l00409"></span><span class="lineno"> 409</span>
<span class="keywordflow">return</span> d-\>m_bottomPadding.value();

</div>

<div class="line">

<span id="l00410"></span><span class="lineno"> 410</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00411"></span><span class="lineno"> 411</span>
<span class="keywordflow">return</span>
<a href="classPadding.html#a5cfa4adde4ed052b6e691c7b6f0f1689"
class="code hl_property">verticalPadding</a>();

</div>

<div class="line">

<span id="l00412"></span><span class="lineno"> 412</span> }

</div>

<div class="line">

<span id="l00413"></span><span class="lineno"> 413</span>}

</div>

<div class="line">

<span id="l00414"></span><span class="lineno"> 414</span>

</div>

<div class="line">

<span id="l00415"></span><span class="lineno"> 415</span>qreal
<a href="classPadding.html#afa5445791efd45be3c25c2f80865fe87"
class="code hl_property">Padding::availableWidth</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00416"></span><span class="lineno">
416</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00417"></span><span class="lineno"> 417</span>
<span class="keywordflow">return</span> width() -
<a href="classPadding.html#a73dbc36700a0d7c9a0e33bf293a947db"
class="code hl_property">leftPadding</a>() -
<a href="classPadding.html#a11c4d6ed528d8d31c8b19ec40eb1b3e8"
class="code hl_property">rightPadding</a>();

</div>

<div class="line">

<span id="l00418"></span><span class="lineno"> 418</span>}

</div>

<div class="line">

<span id="l00419"></span><span class="lineno"> 419</span>

</div>

<div class="line">

<span id="l00420"></span><span class="lineno"> 420</span>qreal
<a href="classPadding.html#a83cdfd348cbd72dad542586c5db7da0a"
class="code hl_property">Padding::availableHeight</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00421"></span><span class="lineno">
421</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00422"></span><span class="lineno"> 422</span>
<span class="keywordflow">return</span> height() -
<a href="classPadding.html#aaf85322451aa283e6394833b43e56645"
class="code hl_property">topPadding</a>() -
<a href="classPadding.html#a276ceeed7134e27dc408fb5d111cd2b4"
class="code hl_property">bottomPadding</a>();

</div>

<div class="line">

<span id="l00423"></span><span class="lineno"> 423</span>}

</div>

<div class="line">

<span id="l00424"></span><span class="lineno"> 424</span>

</div>

<div class="line">

<span id="l00425"></span><span class="lineno"> 425</span>qreal
<a href="classPadding.html#a3885d47731f877c3f15f9c60310ca361"
class="code hl_property">Padding::implicitContentWidth</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00426"></span><span class="lineno">
426</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00427"></span><span class="lineno"> 427</span>
<span class="keywordflow">if</span> (d-\>m_contentItem) {

</div>

<div class="line">

<span id="l00428"></span><span class="lineno"> 428</span>
<span class="keywordflow">return</span>
d-\>m_contentItem-\>implicitWidth();

</div>

<div class="line">

<span id="l00429"></span><span class="lineno"> 429</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00430"></span><span class="lineno"> 430</span>
<span class="keywordflow">return</span> 0.0;

</div>

<div class="line">

<span id="l00431"></span><span class="lineno"> 431</span> }

</div>

<div class="line">

<span id="l00432"></span><span class="lineno"> 432</span>}

</div>

<div class="line">

<span id="l00433"></span><span class="lineno"> 433</span>

</div>

<div class="line">

<span id="l00434"></span><span class="lineno"> 434</span>qreal
<a href="classPadding.html#af16e4226779d31a2a4e309bc9d48ec8c"
class="code hl_property">Padding::implicitContentHeight</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00435"></span><span class="lineno">
435</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00436"></span><span class="lineno"> 436</span>
<span class="keywordflow">if</span> (d-\>m_contentItem) {

</div>

<div class="line">

<span id="l00437"></span><span class="lineno"> 437</span>
<span class="keywordflow">return</span>
d-\>m_contentItem-\>implicitHeight();

</div>

<div class="line">

<span id="l00438"></span><span class="lineno"> 438</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00439"></span><span class="lineno"> 439</span>
<span class="keywordflow">return</span> 0.0;

</div>

<div class="line">

<span id="l00440"></span><span class="lineno"> 440</span> }

</div>

<div class="line">

<span id="l00441"></span><span class="lineno"> 441</span>}

</div>

<div class="line">

<span id="l00442"></span><span class="lineno"> 442</span>

</div>

<div class="line">

<span id="l00443"></span><span class="lineno">
443</span><span class="keywordtype">void</span>
Padding::geometryChange(<span class="keyword">const</span> QRectF
&newGeometry, <span class="keyword">const</span> QRectF &oldGeometry)

</div>

<div class="line">

<span id="l00444"></span><span class="lineno"> 444</span>{

</div>

<div class="line">

<span id="l00445"></span><span class="lineno"> 445</span>
<span class="keywordflow">if</span> (newGeometry != oldGeometry) {

</div>

<div class="line">

<span id="l00446"></span><span class="lineno"> 446</span> Q_EMIT
availableWidthChanged();

</div>

<div class="line">

<span id="l00447"></span><span class="lineno"> 447</span> Q_EMIT
availableHeightChanged();

</div>

<div class="line">

<span id="l00448"></span><span class="lineno"> 448</span> polish();

</div>

<div class="line">

<span id="l00449"></span><span class="lineno"> 449</span> }

</div>

<div class="line">

<span id="l00450"></span><span class="lineno"> 450</span>

</div>

<div class="line">

<span id="l00451"></span><span class="lineno"> 451</span>
QQuickItem::geometryChange(newGeometry, oldGeometry);

</div>

<div class="line">

<span id="l00452"></span><span class="lineno"> 452</span>}

</div>

<div class="line">

<span id="l00453"></span><span class="lineno"> 453</span>

</div>

<div class="line">

<span id="l00454"></span><span class="lineno">
454</span><span class="keywordtype">void</span> Padding::updatePolish()

</div>

<div class="line">

<span id="l00455"></span><span class="lineno"> 455</span>{

</div>

<div class="line">

<span id="l00456"></span><span class="lineno"> 456</span>
d-\>calculateImplicitSize();

</div>

<div class="line">

<span id="l00457"></span><span class="lineno"> 457</span>
<span class="keywordflow">if</span> (!d-\>m_contentItem) {

</div>

<div class="line">

<span id="l00458"></span><span class="lineno"> 458</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00459"></span><span class="lineno"> 459</span> }

</div>

<div class="line">

<span id="l00460"></span><span class="lineno"> 460</span>

</div>

<div class="line">

<span id="l00461"></span><span class="lineno"> 461</span>
d-\>m_contentItem-\>setPosition(QPointF(<a href="classPadding.html#a73dbc36700a0d7c9a0e33bf293a947db"
class="code hl_property">leftPadding</a>(),
<a href="classPadding.html#aaf85322451aa283e6394833b43e56645"
class="code hl_property">topPadding</a>()));

</div>

<div class="line">

<span id="l00462"></span><span class="lineno"> 462</span>
d-\>m_contentItem-\>setSize(QSizeF(<a href="classPadding.html#afa5445791efd45be3c25c2f80865fe87"
class="code hl_property">availableWidth</a>(),
<a href="classPadding.html#a83cdfd348cbd72dad542586c5db7da0a"
class="code hl_property">availableHeight</a>()));

</div>

<div class="line">

<span id="l00463"></span><span class="lineno"> 463</span>}

</div>

<div class="line">

<span id="l00464"></span><span class="lineno"> 464</span>

</div>

<div class="line">

<span id="l00465"></span><span class="lineno">
465</span><span class="keywordtype">void</span>
Padding::componentComplete()

</div>

<div class="line">

<span id="l00466"></span><span class="lineno"> 466</span>{

</div>

<div class="line">

<span id="l00467"></span><span class="lineno"> 467</span>
QQuickItem::componentComplete();

</div>

<div class="line">

<span id="l00468"></span><span class="lineno"> 468</span>
<span class="comment">// This is important! We must have a geometry so
our parents can lay out.</span>

</div>

<div class="line">

<span id="l00469"></span><span class="lineno"> 469</span>
updatePolish();

</div>

<div class="line">

<span id="l00470"></span><span class="lineno"> 470</span>}

</div>

<div class="line">

<span id="l00471"></span><span class="lineno"> 471</span>

</div>

<div class="line">

<span id="l00472"></span><span class="lineno">
472</span><span class="preprocessor">\#include "moc_padding.cpp"</span>

</div>

<div id="aclassPadding_html_a11c4d6ed528d8d31c8b19ec40eb1b3e8"
class="ttc">

<div class="ttname">

[Padding::rightPadding](classPadding.html#a11c4d6ed528d8d31c8b19ec40eb1b3e8)

</div>

<div class="ttdeci">

qreal rightPadding

</div>

<div class="ttdoc">

This property holds the padding on the right side.

</div>

<div class="ttdef">

**Definition** [padding.h:139](padding_8h_source.html#l00139)

</div>

</div>

<div id="aclassPadding_html_a276ceeed7134e27dc408fb5d111cd2b4"
class="ttc">

<div class="ttname">

[Padding::bottomPadding](classPadding.html#a276ceeed7134e27dc408fb5d111cd2b4)

</div>

<div class="ttdeci">

qreal bottomPadding

</div>

<div class="ttdoc">

This property holds the padding on the bottom side.

</div>

<div class="ttdef">

**Definition** [padding.h:148](padding_8h_source.html#l00148)

</div>

</div>

<div id="aclassPadding_html_a3885d47731f877c3f15f9c60310ca361"
class="ttc">

<div class="ttname">

[Padding::implicitContentWidth](classPadding.html#a3885d47731f877c3f15f9c60310ca361)

</div>

<div class="ttdeci">

qreal implicitContentWidth

</div>

<div class="ttdoc">

The implicitWidth of its contentItem, or 0 if not present.

</div>

<div class="ttdef">

**Definition** [padding.h:172](padding_8h_source.html#l00172)

</div>

</div>

<div id="aclassPadding_html_a5cfa4adde4ed052b6e691c7b6f0f1689"
class="ttc">

<div class="ttname">

[Padding::verticalPadding](classPadding.html#a5cfa4adde4ed052b6e691c7b6f0f1689)

</div>

<div class="ttdeci">

qreal verticalPadding

</div>

<div class="ttdoc">

This property holds the vertical padding.

</div>

<div class="ttdef">

**Definition** [padding.h:110](padding_8h_source.html#l00110)

</div>

</div>

<div id="aclassPadding_html_a73dbc36700a0d7c9a0e33bf293a947db"
class="ttc">

<div class="ttname">

[Padding::leftPadding](classPadding.html#a73dbc36700a0d7c9a0e33bf293a947db)

</div>

<div class="ttdeci">

qreal leftPadding

</div>

<div class="ttdoc">

This property holds the padding on the left side.

</div>

<div class="ttdef">

**Definition** [padding.h:120](padding_8h_source.html#l00120)

</div>

</div>

<div id="aclassPadding_html_a83cdfd348cbd72dad542586c5db7da0a"
class="ttc">

<div class="ttname">

[Padding::availableHeight](classPadding.html#a83cdfd348cbd72dad542586c5db7da0a)

</div>

<div class="ttdeci">

qreal availableHeight

</div>

<div class="ttdoc">

The height available to the contentItem after deducting vertical padding
from the width of the Paddin...

</div>

<div class="ttdef">

**Definition** [padding.h:164](padding_8h_source.html#l00164)

</div>

</div>

<div id="aclassPadding_html_a98d2e41e2e46fe5d996e583a86ba34ca"
class="ttc">

<div class="ttname">

[Padding::padding](classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca)

</div>

<div class="ttdeci">

qreal padding

</div>

<div class="ttdoc">

This property holds the default padding.

</div>

<div class="ttdef">

**Definition** [padding.h:92](padding_8h_source.html#l00092)

</div>

</div>

<div id="aclassPadding_html_aaf85322451aa283e6394833b43e56645"
class="ttc">

<div class="ttname">

[Padding::topPadding](classPadding.html#aaf85322451aa283e6394833b43e56645)

</div>

<div class="ttdeci">

qreal topPadding

</div>

<div class="ttdoc">

the padding on the top side.

</div>

<div class="ttdef">

**Definition** [padding.h:129](padding_8h_source.html#l00129)

</div>

</div>

<div id="aclassPadding_html_ad527028e1ae13971df99e82bfba1405a"
class="ttc">

<div class="ttname">

[Padding::horizontalPadding](classPadding.html#ad527028e1ae13971df99e82bfba1405a)

</div>

<div class="ttdeci">

qreal horizontalPadding

</div>

<div class="ttdoc">

This property holds the horizontal padding.

</div>

<div class="ttdef">

**Definition** [padding.h:101](padding_8h_source.html#l00101)

</div>

</div>

<div id="aclassPadding_html_ad5a5842f15b1de95f68f86fee99bf8bd"
class="ttc">

<div class="ttname">

[Padding::contentItem](classPadding.html#ad5a5842f15b1de95f68f86fee99bf8bd)

</div>

<div class="ttdeci">

QML_ELEMENTQQuickItem \* contentItem

</div>

<div class="ttdoc">

This property holds the visual content Item.

</div>

<div class="ttdef">

**Definition** [padding.h:76](padding_8h_source.html#l00076)

</div>

</div>

<div id="aclassPadding_html_af16e4226779d31a2a4e309bc9d48ec8c"
class="ttc">

<div class="ttname">

[Padding::implicitContentHeight](classPadding.html#af16e4226779d31a2a4e309bc9d48ec8c)

</div>

<div class="ttdeci">

qreal implicitContentHeight

</div>

<div class="ttdoc">

The implicitHeight of its contentItem, or 0 if not present.

</div>

<div class="ttdef">

**Definition** [padding.h:180](padding_8h_source.html#l00180)

</div>

</div>

<div id="aclassPadding_html_afa5445791efd45be3c25c2f80865fe87"
class="ttc">

<div class="ttname">

[Padding::availableWidth](classPadding.html#afa5445791efd45be3c25c2f80865fe87)

</div>

<div class="ttdeci">

qreal availableWidth

</div>

<div class="ttdoc">

The width available to the contentItem after deducting horizontal
padding from the width of the Paddi...

</div>

<div class="ttdef">

**Definition** [padding.h:156](padding_8h_source.html#l00156)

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
