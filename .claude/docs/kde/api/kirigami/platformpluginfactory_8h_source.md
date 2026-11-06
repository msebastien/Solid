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

platformpluginfactory.h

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
7</span><span class="preprocessor">\#ifndef
KIRIGAMI_PLATFORMPLUGINFACTORY_H</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#define
KIRIGAMI_PLATFORMPLUGINFACTORY_H</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QObject\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include
"kirigamiplatform_export.h"</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="keyword">class </span>QQmlEngine;

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="keyword">namespace </span>Kirigami

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>{

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="keyword">namespace </span>Platform

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>{

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="keyword">class
</span><a href="classKirigami_1_1Platform_1_1PlatformTheme.html"
class="code hl_class">PlatformTheme</a>;

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="keyword">class
</span><a href="classKirigami_1_1Platform_1_1Units.html"
class="code hl_class">Units</a>;

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \* \class
Kirigami::Platform::PlatformPluginFactory</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> \* \inheaderfile
Kirigami/Platform/PlatformPluginFactory</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> \* \inmodule KirigamiPlatform</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> \* \brief This class is reimplemented by
plugins to provide different implementations</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> \* of PlatformTheme.</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00031" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00031"></span><span class="lineno">
<a href="classKirigami_1_1Platform_1_1PlatformPluginFactory.html"
class="line">31</a></span><span class="keyword">class
</span>KIRIGAMIPLATFORM_EXPORT PlatformPluginFactory :
<span class="keyword">public</span> QObject

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>{

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> Q_OBJECT

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>
<span class="keyword">explicit</span> PlatformPluginFactory(QObject
\*parent = <span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>
~PlatformPluginFactory() <span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> \* Creates an instance of PlatformTheme
which can come out from</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> \* an implementation provided by a
plugin.</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> \* If this returns nullptr the
PlatformTheme will use a fallback</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> \* implementation that loads a theme
definition from a QML file.</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> \* \a parent The parent object of the
created PlatformTheme</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformPluginFactory.html#a8192766ec40087070bbd7cc980ae406f"
class="line">48</a></span> <span class="keyword">virtual</span>
<a href="classKirigami_1_1Platform_1_1PlatformTheme.html"
class="code hl_class">PlatformTheme</a> \*<a
href="classKirigami_1_1Platform_1_1PlatformPluginFactory.html#a8192766ec40087070bbd7cc980ae406f"
class="code hl_function">createPlatformTheme</a>(QObject \*parent) = 0;

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> \* Creates an instance of Units which
can come from an implementation</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> \* provided by a plugin</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \* \a parent The parent of the units
object</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformPluginFactory.html#a50a7a6f86e4b0cd9bfc118c1be9863c7"
class="line">56</a></span> <span class="keyword">virtual</span>
<a href="classKirigami_1_1Platform_1_1Units.html"
class="code hl_class">Units</a> \*<a
href="classKirigami_1_1Platform_1_1PlatformPluginFactory.html#a50a7a6f86e4b0cd9bfc118c1be9863c7"
class="code hl_function">createUnits</a>(QObject \*parent) = 0;

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> \* Finds the plugin providing units and
platformtheme for the current style</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> \* The plugin pointer is cached, so only
the first call is a potentially heavy operation</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> \* \a pluginName The name we want to
search for, if empty the name of</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> \* the current QtQuickControls style
will be searched.</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> \* Returns a pointer to the
PlatformPluginFactory of the current style.</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
<span class="keyword">static</span> PlatformPluginFactory \*<a
href="classKirigami_1_1Platform_1_1PlatformPluginFactory.html#aea9297a6f655f9bef1daffbe874dd8b9"
class="code hl_function">findPlugin</a>(<span class="keyword">const</span>
QString &pluginName = {});

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>};

</div>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>}

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>}

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span>QT_BEGIN_NAMESPACE

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="preprocessor">\#define PlatformPluginFactory_iid
"org.kde.kirigami.PlatformPluginFactory"</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span>Q_DECLARE_INTERFACE(<a href="classKirigami_1_1Platform_1_1PlatformPluginFactory.html"
class="code hl_class">Kirigami::Platform::PlatformPluginFactory</a>,
PlatformPluginFactory_iid)

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>QT_END_NAMESPACE

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="preprocessor">\#endif
</span><span class="comment">// PLATFORMPLUGINFACTORY_H</span>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformPluginFactory_html"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformPluginFactory](classKirigami_1_1Platform_1_1PlatformPluginFactory.html)

</div>

<div class="ttdoc">

This class is reimplemented by plugins to provide different
implementations of PlatformTheme.

</div>

<div class="ttdef">

**Definition** [platformpluginfactory.h:32](#l00031)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformPluginFactory_html_a50a7a6f86e4b0cd9bfc118c1be9863c7"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformPluginFactory::createUnits](classKirigami_1_1Platform_1_1PlatformPluginFactory.html#a50a7a6f86e4b0cd9bfc118c1be9863c7)

</div>

<div class="ttdeci">

virtual Units \* createUnits(QObject \*parent)=0

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformPluginFactory_html_a8192766ec40087070bbd7cc980ae406f"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformPluginFactory::createPlatformTheme](classKirigami_1_1Platform_1_1PlatformPluginFactory.html#a8192766ec40087070bbd7cc980ae406f)

</div>

<div class="ttdeci">

virtual PlatformTheme \* createPlatformTheme(QObject \*parent)=0

</div>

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

**Definition**
[platformpluginfactory.cpp:29](platformpluginfactory_8cpp_source.html#l00029)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html" class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme](classKirigami_1_1Platform_1_1PlatformTheme.html)

</div>

<div class="ttdoc">

This class is the base for color management in Kirigami, different
platforms can reimplement this cla...

</div>

<div class="ttdef">

**Definition** [platformtheme.h:47](platformtheme_8h_source.html#l00046)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1Units_html" class="ttc">

<div class="ttname">

[Kirigami::Platform::Units](classKirigami_1_1Platform_1_1Units.html)

</div>

<div class="ttdoc">

A set of values to define semantically sizes and durations.

</div>

<div class="ttdef">

**Definition** [units.h:83](units_8h_source.html#l00082)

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
