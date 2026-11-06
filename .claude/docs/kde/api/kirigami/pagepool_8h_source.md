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

pagepool.h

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

<span id="l00006"></span><span class="lineno">
6</span><span class="preprocessor">\#pragma once</span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno"> 7</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#include \<QObject\></span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include \<QPointer\></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QQuickItem\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment"> \* \qmltype PagePool</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"> \* \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> \* \brief A pool of Page items.</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \* Pages will be unique per url and the
items</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \* will be kept around unless explicitly
deleted.</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> \* Instances are C++ owned and can be
deleted only manually using deletePage().</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> \* Instance are unique per url: if you
need 2 different instances for a page</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \* url, you should instantiate them in
the traditional way</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> \* or use a different PagePool
instance.</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> \* \sa PagePoolAction</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00029" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00029"></span><span class="lineno">
<a href="classPagePool.html" class="line">29</a></span><span class="keyword">class
</span>PagePool : <span class="keyword">public</span> QObject

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>{

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> Q_OBJECT

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>
QML_ELEMENT<span class="comment"></span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> \* \qmlproperty url
PagePool::lastLoadedUrl</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> \* The last url that was loaded with
loadPage. Useful if you need</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> \* to have a "checked" state to buttons
or list items that</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> \* load the page when clicked.</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
<a href="classPagePool.html#ac81b7c4ff23b851a10b58bf3ae5b83a2"
class="line">40</a></span> Q_PROPERTY(QUrl
<a href="classPagePool.html#ac81b7c4ff23b851a10b58bf3ae5b83a2"
class="code hl_property">lastLoadedUrl</a> READ
<a href="classPagePool.html#ac81b7c4ff23b851a10b58bf3ae5b83a2"
class="code hl_property">lastLoadedUrl</a> NOTIFY lastLoadedUrlChanged
FINAL)

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> \* \qmlproperty Item
PagePool::lastLoadedItem</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> \* The last item that was loaded with
loadPage.</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
<a href="classPagePool.html#a25a6b82a5e3751f0d8673fb9f5f788a8"
class="line">47</a></span> Q_PROPERTY(QQuickItem
\*<a href="classPagePool.html#a25a6b82a5e3751f0d8673fb9f5f788a8"
class="code hl_property">lastLoadedItem</a> READ
<a href="classPagePool.html#a25a6b82a5e3751f0d8673fb9f5f788a8"
class="code hl_property">lastLoadedItem</a> NOTIFY lastLoadedItemChanged
FINAL)

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> \* \qmlproperty list\<Item\>
PagePool::items</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> \* All items loaded/managed by the
PagePool.</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> \* \since 5.84</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
<a href="classPagePool.html#a46acfec37626673dd64f0ba5357a571d"
class="line">55</a></span> Q_PROPERTY(QList\<QQuickItem \*\>
<a href="classPagePool.html#a46acfec37626673dd64f0ba5357a571d"
class="code hl_property">items</a> READ
<a href="classPagePool.html#a46acfec37626673dd64f0ba5357a571d"
class="code hl_property">items</a> NOTIFY itemsChanged FINAL)

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> \* \qmlproperty list\<url\>
PagePool::urls</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> \* All page URLs loaded/managed by the
PagePool.</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> \* \since 5.84</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
<a href="classPagePool.html#a738882641fb27ade939bf8b2ace2b2f2"
class="line">63</a></span> Q_PROPERTY(QList\<QUrl\>
<a href="classPagePool.html#a738882641fb27ade939bf8b2ace2b2f2"
class="code hl_property">urls</a> READ
<a href="classPagePool.html#a738882641fb27ade939bf8b2ace2b2f2"
class="code hl_property">urls</a> NOTIFY urlsChanged FINAL)

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> \* \qmlproperty bool
PagePool::cachePages</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> \* If \c true (default) the pages will
be kept around, will have C++ ownership and</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> \* only one instance per page will be
created.</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> \* If \c false the pages will have
Javascript ownership (thus deleted on pop by the</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> \* page stacks) and each call to
loadPage will create a new page instance. When</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> \* cachePages is false, Components get
cached nevertheless.</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
<a href="classPagePool.html#ac6ca7fc100df05746bb64757ebdc3f2a"
class="line">74</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span>
<a href="classPagePool.html#ac6ca7fc100df05746bb64757ebdc3f2a"
class="code hl_property">cachePages</a> READ
<a href="classPagePool.html#ac6ca7fc100df05746bb64757ebdc3f2a"
class="code hl_property">cachePages</a> WRITE setCachePages NOTIFY
cachePagesChanged FINAL)

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>public:

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>
PagePool(QObject \*parent = <span class="keywordtype">nullptr</span>);

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> ~PagePool()
override;

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> QUrl
<a href="classPagePool.html#ac81b7c4ff23b851a10b58bf3ae5b83a2"
class="code hl_property">lastLoadedUrl</a>() const;

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> QQuickItem
\*<a href="classPagePool.html#a25a6b82a5e3751f0d8673fb9f5f788a8"
class="code hl_property">lastLoadedItem</a>() const;

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>
QList\<QQuickItem \*\>
<a href="classPagePool.html#a46acfec37626673dd64f0ba5357a571d"
class="code hl_property">items</a>() const;

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span> QList\<QUrl\>
<a href="classPagePool.html#a738882641fb27ade939bf8b2ace2b2f2"
class="code hl_property">urls</a>() const;

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>
<span class="keywordtype">void</span>
setCachePages(<span class="keywordtype">bool</span> cache);

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>
<span class="keywordtype">bool</span>
<a href="classPagePool.html#ac6ca7fc100df05746bb64757ebdc3f2a"
class="code hl_property">cachePages</a>() const;

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"> \* \qmlmethod Item
PagePool::loadPage(string url, var callback)</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> \* Returns the instance of the item
defined in the QML file identified</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> \* by url, only one instance will be
made per url if cachePAges is true.</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> \* If the url is remote (i.e. http)
don't rely on the return value but</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> \* us the async callback instead.</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"> \* \a url full url of the item: it can
be a well formed Url, an</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"> \* absolute path or a relative one to
the path of the qml file the</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"> \* PagePool is instantiated from</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> \* \a callback If we are loading a
remote url, we can't have the</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> \* item immediately but will be passed
as a parameter to the provided</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> \* callback. Normally, don't set a
callback, use it only in case of</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"> \* remote urls</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="comment"> \* Return the page instance that will
have been created if necessary.</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"> \* If the url is remote it will return
null, as well will return null</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"> \* if the callback has been
provided</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span> Q_INVOKABLE
QQuickItem
\*<a href="classPagePool.html#a98ea854a97ca064c9382a0150f81f233"
class="code hl_function">loadPage</a>(const QString &url, QJSValue
callback = QJSValue());

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> \* \qmlmethod Item
PagePool::loadPageWithProperties(string url, variantMap properties, var
callback)</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span> Q_INVOKABLE
QQuickItem
\*<a href="classPagePool.html#af9ffcf884bddc830b2a5114b93a937cc"
class="code hl_function">loadPageWithProperties</a>(const QString &url,
const QVariantMap &properties, QJSValue callback = QJSValue());

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"> \* \qmlmethod url
PagePool::urlForPage(Item item)</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"> \* Returns the url of the page for the
given instance, empty if there is no correspondence</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span> Q_INVOKABLE
QUrl <a href="classPagePool.html#aa0b447759a5ec0ff6681d89aa97f2182"
class="code hl_function">urlForPage</a>(QQuickItem \*item) const;

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="comment"> \* \qmlmethod Item
PagePool::pageForUrl(url url)</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><span class="comment"> \* Returns the page associated with a
given URL, nullptr if there is no correspondence</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span> Q_INVOKABLE
QQuickItem
\*<a href="classPagePool.html#a1d731b2460faf56abf5313e24e2802d0"
class="code hl_function">pageForUrl</a>(const QUrl &url) const;

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span><span class="comment"> \* \qmlmethod bool
PagePool::contains(variant page)</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"> \* Return \c true if \a page is managed
by the PagePool</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
134</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span> Q_INVOKABLE
<span class="keywordtype">bool</span>
<a href="classPagePool.html#a81f87060a2315e1a8702ee6b720dd7c1"
class="code hl_function">contains</a>(const QVariant &page) const;

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
136</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="comment"> \* \qmlmethod void
PagePool::deletePage(variant page)</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
139</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
140</span><span class="comment"> \* Deletes \a page (only if is managed
by the pool).</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
141</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span> Q_INVOKABLE
<span class="keywordtype">void</span>
<a href="classPagePool.html#ac3464d883e9d92d7376d20419a257375"
class="code hl_function">deletePage</a>(const QVariant &page);

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
143</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
144</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="comment"> \* \qmlmethod url
PagePool::resolvedUrl(string file)</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="comment"> \* Returns the full url from an
absolute or relative path</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
148</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span> Q_INVOKABLE
QUrl <a href="classPagePool.html#ad1db98cb23ef7b5070ec461f30a6d971"
class="code hl_function">resolvedUrl</a>(const QString &file) const;

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
150</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno">
151</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno">
152</span><span class="comment"> \* \qmlmethod bool
PagePool::isLocalUrl(url url)</span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno">
153</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno">
154</span><span class="comment"> \* Returns \c true if the url
identifies a local resource (local file or a file inside Qt's resource
system).</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno">
155</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno">
156</span><span class="comment"> \* \c false if the url points to a
network location</span>

</div>

<div class="line">

<span id="l00157"></span><span class="lineno">
157</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span> Q_INVOKABLE
<span class="keywordtype">bool</span>
<a href="classPagePool.html#aeaedc310dc7d74ef84aaf50101791716"
class="code hl_function">isLocalUrl</a>(const QUrl &url);

</div>

<div class="line">

<span id="l00159"></span><span class="lineno">
159</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno">
160</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno">
161</span><span class="comment"> \* \qmlmethod void
PagePool::clear()</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno">
162</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno">
163</span><span class="comment"> \* Deletes all pages managed by the
pool.</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno">
164</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span> Q_INVOKABLE
<span class="keywordtype">void</span>
<a href="classPagePool.html#a8043cd9bde3da0eabe0328f5b109d007"
class="code hl_function">clear</a>();

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>Q_SIGNALS:

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>
<span class="keywordtype">void</span> lastLoadedUrlChanged();

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>
<span class="keywordtype">void</span> lastLoadedItemChanged();

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>
<span class="keywordtype">void</span> itemsChanged();

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>
<span class="keywordtype">void</span> urlsChanged();

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span>
<span class="keywordtype">void</span> cachePagesChanged();

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>private:

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span> QQuickItem
\*allocatePage(QQmlComponent \*component, const QVariantMap
&properties);

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span> QUrl
m_lastLoadedUrl;

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span>
QPointer\<QQuickItem\> m_lastLoadedItem;

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span> QHash\<QUrl,
QQuickItem \*\> m_itemForUrl;

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span> QHash\<QUrl,
QQmlComponent \*\> m_componentForUrl;

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>
QHash\<QQuickItem \*, QUrl\> m_urlForItem;

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>
<span class="keywordtype">bool</span> m_cachePages = true;

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span>};

</div>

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

**Definition** [pagepool.cpp:222](pagepool_8cpp_source.html#l00222)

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

**Definition** [pagepool.h:47](#l00047)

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

**Definition** [pagepool.h:55](#l00055)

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

**Definition** [pagepool.h:63](#l00063)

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

**Definition** [pagepool.cpp:280](pagepool_8cpp_source.html#l00280)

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

**Definition** [pagepool.cpp:227](pagepool_8cpp_source.html#l00227)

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

**Definition** [pagepool.cpp:78](pagepool_8cpp_source.html#l00078)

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

**Definition** [pagepool.cpp:217](pagepool_8cpp_source.html#l00217)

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

**Definition** [pagepool.cpp:241](pagepool_8cpp_source.html#l00241)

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

**Definition** [pagepool.h:74](#l00074)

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

**Definition** [pagepool.h:40](#l00040)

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

**Definition** [pagepool.cpp:200](pagepool_8cpp_source.html#l00200)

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

**Definition** [pagepool.cpp:212](pagepool_8cpp_source.html#l00212)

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

**Definition** [pagepool.cpp:124](pagepool_8cpp_source.html#l00124)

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
