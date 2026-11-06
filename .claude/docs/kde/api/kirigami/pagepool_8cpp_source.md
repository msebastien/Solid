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

pagepool.cpp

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2019 Marco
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
7</span><span class="preprocessor">\#include "pagepool.h"</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include \<QDebug\></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QQmlComponent\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<QQmlContext\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include \<QQmlEngine\></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="preprocessor">\#include \<QQmlProperty\></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="preprocessor">\#include "loggingcategory.h"</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span>PagePool::PagePool(QObject \*parent)

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span> :
QObject(parent)

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>{

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>}

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span>PagePool::~PagePool()

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>{

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>
<span class="keywordflow">for</span> (QQmlComponent \*component :
std::as_const(m_componentForUrl)) {

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>
component-\>deleteLater();

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> }

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>
m_componentForUrl.clear();

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>
<span class="keywordflow">for</span> (QQuickItem \*item :
std::as_const(m_itemForUrl)) {

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>
<span class="keywordflow">if</span> (!item-\>parentItem()) {

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>
item-\>deleteLater();

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>
QQmlEngine::setObjectOwnership(item, QQmlEngine::JavaScriptOwnership);

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> }

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> }

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>
m_itemForUrl.clear();

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>}

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>QUrl
<a href="classPagePool.html#ac81b7c4ff23b851a10b58bf3ae5b83a2"
class="code hl_property">PagePool::lastLoadedUrl</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
<span class="keywordflow">return</span> m_lastLoadedUrl;

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>}

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>QQuickItem
\*<a href="classPagePool.html#a25a6b82a5e3751f0d8673fb9f5f788a8"
class="code hl_property">PagePool::lastLoadedItem</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>
<span class="keywordflow">return</span> m_lastLoadedItem;

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>}

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span>QList\<QQuickItem \*\>
<a href="classPagePool.html#a46acfec37626673dd64f0ba5357a571d"
class="code hl_property">PagePool::items</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
<span class="keywordflow">return</span> m_itemForUrl.values();

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>}

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>QList\<QUrl\>
<a href="classPagePool.html#a738882641fb27ade939bf8b2ace2b2f2"
class="code hl_property">PagePool::urls</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>
<span class="keywordflow">return</span> m_urlForItem.values();

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>}

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="keywordtype">void</span>
PagePool::setCachePages(<span class="keywordtype">bool</span> cache)

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>{

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>
<span class="keywordflow">if</span> (cache == m_cachePages) {

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span> }

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>
<span class="keywordflow">if</span> (cache) {

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>
<a href="classPagePool.html#a8043cd9bde3da0eabe0328f5b109d007"
class="code hl_function">clear</a>();

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> }

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> m_cachePages =
cache;

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> Q_EMIT
cachePagesChanged();

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>}

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="keywordtype">bool</span>
<a href="classPagePool.html#ac6ca7fc100df05746bb64757ebdc3f2a"
class="code hl_property">PagePool::cachePages</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>
<span class="keywordflow">return</span> m_cachePages;

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>}

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>

</div>

<div id="foldopen00078" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00078"></span><span class="lineno">
<a href="classPagePool.html#a98ea854a97ca064c9382a0150f81f233"
class="line">78</a></span>QQuickItem
\*<a href="classPagePool.html#a98ea854a97ca064c9382a0150f81f233"
class="code hl_function">PagePool::loadPage</a>(<span class="keyword">const</span>
QString &url, QJSValue callback)

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>{

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>
<span class="keywordflow">return</span>
<a href="classPagePool.html#af9ffcf884bddc830b2a5114b93a937cc"
class="code hl_function">loadPageWithProperties</a>(url, QVariantMap(),
callback);

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>}

</div>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>QQuickItem
\*PagePool::allocatePage(QQmlComponent \*component,
<span class="keyword">const</span> QVariantMap &properties)

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>{

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>
<span class="keyword">const</span> <span class="keyword">auto</span> ctx
= qmlContext(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> Q_ASSERT(ctx);

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span> QObject \*obj =
component-\>createWithInitialProperties(properties, ctx);

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>
<span class="keywordflow">if</span> (!obj \|\| component-\>isError()) {

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>
qCWarning(KirigamiControlsLog) \<\< component-\>errors();

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>
<span class="keywordflow">if</span> (obj) {

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>
obj-\>deleteLater();

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> }

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> }

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span> QQuickItem
\*item = qobject_cast\<QQuickItem \*\>(obj);

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>
<span class="keywordflow">if</span> (!item) {

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>
qCWarning(KirigamiControlsLog) \<\< <span class="stringliteral">"Storing
Non-QQuickItem in PagePool not supported"</span>;

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>
obj-\>deleteLater();

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span> }

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
<span class="keywordflow">if</span> (m_cachePages) {

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>
QQmlEngine::setObjectOwnership(item, QQmlEngine::CppOwnership);

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
m_itemForUrl\[component-\>url()\] = item;

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
m_urlForItem\[item\] = component-\>url();

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span> Q_EMIT
itemsChanged();

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span> Q_EMIT
urlsChanged();

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
QQmlEngine::setObjectOwnership(item, QQmlEngine::JavaScriptOwnership);

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span> }

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>
m_lastLoadedUrl = component-\>url();

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>
m_lastLoadedItem = item;

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span> Q_EMIT
lastLoadedUrlChanged();

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span> Q_EMIT
lastLoadedItemChanged();

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>
<span class="keywordflow">return</span> item;

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>}

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>

</div>

<div id="foldopen00124" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00124"></span><span class="lineno">
<a href="classPagePool.html#af9ffcf884bddc830b2a5114b93a937cc"
class="line">124</a></span>QQuickItem
\*<a href="classPagePool.html#af9ffcf884bddc830b2a5114b93a937cc"
class="code hl_function">PagePool::loadPageWithProperties</a>(<span class="keyword">const</span>
QString &url, <span class="keyword">const</span> QVariantMap
&properties, QJSValue callback)

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>{

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
engine = qmlEngine(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>
Q_ASSERT(engine);

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>
<span class="keyword">const</span> QUrl actualUrl =
<a href="classPagePool.html#ad1db98cb23ef7b5070ec461f30a6d971"
class="code hl_function">resolvedUrl</a>(url);

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>
<span class="keyword">auto</span> found = m_itemForUrl.find(actualUrl);

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>
<span class="keywordflow">if</span> (found != m_itemForUrl.end()) {

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>
m_lastLoadedUrl = found.key();

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>
m_lastLoadedItem = found.value();

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>
<span class="keywordflow">if</span> (callback.isCallable()) {

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span> QJSValueList
args = {engine-\>newQObject(found.value())};

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>
callback.call(args);

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span> Q_EMIT
lastLoadedUrlChanged();

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span> Q_EMIT
lastLoadedItemChanged();

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>
<span class="comment">// We could return the item, but for api coherence
return null</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span> Q_EMIT
lastLoadedUrlChanged();

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span> Q_EMIT
lastLoadedItemChanged();

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>
<span class="keywordflow">return</span> found.value();

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span> }

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span> }

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>
<span class="comment">// Note component-\>url() and actualUrl will be
the same.</span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span> QQmlComponent
\*&component = m_componentForUrl\[actualUrl\];

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>
<span class="keywordflow">if</span> (!component) {

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span> component =
<span class="keyword">new</span> QQmlComponent(engine, actualUrl,
QQmlComponent::PreferSynchronous);

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span> }

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>
<span class="keywordflow">if</span> (component-\>status() ==
QQmlComponent::Loading) {

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>
<span class="keywordflow">if</span> (!callback.isCallable()) {

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>
component-\>deleteLater();

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>
m_componentForUrl.remove(component-\>url());

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span> }

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span>
connect(component, &QQmlComponent::statusChanged,
<span class="keyword">this</span>, \[<span class="keyword">this</span>,
engine, component, callback, properties\](QQmlComponent::Status status)
<span class="keyword">mutable</span> {

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span>
<span class="keywordflow">if</span> (status != QQmlComponent::Ready) {

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>
qCWarning(KirigamiControlsLog) \<\< component-\>errors();

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>
m_componentForUrl.remove(component-\>url());

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>
component-\>deleteLater();

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span> }

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span> QQuickItem
\*item = allocatePage(component, properties);

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>
<span class="keywordflow">if</span> (item) {

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span> QJSValueList
args = {engine-\>newQObject(item)};

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span>
callback.call(args);

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span> }

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span> });

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span>

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (component-\>status() !=
QQmlComponent::Ready) {

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>
qCWarning(KirigamiControlsLog) \<\< component-\>errors();

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span> }

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span> QQuickItem
\*item = allocatePage(component, properties);

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span>
<span class="keywordflow">if</span> (!item) {

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span> }

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span>

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span>
<span class="keywordflow">if</span> (callback.isCallable()) {

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span> QJSValueList
args = {engine-\>newQObject(item)};

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span>
callback.call(args);

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>
<span class="comment">// We could return the item, but for api coherence
return null</span>

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span> }

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span>
<span class="keywordflow">return</span> item;

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span>}

</div>

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span>

</div>

<div id="foldopen00200" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00200"></span><span class="lineno">
<a href="classPagePool.html#ad1db98cb23ef7b5070ec461f30a6d971"
class="line">200</a></span>QUrl
<a href="classPagePool.html#ad1db98cb23ef7b5070ec461f30a6d971"
class="code hl_function">PagePool::resolvedUrl</a>(<span class="keyword">const</span>
QString &stringUrl)<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00201"></span><span class="lineno">
201</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>
<span class="keyword">const</span> <span class="keyword">auto</span> ctx
= qmlContext(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span> Q_ASSERT(ctx);

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span>

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span> QUrl
actualUrl(stringUrl);

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span>
<span class="keywordflow">if</span> (actualUrl.scheme().isEmpty()) {

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span> actualUrl =
ctx-\>resolvedUrl(actualUrl);

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span> }

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span>
<span class="keywordflow">return</span> actualUrl;

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span>}

</div>

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span>

</div>

<div id="foldopen00212" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00212"></span><span class="lineno">
<a href="classPagePool.html#aeaedc310dc7d74ef84aaf50101791716"
class="line">212</a></span><span class="keywordtype">bool</span>
<a href="classPagePool.html#aeaedc310dc7d74ef84aaf50101791716"
class="code hl_function">PagePool::isLocalUrl</a>(<span class="keyword">const</span>
QUrl &url)

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span>{

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span>
<span class="keywordflow">return</span> url.isLocalFile() \|\|
url.scheme().isEmpty() \|\| url.scheme() ==
QStringLiteral(<span class="stringliteral">"qrc"</span>);

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span>}

</div>

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span>

</div>

<div id="foldopen00217" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00217"></span><span class="lineno">
<a href="classPagePool.html#aa0b447759a5ec0ff6681d89aa97f2182"
class="line">217</a></span>QUrl
<a href="classPagePool.html#aa0b447759a5ec0ff6681d89aa97f2182"
class="code hl_function">PagePool::urlForPage</a>(QQuickItem
\*item)<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00218"></span><span class="lineno">
218</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span>
<span class="keywordflow">return</span> m_urlForItem.value(item);

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span>}

</div>

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>

</div>

<div id="foldopen00222" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00222"></span><span class="lineno">
<a href="classPagePool.html#a1d731b2460faf56abf5313e24e2802d0"
class="line">222</a></span>QQuickItem
\*<a href="classPagePool.html#a1d731b2460faf56abf5313e24e2802d0"
class="code hl_function">PagePool::pageForUrl</a>(<span class="keyword">const</span>
QUrl &url)<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00223"></span><span class="lineno">
223</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span>
<span class="keywordflow">return</span>
m_itemForUrl.value(<a href="classPagePool.html#ad1db98cb23ef7b5070ec461f30a6d971"
class="code hl_function">resolvedUrl</a>(url.toString()),
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span>}

</div>

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>

</div>

<div id="foldopen00227" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00227"></span><span class="lineno">
<a href="classPagePool.html#a81f87060a2315e1a8702ee6b720dd7c1"
class="line">227</a></span><span class="keywordtype">bool</span>
<a href="classPagePool.html#a81f87060a2315e1a8702ee6b720dd7c1"
class="code hl_function">PagePool::contains</a>(<span class="keyword">const</span>
QVariant &page)<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00228"></span><span class="lineno">
228</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span>
<span class="keywordflow">if</span> (page.canConvert\<QQuickItem \*\>())
{

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span>
<span class="keywordflow">return</span>
m_urlForItem.contains(page.value\<QQuickItem \*\>());

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span>

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (page.canConvert\<QString\>()) {

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span>
<span class="keyword">const</span> QUrl actualUrl =
<a href="classPagePool.html#ad1db98cb23ef7b5070ec461f30a6d971"
class="code hl_function">resolvedUrl</a>(page.value\<QString\>());

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span>
<span class="keywordflow">return</span>
m_itemForUrl.contains(actualUrl);

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span>

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span> }

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span>}

</div>

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span>

</div>

<div id="foldopen00241" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00241"></span><span class="lineno">
<a href="classPagePool.html#ac3464d883e9d92d7376d20419a257375"
class="line">241</a></span><span class="keywordtype">void</span>
<a href="classPagePool.html#ac3464d883e9d92d7376d20419a257375"
class="code hl_function">PagePool::deletePage</a>(<span class="keyword">const</span>
QVariant &page)

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span>{

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span>
<span class="keywordflow">if</span>
(\!<a href="classPagePool.html#a81f87060a2315e1a8702ee6b720dd7c1"
class="code hl_function">contains</a>(page)) {

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span> }

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span> QQuickItem
\*item;

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span>
<span class="keywordflow">if</span> (page.canConvert\<QQuickItem \*\>())
{

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span> item =
page.value\<QQuickItem \*\>();

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (page.canConvert\<QString\>()) {

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span> QString url =
page.value\<QString\>();

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span>
<span class="keywordflow">if</span> (url.isEmpty()) {

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span> }

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span>
<span class="keyword">const</span> QUrl actualUrl =
<a href="classPagePool.html#ad1db98cb23ef7b5070ec461f30a6d971"
class="code hl_function">resolvedUrl</a>(page.value\<QString\>());

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span>

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span> item =
m_itemForUrl.value(actualUrl);

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span> }

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span>

</div>

<div class="line">

<span id="l00262"></span><span class="lineno"> 262</span>
<span class="keywordflow">if</span> (!item) {

</div>

<div class="line">

<span id="l00263"></span><span class="lineno"> 263</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span> }

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span>

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span>
<span class="keyword">const</span> QUrl url = m_urlForItem.value(item);

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span>

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span>
<span class="keywordflow">if</span> (url.isEmpty()) {

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span> }

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span>

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span>
m_itemForUrl.remove(url);

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span>
m_urlForItem.remove(item);

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span>
item-\>deleteLater();

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span>

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span> Q_EMIT
itemsChanged();

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span> Q_EMIT
urlsChanged();

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span>}

</div>

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span>

</div>

<div id="foldopen00280" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00280"></span><span class="lineno">
<a href="classPagePool.html#a8043cd9bde3da0eabe0328f5b109d007"
class="line">280</a></span><span class="keywordtype">void</span>
<a href="classPagePool.html#a8043cd9bde3da0eabe0328f5b109d007"
class="code hl_function">PagePool::clear</a>()

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span>{

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
<span class="keyword">auto</span> &component :
std::as_const(m_componentForUrl)) {

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span>
component-\>deleteLater();

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span> }

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span>
m_componentForUrl.clear();

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span>

</div>

<div class="line">

<span id="l00287"></span><span class="lineno"> 287</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
<span class="keyword">auto</span> &item : std::as_const(m_itemForUrl)) {

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span>
<span class="comment">// items that had been deparented are safe to
delete</span>

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> 289</span>
<span class="keywordflow">if</span> (!item-\>parentItem()) {

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span>
item-\>deleteLater();

</div>

<div class="line">

<span id="l00291"></span><span class="lineno"> 291</span> }

</div>

<div class="line">

<span id="l00292"></span><span class="lineno"> 292</span>
QQmlEngine::setObjectOwnership(item, QQmlEngine::JavaScriptOwnership);

</div>

<div class="line">

<span id="l00293"></span><span class="lineno"> 293</span> }

</div>

<div class="line">

<span id="l00294"></span><span class="lineno"> 294</span>
m_itemForUrl.clear();

</div>

<div class="line">

<span id="l00295"></span><span class="lineno"> 295</span>
m_urlForItem.clear();

</div>

<div class="line">

<span id="l00296"></span><span class="lineno"> 296</span>
m_lastLoadedUrl = QUrl();

</div>

<div class="line">

<span id="l00297"></span><span class="lineno"> 297</span>
m_lastLoadedItem = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00298"></span><span class="lineno"> 298</span>

</div>

<div class="line">

<span id="l00299"></span><span class="lineno"> 299</span> Q_EMIT
lastLoadedUrlChanged();

</div>

<div class="line">

<span id="l00300"></span><span class="lineno"> 300</span> Q_EMIT
lastLoadedItemChanged();

</div>

<div class="line">

<span id="l00301"></span><span class="lineno"> 301</span> Q_EMIT
itemsChanged();

</div>

<div class="line">

<span id="l00302"></span><span class="lineno"> 302</span> Q_EMIT
urlsChanged();

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> 303</span>}

</div>

</div>

<div class="line">

<span id="l00304"></span><span class="lineno"> 304</span>

</div>

<div class="line">

<span id="l00305"></span><span class="lineno">
305</span><span class="preprocessor">\#include "moc_pagepool.cpp"</span>

</div>

<div id="aclassPagePool_html_a1d731b2460faf56abf5313e24e2802d0"
class="ttc">

<div class="ttname">

[PagePool::pageForUrl](classPagePool.html#a1d731b2460faf56abf5313e24e2802d0)

</div>

<div class="ttdeci">

Q_INVOKABLE QQuickItem \* pageForUrl(const QUrl &url) const

</div>

<div class="ttdef">

**Definition** [pagepool.cpp:222](#l00222)

</div>

</div>

<div id="aclassPagePool_html_a25a6b82a5e3751f0d8673fb9f5f788a8"
class="ttc">

<div class="ttname">

[PagePool::lastLoadedItem](classPagePool.html#a25a6b82a5e3751f0d8673fb9f5f788a8)

</div>

<div class="ttdeci">

QQuickItem \* lastLoadedItem

</div>

<div class="ttdef">

**Definition** [pagepool.h:47](pagepool_8h_source.html#l00047)

</div>

</div>

<div id="aclassPagePool_html_a46acfec37626673dd64f0ba5357a571d"
class="ttc">

<div class="ttname">

[PagePool::items](classPagePool.html#a46acfec37626673dd64f0ba5357a571d)

</div>

<div class="ttdeci">

QList\< QQuickItem \* \> items

</div>

<div class="ttdef">

**Definition** [pagepool.h:55](pagepool_8h_source.html#l00055)

</div>

</div>

<div id="aclassPagePool_html_a738882641fb27ade939bf8b2ace2b2f2"
class="ttc">

<div class="ttname">

[PagePool::urls](classPagePool.html#a738882641fb27ade939bf8b2ace2b2f2)

</div>

<div class="ttdeci">

QList\< QUrl \> urls

</div>

<div class="ttdef">

**Definition** [pagepool.h:63](pagepool_8h_source.html#l00063)

</div>

</div>

<div id="aclassPagePool_html_a8043cd9bde3da0eabe0328f5b109d007"
class="ttc">

<div class="ttname">

[PagePool::clear](classPagePool.html#a8043cd9bde3da0eabe0328f5b109d007)

</div>

<div class="ttdeci">

Q_INVOKABLE void clear()

</div>

<div class="ttdef">

**Definition** [pagepool.cpp:280](#l00280)

</div>

</div>

<div id="aclassPagePool_html_a81f87060a2315e1a8702ee6b720dd7c1"
class="ttc">

<div class="ttname">

[PagePool::contains](classPagePool.html#a81f87060a2315e1a8702ee6b720dd7c1)

</div>

<div class="ttdeci">

Q_INVOKABLE bool contains(const QVariant &page) const

</div>

<div class="ttdef">

**Definition** [pagepool.cpp:227](#l00227)

</div>

</div>

<div id="aclassPagePool_html_a98ea854a97ca064c9382a0150f81f233"
class="ttc">

<div class="ttname">

[PagePool::loadPage](classPagePool.html#a98ea854a97ca064c9382a0150f81f233)

</div>

<div class="ttdeci">

Q_INVOKABLE QQuickItem \* loadPage(const QString &url, QJSValue
callback=QJSValue())

</div>

<div class="ttdef">

**Definition** [pagepool.cpp:78](#l00078)

</div>

</div>

<div id="aclassPagePool_html_aa0b447759a5ec0ff6681d89aa97f2182"
class="ttc">

<div class="ttname">

[PagePool::urlForPage](classPagePool.html#aa0b447759a5ec0ff6681d89aa97f2182)

</div>

<div class="ttdeci">

Q_INVOKABLE QUrl urlForPage(QQuickItem \*item) const

</div>

<div class="ttdef">

**Definition** [pagepool.cpp:217](#l00217)

</div>

</div>

<div id="aclassPagePool_html_ac3464d883e9d92d7376d20419a257375"
class="ttc">

<div class="ttname">

[PagePool::deletePage](classPagePool.html#ac3464d883e9d92d7376d20419a257375)

</div>

<div class="ttdeci">

Q_INVOKABLE void deletePage(const QVariant &page)

</div>

<div class="ttdef">

**Definition** [pagepool.cpp:241](#l00241)

</div>

</div>

<div id="aclassPagePool_html_ac6ca7fc100df05746bb64757ebdc3f2a"
class="ttc">

<div class="ttname">

[PagePool::cachePages](classPagePool.html#ac6ca7fc100df05746bb64757ebdc3f2a)

</div>

<div class="ttdeci">

bool cachePages

</div>

<div class="ttdef">

**Definition** [pagepool.h:74](pagepool_8h_source.html#l00074)

</div>

</div>

<div id="aclassPagePool_html_ac81b7c4ff23b851a10b58bf3ae5b83a2"
class="ttc">

<div class="ttname">

[PagePool::lastLoadedUrl](classPagePool.html#ac81b7c4ff23b851a10b58bf3ae5b83a2)

</div>

<div class="ttdeci">

QML_ELEMENTQUrl lastLoadedUrl

</div>

<div class="ttdef">

**Definition** [pagepool.h:40](pagepool_8h_source.html#l00040)

</div>

</div>

<div id="aclassPagePool_html_ad1db98cb23ef7b5070ec461f30a6d971"
class="ttc">

<div class="ttname">

[PagePool::resolvedUrl](classPagePool.html#ad1db98cb23ef7b5070ec461f30a6d971)

</div>

<div class="ttdeci">

Q_INVOKABLE QUrl resolvedUrl(const QString &file) const

</div>

<div class="ttdef">

**Definition** [pagepool.cpp:200](#l00200)

</div>

</div>

<div id="aclassPagePool_html_aeaedc310dc7d74ef84aaf50101791716"
class="ttc">

<div class="ttname">

[PagePool::isLocalUrl](classPagePool.html#aeaedc310dc7d74ef84aaf50101791716)

</div>

<div class="ttdeci">

Q_INVOKABLE bool isLocalUrl(const QUrl &url)

</div>

<div class="ttdef">

**Definition** [pagepool.cpp:212](#l00212)

</div>

</div>

<div id="aclassPagePool_html_af9ffcf884bddc830b2a5114b93a937cc"
class="ttc">

<div class="ttname">

[PagePool::loadPageWithProperties](classPagePool.html#af9ffcf884bddc830b2a5114b93a937cc)

</div>

<div class="ttdeci">

Q_INVOKABLE QQuickItem \* loadPageWithProperties(const QString &url,
const QVariantMap &properties, QJSValue callback=QJSValue())

</div>

<div class="ttdef">

**Definition** [pagepool.cpp:124](#l00124)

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
