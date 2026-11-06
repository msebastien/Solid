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

mnemonicattached.cpp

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
7</span><span class="preprocessor">\#include "mnemonicattached.h"</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#include \<QDebug\></span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include \<QGuiApplication\></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QQuickItem\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include
\<QQuickRenderControl\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include
\<QRegularExpression\></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="preprocessor">\#include \<QWindow\></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span>QHash\<QKeySequence, MnemonicAttached \*\>
MnemonicAttached::s_sequenceToObject = QHash\<QKeySequence,
MnemonicAttached \*\>();

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment">// If pos points to alphanumeric X in
"...(X)...", which is preceded or</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment">// followed only by non-alphanumerics,
then "(X)" gets removed.</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="keyword">static</span> QString
removeReducedCJKAccMark(<span class="keyword">const</span> QString
&label, <span class="keywordtype">int</span> pos)

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>{

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>
<span class="comment">/\* clang-format off \*/</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>
<span class="keywordflow">if</span> (pos \> 0 && pos + 1 \<
label.length()

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span> && label\[pos -
1\] == QLatin1Char(<span class="charliteral">'('</span>)

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span> && label\[pos +
1\] == QLatin1Char(<span class="charliteral">')'</span>)

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> &&
label\[pos\].isLetterOrNumber()) { <span class="comment">/\*
clang-format on \*/</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>
<span class="comment">// Check if at start or end, ignoring
non-alphanumerics.</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>
<span class="keywordtype">int</span> len = label.length();

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>
<span class="keywordtype">int</span> p1 = pos - 2;

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>
<span class="keywordflow">while</span> (p1 \>= 0 &&
!label\[p1\].isLetterOrNumber()) {

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> --p1;

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> }

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> ++p1;

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>
<span class="keywordtype">int</span> p2 = pos + 2;

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>
<span class="keywordflow">while</span> (p2 \< len &&
!label\[p2\].isLetterOrNumber()) {

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> ++p2;

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> }

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> --p2;

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>
<span class="keyword">const</span> QStringView strView(label);

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>
<span class="keywordflow">if</span> (p1 == 0) {

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
<span class="keywordflow">return</span> strView.left(pos - 1) +
strView.mid(p2 + 1);

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (p2 + 1 == len) {

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>
<span class="keywordflow">return</span> strView.left(p1) +
strView.mid(pos + 2);

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> }

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> }

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>
<span class="keywordflow">return</span> label;

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>}

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="keyword">static</span> QString
removeAcceleratorMarker(<span class="keyword">const</span> QString
&label\_)

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>{

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> QString label =
label\_;

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>
<span class="keywordtype">int</span> p = 0;

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>
<span class="keywordtype">bool</span> accmarkRemoved =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
<span class="keywordflow">while</span>
(<span class="keyword">true</span>) {

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> p =
label.indexOf(QLatin1Char(<span class="charliteral">'&'</span>), p);

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
<span class="keywordflow">if</span> (p \< 0 \|\| p + 1 ==
label.length()) {

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> }

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>
<span class="keywordflow">if</span> (label.at(p + 1).isLetterOrNumber())
{

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
<span class="comment">// Valid accelerator.</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>
<span class="keyword">const</span> QStringView sv(label);

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span> label =
sv.left(p) + sv.mid(p + 1);

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>
<span class="comment">// May have been an accelerator in CJK-style
"(&X)"</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
<span class="comment">// at the start or end of text.</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> label =
removeReducedCJKAccMark(label, p);

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> accmarkRemoved
= <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (label.at(p + 1) ==
QLatin1Char(<span class="charliteral">'&'</span>)) {

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>
<span class="comment">// Escaped accelerator marker.</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>
<span class="keyword">const</span> QStringView sv(label);

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span> label =
sv.left(p) + sv.mid(p + 1);

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> }

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> ++p;

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> }

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>
<span class="comment">// If no marker was removed, and there are CJK
characters in the label,</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>
<span class="comment">// also try to remove reduced CJK marker --
something may have removed</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>
<span class="comment">// ampersand beforehand.</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>
<span class="keywordflow">if</span> (!accmarkRemoved) {

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
<span class="keywordtype">bool</span> hasCJK =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
QChar c : std::as_const(label)) {

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>
<span class="keywordflow">if</span> (c.unicode() \>= 0x2e00) {
<span class="comment">// rough, but should be sufficient</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> hasCJK =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span> }

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> }

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>
<span class="keywordflow">if</span> (hasCJK) {

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> p = 0;

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>
<span class="keywordflow">while</span>
(<span class="keyword">true</span>) {

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> p =
label.indexOf(QLatin1Char(<span class="charliteral">'('</span>), p);

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>
<span class="keywordflow">if</span> (p \< 0) {

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span> }

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span> label =
removeReducedCJKAccMark(label, p + 1);

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> ++p;

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span> }

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> }

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span> }

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
<span class="keywordflow">return</span> label;

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>}

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="keyword">class </span>MnemonicEventFilter :
<span class="keyword">public</span> QObject

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>{

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span> Q_OBJECT

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>
<span class="keyword">static</span> MnemonicEventFilter &instance()

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span> {

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
<span class="keyword">static</span> MnemonicEventFilter s_instance;

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>
<span class="keywordflow">return</span> s_instance;

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> }

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>
<span class="keywordtype">bool</span> eventFilter(QObject \*watched,
QEvent \*event)<span class="keyword"> override</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="keyword"> </span>{

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>
Q_UNUSED(watched);

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>
<span class="keywordflow">if</span> (event-\>type() == QEvent::KeyPress)
{

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span> QKeyEvent \*ke
= <span class="keyword">static_cast\<</span>QKeyEvent
\*<span class="keyword">\></span>(event);

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>
<span class="keywordflow">if</span> (ke-\>key() == Qt::Key_Alt) {

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span> m_altPressed =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span> Q_EMIT
altPressed();

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span> }

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (event-\>type() ==
QEvent::KeyRelease) {

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span> QKeyEvent \*ke
= <span class="keyword">static_cast\<</span>QKeyEvent
\*<span class="keyword">\></span>(event);

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>
<span class="keywordflow">if</span> (ke-\>key() == Qt::Key_Alt) {

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span> m_altPressed =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span> Q_EMIT
altReleased();

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span> }

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (event-\>type() ==
QEvent::ApplicationStateChange) {

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>
<span class="keywordflow">if</span> (m_altPressed) {

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span> m_altPressed =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span> Q_EMIT
altReleased();

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span> }

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span> }

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span> }

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>Q_SIGNALS:

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span>
<span class="keywordtype">void</span> altPressed();

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>
<span class="keywordtype">void</span> altReleased();

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
148</span><span class="keyword">private</span>:

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span>
MnemonicEventFilter()

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span> :
QObject(nullptr)

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span> {

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>
qGuiApp-\>installEventFilter(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span> }

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>
<span class="keywordtype">bool</span> m_altPressed =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>};

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno">
158</span>MnemonicAttached::MnemonicAttached(QObject \*parent)

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span> :
QObject(parent)

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>{

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>
connect(&MnemonicEventFilter::instance(),
&MnemonicEventFilter::altPressed, <span class="keyword">this</span>,
&MnemonicAttached::onAltPressed);

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span>
connect(&MnemonicEventFilter::instance(),
&MnemonicEventFilter::altReleased, <span class="keyword">this</span>,
&MnemonicAttached::onAltReleased);

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>}

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno">
165</span>MnemonicAttached::~MnemonicAttached()

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>{

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>
s_sequenceToObject.remove(m_sequence);

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>}

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>QWindow
\*MnemonicAttached::window()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno">
171</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span>
<span class="keywordflow">if</span> (<span class="keyword">auto</span>
\*parentItem = qobject_cast\<QQuickItem \*\>(parent())) {

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>
<span class="keywordflow">if</span> (<span class="keyword">auto</span>
\*window = parentItem-\>window()) {

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>
<span class="keywordflow">if</span> (<span class="keyword">auto</span>
\*renderWindow = QQuickRenderControl::renderWindowFor(window)) {

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span>
<span class="keywordflow">return</span> renderWindow;

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span> }

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span>
<span class="keywordflow">return</span> window;

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span> }

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span> }

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>}

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span>

</div>

<div class="line">

<span id="l00185"></span><span class="lineno">
185</span><span class="keywordtype">void</span>
MnemonicAttached::onAltPressed()

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span>{

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span>
<span class="keywordflow">if</span> (m_active \|\| !m_enabled \|\|
m_richTextLabel.isEmpty()) {

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span> }

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span>

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span>
<span class="keyword">auto</span> \*win = window();

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span>
<span class="keywordflow">if</span> (!win \|\| !win-\>isActive()) {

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

<span id="l00196"></span><span class="lineno"> 196</span>
m_actualRichTextLabel = m_richTextLabel;

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span> Q_EMIT
richTextLabelChanged();

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span> m_active =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span> Q_EMIT
activeChanged();

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>}

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span>

</div>

<div class="line">

<span id="l00202"></span><span class="lineno">
202</span><span class="keywordtype">void</span>
MnemonicAttached::onAltReleased()

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span>{

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span>
<span class="keywordflow">if</span> (!m_active \|\|
m_richTextLabel.isEmpty()) {

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span> }

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span>

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span>
<span class="comment">// Disabling menmonics again is always fine, e.g.
on window deactivation,</span>

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span>
<span class="comment">// don't check for enabled or window is active
here.</span>

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span>

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span>
m_actualRichTextLabel = removeAcceleratorMarker(m_label);

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span> Q_EMIT
richTextLabelChanged();

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span> m_active =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span> Q_EMIT
activeChanged();

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span>}

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span>

</div>

<div class="line">

<span id="l00217"></span><span class="lineno">
217</span><span class="comment">// Algorithm adapted from
KAccelString</span>

</div>

<div class="line">

<span id="l00218"></span><span class="lineno">
218</span><span class="keywordtype">void</span>
MnemonicAttached::calculateWeights()

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span>{

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span>
m_weights.clear();

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span>
<span class="keywordtype">int</span> pos = 0;

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span>
<span class="keywordtype">bool</span> start_character =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span>
<span class="keywordtype">bool</span> wanted_character =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span>

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>
<span class="keywordflow">while</span> (pos \< m_label.length()) {

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span> QChar c =
m_label\[pos\];

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span>

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span>
<span class="comment">// skip non typeable characters</span>

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span>
<span class="keywordflow">if</span> (!c.isLetterOrNumber() && c !=
QLatin1Char(<span class="charliteral">'&'</span>)) {

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span>
start_character = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span> ++pos;

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span>
<span class="keywordflow">continue</span>;

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span> }

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span>

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span>
<span class="keywordtype">int</span> weight = 1;

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span>

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span>
<span class="comment">// add special weight to first character</span>

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span>
<span class="keywordflow">if</span> (pos == 0) {

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span> weight +=
FIRST_CHARACTER_EXTRA_WEIGHT;

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span>
<span class="comment">// add weight to word beginnings</span>

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (start_character) {

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span> weight +=
WORD_BEGINNING_EXTRA_WEIGHT;

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span>
start_character = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span> }

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span>
<span class="comment">// add weight to characters that have an &
beforehand</span>

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span>
<span class="keywordflow">if</span> (wanted_character) {

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span> weight +=
WANTED_ACCEL_EXTRA_WEIGHT;

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span>
wanted_character = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span> }

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span>

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span>
<span class="comment">// add decreasing weight to left characters</span>

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span>
<span class="keywordflow">if</span> (pos \< 50) {

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span> weight +=
(50 - pos);

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span> }

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span>

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span>
<span class="comment">// try to preserve the wanted accelerators</span>

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span>
<span class="comment">/\* clang-format off \*/</span>

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span>
<span class="keywordflow">if</span> (c ==
QLatin1Char(<span class="charliteral">'&'</span>)

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span> && (pos !=
m_label.length() - 1

</div>

<div class="line">

<span id="l00262"></span><span class="lineno"> 262</span> &&
m_label\[pos + 1\] != QLatin1Char(<span class="charliteral">'&'</span>)

</div>

<div class="line">

<span id="l00263"></span><span class="lineno"> 263</span> &&
m_label\[pos + 1\].isLetterOrNumber())) { <span class="comment">/\*
clang-format on \*/</span>

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span>
wanted_character = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span> ++pos;

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span>
<span class="keywordflow">continue</span>;

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span> }

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span>

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span>
<span class="keywordflow">while</span> (m_weights.contains(weight)) {

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span> ++weight;

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span> }

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span>

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span>
<span class="keywordflow">if</span> (c !=
QLatin1Char(<span class="charliteral">'&'</span>)) {

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span>
m_weights\[weight\] = c;

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span> }

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span>

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span> ++pos;

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span> }

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span>

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span>
<span class="comment">// update our maximum weight</span>

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span>
<span class="keywordflow">if</span> (m_weights.isEmpty()) {

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span> m_weight =
m_baseWeight;

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span> m_weight =
m_baseWeight + (std::prev(m_weights.cend())).key();

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span> }

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span>}

</div>

<div class="line">

<span id="l00287"></span><span class="lineno"> 287</span>

</div>

<div class="line">

<span id="l00288"></span><span class="lineno">
288</span><span class="keywordtype">void</span>
MnemonicAttached::updateSequence()

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> 289</span>{

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span>
<span class="keyword">const</span> QKeySequence oldSequence =
m_sequence;

</div>

<div class="line">

<span id="l00291"></span><span class="lineno"> 291</span>

</div>

<div class="line">

<span id="l00292"></span><span class="lineno"> 292</span>
<span class="keywordflow">if</span> (!m_sequence.isEmpty()) {

</div>

<div class="line">

<span id="l00293"></span><span class="lineno"> 293</span>
s_sequenceToObject.remove(m_sequence);

</div>

<div class="line">

<span id="l00294"></span><span class="lineno"> 294</span> m_sequence =
{};

</div>

<div class="line">

<span id="l00295"></span><span class="lineno"> 295</span> }

</div>

<div class="line">

<span id="l00296"></span><span class="lineno"> 296</span>

</div>

<div class="line">

<span id="l00297"></span><span class="lineno"> 297</span>
calculateWeights();

</div>

<div class="line">

<span id="l00298"></span><span class="lineno"> 298</span>

</div>

<div class="line">

<span id="l00299"></span><span class="lineno"> 299</span>
<span class="comment">// Preserve strings like "One & Two" where & is
not an accelerator escape</span>

</div>

<div class="line">

<span id="l00300"></span><span class="lineno"> 300</span>
<span class="keyword">const</span> QString text =
<a href="classMnemonicAttached.html#a7a18d6656a78578cab6f5d5e7b217a52"
class="code hl_property">label</a>().replace(QStringLiteral(<span class="stringliteral">"&
"</span>), QStringLiteral(<span class="stringliteral">"&& "</span>));

</div>

<div class="line">

<span id="l00301"></span><span class="lineno"> 301</span>
m_actualRichTextLabel = removeAcceleratorMarker(text);

</div>

<div class="line">

<span id="l00302"></span><span class="lineno"> 302</span>

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> 303</span>
<span class="keywordflow">if</span> (!m_enabled) {

</div>

<div class="line">

<span id="l00304"></span><span class="lineno"> 304</span>
<span class="comment">// was the label already completely plain text?
try to limit signal emission</span>

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span>
<span class="keywordflow">if</span> (m_mnemonicLabel !=
m_actualRichTextLabel) {

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span>
m_mnemonicLabel = m_actualRichTextLabel;

</div>

<div class="line">

<span id="l00307"></span><span class="lineno"> 307</span> Q_EMIT
mnemonicLabelChanged();

</div>

<div class="line">

<span id="l00308"></span><span class="lineno"> 308</span> Q_EMIT
richTextLabelChanged();

</div>

<div class="line">

<span id="l00309"></span><span class="lineno"> 309</span> }

</div>

<div class="line">

<span id="l00310"></span><span class="lineno"> 310</span>

</div>

<div class="line">

<span id="l00311"></span><span class="lineno"> 311</span>
<span class="keywordflow">if</span> (m_sequence != oldSequence) {

</div>

<div class="line">

<span id="l00312"></span><span class="lineno"> 312</span> Q_EMIT
sequenceChanged();

</div>

<div class="line">

<span id="l00313"></span><span class="lineno"> 313</span> }

</div>

<div class="line">

<span id="l00314"></span><span class="lineno"> 314</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00315"></span><span class="lineno"> 315</span> }

</div>

<div class="line">

<span id="l00316"></span><span class="lineno"> 316</span>

</div>

<div class="line">

<span id="l00317"></span><span class="lineno"> 317</span>
m_mnemonicLabel = text;

</div>

<div class="line">

<span id="l00318"></span><span class="lineno"> 318</span>
m_mnemonicLabel.replace(QRegularExpression(QLatin1String(<span class="stringliteral">"\\&(\[^\\&\])"</span>)),
QStringLiteral(<span class="stringliteral">"\\1"</span>));

</div>

<div class="line">

<span id="l00319"></span><span class="lineno"> 319</span>

</div>

<div class="line">

<span id="l00320"></span><span class="lineno"> 320</span>
<span class="keywordflow">if</span> (!m_weights.isEmpty()) {

</div>

<div class="line">

<span id="l00321"></span><span class="lineno"> 321</span> QMap\<int,
QChar\>::const_iterator i = m_weights.constEnd();

</div>

<div class="line">

<span id="l00322"></span><span class="lineno"> 322</span>
<span class="keywordflow">do</span> {

</div>

<div class="line">

<span id="l00323"></span><span class="lineno"> 323</span> --i;

</div>

<div class="line">

<span id="l00324"></span><span class="lineno"> 324</span> QChar c =
i.value();

</div>

<div class="line">

<span id="l00325"></span><span class="lineno"> 325</span>

</div>

<div class="line">

<span id="l00326"></span><span class="lineno"> 326</span> QKeySequence
ks(QStringLiteral(<span class="stringliteral">"Alt+"</span>) % c);

</div>

<div class="line">

<span id="l00327"></span><span class="lineno"> 327</span>
MnemonicAttached \*otherMa = s_sequenceToObject.value(ks);

</div>

<div class="line">

<span id="l00328"></span><span class="lineno"> 328</span>
Q_ASSERT(otherMa != <span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00329"></span><span class="lineno"> 329</span>
<span class="keywordflow">if</span> (!otherMa \|\| otherMa-\>m_weight \<
m_weight) {

</div>

<div class="line">

<span id="l00330"></span><span class="lineno"> 330</span>
<span class="comment">// the old shortcut is less valuable than the
current: remove it</span>

</div>

<div class="line">

<span id="l00331"></span><span class="lineno"> 331</span>
<span class="keywordflow">if</span> (otherMa) {

</div>

<div class="line">

<span id="l00332"></span><span class="lineno"> 332</span>
s_sequenceToObject.remove(otherMa-\><a href="classMnemonicAttached.html#af269db885c8e96980af8b92b47ebcedd"
class="code hl_property">sequence</a>());

</div>

<div class="line">

<span id="l00333"></span><span class="lineno"> 333</span>
otherMa-\>m_sequence = {};

</div>

<div class="line">

<span id="l00334"></span><span class="lineno"> 334</span> }

</div>

<div class="line">

<span id="l00335"></span><span class="lineno"> 335</span>

</div>

<div class="line">

<span id="l00336"></span><span class="lineno"> 336</span>
s_sequenceToObject\[ks\] = <span class="keyword">this</span>;

</div>

<div class="line">

<span id="l00337"></span><span class="lineno"> 337</span> m_sequence =
ks;

</div>

<div class="line">

<span id="l00338"></span><span class="lineno"> 338</span>
m_richTextLabel = text;

</div>

<div class="line">

<span id="l00339"></span><span class="lineno"> 339</span>
m_richTextLabel.replace(QRegularExpression(QLatin1String(<span class="stringliteral">"\\&(\[^\\&\])"</span>)),
QStringLiteral(<span class="stringliteral">"\\1"</span>));

</div>

<div class="line">

<span id="l00340"></span><span class="lineno"> 340</span>
m_mnemonicLabel = text;

</div>

<div class="line">

<span id="l00341"></span><span class="lineno"> 341</span>
<span class="keyword">const</span> <span class="keywordtype">int</span>
mnemonicPos = m_mnemonicLabel.indexOf(c);

</div>

<div class="line">

<span id="l00342"></span><span class="lineno"> 342</span>

</div>

<div class="line">

<span id="l00343"></span><span class="lineno"> 343</span>
<span class="keywordflow">if</span> (mnemonicPos \> -1 && (mnemonicPos
== 0 \|\| m_mnemonicLabel\[mnemonicPos - 1\] !=
QLatin1Char(<span class="charliteral">'&'</span>))) {

</div>

<div class="line">

<span id="l00344"></span><span class="lineno"> 344</span>
m_mnemonicLabel.replace(mnemonicPos, 1,
QStringLiteral(<span class="stringliteral">"&"</span>) % c);

</div>

<div class="line">

<span id="l00345"></span><span class="lineno"> 345</span> }

</div>

<div class="line">

<span id="l00346"></span><span class="lineno"> 346</span>

</div>

<div class="line">

<span id="l00347"></span><span class="lineno"> 347</span>
<span class="keyword">const</span> <span class="keywordtype">int</span>
richTextPos = m_richTextLabel.indexOf(c);

</div>

<div class="line">

<span id="l00348"></span><span class="lineno"> 348</span>
<span class="keywordflow">if</span> (richTextPos \> -1) {

</div>

<div class="line">

<span id="l00349"></span><span class="lineno"> 349</span>
m_richTextLabel.replace(richTextPos, 1,
QLatin1String(<span class="stringliteral">"\<u\>"</span>) % c %
QLatin1String(<span class="stringliteral">"\</u\>"</span>));

</div>

<div class="line">

<span id="l00350"></span><span class="lineno"> 350</span> }

</div>

<div class="line">

<span id="l00351"></span><span class="lineno"> 351</span>

</div>

<div class="line">

<span id="l00352"></span><span class="lineno"> 352</span>
<span class="comment">// remap the sequence of the previous
shortcut</span>

</div>

<div class="line">

<span id="l00353"></span><span class="lineno"> 353</span>
<span class="keywordflow">if</span> (otherMa) {

</div>

<div class="line">

<span id="l00354"></span><span class="lineno"> 354</span>
otherMa-\>updateSequence();

</div>

<div class="line">

<span id="l00355"></span><span class="lineno"> 355</span> }

</div>

<div class="line">

<span id="l00356"></span><span class="lineno"> 356</span>

</div>

<div class="line">

<span id="l00357"></span><span class="lineno"> 357</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00358"></span><span class="lineno"> 358</span> }

</div>

<div class="line">

<span id="l00359"></span><span class="lineno"> 359</span> }
<span class="keywordflow">while</span> (i != m_weights.constBegin());

</div>

<div class="line">

<span id="l00360"></span><span class="lineno"> 360</span> }

</div>

<div class="line">

<span id="l00361"></span><span class="lineno"> 361</span>

</div>

<div class="line">

<span id="l00362"></span><span class="lineno"> 362</span>
<span class="keywordflow">if</span> (m_sequence != oldSequence) {

</div>

<div class="line">

<span id="l00363"></span><span class="lineno"> 363</span> Q_EMIT
sequenceChanged();

</div>

<div class="line">

<span id="l00364"></span><span class="lineno"> 364</span> }

</div>

<div class="line">

<span id="l00365"></span><span class="lineno"> 365</span>

</div>

<div class="line">

<span id="l00366"></span><span class="lineno"> 366</span> Q_EMIT
richTextLabelChanged();

</div>

<div class="line">

<span id="l00367"></span><span class="lineno"> 367</span> Q_EMIT
mnemonicLabelChanged();

</div>

<div class="line">

<span id="l00368"></span><span class="lineno"> 368</span>}

</div>

<div class="line">

<span id="l00369"></span><span class="lineno"> 369</span>

</div>

<div class="line">

<span id="l00370"></span><span class="lineno">
370</span><span class="keywordtype">void</span>
MnemonicAttached::setLabel(<span class="keyword">const</span> QString
&text)

</div>

<div class="line">

<span id="l00371"></span><span class="lineno"> 371</span>{

</div>

<div class="line">

<span id="l00372"></span><span class="lineno"> 372</span>
<span class="keywordflow">if</span> (m_label == text) {

</div>

<div class="line">

<span id="l00373"></span><span class="lineno"> 373</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00374"></span><span class="lineno"> 374</span> }

</div>

<div class="line">

<span id="l00375"></span><span class="lineno"> 375</span>

</div>

<div class="line">

<span id="l00376"></span><span class="lineno"> 376</span> m_label =
text;

</div>

<div class="line">

<span id="l00377"></span><span class="lineno"> 377</span>
updateSequence();

</div>

<div class="line">

<span id="l00378"></span><span class="lineno"> 378</span> Q_EMIT
labelChanged();

</div>

<div class="line">

<span id="l00379"></span><span class="lineno"> 379</span> Q_EMIT
plainTextLabelChanged();

</div>

<div class="line">

<span id="l00380"></span><span class="lineno"> 380</span>}

</div>

<div class="line">

<span id="l00381"></span><span class="lineno"> 381</span>

</div>

<div class="line">

<span id="l00382"></span><span class="lineno"> 382</span>QString
<a href="classMnemonicAttached.html#a155d6b3af5b93c12eb58b1173c4f6c0f"
class="code hl_property">MnemonicAttached::richTextLabel</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00383"></span><span class="lineno">
383</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00384"></span><span class="lineno"> 384</span>
<span class="keywordflow">if</span> (!m_actualRichTextLabel.isEmpty()) {

</div>

<div class="line">

<span id="l00385"></span><span class="lineno"> 385</span>
<span class="keywordflow">return</span> m_actualRichTextLabel;

</div>

<div class="line">

<span id="l00386"></span><span class="lineno"> 386</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00387"></span><span class="lineno"> 387</span>
<span class="keywordflow">return</span>
removeAcceleratorMarker(m_label);

</div>

<div class="line">

<span id="l00388"></span><span class="lineno"> 388</span> }

</div>

<div class="line">

<span id="l00389"></span><span class="lineno"> 389</span>}

</div>

<div class="line">

<span id="l00390"></span><span class="lineno"> 390</span>

</div>

<div class="line">

<span id="l00391"></span><span class="lineno"> 391</span>QString
<a href="classMnemonicAttached.html#ae1120bb751bddc6165773ab1c17c8195"
class="code hl_property">MnemonicAttached::mnemonicLabel</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00392"></span><span class="lineno">
392</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00393"></span><span class="lineno"> 393</span>
<span class="keywordflow">return</span> m_mnemonicLabel;

</div>

<div class="line">

<span id="l00394"></span><span class="lineno"> 394</span>}

</div>

<div class="line">

<span id="l00395"></span><span class="lineno"> 395</span>

</div>

<div class="line">

<span id="l00396"></span><span class="lineno"> 396</span>QString
<a href="classMnemonicAttached.html#ae2cb7da63164f56ce94f2afe2dd24406"
class="code hl_property">MnemonicAttached::plainTextLabel</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00397"></span><span class="lineno">
397</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00398"></span><span class="lineno"> 398</span>
<span class="keywordflow">return</span>
removeAcceleratorMarker(m_label);

</div>

<div class="line">

<span id="l00399"></span><span class="lineno"> 399</span>}

</div>

<div class="line">

<span id="l00400"></span><span class="lineno"> 400</span>

</div>

<div class="line">

<span id="l00401"></span><span class="lineno"> 401</span>QString
<a href="classMnemonicAttached.html#a7a18d6656a78578cab6f5d5e7b217a52"
class="code hl_property">MnemonicAttached::label</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00402"></span><span class="lineno">
402</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00403"></span><span class="lineno"> 403</span>
<span class="keywordflow">return</span> m_label;

</div>

<div class="line">

<span id="l00404"></span><span class="lineno"> 404</span>}

</div>

<div class="line">

<span id="l00405"></span><span class="lineno"> 405</span>

</div>

<div class="line">

<span id="l00406"></span><span class="lineno">
406</span><span class="keywordtype">void</span>
MnemonicAttached::setEnabled(<span class="keywordtype">bool</span>
enabled)

</div>

<div class="line">

<span id="l00407"></span><span class="lineno"> 407</span>{

</div>

<div class="line">

<span id="l00408"></span><span class="lineno"> 408</span>
<span class="keywordflow">if</span> (m_enabled ==
<a href="classMnemonicAttached.html#a9926049d4e4d2b2da6321f01b4ec9e55"
class="code hl_property">enabled</a>) {

</div>

<div class="line">

<span id="l00409"></span><span class="lineno"> 409</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00410"></span><span class="lineno"> 410</span> }

</div>

<div class="line">

<span id="l00411"></span><span class="lineno"> 411</span>

</div>

<div class="line">

<span id="l00412"></span><span class="lineno"> 412</span> m_enabled =
<a href="classMnemonicAttached.html#a9926049d4e4d2b2da6321f01b4ec9e55"
class="code hl_property">enabled</a>;

</div>

<div class="line">

<span id="l00413"></span><span class="lineno"> 413</span>
updateSequence();

</div>

<div class="line">

<span id="l00414"></span><span class="lineno"> 414</span> Q_EMIT
enabledChanged();

</div>

<div class="line">

<span id="l00415"></span><span class="lineno"> 415</span>}

</div>

<div class="line">

<span id="l00416"></span><span class="lineno"> 416</span>

</div>

<div class="line">

<span id="l00417"></span><span class="lineno">
417</span><span class="keywordtype">bool</span>
<a href="classMnemonicAttached.html#a9926049d4e4d2b2da6321f01b4ec9e55"
class="code hl_property">MnemonicAttached::enabled</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00418"></span><span class="lineno">
418</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00419"></span><span class="lineno"> 419</span>
<span class="keywordflow">return</span> m_enabled;

</div>

<div class="line">

<span id="l00420"></span><span class="lineno"> 420</span>}

</div>

<div class="line">

<span id="l00421"></span><span class="lineno"> 421</span>

</div>

<div class="line">

<span id="l00422"></span><span class="lineno">
422</span><span class="keywordtype">void</span>
MnemonicAttached::setControlType(<a href="classMnemonicAttached.html#a8b1894946bedd3b1b51b46fbefc59b66"
class="code hl_enumeration">MnemonicAttached::ControlType</a>
controlType)

</div>

<div class="line">

<span id="l00423"></span><span class="lineno"> 423</span>{

</div>

<div class="line">

<span id="l00424"></span><span class="lineno"> 424</span>
<span class="keywordflow">if</span> (m_controlType ==
<a href="classMnemonicAttached.html#ae2b6e3bf6139a2a26555357958a3aaac"
class="code hl_property">controlType</a>) {

</div>

<div class="line">

<span id="l00425"></span><span class="lineno"> 425</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00426"></span><span class="lineno"> 426</span> }

</div>

<div class="line">

<span id="l00427"></span><span class="lineno"> 427</span>

</div>

<div class="line">

<span id="l00428"></span><span class="lineno"> 428</span> m_controlType
= <a href="classMnemonicAttached.html#ae2b6e3bf6139a2a26555357958a3aaac"
class="code hl_property">controlType</a>;

</div>

<div class="line">

<span id="l00429"></span><span class="lineno"> 429</span>

</div>

<div class="line">

<span id="l00430"></span><span class="lineno"> 430</span>
<span class="keywordflow">switch</span>
(<a href="classMnemonicAttached.html#ae2b6e3bf6139a2a26555357958a3aaac"
class="code hl_property">controlType</a>) {

</div>

<div class="line">

<span id="l00431"></span><span class="lineno"> 431</span>
<span class="keywordflow">case</span> ActionElement:

</div>

<div class="line">

<span id="l00432"></span><span class="lineno"> 432</span> m_baseWeight =
ACTION_ELEMENT_WEIGHT;

</div>

<div class="line">

<span id="l00433"></span><span class="lineno"> 433</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00434"></span><span class="lineno"> 434</span>
<span class="keywordflow">case</span> DialogButton:

</div>

<div class="line">

<span id="l00435"></span><span class="lineno"> 435</span> m_baseWeight =
DIALOG_BUTTON_EXTRA_WEIGHT;

</div>

<div class="line">

<span id="l00436"></span><span class="lineno"> 436</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00437"></span><span class="lineno"> 437</span>
<span class="keywordflow">case</span> MenuItem:

</div>

<div class="line">

<span id="l00438"></span><span class="lineno"> 438</span> m_baseWeight =
MENU_ITEM_WEIGHT;

</div>

<div class="line">

<span id="l00439"></span><span class="lineno"> 439</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00440"></span><span class="lineno"> 440</span>
<span class="keywordflow">case</span> FormLabel:

</div>

<div class="line">

<span id="l00441"></span><span class="lineno"> 441</span> m_baseWeight =
FORM_LABEL_WEIGHT;

</div>

<div class="line">

<span id="l00442"></span><span class="lineno"> 442</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00443"></span><span class="lineno"> 443</span>
<span class="keywordflow">default</span>:

</div>

<div class="line">

<span id="l00444"></span><span class="lineno"> 444</span> m_baseWeight =
SECONDARY_CONTROL_WEIGHT;

</div>

<div class="line">

<span id="l00445"></span><span class="lineno"> 445</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00446"></span><span class="lineno"> 446</span> }

</div>

<div class="line">

<span id="l00447"></span><span class="lineno"> 447</span>
<span class="comment">// update our maximum weight</span>

</div>

<div class="line">

<span id="l00448"></span><span class="lineno"> 448</span>
<span class="keywordflow">if</span> (m_weights.isEmpty()) {

</div>

<div class="line">

<span id="l00449"></span><span class="lineno"> 449</span> m_weight =
m_baseWeight;

</div>

<div class="line">

<span id="l00450"></span><span class="lineno"> 450</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00451"></span><span class="lineno"> 451</span> m_weight =
m_baseWeight + (std::prev(m_weights.constEnd())).key();

</div>

<div class="line">

<span id="l00452"></span><span class="lineno"> 452</span> }

</div>

<div class="line">

<span id="l00453"></span><span class="lineno"> 453</span> Q_EMIT
controlTypeChanged();

</div>

<div class="line">

<span id="l00454"></span><span class="lineno"> 454</span>}

</div>

<div class="line">

<span id="l00455"></span><span class="lineno"> 455</span>

</div>

<div class="line">

<span id="l00456"></span><span class="lineno">
456</span><a href="classMnemonicAttached.html#a8b1894946bedd3b1b51b46fbefc59b66"
class="code hl_enumeration">MnemonicAttached::ControlType</a>
<a href="classMnemonicAttached.html#ae2b6e3bf6139a2a26555357958a3aaac"
class="code hl_property">MnemonicAttached::controlType</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00457"></span><span class="lineno">
457</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00458"></span><span class="lineno"> 458</span>
<span class="keywordflow">return</span> m_controlType;

</div>

<div class="line">

<span id="l00459"></span><span class="lineno"> 459</span>}

</div>

<div class="line">

<span id="l00460"></span><span class="lineno"> 460</span>

</div>

<div class="line">

<span id="l00461"></span><span class="lineno"> 461</span>QKeySequence
<a href="classMnemonicAttached.html#af269db885c8e96980af8b92b47ebcedd"
class="code hl_property">MnemonicAttached::sequence</a>()

</div>

<div class="line">

<span id="l00462"></span><span class="lineno"> 462</span>{

</div>

<div class="line">

<span id="l00463"></span><span class="lineno"> 463</span>
<span class="keywordflow">return</span> m_sequence;

</div>

<div class="line">

<span id="l00464"></span><span class="lineno"> 464</span>}

</div>

<div class="line">

<span id="l00465"></span><span class="lineno"> 465</span>

</div>

<div class="line">

<span id="l00466"></span><span class="lineno">
466</span><span class="keywordtype">bool</span>
<a href="classMnemonicAttached.html#acf6608d84917311e79fc7d9d437afc0d"
class="code hl_property">MnemonicAttached::active</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00467"></span><span class="lineno">
467</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00468"></span><span class="lineno"> 468</span>
<span class="keywordflow">return</span> m_active;

</div>

<div class="line">

<span id="l00469"></span><span class="lineno"> 469</span>}

</div>

<div class="line">

<span id="l00470"></span><span class="lineno"> 470</span>

</div>

<div class="line">

<span id="l00471"></span><span class="lineno">
471</span><a href="classMnemonicAttached.html"
class="code hl_class">MnemonicAttached</a>
\*MnemonicAttached::qmlAttachedProperties(QObject
\*<span class="keywordtype">object</span>)

</div>

<div class="line">

<span id="l00472"></span><span class="lineno"> 472</span>{

</div>

<div class="line">

<span id="l00473"></span><span class="lineno"> 473</span>
<span class="keywordflow">return</span> <span class="keyword">new</span>
MnemonicAttached(<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00474"></span><span class="lineno"> 474</span>}

</div>

<div class="line">

<span id="l00475"></span><span class="lineno"> 475</span>

</div>

<div class="line">

<span id="l00476"></span><span class="lineno">
476</span><span class="keywordtype">void</span>
MnemonicAttached::setActive(<span class="keywordtype">bool</span>
active)

</div>

<div class="line">

<span id="l00477"></span><span class="lineno"> 477</span>{

</div>

<div class="line">

<span id="l00478"></span><span class="lineno"> 478</span>
<span class="comment">// We can't rely on previous value when it's true
since it can be</span>

</div>

<div class="line">

<span id="l00479"></span><span class="lineno"> 479</span>
<span class="comment">// caused by Alt key press and we need to remove
the event filter</span>

</div>

<div class="line">

<span id="l00480"></span><span class="lineno"> 480</span>
<span class="comment">// additionally. False should be ok as it's a
default state.</span>

</div>

<div class="line">

<span id="l00481"></span><span class="lineno"> 481</span>
<span class="keywordflow">if</span> (!m_active && m_active ==
<a href="classMnemonicAttached.html#acf6608d84917311e79fc7d9d437afc0d"
class="code hl_property">active</a>) {

</div>

<div class="line">

<span id="l00482"></span><span class="lineno"> 482</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00483"></span><span class="lineno"> 483</span> }

</div>

<div class="line">

<span id="l00484"></span><span class="lineno"> 484</span>

</div>

<div class="line">

<span id="l00485"></span><span class="lineno"> 485</span> m_active =
<a href="classMnemonicAttached.html#acf6608d84917311e79fc7d9d437afc0d"
class="code hl_property">active</a>;

</div>

<div class="line">

<span id="l00486"></span><span class="lineno"> 486</span>

</div>

<div class="line">

<span id="l00487"></span><span class="lineno"> 487</span>
<span class="keywordflow">if</span> (m_active) {

</div>

<div class="line">

<span id="l00488"></span><span class="lineno"> 488</span>
<span class="keywordflow">if</span> (m_actualRichTextLabel !=
m_richTextLabel) {

</div>

<div class="line">

<span id="l00489"></span><span class="lineno"> 489</span>
m_actualRichTextLabel = m_richTextLabel;

</div>

<div class="line">

<span id="l00490"></span><span class="lineno"> 490</span> Q_EMIT
richTextLabelChanged();

</div>

<div class="line">

<span id="l00491"></span><span class="lineno"> 491</span> }

</div>

<div class="line">

<span id="l00492"></span><span class="lineno"> 492</span>

</div>

<div class="line">

<span id="l00493"></span><span class="lineno"> 493</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00494"></span><span class="lineno"> 494</span>
m_actualRichTextLabel = removeAcceleratorMarker(m_label);

</div>

<div class="line">

<span id="l00495"></span><span class="lineno"> 495</span> Q_EMIT
richTextLabelChanged();

</div>

<div class="line">

<span id="l00496"></span><span class="lineno"> 496</span> }

</div>

<div class="line">

<span id="l00497"></span><span class="lineno"> 497</span>

</div>

<div class="line">

<span id="l00498"></span><span class="lineno"> 498</span> Q_EMIT
activeChanged();

</div>

<div class="line">

<span id="l00499"></span><span class="lineno"> 499</span>}

</div>

<div class="line">

<span id="l00500"></span><span class="lineno"> 500</span>

</div>

<div class="line">

<span id="l00501"></span><span class="lineno">
501</span><span class="preprocessor">\#include
"mnemonicattached.moc"</span>

</div>

<div class="line">

<span id="l00502"></span><span class="lineno"> 502</span>

</div>

<div class="line">

<span id="l00503"></span><span class="lineno">
503</span><span class="preprocessor">\#include
"moc_mnemonicattached.cpp"</span>

</div>

<div id="aclassMnemonicAttached_html" class="ttc">

<div class="ttname">

[MnemonicAttached](classMnemonicAttached.html)

</div>

<div class="ttdoc">

An attached property used to calculate automated keyboard sequences to
trigger actions based upon the...

</div>

<div class="ttdef">

**Definition**
[mnemonicattached.h:35](mnemonicattached_8h_source.html#l00034)

</div>

</div>

<div id="aclassMnemonicAttached_html_a155d6b3af5b93c12eb58b1173c4f6c0f"
class="ttc">

<div class="ttname">

[MnemonicAttached::richTextLabel](classMnemonicAttached.html#a155d6b3af5b93c12eb58b1173c4f6c0f)

</div>

<div class="ttdeci">

QString richTextLabel

</div>

<div class="ttdef">

**Definition**
[mnemonicattached.h:55](mnemonicattached_8h_source.html#l00055)

</div>

</div>

<div id="aclassMnemonicAttached_html_a7a18d6656a78578cab6f5d5e7b217a52"
class="ttc">

<div class="ttname">

[MnemonicAttached::label](classMnemonicAttached.html#a7a18d6656a78578cab6f5d5e7b217a52)

</div>

<div class="ttdeci">

QString label

</div>

<div class="ttdef">

**Definition**
[mnemonicattached.h:47](mnemonicattached_8h_source.html#l00047)

</div>

</div>

<div id="aclassMnemonicAttached_html_a8b1894946bedd3b1b51b46fbefc59b66"
class="ttc">

<div class="ttname">

[MnemonicAttached::ControlType](classMnemonicAttached.html#a8b1894946bedd3b1b51b46fbefc59b66)

</div>

<div class="ttdeci">

ControlType

</div>

<div class="ttdef">

**Definition**
[mnemonicattached.h:115](mnemonicattached_8h_source.html#l00115)

</div>

</div>

<div id="aclassMnemonicAttached_html_a9926049d4e4d2b2da6321f01b4ec9e55"
class="ttc">

<div class="ttname">

[MnemonicAttached::enabled](classMnemonicAttached.html#a9926049d4e4d2b2da6321f01b4ec9e55)

</div>

<div class="ttdeci">

bool enabled

</div>

<div class="ttdef">

**Definition**
[mnemonicattached.h:79](mnemonicattached_8h_source.html#l00079)

</div>

</div>

<div id="aclassMnemonicAttached_html_acf6608d84917311e79fc7d9d437afc0d"
class="ttc">

<div class="ttname">

[MnemonicAttached::active](classMnemonicAttached.html#acf6608d84917311e79fc7d9d437afc0d)

</div>

<div class="ttdeci">

bool active

</div>

<div class="ttdef">

**Definition**
[mnemonicattached.h:105](mnemonicattached_8h_source.html#l00105)

</div>

</div>

<div id="aclassMnemonicAttached_html_ae1120bb751bddc6165773ab1c17c8195"
class="ttc">

<div class="ttname">

[MnemonicAttached::mnemonicLabel](classMnemonicAttached.html#ae1120bb751bddc6165773ab1c17c8195)

</div>

<div class="ttdeci">

QString mnemonicLabel

</div>

<div class="ttdef">

**Definition**
[mnemonicattached.h:63](mnemonicattached_8h_source.html#l00063)

</div>

</div>

<div id="aclassMnemonicAttached_html_ae2b6e3bf6139a2a26555357958a3aaac"
class="ttc">

<div class="ttname">

[MnemonicAttached::controlType](classMnemonicAttached.html#ae2b6e3bf6139a2a26555357958a3aaac)

</div>

<div class="ttdeci">

MnemonicAttached::ControlType controlType

</div>

<div class="ttdef">

**Definition**
[mnemonicattached.h:88](mnemonicattached_8h_source.html#l00088)

</div>

</div>

<div id="aclassMnemonicAttached_html_ae2cb7da63164f56ce94f2afe2dd24406"
class="ttc">

<div class="ttname">

[MnemonicAttached::plainTextLabel](classMnemonicAttached.html#ae2cb7da63164f56ce94f2afe2dd24406)

</div>

<div class="ttdeci">

QString plainTextLabel

</div>

<div class="ttdef">

**Definition**
[mnemonicattached.h:70](mnemonicattached_8h_source.html#l00070)

</div>

</div>

<div id="aclassMnemonicAttached_html_af269db885c8e96980af8b92b47ebcedd"
class="ttc">

<div class="ttname">

[MnemonicAttached::sequence](classMnemonicAttached.html#af269db885c8e96980af8b92b47ebcedd)

</div>

<div class="ttdeci">

QKeySequence sequence

</div>

<div class="ttdef">

**Definition**
[mnemonicattached.h:95](mnemonicattached_8h_source.html#l00095)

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
