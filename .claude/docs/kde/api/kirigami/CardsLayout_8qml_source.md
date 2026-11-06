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

CardsLayout.qml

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
7</span><span class="keyword">import</span> QtQuick

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>import
QtQuick.Layouts

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>import
org.kde.kirigami.platform as Platform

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
12</span><span class="comment"> \qmltype CardsLayout</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> \brief A GridLayout optimized for
showing one or two columns of cards,</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> depending on the available space.</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> It Should be used when the cards are not
instantiated by a model or by a</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> model which has always very few
items.</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> They are presented as a grid of two
columns which will remain</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> centered if the application is really
wide, or become a single</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> column if there is not enough space for
two columns,</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> such as a mobile phone screen.</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> A CardsLayout should always be contained
within a ColumnLayout.</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"></span>

</div>

<div id="foldopen00028" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00028"></span><span class="lineno">
<a href="classCardsLayout.html" class="line">28</a></span><span class="comment">
\since 2.4</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>GridLayout
{<span class="comment"></span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> \brief This property holds the maximum
number of columns.</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> This layout will never lay out the items
in more columns than maximumColumns</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> default: 2</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> \since 2.5</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
<a href="classCardsLayout.html#a5bc0f090d93506813c9ed74bf1230756"
class="line">39</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span> property int
maximumColumns: 2

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> \brief This property holds the maximum
width the columns may have.</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> The cards will never become wider than
this size; when the GridLayout is wider than</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> maximumColumnWidth, it will switch from
one to two columns.</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> If the default needs to be overridden
for some reason,</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> it is advised to express this unit as a
multiple</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> of Kirigami.Units.gridUnit.</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
<a href="classCardsLayout.html#ac2e12ced0558afd9f2107458f4130dd8"
class="line">52</a></span><span class="comment"> default: 20 \*
Kirigami.Units.gridUnit</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> property int
maximumColumnWidth: Platform.Units.gridUnit \* 20

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> \brief This property holds the minimum
width the columns may have.</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> The layout will try to dispose of
items</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> in a number of columns that will respect
this size constraint.</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> default: 12 \*
Kirigami.Units.gridUnit</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
<a href="classCardsLayout.html#aa5d80b49c306e8e6d297ea8d05df31b2"
class="line">63</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> \since 2.5</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> property int
minimumColumnWidth: Platform.Units.gridUnit \* 12

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> columns:
Math.max(1, Math.min(maximumColumns \> 0 ? maximumColumns : Infinity,

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>
Math.floor(width/minimumColumnWidth),

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>
Math.ceil(width/maximumColumnWidth)));

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span> rowSpacing:
Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> columnSpacing:
Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>
<span class="comment">// NOTE: this default width which defaults to 2
columns is just to remove a binding loop on columns</span>

</div>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> width:
<a href="classCardsLayout.html#ac2e12ced0558afd9f2107458f4130dd8"
class="code hl_property">maximumColumnWidth</a>\*2 +
Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>
<span class="comment">// same computation of columns, but on the parent
size</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>
Layout.preferredWidth:
<a href="classCardsLayout.html#ac2e12ced0558afd9f2107458f4130dd8"
class="code hl_property">maximumColumnWidth</a> \* Math.max(1,
Math.min(<a href="classCardsLayout.html#a5bc0f090d93506813c9ed74bf1230756"
class="code hl_property">maximumColumns</a> \> 0 ?
<a href="classCardsLayout.html#a5bc0f090d93506813c9ed74bf1230756"
class="code hl_property">maximumColumns</a> : Infinity,

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>
Math.floor(parent.width/<a href="classCardsLayout.html#aa5d80b49c306e8e6d297ea8d05df31b2"
class="code hl_property">minimumColumnWidth</a>),

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>
Math.ceil(parent.width/<a href="classCardsLayout.html#ac2e12ced0558afd9f2107458f4130dd8"
class="code hl_property">maximumColumnWidth</a>))) +
Platform.Units.largeSpacing \* (columns - 1)

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>
Layout.maximumWidth: Layout.preferredWidth

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
Layout.alignment: Qt.AlignHCenter

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>
Component.onCompleted: childrenChanged()

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>
onChildrenChanged: {

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
child of children) {

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>
child.Layout.fillHeight = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> }

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span> }

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>}

</div>

<div id="aclassCardsLayout_html_a5bc0f090d93506813c9ed74bf1230756"
class="ttc">

<div class="ttname">

[CardsLayout::maximumColumns](classCardsLayout.html#a5bc0f090d93506813c9ed74bf1230756)

</div>

<div class="ttdeci">

int maximumColumns

</div>

<div class="ttdoc">

This property holds the maximum number of columns.

</div>

<div class="ttdef">

**Definition** [CardsLayout.qml:39](#l00039)

</div>

</div>

<div id="aclassCardsLayout_html_aa5d80b49c306e8e6d297ea8d05df31b2"
class="ttc">

<div class="ttname">

[CardsLayout::minimumColumnWidth](classCardsLayout.html#aa5d80b49c306e8e6d297ea8d05df31b2)

</div>

<div class="ttdeci">

int minimumColumnWidth

</div>

<div class="ttdoc">

This property holds the minimum width the columns may have.

</div>

<div class="ttdef">

**Definition** [CardsLayout.qml:63](#l00063)

</div>

</div>

<div id="aclassCardsLayout_html_ac2e12ced0558afd9f2107458f4130dd8"
class="ttc">

<div class="ttname">

[CardsLayout::maximumColumnWidth](classCardsLayout.html#ac2e12ced0558afd9f2107458f4130dd8)

</div>

<div class="ttdeci">

int maximumColumnWidth

</div>

<div class="ttdoc">

This property holds the maximum width the columns may have.

</div>

<div class="ttdef">

**Definition** [CardsLayout.qml:52](#l00052)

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
