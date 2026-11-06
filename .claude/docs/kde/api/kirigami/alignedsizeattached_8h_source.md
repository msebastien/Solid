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

alignedsizeattached.h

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2018 Marco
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
7</span><span class="preprocessor">\#ifndef ALIGNEDSIZEATTACHED_H</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#define ALIGNEDSIZEATTACHED_H</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QObject\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<QQmlEngine\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include \<QQuickWindow\></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="keyword">class </span>QQuickItem;

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \* \qmltype AlignedSize</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \* \inqmlmodule
org.kde.kirigami.primitives</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \* \brief An attached property that
aligns a size on the physical pixel grid.</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \* Adjusts a size to the nearest one
perfectly aligned to the pixel grid</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> \* in case fractional scaling in
used.</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \* \qml</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> \* import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> \* Rectangle {</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> \* AlignedSize.width:
Units.gridUnit</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> \* AlignedSize.height: 1</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> \* \endqml</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> \* \since 6.20</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00035" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00035"></span><span class="lineno">
<a href="classAlignedSizeAttached.html" class="line">35</a></span><span class="keyword">class
</span>AlignedSizeAttached : <span class="keyword">public</span> QObject

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>{

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> Q_OBJECT

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
QML_ATTACHED(AlignedSizeAttached)

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>
QML_NAMED_ELEMENT(AlignedSize)

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>
QML_UNCREATABLE(<span class="stringliteral">""</span>)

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
43</span><span class="comment"> \* \qmlattachedproperty real
AlignedSize::width</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> \* The width of the item in logical
pixels</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> <a
href="classAlignedSizeAttached.html#ae8db6e9e628568a9ac8c7d54ccb8aca5"
class="line">48</a></span> Q_PROPERTY(qreal <a
href="classAlignedSizeAttached.html#ae8db6e9e628568a9ac8c7d54ccb8aca5"
class="code hl_property">width</a> READ <a
href="classAlignedSizeAttached.html#ae8db6e9e628568a9ac8c7d54ccb8aca5"
class="code hl_property">width</a> WRITE setWidth NOTIFY widthChanged
RESET resetWidth FINAL)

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
51</span><span class="comment"> \* \qmlattachedproperty real
AlignedSize::height</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> \* The height of the item in logical
pixels</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> <a
href="classAlignedSizeAttached.html#af472347844dea8816d203e19a6e3798d"
class="line">56</a></span> Q_PROPERTY(qreal <a
href="classAlignedSizeAttached.html#af472347844dea8816d203e19a6e3798d"
class="code hl_property">height</a> READ <a
href="classAlignedSizeAttached.html#af472347844dea8816d203e19a6e3798d"
class="code hl_property">height</a> WRITE setHeight NOTIFY heightChanged
RESET resetHeight FINAL)

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>public:

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> explicit
AlignedSizeAttached(QObject \*parent =
<span class="keywordtype">nullptr</span>);

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>
~AlignedSizeAttached() override;

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span> qreal <a
href="classAlignedSizeAttached.html#ae8db6e9e628568a9ac8c7d54ccb8aca5"
class="code hl_property">width</a>() const;

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>
<span class="keywordtype">void</span> setWidth(qreal <a
href="classAlignedSizeAttached.html#ae8db6e9e628568a9ac8c7d54ccb8aca5"
class="code hl_property">width</a>);

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>
<span class="keywordtype">void</span> resetWidth();

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> qreal <a
href="classAlignedSizeAttached.html#af472347844dea8816d203e19a6e3798d"
class="code hl_property">height</a>() const;

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
<span class="keywordtype">void</span> setHeight(qreal <a
href="classAlignedSizeAttached.html#af472347844dea8816d203e19a6e3798d"
class="code hl_property">height</a>);

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>
<span class="keywordtype">void</span> resetHeight();

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>
<span class="comment">// QML attached property</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> static
AlignedSizeAttached \*qmlAttachedProperties(QObject
\*<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>
<span class="keywordtype">bool</span> eventFilter(QObject \*watched,
QEvent \*event) override;

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>Q_SIGNALS:

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>
<span class="keywordtype">void</span> widthChanged();

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>
<span class="keywordtype">void</span> heightChanged();

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>private:

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> qreal
alignedWidth() const;

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> qreal
alignedHeight() const;

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>
<span class="keywordtype">void</span> dprChanged();

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span> QQuickItem
\*m_item = <span class="keywordtype">nullptr</span>;

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>
QPointer\<QQuickWindow\> m_window;

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> qreal m_dpr =
1.0;

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> qreal m_width =
-1.0;

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span> qreal m_height
= -1.0;

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>};

</div>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span>QML_DECLARE_TYPEINFO(AlignedSizeAttached,
QML_HAS_ATTACHED_PROPERTIES)

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="preprocessor">\#endif
</span><span class="comment">// ALIGNEDSIZEATTACHED_H</span>

</div>

<div id="aclassAlignedSizeAttached_html_ae8db6e9e628568a9ac8c7d54ccb8aca5"
class="ttc">

<div class="ttname">

[AlignedSizeAttached::width](classAlignedSizeAttached.html#ae8db6e9e628568a9ac8c7d54ccb8aca5)

</div>

<div class="ttdeci">

qreal width

</div>

<div class="ttdef">

**Definition** [alignedsizeattached.h:48](#l00048)

</div>

</div>

<div id="aclassAlignedSizeAttached_html_af472347844dea8816d203e19a6e3798d"
class="ttc">

<div class="ttname">

[AlignedSizeAttached::height](classAlignedSizeAttached.html#af472347844dea8816d203e19a6e3798d)

</div>

<div class="ttdeci">

qreal height

</div>

<div class="ttdef">

**Definition** [alignedsizeattached.h:56](#l00056)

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
