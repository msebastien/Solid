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

scenepositionattached.cpp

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
3</span><span class="comment"> \* SPDX-FileCopyrightText: 2023 ivan
tkachenko \<me@ratijas.tk\></span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno">
5</span><span class="comment"> \* SPDX-License-Identifier:
LGPL-2.0-or-later</span>

</div>

<div class="line">

<span id="l00006"></span><span class="lineno">
6</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno"> 7</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#include
"scenepositionattached.h"</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include \<QDebug\></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QQuickItem\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span>ScenePositionAttached::ScenePositionAttached(QObject \*parent)

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span> :
QObject(parent)

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>{

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span> m_item =
qobject_cast\<QQuickItem \*\>(parent);

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>
connectAncestors(m_item);

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>}

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span>ScenePositionAttached::~ScenePositionAttached()

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>{

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>}

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>qreal <a
href="classScenePositionAttached.html#a153f256ccadace93f0c9b439975788ed"
class="code hl_property">ScenePositionAttached::x</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> qreal <a
href="classScenePositionAttached.html#a153f256ccadace93f0c9b439975788ed"
class="code hl_property">x</a> = 0.0;

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> QQuickItem
\*item = m_item;

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>
<span class="keywordflow">while</span> (item) {

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span> <a
href="classScenePositionAttached.html#a153f256ccadace93f0c9b439975788ed"
class="code hl_property">x</a> += item-\>x();

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> item =
item-\>parentItem();

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> }

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>
<span class="keywordflow">return</span> <a
href="classScenePositionAttached.html#a153f256ccadace93f0c9b439975788ed"
class="code hl_property">x</a>;

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>}

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>qreal <a
href="classScenePositionAttached.html#a00de606f3034dc3158fcfef3af0f2196"
class="code hl_property">ScenePositionAttached::y</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span> qreal <a
href="classScenePositionAttached.html#a00de606f3034dc3158fcfef3af0f2196"
class="code hl_property">y</a> = 0.0;

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> QQuickItem
\*item = m_item;

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
<span class="keywordflow">while</span> (item) {

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> <a
href="classScenePositionAttached.html#a00de606f3034dc3158fcfef3af0f2196"
class="code hl_property">y</a> += item-\>y();

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> item =
item-\>parentItem();

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> }

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>
<span class="keywordflow">return</span> <a
href="classScenePositionAttached.html#a00de606f3034dc3158fcfef3af0f2196"
class="code hl_property">y</a>;

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>}

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="keywordtype">void</span>
ScenePositionAttached::connectAncestors(QQuickItem \*item)

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>{

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
<span class="keywordflow">if</span> (!item) {

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span> }

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span> QQuickItem
\*ancestor = item;

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>
<span class="keywordflow">while</span> (ancestor) {

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span> m_ancestors
\<\< ancestor;

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
connect(ancestor, &QQuickItem::xChanged,
<span class="keyword">this</span>, &ScenePositionAttached::xChanged);

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>
connect(ancestor, &QQuickItem::yChanged,
<span class="keyword">this</span>, &ScenePositionAttached::yChanged);

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>
connect(ancestor, &QQuickItem::parentChanged,
<span class="keyword">this</span>, \[<span class="keyword">this</span>,
ancestor\]() {

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
<span class="keywordflow">while</span> (!m_ancestors.isEmpty()) {

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span> QQuickItem
\*last = m_ancestors.takeLast();

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>
<span class="comment">// Disconnect the item which had its parent
changed too,</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>
<span class="comment">// because connectAncestors() would reconnect it
next.</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>
disconnect(last, <span class="keyword">nullptr</span>,
<span class="keyword">this</span>,
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
<span class="keywordflow">if</span> (last == ancestor) {

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> }

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> }

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>
connectAncestors(ancestor);

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span> Q_EMIT
xChanged();

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> Q_EMIT
yChanged();

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span> });

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> ancestor =
ancestor-\>parentItem();

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> }

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>}

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><a href="classScenePositionAttached.html"
class="code hl_class">ScenePositionAttached</a>
\*ScenePositionAttached::qmlAttachedProperties(QObject
\*<span class="keywordtype">object</span>)

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>{

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
<span class="keywordflow">return</span> <span class="keyword">new</span>
ScenePositionAttached(<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>}

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="preprocessor">\#include
"moc_scenepositionattached.cpp"</span>

</div>

<div id="aclassScenePositionAttached_html" class="ttc">

<div class="ttname">

[ScenePositionAttached](classScenePositionAttached.html)

</div>

<div class="ttdoc">

An attached property that contains the information about the scene
position of the item.

</div>

<div class="ttdef">

**Definition**
[scenepositionattached.h:30](scenepositionattached_8h_source.html#l00029)

</div>

</div>

<div id="aclassScenePositionAttached_html_a00de606f3034dc3158fcfef3af0f2196"
class="ttc">

<div class="ttname">

[ScenePositionAttached::y](classScenePositionAttached.html#a00de606f3034dc3158fcfef3af0f2196)

</div>

<div class="ttdeci">

qreal y

</div>

<div class="ttdef">

**Definition**
[scenepositionattached.h:49](scenepositionattached_8h_source.html#l00049)

</div>

</div>

<div id="aclassScenePositionAttached_html_a153f256ccadace93f0c9b439975788ed"
class="ttc">

<div class="ttname">

[ScenePositionAttached::x](classScenePositionAttached.html#a153f256ccadace93f0c9b439975788ed)

</div>

<div class="ttdeci">

QML_ELEMENTqreal x

</div>

<div class="ttdef">

**Definition**
[scenepositionattached.h:42](scenepositionattached_8h_source.html#l00042)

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
