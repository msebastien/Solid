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

formlayoutattached.cpp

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
7</span><span class="preprocessor">\#include
"formlayoutattached.h"</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#include "loggingcategory.h"</span>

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
11</span><span class="preprocessor">\#include \<QQuickItem\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span>FormLayoutAttached::FormLayoutAttached(QObject \*parent)

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span> :
QObject(parent)

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>{

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span> m_buddyFor =
qobject_cast\<QQuickItem \*\>(parent);

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>
<span class="keywordflow">if</span> (!m_buddyFor) {

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>
qWarning(KirigamiLayoutsLog) \<\< <span class="stringliteral">"FormData
must be attached to an Item"</span>;

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span> }

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>}

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span>FormLayoutAttached::~FormLayoutAttached()

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>{

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>}

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="keywordtype">void</span>
FormLayoutAttached::setLabel(<span class="keyword">const</span> QString
&text)

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>{

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>
<span class="keywordflow">if</span> (m_label == text) {

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> }

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> m_label = text;

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> Q_EMIT
labelChanged();

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>}

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>QString
<a href="classFormLayoutAttached.html#a8bf864c6fa2a6882ffdce54428e4cf90"
class="code hl_property">FormLayoutAttached::label</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
<span class="keywordflow">return</span> m_label;

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>}

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="keywordtype">void</span>
FormLayoutAttached::setLabelAlignment(<span class="keywordtype">int</span>
alignment)

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>{

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>
<span class="keywordflow">if</span> (m_labelAlignment == alignment) {

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> }

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
m_labelAlignment = alignment;

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> Q_EMIT
labelAlignmentChanged();

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>}

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="keywordtype">int</span>
<a href="classFormLayoutAttached.html#a966a11af2fce49cfd4eae604b77b10e2"
class="code hl_property">FormLayoutAttached::labelAlignment</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>
<span class="keywordflow">return</span> m_labelAlignment;

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>}

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="keywordtype">void</span>
FormLayoutAttached::setIsSection(<span class="keywordtype">bool</span>
section)

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>{

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>
<span class="keywordflow">if</span> (m_isSection == section) {

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> }

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span> m_isSection =
section;

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span> Q_EMIT
isSectionChanged();

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>}

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="keywordtype">bool</span>
<a href="classFormLayoutAttached.html#aaf2c3dc4d250291feaa2572e4e1488e1"
class="code hl_property">FormLayoutAttached::isSection</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>
<span class="keywordflow">return</span> m_isSection;

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>}

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>QQuickItem
\*<a href="classFormLayoutAttached.html#a8d53ac45830ffb8399f93d59d3bde98a"
class="code hl_property">FormLayoutAttached::buddyFor</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>
<span class="keywordflow">return</span> m_buddyFor;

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
FormLayoutAttached::setBuddyFor(QQuickItem \*aBuddyFor)

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>{

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>
<span class="keywordflow">if</span> (m_buddyFor == aBuddyFor) {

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
<span class="keyword">const</span> <span class="keyword">auto</span>
attachee = qobject_cast\<QQuickItem \*\>(parent());

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
<span class="keywordflow">if</span> (!attachee) {

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> }

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
<span class="comment">// TODO: Use ScenePosition or introduce new type
for optimized relative</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>
<span class="comment">// position calculation to support more nested
buddy.</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>
<span class="keywordflow">if</span> (m_buddyFor) {

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>
disconnect(m_buddyFor, &QObject::destroyed,
<span class="keyword">this</span>, &FormLayoutAttached::resetBuddyFor);

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> }

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span> m_buddyFor =
aBuddyFor;

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>
<span class="keywordflow">if</span> (m_buddyFor) {

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>
connect(m_buddyFor, &QObject::destroyed,
<span class="keyword">this</span>, &FormLayoutAttached::resetBuddyFor);

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> }

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> Q_EMIT
buddyForChanged();

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>}

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="keywordtype">void</span>
FormLayoutAttached::resetBuddyFor()

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>{

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
attachee = qobject_cast\<QQuickItem \*\>(parent());

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
setBuddyFor(attachee);

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>}

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><a href="classFormLayoutAttached.html"
class="code hl_class">FormLayoutAttached</a>
\*FormLayoutAttached::qmlAttachedProperties(QObject
\*<span class="keywordtype">object</span>)

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>{

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>
<span class="keywordflow">return</span> <span class="keyword">new</span>
FormLayoutAttached(<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>}

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="preprocessor">\#include
"moc_formlayoutattached.cpp"</span>

</div>

<div id="aclassFormLayoutAttached_html" class="ttc">

<div class="ttname">

[FormLayoutAttached](classFormLayoutAttached.html)

</div>

<div class="ttdoc">

An attached property with information for decorating a FormLayout.

</div>

<div class="ttdef">

**Definition**
[formlayoutattached.h:41](formlayoutattached_8h_source.html#l00040)

</div>

</div>

<div id="aclassFormLayoutAttached_html_a8bf864c6fa2a6882ffdce54428e4cf90"
class="ttc">

<div class="ttname">

[FormLayoutAttached::label](classFormLayoutAttached.html#a8bf864c6fa2a6882ffdce54428e4cf90)

</div>

<div class="ttdeci">

QString label

</div>

<div class="ttdef">

**Definition**
[formlayoutattached.h:51](formlayoutattached_8h_source.html#l00051)

</div>

</div>

<div id="aclassFormLayoutAttached_html_a8d53ac45830ffb8399f93d59d3bde98a"
class="ttc">

<div class="ttname">

[FormLayoutAttached::buddyFor](classFormLayoutAttached.html#a8d53ac45830ffb8399f93d59d3bde98a)

</div>

<div class="ttdeci">

QQuickItem \* buddyFor

</div>

<div class="ttdef">

**Definition**
[formlayoutattached.h:143](formlayoutattached_8h_source.html#l00143)

</div>

</div>

<div id="aclassFormLayoutAttached_html_a966a11af2fce49cfd4eae604b77b10e2"
class="ttc">

<div class="ttname">

[FormLayoutAttached::labelAlignment](classFormLayoutAttached.html#a966a11af2fce49cfd4eae604b77b10e2)

</div>

<div class="ttdeci">

int labelAlignment

</div>

<div class="ttdef">

**Definition**
[formlayoutattached.h:57](formlayoutattached_8h_source.html#l00057)

</div>

</div>

<div id="aclassFormLayoutAttached_html_aaf2c3dc4d250291feaa2572e4e1488e1"
class="ttc">

<div class="ttname">

[FormLayoutAttached::isSection](classFormLayoutAttached.html#aaf2c3dc4d250291feaa2572e4e1488e1)

</div>

<div class="ttdeci">

bool isSection

</div>

<div class="ttdef">

**Definition**
[formlayoutattached.h:105](formlayoutattached_8h_source.html#l00105)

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
