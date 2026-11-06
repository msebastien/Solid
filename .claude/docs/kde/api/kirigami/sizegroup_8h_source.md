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

sizegroup.h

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2020 Carson
Black \<uhhadd@gmail.com\></span>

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
7</span><span class="preprocessor">\#pragma once</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include \<QMap\></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QObject\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<QPair\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include \<QPointer\></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="preprocessor">\#include
\<QQmlListProperty\></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="preprocessor">\#include
\<QQmlParserStatus\></span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="preprocessor">\#include \<QQuickItem\></span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \* \qmltype SizeGroup</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \* \inqmlmodule
org.kde.kirigami.layouts</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> \* \brief SizeGroup is a utility object
that makes groups of items request the same size.</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00023" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00023"></span><span class="lineno">
<a href="classSizeGroup.html" class="line">23</a></span><span class="keyword">class
</span><a href="classSizeGroup.html" class="code hl_class">SizeGroup</a>
: <span class="keyword">public</span> QObject,
<span class="keyword">public</span> QQmlParserStatus

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>{

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> Q_OBJECT

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> QML_ELEMENT

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>
Q_INTERFACES(QQmlParserStatus)

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="keyword">public</span>:

</div>

<div id="foldopen00030" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00030"></span><span class="lineno">
<a href="classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667b"
class="line">30</a></span> <span class="keyword">enum</span>
<a href="classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667b"
class="code hl_enumeration">Mode</a> {

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> None = 0,
<span class="comment">/// SizeGroup does nothing</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> <a
href="classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667baf345fb3a0275a7870d577702927affff"
class="line">32</a></span> <a
href="classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667baf345fb3a0275a7870d577702927affff"
class="code hl_enumvalue">Width</a> = 1, <span class="comment">///
SizeGroup syncs item widths</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> <a
href="classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667ba2ecfb25380e83bde2a3c8aea9e757c82"
class="line">33</a></span> <a
href="classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667ba2ecfb25380e83bde2a3c8aea9e757c82"
class="code hl_enumvalue">Height</a> = 2, <span class="comment">///
SizeGroup syncs item heights</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> <a
href="classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667baefa06dec7e4643b249fbdb03435f530f"
class="line">34</a></span> <a
href="classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667baefa06dec7e4643b249fbdb03435f530f"
class="code hl_enumvalue">Both</a> = 3, <span class="comment">///
SizeGroup syncs both item widths and heights</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> };

</div>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> Q_ENUM(Mode)

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>
Q_DECLARE_FLAGS(Modes, Mode)

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="keyword">private</span>:

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span> Mode m_mode =
None;

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
QList\<QPointer\<QQuickItem\>\> m_items;

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>
QMap\<QQuickItem \*, QPair\<QMetaObject::Connection,
QMetaObject::Connection\>\> m_connections;

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="keyword">public</span>:<span class="comment"></span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> \* \qmlproperty enumeration
SizeGroup::mode</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> \* Which dimensions this SizeGroup
should adjust.</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> \* Possible values are:</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> \* \list</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> \* \li None: SizeGroup does
nothing</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> \* \li Width: SizeGroup syncs item
widths</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> \* \li Height: SizeGroup syncs item
heights</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \* \li Both: SizeGroup syncs both item
widths and heights</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> \* \endlist</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
<a href="classSizeGroup.html#afe85feed6ff27721d020de4a0ecfafdc"
class="line">57</a></span>
Q_PROPERTY(<a href="classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667b"
class="code hl_enumeration">Mode</a>
<a href="classSizeGroup.html#afe85feed6ff27721d020de4a0ecfafdc"
class="code hl_property">mode</a> MEMBER m_mode NOTIFY modeChanged
FINAL)

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> Q_SIGNAL
<span class="keywordtype">void</span> modeChanged();

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> \* \qmlproperty list\<Item\>
SizeGroup::items</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> \* Which items this SizeGroup should
adjust</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
<a href="classSizeGroup.html#a5b7b8ce628ce17d6ca72ad9d6e8b410b"
class="line">64</a></span> Q_PROPERTY(QQmlListProperty\<QQuickItem\>
<a href="classSizeGroup.html#a5b7b8ce628ce17d6ca72ad9d6e8b410b"
class="code hl_property">items</a> READ
<a href="classSizeGroup.html#a5b7b8ce628ce17d6ca72ad9d6e8b410b"
class="code hl_property">items</a> CONSTANT FINAL)

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>
QQmlListProperty\<QQuickItem\>
<a href="classSizeGroup.html#a5b7b8ce628ce17d6ca72ad9d6e8b410b"
class="code hl_property">items</a>();

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
<span class="keywordtype">void</span>
adjustItems(<a href="classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667b"
class="code hl_enumeration">Mode</a> whatChanged);

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>
<span class="keywordtype">void</span> connectItem(QQuickItem \*item);

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> \* \qmlmethod void
SizeGroup::relayout()</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> \* Forces the SizeGroup to relayout
items.</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> \* Normally this is never needed as the
SizeGroup automatically</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> \* relayout items as they're added and
their sizes change.</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> Q_INVOKABLE
<span class="keywordtype">void</span>
<a href="classSizeGroup.html#a3e27e313b6d0fccfd6b485d53148d396"
class="code hl_function">relayout</a>();

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>
<span class="keywordtype">void</span> classBegin()<span class="keyword">
override</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="keyword"> </span>{

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> }

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>
<span class="keywordtype">void</span> componentComplete()
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="keyword">private</span>:

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>
<span class="keyword">static</span>
<span class="keywordtype">void</span>
appendItem(QQmlListProperty\<QQuickItem\> \*prop, QQuickItem \*value);

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>
<span class="keyword">static</span> qsizetype
itemCount(QQmlListProperty\<QQuickItem\> \*prop);

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>
<span class="keyword">static</span> QQuickItem
\*itemAt(QQmlListProperty\<QQuickItem\> \*prop, qsizetype index);

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
<span class="keyword">static</span>
<span class="keywordtype">void</span>
clearItems(QQmlListProperty\<QQuickItem\> \*prop);

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>};

</div>

</div>

<div id="aclassSizeGroup_html" class="ttc">

<div class="ttname">

[SizeGroup](classSizeGroup.html)

</div>

<div class="ttdoc">

SizeGroup is a utility object that makes groups of items request the
same size.

</div>

<div class="ttdef">

**Definition** [sizegroup.h:24](#l00023)

</div>

</div>

<div id="aclassSizeGroup_html_a3e27e313b6d0fccfd6b485d53148d396"
class="ttc">

<div class="ttname">

[SizeGroup::relayout](classSizeGroup.html#a3e27e313b6d0fccfd6b485d53148d396)

</div>

<div class="ttdeci">

Q_INVOKABLE void relayout()

</div>

<div class="ttdef">

**Definition** [sizegroup.cpp:60](sizegroup_8cpp_source.html#l00060)

</div>

</div>

<div id="aclassSizeGroup_html_a5b7b8ce628ce17d6ca72ad9d6e8b410b"
class="ttc">

<div class="ttname">

[SizeGroup::items](classSizeGroup.html#a5b7b8ce628ce17d6ca72ad9d6e8b410b)

</div>

<div class="ttdeci">

QQmlListProperty\< QQuickItem \> items

</div>

<div class="ttdef">

**Definition** [sizegroup.h:64](#l00064)

</div>

</div>

<div id="aclassSizeGroup_html_ada52813c7f2876a7d6b36e4ff162667b"
class="ttc">

<div class="ttname">

[SizeGroup::Mode](classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667b)

</div>

<div class="ttdeci">

Mode

</div>

<div class="ttdef">

**Definition** [sizegroup.h:30](#l00030)

</div>

</div>

<div id="aclassSizeGroup_html_ada52813c7f2876a7d6b36e4ff162667ba2ecfb25380e83bde2a3c8aea9e757c82"
class="ttc">

<div class="ttname">

[SizeGroup::Height](classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667ba2ecfb25380e83bde2a3c8aea9e757c82)

</div>

<div class="ttdeci">

@ Height

</div>

<div class="ttdoc">

SizeGroup syncs item widths.

</div>

<div class="ttdef">

**Definition** [sizegroup.h:33](#l00033)

</div>

</div>

<div id="aclassSizeGroup_html_ada52813c7f2876a7d6b36e4ff162667baefa06dec7e4643b249fbdb03435f530f"
class="ttc">

<div class="ttname">

[SizeGroup::Both](classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667baefa06dec7e4643b249fbdb03435f530f)

</div>

<div class="ttdeci">

@ Both

</div>

<div class="ttdoc">

SizeGroup syncs item heights.

</div>

<div class="ttdef">

**Definition** [sizegroup.h:34](#l00034)

</div>

</div>

<div id="aclassSizeGroup_html_ada52813c7f2876a7d6b36e4ff162667baf345fb3a0275a7870d577702927affff"
class="ttc">

<div class="ttname">

[SizeGroup::Width](classSizeGroup.html#ada52813c7f2876a7d6b36e4ff162667baf345fb3a0275a7870d577702927affff)

</div>

<div class="ttdeci">

@ Width

</div>

<div class="ttdoc">

SizeGroup does nothing.

</div>

<div class="ttdef">

**Definition** [sizegroup.h:32](#l00032)

</div>

</div>

<div id="aclassSizeGroup_html_afe85feed6ff27721d020de4a0ecfafdc"
class="ttc">

<div class="ttname">

[SizeGroup::mode](classSizeGroup.html#afe85feed6ff27721d020de4a0ecfafdc)

</div>

<div class="ttdeci">

Mode mode

</div>

<div class="ttdef">

**Definition** [sizegroup.h:57](#l00057)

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
