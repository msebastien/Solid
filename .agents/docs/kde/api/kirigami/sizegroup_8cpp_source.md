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

sizegroup.cpp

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2020 Carson
Black \<uhhadd@gmail.com\></span>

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
7</span><span class="preprocessor">\#include \<QQmlProperty\></span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include "sizegroup.h"</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#define pThis
(static_cast\<SizeGroup \*\>(prop-\>object))</span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="keywordtype">void</span>
SizeGroup::appendItem(QQmlListProperty\<QQuickItem\> \*prop, QQuickItem
\*value)

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>{

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span> pThis-\>m_items
\<\< value;

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>
pThis-\>connectItem(value);

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>}

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>qsizetype
SizeGroup::itemCount(QQmlListProperty\<QQuickItem\> \*prop)

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>{

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>
<span class="keywordflow">return</span> pThis-\>m_items.count();

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>}

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>QQuickItem
\*SizeGroup::itemAt(QQmlListProperty\<QQuickItem\> \*prop, qsizetype
index)

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>{

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>
<span class="keywordflow">return</span> pThis-\>m_items\[index\];

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>}

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="keywordtype">void</span>
SizeGroup::clearItems(QQmlListProperty\<QQuickItem\> \*prop)

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>{

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
<span class="keyword">auto</span> &item :
std::as_const(pThis-\>m_items)) {

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>
QObject::disconnect(pThis-\>m_connections\[item\].first);

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>
QObject::disconnect(pThis-\>m_connections\[item\].second);

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> }

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>
pThis-\>m_items.clear();

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>}

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="keywordtype">void</span>
SizeGroup::connectItem(QQuickItem \*item)

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>{

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>
<span class="keyword">auto</span> conn1 = connect(item,
&QQuickItem::implicitWidthChanged, <span class="keyword">this</span>,
\[<span class="keyword">this</span>\]() {

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span> adjustItems(<a
href="classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667baf345fb3a0275a7870d577702927affff"
class="code hl_enumvalue">Mode::Width</a>);

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> });

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>
<span class="keyword">auto</span> conn2 = connect(item,
&QQuickItem::implicitHeightChanged, <span class="keyword">this</span>,
\[<span class="keyword">this</span>\]() {

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> adjustItems(<a
href="classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667ba2ecfb25380e83bde2a3c8aea9e757c82"
class="code hl_enumvalue">Mode::Height</a>);

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> });

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>
m_connections\[item\] = qMakePair(conn1, conn2);

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
adjustItems(m_mode);

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>}

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span>QQmlListProperty\<QQuickItem\>
<a href="classSizeGroup.html#a5b7b8ce628ce17d6ca72ad9d6e8b410b"
class="code hl_property">SizeGroup::items</a>()

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>{

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
<span class="keywordflow">return</span>
QQmlListProperty\<QQuickItem\>(<span class="keyword">this</span>,
<span class="comment">//</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>
<span class="keyword">nullptr</span>,

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> appendItem,

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span> itemCount,

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> itemAt,

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span> clearItems);

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>}

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>

</div>

<div id="foldopen00060" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00060"></span><span class="lineno">
<a href="classSizeGroup.html#a3e27e313b6d0fccfd6b485d53148d396"
class="line">60</a></span><span class="keywordtype">void</span>
<a href="classSizeGroup.html#a3e27e313b6d0fccfd6b485d53148d396"
class="code hl_function">SizeGroup::relayout</a>()

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>{

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span> adjustItems(<a
href="classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667baefa06dec7e4643b249fbdb03435f530f"
class="code hl_enumvalue">Mode::Both</a>);

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>}

</div>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="keywordtype">void</span>
SizeGroup::componentComplete()

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>{

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> adjustItems(<a
href="classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667baefa06dec7e4643b249fbdb03435f530f"
class="code hl_enumvalue">Mode::Both</a>);

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>}

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="keywordtype">void</span>
SizeGroup::adjustItems(Mode whatChanged)

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>{

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>
<span class="keywordflow">if</span> (m_mode == <a
href="classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667baf345fb3a0275a7870d577702927affff"
class="code hl_enumvalue">Mode::Width</a> && whatChanged == <a
href="classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667ba2ecfb25380e83bde2a3c8aea9e757c82"
class="code hl_enumvalue">Mode::Height</a>) {

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span> }

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>
<span class="keywordflow">if</span> (m_mode == <a
href="classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667ba2ecfb25380e83bde2a3c8aea9e757c82"
class="code hl_enumvalue">Mode::Height</a> && whatChanged == <a
href="classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667baf345fb3a0275a7870d577702927affff"
class="code hl_enumvalue">Mode::Width</a>) {

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> }

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> qreal maxHeight
= 0.0;

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> qreal maxWidth
= 0.0;

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
<span class="keyword">auto</span> &item : std::as_const(m_items)) {

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>
<span class="keywordflow">if</span> (item ==
<span class="keyword">nullptr</span>) {

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
<span class="keywordflow">continue</span>;

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span> }

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>
<span class="keywordflow">switch</span> (m_mode) {

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
<span class="keywordflow">case</span> <a
href="classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667baf345fb3a0275a7870d577702927affff"
class="code hl_enumvalue">Mode::Width</a>:

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span> maxWidth =
qMax(maxWidth, item-\>implicitWidth());

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>
<span class="keywordflow">case</span> <a
href="classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667ba2ecfb25380e83bde2a3c8aea9e757c82"
class="code hl_enumvalue">Mode::Height</a>:

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> maxHeight =
qMax(maxHeight, item-\>implicitHeight());

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>
<span class="keywordflow">case</span> <a
href="classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667baefa06dec7e4643b249fbdb03435f530f"
class="code hl_enumvalue">Mode::Both</a>:

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span> maxWidth =
qMax(maxWidth, item-\>implicitWidth());

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> maxHeight =
qMax(maxHeight, item-\>implicitHeight());

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>
<span class="keywordflow">case</span> Mode::None:

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span> }

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> }

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
<span class="keyword">auto</span> &item : std::as_const(m_items)) {

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
<span class="keywordflow">if</span> (item ==
<span class="keyword">nullptr</span>) {

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
<span class="keywordflow">continue</span>;

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span> }

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
<span class="keywordflow">if</span> (!qmlEngine(item) \|\|
!qmlContext(item)) {

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
<span class="keywordflow">continue</span>;

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span> }

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>
<span class="keywordflow">switch</span> (m_mode) {

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
<span class="keywordflow">case</span> <a
href="classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667baf345fb3a0275a7870d577702927affff"
class="code hl_enumvalue">Mode::Width</a>:

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
QQmlProperty(item,
QStringLiteral(<span class="stringliteral">"Layout.preferredWidth"</span>),
qmlContext(item)).write(maxWidth);

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>
<span class="keywordflow">case</span> <a
href="classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667ba2ecfb25380e83bde2a3c8aea9e757c82"
class="code hl_enumvalue">Mode::Height</a>:

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>
QQmlProperty(item,
QStringLiteral(<span class="stringliteral">"Layout.preferredHeight"</span>),
qmlContext(item)).write(maxHeight);

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>
<span class="keywordflow">case</span> <a
href="classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667baefa06dec7e4643b249fbdb03435f530f"
class="code hl_enumvalue">Mode::Both</a>:

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>
QQmlProperty(item,
QStringLiteral(<span class="stringliteral">"Layout.preferredWidth"</span>),
qmlContext(item)).write(maxWidth);

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>
QQmlProperty(item,
QStringLiteral(<span class="stringliteral">"Layout.preferredHeight"</span>),
qmlContext(item)).write(maxHeight);

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>
<span class="keywordflow">case</span> Mode::None:

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span> }

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span> }

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>}

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="preprocessor">\#include
"moc_sizegroup.cpp"</span>

</div>

<div id="aclassSizeGroup_html_a3e27e313b6d0fccfd6b485d53148d396"
class="ttc">

<div class="ttname">

[SizeGroup::relayout](classSizeGroup.html#a3e27e313b6d0fccfd6b485d53148d396)

</div>

<div class="ttdeci">

Q_INVOKABLE void relayout()

</div>

<div class="ttdef">

**Definition** [sizegroup.cpp:60](#l00060)

</div>

</div>

<div id="aclassSizeGroup_html_a5b7b8ce628ce17d6ca72ad9d6e8b410b"
class="ttc">

<div class="ttname">

[SizeGroup::items](classSizeGroup.html#a5b7b8ce628ce17d6ca72ad9d6e8b410b)

</div>

<div class="ttdeci">

QQmlListProperty\< QQuickItem \> items

</div>

<div class="ttdef">

**Definition** [sizegroup.h:64](sizegroup_8h_source.html#l00064)

</div>

</div>

<div id="aclassSizeGroup_html_ada52813c7f2876a7d6b36e4ff162667ba2ecfb25380e83bde2a3c8aea9e757c82"
class="ttc">

<div class="ttname">

[SizeGroup::Height](classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667ba2ecfb25380e83bde2a3c8aea9e757c82)

</div>

<div class="ttdeci">

@ Height

</div>

<div class="ttdoc">

SizeGroup syncs item widths.

</div>

<div class="ttdef">

**Definition** [sizegroup.h:33](sizegroup_8h_source.html#l00033)

</div>

</div>

<div id="aclassSizeGroup_html_ada52813c7f2876a7d6b36e4ff162667baefa06dec7e4643b249fbdb03435f530f"
class="ttc">

<div class="ttname">

[SizeGroup::Both](classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667baefa06dec7e4643b249fbdb03435f530f)

</div>

<div class="ttdeci">

@ Both

</div>

<div class="ttdoc">

SizeGroup syncs item heights.

</div>

<div class="ttdef">

**Definition** [sizegroup.h:34](sizegroup_8h_source.html#l00034)

</div>

</div>

<div id="aclassSizeGroup_html_ada52813c7f2876a7d6b36e4ff162667baf345fb3a0275a7870d577702927affff"
class="ttc">

<div class="ttname">

[SizeGroup::Width](classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667baf345fb3a0275a7870d577702927affff)

</div>

<div class="ttdeci">

@ Width

</div>

<div class="ttdoc">

SizeGroup does nothing.

</div>

<div class="ttdef">

**Definition** [sizegroup.h:32](sizegroup_8h_source.html#l00032)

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
