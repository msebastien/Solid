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

headerfooterlayout.h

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2023 Marco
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

<span id="l00007"></span><span class="lineno">
7</span><span class="preprocessor">\#ifndef HEADERFOOTERLAYOUT_H</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#define HEADERFOOTERLAYOUT_H</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QQuickItem\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<qtmetamacros.h\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"> \* \qmltype HeaderFooterLayout</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> \* \inqmlmodule
org.kde.kirigami.layouts</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> \* \inherits Item</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \* \brief Replicates a little part of
what Page does.</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \* It's a container with 3 properties,
header, contentItem and footer</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> \* which will be laid out oone on top of
each other.</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> \* It works better than a ColumnLayout
when the elements are to be</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \* defined by properties by the user,
which would require ugly</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> \* reparenting dances and container
items to</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> \* maintain the layout well
behaving.</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00028" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00028"></span><span class="lineno">
<a href="classHeaderFooterLayout.html" class="line">28</a></span><span class="keyword">class
</span>HeaderFooterLayout : <span class="keyword">public</span>
QQuickItem

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>{

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> Q_OBJECT

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>
QML_ELEMENT<span class="comment"></span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> \* \qmlproperty Item
HeaderFooterLayout::header</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> \* \brief This property holds the page
header item.</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> \* The header item is positioned to the
top,</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> \* and resized to the width of the page.
The default value is null.</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
<a href="classHeaderFooterLayout.html#a2c3ae6e92a86ad101cfd1df975f2f468"
class="line">39</a></span> Q_PROPERTY(QQuickItem
\*<a href="classHeaderFooterLayout.html#a2c3ae6e92a86ad101cfd1df975f2f468"
class="code hl_property">header</a> READ
<a href="classHeaderFooterLayout.html#a2c3ae6e92a86ad101cfd1df975f2f468"
class="code hl_property">header</a> WRITE setHeader NOTIFY headerChanged
FINAL)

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
42</span><span class="comment"> \* \qmlproperty Item
HeaderFooterLayout::contentItem</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> \* \brief This property holds the visual
content Item.</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> \* It will be resized both in width and
height with the layout resizing.</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> \* Its height will be resized to still
have room for the header and footer</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
<a href="classHeaderFooterLayout.html#ad4db1d9a9c3325acc664e7da47515adb"
class="line">48</a></span> Q_PROPERTY(QQuickItem
\*<a href="classHeaderFooterLayout.html#ad4db1d9a9c3325acc664e7da47515adb"
class="code hl_property">contentItem</a> READ
<a href="classHeaderFooterLayout.html#ad4db1d9a9c3325acc664e7da47515adb"
class="code hl_property">contentItem</a> WRITE setContentItem NOTIFY
contentItemChanged FINAL)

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
51</span><span class="comment"> \* \qmlproperty Item
HeaderFooterLayout::footer</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> \* \brief This property holds the page
footer item.</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \* The footer item is positioned to the
bottom,</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> \* and resized to the width of the page.
The default value is null.</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
<a href="classHeaderFooterLayout.html#a22deea68389a13ff62567cb2c25a1f6f"
class="line">57</a></span> Q_PROPERTY(QQuickItem
\*<a href="classHeaderFooterLayout.html#a22deea68389a13ff62567cb2c25a1f6f"
class="code hl_property">footer</a> READ
<a href="classHeaderFooterLayout.html#a22deea68389a13ff62567cb2c25a1f6f"
class="code hl_property">footer</a> WRITE setFooter NOTIFY footerChanged
FINAL)

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> \* \qmlproperty real
HeaderFooterLayout::spacing</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> \* \brief Space between contentItem and
the header and footer items.</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> \* The content Item of the page will be
positioned at this distance in pixels</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> \* from the header and footer Items. The
default value is zero.</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> \* \since 6.13</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
<a href="classHeaderFooterLayout.html#aa27b40c5524e95c195eaaf651b627cd4"
class="line">68</a></span> Q_PROPERTY(qreal
<a href="classHeaderFooterLayout.html#aa27b40c5524e95c195eaaf651b627cd4"
class="code hl_property">spacing</a> READ
<a href="classHeaderFooterLayout.html#aa27b40c5524e95c195eaaf651b627cd4"
class="code hl_property">spacing</a> WRITE setSpacing NOTIFY
spacingChanged FINAL)

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>public:

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>
HeaderFooterLayout(QQuickItem \*parent =
<span class="keywordtype">nullptr</span>);

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>
~HeaderFooterLayout() override;

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>
<span class="keywordtype">void</span> setHeader(QQuickItem \*item);

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> QQuickItem
\*<a href="classHeaderFooterLayout.html#a2c3ae6e92a86ad101cfd1df975f2f468"
class="code hl_property">header</a>();

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>
<span class="keywordtype">void</span> setContentItem(QQuickItem \*item);

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> QQuickItem
\*<a href="classHeaderFooterLayout.html#ad4db1d9a9c3325acc664e7da47515adb"
class="code hl_property">contentItem</a>();

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>
<span class="keywordtype">void</span> setFooter(QQuickItem \*item);

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> QQuickItem
\*<a href="classHeaderFooterLayout.html#a22deea68389a13ff62567cb2c25a1f6f"
class="code hl_property">footer</a>();

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>
<span class="keywordtype">void</span> setSpacing(qreal
<a href="classHeaderFooterLayout.html#aa27b40c5524e95c195eaaf651b627cd4"
class="code hl_property">spacing</a>);

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span> qreal
<a href="classHeaderFooterLayout.html#aa27b40c5524e95c195eaaf651b627cd4"
class="code hl_property">spacing</a>() const;

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> \* \qmlmethod void
HeaderFooterLayout::forceLayout()</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> \* \brief HeaderFooterLayout normally
positions its header, footer and</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"> \* contentItem once per frame (at polish
event). This method forces the it</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> \* to recalculate the layout
immediately.</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> Q_INVOKABLE
<span class="keywordtype">void</span>
<a href="classHeaderFooterLayout.html#a6e75eccf5b268f858853cc9136b0a005"
class="code hl_function">forceLayout</a>();

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>Q_SIGNALS:

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>
<span class="keywordtype">void</span> headerChanged();

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>
<span class="keywordtype">void</span> spacingChanged();

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>
<span class="keywordtype">void</span> contentItemChanged();

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>
<span class="keywordtype">void</span> footerChanged();

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>protected:

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>
<span class="keywordtype">void</span> geometryChange(const QRectF
&newGeometry, const QRectF &oldGeometry) override;

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>
<span class="keywordtype">void</span> componentComplete() override;

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>
<span class="keywordtype">void</span> updatePolish() override;

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>private:

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>
<span class="keywordtype">void</span> markAsDirty();

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
<span class="keywordtype">void</span> performLayout();

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
<span class="keywordtype">void</span> updateImplicitSize();

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
<span class="keywordtype">void</span> disconnectItem(QQuickItem \*item);

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>
QPointer\<QQuickItem\> m_header;

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>
QPointer\<QQuickItem\> m_contentItem;

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
QPointer\<QQuickItem\> m_footer;

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span> qreal
m_spacing = 0;

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>
<span class="keywordtype">bool</span> m_isDirty : 1;

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>
<span class="keywordtype">bool</span> m_performingLayout : 1;

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>};

</div>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="preprocessor">\#endif</span>

</div>

<div id="aclassHeaderFooterLayout_html_a22deea68389a13ff62567cb2c25a1f6f"
class="ttc">

<div class="ttname">

[HeaderFooterLayout::footer](classHeaderFooterLayout.html#a22deea68389a13ff62567cb2c25a1f6f)

</div>

<div class="ttdeci">

QQuickItem \* footer

</div>

<div class="ttdoc">

This property holds the page footer item.

</div>

<div class="ttdef">

**Definition** [headerfooterlayout.h:57](#l00057)

</div>

</div>

<div id="aclassHeaderFooterLayout_html_a2c3ae6e92a86ad101cfd1df975f2f468"
class="ttc">

<div class="ttname">

[HeaderFooterLayout::header](classHeaderFooterLayout.html#a2c3ae6e92a86ad101cfd1df975f2f468)

</div>

<div class="ttdeci">

QML_ELEMENTQQuickItem \* header

</div>

<div class="ttdoc">

This property holds the page header item.

</div>

<div class="ttdef">

**Definition** [headerfooterlayout.h:39](#l00039)

</div>

</div>

<div id="aclassHeaderFooterLayout_html_a6e75eccf5b268f858853cc9136b0a005"
class="ttc">

<div class="ttname">

[HeaderFooterLayout::forceLayout](classHeaderFooterLayout.html#a6e75eccf5b268f858853cc9136b0a005)

</div>

<div class="ttdeci">

Q_INVOKABLE void forceLayout()

</div>

<div class="ttdoc">

HeaderFooterLayout normally positions its header, footer and contentItem
once per frame (at polish ev...

</div>

<div class="ttdef">

**Definition**
[headerfooterlayout.cpp:153](headerfooterlayout_8cpp_source.html#l00153)

</div>

</div>

<div id="aclassHeaderFooterLayout_html_aa27b40c5524e95c195eaaf651b627cd4"
class="ttc">

<div class="ttname">

[HeaderFooterLayout::spacing](classHeaderFooterLayout.html#aa27b40c5524e95c195eaaf651b627cd4)

</div>

<div class="ttdeci">

qreal spacing

</div>

<div class="ttdoc">

Space between contentItem and the header and footer items.

</div>

<div class="ttdef">

**Definition** [headerfooterlayout.h:68](#l00068)

</div>

</div>

<div id="aclassHeaderFooterLayout_html_ad4db1d9a9c3325acc664e7da47515adb"
class="ttc">

<div class="ttname">

[HeaderFooterLayout::contentItem](classHeaderFooterLayout.html#ad4db1d9a9c3325acc664e7da47515adb)

</div>

<div class="ttdeci">

QQuickItem \* contentItem

</div>

<div class="ttdoc">

This property holds the visual content Item.

</div>

<div class="ttdef">

**Definition** [headerfooterlayout.h:48](#l00048)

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
