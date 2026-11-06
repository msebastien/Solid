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

pagestackattached.cpp

</div>

</div>

</div>

<div class="contents">

<div class="fragment">

<div class="line">

<span id="l00001"></span><span class="lineno">
1</span><span class="comment">// SPDX-FileCopyrightText: 2024 Carl
Schwan \<carl@carlschwan.eu\></span>

</div>

<div class="line">

<span id="l00002"></span><span class="lineno">
2</span><span class="comment">// SPDX-License-Identifier:
LGPL-2.1-or-later</span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno"> 3</span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="preprocessor">\#include
"pagestackattached.h"</span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno"> 5</span>

</div>

<div class="line">

<span id="l00006"></span><span class="lineno">
6</span><span class="preprocessor">\#include
"formlayoutattached.h"</span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno">
7</span><span class="preprocessor">\#include "loggingcategory.h"</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include \<QMetaObject\></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QQmlContext\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<QQmlEngine\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="keyword">using namespace
</span>Qt::StringLiterals;

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="keyword">template</span>\<<span class="keyword">typename</span>...
Args\>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="keywordtype">bool</span> callIfValid(QObject
\*<span class="keywordtype">object</span>,
<span class="keyword">const</span> <span class="keywordtype">char</span>
\*method, Args &&...args)

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>{

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>
<span class="keyword">auto</span> metaObject =
<span class="keywordtype">object</span>-\>metaObject();

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>
<span class="keyword">auto</span> index =
metaObject-\>indexOfMethod(method);

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>
<span class="keywordflow">if</span> (index != -1) {

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>
<span class="keyword">auto</span> method = metaObject-\>method(index);

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>
<span class="keywordflow">return</span>
method.invoke(<span class="keywordtype">object</span>, args...);

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span> }

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>}

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="keywordtype">bool</span> tryCall(QObject
\*<span class="keywordtype">object</span>, QByteArrayView pageRowMethod,
QByteArrayView stackViewMethod, <span class="keyword">const</span>
QVariant &page, <span class="keyword">const</span> QVariantMap
&properties)

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>{

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
metaObject = <span class="keywordtype">object</span>-\>metaObject();

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> QByteArray name
= pageRowMethod +
<span class="stringliteral">"(QVariant,QVariant)"</span>;

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>
<span class="keywordflow">if</span> (<span class="keyword">auto</span>
index = metaObject-\>indexOfMethod(name.data()); index != -1) {

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>
<span class="keywordflow">return</span>
metaObject-\>method(index).invoke(<span class="keywordtype">object</span>,
page, QVariant::fromValue(properties));

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (QQmlComponent \*component =
page.value\<QQmlComponent \*\>(); component !=
<span class="keyword">nullptr</span>) {

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>
<span class="keywordflow">return</span>
metaObject-\>invokeMethod(<span class="keywordtype">object</span>,
stackViewMethod.data(), component, properties);

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (QQuickItem \*item =
page.value\<QQuickItem \*\>(); item !=
<span class="keyword">nullptr</span>) {

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
<span class="keywordflow">return</span>
metaObject-\>invokeMethod(<span class="keywordtype">object</span>,
stackViewMethod.data(), item, properties);

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (QUrl url = page.toUrl();
!url.isEmpty()) {

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>
<span class="keywordflow">return</span>
metaObject-\>invokeMethod(<span class="keywordtype">object</span>,
stackViewMethod.data(), url, properties);

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span> }

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>}

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span>PageStackAttached::PageStackAttached(QObject \*parent)

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span> :
QQuickAttachedPropertyPropagator(parent)

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>{

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> m_parentItem =
qobject_cast\<QQuickItem \*\>(parent);

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
<span class="keywordflow">if</span> (!m_parentItem) {

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
qCDebug(KirigamiLayoutsLog) \<\< <span class="stringliteral">"PageStack
must be attached to an Item"</span> \<\< parent;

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

<span id="l00056"></span><span class="lineno"> 56</span>
<span class="keywordflow">if</span> (hasStackCapabilities(m_parentItem))
{

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
setPageStack(m_parentItem);

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (!m_pageStack) {

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> QQuickItem
\*candidate = m_parentItem-\>parentItem();

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>
<span class="keywordflow">while</span> (candidate) {

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>
<span class="keywordflow">if</span> (hasStackCapabilities(candidate)) {

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
qmlAttachedPropertiesObject\<PageStackAttached\>(candidate,
<span class="keyword">true</span>);

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span> }

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span> candidate =
candidate-\>parentItem();

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> }

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> }

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> initialize();

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>}

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>QQuickItem
\*<a href="classPageStackAttached.html#ab9e18deab6ced93cabcd72fb0de6381a"
class="code hl_property">PageStackAttached::pageStack</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>
<span class="keywordflow">return</span> m_pageStack;

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>}

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="keywordtype">void</span>
PageStackAttached::setPageStack(QQuickItem \*pageStack)

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>{

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>
<span class="keywordflow">if</span>
(\!<a href="classPageStackAttached.html#ab9e18deab6ced93cabcd72fb0de6381a"
class="code hl_property">pageStack</a> \|\| m_pageStack ==
<a href="classPageStackAttached.html#ab9e18deab6ced93cabcd72fb0de6381a"
class="code hl_property">pageStack</a> \|\|
!hasStackCapabilities(<a href="classPageStackAttached.html#ab9e18deab6ced93cabcd72fb0de6381a"
class="code hl_property">pageStack</a>)) {

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> }

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span> m_customStack =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span> m_pageStack =
<a href="classPageStackAttached.html#ab9e18deab6ced93cabcd72fb0de6381a"
class="code hl_property">pageStack</a>;

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>
propagatePageStack(<a href="classPageStackAttached.html#ab9e18deab6ced93cabcd72fb0de6381a"
class="code hl_property">pageStack</a>);

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span> Q_EMIT
pageStackChanged();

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
PageStackAttached::propagatePageStack(QQuickItem \*pageStack)

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>{

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>
<span class="keywordflow">if</span>
(\!<a href="classPageStackAttached.html#ab9e18deab6ced93cabcd72fb0de6381a"
class="code hl_property">pageStack</a>) {

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span> }

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>
<span class="keywordflow">if</span> (!m_customStack && m_pageStack !=
<a href="classPageStackAttached.html#ab9e18deab6ced93cabcd72fb0de6381a"
class="code hl_property">pageStack</a>) {

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span> m_pageStack =
<a href="classPageStackAttached.html#ab9e18deab6ced93cabcd72fb0de6381a"
class="code hl_property">pageStack</a>;

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> Q_EMIT
pageStackChanged();

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span> }

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
stacks = attachedChildren();

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>
<span class="keywordflow">for</span> (QQuickAttachedPropertyPropagator
\*child : stacks) {

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
PageStackAttached \*stackAttached = qobject_cast\<PageStackAttached
\*\>(child);

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
<span class="keywordflow">if</span> (stackAttached) {

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>
stackAttached-\>propagatePageStack(m_pageStack);

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span> }

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span> }

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>}

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>

</div>

<div id="foldopen00111" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00111"></span><span class="lineno">
<a href="classPageStackAttached.html#a0a20757b57b6f005f3cc9ad6f306d19d"
class="line">111</a></span><span class="keywordtype">void</span>
<a href="classPageStackAttached.html#a0a20757b57b6f005f3cc9ad6f306d19d"
class="code hl_function">PageStackAttached::push</a>(<span class="keyword">const</span>
QVariant &page, <span class="keyword">const</span> QVariantMap
&properties)

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>{

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
<span class="keywordflow">if</span> (!m_pageStack) {

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
qCWarning(KirigamiLayoutsLog) \<\< <span class="stringliteral">"Pushing
in an empty PageStackAttached"</span>;

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> }

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>
<span class="keywordflow">if</span> (!tryCall(m_pageStack,
<span class="stringliteral">"push"</span>,
<span class="stringliteral">"pushItem"</span>, page, properties)) {

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>
qCWarning(KirigamiLayoutsLog) \<\< <span class="stringliteral">"Invalid
parameters to push: "</span> \<\< page \<\< properties;

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span> }

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>}

</div>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>

</div>

<div id="foldopen00123" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00123"></span><span class="lineno">
<a href="classPageStackAttached.html#a36340d774e4a1f94a7c33b7a4a40f158"
class="line">123</a></span><span class="keywordtype">void</span>
<a href="classPageStackAttached.html#a36340d774e4a1f94a7c33b7a4a40f158"
class="code hl_function">PageStackAttached::replace</a>(<span class="keyword">const</span>
QVariant &page, <span class="keyword">const</span> QVariantMap
&properties)

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>{

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>
<span class="keywordflow">if</span> (!m_pageStack) {

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>
qCWarning(KirigamiLayoutsLog) \<\<
<span class="stringliteral">"replacing in an empty
PageStackAttached"</span>;

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span> }

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>
<span class="keywordflow">if</span> (!tryCall(m_pageStack,
<span class="stringliteral">"replace"</span>,
<span class="stringliteral">"replaceCurrentItem"</span>, page,
properties)) {

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>
qCWarning(KirigamiLayoutsLog) \<\< <span class="stringliteral">"Invalid
parameters to replace: "</span> \<\< page \<\< properties;

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span> }

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>}

</div>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>

</div>

<div id="foldopen00135" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00135"></span><span class="lineno">
<a href="classPageStackAttached.html#a369e109fb872eb7df90c8f103fb22475"
class="line">135</a></span><span class="keywordtype">void</span>
<a href="classPageStackAttached.html#a369e109fb872eb7df90c8f103fb22475"
class="code hl_function">PageStackAttached::pop</a>(<span class="keyword">const</span>
QVariant &page)

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>{

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>
<span class="keywordflow">if</span> (!m_pageStack) {

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>
qCWarning(KirigamiLayoutsLog) \<\< <span class="stringliteral">"Pushing
in an empty PageStackAttached"</span>;

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span> }

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>
<span class="keywordflow">if</span> (callIfValid(m_pageStack,
<span class="stringliteral">"pop(QVariant)"</span>, page)) {

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (page.canConvert\<QQuickItem \*\>()
&& callIfValid(m_pageStack,
<span class="stringliteral">"popToItem(QQuickItem\*)"</span>,
page.value\<QQuickItem \*\>())) {

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (callIfValid(m_pageStack,
<span class="stringliteral">"popCurrentItem()"</span>)) {

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span> }

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>
qCWarning(KirigamiLayoutsLog) \<\< <span class="stringliteral">"Pop
operation failed on stack"</span> \<\< m_pageStack \<\<
<span class="stringliteral">"with page"</span> \<\< page;

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>}

</div>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>

</div>

<div id="foldopen00153" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00153"></span><span class="lineno">
<a href="classPageStackAttached.html#aef230948808e2e3c82d667c7d8cb4ef3"
class="line">153</a></span><span class="keywordtype">void</span>
<a href="classPageStackAttached.html#aef230948808e2e3c82d667c7d8cb4ef3"
class="code hl_function">PageStackAttached::clear</a>()

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>{

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>
<span class="keywordflow">if</span> (!m_pageStack) {

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>
qCWarning(KirigamiLayoutsLog) \<\< <span class="stringliteral">"Clearing
in an empty PageStackAttached"</span>;

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span> }

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>
<span class="keywordflow">if</span> (!callIfValid(m_pageStack,
<span class="stringliteral">"clear()"</span>)) {

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>
qCWarning(KirigamiLayoutsLog) \<\< <span class="stringliteral">"Call to
clear() failed"</span>;

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span> }

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>}

</div>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno">
165</span><span class="keywordtype">bool</span>
PageStackAttached::hasStackCapabilities(QQuickItem \*candidate)

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>{

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>
<span class="comment">// Duck type the candidate in order to see if it
can be used as a stack having the expected methods</span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>
<span class="keyword">auto</span> metaObject = candidate-\>metaObject();

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>
Q_ASSERT(metaObject);

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>
<span class="keyword">auto</span> hasPageRowOrStackViewMethod =
\[metaObject\](QByteArrayView pageRowMethod, QByteArrayView
stackViewMethod) -\> <span class="keywordtype">bool</span> {

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span>
<span class="comment">// For PageRow, we require a single method that
takes QVariant,QVariant as argument.</span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span> QByteArray
name = pageRowMethod +
<span class="stringliteral">"(QVariant,QVariant)"</span>;

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>
<span class="keywordflow">if</span>
(metaObject-\>indexOfMethod(name.data()) != -1) {

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span>
<span class="keywordflow">return</span>
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span> }

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span>
<span class="comment">// For StackView, we require three variants of the
method.</span>

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span> name =
stackViewMethod +
<span class="stringliteral">"(QQmlComponent\*,QVariantMap)"</span>;

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span>
<span class="keywordflow">if</span>
(metaObject-\>indexOfMethod(name.data()) == -1) {

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span> }

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span> name =
stackViewMethod +
<span class="stringliteral">"(QQuickItem\*,QVariantMap)"</span>;

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span>
<span class="keywordflow">if</span>
(metaObject-\>indexOfMethod(name.data()) == -1) {

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span> }

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span>

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span> name =
stackViewMethod +
<span class="stringliteral">"(QUrl,QVariantMap)"</span>;

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span>
<span class="keywordflow">if</span>
(metaObject-\>indexOfMethod(name.data()) == -1) {

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span> }

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span>

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>
<span class="keywordflow">return</span>
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span> };

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span>
<span class="keywordflow">if</span>
(!hasPageRowOrStackViewMethod(<span class="stringliteral">"push"</span>,
<span class="stringliteral">"pushItem"</span>)) {

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span> }

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span>
<span class="keywordflow">if</span>
(!hasPageRowOrStackViewMethod(<span class="stringliteral">"replace"</span>,
<span class="stringliteral">"replaceCurrentItem"</span>)) {

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span> }

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span>

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span>
<span class="keyword">auto</span> index =
metaObject-\>indexOfMethod(<span class="stringliteral">"pop(QVariant)"</span>);

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span>
<span class="keywordflow">if</span> (index == -1) {

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span> index =
metaObject-\>indexOfMethod(<span class="stringliteral">"popToItem(QQuickItem\*)"</span>);

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span>
<span class="keywordflow">if</span> (index == -1) {

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span> }

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span> index =
metaObject-\>indexOfMethod(<span class="stringliteral">"popCurrentItem()"</span>);

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span>
<span class="keywordflow">if</span> (index == -1) {

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span> }

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span> }

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span>

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span> index =
metaObject-\>indexOfMethod(<span class="stringliteral">"clear()"</span>);

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span>
<span class="keywordflow">if</span> (index == -1) {

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span> }

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span>
<span class="keywordflow">return</span>
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span>}

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span>

</div>

<div class="line">

<span id="l00225"></span><span class="lineno">
225</span><a href="classPageStackAttached.html"
class="code hl_class">PageStackAttached</a>
\*PageStackAttached::qmlAttachedProperties(QObject
\*<span class="keywordtype">object</span>)

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>{

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span>
<span class="keywordflow">return</span> <span class="keyword">new</span>
PageStackAttached(<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span>}

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span>

</div>

<div class="line">

<span id="l00230"></span><span class="lineno">
230</span><span class="keywordtype">void</span>
PageStackAttached::attachedParentChange(QQuickAttachedPropertyPropagator
\*newParent, QQuickAttachedPropertyPropagator \*oldParent)

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span>{

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span>
Q_UNUSED(oldParent);

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span>

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span>
PageStackAttached \*stackAttached = qobject_cast\<PageStackAttached
\*\>(newParent);

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span>
<span class="keywordflow">if</span> (stackAttached) {

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span>
propagatePageStack(stackAttached-\><a href="classPageStackAttached.html#ab9e18deab6ced93cabcd72fb0de6381a"
class="code hl_property">pageStack</a>());

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span> }

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span>}

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span>

</div>

<div class="line">

<span id="l00240"></span><span class="lineno">
240</span><span class="preprocessor">\#include
"moc_pagestackattached.cpp"</span>

</div>

<div id="aclassPageStackAttached_html" class="ttc">

<div class="ttname">

[PageStackAttached](classPageStackAttached.html)

</div>

<div class="ttdoc">

This attached property makes possible to access from anywhere the page
stack this page was pushed int...

</div>

<div class="ttdef">

**Definition**
[pagestackattached.h:35](pagestackattached_8h_source.html#l00034)

</div>

</div>

<div id="aclassPageStackAttached_html_a0a20757b57b6f005f3cc9ad6f306d19d"
class="ttc">

<div class="ttname">

[PageStackAttached::push](classPageStackAttached.html#a0a20757b57b6f005f3cc9ad6f306d19d)

</div>

<div class="ttdeci">

Q_INVOKABLE void push(const QVariant &page, const QVariantMap
&properties=QVariantMap())

</div>

<div class="ttdef">

**Definition** [pagestackattached.cpp:111](#l00111)

</div>

</div>

<div id="aclassPageStackAttached_html_a36340d774e4a1f94a7c33b7a4a40f158"
class="ttc">

<div class="ttname">

[PageStackAttached::replace](classPageStackAttached.html#a36340d774e4a1f94a7c33b7a4a40f158)

</div>

<div class="ttdeci">

Q_INVOKABLE void replace(const QVariant &page, const QVariantMap
&properties=QVariantMap())

</div>

<div class="ttdef">

**Definition** [pagestackattached.cpp:123](#l00123)

</div>

</div>

<div id="aclassPageStackAttached_html_a369e109fb872eb7df90c8f103fb22475"
class="ttc">

<div class="ttname">

[PageStackAttached::pop](classPageStackAttached.html#a369e109fb872eb7df90c8f103fb22475)

</div>

<div class="ttdeci">

Q_INVOKABLE void pop(const QVariant &page=QVariant())

</div>

<div class="ttdef">

**Definition** [pagestackattached.cpp:135](#l00135)

</div>

</div>

<div id="aclassPageStackAttached_html_ab9e18deab6ced93cabcd72fb0de6381a"
class="ttc">

<div class="ttname">

[PageStackAttached::pageStack](classPageStackAttached.html#ab9e18deab6ced93cabcd72fb0de6381a)

</div>

<div class="ttdeci">

QQuickItem \* pageStack

</div>

<div class="ttdef">

**Definition**
[pagestackattached.h:53](pagestackattached_8h_source.html#l00053)

</div>

</div>

<div id="aclassPageStackAttached_html_aef230948808e2e3c82d667c7d8cb4ef3"
class="ttc">

<div class="ttname">

[PageStackAttached::clear](classPageStackAttached.html#aef230948808e2e3c82d667c7d8cb4ef3)

</div>

<div class="ttdeci">

Q_INVOKABLE void clear()

</div>

<div class="ttdef">

**Definition** [pagestackattached.cpp:153](#l00153)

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
