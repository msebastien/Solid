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

Page.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2015 Marco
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
QtQuick.Layouts

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
QtQuick.Templates as T

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
QtQuick.Controls as QQC2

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
org.kde.kirigami.controls as KC

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>import "private"
as P

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \qmltype Page</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \brief A container for all the app
pages.</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> Everything pushed to the
ApplicationWindow's pageStack should be a Page.</span>

</div>

<div id="foldopen00025" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00025"></span><span class="lineno">
<a href="classPage.html" class="line">25</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> \sa ScrollablePage</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> For content that should be scrollable,
such as ListViews, use ScrollablePage instead.</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>QQC2.Page {

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> id: root

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment">//BEGIN properties</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> padding:
Platform.Units.gridUnit

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> topPadding:
padding + SafeArea.margins.top

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> bottomPadding:
padding + (footer && footer.visible ? 0 : SafeArea.margins.bottom)

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> leftPadding:
padding + SafeArea.margins.left

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> rightPadding:
padding + SafeArea.margins.right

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
40</span><span class="comment"> \brief If the central element of the
page is a Flickable</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> (ListView and Gridview as well) you can
set it there.</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> Normally, you wouldn't need to do that,
but just use the</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
<a href="classPage.html#a08e842af757be7075c0919fa8617075c"
class="line">44</a></span><span class="comment"> ScrollablePage element
instead.</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> Use this if your flickable has some non
standard properties, such as not covering the whole Page.</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> \sa ScrollablePage</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
<span class="keyword">property</span> Flickable
<a href="classPage.html#a08e842af757be7075c0919fa8617075c"
class="code hl_property">flickable</a>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> \qmlproperty list\<Action\>
actions</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \brief This property holds the actions
for the page.</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> These actions will be displayed in the
toolbar on the desktop and inside</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> the ContextDrawer on mobile.</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> \code</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> Kirigami.Page {</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
<a href="classPage.html#ac580fa560f9b41c0d4b449ed8bc3373b"
class="line">63</a></span><span class="comment"> actions: \[</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> Kirigami.Action {...},</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> Kirigami.Action {...}</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> \endcode</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>
<span class="keyword">property</span> list\<T.Action\>
<a href="classPage.html#ac580fa560f9b41c0d4b449ed8bc3373b"
class="code hl_property">actions</a>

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
73</span><span class="comment"> \brief This property tells us if it is
the currently active page.</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> Specifies if it's the currently selected
page in the window's pages row, or if layers</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
<a href="classPage.html#a86dfffa7f266c089d245ebcfdf996344"
class="line">76</a></span><span class="comment"> are used whether this
is the topmost item on the layers stack. If the page is</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> not attached to either a column view or
a stack view, expect this to be true.</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"> \since 2.1</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>
<span class="comment">//TODO KF6: remove this or at least all the
assumptions about the internal tree structure of items</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>
<span class="comment">// Kirigami.ColumnView.view.parent.parent is the
StackView in which the ColumnView is, the condition means "is the
ColumnView the current layer of the pagerow"</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span> readonly
<span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classPage.html#a86dfffa7f266c089d245ebcfdf996344"
class="code hl_property">isCurrentPage</a>: KL.ColumnView.view

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span> ?
(KL.ColumnView.index === KL.ColumnView.view.currentIndex &&
KL.ColumnView.view.parent.parent.currentItem ===
KL.ColumnView.view.parent)

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span> : (parent &&
parent instanceof QQC2.StackView

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> ? (parent as
QQC2.StackView).currentItem === root

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
<a href="classPage.html#ac03f16949a710dd3fe11671a553b92cf"
class="line">87</a></span> : true)

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> \qmlproperty Item overlay</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> An item which stays on top of every
other item in the page,</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> if you want to make sure some elements
are completely in a</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> layer on top of the whole content,
parent items to this one.</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"> It's a "local" version of
ApplicationWindow's overlay</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
<a href="classPage.html#adb4426b34fded588a3d36973bf930d67"
class="line">97</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span> readonly
property alias
<a href="classPage.html#ac03f16949a710dd3fe11671a553b92cf"
class="code hl_property">overlay</a>: overlayItem

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> \qmlproperty string
Page::icon.name</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> \qmlproperty string
Page::icon.source</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"> \qmlproperty int
Page::icon.width</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"> \qmlproperty int
Page::icon.height</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
<a href="classPage.html#a1dcf639d04d38d8b76c8d4c3e7acd269"
class="line">105</a></span><span class="comment"> \qmlproperty color
Page::icon.color</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"> \brief This holds the icon that
represents this page.</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span> property
Primitives.<a href="classIconPropertiesGroup.html"
class="code hl_class">IconPropertiesGroup</a>
<a href="classPage.html#adb4426b34fded588a3d36973bf930d67"
class="code hl_property">icon</a>:
Primitives.<a href="classIconPropertiesGroup.html"
class="code hl_class">IconPropertiesGroup</a> {}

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
112</span><span class="comment"> \brief Progress of a task this page is
doing.</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
<a href="classPage.html#a68d8d377e87a6d762f3822794417091d"
class="line">113</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"> Set to undefined to indicate that there
are no ongoing tasks.</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"> default: \c undefined</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span> property var
<a href="classPage.html#a1dcf639d04d38d8b76c8d4c3e7acd269"
class="code hl_property">progress</a>: undefined

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment"> \brief The delegate which will be used
to draw the page title.</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
<a href="classPage.html#a4df4872ee8da2103e2f36256dd019a7b"
class="line">122</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="comment"> It can be customized to put any kind of
Item in there.</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="comment"> \since 2.7</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span> property
Component <a href="classPage.html#a68d8d377e87a6d762f3822794417091d"
class="code hl_property">titleDelegate</a>: Component {

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span> id:
defaultTitleDelegate

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>
P.<a href="classDefaultPageTitleDelegate.html"
class="code hl_class">DefaultPageTitleDelegate</a> {

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span> text:
root.title

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span> }

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span> }

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
134</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
135</span><span class="comment"> The item used as global toolbar for the
page</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
<a href="classPage.html#a3b221a83b0e74df32d5c902b93325bad"
class="line">136</a></span><span class="comment"> present only if we are
in a PageRow as a page or as a layer,</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment"> and the style is either Titles or
ToolBar.</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
139</span><span class="comment"> \since 2.5</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
140</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span> readonly
property Item <a href="classPage.html#a4df4872ee8da2103e2f36256dd019a7b"
class="code hl_property">globalToolBarItem</a>: globalToolBar.item as
Item

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
142</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
143</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
144</span><span class="comment"> The style for the automatically
generated global toolbar.</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="comment"> By default the Page toolbar is the one
set globally in the PageRow in its globalToolBar.style property.</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
148</span><span class="comment"> A single page can override the
application toolbar style for itself.</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
<a href="classPage.html#a6fb67b19d83b04db7414b2cc1d2ed985"
class="line">149</a></span><span class="comment"> It is discouraged to
use this, except very specific exceptions, like a chat</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
150</span><span class="comment"> application which can't have controls
on the bottom except the text field.</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno">
151</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno">
152</span><span class="comment"> If the Page is not in a PageRow, by
default the toolbar will be invisible,</span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno">
153</span><span class="comment"> so has to be explicitly set to
Kirigami.ApplicationHeaderStyle.ToolBar if</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno">
154</span><span class="comment"> desired to be used in that case.</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno">
155</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span> property int
<a href="classPage.html#a3b221a83b0e74df32d5c902b93325bad"
class="code hl_property">globalToolBarStyle</a>: {

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>
<span class="keywordflow">if</span> (globalToolBar.row &&
!globalToolBar.stack) {

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span> return
globalToolBar.row.globalToolBar.actualStyle;

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span> }
<span class="keywordflow">else</span> if (globalToolBar.stack) {

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span> return
Platform.Settings.isMobile ? KC.ApplicationHeaderStyle.Titles :
KC.ApplicationHeaderStyle.ToolBar;

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span> return
KC.ApplicationHeaderStyle.None;

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span> }

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span> }

</div>

<div class="line">

<span id="l00165"></span><span class="lineno">
165</span><span class="comment">//END properties</span>

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>

</div>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno">
167</span><span class="comment">//BEGIN signal and signal
handlers</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno">
168</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno">
169</span><span class="comment"> \brief Emitted when the application
requests a Back action.</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno">
170</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno">
171</span><span class="comment"> For instance a global "back" shortcut
or the Android</span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno">
172</span><span class="comment"> Back button has been pressed.</span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno">
173</span><span class="comment"> The page can manage the back event by
itself,</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno">
174</span><span class="comment"> and if it set event.accepted = true, it
will stop the main</span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno">
175</span><span class="comment"> application to manage the back
event.</span>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno">
176</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span> signal
backRequested(var event);

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span>

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span> background:
Rectangle {

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span> color:
Platform.Theme.backgroundColor

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span> }

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>
<span class="comment">// FIXME: on material the shadow would bleed
over</span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span> clip:
root.header !== null;

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span>
Component.onCompleted: {

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span>
headerChanged();

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span>
parentChanged(root.parent);

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span>
globalToolBar.syncSource();

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span>
bottomToolBar.pageComplete = <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span> }

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span>
onParentChanged: {

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>
<span class="keywordflow">if</span> (!parent) {

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span> }

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span>
globalToolBar.stack = null;

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span>
globalToolBar.row = null;

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span>

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>
<span class="keywordflow">if</span> (root.KL.ColumnView.view) {

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span>
globalToolBar.row = root.KL.ColumnView.view.\_\_pageRow ?? null;

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span> }

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span>
<span class="keywordflow">if</span> (root.T.StackView.view) {

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span>
globalToolBar.stack = root.T.StackView.view;

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span>
globalToolBar.row = root.T.StackView.view.parent instanceof KC.PageRow ?
root.T.StackView.view.parent : null;

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span> }

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span>
<span class="keywordflow">if</span> (globalToolBar.row) {

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span>
root.globalToolBarStyleChanged.connect(globalToolBar.syncSource);

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span>
globalToolBar.syncSource();

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span> }

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span> }

</div>

<div class="line">

<span id="l00212"></span><span class="lineno">
212</span><span class="comment">//END signals and signal handlers</span>

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span>

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span>
<span class="comment">// in data in order for them to not be considered
for contentItem, contentChildren, contentData</span>

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span> data: \[

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span> Item {

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span> id:
overlayItem

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span> parent: root

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span> z: 9997

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span> anchors {

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span> fill: parent

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span> topMargin:
globalToolBar.row ? 0 : globalToolBar.height

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span> }

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span> }

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span> \]

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>
<span class="comment">// global top toolbar if we are in a PageRow (in
the row or as a layer)</span>

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span>
KL.ColumnView.globalHeader: Loader {

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span> id:
globalToolBar

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span> z: 9999

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span>
Primitives.AlignedSize.height: item ? (item as Item).implicitHeight : 0

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span>

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span> width:
root.width

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span>

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span> property
<a href="classPageRow.html" class="code hl_class">PageRow</a> row

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span> property
T.StackView stack

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span>

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span>
<span class="comment">// don't load async so that on slower devices we
don't have the page content height changing while loading in</span>

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span>
<span class="comment">// otherwise, it looks unpolished and jumpy</span>

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span> asynchronous:
false

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span>

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span> visible:
active

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span> active:
root.parent && root.visible && (root.titleDelegate !==
defaultTitleDelegate \|\| root.globalToolBarStyle ===
KC.ApplicationHeaderStyle.ToolBar \|\| root.globalToolBarStyle ===
KC.ApplicationHeaderStyle.Titles)

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span>
onActiveChanged: {

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span>
<span class="keywordflow">if</span> (active) {

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span> syncSource();

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span> }

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span> }

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span>

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span> function
syncSource() {

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span>
<span class="keywordflow">if</span> (!row) {

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span> }

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span>
<span class="keywordflow">if</span> (root.globalToolBarStyle !==
KC.ApplicationHeaderStyle.ToolBar &&

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span>
root.globalToolBarStyle !== KC.ApplicationHeaderStyle.Titles &&

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span>
root.titleDelegate !== defaultTitleDelegate) {

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span>
sourceComponent = root.titleDelegate;

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (active) {

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span>
<span class="keyword">const</span> url =
Qt.resolvedUrl(<span class="stringliteral">"private/globaltoolbar/ToolBarPageHeader.qml"</span>)

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span>
<span class="keywordflow">if</span> (source != url) {

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span> setSource(url,
{

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span> pageRow:
Qt.binding(() =\> row),

</div>

<div class="line">

<span id="l00262"></span><span class="lineno"> 262</span> page: root

</div>

<div class="line">

<span id="l00263"></span><span class="lineno"> 263</span> });

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span> }

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span> }

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span> }

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span> }

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span>
<span class="comment">// bottom action buttons</span>

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span>
KL.ColumnView.globalFooter: Loader {

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span> id:
bottomToolBar

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span>

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span>
<span class="keyword">property</span> QQC2.Page page: root

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span> pageComplete:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span>

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span> visible:
active

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span> height:
visible ? (bottomToolBar.item as Item).implicitHeight : 0

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span>

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span> active: {

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span>
<span class="comment">// Important! Do not do anything until the page
has been</span>

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span>
<span class="comment">// completed, so we are sure what the
globalToolBarStyle is,</span>

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span>
<span class="comment">// otherwise we risk creating the content and then
discarding it.</span>

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span>
<span class="keywordflow">if</span> (!pageComplete) {

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span> }

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span>

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span>
<span class="keywordflow">if</span> ((globalToolBar.row &&
globalToolBar.row.globalToolBar.actualStyle ===
KC.ApplicationHeaderStyle.ToolBar)

</div>

<div class="line">

<span id="l00287"></span><span class="lineno"> 287</span> \|\|
root.globalToolBarStyle === KC.ApplicationHeaderStyle.ToolBar

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span> \|\|
root.globalToolBarStyle === KC.ApplicationHeaderStyle.None) {

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> 289</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span> }

</div>

<div class="line">

<span id="l00291"></span><span class="lineno"> 291</span>

</div>

<div class="line">

<span id="l00292"></span><span class="lineno"> 292</span>
<span class="keywordflow">if</span> (root.actions.length === 0) {

</div>

<div class="line">

<span id="l00293"></span><span class="lineno"> 293</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00294"></span><span class="lineno"> 294</span> }

</div>

<div class="line">

<span id="l00295"></span><span class="lineno"> 295</span>

</div>

<div class="line">

<span id="l00296"></span><span class="lineno"> 296</span>
<span class="comment">// Legacy</span>

</div>

<div class="line">

<span id="l00297"></span><span class="lineno"> 297</span>
<span class="keywordflow">if</span> (typeof applicationWindow !==
<span class="stringliteral">"function"</span>) {

</div>

<div class="line">

<span id="l00298"></span><span class="lineno"> 298</span>
<span class="keywordflow">return</span>
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00299"></span><span class="lineno"> 299</span> }

</div>

<div class="line">

<span id="l00300"></span><span class="lineno"> 300</span>

</div>

<div class="line">

<span id="l00301"></span><span class="lineno"> 301</span>
<span class="keyword">const</span> drawer = applicationWindow() ?
applicationWindow()\[<span class="stringliteral">'contextDrawer'</span>\]
: undefined;

</div>

<div class="line">

<span id="l00302"></span><span class="lineno"> 302</span>
<span class="keywordflow">if</span> (Boolean(drawer) && drawer.enabled
&& drawer.handleVisible) {

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> 303</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00304"></span><span class="lineno"> 304</span> }

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span>

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span>
<span class="keywordflow">return</span>
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00307"></span><span class="lineno"> 307</span> }

</div>

<div class="line">

<span id="l00308"></span><span class="lineno"> 308</span>

</div>

<div class="line">

<span id="l00309"></span><span class="lineno"> 309</span> source:
Qt.resolvedUrl(<span class="stringliteral">"./private/globaltoolbar/ToolBarPageFooter.qml"</span>)

</div>

<div class="line">

<span id="l00310"></span><span class="lineno"> 310</span> }

</div>

<div class="line">

<span id="l00311"></span><span class="lineno"> 311</span>

</div>

<div class="line">

<span id="l00312"></span><span class="lineno"> 312</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00313"></span><span class="lineno"> 313</span>}

</div>

<div id="aclassDefaultPageTitleDelegate_html" class="ttc">

<div class="ttname">

[DefaultPageTitleDelegate](classDefaultPageTitleDelegate.html)

</div>

<div class="ttdef">

**Definition**
[DefaultPageTitleDelegate.qml:16](DefaultPageTitleDelegate_8qml_source.html#l00016)

</div>

</div>

<div id="aclassIconPropertiesGroup_html" class="ttc">

<div class="ttname">

[IconPropertiesGroup](classIconPropertiesGroup.html)

</div>

<div class="ttdoc">

An object to be used as a grouped property compatible with
QtQuickControls "icon" grouped property.

</div>

<div class="ttdef">

**Definition**
[IconPropertiesGroup.qml:21](IconPropertiesGroup_8qml_source.html#l00021)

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

**Definition** [PageRow.qml:28](PageRow_8qml_source.html#l00028)

</div>

</div>

<div id="aclassPage_html_a08e842af757be7075c0919fa8617075c" class="ttc">

<div class="ttname">

[Page::flickable](classPage.html#a08e842af757be7075c0919fa8617075c)

</div>

<div class="ttdeci">

Flickable flickable

</div>

<div class="ttdoc">

If the central element of the page is a Flickable (ListView and Gridview
as well) you can set it ther...

</div>

<div class="ttdef">

**Definition** [Page.qml:44](#l00044)

</div>

</div>

<div id="aclassPage_html_a1dcf639d04d38d8b76c8d4c3e7acd269" class="ttc">

<div class="ttname">

[Page::progress](classPage.html#a1dcf639d04d38d8b76c8d4c3e7acd269)

</div>

<div class="ttdeci">

var progress

</div>

<div class="ttdoc">

Progress of a task this page is doing.

</div>

<div class="ttdef">

**Definition** [Page.qml:105](#l00105)

</div>

</div>

<div id="aclassPage_html_a3b221a83b0e74df32d5c902b93325bad" class="ttc">

<div class="ttname">

[Page::globalToolBarStyle](classPage.html#a3b221a83b0e74df32d5c902b93325bad)

</div>

<div class="ttdeci">

int globalToolBarStyle

</div>

<div class="ttdef">

**Definition** [Page.qml:136](#l00136)

</div>

</div>

<div id="aclassPage_html_a4df4872ee8da2103e2f36256dd019a7b" class="ttc">

<div class="ttname">

[Page::globalToolBarItem](classPage.html#a4df4872ee8da2103e2f36256dd019a7b)

</div>

<div class="ttdeci">

Item globalToolBarItem

</div>

<div class="ttdef">

**Definition** [Page.qml:122](#l00122)

</div>

</div>

<div id="aclassPage_html_a68d8d377e87a6d762f3822794417091d" class="ttc">

<div class="ttname">

[Page::titleDelegate](classPage.html#a68d8d377e87a6d762f3822794417091d)

</div>

<div class="ttdeci">

Component titleDelegate

</div>

<div class="ttdoc">

The delegate which will be used to draw the page title.

</div>

<div class="ttdef">

**Definition** [Page.qml:113](#l00113)

</div>

</div>

<div id="aclassPage_html_a86dfffa7f266c089d245ebcfdf996344" class="ttc">

<div class="ttname">

[Page::isCurrentPage](classPage.html#a86dfffa7f266c089d245ebcfdf996344)

</div>

<div class="ttdeci">

bool isCurrentPage

</div>

<div class="ttdoc">

This property tells us if it is the currently active page.

</div>

<div class="ttdef">

**Definition** [Page.qml:76](#l00076)

</div>

</div>

<div id="aclassPage_html_ac03f16949a710dd3fe11671a553b92cf" class="ttc">

<div class="ttname">

[Page::overlay](classPage.html#ac03f16949a710dd3fe11671a553b92cf)

</div>

<div class="ttdeci">

alias overlay

</div>

<div class="ttdef">

**Definition** [Page.qml:87](#l00087)

</div>

</div>

<div id="aclassPage_html_ac580fa560f9b41c0d4b449ed8bc3373b" class="ttc">

<div class="ttname">

[Page::actions](classPage.html#ac580fa560f9b41c0d4b449ed8bc3373b)

</div>

<div class="ttdeci">

listTAction actions

</div>

<div class="ttdoc">

This property holds the actions for the page.

</div>

<div class="ttdef">

**Definition** [Page.qml:63](#l00063)

</div>

</div>

<div id="aclassPage_html_adb4426b34fded588a3d36973bf930d67" class="ttc">

<div class="ttname">

[Page::icon](classPage.html#adb4426b34fded588a3d36973bf930d67)

</div>

<div class="ttdeci">

PrimitivesIconPropertiesGroup icon

</div>

<div class="ttdoc">

This holds the icon that represents this page.

</div>

<div class="ttdef">

**Definition** [Page.qml:97](#l00097)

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
