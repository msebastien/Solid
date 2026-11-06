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

nameutils.cpp

</div>

</div>

</div>

<div class="contents">

<div class="fragment">

<div class="line">

<span id="l00001"></span><span class="lineno">
1</span><span class="comment">// SPDX-FileCopyrightText: 2020 Carson
Black \<uhhadd@gmail.com\></span>

</div>

<div class="line">

<span id="l00002"></span><span class="lineno">
2</span><span class="comment">// SPDX-FileCopyrightText: 2026 Marco
Martin \<mart@kde.org\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment">//</span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="comment">// SPDX-License-Identifier:
LGPL-2.0-or-later</span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno"> 5</span>

</div>

<div class="line">

<span id="l00006"></span><span class="lineno">
6</span><span class="preprocessor">\#include "nameutils.h"</span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno">
7</span><span class="preprocessor">\#include \<QDebug\></span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#include \<QMap\></span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include
\<QTextBoundaryFinder\></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QVector\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include \<array\></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="keywordtype">bool</span>
contains(<span class="keyword">const</span> QString &str, QChar::Script
s)

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>{

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
rune : str) {

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>
<span class="keywordflow">if</span> (rune.script() == s) {

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>
<span class="keywordflow">return</span>
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span> }

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span> }

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>}

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>

</div>

<div id="foldopen00024" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00024"></span><span class="lineno">
<a href="classNameUtils.html#a25ab8300c651c52c9dc4f495db258be6"
class="line">24</a></span>QString
<a href="classNameUtils.html#a25ab8300c651c52c9dc4f495db258be6"
class="code hl_function">NameUtils::initialsFromString</a>(<span class="keyword">const</span>
QString &<span class="keywordtype">string</span>)

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>{

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>
<span class="comment">// "" -\> ""</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span> QString
normalized = <span class="keywordtype">string</span>.trimmed();

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>
<span class="keywordflow">if</span> (normalized.isEmpty()) {

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>
<span class="keywordflow">return</span> {};

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> }

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> normalized =
<span class="keywordtype">string</span>.normalized(QString::NormalizationForm_D);

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>
<span class="keywordflow">if</span>
(normalized.startsWith(QLatin1Char(<span class="charliteral">'#'</span>))
\|\|
normalized.startsWith(QLatin1Char(<span class="charliteral">'@'</span>)))
{

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>
normalized.remove(0, 1);

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> }

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
<span class="comment">// Names written with Han and Hangul characters
generally can be initialised by taking the</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>
<span class="comment">// first character</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>
<span class="keywordflow">if</span> (contains(normalized,
QChar::Script_Han) \|\| contains(normalized, QChar::Script_Hangul)) {

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
<span class="keywordflow">return</span> normalized.at(0);

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> }

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
<span class="comment">// "FirstName Name Name LastName"</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> normalized =
normalized.trimmed();

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
<span class="comment">// Remove stuff inside parantheses</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> normalized =
normalized.split(QLatin1Char(<span class="charliteral">'('</span>))\[0\];

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
<span class="keywordflow">if</span> (normalized.isEmpty()) {

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
<span class="keywordflow">return</span> {};

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span> }

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>
<span class="keywordflow">if</span>
(normalized.contains(QLatin1Char(<span class="charliteral">' '</span>)))
{

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
<span class="comment">// "FirstName Name Name LastName" -\> "FirstName"
"Name" "Name" "LastName"</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="preprocessor">\#if QT_VERSION \>=
QT_VERSION_CHECK(6, 0, 0)</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
split =
QStringView(normalized).split(QLatin1Char(<span class="charliteral">'
'</span>));

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="preprocessor">\#else</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
split = normalized.splitRef(QLatin1Char(<span class="charliteral">'
'</span>));

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="preprocessor">\#endif</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
<span class="comment">// "FirstName"</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>
<span class="keyword">auto</span> first = split.first();

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>
<span class="comment">// "LastName"</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>
<span class="keyword">auto</span> last = split.last();

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>
<span class="keywordflow">if</span> (first.isEmpty()) {

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
<span class="comment">// "" "LastName" -\> "L"</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>
<span class="keywordflow">return</span> QString(last.front()).toUpper();

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> }

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>
<span class="keywordflow">if</span> (last.isEmpty()) {

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>
<span class="comment">// "FirstName" "" -\> "F"</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>
<span class="keywordflow">return</span>
QString(first.front()).toUpper();

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> }

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>
<span class="comment">// "FirstName" "LastName" -\> "FL"</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>
<span class="keywordflow">return</span> (QString(first.front()) +
last.front()).toUpper();

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>
<span class="comment">// "OneName"</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>
<span class="comment">// "OneName" -\> "O"</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>
<span class="keywordflow">return</span>
QString(normalized.front()).toUpper();

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> }

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>}

</div>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment">/\* clang-format off \*/</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment">// TODO: a way to get the colors from the
theme</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="keyword">const</span> QList\<QColor\> c_colors = {

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>
QColor(0xe93a9a),

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>
QColor(0xe93d58),

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
QColor(0xe9643a),

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>
QColor(0xef973c),

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>
QColor(0xe8cb2d),

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>
QColor(0xb6e521),

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>
QColor(0x3dd425),

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>
QColor(0x00d485),

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>
QColor(0x00d3b8),

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>
QColor(0x3daee9),

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>
QColor(0xb875dc),

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>
QColor(0x926ee4),

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>};

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment">/\* clang-format on \*/</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>

</div>

<div id="foldopen00101" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00101"></span><span class="lineno">
<a href="classNameUtils.html#a164cfa03a839f4ff1f2bc4c1c0628ac5"
class="line">101</a></span><span class="keyword">auto</span>
<a href="classNameUtils.html#a164cfa03a839f4ff1f2bc4c1c0628ac5"
class="code hl_function">NameUtils::colorsFromString</a>(<span class="keyword">const</span>
QString &<span class="keywordtype">string</span>) -\> QColor

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>{

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>
<span class="comment">// We use a hash to get a "random" number that's
always the same for</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
<span class="comment">// a given string.</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
<span class="keyword">auto</span> hash =
qHash(<span class="keywordtype">string</span>);

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>
<span class="comment">// hash modulo the length of the colors list minus
one will always get us a valid</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
<span class="comment">// index</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
colors = c_colors;

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
<span class="keyword">auto</span> index = hash % (colors.length() - 1);

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>
<span class="comment">// return a colour</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>
<span class="keywordflow">return</span> colors\[index\];

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>}

</div>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>

</div>

<div id="foldopen00114" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00114"></span><span class="lineno">
<a href="classNameUtils.html#abe70c1c0d4e910909e7336bb6a11a776"
class="line">114</a></span><span class="keyword">auto</span>
<a href="classNameUtils.html#abe70c1c0d4e910909e7336bb6a11a776"
class="code hl_function">NameUtils::isStringUnsuitableForInitials</a>(<span class="keyword">const</span>
QString &<span class="keywordtype">string</span>) -\>
<span class="keywordtype">bool</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>{

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>
<span class="keywordflow">if</span>
(<span class="keywordtype">string</span>.isEmpty()) {

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>
<span class="keywordflow">return</span>
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span> }

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>
<span class="keywordtype">bool</span> isNumber;

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>
<span class="keywordtype">string</span>.toFloat(&isNumber);

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>
<span class="keywordflow">if</span> (isNumber) {

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>
<span class="keywordflow">return</span>
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span> }

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>
<span class="keyword">static</span> <span class="keyword">const</span>
std::array\<QChar::Script, 6\> allowedScripts{QChar::Script_Common,

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>
QChar::Script_Inherited,

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
QChar::Script_Latin,

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>
QChar::Script_Han,

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>
QChar::Script_Hangul,

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>
QChar::Script_Cyrillic};

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>
<span class="keywordtype">bool</span> isAllowedScript =
std::any_of(<span class="keywordtype">string</span>.cbegin(),
<span class="keywordtype">string</span>.cend(),
\[\](<span class="keyword">const</span> QChar &character) {

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>
<span class="keywordflow">return</span>
std::find(allowedScripts.begin(), allowedScripts.end(),
character.script()) != allowedScripts.end();

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span> });

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>
<span class="keywordflow">return</span> !isAllowedScript;

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>}

</div>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
140</span><span class="preprocessor">\#include
"moc_nameutils.cpp"</span>

</div>

<div id="aclassNameUtils_html_a164cfa03a839f4ff1f2bc4c1c0628ac5"
class="ttc">

<div class="ttname">

[NameUtils::colorsFromString](classNameUtils.html#a164cfa03a839f4ff1f2bc4c1c0628ac5)

</div>

<div class="ttdeci">

Q_INVOKABLE QColor colorsFromString(const QString &name)

</div>

<div class="ttdef">

**Definition** [nameutils.cpp:101](#l00101)

</div>

</div>

<div id="aclassNameUtils_html_a25ab8300c651c52c9dc4f495db258be6"
class="ttc">

<div class="ttname">

[NameUtils::initialsFromString](classNameUtils.html#a25ab8300c651c52c9dc4f495db258be6)

</div>

<div class="ttdeci">

Q_INVOKABLE QString initialsFromString(const QString &name)

</div>

<div class="ttdef">

**Definition** [nameutils.cpp:24](#l00024)

</div>

</div>

<div id="aclassNameUtils_html_abe70c1c0d4e910909e7336bb6a11a776"
class="ttc">

<div class="ttname">

[NameUtils::isStringUnsuitableForInitials](classNameUtils.html#abe70c1c0d4e910909e7336bb6a11a776)

</div>

<div class="ttdeci">

Q_INVOKABLE bool isStringUnsuitableForInitials(const QString &name)

</div>

<div class="ttdef">

**Definition** [nameutils.cpp:114](#l00114)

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
