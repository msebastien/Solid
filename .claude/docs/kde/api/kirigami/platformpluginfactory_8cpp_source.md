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

platformpluginfactory.cpp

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
"platformpluginfactory.h"</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include \<QCoreApplication\></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QDebug\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<QDir\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include \<QPluginLoader\></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="preprocessor">\#include \<QQuickStyle\></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="preprocessor">\#include
"kirigamiplatform_logging.h"</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="keyword">namespace </span>Kirigami

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>{

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="keyword">namespace </span>Platform

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>{

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span>PlatformPluginFactory::PlatformPluginFactory(QObject \*parent)

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span> :
QObject(parent)

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>{

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>}

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span>PlatformPluginFactory::~PlatformPluginFactory() =
<span class="keywordflow">default</span>;

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>

</div>

<div id="foldopen00029" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00029"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformPluginFactory.html#aea9297a6f655f9bef1daffbe874dd8b9"
class="line">29</a></span>PlatformPluginFactory \*<a
href="classKirigami_1_1Platform_1_1PlatformPluginFactory.html#aea9297a6f655f9bef1daffbe874dd8b9"
class="code hl_function">PlatformPluginFactory::findPlugin</a>(<span class="keyword">const</span>
QString &preferredName)

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>{

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>
<span class="keyword">static</span> QHash\<QString,
PlatformPluginFactory \*\> factories = QHash\<QString,
PlatformPluginFactory \*\>();

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> QString
pluginName = preferredName.isEmpty() ? QQuickStyle::name() :
preferredName;

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>
<span class="comment">// check for the plugin only once: it's an heavy
operation</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>
<span class="keywordflow">if</span> (<span class="keyword">auto</span>
it = factories.constFind(pluginName); it != factories.constEnd()) {

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>
<span class="keywordflow">return</span> it.value();

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> }

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>
<span class="comment">// Even plugins that aren't found are in the map,
so we know we shouldn't check again withthis expensive operation</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>
factories\[pluginName\] = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="preprocessor">\#ifdef
KIRIGAMI_BUILD_TYPE_STATIC</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>
<span class="keywordflow">for</span> (QObject \*staticPlugin :
QPluginLoader::staticInstances()) {

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
PlatformPluginFactory \*factory = qobject_cast\<PlatformPluginFactory
\*\>(staticPlugin);

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>
<span class="keywordflow">if</span> (factory) {

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>
factories\[pluginName\] = factory;

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> }

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> }

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="preprocessor">\#else</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
libraryPaths = QCoreApplication::libraryPaths();

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
QString &path : libraryPaths) {

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="preprocessor">\#ifdef Q_OS_ANDROID</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
<span class="keyword">const</span> QDir dir(path);

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="preprocessor">\#else</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
<span class="keyword">const</span> QDir dir(path +
QStringLiteral(<span class="stringliteral">"/kf6/kirigami/platform"</span>));

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="preprocessor">\#endif</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
fileNames = dir.entryList(QDir::Files);

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
QString &fileName : fileNames) {

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="preprocessor">\#ifdef Q_OS_ANDROID</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>
<span class="keywordflow">if</span>
(fileName.startsWith(QStringLiteral(<span class="stringliteral">"libplugins_kf6_kirigami_platform\_"</span>))
&& QLibrary::isLibrary(fileName)) {

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="preprocessor">\#endif</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
<span class="keywordflow">if</span> (!pluginName.isEmpty() &&
fileName.contains(pluginName)) {

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>
<span class="comment">// TODO: env variable too?</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> QPluginLoader
loader(dir.absoluteFilePath(fileName));

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> QObject
\*plugin = loader.instance();

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>
<span class="comment">// TODO: load actually a factory as plugin</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>
qCDebug(KirigamiPlatform) \<\< <span class="stringliteral">"Loading
style plugin from"</span> \<\< dir.absoluteFilePath(fileName);

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>
<span class="keywordflow">if</span> (<span class="keyword">auto</span>
factory = qobject_cast\<PlatformPluginFactory \*\>(plugin)) {

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>
factories\[pluginName\] = factory;

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> }

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> }

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="preprocessor">\#ifdef Q_OS_ANDROID</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> }

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="preprocessor">\#endif</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span> }

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>
<span class="comment">// Ensure we only load the first plugin from the
first plugin location.</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>
<span class="comment">// If we do not break here, we may end up loading
a different plugin</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>
<span class="comment">// in place of the first one.</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
<span class="keywordflow">if</span> (factories.value(pluginName) !=
<span class="keyword">nullptr</span>) {

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> }

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span> }

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="preprocessor">\#endif</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>
PlatformPluginFactory \*factory = factories.value(pluginName);

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>
<span class="keywordflow">if</span> (factory ==
<span class="keyword">nullptr</span>) {

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>
qCDebug(KirigamiPlatform) \<\< <span class="stringliteral">"Failed to
find a Kirigami platform plugin for style"</span> \<\<
QQuickStyle::name();

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span> }

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>
<span class="keywordflow">return</span> factory;

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>}

</div>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>}

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>}

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="preprocessor">\#include
"moc_platformpluginfactory.cpp"</span>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformPluginFactory_html_aea9297a6f655f9bef1daffbe874dd8b9"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformPluginFactory::findPlugin](classKirigami_1_1Platform_1_1PlatformPluginFactory.html#aea9297a6f655f9bef1daffbe874dd8b9)

</div>

<div class="ttdeci">

static PlatformPluginFactory \* findPlugin(const QString &pluginName={})

</div>

<div class="ttdef">

**Definition** [platformpluginfactory.cpp:29](#l00029)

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
