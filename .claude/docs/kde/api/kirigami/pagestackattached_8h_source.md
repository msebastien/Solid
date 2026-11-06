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

pagestackattached.h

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
4</span><span class="preprocessor">\#pragma once</span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno"> 5</span>

</div>

<div class="line">

<span id="l00006"></span><span class="lineno">
6</span><span class="preprocessor">\#include \<QJSValue\></span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno">
7</span><span class="preprocessor">\#include
\<QQuickAttachedPropertyPropagator\></span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#include \<QQuickItem\></span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include
\<qqmlregistration.h\></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="comment"> \* \qmltype PageStack</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment"> \* \inqmlmodule
org.kde.kirigami.layouts</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> \* \brief This attached property makes
possible to access from anywhere the</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> \* page stack this page was pushed
into.</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \* It can be an instance of PageRow
or</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \* a StackView from QtQuick
Controls.</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> \* \qml</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \* Kirigami.Page {</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> \* id: root</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> \* Button {</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> \* text: "Push Page"</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> \* onClicked:
Kirigami.PageStack.push(Qt.resolvedurl("AnotherPage"));</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> \* \endqml</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> \* \since 6.10</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00034" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00034"></span><span class="lineno">
<a href="classPageStackAttached.html" class="line">34</a></span><span class="keyword">class
</span>PageStackAttached : <span class="keyword">public</span>
QQuickAttachedPropertyPropagator

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>{

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> Q_OBJECT

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>
QML_NAMED_ELEMENT(PageStack)

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
QML_ATTACHED(PageStackAttached)

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>
QML_UNCREATABLE(<span class="stringliteral">""</span>)

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> \* \qmlattachedproperty Item
PageStack::pageStack</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> \* This property holds the pageStack
where this page was pushed.</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> \* It will point to the proper instance
in the parent hierarchy</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> \* and normally is not necessary to
explicitly write it.</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> \* Write on this property only if it's
desired this attached</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> \* property and those of all the
children to point to a different</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> \* PageRow or StackView</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
<a href="classPageStackAttached.html#ab9e18deab6ced93cabcd72fb0de6381a"
class="line">53</a></span> Q_PROPERTY(QQuickItem
\*<a href="classPageStackAttached.html#ab9e18deab6ced93cabcd72fb0de6381a"
class="code hl_property">pageStack</a> READ
<a href="classPageStackAttached.html#ab9e18deab6ced93cabcd72fb0de6381a"
class="code hl_property">pageStack</a> WRITE setPageStack NOTIFY
pageStackChanged)

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>public:

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> explicit
PageStackAttached(QObject \*parent);

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> QQuickItem
\*<a href="classPageStackAttached.html#ab9e18deab6ced93cabcd72fb0de6381a"
class="code hl_property">pageStack</a>() const;

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
<span class="keywordtype">void</span> setPageStack(QQuickItem
\*<a href="classPageStackAttached.html#ab9e18deab6ced93cabcd72fb0de6381a"
class="code hl_property">pageStack</a>);

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> \* \qmlattachedmethod void
PageStack::push(variant page, object properties)</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span> Q_INVOKABLE
<span class="keywordtype">void</span>
<a href="classPageStackAttached.html#a0a20757b57b6f005f3cc9ad6f306d19d"
class="code hl_function">push</a>(const QVariant &page, const
QVariantMap &properties = QVariantMap());

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> \* \qmlattachedmethod void
PageStack::replace(variant page, object properties)</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> Q_INVOKABLE
<span class="keywordtype">void</span>
<a href="classPageStackAttached.html#a36340d774e4a1f94a7c33b7a4a40f158"
class="code hl_function">replace</a>(const QVariant &page, const
QVariantMap &properties = QVariantMap());

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> \* \qmlattachedmethod void
PageStack::pop(variant page)</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span> Q_INVOKABLE
<span class="keywordtype">void</span>
<a href="classPageStackAttached.html#a369e109fb872eb7df90c8f103fb22475"
class="code hl_function">pop</a>(const QVariant &page = QVariant());

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> \* \qmlattachedmethod void
PageStack::clear()</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> Q_INVOKABLE
<span class="keywordtype">void</span>
<a href="classPageStackAttached.html#aef230948808e2e3c82d667c7d8cb4ef3"
class="code hl_function">clear</a>();

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> static
PageStackAttached \*qmlAttachedProperties(QObject
\*<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>protected:

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
<span class="keywordtype">bool</span> hasStackCapabilities(QQuickItem
\*candidate);

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>
<span class="keywordtype">void</span> propagatePageStack(QQuickItem
\*<a href="classPageStackAttached.html#ab9e18deab6ced93cabcd72fb0de6381a"
class="code hl_property">pageStack</a>);

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>
<span class="keywordtype">void</span>
attachedParentChange(QQuickAttachedPropertyPropagator \*newParent,
QQuickAttachedPropertyPropagator \*oldParent) override;

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>Q_SIGNALS:

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>
<span class="keywordtype">void</span> pageStackChanged();

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> \* \qmlattachedsignal
PageStack::closeDialog</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> \* Close the currently opened dialog,
which was opened with PageRow::pushDialogLayer.</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"> \* \since 6.20</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
<a href="classPageStackAttached.html#ab82973edadc6fcfa78a34c8c1730970c"
class="line">98</a></span> <span class="keywordtype">void</span>
<a href="classPageStackAttached.html#ab82973edadc6fcfa78a34c8c1730970c"
class="code hl_signal">closeDialog</a>();

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>private:

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>
QPointer\<QQuickItem\> m_pageStack;

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>
QPointer\<QQuickItem\> m_parentItem;

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>
<span class="keywordtype">bool</span> m_customStack = false;

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>};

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

**Definition**
[pagestackattached.cpp:111](pagestackattached_8cpp_source.html#l00111)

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

**Definition**
[pagestackattached.cpp:123](pagestackattached_8cpp_source.html#l00123)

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

**Definition**
[pagestackattached.cpp:135](pagestackattached_8cpp_source.html#l00135)

</div>

</div>

<div id="aclassPageStackAttached_html_ab82973edadc6fcfa78a34c8c1730970c"
class="ttc">

<div class="ttname">

[PageStackAttached::closeDialog](classPageStackAttached.html#ab82973edadc6fcfa78a34c8c1730970c)

</div>

<div class="ttdeci">

void closeDialog()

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

**Definition** [pagestackattached.h:53](#l00053)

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

**Definition**
[pagestackattached.cpp:153](pagestackattached_8cpp_source.html#l00153)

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
