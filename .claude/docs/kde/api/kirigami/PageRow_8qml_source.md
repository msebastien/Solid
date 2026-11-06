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

PageRow.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2016 Marco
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

<span id="l00006"></span><span class="lineno"> 6</span>pragma
ComponentBehavior: Bound

</div>

<div class="line">

<span id="l00007"></span><span class="lineno"> 7</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="keyword">import</span> QtQuick

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>import
QtQuick.Templates as QT

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
QtQuick.Controls as QQC2

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
org.kde.kirigami.controls as KC

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>import
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>import
org.kde.kirigami.layouts as KL

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>import
"private/globaltoolbar" as GlobalToolBar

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
18</span><span class="comment"> \qmltype PageRow</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \inherits Control</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \brief A row-based navigation model that
can be used</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> with a set of interlinked information
pages.</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> Pages are pushed in the back of the row
and the view scrolls</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> until that row is visualized.</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> A PageRow can show a single page or a
multiple set of columns, depending</span>

</div>

<div id="foldopen00028" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00028"></span><span class="lineno">
<a href="classPageRow.html" class="line">28</a></span><span class="comment">
on the window width: on a phone a single column should be
fullscreen,</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> while on a tablet or a desktop more than
one column should be visible.</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>QT.Control {

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> id: root

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment">//BEGIN
PROPERTIES</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
<a href="classPageRow.html#a5f32db6a4469e1d6eaf6f8222aac5515"
class="line">36</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> \qmlproperty int PageRow::depth</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> \brief This property holds the number of
pages currently pushed onto the view.</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span> readonly
<span class="keyword">property</span> alias
<a href="classPageRow.html#a5f32db6a4469e1d6eaf6f8222aac5515"
class="code hl_property">depth</a>:
<a href="classPageRow.html#ac3609d8a43c659262302e71c8602688c"
class="code hl_property">columnView</a>.count

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
<a href="classPageRow.html#a35985528ec1c37d2571f70a851282c1e"
class="line">42</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> \qmlproperty Page
PageRow::lastItem</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> \brief This property holds the last page
in the row.</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span> readonly
<span class="keyword">property</span> Item
<a href="classPageRow.html#a35985528ec1c37d2571f70a851282c1e"
class="code hl_property">lastItem</a>:
<a href="classPageRow.html#ac3609d8a43c659262302e71c8602688c"
class="code hl_property">columnView</a>.contentChildren.length \> 0 ?
<a href="classPageRow.html#ac3609d8a43c659262302e71c8602688c"
class="code hl_property">columnView</a>.contentChildren\[<a href="classPageRow.html#ac3609d8a43c659262302e71c8602688c"
class="code hl_property">columnView</a>.contentChildren.length - 1\] :
null

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> \qmlproperty Page
PageRow::currentItem</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> \brief This property holds the currently
visible/active page.</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
<a href="classPageRow.html#aa8cd7a19666d649aa19c6fc2e227deec"
class="line">51</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> Because of the ability to display
multiple pages, it will hold the currently active page.</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span> readonly
<span class="keyword">property</span> alias
<a href="classPageRow.html#aa8cd7a19666d649aa19c6fc2e227deec"
class="code hl_property">currentItem</a>:
<a href="classPageRow.html#ac3609d8a43c659262302e71c8602688c"
class="code hl_property">columnView</a>.currentItem

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
<a href="classPageRow.html#aaf9d8c4cfa0d61c2c7e667b917807657"
class="line">57</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> \qmlproperty int
PageRow::currentIndex</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> \brief This property holds the index of
the currently active page.</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> \sa currentItem</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
<a href="classPageRow.html#a7b5658808f50f21f4316bd4c6cce5b19"
class="line">62</a></span> <span class="keyword">property</span> alias
<a href="classPageRow.html#aaf9d8c4cfa0d61c2c7e667b917807657"
class="code hl_property">currentIndex</a>:
<a href="classPageRow.html#ac3609d8a43c659262302e71c8602688c"
class="code hl_property">columnView</a>.currentIndex

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> \qmlproperty Page
PageRow::initialPage</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> \brief This property sets the initial
page for this PageRow.</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>
<span class="keyword">property</span> var
<a href="classPageRow.html#a7b5658808f50f21f4316bd4c6cce5b19"
class="code hl_property">initialPage</a>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> contentItem:
<a href="classPageRow.html#ac3609d8a43c659262302e71c8602688c"
class="code hl_property">columnView</a>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \qmlproperty ColumnView
PageRow::columnView</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
<a href="classPageRow.html#ac3609d8a43c659262302e71c8602688c"
class="line">74</a></span><span class="comment"> \brief This property
holds the ColumnView that this PageRow owns.</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> Generally, you shouldn't need to change
the value of this property.</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"> \since 2.12</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>
<span class="keyword">property</span> alias
<a href="classPageRow.html#ac3609d8a43c659262302e71c8602688c"
class="code hl_property">columnView</a>:
<a href="classPageRow.html#ac3609d8a43c659262302e71c8602688c"
class="code hl_property">columnView</a>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
<a href="classPageRow.html#aff5dbc412bad9baf14a1fd595334a4fd"
class="line">81</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> \qmlproperty list\<Page\>
PageRow::items</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> \brief This property holds the present
pages in the PageRow.</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> \since 2.6</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> readonly
<span class="keyword">property</span> alias
<a href="classPageRow.html#aff5dbc412bad9baf14a1fd595334a4fd"
class="code hl_property">items</a>:
<a href="classPageRow.html#ac3609d8a43c659262302e71c8602688c"
class="code hl_property">columnView</a>.contentChildren

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
<a href="classPageRow.html#a7fc67ade68f60ce13e84aa6a3ce2103a"
class="line">89</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> \qmlproperty list\<Page\>
PageRow::visibleItems</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> \brief This property holds all visible
pages in the PageRow,</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> excluding those which are scrolled
away.</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> \since 2.6</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span> readonly
<span class="keyword">property</span> alias
<a href="classPageRow.html#a7fc67ade68f60ce13e84aa6a3ce2103a"
class="code hl_property">visibleItems</a>:
<a href="classPageRow.html#ac3609d8a43c659262302e71c8602688c"
class="code hl_property">columnView</a>.visibleItems

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
<a href="classPageRow.html#aa433378a8df26ee98fa7c78199d2119c"
class="line">98</a></span><span class="comment"> \qmlproperty Item
PageRow::leadingVisibleItem</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"> \brief This property holds the first
page in the PageRow that is at least partially visible.</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> \note Pages before that one (the one
contained in the property) will be out of the viewport.</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> \sa
ColumnView::leadingVisibleItem</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> \since 2.6</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span> readonly
<span class="keyword">property</span> alias
<a href="classPageRow.html#aa433378a8df26ee98fa7c78199d2119c"
class="code hl_property">leadingVisibleItem</a>:
<a href="classPageRow.html#ac3609d8a43c659262302e71c8602688c"
class="code hl_property">columnView</a>.leadingVisibleItem

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
<a href="classPageRow.html#aeb5ae06122fcd0beb61eca896b2d2352"
class="line">107</a></span><span class="comment"> \qmlproperty Item
PageRow::trailingVisibleItem</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> \brief This property holds the last
page in the PageRow that is at least partially visible.</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"> \note Pages after that one (the one
contained in the property) will be out of the viewport.</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"> \sa
ColumnView::trailingVisibleItem</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"> \since 2.6</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span> readonly
<span class="keyword">property</span> alias
<a href="classPageRow.html#aeb5ae06122fcd0beb61eca896b2d2352"
class="code hl_property">trailingVisibleItem</a>:
<a href="classPageRow.html#ac3609d8a43c659262302e71c8602688c"
class="code hl_property">columnView</a>.trailingVisibleItem

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
<a href="classPageRow.html#a38fed82fa1154f2a84d47518636a2dea"
class="line">115</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"> \brief This property holds the default
width for a column.</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"> default: \c{20 \*
Kirigami.Units.gridUnit}</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"> \note Pages can override it using
implicitWidth, Layout.fillWidth, Layout.minimumWidth etc.</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>
<span class="keyword">property</span>
<span class="keywordtype">int</span>
<a href="classPageRow.html#a38fed82fa1154f2a84d47518636a2dea"
class="code hl_property">defaultColumnWidth</a>: Platform.Units.gridUnit
\* 20

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="comment"> \qmlproperty bool
PageRow::interactive</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
<a href="classPageRow.html#abb5585f68cca10a404def8f5aa794002"
class="line">126</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="comment"> \brief This property sets whether it is
possible to go back/forward</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><span class="comment"> by swiping with a gesture on the
content view.</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"> default: \c true, except on Android
where it conflicts with native</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span><span class="comment"> back/forward swipe gestures.</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
<a href="classPageRow.html#a48dd3aebedb3e65302631667a3ea4b1b"
class="line">132</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>
<span class="keyword">property</span> alias
<a href="classPageRow.html#abb5585f68cca10a404def8f5aa794002"
class="code hl_property">interactive</a>:
<a href="classPageRow.html#ac3609d8a43c659262302e71c8602688c"
class="code hl_property">columnView</a>.interactive

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
135</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
136</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment"> \brief This property tells whether the
PageRow is wide enough to show multiple pages.</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="comment"> \since 5.37</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
139</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span> readonly
<span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classPageRow.html#a48dd3aebedb3e65302631667a3ea4b1b"
class="code hl_property">wideMode</a>: width \>=
<a href="classPageRow.html#a38fed82fa1154f2a84d47518636a2dea"
class="code hl_property">defaultColumnWidth</a> \* 2 &&
<a href="classPageRow.html#a5f32db6a4469e1d6eaf6f8222aac5515"
class="code hl_property">depth</a> \>= 2

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
141</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
<a href="classPageRow.html#aa5b67e3a77fbd5d9a541bf9ef358fac4"
class="line">142</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
143</span><span class="comment"> \qmlproperty bool
PageRow::separatorVisible</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
144</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="comment"> \brief This property sets whether the
separators between pages should be displayed.</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="comment"> default: \c true</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
148</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
149</span><span class="comment"> \since 5.38</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
150</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>
<span class="keyword">property</span> alias
<a href="classPageRow.html#aa5b67e3a77fbd5d9a541bf9ef358fac4"
class="code hl_property">separatorVisible</a>:
<a href="classPageRow.html#ac3609d8a43c659262302e71c8602688c"
class="code hl_property">columnView</a>.separatorVisible

</div>

<div class="line">

<span id="l00152"></span><span class="lineno">
152</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno">
153</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno">
154</span><span class="comment"> \qmlproperty var
PageRow::globalToolBar</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno">
155</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno">
156</span><span class="comment"> \brief This property sets the
appearance of an optional global toolbar for the whole PageRow.</span>

</div>

<div class="line">

<span id="l00157"></span><span class="lineno">
157</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno">
158</span><span class="comment"> It's a grouped property comprised of
the following properties:</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno">
159</span><span class="comment"> \list</span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno">
160</span><span class="comment"> \li style
(Kirigami.ApplicationHeaderStyle): can have the following values:</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno">
161</span><span class="comment"> \list</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno">
162</span><span class="comment"> \li Auto: Depending on application
formfactor, it can behave automatically like other values, such as a
Breadcrumb on mobile and ToolBar on desktop.</span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno">
163</span><span class="comment"> \li Breadcrumb: It will show a
breadcrumb of all the page titles in the stack, for easy
navigation.</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno">
164</span><span class="comment"> \li Titles: Each page will only have
its own title on top.</span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno">
165</span><span class="comment"> \li ToolBar: Each page will have the
title on top together buttons and menus to represent all of the page
actions. Not available on Mobile systems.</span>

</div>

<div class="line">

<span id="l00166"></span><span class="lineno">
166</span><span class="comment"> \li None: No global toolbar will be
shown.</span>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno">
167</span><span class="comment"> \endlist</span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno">
168</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno">
169</span><span class="comment"> \li actualStyle: This will represent
the actual style of the toolbar; it can be different from style in the
case style is Auto.</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno">
170</span><span class="comment"> \li showNavigationButtons: OR flags
combination of Kirigami.ApplicationHeaderStyle.ShowBackButton and
Kirigami.ApplicationHeaderStyle.ShowForwardButton.</span>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno">
<a href="classPageRow.html#aaefb4e7932f544f1bca7856be10c398a"
class="line">171</a></span><span class="comment"> \li
toolbarActionAlignment (Qt::Alignment): How to horizontally align the
actions when using the ToolBar style. Note that anything but
Qt.AlignRight will cause the title to be hidden (default:
Qt.AlignRight).</span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno">
172</span><span class="comment"> \li minimumHeight: int Minimum height
of the header, which will be resized when scrolling. Only in Mobile mode
(default: preferredHeight, sliding but no scaling).</span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno">
173</span><span class="comment"> \li preferredHeight: int The height the
toolbar will usually have.</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno">
174</span><span class="comment"> \li leftReservedSpace: int, readonly
How many pixels of extra space are reserved at the left of the page
toolbar (typically for navigation buttons or a drawer handle).</span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno">
175</span><span class="comment"> \li rightReservedSpace: int, readonly
How many pixels of extra space are reserved at the right of the page
toolbar (typically for a drawer handle).</span>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno">
176</span><span class="comment"> \endlist</span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno">
177</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno">
178</span><span class="comment"> \since 5.48</span>

</div>

<div class="line">

<span id="l00179"></span><span class="lineno">
179</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span> readonly
<span class="keyword">property</span> alias
<a href="classPageRow.html#aaefb4e7932f544f1bca7856be10c398a"
class="code hl_property">globalToolBar</a>:
<a href="classPageRow.html#aaefb4e7932f544f1bca7856be10c398a"
class="code hl_property">globalToolBar</a>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno">
<a href="classPageRow.html#a182346d769b4b6952dfd1c58fd487902"
class="line">181</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno">
182</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno">
183</span><span class="comment"> \brief This property assigns a drawer
as an internal left sidebar for this PageRow.</span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno">
184</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00185"></span><span class="lineno">
185</span><span class="comment"> In this case, when open and not modal,
the drawer contents will be in the same layer as the base
pagerow.</span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno">
186</span><span class="comment"> Pushing any other layer on top will
cover the sidebar.</span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno">
187</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00188"></span><span class="lineno">
188</span><span class="comment"> \since 5.84</span>

</div>

<div class="line">

<span id="l00189"></span><span class="lineno">
189</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span>
<span class="comment">// TODO KF6: globaldrawer should use actions also
used by this sidebar instead of reparenting globaldrawer
contents?</span>

</div>

<div class="line">

<span id="l00191"></span><span class="lineno">
<a href="classPageRow.html#ac05174afc57ba30ebe981a7a300a9769"
class="line">191</a></span> <span class="keyword">property</span>
OverlayDrawer
<a href="classPageRow.html#a182346d769b4b6952dfd1c58fd487902"
class="code hl_property">leftSidebar</a>

</div>

<div class="line">

<span id="l00192"></span><span class="lineno">
192</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno">
193</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00194"></span><span class="lineno">
194</span><span class="comment"> \qmlproperty QtQuick.Controls.StackView
PageRow::layers</span>

</div>

<div class="line">

<span id="l00195"></span><span class="lineno">
195</span><span class="comment"> \brief This property holds the modal
layers.</span>

</div>

<div class="line">

<span id="l00196"></span><span class="lineno">
196</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno">
197</span><span class="comment"> Sometimes an application needs a modal
page that always covers all the rows.</span>

</div>

<div class="line">

<span id="l00198"></span><span class="lineno">
198</span><span class="comment"> For instance the full screen image of
an image viewer or a settings page.</span>

</div>

<div class="line">

<span id="l00199"></span><span class="lineno">
199</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00200"></span><span class="lineno">
<a href="classPageRow.html#aa085ad4663eef2090b530a1e33ebdf28"
class="line">200</a></span><span class="comment"> \since 5.38</span>

</div>

<div class="line">

<span id="l00201"></span><span class="lineno">
201</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>
<span class="keyword">property</span> alias
<a href="classPageRow.html#ac05174afc57ba30ebe981a7a300a9769"
class="code hl_property">layers</a>: layersStack

</div>

<div class="line">

<span id="l00203"></span><span class="lineno">
203</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00204"></span><span class="lineno">
204</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00205"></span><span class="lineno">
205</span><span class="comment"> \brief This property holds whether to
automatically pop pages at the top of the stack if they are not
visible.</span>

</div>

<div class="line">

<span id="l00206"></span><span class="lineno">
206</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00207"></span><span class="lineno">
207</span><span class="comment"> If a user navigates to a previous page
on the stack (ex. pressing back button) and pages above</span>

</div>

<div class="line">

<span id="l00208"></span><span class="lineno">
208</span><span class="comment"> it on the stack are not visible, they
will be popped if this property is true.</span>

</div>

<div class="line">

<span id="l00209"></span><span class="lineno">
209</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00210"></span><span class="lineno">
210</span><span class="comment"> \since 5.101</span>

</div>

<div class="line">

<span id="l00211"></span><span class="lineno">
211</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classPageRow.html#aa085ad4663eef2090b530a1e33ebdf28"
class="code hl_property">popHiddenPages</a>:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00213"></span><span class="lineno">
213</span><span class="comment">//END PROPERTIES</span>

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span>

</div>

<div class="line">

<span id="l00215"></span><span class="lineno">
215</span><span class="comment">//BEGIN
FUNCTIONS</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00216"></span><span class="lineno">
216</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00217"></span><span class="lineno">
217</span><span class="comment"> \qmlmethod Page PageRow::push(var page,
var properties)</span>

</div>

<div class="line">

<span id="l00218"></span><span class="lineno">
218</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00219"></span><span class="lineno">
219</span><span class="comment"> \brief This method pushes a page on the
stack.</span>

</div>

<div class="line">

<span id="l00220"></span><span class="lineno">
220</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00221"></span><span class="lineno">
221</span><span class="comment"> A single page can be defined as an url,
a component, or an object. It can</span>

</div>

<div class="line">

<span id="l00222"></span><span class="lineno">
<a href="classPageRow.html#a64d9f53e815daa57019878a9d964b47b"
class="line">222</a></span><span class="comment"> also be an array of
the above said types, but in that case, the</span>

</div>

<div class="line">

<span id="l00223"></span><span class="lineno">
223</span><span class="comment"> properties' array length must match
pages' array length or it must be</span>

</div>

<div class="line">

<span id="l00224"></span><span class="lineno">
224</span><span class="comment"> empty. Failing to comply with the
following rules will make the method</span>

</div>

<div class="line">

<span id="l00225"></span><span class="lineno">
225</span><span class="comment"> return null before doing
anything.</span>

</div>

<div class="line">

<span id="l00226"></span><span class="lineno">
226</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00227"></span><span class="lineno">
227</span><span class="comment"> \a page A single page or an array of
pages.</span>

</div>

<div class="line">

<span id="l00228"></span><span class="lineno">
228</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00229"></span><span class="lineno">
229</span><span class="comment"> \a properties A single property object
or an array of property</span>

</div>

<div class="line">

<span id="l00230"></span><span class="lineno">
230</span><span class="comment"> objects.</span>

</div>

<div class="line">

<span id="l00231"></span><span class="lineno">
231</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00232"></span><span class="lineno">
232</span><span class="comment"> Returns The new created page (or the
last one if it was an array).</span>

</div>

<div class="line">

<span id="l00233"></span><span class="lineno">
233</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span> function
<a href="classPageRow.html#a64d9f53e815daa57019878a9d964b47b"
class="code hl_function">push</a>(page, properties): QT.Page {

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span> if
(!pagesLogic.verifyPages(page, properties)) {

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span>
console.warn(<span class="stringliteral">"Pushed pages do not conform to
the rules. Please check the documentation."</span>);

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span>
console.trace();

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span>
<span class="keywordflow">return</span> null

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span> }

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span>

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span>
<span class="keyword">const</span> item =
pagesLogic.insertPage_unchecked(currentIndex + 1, page, properties)

</div>

<div class="line">

<span id="l00242"></span><span class="lineno">
<a href="classPageRow.html#add00c8509722e424015d4035c69b5d01"
class="line">242</a></span>
<a href="classPageRow.html#aaf9d8c4cfa0d61c2c7e667b917807657"
class="code hl_property">currentIndex</a> =
<a href="classPageRow.html#a5f32db6a4469e1d6eaf6f8222aac5515"
class="code hl_property">depth</a> - 1

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span>
<span class="keywordflow">return</span> item

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span> }

</div>

<div class="line">

<span id="l00245"></span><span class="lineno">
245</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00246"></span><span class="lineno">
246</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00247"></span><span class="lineno">
247</span><span class="comment"> \qmlmethod Page
PageRow::pushDialogLayer(var page, var properties, var
windowProperties)</span>

</div>

<div class="line">

<span id="l00248"></span><span class="lineno">
248</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00249"></span><span class="lineno">
249</span><span class="comment"> \brief Pushes a page as a new dialog on
desktop and as a layer on mobile.</span>

</div>

<div class="line">

<span id="l00250"></span><span class="lineno">
250</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00251"></span><span class="lineno">
251</span><span class="comment"> \a page A single page defined as either
a string url, a component or</span>

</div>

<div class="line">

<span id="l00252"></span><span class="lineno">
252</span><span class="comment"> an object (which will be reparented).
The following page can then be closed</span>

</div>

<div class="line">

<span id="l00253"></span><span class="lineno">
253</span><span class="comment"> by calling
\`Kirigami.PageStack.closeDialog()\` at most once to close/hide</span>

</div>

<div class="line">

<span id="l00254"></span><span class="lineno">
254</span><span class="comment"> it when in desktop or mobile
mode.</span>

</div>

<div class="line">

<span id="l00255"></span><span class="lineno">
255</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00256"></span><span class="lineno">
256</span><span class="comment"> \note: You can also call a
closeDialog() method directly on the page to close/hide</span>

</div>

<div class="line">

<span id="l00257"></span><span class="lineno">
257</span><span class="comment"> it but this behavior is deprecated
since 6.18 and replaced with the attached property.</span>

</div>

<div class="line">

<span id="l00258"></span><span class="lineno">
258</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00259"></span><span class="lineno">
259</span><span class="comment"> \a properties The properties given when
initializing the page.</span>

</div>

<div class="line">

<span id="l00260"></span><span class="lineno">
260</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00261"></span><span class="lineno">
261</span><span class="comment"> \a windowProperties The properties
given to the initialized window on desktop.</span>

</div>

<div class="line">

<span id="l00262"></span><span class="lineno">
<a href="classPageRow.html#a04374727f1f946782305d470c9b315aa"
class="line">262</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00263"></span><span class="lineno">
263</span><span class="comment"> Returns a newly created page.</span>

</div>

<div class="line">

<span id="l00264"></span><span class="lineno">
264</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span> function
<a href="classPageRow.html#add00c8509722e424015d4035c69b5d01"
class="code hl_function">pushDialogLayer</a>(page, properties = {},
windowProperties = {}):
QT.<a href="classPage.html" class="code hl_class">Page</a> {

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span> if
(!pagesLogic.verifyPages(page, properties)) {

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span>
console.warn(<span class="stringliteral">"Page pushed as a dialog or
layer does not conform to the rules. Please check the
documentation."</span>);

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span>
console.trace();

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span>
<span class="keywordflow">return</span> null

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span> }

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span> let item;

</div>

<div class="line">

<span id="l00272"></span><span class="lineno">
<a href="classPageRow.html#aa04ba93b53d70ad380d36463f7b79f84"
class="line">272</a></span> <span class="keywordflow">if</span>
(Platform.Settings.isMobile) {

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span> if
(QQC2.ApplicationWindow.window.width \> Platform.Units.gridUnit \* 40) {

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span>
<span class="comment">// open as a QQC2.Dialog</span>

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span> const
component = pagesLogic.getMobileDialogLayerComponent();

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span> const dialog =
component.createObject(QQC2.Overlay.overlay, {

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span> width:
Qt.binding(() =\> QQC2.ApplicationWindow.window.width -
Platform.Units.gridUnit \* 5),

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span> height:
Qt.binding(() =\> QQC2.ApplicationWindow.window.height -
Platform.Units.gridUnit \* 5),

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span> x:
Platform.Units.gridUnit \* 2.5,

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span> y:
Platform.Units.gridUnit \* 2.5,

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span> });

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span>

</div>

<div class="line">

<span id="l00283"></span><span class="lineno">
<a href="classPageRow.html#afdb1621ce61daa835a3536d12c9b3a14"
class="line">283</a></span> if (typeof page ===
<span class="stringliteral">"string"</span>) {

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span>
<span class="comment">// url =\> load component and then load item from
component</span>

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span> const
component = Qt.createComponent(Qt.resolvedUrl(page));

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span> item =
component.createObject(dialog.contentItem, properties);

</div>

<div class="line">

<span id="l00287"></span><span class="lineno"> 287</span>
component.destroy();

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span>
dialog.contentItem.contentItem = item

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> 289</span> } else if
(page instanceof Component) {

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span> item =
page.createObject(dialog.contentItem, properties);

</div>

<div class="line">

<span id="l00291"></span><span class="lineno"> 291</span>
dialog.contentItem.contentItem = item

</div>

<div class="line">

<span id="l00292"></span><span class="lineno"> 292</span> } else if
(page instanceof Item) {

</div>

<div class="line">

<span id="l00293"></span><span class="lineno">
<a href="classPageRow.html#a998cdd3369e4e1e194378cef7e9a239e"
class="line">293</a></span> item = page;

</div>

<div class="line">

<span id="l00294"></span><span class="lineno"> 294</span> page.parent =
dialog.contentItem;

</div>

<div class="line">

<span id="l00295"></span><span class="lineno"> 295</span> } else if
(typeof page === <span class="stringliteral">'object'</span> && typeof
page.toString() === <span class="stringliteral">'string'</span>) {
<span class="comment">// url</span>

</div>

<div class="line">

<span id="l00296"></span><span class="lineno"> 296</span> const
component = Qt.createComponent(page);

</div>

<div class="line">

<span id="l00297"></span><span class="lineno"> 297</span> item =
component.createObject(dialog.contentItem, properties);

</div>

<div class="line">

<span id="l00298"></span><span class="lineno"> 298</span>
component.destroy();

</div>

<div class="line">

<span id="l00299"></span><span class="lineno"> 299</span>
dialog.contentItem.contentItem = item

</div>

<div class="line">

<span id="l00300"></span><span class="lineno"> 300</span> }

</div>

<div class="line">

<span id="l00301"></span><span class="lineno"> 301</span> dialog.title =
Qt.binding(() =\> item.title);

</div>

<div class="line">

<span id="l00302"></span><span class="lineno"> 302</span>

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> 303</span>
<span class="comment">// Pushing a PageRow is supported but without
PageRow toolbar</span>

</div>

<div class="line">

<span id="l00304"></span><span class="lineno"> 304</span> if
(item.globalToolBar && item.globalToolBar.style) {

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span>
item.globalToolBar.style = KC.ApplicationHeaderStyle.None

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span> }

</div>

<div class="line">

<span id="l00307"></span><span class="lineno"> 307</span>
Object.defineProperty(item,
<span class="stringliteral">'closeDialog'</span>, {

</div>

<div class="line">

<span id="l00308"></span><span class="lineno"> 308</span> value:
function() {

</div>

<div class="line">

<span id="l00309"></span><span class="lineno"> 309</span>
console.warn(<span class="stringliteral">"Calling closeDialog is
deprecated. Use Kirigami.PageStack.closeDialog instead."</span>);

</div>

<div class="line">

<span id="l00310"></span><span class="lineno"> 310</span>
dialog.close();

</div>

<div class="line">

<span id="l00311"></span><span class="lineno"> 311</span> }

</div>

<div class="line">

<span id="l00312"></span><span class="lineno"> 312</span> });

</div>

<div class="line">

<span id="l00313"></span><span class="lineno">
<a href="classPageRow.html#a4fbcc02b743c9306d7064b49b614ff5b"
class="line">313</a></span> (item as
Item).KL.PageStack.closeDialog.connect(() =\> dialog.close());

</div>

<div class="line">

<span id="l00314"></span><span class="lineno"> 314</span> dialog.open();

</div>

<div class="line">

<span id="l00315"></span><span class="lineno"> 315</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00316"></span><span class="lineno"> 316</span>
<span class="comment">// open as a layer</span>

</div>

<div class="line">

<span id="l00317"></span><span class="lineno"> 317</span> if
(root.globalToolBar.style !== KC.ApplicationHeaderStyle.Breadcrumb) {

</div>

<div class="line">

<span id="l00318"></span><span class="lineno"> 318</span>
properties.globalToolBarStyle = root.globalToolBar.style

</div>

<div class="line">

<span id="l00319"></span><span class="lineno"> 319</span> }

</div>

<div class="line">

<span id="l00320"></span><span class="lineno">
<a href="classPageRow.html#ac9ec977bd310df9d5c4ce58291e53cf1"
class="line">320</a></span> item =
<a href="classPageRow.html#ac05174afc57ba30ebe981a7a300a9769"
class="code hl_property">layers</a>.push(page, properties);

</div>

<div class="line">

<span id="l00321"></span><span class="lineno"> 321</span>
item.KL.PageStack.closeDialog.connect(() =\>
<a href="classPageRow.html#ac05174afc57ba30ebe981a7a300a9769"
class="code hl_property">layers</a>.pop());

</div>

<div class="line">

<span id="l00322"></span><span class="lineno"> 322</span>
Object.defineProperty(item,
<span class="stringliteral">'closeDialog'</span>, {

</div>

<div class="line">

<span id="l00323"></span><span class="lineno"> 323</span> value:
function() {

</div>

<div class="line">

<span id="l00324"></span><span class="lineno"> 324</span>
console.warn(<span class="stringliteral">"Calling closeDialog is
deprecated. Use Kirigami.PageStack.closeDialog instead."</span>);

</div>

<div class="line">

<span id="l00325"></span><span class="lineno"> 325</span> layers.pop();

</div>

<div class="line">

<span id="l00326"></span><span class="lineno"> 326</span> }

</div>

<div class="line">

<span id="l00327"></span><span class="lineno"> 327</span> });

</div>

<div class="line">

<span id="l00328"></span><span class="lineno">
<a href="classPageRow.html#a88e8b171dcbb3e01390e0b7a52829cc2"
class="line">328</a></span> }

</div>

<div class="line">

<span id="l00329"></span><span class="lineno"> 329</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00330"></span><span class="lineno"> 330</span>
<span class="comment">// open as a new window</span>

</div>

<div class="line">

<span id="l00331"></span><span class="lineno"> 331</span>
<span class="keywordflow">if</span>
(!(<span class="stringliteral">"modality"</span> in windowProperties)) {

</div>

<div class="line">

<span id="l00332"></span><span class="lineno"> 332</span>
windowProperties.modality = Qt.WindowModal;

</div>

<div class="line">

<span id="l00333"></span><span class="lineno"> 333</span> }

</div>

<div class="line">

<span id="l00334"></span><span class="lineno">
<a href="classPageRow.html#a3498e4e5557cdd3b93e700357ea56621"
class="line">334</a></span> <span class="keywordflow">if</span>
(Qt.platform.os === <span class="stringliteral">"osx"</span> &&
windowProperties.modality === Qt.WindowModal) {

</div>

<div class="line">

<span id="l00335"></span><span class="lineno"> 335</span>
<span class="comment">// On macOS, a window-modal window with a
transient parent is presented as a</span>

</div>

<div class="line">

<span id="l00336"></span><span class="lineno"> 336</span>
<span class="comment">// sheet, which doesn't have a title bar or a
close button. Application</span>

</div>

<div class="line">

<span id="l00337"></span><span class="lineno"> 337</span>
<span class="comment">// modality is used instead: the window is then
presented as a regular window,</span>

</div>

<div class="line">

<span id="l00338"></span><span class="lineno"> 338</span>
<span class="comment">// while the parent window is still blocked from
being interacted with.</span>

</div>

<div class="line">

<span id="l00339"></span><span class="lineno"> 339</span>
windowProperties.modality = Qt.ApplicationModal;

</div>

<div class="line">

<span id="l00340"></span><span class="lineno"> 340</span> }

</div>

<div class="line">

<span id="l00341"></span><span class="lineno"> 341</span>
<span class="keywordflow">if</span>
(!(<span class="stringliteral">"height"</span> in windowProperties)) {

</div>

<div class="line">

<span id="l00342"></span><span class="lineno"> 342</span>
windowProperties.height = Platform.Units.gridUnit \* 30;

</div>

<div class="line">

<span id="l00343"></span><span class="lineno"> 343</span> }

</div>

<div class="line">

<span id="l00344"></span><span class="lineno"> 344</span>
<span class="keywordflow">if</span>
(!(<span class="stringliteral">"width"</span> in windowProperties)) {

</div>

<div class="line">

<span id="l00345"></span><span class="lineno">
<a href="classPageRow.html#abb21e073ca1095c2393038faf88cd949"
class="line">345</a></span> windowProperties.width =
Platform.Units.gridUnit \* 50;

</div>

<div class="line">

<span id="l00346"></span><span class="lineno"> 346</span> }

</div>

<div class="line">

<span id="l00347"></span><span class="lineno"> 347</span>
<span class="keywordflow">if</span>
(!(<span class="stringliteral">"minimumWidth"</span> in
windowProperties)) {

</div>

<div class="line">

<span id="l00348"></span><span class="lineno"> 348</span>
windowProperties.minimumWidth = Platform.Units.gridUnit \* 20;

</div>

<div class="line">

<span id="l00349"></span><span class="lineno"> 349</span> }

</div>

<div class="line">

<span id="l00350"></span><span class="lineno"> 350</span>
<span class="keywordflow">if</span>
(!(<span class="stringliteral">"minimumHeight"</span> in
windowProperties)) {

</div>

<div class="line">

<span id="l00351"></span><span class="lineno"> 351</span>
windowProperties.minimumHeight = Platform.Units.gridUnit \* 15;

</div>

<div class="line">

<span id="l00352"></span><span class="lineno"> 352</span> }

</div>

<div class="line">

<span id="l00353"></span><span class="lineno"> 353</span>
<span class="keywordflow">if</span>
(!(<span class="stringliteral">"flags"</span> in windowProperties)) {

</div>

<div class="line">

<span id="l00354"></span><span class="lineno">
<a href="classPageRow.html#a21ca491bcb125d3e86d58e63eaf6b4d0"
class="line">354</a></span> windowProperties.flags = Qt.Dialog \|
Qt.CustomizeWindowHint \| Qt.WindowTitleHint \|
Qt.WindowCloseButtonHint;

</div>

<div class="line">

<span id="l00355"></span><span class="lineno"> 355</span> }

</div>

<div class="line">

<span id="l00356"></span><span class="lineno"> 356</span>
<span class="keyword">const</span> windowComponent =
Qt.createComponent(Qt.resolvedUrl(<span class="stringliteral">"./ApplicationWindow.qml"</span>));

</div>

<div class="line">

<span id="l00357"></span><span class="lineno"> 357</span>
<span class="keyword">const</span> window =
windowComponent.createObject(root, windowProperties);

</div>

<div class="line">

<span id="l00358"></span><span class="lineno"> 358</span>
windowComponent.destroy();

</div>

<div class="line">

<span id="l00359"></span><span class="lineno"> 359</span> item =
window.pageStack.push(page, properties);

</div>

<div class="line">

<span id="l00360"></span><span class="lineno"> 360</span> (item as
Item).KL.PageStack.closeDialog.connect(() =\> window.close());

</div>

<div class="line">

<span id="l00361"></span><span class="lineno"> 361</span>
Object.defineProperty(item,
<span class="stringliteral">'closeDialog'</span>, {

</div>

<div class="line">

<span id="l00362"></span><span class="lineno"> 362</span> value:
function() {

</div>

<div class="line">

<span id="l00363"></span><span class="lineno"> 363</span>
console.warn(<span class="stringliteral">"Calling closeDialog is
deprecated. Use Kirigami.PageStack.closeDialog instead."</span>);

</div>

<div class="line">

<span id="l00364"></span><span class="lineno">
<a href="classPageRow.html#adea2f880f72daa3262065f36dfcc76a8"
class="line">364</a></span> window.close();

</div>

<div class="line">

<span id="l00365"></span><span class="lineno"> 365</span> }

</div>

<div class="line">

<span id="l00366"></span><span class="lineno"> 366</span> });

</div>

<div class="line">

<span id="l00367"></span><span class="lineno"> 367</span>
window.visibleChanged.connect(() =\> {

</div>

<div class="line">

<span id="l00368"></span><span class="lineno"> 368</span>
<span class="keywordflow">if</span> (!window.visible) {

</div>

<div class="line">

<span id="l00369"></span><span class="lineno"> 369</span>
window.destroy();

</div>

<div class="line">

<span id="l00370"></span><span class="lineno">
<a href="classPageRow.html#a55c5bf152ae46762f568e4bab6dc6e71"
class="line">370</a></span> }

</div>

<div class="line">

<span id="l00371"></span><span class="lineno"> 371</span> });

</div>

<div class="line">

<span id="l00372"></span><span class="lineno"> 372</span> }

</div>

<div class="line">

<span id="l00373"></span><span class="lineno"> 373</span>
<span class="comment">// Escape is considered a shortcut, so we need to
override it. Or else we don't get any events!</span>

</div>

<div class="line">

<span id="l00374"></span><span class="lineno"> 374</span>
item.Keys.shortcutOverride.connect(event =\> event.accepted = (event.key
=== Qt.Key_Escape));

</div>

<div class="line">

<span id="l00375"></span><span class="lineno"> 375</span>
item.Keys.escapePressed.connect(event =\> item.closeDialog());

</div>

<div class="line">

<span id="l00376"></span><span class="lineno"> 376</span>
<span class="keywordflow">return</span> item;

</div>

<div class="line">

<span id="l00377"></span><span class="lineno">
<a href="classPageRow.html#a21ae19ac56eed9b9bf49d476c271f142"
class="line">377</a></span> }

</div>

<div class="line">

<span id="l00378"></span><span class="lineno">
378</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00379"></span><span class="lineno">
379</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00380"></span><span class="lineno">
380</span><span class="comment"> \qmlmethod Page PageRow::insertPage(int
position, var page, var properties)</span>

</div>

<div class="line">

<span id="l00381"></span><span class="lineno">
381</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00382"></span><span class="lineno">
382</span><span class="comment"> \brief Inserts a new page or a list of
new pages at an arbitrary \a position.</span>

</div>

<div class="line">

<span id="l00383"></span><span class="lineno">
383</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00384"></span><span class="lineno">
384</span><span class="comment"> A single page can be defined as an url,
a component, or an object. It can</span>

</div>

<div class="line">

<span id="l00385"></span><span class="lineno">
385</span><span class="comment"> also be an array of the above said
types, but in that case, the</span>

</div>

<div class="line">

<span id="l00386"></span><span class="lineno">
386</span><span class="comment"> properties' array length must match
pages' array length or it must be</span>

</div>

<div class="line">

<span id="l00387"></span><span class="lineno">
387</span><span class="comment"> empty. Failing to comply with the
following rules will make the method</span>

</div>

<div class="line">

<span id="l00388"></span><span class="lineno">
388</span><span class="comment"> return null before doing
anything.</span>

</div>

<div class="line">

<span id="l00389"></span><span class="lineno">
389</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00390"></span><span class="lineno">
390</span><span class="comment"> \a page A single page or an array of
pages.</span>

</div>

<div class="line">

<span id="l00391"></span><span class="lineno">
391</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00392"></span><span class="lineno">
392</span><span class="comment"> \a properties A single property object
or an array of property</span>

</div>

<div class="line">

<span id="l00393"></span><span class="lineno">
393</span><span class="comment"> objects.</span>

</div>

<div class="line">

<span id="l00394"></span><span class="lineno">
394</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00395"></span><span class="lineno">
395</span><span class="comment"> Returns the new created page (or the
last one if it was an array).</span>

</div>

<div class="line">

<span id="l00396"></span><span class="lineno">
396</span><span class="comment"> \since 2.7</span>

</div>

<div class="line">

<span id="l00397"></span><span class="lineno">
397</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00398"></span><span class="lineno"> 398</span> function
insertPage(position, page, properties):
QT.<a href="classPage.html" class="code hl_class">Page</a> {

</div>

<div class="line">

<span id="l00399"></span><span class="lineno"> 399</span> if
(!pagesLogic.verifyPages(page, properties)) {

</div>

<div class="line">

<span id="l00400"></span><span class="lineno"> 400</span>
console.warn(<span class="stringliteral">"Inserted pages do not conform
to the rules. Please check the documentation."</span>);

</div>

<div class="line">

<span id="l00401"></span><span class="lineno"> 401</span>
console.trace();

</div>

<div class="line">

<span id="l00402"></span><span class="lineno"> 402</span>
<span class="keywordflow">return</span> null

</div>

<div class="line">

<span id="l00403"></span><span class="lineno"> 403</span> }

</div>

<div class="line">

<span id="l00404"></span><span class="lineno"> 404</span>

</div>

<div class="line">

<span id="l00405"></span><span class="lineno"> 405</span>
<span class="keywordflow">if</span> (position \< 0 \|\| position \>
depth) {

</div>

<div class="line">

<span id="l00406"></span><span class="lineno"> 406</span>
console.warn(<span class="stringliteral">"You are trying to insert a
page to an out-of-bounds position. Position will be adjusted
accordingly."</span>);

</div>

</div>

<div class="line">

<span id="l00407"></span><span class="lineno"> 407</span>
console.trace();

</div>

<div class="line">

<span id="l00408"></span><span class="lineno"> 408</span> position =
Math.max(0, Math.min(depth, position));

</div>

<div class="line">

<span id="l00409"></span><span class="lineno"> 409</span> }

</div>

<div class="line">

<span id="l00410"></span><span class="lineno"> 410</span>
<span class="keywordflow">return</span>
pagesLogic.insertPage_unchecked(position, page, properties)

</div>

<div class="line">

<span id="l00411"></span><span class="lineno"> 411</span> }

</div>

<div class="line">

<span id="l00412"></span><span class="lineno">
412</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00413"></span><span class="lineno">
413</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00414"></span><span class="lineno">
414</span><span class="comment"> \qmlmethod void PageRow::movePage(int
fromPos, int toPos)</span>

</div>

<div class="line">

<span id="l00415"></span><span class="lineno">
415</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00416"></span><span class="lineno">
416</span><span class="comment"> Move the page at position \a fromPos to
the new position \a toPos.</span>

</div>

<div class="line">

<span id="l00417"></span><span class="lineno">
417</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00418"></span><span class="lineno">
418</span><span class="comment"> If needed, currentIndex will be
adjusted</span>

</div>

<div class="line">

<span id="l00419"></span><span class="lineno">
419</span><span class="comment"> in order to keep the same current
page.</span>

</div>

<div class="line">

<span id="l00420"></span><span class="lineno">
420</span><span class="comment"> \since 2.7</span>

</div>

<div class="line">

<span id="l00421"></span><span class="lineno">
421</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00422"></span><span class="lineno"> 422</span> function
movePage(fromPos, toPos): void {

</div>

<div class="line">

<span id="l00423"></span><span class="lineno"> 423</span>
columnView.moveItem(fromPos, toPos);

</div>

<div class="line">

<span id="l00424"></span><span class="lineno"> 424</span> }

</div>

<div class="line">

<span id="l00425"></span><span class="lineno">
425</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00426"></span><span class="lineno">
426</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00427"></span><span class="lineno">
427</span><span class="comment"> \qmlmethod Page PageRow::removePage(var
page)</span>

</div>

<div class="line">

<span id="l00428"></span><span class="lineno">
428</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00429"></span><span class="lineno">
429</span><span class="comment"> \brief Remove the given page.</span>

</div>

<div class="line">

<span id="l00430"></span><span class="lineno">
430</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00431"></span><span class="lineno">
431</span><span class="comment"> \a page The page can be given both as
integer position or by reference</span>

</div>

<div class="line">

<span id="l00432"></span><span class="lineno">
432</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00433"></span><span class="lineno">
433</span><span class="comment"> Returns the page that has just been
removed</span>

</div>

<div class="line">

<span id="l00434"></span><span class="lineno">
434</span><span class="comment"> \since 2.7</span>

</div>

<div class="line">

<span id="l00435"></span><span class="lineno">
435</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00436"></span><span class="lineno"> 436</span> function
removePage(page):
QT.<a href="classPage.html" class="code hl_class">Page</a> {

</div>

<div class="line">

<span id="l00437"></span><span class="lineno"> 437</span> if (depth \>
0) {

</div>

<div class="line">

<span id="l00438"></span><span class="lineno"> 438</span>
<span class="keywordflow">return</span> columnView.removeItem(page) as
QT.Page;

</div>

<div class="line">

<span id="l00439"></span><span class="lineno"> 439</span> }

</div>

<div class="line">

<span id="l00440"></span><span class="lineno"> 440</span>
<span class="keywordflow">return</span> null

</div>

<div class="line">

<span id="l00441"></span><span class="lineno"> 441</span> }

</div>

<div class="line">

<span id="l00442"></span><span class="lineno">
442</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00443"></span><span class="lineno">
443</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00444"></span><span class="lineno">
444</span><span class="comment"> \qmlmethod Page PageRow::pop(var
page)</span>

</div>

<div class="line">

<span id="l00445"></span><span class="lineno">
445</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00446"></span><span class="lineno">
446</span><span class="comment"> \brief Pops a page off the
stack.</span>

</div>

<div class="line">

<span id="l00447"></span><span class="lineno">
447</span><span class="comment"> \a page If page is specified then the
stack is unwound to that page,</span>

</div>

<div class="line">

<span id="l00448"></span><span class="lineno">
448</span><span class="comment"> to unwind to the first page specify
page as null.</span>

</div>

<div class="line">

<span id="l00449"></span><span class="lineno">
449</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00450"></span><span class="lineno">
450</span><span class="comment"> Returns the page instance that was
popped off the stack.</span>

</div>

<div class="line">

<span id="l00451"></span><span class="lineno">
451</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00452"></span><span class="lineno"> 452</span> function
pop(page): QT.<a href="classPage.html" class="code hl_class">Page</a> {

</div>

<div class="line">

<span id="l00453"></span><span class="lineno"> 453</span> return
columnView.pop(page) as
QT.<a href="classPage.html" class="code hl_class">Page</a>;

</div>

<div class="line">

<span id="l00454"></span><span class="lineno"> 454</span> }

</div>

<div class="line">

<span id="l00455"></span><span class="lineno">
455</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00456"></span><span class="lineno">
456</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00457"></span><span class="lineno">
457</span><span class="comment"> \qmlmethod Page PageRow::replace(var
page, var properties)</span>

</div>

<div class="line">

<span id="l00458"></span><span class="lineno">
458</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00459"></span><span class="lineno">
459</span><span class="comment"> \brief Replaces a page on the current
index.</span>

</div>

<div class="line">

<span id="l00460"></span><span class="lineno">
460</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00461"></span><span class="lineno">
461</span><span class="comment"> A single page can be defined as an url,
a component, or an object. It can</span>

</div>

<div class="line">

<span id="l00462"></span><span class="lineno">
462</span><span class="comment"> also be an array of the above said
types, but in that case, the</span>

</div>

<div class="line">

<span id="l00463"></span><span class="lineno">
463</span><span class="comment"> properties' array length must match
pages' array length or it must be</span>

</div>

<div class="line">

<span id="l00464"></span><span class="lineno">
464</span><span class="comment"> empty. Failing to comply with the
following rules will make the method</span>

</div>

<div class="line">

<span id="l00465"></span><span class="lineno">
465</span><span class="comment"> return null before doing
anything.</span>

</div>

<div class="line">

<span id="l00466"></span><span class="lineno">
466</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00467"></span><span class="lineno">
467</span><span class="comment"> \a page A single page or an array of
pages.</span>

</div>

<div class="line">

<span id="l00468"></span><span class="lineno">
468</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00469"></span><span class="lineno">
469</span><span class="comment"> \a properties A single property object
or an array of property</span>

</div>

<div class="line">

<span id="l00470"></span><span class="lineno">
470</span><span class="comment"> objects.</span>

</div>

<div class="line">

<span id="l00471"></span><span class="lineno">
471</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00472"></span><span class="lineno">
472</span><span class="comment"> Returns the new created page (or the
last one if it was an array).</span>

</div>

<div class="line">

<span id="l00473"></span><span class="lineno">
473</span><span class="comment"> See push() for details.</span>

</div>

<div class="line">

<span id="l00474"></span><span class="lineno">
474</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00475"></span><span class="lineno"> 475</span> function
replace(page, properties):
QT.<a href="classPage.html" class="code hl_class">Page</a> {

</div>

<div class="line">

<span id="l00476"></span><span class="lineno"> 476</span> if
(!pagesLogic.verifyPages(page, properties)) {

</div>

<div class="line">

<span id="l00477"></span><span class="lineno"> 477</span>
console.warn(<span class="stringliteral">"Specified pages do not conform
to the rules. Please check the documentation."</span>);

</div>

<div class="line">

<span id="l00478"></span><span class="lineno"> 478</span>
console.trace();

</div>

<div class="line">

<span id="l00479"></span><span class="lineno"> 479</span>
<span class="keywordflow">return</span> null

</div>

<div class="line">

<span id="l00480"></span><span class="lineno"> 480</span> }

</div>

<div class="line">

<span id="l00481"></span><span class="lineno"> 481</span>

</div>

<div class="line">

<span id="l00482"></span><span class="lineno"> 482</span>
<span class="comment">// Remove all pages on top of the one being
replaced.</span>

</div>

<div class="line">

<span id="l00483"></span><span class="lineno"> 483</span>
<span class="keywordflow">if</span> (currentIndex \>= 0) {

</div>

<div class="line">

<span id="l00484"></span><span class="lineno"> 484</span>
columnView.pop(currentIndex);

</div>

<div class="line">

<span id="l00485"></span><span class="lineno"> 485</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00486"></span><span class="lineno"> 486</span>
console.warn(<span class="stringliteral">"There's no page to
replace"</span>);

</div>

<div class="line">

<span id="l00487"></span><span class="lineno"> 487</span> }

</div>

<div class="line">

<span id="l00488"></span><span class="lineno"> 488</span>

</div>

<div class="line">

<span id="l00489"></span><span class="lineno"> 489</span>
<span class="comment">// Figure out if more than one page is being
pushed.</span>

</div>

<div class="line">

<span id="l00490"></span><span class="lineno"> 490</span> let pages;

</div>

<div class="line">

<span id="l00491"></span><span class="lineno"> 491</span> let propsArray
= \[\];

</div>

<div class="line">

<span id="l00492"></span><span class="lineno"> 492</span>
<span class="keywordflow">if</span> (page instanceof Array) {

</div>

<div class="line">

<span id="l00493"></span><span class="lineno"> 493</span> pages = page;

</div>

<div class="line">

<span id="l00494"></span><span class="lineno"> 494</span> page =
pages.shift();

</div>

<div class="line">

<span id="l00495"></span><span class="lineno"> 495</span> }

</div>

<div class="line">

<span id="l00496"></span><span class="lineno"> 496</span>
<span class="keywordflow">if</span> (properties instanceof Array) {

</div>

<div class="line">

<span id="l00497"></span><span class="lineno"> 497</span> propsArray =
properties;

</div>

<div class="line">

<span id="l00498"></span><span class="lineno"> 498</span> properties =
propsArray.shift();

</div>

<div class="line">

<span id="l00499"></span><span class="lineno"> 499</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00500"></span><span class="lineno"> 500</span> propsArray =
\[properties\];

</div>

<div class="line">

<span id="l00501"></span><span class="lineno"> 501</span> }

</div>

<div class="line">

<span id="l00502"></span><span class="lineno"> 502</span>

</div>

<div class="line">

<span id="l00503"></span><span class="lineno"> 503</span>
<span class="comment">// Replace topmost page.</span>

</div>

<div class="line">

<span id="l00504"></span><span class="lineno"> 504</span> let pageItem =
pagesLogic.initPage(page, properties);

</div>

<div class="line">

<span id="l00505"></span><span class="lineno"> 505</span>
<span class="keywordflow">if</span> (depth \> 0)

</div>

<div class="line">

<span id="l00506"></span><span class="lineno"> 506</span>
columnView.replaceItem(depth - 1, pageItem);

</div>

<div class="line">

<span id="l00507"></span><span class="lineno"> 507</span>
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00508"></span><span class="lineno"> 508</span>
console.log(<span class="stringliteral">"Calling replace on empty
PageRow"</span>, pageItem)

</div>

<div class="line">

<span id="l00509"></span><span class="lineno"> 509</span>
columnView.addItem(pageItem)

</div>

<div class="line">

<span id="l00510"></span><span class="lineno"> 510</span> }

</div>

<div class="line">

<span id="l00511"></span><span class="lineno"> 511</span>
pagePushed(pageItem);

</div>

<div class="line">

<span id="l00512"></span><span class="lineno"> 512</span>

</div>

<div class="line">

<span id="l00513"></span><span class="lineno"> 513</span>
<span class="comment">// Push any extra defined pages onto the
stack.</span>

</div>

<div class="line">

<span id="l00514"></span><span class="lineno"> 514</span>
<span class="keywordflow">if</span> (pages) {

</div>

<div class="line">

<span id="l00515"></span><span class="lineno"> 515</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
i in pages) {

</div>

<div class="line">

<span id="l00516"></span><span class="lineno"> 516</span>
<span class="keyword">const</span> tPage = pages\[i\];

</div>

<div class="line">

<span id="l00517"></span><span class="lineno"> 517</span>
<span class="keyword">const</span> tProps = propsArray\[i\];

</div>

<div class="line">

<span id="l00518"></span><span class="lineno"> 518</span>

</div>

<div class="line">

<span id="l00519"></span><span class="lineno"> 519</span> pageItem =
pagesLogic.initPage(tPage, tProps);

</div>

<div class="line">

<span id="l00520"></span><span class="lineno"> 520</span>
columnView.addItem(pageItem);

</div>

<div class="line">

<span id="l00521"></span><span class="lineno"> 521</span>
pagePushed(pageItem);

</div>

<div class="line">

<span id="l00522"></span><span class="lineno"> 522</span> }

</div>

<div class="line">

<span id="l00523"></span><span class="lineno"> 523</span> }

</div>

<div class="line">

<span id="l00524"></span><span class="lineno"> 524</span>

</div>

<div class="line">

<span id="l00525"></span><span class="lineno"> 525</span> currentIndex =
depth - 1;

</div>

<div class="line">

<span id="l00526"></span><span class="lineno"> 526</span>
<span class="keywordflow">return</span> pageItem;

</div>

<div class="line">

<span id="l00527"></span><span class="lineno"> 527</span> }

</div>

<div class="line">

<span id="l00528"></span><span class="lineno">
528</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00529"></span><span class="lineno">
529</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00530"></span><span class="lineno">
530</span><span class="comment"> \qmlmethod void PageRow::clear()</span>

</div>

<div class="line">

<span id="l00531"></span><span class="lineno">
531</span><span class="comment"> \brief Clears the page stack.</span>

</div>

<div class="line">

<span id="l00532"></span><span class="lineno">
532</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00533"></span><span class="lineno">
533</span><span class="comment"> Destroy (or reparent) all the pages
contained.</span>

</div>

<div class="line">

<span id="l00534"></span><span class="lineno">
534</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00535"></span><span class="lineno"> 535</span> function
clear(): void {

</div>

<div class="line">

<span id="l00536"></span><span class="lineno"> 536</span>
columnView.clear();

</div>

<div class="line">

<span id="l00537"></span><span class="lineno"> 537</span> }

</div>

<div class="line">

<span id="l00538"></span><span class="lineno">
538</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00539"></span><span class="lineno">
539</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00540"></span><span class="lineno">
540</span><span class="comment"> \qmlmethod Page PageRow::get(int
idx)</span>

</div>

<div class="line">

<span id="l00541"></span><span class="lineno">
541</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00542"></span><span class="lineno">
542</span><span class="comment"> \a idx the depth of the page we
want</span>

</div>

<div class="line">

<span id="l00543"></span><span class="lineno">
543</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00544"></span><span class="lineno">
544</span><span class="comment"> Returns the page at idx</span>

</div>

<div class="line">

<span id="l00545"></span><span class="lineno">
545</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00546"></span><span class="lineno"> 546</span> function
get(idx): QT.<a href="classPage.html" class="code hl_class">Page</a> {

</div>

<div class="line">

<span id="l00547"></span><span class="lineno"> 547</span> return
items\[idx\];

</div>

<div class="line">

<span id="l00548"></span><span class="lineno"> 548</span> }

</div>

<div class="line">

<span id="l00549"></span><span class="lineno">
549</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00550"></span><span class="lineno">
550</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00551"></span><span class="lineno">
551</span><span class="comment"> \qmlmethod void
PageRow::flickBack()</span>

</div>

<div class="line">

<span id="l00552"></span><span class="lineno">
552</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00553"></span><span class="lineno">
553</span><span class="comment"> Go back to the previous index and
scroll to the left to show one more column.</span>

</div>

<div class="line">

<span id="l00554"></span><span class="lineno">
554</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00555"></span><span class="lineno"> 555</span> function
flickBack(): void {

</div>

<div class="line">

<span id="l00556"></span><span class="lineno"> 556</span> if (depth
\> 1) {

</div>

<div class="line">

<span id="l00557"></span><span class="lineno"> 557</span> currentIndex =
Math.max(0, currentIndex - 1);

</div>

<div class="line">

<span id="l00558"></span><span class="lineno"> 558</span> }

</div>

<div class="line">

<span id="l00559"></span><span class="lineno"> 559</span> }

</div>

<div class="line">

<span id="l00560"></span><span class="lineno">
560</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00561"></span><span class="lineno">
561</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00562"></span><span class="lineno">
562</span><span class="comment"> \qmlmethod void PageRow::goBack(var
event = null)</span>

</div>

<div class="line">

<span id="l00563"></span><span class="lineno">
563</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00564"></span><span class="lineno">
564</span><span class="comment"> Acts as if you had pressed the "back"
button on Android or did Alt-Left on desktop,</span>

</div>

<div class="line">

<span id="l00565"></span><span class="lineno">
565</span><span class="comment"> "going back" in the layers and page
row. Results in a layer being popped if available,</span>

</div>

<div class="line">

<span id="l00566"></span><span class="lineno">
566</span><span class="comment"> or the currentIndex being set to
currentIndex-1 if not available.</span>

</div>

<div class="line">

<span id="l00567"></span><span class="lineno">
567</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00568"></span><span class="lineno">
568</span><span class="comment"> \a event Optional, an event that will
be accepted if a page is successfully</span>

</div>

<div class="line">

<span id="l00569"></span><span class="lineno">
569</span><span class="comment"> "backed" on</span>

</div>

<div class="line">

<span id="l00570"></span><span class="lineno">
570</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00571"></span><span class="lineno"> 571</span> function
goBack(event = null): void {

</div>

<div class="line">

<span id="l00572"></span><span class="lineno"> 572</span> const
backEvent = {accepted: <span class="keyword">false</span>}

</div>

<div class="line">

<span id="l00573"></span><span class="lineno"> 573</span>

</div>

<div class="line">

<span id="l00574"></span><span class="lineno"> 574</span>
<span class="keywordflow">if</span> (layersStack.depth \>= 1) {

</div>

<div class="line">

<span id="l00575"></span><span class="lineno"> 575</span>
<span class="keywordflow">try</span> { <span class="comment">// app code
might be screwy, but we still want to continue functioning if it throws
an exception</span>

</div>

<div class="line">

<span id="l00576"></span><span class="lineno"> 576</span>
layersStack.currentItem.backRequested(backEvent)

</div>

<div class="line">

<span id="l00577"></span><span class="lineno"> 577</span> }
<span class="keywordflow">catch</span> (error) {}

</div>

<div class="line">

<span id="l00578"></span><span class="lineno"> 578</span>

</div>

<div class="line">

<span id="l00579"></span><span class="lineno"> 579</span>
<span class="keywordflow">if</span> (!backEvent.accepted) {

</div>

<div class="line">

<span id="l00580"></span><span class="lineno"> 580</span>
<span class="keywordflow">if</span> (layersStack.depth \> 1) {

</div>

<div class="line">

<span id="l00581"></span><span class="lineno"> 581</span>
layersStack.pop()

</div>

<div class="line">

<span id="l00582"></span><span class="lineno"> 582</span>
<span class="keywordflow">if</span> (event) {

</div>

<div class="line">

<span id="l00583"></span><span class="lineno"> 583</span>
<span class="keyword">event</span>.accepted =
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00584"></span><span class="lineno"> 584</span> }

</div>

<div class="line">

<span id="l00585"></span><span class="lineno"> 585</span>
<span class="keywordflow">return</span>

</div>

<div class="line">

<span id="l00586"></span><span class="lineno"> 586</span> }

</div>

<div class="line">

<span id="l00587"></span><span class="lineno"> 587</span> }

</div>

<div class="line">

<span id="l00588"></span><span class="lineno"> 588</span> }

</div>

<div class="line">

<span id="l00589"></span><span class="lineno"> 589</span>

</div>

<div class="line">

<span id="l00590"></span><span class="lineno"> 590</span>
<span class="keywordflow">if</span> (currentIndex \>= 1) {

</div>

<div class="line">

<span id="l00591"></span><span class="lineno"> 591</span>
<span class="keywordflow">try</span> { <span class="comment">// app code
might be screwy, but we still want to continue functioning if it throws
an exception</span>

</div>

<div class="line">

<span id="l00592"></span><span class="lineno"> 592</span>
currentItem.backRequested(backEvent)

</div>

<div class="line">

<span id="l00593"></span><span class="lineno"> 593</span> }
<span class="keywordflow">catch</span> (error) {}

</div>

<div class="line">

<span id="l00594"></span><span class="lineno"> 594</span>

</div>

<div class="line">

<span id="l00595"></span><span class="lineno"> 595</span>
<span class="keywordflow">if</span> (!backEvent.accepted) {

</div>

<div class="line">

<span id="l00596"></span><span class="lineno"> 596</span>
<span class="keywordflow">if</span> (depth \> 1) {

</div>

<div class="line">

<span id="l00597"></span><span class="lineno"> 597</span> currentIndex =
Math.max(0, currentIndex - 1)

</div>

<div class="line">

<span id="l00598"></span><span class="lineno"> 598</span>
<span class="keywordflow">if</span> (event) {

</div>

<div class="line">

<span id="l00599"></span><span class="lineno"> 599</span>
<span class="keyword">event</span>.accepted =
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00600"></span><span class="lineno"> 600</span> }

</div>

<div class="line">

<span id="l00601"></span><span class="lineno"> 601</span> }

</div>

<div class="line">

<span id="l00602"></span><span class="lineno"> 602</span> }

</div>

<div class="line">

<span id="l00603"></span><span class="lineno"> 603</span> }

</div>

<div class="line">

<span id="l00604"></span><span class="lineno"> 604</span> }

</div>

<div class="line">

<span id="l00605"></span><span class="lineno">
605</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00606"></span><span class="lineno">
606</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00607"></span><span class="lineno">
607</span><span class="comment"> \qmlmethod void goForward()</span>

</div>

<div class="line">

<span id="l00608"></span><span class="lineno">
608</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00609"></span><span class="lineno">
609</span><span class="comment"> Acts as if you had pressed the
"forward" shortcut on desktop,</span>

</div>

<div class="line">

<span id="l00610"></span><span class="lineno">
610</span><span class="comment"> "going forward" in the page row.
Results in the active page</span>

</div>

<div class="line">

<span id="l00611"></span><span class="lineno">
611</span><span class="comment"> becoming the next page in the row from
the current active page,</span>

</div>

<div class="line">

<span id="l00612"></span><span class="lineno">
612</span><span class="comment"> i.e. currentIndex + 1.</span>

</div>

<div class="line">

<span id="l00613"></span><span class="lineno">
613</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00614"></span><span class="lineno"> 614</span> function
goForward(): void {

</div>

<div class="line">

<span id="l00615"></span><span class="lineno"> 615</span> currentIndex =
Math.min(depth - 1, currentIndex + 1)

</div>

<div class="line">

<span id="l00616"></span><span class="lineno"> 616</span> }

</div>

<div class="line">

<span id="l00617"></span><span class="lineno">
617</span><span class="comment">//END FUNCTIONS</span>

</div>

<div class="line">

<span id="l00618"></span><span class="lineno"> 618</span>

</div>

<div class="line">

<span id="l00619"></span><span class="lineno">
619</span><span class="comment">//BEGIN signals & signal
handlers</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00620"></span><span class="lineno">
620</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00621"></span><span class="lineno">
621</span><span class="comment"> \brief Emitted when a page has been
inserted anywhere.</span>

</div>

<div class="line">

<span id="l00622"></span><span class="lineno">
622</span><span class="comment"> \a position where the page has been
inserted</span>

</div>

<div class="line">

<span id="l00623"></span><span class="lineno">
623</span><span class="comment"> \a page the new page</span>

</div>

<div class="line">

<span id="l00624"></span><span class="lineno">
624</span><span class="comment"> \since 2.7</span>

</div>

<div class="line">

<span id="l00625"></span><span class="lineno">
625</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00626"></span><span class="lineno"> 626</span> signal
pageInserted(int position, Item page)

</div>

<div class="line">

<span id="l00627"></span><span class="lineno">
627</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00628"></span><span class="lineno">
628</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00629"></span><span class="lineno">
629</span><span class="comment"> \brief Emitted when a page has been
pushed to the bottom.</span>

</div>

<div class="line">

<span id="l00630"></span><span class="lineno">
630</span><span class="comment"> \a page the new page</span>

</div>

<div class="line">

<span id="l00631"></span><span class="lineno">
631</span><span class="comment"> \since 2.5</span>

</div>

<div class="line">

<span id="l00632"></span><span class="lineno">
632</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00633"></span><span class="lineno"> 633</span> signal
pagePushed(Item page)

</div>

<div class="line">

<span id="l00634"></span><span class="lineno">
634</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00635"></span><span class="lineno">
635</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00636"></span><span class="lineno">
636</span><span class="comment"> \brief Emitted when a page has been
removed from the row.</span>

</div>

<div class="line">

<span id="l00637"></span><span class="lineno">
637</span><span class="comment"> \a page the page that has been removed:
at this point it's still valid,</span>

</div>

<div class="line">

<span id="l00638"></span><span class="lineno">
638</span><span class="comment"> but may be auto deleted soon.</span>

</div>

<div class="line">

<span id="l00639"></span><span class="lineno">
639</span><span class="comment"> \since 2.5</span>

</div>

<div class="line">

<span id="l00640"></span><span class="lineno">
640</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00641"></span><span class="lineno"> 641</span> signal
pageRemoved(Item page)

</div>

<div class="line">

<span id="l00642"></span><span class="lineno"> 642</span>

</div>

<div class="line">

<span id="l00643"></span><span class="lineno"> 643</span>
onLeftSidebarChanged: {

</div>

<div class="line">

<span id="l00644"></span><span class="lineno"> 644</span>
<span class="keywordflow">if</span> (leftSidebar && !leftSidebar.modal)
{

</div>

<div class="line">

<span id="l00645"></span><span class="lineno"> 645</span>
modalConnection.onModalChanged();

</div>

<div class="line">

<span id="l00646"></span><span class="lineno"> 646</span> }

</div>

<div class="line">

<span id="l00647"></span><span class="lineno"> 647</span> }

</div>

<div class="line">

<span id="l00648"></span><span class="lineno"> 648</span>

</div>

<div class="line">

<span id="l00649"></span><span class="lineno"> 649</span>
onInitialPageChanged: {

</div>

<div class="line">

<span id="l00650"></span><span class="lineno"> 650</span>
<span class="keywordflow">if</span> (initialPage) {

</div>

<div class="line">

<span id="l00651"></span><span class="lineno"> 651</span> clear();

</div>

<div class="line">

<span id="l00652"></span><span class="lineno"> 652</span>
push(initialPage, null)

</div>

<div class="line">

<span id="l00653"></span><span class="lineno"> 653</span> }

</div>

<div class="line">

<span id="l00654"></span><span class="lineno"> 654</span> }

</div>

<div class="line">

<span id="l00655"></span><span class="lineno">
655</span><span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00656"></span><span class="lineno">
656</span><span class="comment"> onActiveFocusChanged: {</span>

</div>

<div class="line">

<span id="l00657"></span><span class="lineno">
657</span><span class="comment"> if (activeFocus) {</span>

</div>

<div class="line">

<span id="l00658"></span><span class="lineno">
658</span><span class="comment">
layersStack.currentItem.forceActiveFocus()</span>

</div>

<div class="line">

<span id="l00659"></span><span class="lineno">
659</span><span class="comment"> if (columnView.activeFocus) {</span>

</div>

<div class="line">

<span id="l00660"></span><span class="lineno">
660</span><span class="comment">
print("SSS"+columnView.currentItem)</span>

</div>

<div class="line">

<span id="l00661"></span><span class="lineno">
661</span><span class="comment">
columnView.currentItem.forceActiveFocus();</span>

</div>

<div class="line">

<span id="l00662"></span><span class="lineno">
662</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00663"></span><span class="lineno">
663</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00664"></span><span class="lineno">
664</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00665"></span><span class="lineno">
665</span><span class="comment">\*/</span>

</div>

<div class="line">

<span id="l00666"></span><span class="lineno">
666</span><span class="comment">//END signals & signal handlers</span>

</div>

<div class="line">

<span id="l00667"></span><span class="lineno"> 667</span>

</div>

<div class="line">

<span id="l00668"></span><span class="lineno"> 668</span> Connections {

</div>

<div class="line">

<span id="l00669"></span><span class="lineno"> 669</span> id:
modalConnection

</div>

<div class="line">

<span id="l00670"></span><span class="lineno"> 670</span> target:
root.leftSidebar

</div>

<div class="line">

<span id="l00671"></span><span class="lineno"> 671</span> function
onModalChanged(): void {

</div>

<div class="line">

<span id="l00672"></span><span class="lineno"> 672</span> if
(root.leftSidebar.modal) {

</div>

<div class="line">

<span id="l00673"></span><span class="lineno"> 673</span>
root.leftSidebar.parent = root.QQC2.Overlay.overlay

</div>

<div class="line">

<span id="l00674"></span><span class="lineno"> 674</span>
root.leftSidebar.background.parent.parent = null

</div>

<div class="line">

<span id="l00675"></span><span class="lineno"> 675</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00676"></span><span class="lineno"> 676</span>
root.leftSidebar.parent = sidebarControl

</div>

<div class="line">

<span id="l00677"></span><span class="lineno"> 677</span>
root.leftSidebar.background.parent.parent = sidebarControl

</div>

<div class="line">

<span id="l00678"></span><span class="lineno"> 678</span> }

</div>

<div class="line">

<span id="l00679"></span><span class="lineno"> 679</span> }

</div>

<div class="line">

<span id="l00680"></span><span class="lineno"> 680</span> }

</div>

<div class="line">

<span id="l00681"></span><span class="lineno"> 681</span>
<span class="comment">// Enforce the parent when we are in sidebar
mode</span>

</div>

<div class="line">

<span id="l00682"></span><span class="lineno"> 682</span> Connections {

</div>

<div class="line">

<span id="l00683"></span><span class="lineno"> 683</span> enabled:
root.leftSidebar && root.leftSidebar.contentItem &&
!root.leftSidebar.modal

</div>

<div class="line">

<span id="l00684"></span><span class="lineno"> 684</span> target:
root.leftSidebar?.contentItem.parent ?? null

</div>

<div class="line">

<span id="l00685"></span><span class="lineno"> 685</span> function
onParentChanged () {

</div>

<div class="line">

<span id="l00686"></span><span class="lineno"> 686</span>
root.leftSidebar.contentItem.parent.parent = sidebarControl

</div>

<div class="line">

<span id="l00687"></span><span class="lineno"> 687</span> }

</div>

<div class="line">

<span id="l00688"></span><span class="lineno"> 688</span> }

</div>

<div class="line">

<span id="l00689"></span><span class="lineno"> 689</span>

</div>

<div class="line">

<span id="l00690"></span><span class="lineno"> 690</span> implicitWidth:
contentItem.implicitWidth + leftPadding + rightPadding

</div>

<div class="line">

<span id="l00691"></span><span class="lineno"> 691</span>
implicitHeight: contentItem.implicitHeight + topPadding + bottomPadding

</div>

<div class="line">

<span id="l00692"></span><span class="lineno"> 692</span>

</div>

<div class="line">

<span id="l00693"></span><span class="lineno"> 693</span> Shortcut {

</div>

<div class="line">

<span id="l00694"></span><span class="lineno"> 694</span> sequences: \[
StandardKey.Back \]

</div>

<div class="line">

<span id="l00695"></span><span class="lineno"> 695</span> onActivated:
root.goBack()

</div>

<div class="line">

<span id="l00696"></span><span class="lineno"> 696</span> }

</div>

<div class="line">

<span id="l00697"></span><span class="lineno"> 697</span> Shortcut {

</div>

<div class="line">

<span id="l00698"></span><span class="lineno"> 698</span> sequences: \[
StandardKey.Forward \]

</div>

<div class="line">

<span id="l00699"></span><span class="lineno"> 699</span> onActivated:
root.goForward()

</div>

<div class="line">

<span id="l00700"></span><span class="lineno"> 700</span> }

</div>

<div class="line">

<span id="l00701"></span><span class="lineno"> 701</span>

</div>

<div class="line">

<span id="l00702"></span><span class="lineno"> 702</span>
Keys.forwardTo: \[currentItem\]

</div>

<div class="line">

<span id="l00703"></span><span class="lineno"> 703</span>

</div>

<div class="line">

<span id="l00704"></span><span class="lineno"> 704</span>
GlobalToolBar.PageRowGlobalToolBarStyleGroup {

</div>

<div class="line">

<span id="l00705"></span><span class="lineno"> 705</span> id:
globalToolBar

</div>

<div class="line">

<span id="l00706"></span><span class="lineno"> 706</span> readonly
<span class="keyword">property</span>
<span class="keywordtype">int</span> leftReservedSpace:
(globalToolBarUI.item as
GlobalToolBar.PageRowGlobalToolBarUI)?.leftReservedSpace ?? 0

</div>

<div class="line">

<span id="l00707"></span><span class="lineno"> 707</span> readonly
property <span class="keywordtype">int</span> rightReservedSpace:
(globalToolBarUI.item as
GlobalToolBar.PageRowGlobalToolBarUI)?.rightReservedSpace ?? 0

</div>

<div class="line">

<span id="l00708"></span><span class="lineno"> 708</span> readonly
property int height: globalToolBarUI.height

</div>

<div class="line">

<span id="l00709"></span><span class="lineno"> 709</span> readonly
property Item leftHandleAnchor: (globalToolBarUI.item as
GlobalToolBar.PageRowGlobalToolBarUI)?.leftHandleAnchor ?? null

</div>

<div class="line">

<span id="l00710"></span><span class="lineno"> 710</span> readonly
property Item rightHandleAnchor: (globalToolBarUI.item as
GlobalToolBar.PageRowGlobalToolBarUI)?.rightHandleAnchor ?? null

</div>

<div class="line">

<span id="l00711"></span><span class="lineno"> 711</span> safeArea:
root.SafeArea

</div>

<div class="line">

<span id="l00712"></span><span class="lineno"> 712</span> }

</div>

<div class="line">

<span id="l00713"></span><span class="lineno"> 713</span>

</div>

<div class="line">

<span id="l00714"></span><span class="lineno"> 714</span> QQC2.StackView
{

</div>

<div class="line">

<span id="l00715"></span><span class="lineno"> 715</span> id:
layersStack

</div>

<div class="line">

<span id="l00716"></span><span class="lineno"> 716</span> z: 99

</div>

<div class="line">

<span id="l00717"></span><span class="lineno"> 717</span>
Accessible.role: Accessible.Pane

</div>

<div class="line">

<span id="l00718"></span><span class="lineno"> 718</span> anchors {

</div>

<div class="line">

<span id="l00719"></span><span class="lineno"> 719</span> left:
parent.left

</div>

<div class="line">

<span id="l00720"></span><span class="lineno"> 720</span> top:
parent.top

</div>

<div class="line">

<span id="l00721"></span><span class="lineno"> 721</span> right:
parent.right

</div>

<div class="line">

<span id="l00722"></span><span class="lineno"> 722</span> bottom:
parent.bottom

</div>

<div class="line">

<span id="l00723"></span><span class="lineno"> 723</span> topMargin:
depth \< 2

</div>

<div class="line">

<span id="l00724"></span><span class="lineno"> 724</span> ?
globalToolBarUI.height

</div>

<div class="line">

<span id="l00725"></span><span class="lineno"> 725</span> :
currentItem.KL.<a href="classColumnView.html" class="code hl_class">ColumnView</a>.globalHeader?.height
?? 0

</div>

<div class="line">

<span id="l00726"></span><span class="lineno"> 726</span> bottomMargin:
currentItem.KL.<a href="classColumnView.html" class="code hl_class">ColumnView</a>.globalFooter?.height
?? 0

</div>

<div class="line">

<span id="l00727"></span><span class="lineno"> 727</span> }

</div>

<div class="line">

<span id="l00728"></span><span class="lineno"> 728</span>
<span class="comment">// placeholder as initial item</span>

</div>

<div class="line">

<span id="l00729"></span><span class="lineno"> 729</span> initialItem:
columnViewLayout

</div>

<div class="line">

<span id="l00730"></span><span class="lineno"> 730</span>

</div>

<div class="line">

<span id="l00731"></span><span class="lineno"> 731</span>
onDepthChanged: {

</div>

<div class="line">

<span id="l00732"></span><span class="lineno"> 732</span>
<span class="keywordflow">if</span> (depth \< 2) {

</div>

<div class="line">

<span id="l00733"></span><span class="lineno"> 733</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00734"></span><span class="lineno"> 734</span> }

</div>

<div class="line">

<span id="l00735"></span><span class="lineno"> 735</span> let item =
layersStack.<a href="classColumnView.html#aa0b64d5fa59a79539581aad99b7c9c3b"
class="code hl_function">get</a>(depth - 1)

</div>

<div class="line">

<span id="l00736"></span><span class="lineno"> 736</span>
<span class="comment">// headers are parented to items in layers, so
items can't clip otherwise headers become invisible</span>

</div>

<div class="line">

<span id="l00737"></span><span class="lineno"> 737</span> item.clip =
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00738"></span><span class="lineno"> 738</span>

</div>

<div class="line">

<span id="l00739"></span><span class="lineno"> 739</span>
<span class="comment">// For layers reparent the global header to the
page</span>

</div>

<div class="line">

<span id="l00740"></span><span class="lineno"> 740</span>
<span class="keyword">const</span> header =
item.KL.ColumnView.globalHeader

</div>

<div class="line">

<span id="l00741"></span><span class="lineno"> 741</span> header.parent
= item

</div>

<div class="line">

<span id="l00742"></span><span class="lineno"> 742</span>
header.anchors.bottom = item.top

</div>

<div class="line">

<span id="l00743"></span><span class="lineno"> 743</span>
header.anchors.left = item.left

</div>

<div class="line">

<span id="l00744"></span><span class="lineno"> 744</span>
header.anchors.right = item.right

</div>

<div class="line">

<span id="l00745"></span><span class="lineno"> 745</span>

</div>

<div class="line">

<span id="l00746"></span><span class="lineno"> 746</span>
<span class="keyword">const</span> footer =
item.KL.ColumnView.globalFooter

</div>

<div class="line">

<span id="l00747"></span><span class="lineno"> 747</span> footer.parent
= item

</div>

<div class="line">

<span id="l00748"></span><span class="lineno"> 748</span>
footer.anchors.top = item.bottom

</div>

<div class="line">

<span id="l00749"></span><span class="lineno"> 749</span>
footer.anchors.left = item.left

</div>

<div class="line">

<span id="l00750"></span><span class="lineno"> 750</span>
footer.anchors.right = item.right

</div>

<div class="line">

<span id="l00751"></span><span class="lineno"> 751</span> }

</div>

<div class="line">

<span id="l00752"></span><span class="lineno"> 752</span>

</div>

<div class="line">

<span id="l00753"></span><span class="lineno"> 753</span> function
clear(): void {

</div>

<div class="line">

<span id="l00754"></span><span class="lineno"> 754</span>
<span class="comment">// don't let it kill the main page row</span>

</div>

<div class="line">

<span id="l00755"></span><span class="lineno"> 755</span> const d =
layersStack.depth;

</div>

<div class="line">

<span id="l00756"></span><span class="lineno"> 756</span>
<span class="keywordflow">for</span> (let i = 1; i \< d; ++i) {

</div>

<div class="line">

<span id="l00757"></span><span class="lineno"> 757</span> pop();

</div>

<div class="line">

<span id="l00758"></span><span class="lineno"> 758</span> }

</div>

<div class="line">

<span id="l00759"></span><span class="lineno"> 759</span> }

</div>

<div class="line">

<span id="l00760"></span><span class="lineno"> 760</span>

</div>

<div class="line">

<span id="l00761"></span><span class="lineno"> 761</span> popEnter:
Transition {

</div>

<div class="line">

<span id="l00762"></span><span class="lineno"> 762</span> PauseAnimation
{

</div>

<div class="line">

<span id="l00763"></span><span class="lineno"> 763</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00764"></span><span class="lineno"> 764</span> }

</div>

<div class="line">

<span id="l00765"></span><span class="lineno"> 765</span> PropertyAction
{

</div>

<div class="line">

<span id="l00766"></span><span class="lineno"> 766</span> property:
<span class="stringliteral">"opacity"</span>

</div>

<div class="line">

<span id="l00767"></span><span class="lineno"> 767</span> value: 1

</div>

<div class="line">

<span id="l00768"></span><span class="lineno"> 768</span> }

</div>

<div class="line">

<span id="l00769"></span><span class="lineno"> 769</span> }

</div>

<div class="line">

<span id="l00770"></span><span class="lineno"> 770</span> popExit:
Transition {

</div>

<div class="line">

<span id="l00771"></span><span class="lineno"> 771</span>
ParallelAnimation {

</div>

<div class="line">

<span id="l00772"></span><span class="lineno"> 772</span>
OpacityAnimator {

</div>

<div class="line">

<span id="l00773"></span><span class="lineno"> 773</span> from: 1

</div>

<div class="line">

<span id="l00774"></span><span class="lineno"> 774</span> to: 0

</div>

<div class="line">

<span id="l00775"></span><span class="lineno"> 775</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00776"></span><span class="lineno"> 776</span> easing.type:
Easing.InOutCubic

</div>

<div class="line">

<span id="l00777"></span><span class="lineno"> 777</span> }

</div>

<div class="line">

<span id="l00778"></span><span class="lineno"> 778</span> YAnimator {

</div>

<div class="line">

<span id="l00779"></span><span class="lineno"> 779</span> from: 0

</div>

<div class="line">

<span id="l00780"></span><span class="lineno"> 780</span> to: height/2

</div>

<div class="line">

<span id="l00781"></span><span class="lineno"> 781</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00782"></span><span class="lineno"> 782</span> easing.type:
Easing.InCubic

</div>

<div class="line">

<span id="l00783"></span><span class="lineno"> 783</span> }

</div>

<div class="line">

<span id="l00784"></span><span class="lineno"> 784</span> }

</div>

<div class="line">

<span id="l00785"></span><span class="lineno"> 785</span> }

</div>

<div class="line">

<span id="l00786"></span><span class="lineno"> 786</span>

</div>

<div class="line">

<span id="l00787"></span><span class="lineno"> 787</span> pushEnter:
Transition {

</div>

<div class="line">

<span id="l00788"></span><span class="lineno"> 788</span>
ParallelAnimation {

</div>

<div class="line">

<span id="l00789"></span><span class="lineno"> 789</span>
<span class="comment">// NOTE: It's a PropertyAnimation instead of an
Animator because with an animator the item will be visible for an
instant before starting to fade</span>

</div>

<div class="line">

<span id="l00790"></span><span class="lineno"> 790</span>
PropertyAnimation {

</div>

<div class="line">

<span id="l00791"></span><span class="lineno"> 791</span> property:
<span class="stringliteral">"opacity"</span>

</div>

<div class="line">

<span id="l00792"></span><span class="lineno"> 792</span> from: 0

</div>

<div class="line">

<span id="l00793"></span><span class="lineno"> 793</span> to: 1

</div>

<div class="line">

<span id="l00794"></span><span class="lineno"> 794</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00795"></span><span class="lineno"> 795</span> easing.type:
Easing.InOutCubic

</div>

<div class="line">

<span id="l00796"></span><span class="lineno"> 796</span> }

</div>

<div class="line">

<span id="l00797"></span><span class="lineno"> 797</span> YAnimator {

</div>

<div class="line">

<span id="l00798"></span><span class="lineno"> 798</span> from: height/2

</div>

<div class="line">

<span id="l00799"></span><span class="lineno"> 799</span> to: 0

</div>

<div class="line">

<span id="l00800"></span><span class="lineno"> 800</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00801"></span><span class="lineno"> 801</span> easing.type:
Easing.OutCubic

</div>

<div class="line">

<span id="l00802"></span><span class="lineno"> 802</span> }

</div>

<div class="line">

<span id="l00803"></span><span class="lineno"> 803</span> }

</div>

<div class="line">

<span id="l00804"></span><span class="lineno"> 804</span> }

</div>

<div class="line">

<span id="l00805"></span><span class="lineno"> 805</span>

</div>

<div class="line">

<span id="l00806"></span><span class="lineno"> 806</span>

</div>

<div class="line">

<span id="l00807"></span><span class="lineno"> 807</span>

</div>

<div class="line">

<span id="l00808"></span><span class="lineno"> 808</span> pushExit:
Transition {

</div>

<div class="line">

<span id="l00809"></span><span class="lineno"> 809</span> PauseAnimation
{

</div>

<div class="line">

<span id="l00810"></span><span class="lineno"> 810</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00811"></span><span class="lineno"> 811</span> }

</div>

<div class="line">

<span id="l00812"></span><span class="lineno"> 812</span> }

</div>

<div class="line">

<span id="l00813"></span><span class="lineno"> 813</span>

</div>

<div class="line">

<span id="l00814"></span><span class="lineno"> 814</span> replaceEnter:
Transition {

</div>

<div class="line">

<span id="l00815"></span><span class="lineno"> 815</span>
ParallelAnimation {

</div>

<div class="line">

<span id="l00816"></span><span class="lineno"> 816</span>
OpacityAnimator {

</div>

<div class="line">

<span id="l00817"></span><span class="lineno"> 817</span> from: 0

</div>

<div class="line">

<span id="l00818"></span><span class="lineno"> 818</span> to: 1

</div>

<div class="line">

<span id="l00819"></span><span class="lineno"> 819</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00820"></span><span class="lineno"> 820</span> easing.type:
Easing.InOutCubic

</div>

<div class="line">

<span id="l00821"></span><span class="lineno"> 821</span> }

</div>

<div class="line">

<span id="l00822"></span><span class="lineno"> 822</span> YAnimator {

</div>

<div class="line">

<span id="l00823"></span><span class="lineno"> 823</span> from: height/2

</div>

<div class="line">

<span id="l00824"></span><span class="lineno"> 824</span> to: 0

</div>

<div class="line">

<span id="l00825"></span><span class="lineno"> 825</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00826"></span><span class="lineno"> 826</span> easing.type:
Easing.OutCubic

</div>

<div class="line">

<span id="l00827"></span><span class="lineno"> 827</span> }

</div>

<div class="line">

<span id="l00828"></span><span class="lineno"> 828</span> }

</div>

<div class="line">

<span id="l00829"></span><span class="lineno"> 829</span> }

</div>

<div class="line">

<span id="l00830"></span><span class="lineno"> 830</span>

</div>

<div class="line">

<span id="l00831"></span><span class="lineno"> 831</span> replaceExit:
Transition {

</div>

<div class="line">

<span id="l00832"></span><span class="lineno"> 832</span>
ParallelAnimation {

</div>

<div class="line">

<span id="l00833"></span><span class="lineno"> 833</span>
OpacityAnimator {

</div>

<div class="line">

<span id="l00834"></span><span class="lineno"> 834</span> from: 1

</div>

<div class="line">

<span id="l00835"></span><span class="lineno"> 835</span> to: 0

</div>

<div class="line">

<span id="l00836"></span><span class="lineno"> 836</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00837"></span><span class="lineno"> 837</span> easing.type:
Easing.InCubic

</div>

<div class="line">

<span id="l00838"></span><span class="lineno"> 838</span> }

</div>

<div class="line">

<span id="l00839"></span><span class="lineno"> 839</span> YAnimator {

</div>

<div class="line">

<span id="l00840"></span><span class="lineno"> 840</span> from: 0

</div>

<div class="line">

<span id="l00841"></span><span class="lineno"> 841</span> to: -height/2

</div>

<div class="line">

<span id="l00842"></span><span class="lineno"> 842</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00843"></span><span class="lineno"> 843</span> easing.type:
Easing.InOutCubic

</div>

<div class="line">

<span id="l00844"></span><span class="lineno"> 844</span> }

</div>

<div class="line">

<span id="l00845"></span><span class="lineno"> 845</span> }

</div>

<div class="line">

<span id="l00846"></span><span class="lineno"> 846</span> }

</div>

<div class="line">

<span id="l00847"></span><span class="lineno"> 847</span> }

</div>

<div class="line">

<span id="l00848"></span><span class="lineno"> 848</span>

</div>

<div class="line">

<span id="l00849"></span><span class="lineno"> 849</span> Loader {

</div>

<div class="line">

<span id="l00850"></span><span class="lineno"> 850</span> id:
globalToolBarUI

</div>

<div class="line">

<span id="l00851"></span><span class="lineno"> 851</span> anchors {

</div>

<div class="line">

<span id="l00852"></span><span class="lineno"> 852</span> left:
parent.left

</div>

<div class="line">

<span id="l00853"></span><span class="lineno"> 853</span> top:
parent.top

</div>

<div class="line">

<span id="l00854"></span><span class="lineno"> 854</span> right:
parent.right

</div>

<div class="line">

<span id="l00855"></span><span class="lineno"> 855</span> }

</div>

<div class="line">

<span id="l00856"></span><span class="lineno"> 856</span> z: 100

</div>

<div class="line">

<span id="l00857"></span><span class="lineno"> 857</span>
<span class="keyword">property</span> QT.Control pageRow: root

</div>

<div class="line">

<span id="l00858"></span><span class="lineno"> 858</span> active:
globalToolBar.actualStyle !== KC.ApplicationHeaderStyle.None \|\|
(root.leadingVisibleItem && root.leadingVisibleItem.globalToolBarStyle
=== KC.ApplicationHeaderStyle.ToolBar)

</div>

<div class="line">

<span id="l00859"></span><span class="lineno"> 859</span> visible:
active

</div>

<div class="line">

<span id="l00860"></span><span class="lineno"> 860</span> height: active
? implicitHeight : 0

</div>

<div class="line">

<span id="l00861"></span><span class="lineno"> 861</span>
<span class="comment">// If load is asynchronous, it will fail to
compute the initial implicitHeight</span>

</div>

<div class="line">

<span id="l00862"></span><span class="lineno"> 862</span>
<span class="comment">//
https://bugs.kde.org/show_bug.cgi?id=442660</span>

</div>

<div class="line">

<span id="l00863"></span><span class="lineno"> 863</span> asynchronous:
false

</div>

<div class="line">

<span id="l00864"></span><span class="lineno"> 864</span> source:
Qt.resolvedUrl(<span class="stringliteral">"private/globaltoolbar/PageRowGlobalToolBarUI.qml"</span>);

</div>

<div class="line">

<span id="l00865"></span><span class="lineno"> 865</span> }

</div>

<div class="line">

<span id="l00866"></span><span class="lineno"> 866</span>

</div>

<div class="line">

<span id="l00867"></span><span class="lineno"> 867</span> QtObject {

</div>

<div class="line">

<span id="l00868"></span><span class="lineno"> 868</span> id: pagesLogic

</div>

<div class="line">

<span id="l00869"></span><span class="lineno"> 869</span> readonly
<span class="keyword">property</span> var componentCache:
<span class="keyword">new</span> Array()

</div>

<div class="line">

<span id="l00870"></span><span class="lineno"> 870</span>

</div>

<div class="line">

<span id="l00871"></span><span class="lineno"> 871</span> property
Component \_\_mobileDialogLayerComponent

</div>

<div class="line">

<span id="l00872"></span><span class="lineno"> 872</span>

</div>

<div class="line">

<span id="l00873"></span><span class="lineno"> 873</span> function
getMobileDialogLayerComponent() {

</div>

<div class="line">

<span id="l00874"></span><span class="lineno"> 874</span>
<span class="keywordflow">if</span> (!\_\_mobileDialogLayerComponent) {

</div>

<div class="line">

<span id="l00875"></span><span class="lineno"> 875</span>
\_\_mobileDialogLayerComponent =
Qt.createComponent(Qt.resolvedUrl(<span class="stringliteral">"private/MobileDialogLayer.qml"</span>));

</div>

<div class="line">

<span id="l00876"></span><span class="lineno"> 876</span> }

</div>

<div class="line">

<span id="l00877"></span><span class="lineno"> 877</span>
<span class="keywordflow">return</span> \_\_mobileDialogLayerComponent;

</div>

<div class="line">

<span id="l00878"></span><span class="lineno"> 878</span> }

</div>

<div class="line">

<span id="l00879"></span><span class="lineno"> 879</span>

</div>

<div class="line">

<span id="l00880"></span><span class="lineno"> 880</span> function
verifyPages(pages, properties): bool {

</div>

<div class="line">

<span id="l00881"></span><span class="lineno"> 881</span> function
validPage(page) {

</div>

<div class="line">

<span id="l00882"></span><span class="lineno"> 882</span>
<span class="comment">//don't try adding an already existing page</span>

</div>

<div class="line">

<span id="l00883"></span><span class="lineno"> 883</span>
<span class="keywordflow">if</span> (page instanceof QT.Page &&
columnView.containsItem(page)) {

</div>

<div class="line">

<span id="l00884"></span><span class="lineno"> 884</span>
console.log(\`Page \${page} is already in the
<a href="classPageRow.html" class="code hl_class">PageRow</a>\`)

</div>

<div class="line">

<span id="l00885"></span><span class="lineno"> 885</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00886"></span><span class="lineno"> 886</span> }

</div>

<div class="line">

<span id="l00887"></span><span class="lineno"> 887</span>
<span class="keywordflow">return</span> page instanceof QT.Page \|\|
page instanceof Component \|\| typeof page ===
<span class="stringliteral">'string'</span>

</div>

<div class="line">

<span id="l00888"></span><span class="lineno"> 888</span> \|\| (page &&
typeof page === <span class="stringliteral">'object'</span> && typeof
page.toString() === <span class="stringliteral">'string'</span>)

</div>

<div class="line">

<span id="l00889"></span><span class="lineno"> 889</span> }

</div>

<div class="line">

<span id="l00890"></span><span class="lineno"> 890</span>

</div>

<div class="line">

<span id="l00891"></span><span class="lineno"> 891</span>
<span class="comment">// check page/pages that it is/they are
valid</span>

</div>

<div class="line">

<span id="l00892"></span><span class="lineno"> 892</span>
<span class="keyword">const</span> pagesIsArr = Array.isArray(pages) &&
pages.length \> 0

</div>

<div class="line">

<span id="l00893"></span><span class="lineno"> 893</span> let
isValidArrOfPages = pagesIsArr;

</div>

<div class="line">

<span id="l00894"></span><span class="lineno"> 894</span>

</div>

<div class="line">

<span id="l00895"></span><span class="lineno"> 895</span>
<span class="keywordflow">if</span> (pagesIsArr) {

</div>

<div class="line">

<span id="l00896"></span><span class="lineno"> 896</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
page of pages) {

</div>

<div class="line">

<span id="l00897"></span><span class="lineno"> 897</span>
<span class="keywordflow">if</span> (!validPage(page)) {

</div>

<div class="line">

<span id="l00898"></span><span class="lineno"> 898</span>
isValidArrOfPages = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00899"></span><span class="lineno"> 899</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00900"></span><span class="lineno"> 900</span> }

</div>

<div class="line">

<span id="l00901"></span><span class="lineno"> 901</span> }

</div>

<div class="line">

<span id="l00902"></span><span class="lineno"> 902</span> }

</div>

<div class="line">

<span id="l00903"></span><span class="lineno"> 903</span>

</div>

<div class="line">

<span id="l00904"></span><span class="lineno"> 904</span>
<span class="comment">// check properties object/array object
validity</span>

</div>

<div class="line">

<span id="l00905"></span><span class="lineno"> 905</span>
<span class="keyword">const</span> isProp = typeof properties ===
<span class="stringliteral">'object'</span>;

</div>

<div class="line">

<span id="l00906"></span><span class="lineno"> 906</span>
<span class="keyword">const</span> propsIsArr =
Array.isArray(properties) && properties.length \> 0

</div>

<div class="line">

<span id="l00907"></span><span class="lineno"> 907</span> let
isValidPropArr = propsIsArr;

</div>

<div class="line">

<span id="l00908"></span><span class="lineno"> 908</span>

</div>

<div class="line">

<span id="l00909"></span><span class="lineno"> 909</span>
<span class="keywordflow">if</span> (propsIsArr) {

</div>

<div class="line">

<span id="l00910"></span><span class="lineno"> 910</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
prop of properties) {

</div>

<div class="line">

<span id="l00911"></span><span class="lineno"> 911</span>
<span class="keywordflow">if</span> (typeof prop !==
<span class="stringliteral">'object'</span>) {

</div>

<div class="line">

<span id="l00912"></span><span class="lineno"> 912</span> isValidPropArr
= <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00913"></span><span class="lineno"> 913</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00914"></span><span class="lineno"> 914</span> }

</div>

<div class="line">

<span id="l00915"></span><span class="lineno"> 915</span> }

</div>

<div class="line">

<span id="l00916"></span><span class="lineno"> 916</span> isValidPropArr
= isValidPropArr && pages.length === properties.length

</div>

<div class="line">

<span id="l00917"></span><span class="lineno"> 917</span> }

</div>

<div class="line">

<span id="l00918"></span><span class="lineno"> 918</span>

</div>

<div class="line">

<span id="l00919"></span><span class="lineno"> 919</span>
<span class="keywordflow">return</span> (validPage(pages) \|\|
isValidArrOfPages)

</div>

<div class="line">

<span id="l00920"></span><span class="lineno"> 920</span> &&
(!properties \|\| (isProp \|\| isValidPropArr))

</div>

<div class="line">

<span id="l00921"></span><span class="lineno"> 921</span> }

</div>

<div class="line">

<span id="l00922"></span><span class="lineno"> 922</span>

</div>

<div class="line">

<span id="l00923"></span><span class="lineno"> 923</span> function
insertPage_unchecked(position, page, properties) {

</div>

<div class="line">

<span id="l00924"></span><span class="lineno"> 924</span>
columnView.<a href="classPageRow.html#a998cdd3369e4e1e194378cef7e9a239e"
class="code hl_function">pop</a>(position - 1);

</div>

<div class="line">

<span id="l00925"></span><span class="lineno"> 925</span>

</div>

<div class="line">

<span id="l00926"></span><span class="lineno"> 926</span>
<span class="comment">// figure out if more than one page is being
pushed</span>

</div>

<div class="line">

<span id="l00927"></span><span class="lineno"> 927</span> let pages;

</div>

<div class="line">

<span id="l00928"></span><span class="lineno"> 928</span> let propsArray
= \[\];

</div>

<div class="line">

<span id="l00929"></span><span class="lineno"> 929</span>
<span class="keywordflow">if</span> (page instanceof Array) {

</div>

<div class="line">

<span id="l00930"></span><span class="lineno"> 930</span> pages = page;

</div>

<div class="line">

<span id="l00931"></span><span class="lineno"> 931</span> page =
pages.pop();

</div>

<div class="line">

<span id="l00932"></span><span class="lineno"> 932</span> }

</div>

<div class="line">

<span id="l00933"></span><span class="lineno"> 933</span>
<span class="keywordflow">if</span> (properties instanceof Array) {

</div>

<div class="line">

<span id="l00934"></span><span class="lineno"> 934</span> propsArray =
properties;

</div>

<div class="line">

<span id="l00935"></span><span class="lineno"> 935</span> properties =
propsArray.pop();

</div>

<div class="line">

<span id="l00936"></span><span class="lineno"> 936</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00937"></span><span class="lineno"> 937</span> propsArray =
\[properties\];

</div>

<div class="line">

<span id="l00938"></span><span class="lineno"> 938</span> }

</div>

<div class="line">

<span id="l00939"></span><span class="lineno"> 939</span>

</div>

<div class="line">

<span id="l00940"></span><span class="lineno"> 940</span>
<span class="comment">// push any extra defined pages onto the
stack</span>

</div>

<div class="line">

<span id="l00941"></span><span class="lineno"> 941</span>
<span class="keywordflow">if</span> (pages) {

</div>

<div class="line">

<span id="l00942"></span><span class="lineno"> 942</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
i in pages) {

</div>

<div class="line">

<span id="l00943"></span><span class="lineno"> 943</span> let tPage =
pages\[i\];

</div>

<div class="line">

<span id="l00944"></span><span class="lineno"> 944</span> let tProps =
propsArray\[i\];

</div>

<div class="line">

<span id="l00945"></span><span class="lineno"> 945</span>

</div>

<div class="line">

<span id="l00946"></span><span class="lineno"> 946</span>
pagesLogic.initAndInsertPage(position, tPage, tProps);

</div>

<div class="line">

<span id="l00947"></span><span class="lineno"> 947</span> ++position;

</div>

<div class="line">

<span id="l00948"></span><span class="lineno"> 948</span> }

</div>

<div class="line">

<span id="l00949"></span><span class="lineno"> 949</span> }

</div>

<div class="line">

<span id="l00950"></span><span class="lineno"> 950</span>

</div>

<div class="line">

<span id="l00951"></span><span class="lineno"> 951</span>
<span class="comment">// initialize the page</span>

</div>

<div class="line">

<span id="l00952"></span><span class="lineno"> 952</span>
<span class="keyword">const</span> pageItem =
pagesLogic.initAndInsertPage(position, page, properties);

</div>

<div class="line">

<span id="l00953"></span><span class="lineno"> 953</span>

</div>

<div class="line">

<span id="l00954"></span><span class="lineno"> 954</span>
root.pagePushed(pageItem);

</div>

<div class="line">

<span id="l00955"></span><span class="lineno"> 955</span>

</div>

<div class="line">

<span id="l00956"></span><span class="lineno"> 956</span>
<span class="keywordflow">return</span> pageItem;

</div>

<div class="line">

<span id="l00957"></span><span class="lineno"> 957</span> }

</div>

<div class="line">

<span id="l00958"></span><span class="lineno"> 958</span>

</div>

<div class="line">

<span id="l00959"></span><span class="lineno"> 959</span> function
getPageComponent(page): Component {

</div>

<div class="line">

<span id="l00960"></span><span class="lineno"> 960</span> let pageComp;

</div>

<div class="line">

<span id="l00961"></span><span class="lineno"> 961</span>

</div>

<div class="line">

<span id="l00962"></span><span class="lineno"> 962</span>
<span class="keywordflow">if</span> (page.createObject) {

</div>

<div class="line">

<span id="l00963"></span><span class="lineno"> 963</span>
<span class="comment">// page defined as component</span>

</div>

<div class="line">

<span id="l00964"></span><span class="lineno"> 964</span> pageComp =
page;

</div>

<div class="line">

<span id="l00965"></span><span class="lineno"> 965</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (typeof page ===
<span class="stringliteral">"string"</span>) {

</div>

<div class="line">

<span id="l00966"></span><span class="lineno"> 966</span>
<span class="comment">// page defined as string (a url)</span>

</div>

<div class="line">

<span id="l00967"></span><span class="lineno"> 967</span> pageComp =
pagesLogic.componentCache\[page\];

</div>

<div class="line">

<span id="l00968"></span><span class="lineno"> 968</span>
<span class="keywordflow">if</span> (!pageComp) {

</div>

<div class="line">

<span id="l00969"></span><span class="lineno"> 969</span> pageComp =
pagesLogic.componentCache\[page\] = Qt.createComponent(page);

</div>

<div class="line">

<span id="l00970"></span><span class="lineno"> 970</span> }

</div>

<div class="line">

<span id="l00971"></span><span class="lineno"> 971</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (typeof page ===
<span class="stringliteral">"object"</span> && !(page instanceof Item)
&& typeof page.toString ===
<span class="stringliteral">"function"</span>) {

</div>

<div class="line">

<span id="l00972"></span><span class="lineno"> 972</span>
<span class="comment">// page defined as url (QML value type, not a
string)</span>

</div>

<div class="line">

<span id="l00973"></span><span class="lineno"> 973</span> pageComp =
pagesLogic.componentCache\[page.toString()\];

</div>

<div class="line">

<span id="l00974"></span><span class="lineno"> 974</span>
<span class="keywordflow">if</span> (!pageComp) {

</div>

<div class="line">

<span id="l00975"></span><span class="lineno"> 975</span> pageComp =
pagesLogic.componentCache\[page.toString()\] =
Qt.createComponent(page.toString());

</div>

<div class="line">

<span id="l00976"></span><span class="lineno"> 976</span> }

</div>

<div class="line">

<span id="l00977"></span><span class="lineno"> 977</span> }

</div>

<div class="line">

<span id="l00978"></span><span class="lineno"> 978</span>

</div>

<div class="line">

<span id="l00979"></span><span class="lineno"> 979</span>
<span class="keywordflow">return</span> pageComp

</div>

<div class="line">

<span id="l00980"></span><span class="lineno"> 980</span> }

</div>

<div class="line">

<span id="l00981"></span><span class="lineno"> 981</span>

</div>

<div class="line">

<span id="l00982"></span><span class="lineno"> 982</span> function
initPage(page, properties):
QT.<a href="classPage.html" class="code hl_class">Page</a> {

</div>

<div class="line">

<span id="l00983"></span><span class="lineno"> 983</span> const pageComp
= getPageComponent(page, properties);

</div>

<div class="line">

<span id="l00984"></span><span class="lineno"> 984</span>

</div>

<div class="line">

<span id="l00985"></span><span class="lineno"> 985</span>
<span class="keywordflow">if</span> (pageComp) {

</div>

<div class="line">

<span id="l00986"></span><span class="lineno"> 986</span>
<span class="comment">// instantiate page from component</span>

</div>

<div class="line">

<span id="l00987"></span><span class="lineno"> 987</span>
<span class="comment">// Important: The parent needs to be set otherwise
a reference needs to be kept around</span>

</div>

<div class="line">

<span id="l00988"></span><span class="lineno"> 988</span>
<span class="comment">// to avoid the page being garbage
collected.</span>

</div>

<div class="line">

<span id="l00989"></span><span class="lineno"> 989</span> page =
pageComp.createObject(pagesLogic, properties \|\| {});

</div>

<div class="line">

<span id="l00990"></span><span class="lineno"> 990</span>

</div>

<div class="line">

<span id="l00991"></span><span class="lineno"> 991</span>
<span class="keywordflow">if</span> (pageComp.status ===
Component.Error) {

</div>

<div class="line">

<span id="l00992"></span><span class="lineno"> 992</span>
<span class="keywordflow">throw</span> <span class="keyword">new</span>
Error(<span class="stringliteral">"Error while loading page: "</span> +
pageComp.errorString());

</div>

<div class="line">

<span id="l00993"></span><span class="lineno"> 993</span> }

</div>

<div class="line">

<span id="l00994"></span><span class="lineno"> 994</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00995"></span><span class="lineno"> 995</span>
<span class="comment">// copy properties to the page</span>

</div>

<div class="line">

<span id="l00996"></span><span class="lineno"> 996</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
prop in properties) {

</div>

<div class="line">

<span id="l00997"></span><span class="lineno"> 997</span>
<span class="keywordflow">if</span> (page.hasOwnProperty(prop)) {

</div>

<div class="line">

<span id="l00998"></span><span class="lineno"> 998</span> page\[prop\] =
properties\[prop\];

</div>

<div class="line">

<span id="l00999"></span><span class="lineno"> 999</span> }

</div>

<div class="line">

<span id="l01000"></span><span class="lineno"> 1000</span> }

</div>

<div class="line">

<span id="l01001"></span><span class="lineno"> 1001</span> }

</div>

<div class="line">

<span id="l01002"></span><span class="lineno"> 1002</span>
<span class="keywordflow">return</span> page;

</div>

<div class="line">

<span id="l01003"></span><span class="lineno"> 1003</span> }

</div>

<div class="line">

<span id="l01004"></span><span class="lineno"> 1004</span>

</div>

<div class="line">

<span id="l01005"></span><span class="lineno"> 1005</span> function
initAndInsertPage(position, page, properties):
QT.<a href="classPage.html" class="code hl_class">Page</a> {

</div>

<div class="line">

<span id="l01006"></span><span class="lineno"> 1006</span> page =
initPage(page, properties);

</div>

<div class="line">

<span id="l01007"></span><span class="lineno"> 1007</span>
columnView.insertItem(position, page);

</div>

<div class="line">

<span id="l01008"></span><span class="lineno"> 1008</span>
<span class="keywordflow">return</span> page;

</div>

<div class="line">

<span id="l01009"></span><span class="lineno"> 1009</span> }

</div>

<div class="line">

<span id="l01010"></span><span class="lineno"> 1010</span> }

</div>

<div class="line">

<span id="l01011"></span><span class="lineno"> 1011</span>

</div>

<div class="line">

<span id="l01012"></span><span class="lineno"> 1012</span> Item {

</div>

<div class="line">

<span id="l01013"></span><span class="lineno"> 1013</span> Item {

</div>

<div class="line">

<span id="l01014"></span><span class="lineno"> 1014</span> id:
columnViewLayout

</div>

<div class="line">

<span id="l01015"></span><span class="lineno"> 1015</span> anchors {

</div>

<div class="line">

<span id="l01016"></span><span class="lineno"> 1016</span> fill: parent

</div>

<div class="line">

<span id="l01017"></span><span class="lineno"> 1017</span>
<span class="comment">// Use this instead Layout.topMargin in RowLayout
seems to be unreliable</span>

</div>

<div class="line">

<span id="l01018"></span><span class="lineno"> 1018</span> topMargin:
-layersStack.y

</div>

<div class="line">

<span id="l01019"></span><span class="lineno"> 1019</span> }

</div>

<div class="line">

<span id="l01020"></span><span class="lineno"> 1020</span> readonly
<span class="keyword">property</span> alias columnView: columnView

</div>

<div class="line">

<span id="l01021"></span><span class="lineno"> 1021</span>
<span class="comment">// set the pagestack of this and all children to
root, otherwise</span>

</div>

<div class="line">

<span id="l01022"></span><span class="lineno"> 1022</span>
<span class="comment">// they would automatically resolve to the layer's
stackview</span>

</div>

<div class="line">

<span id="l01023"></span><span class="lineno"> 1023</span>
KL.PageStack.pageStack: root

</div>

<div class="line">

<span id="l01024"></span><span class="lineno"> 1024</span>

</div>

<div class="line">

<span id="l01025"></span><span class="lineno"> 1025</span> Item {

</div>

<div class="line">

<span id="l01026"></span><span class="lineno"> 1026</span> id:
sidebarControl

</div>

<div class="line">

<span id="l01027"></span><span class="lineno"> 1027</span> anchors {

</div>

<div class="line">

<span id="l01028"></span><span class="lineno"> 1028</span> left:
parent.left

</div>

<div class="line">

<span id="l01029"></span><span class="lineno"> 1029</span> top:
parent.top

</div>

<div class="line">

<span id="l01030"></span><span class="lineno"> 1030</span> bottom:
parent.bottom

</div>

<div class="line">

<span id="l01031"></span><span class="lineno"> 1031</span> }

</div>

<div class="line">

<span id="l01032"></span><span class="lineno"> 1032</span> transform:
Translate {

</div>

<div class="line">

<span id="l01033"></span><span class="lineno"> 1033</span> x:
root.mirrored ? -sidebarControl.Primitives.ScenePosition.x : 0

</div>

<div class="line">

<span id="l01034"></span><span class="lineno"> 1034</span> }

</div>

<div class="line">

<span id="l01035"></span><span class="lineno"> 1035</span> z: 1

</div>

<div class="line">

<span id="l01036"></span><span class="lineno"> 1036</span> width:
visible ? root.leftSidebar.width \* root.leftSidebar.position : 0

</div>

<div class="line">

<span id="l01037"></span><span class="lineno"> 1037</span>
<span class="comment">// Using leftSidebar.position instead of visible
because leftSidebar.visible depends from its main item visibility which
is our child so would be a loop</span>

</div>

<div class="line">

<span id="l01038"></span><span class="lineno"> 1038</span> visible:
root.leftSidebar && children.length \> 0

</div>

<div class="line">

<span id="l01039"></span><span class="lineno"> 1039</span> }

</div>

<div class="line">

<span id="l01040"></span><span class="lineno"> 1040</span>

</div>

<div class="line">

<span id="l01041"></span><span class="lineno"> 1041</span> KL.ColumnView
{

</div>

<div class="line">

<span id="l01042"></span><span class="lineno"> 1042</span> id:
columnView

</div>

<div class="line">

<span id="l01043"></span><span class="lineno"> 1043</span> anchors {

</div>

<div class="line">

<span id="l01044"></span><span class="lineno"> 1044</span> left:
sidebarControl.right

</div>

<div class="line">

<span id="l01045"></span><span class="lineno"> 1045</span> top:
parent.top

</div>

<div class="line">

<span id="l01046"></span><span class="lineno"> 1046</span> right:
parent.right

</div>

<div class="line">

<span id="l01047"></span><span class="lineno"> 1047</span> bottom:
parent.bottom

</div>

<div class="line">

<span id="l01048"></span><span class="lineno"> 1048</span> }

</div>

<div class="line">

<span id="l01049"></span><span class="lineno"> 1049</span>

</div>

<div class="line">

<span id="l01050"></span><span class="lineno"> 1050</span> topPadding:
(globalToolBarUI.item as
GlobalToolBar.PageRowGlobalToolBarUI)?.breadcrumbVisible

</div>

<div class="line">

<span id="l01051"></span><span class="lineno"> 1051</span> ?
globalToolBarUI.height : 0

</div>

<div class="line">

<span id="l01052"></span><span class="lineno"> 1052</span>

</div>

<div class="line">

<span id="l01053"></span><span class="lineno"> 1053</span> Component {

</div>

<div class="line">

<span id="l01054"></span><span class="lineno"> 1054</span> id:
pageTranslation

</div>

<div class="line">

<span id="l01055"></span><span class="lineno"> 1055</span> Translate {

</div>

<div class="line">

<span id="l01056"></span><span class="lineno"> 1056</span> id:
transitionTransform

</div>

<div class="line">

<span id="l01057"></span><span class="lineno"> 1057</span> required
property Item page

</div>

<div class="line">

<span id="l01058"></span><span class="lineno"> 1058</span> property bool
wasDragging

</div>

<div class="line">

<span id="l01059"></span><span class="lineno"> 1059</span> readonly
property bool active: columnView.moving

</div>

<div class="line">

<span id="l01060"></span><span class="lineno"> 1060</span> &&
columnView.columnResizeMode ===
KL.<a href="classColumnView.html" class="code hl_class">ColumnView</a>.SingleColumn

</div>

<div class="line">

<span id="l01061"></span><span class="lineno"> 1061</span> &&
page.background

</div>

<div class="line">

<span id="l01062"></span><span class="lineno"> 1062</span> &&
(page.background?.color.a === 1 ?? true)

</div>

<div class="line">

<span id="l01063"></span><span class="lineno"> 1063</span> &&
(columnView.trailingVisibleItem?.background ?? false)

</div>

<div class="line">

<span id="l01064"></span><span class="lineno"> 1064</span> &&
(columnView.trailingVisibleItem?.background?.color.a === 1 ?? true)

</div>

<div class="line">

<span id="l01065"></span><span class="lineno"> 1065</span> readonly
property real progress: Math.max(-1, Math.min(1, (page.x -
columnView.contentX) / columnView.width))

</div>

<div class="line">

<span id="l01066"></span><span class="lineno"> 1066</span> x: {

</div>

<div class="line">

<span id="l01067"></span><span class="lineno"> 1067</span>
<span class="keywordflow">if</span> (!active) {

</div>

<div class="line">

<span id="l01068"></span><span class="lineno"> 1068</span>
<span class="keywordflow">return</span> 0;

</div>

<div class="line">

<span id="l01069"></span><span class="lineno"> 1069</span> }

</div>

<div class="line">

<span id="l01070"></span><span class="lineno"> 1070</span>

</div>

<div class="line">

<span id="l01071"></span><span class="lineno"> 1071</span>
<span class="keyword">const</span> animDistance =
Platform.Units.gridUnit \* 4;

</div>

<div class="line">

<span id="l01072"></span><span class="lineno"> 1072</span>
<span class="keywordflow">if</span> (!wasDragging && Math.abs(progress)
\> 1e-9) {

</div>

<div class="line">

<span id="l01073"></span><span class="lineno"> 1073</span>
<span class="comment">// Cancel the natural full‑width slide and add a
partial offset</span>

</div>

<div class="line">

<span id="l01074"></span><span class="lineno"> 1074</span> return
(columnView.contentX - page.x) + animDistance \* progress;

</div>

<div class="line">

<span id="l01075"></span><span class="lineno"> 1075</span> }

</div>

<div class="line">

<span id="l01076"></span><span class="lineno"> 1076</span>
<span class="keywordflow">return</span> 0;

</div>

<div class="line">

<span id="l01077"></span><span class="lineno"> 1077</span> }

</div>

<div class="line">

<span id="l01078"></span><span class="lineno"> 1078</span>

</div>

<div class="line">

<span id="l01079"></span><span class="lineno"> 1079</span>
<span class="comment">// Opacity binding: crossfade both pages.</span>

</div>

<div class="line">

<span id="l01080"></span><span class="lineno"> 1080</span>
<span class="comment">// Fade out when being pushed away, fade in when
returning from pop.</span>

</div>

<div class="line">

<span id="l01081"></span><span class="lineno"> 1081</span> component
OpacityBinding: Binding {

</div>

<div class="line">

<span id="l01082"></span><span class="lineno"> 1082</span> target:
transitionTransform.page

</div>

<div class="line">

<span id="l01083"></span><span class="lineno"> 1083</span> property:
<span class="stringliteral">"opacity"</span>

</div>

<div class="line">

<span id="l01084"></span><span class="lineno"> 1084</span> value: {

</div>

<div class="line">

<span id="l01085"></span><span class="lineno"> 1085</span>
<span class="keywordflow">if</span> (transitionTransform.wasDragging
\|\| !transitionTransform.active) {

</div>

<div class="line">

<span id="l01086"></span><span class="lineno"> 1086</span>
<span class="keywordflow">return</span> 1;

</div>

<div class="line">

<span id="l01087"></span><span class="lineno"> 1087</span> }

</div>

<div class="line">

<span id="l01088"></span><span class="lineno"> 1088</span> var
animProgress = transitionTransform.progress;

</div>

<div class="line">

<span id="l01089"></span><span class="lineno"> 1089</span>
<span class="keywordflow">if</span> (animProgress \> 0) {

</div>

<div class="line">

<span id="l01090"></span><span class="lineno"> 1090</span>
<span class="keywordflow">return</span> 1 - Math.min(1, animProgress);

</div>

<div class="line">

<span id="l01091"></span><span class="lineno"> 1091</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (animProgress \< 0) {

</div>

<div class="line">

<span id="l01092"></span><span class="lineno"> 1092</span>
<span class="keywordflow">return</span> 1 + Math.min(1, animProgress);

</div>

<div class="line">

<span id="l01093"></span><span class="lineno"> 1093</span> }

</div>

<div class="line">

<span id="l01094"></span><span class="lineno"> 1094</span>
<span class="keywordflow">return</span> 1;

</div>

<div class="line">

<span id="l01095"></span><span class="lineno"> 1095</span> }

</div>

<div class="line">

<span id="l01096"></span><span class="lineno"> 1096</span> }

</div>

<div class="line">

<span id="l01097"></span><span class="lineno"> 1097</span>
<span class="comment">// NOTE: We use list\<Binding\> here instead of
list\<OpacityBinding\> to work around QTBUG-144092</span>

</div>

<div class="line">

<span id="l01098"></span><span class="lineno"> 1098</span> readonly
<span class="keyword">property</span> list\<Binding\>
\_\_opacityBindings: \[

</div>

<div class="line">

<span id="l01099"></span><span class="lineno"> 1099</span>
OpacityBinding {

</div>

<div class="line">

<span id="l01100"></span><span class="lineno"> 1100</span> target:
transitionTransform.page

</div>

<div class="line">

<span id="l01101"></span><span class="lineno"> 1101</span> },

</div>

<div class="line">

<span id="l01102"></span><span class="lineno"> 1102</span>
OpacityBinding {

</div>

<div class="line">

<span id="l01103"></span><span class="lineno"> 1103</span> target:
transitionTransform.page.KL.ColumnView.globalHeader

</div>

<div class="line">

<span id="l01104"></span><span class="lineno"> 1104</span> },

</div>

<div class="line">

<span id="l01105"></span><span class="lineno"> 1105</span>
OpacityBinding {

</div>

<div class="line">

<span id="l01106"></span><span class="lineno"> 1106</span> target:
transitionTransform.page.KL.ColumnView.globalFooter

</div>

<div class="line">

<span id="l01107"></span><span class="lineno"> 1107</span> }

</div>

<div class="line">

<span id="l01108"></span><span class="lineno"> 1108</span> \]

</div>

<div class="line">

<span id="l01109"></span><span class="lineno"> 1109</span> readonly
<span class="keyword">property</span> Connections
\_\_draggingConnection: Connections {

</div>

<div class="line">

<span id="l01110"></span><span class="lineno"> 1110</span> target:
columnView

</div>

<div class="line">

<span id="l01111"></span><span class="lineno"> 1111</span> function
onMovingChanged() {

</div>

<div class="line">

<span id="l01112"></span><span class="lineno"> 1112</span>
<span class="keywordflow">if</span> (columnView.moving) {

</div>

<div class="line">

<span id="l01113"></span><span class="lineno"> 1113</span>
<span class="keywordflow">if</span> (columnView.dragging) {

</div>

<div class="line">

<span id="l01114"></span><span class="lineno"> 1114</span>
transitionTransform.wasDragging = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l01115"></span><span class="lineno"> 1115</span> }

</div>

<div class="line">

<span id="l01116"></span><span class="lineno"> 1116</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l01117"></span><span class="lineno"> 1117</span>
transitionTransform.wasDragging = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l01118"></span><span class="lineno"> 1118</span> }

</div>

<div class="line">

<span id="l01119"></span><span class="lineno"> 1119</span> }

</div>

<div class="line">

<span id="l01120"></span><span class="lineno"> 1120</span> }

</div>

<div class="line">

<span id="l01121"></span><span class="lineno"> 1121</span> }

</div>

<div class="line">

<span id="l01122"></span><span class="lineno"> 1122</span> }

</div>

<div class="line">

<span id="l01123"></span><span class="lineno"> 1123</span>

</div>

<div class="line">

<span id="l01124"></span><span class="lineno"> 1124</span>
<span class="comment">// Internal hidden api for Page</span>

</div>

<div class="line">

<span id="l01125"></span><span class="lineno"> 1125</span> readonly
<span class="keyword">property</span> Item \_\_pageRow: root

</div>

<div class="line">

<span id="l01126"></span><span class="lineno"> 1126</span> acceptsMouse:
Platform.Settings.isMobile

</div>

<div class="line">

<span id="l01127"></span><span class="lineno"> 1127</span>
columnResizeMode: root.wideMode ? KL.ColumnView.FixedColumns :
KL.ColumnView.SingleColumn

</div>

<div class="line">

<span id="l01128"></span><span class="lineno"> 1128</span> columnWidth:
root.defaultColumnWidth

</div>

<div class="line">

<span id="l01129"></span><span class="lineno"> 1129</span> interactive:
Qt.platform.os !== <span class="stringliteral">'android'</span>

</div>

<div class="line">

<span id="l01130"></span><span class="lineno"> 1130</span>

</div>

<div class="line">

<span id="l01131"></span><span class="lineno"> 1131</span>
onItemInserted: (position, item) =\> {

</div>

<div class="line">

<span id="l01132"></span><span class="lineno"> 1132</span>
item.transform = pageTranslation.createObject(item, {page: item});

</div>

<div class="line">

<span id="l01133"></span><span class="lineno"> 1133</span>
item.KL.ColumnView.globalHeader.transform = item.transform;

</div>

<div class="line">

<span id="l01134"></span><span class="lineno"> 1134</span>
item.KL.ColumnView.globalFooter.transform = item.transform;

</div>

<div class="line">

<span id="l01135"></span><span class="lineno"> 1135</span>
root.pageInserted(position, item);

</div>

<div class="line">

<span id="l01136"></span><span class="lineno"> 1136</span> }

</div>

<div class="line">

<span id="l01137"></span><span class="lineno"> 1137</span>
onItemRemoved: item =\> {

</div>

<div class="line">

<span id="l01138"></span><span class="lineno"> 1138</span>
item.transform = null;

</div>

<div class="line">

<span id="l01139"></span><span class="lineno"> 1139</span>
item.KL.ColumnView.globalHeader.transform = null;

</div>

<div class="line">

<span id="l01140"></span><span class="lineno"> 1140</span>
item.KL.ColumnView.globalFooter.transform = null;

</div>

<div class="line">

<span id="l01141"></span><span class="lineno"> 1141</span>
root.pageRemoved(item);

</div>

<div class="line">

<span id="l01142"></span><span class="lineno"> 1142</span> }

</div>

<div class="line">

<span id="l01143"></span><span class="lineno"> 1143</span>

</div>

<div class="line">

<span id="l01144"></span><span class="lineno"> 1144</span>
onVisibleItemsChanged: {

</div>

<div class="line">

<span id="l01145"></span><span class="lineno"> 1145</span>
<span class="comment">// implementation of \`popHiddenPages\`
option</span>

</div>

<div class="line">

<span id="l01146"></span><span class="lineno"> 1146</span>
<span class="keywordflow">if</span> (root.popHiddenPages) {

</div>

<div class="line">

<span id="l01147"></span><span class="lineno"> 1147</span>
<span class="comment">// manually fetch lastItem here rather than use
root.lastItem property, since that binding may not have updated
yet</span>

</div>

<div class="line">

<span id="l01148"></span><span class="lineno"> 1148</span> let lastItem
= columnView.contentChildren\[columnView.contentChildren.length - 1\];

</div>

<div class="line">

<span id="l01149"></span><span class="lineno"> 1149</span> let
trailingVisibleItem = columnView.trailingVisibleItem;

</div>

<div class="line">

<span id="l01150"></span><span class="lineno"> 1150</span>

</div>

<div class="line">

<span id="l01151"></span><span class="lineno"> 1151</span>
<span class="comment">// pop every page that isn't visible and at the
top of the stack</span>

</div>

<div class="line">

<span id="l01152"></span><span class="lineno"> 1152</span>
<span class="keywordflow">while</span> (lastItem &&
columnView.trailingVisibleItem &&

</div>

<div class="line">

<span id="l01153"></span><span class="lineno"> 1153</span>
columnView.currentIndex !== columnView.contentChildren.length - 1 &&

</div>

<div class="line">

<span id="l01154"></span><span class="lineno"> 1154</span> lastItem !==
columnView.trailingVisibleItem && columnView.containsItem(lastItem)) {

</div>

<div class="line">

<span id="l01155"></span><span class="lineno"> 1155</span> root.pop();

</div>

<div class="line">

<span id="l01156"></span><span class="lineno"> 1156</span> }

</div>

<div class="line">

<span id="l01157"></span><span class="lineno"> 1157</span> }

</div>

<div class="line">

<span id="l01158"></span><span class="lineno"> 1158</span> }

</div>

<div class="line">

<span id="l01159"></span><span class="lineno"> 1159</span> }

</div>

<div class="line">

<span id="l01160"></span><span class="lineno"> 1160</span> }

</div>

<div class="line">

<span id="l01161"></span><span class="lineno"> 1161</span> }

</div>

<div class="line">

<span id="l01162"></span><span class="lineno"> 1162</span>}

</div>

<div id="aclassColumnView_html" class="ttc">

<div class="ttname">

[ColumnView](classColumnView.html)

</div>

<div class="ttdoc">

A container that lays out items horizontally in a row.

</div>

<div class="ttdef">

**Definition** [columnview.h:277](columnview_8h_source.html#l00276)

</div>

</div>

<div id="aclassColumnView_html_aa0b64d5fa59a79539581aad99b7c9c3b"
class="ttc">

<div class="ttname">

[ColumnView::get](classColumnView.html#aa0b64d5fa59a79539581aad99b7c9c3b)

</div>

<div class="ttdeci">

Q_INVOKABLE QQuickItem \* get(int index)

</div>

<div class="ttdoc">

This method gets the item at index, if available.

</div>

<div class="ttdef">

**Definition** [columnview.cpp:1620](columnview_8cpp_source.html#l01620)

</div>

</div>

<div id="aclassPageRow_html" class="ttc">

<div class="ttname">

[PageRow](classPageRow.html)

</div>

<div class="ttdoc">

A row-based navigation model that can be used with a set of interlinked
information pages.

</div>

<div class="ttdef">

**Definition** [PageRow.qml:28](#l00028)

</div>

</div>

<div id="aclassPageRow_html_a182346d769b4b6952dfd1c58fd487902"
class="ttc">

<div class="ttname">

[PageRow::leftSidebar](classPageRow.html#a182346d769b4b6952dfd1c58fd487902)

</div>

<div class="ttdeci">

OverlayDrawer leftSidebar

</div>

<div class="ttdoc">

This property assigns a drawer as an internal left sidebar for this
PageRow.

</div>

<div class="ttdef">

**Definition** [PageRow.qml:181](#l00181)

</div>

</div>

<div id="aclassPageRow_html_a35985528ec1c37d2571f70a851282c1e"
class="ttc">

<div class="ttname">

[PageRow::lastItem](classPageRow.html#a35985528ec1c37d2571f70a851282c1e)

</div>

<div class="ttdeci">

Item lastItem

</div>

<div class="ttdoc">

This property holds the last page in the row.

</div>

<div class="ttdef">

**Definition** [PageRow.qml:42](#l00042)

</div>

</div>

<div id="aclassPageRow_html_a38fed82fa1154f2a84d47518636a2dea"
class="ttc">

<div class="ttname">

[PageRow::defaultColumnWidth](classPageRow.html#a38fed82fa1154f2a84d47518636a2dea)

</div>

<div class="ttdeci">

int defaultColumnWidth

</div>

<div class="ttdoc">

This property holds the default width for a column.

</div>

<div class="ttdef">

**Definition** [PageRow.qml:115](#l00115)

</div>

</div>

<div id="aclassPageRow_html_a48dd3aebedb3e65302631667a3ea4b1b"
class="ttc">

<div class="ttname">

[PageRow::wideMode](classPageRow.html#a48dd3aebedb3e65302631667a3ea4b1b)

</div>

<div class="ttdeci">

bool wideMode

</div>

<div class="ttdoc">

This property tells whether the PageRow is wide enough to show multiple
pages.

</div>

<div class="ttdef">

**Definition** [PageRow.qml:132](#l00132)

</div>

</div>

<div id="aclassPageRow_html_a5f32db6a4469e1d6eaf6f8222aac5515"
class="ttc">

<div class="ttname">

[PageRow::depth](classPageRow.html#a5f32db6a4469e1d6eaf6f8222aac5515)

</div>

<div class="ttdeci">

alias depth

</div>

<div class="ttdoc">

This property holds the number of pages currently pushed onto the view.

</div>

<div class="ttdef">

**Definition** [PageRow.qml:36](#l00036)

</div>

</div>

<div id="aclassPageRow_html_a64d9f53e815daa57019878a9d964b47b"
class="ttc">

<div class="ttname">

[PageRow::push](classPageRow.html#a64d9f53e815daa57019878a9d964b47b)

</div>

<div class="ttdeci">

void push(page, properties)

</div>

<div class="ttdoc">

This method pushes a page on the stack.

</div>

</div>

<div id="aclassPageRow_html_a7b5658808f50f21f4316bd4c6cce5b19"
class="ttc">

<div class="ttname">

[PageRow::initialPage](classPageRow.html#a7b5658808f50f21f4316bd4c6cce5b19)

</div>

<div class="ttdeci">

var initialPage

</div>

<div class="ttdoc">

This property sets the initial page for this PageRow.

</div>

<div class="ttdef">

**Definition** [PageRow.qml:62](#l00062)

</div>

</div>

<div id="aclassPageRow_html_a7fc67ade68f60ce13e84aa6a3ce2103a"
class="ttc">

<div class="ttname">

[PageRow::visibleItems](classPageRow.html#a7fc67ade68f60ce13e84aa6a3ce2103a)

</div>

<div class="ttdeci">

alias visibleItems

</div>

<div class="ttdoc">

This property holds all visible pages in the PageRow, excluding those
which are scrolled away.

</div>

<div class="ttdef">

**Definition** [PageRow.qml:89](#l00089)

</div>

</div>

<div id="aclassPageRow_html_a998cdd3369e4e1e194378cef7e9a239e"
class="ttc">

<div class="ttname">

[PageRow::pop](classPageRow.html#a998cdd3369e4e1e194378cef7e9a239e)

</div>

<div class="ttdeci">

void pop(page)

</div>

<div class="ttdoc">

Pops a page off the stack. page If page is specified then the stack is
unwound to that page,...

</div>

</div>

<div id="aclassPageRow_html_aa085ad4663eef2090b530a1e33ebdf28"
class="ttc">

<div class="ttname">

[PageRow::popHiddenPages](classPageRow.html#aa085ad4663eef2090b530a1e33ebdf28)

</div>

<div class="ttdeci">

bool popHiddenPages

</div>

<div class="ttdoc">

This property holds whether to automatically pop pages at the top of the
stack if they are not visibl...

</div>

<div class="ttdef">

**Definition** [PageRow.qml:200](#l00200)

</div>

</div>

<div id="aclassPageRow_html_aa433378a8df26ee98fa7c78199d2119c"
class="ttc">

<div class="ttname">

[PageRow::leadingVisibleItem](classPageRow.html#aa433378a8df26ee98fa7c78199d2119c)

</div>

<div class="ttdeci">

alias leadingVisibleItem

</div>

<div class="ttdoc">

This property holds the first page in the PageRow that is at least
partially visible.

</div>

<div class="ttdef">

**Definition** [PageRow.qml:98](#l00098)

</div>

</div>

<div id="aclassPageRow_html_aa5b67e3a77fbd5d9a541bf9ef358fac4"
class="ttc">

<div class="ttname">

[PageRow::separatorVisible](classPageRow.html#aa5b67e3a77fbd5d9a541bf9ef358fac4)

</div>

<div class="ttdeci">

alias separatorVisible

</div>

<div class="ttdoc">

This property sets whether the separators between pages should be
displayed.

</div>

<div class="ttdef">

**Definition** [PageRow.qml:142](#l00142)

</div>

</div>

<div id="aclassPageRow_html_aa8cd7a19666d649aa19c6fc2e227deec"
class="ttc">

<div class="ttname">

[PageRow::currentItem](classPageRow.html#aa8cd7a19666d649aa19c6fc2e227deec)

</div>

<div class="ttdeci">

alias currentItem

</div>

<div class="ttdoc">

This property holds the currently visible/active page.

</div>

<div class="ttdef">

**Definition** [PageRow.qml:51](#l00051)

</div>

</div>

<div id="aclassPageRow_html_aaefb4e7932f544f1bca7856be10c398a"
class="ttc">

<div class="ttname">

[PageRow::globalToolBar](classPageRow.html#aaefb4e7932f544f1bca7856be10c398a)

</div>

<div class="ttdeci">

alias globalToolBar

</div>

<div class="ttdoc">

This property sets the appearance of an optional global toolbar for the
whole PageRow.

</div>

<div class="ttdef">

**Definition** [PageRow.qml:171](#l00171)

</div>

</div>

<div id="aclassPageRow_html_aaf9d8c4cfa0d61c2c7e667b917807657"
class="ttc">

<div class="ttname">

[PageRow::currentIndex](classPageRow.html#aaf9d8c4cfa0d61c2c7e667b917807657)

</div>

<div class="ttdeci">

alias currentIndex

</div>

<div class="ttdoc">

This property holds the index of the currently active page.

</div>

<div class="ttdef">

**Definition** [PageRow.qml:57](#l00057)

</div>

</div>

<div id="aclassPageRow_html_abb5585f68cca10a404def8f5aa794002"
class="ttc">

<div class="ttname">

[PageRow::interactive](classPageRow.html#abb5585f68cca10a404def8f5aa794002)

</div>

<div class="ttdeci">

alias interactive

</div>

<div class="ttdoc">

This property sets whether it is possible to go back/forward by swiping
with a gesture on the content...

</div>

<div class="ttdef">

**Definition** [PageRow.qml:126](#l00126)

</div>

</div>

<div id="aclassPageRow_html_ac05174afc57ba30ebe981a7a300a9769"
class="ttc">

<div class="ttname">

[PageRow::layers](classPageRow.html#ac05174afc57ba30ebe981a7a300a9769)

</div>

<div class="ttdeci">

alias layers

</div>

<div class="ttdoc">

This property holds the modal layers.

</div>

<div class="ttdef">

**Definition** [PageRow.qml:191](#l00191)

</div>

</div>

<div id="aclassPageRow_html_ac3609d8a43c659262302e71c8602688c"
class="ttc">

<div class="ttname">

[PageRow::columnView](classPageRow.html#ac3609d8a43c659262302e71c8602688c)

</div>

<div class="ttdeci">

alias columnView

</div>

<div class="ttdoc">

This property holds the ColumnView that this PageRow owns.

</div>

<div class="ttdef">

**Definition** [PageRow.qml:74](#l00074)

</div>

</div>

<div id="aclassPageRow_html_add00c8509722e424015d4035c69b5d01"
class="ttc">

<div class="ttname">

[PageRow::pushDialogLayer](classPageRow.html#add00c8509722e424015d4035c69b5d01)

</div>

<div class="ttdeci">

void pushDialogLayer(page, properties={}, windowProperties={})

</div>

<div class="ttdoc">

Pushes a page as a new dialog on desktop and as a layer on mobile.

</div>

</div>

<div id="aclassPageRow_html_aeb5ae06122fcd0beb61eca896b2d2352"
class="ttc">

<div class="ttname">

[PageRow::trailingVisibleItem](classPageRow.html#aeb5ae06122fcd0beb61eca896b2d2352)

</div>

<div class="ttdeci">

alias trailingVisibleItem

</div>

<div class="ttdoc">

This property holds the last page in the PageRow that is at least
partially visible.

</div>

<div class="ttdef">

**Definition** [PageRow.qml:107](#l00107)

</div>

</div>

<div id="aclassPageRow_html_aff5dbc412bad9baf14a1fd595334a4fd"
class="ttc">

<div class="ttname">

[PageRow::items](classPageRow.html#aff5dbc412bad9baf14a1fd595334a4fd)

</div>

<div class="ttdeci">

alias items

</div>

<div class="ttdoc">

This property holds the present pages in the PageRow.

</div>

<div class="ttdef">

**Definition** [PageRow.qml:81](#l00081)

</div>

</div>

<div id="aclassPage_html" class="ttc">

<div class="ttname">

[Page](classPage.html)

</div>

<div class="ttdoc">

A container for all the app pages.

</div>

<div class="ttdef">

**Definition** [Page.qml:25](Page_8qml_source.html#l00025)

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
