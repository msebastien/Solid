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

ScrollablePage.qml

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

<span id="l00009"></span><span class="lineno"> 9</span>import QtQml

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
org.kde.kirigami.templates as KT

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>import "private"

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment">// TODO KF6: undo many workarounds to
make existing code work?</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \qmltype ScrollablePage</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \inherits Page</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \brief ScrollablePage is a Page that
holds scrollable content, such as a ListView.</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> Scrolling and scrolling indicators will
be automatically managed.</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> Example usage:</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> \code</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> ScrollablePage {</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> id: root</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> // The page will automatically be
scrollable</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> Rectangle {</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> width: root.width</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> height: 99999</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> \endcode</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> \warning Do not put a ScrollView inside
of a ScrollablePage; children of a ScrollablePage are already inside a
ScrollView.</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> Another behavior added by this class is
a "scroll down to refresh" behavior</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> It also can give the contents of the
flickable to have more top margins in order</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> to make possible to scroll down the list
to reach it with the thumb while using the</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> phone with a single hand.</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> Implementations should handle the
refresh themselves as follows.</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> Example usage:</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> \code</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> Kirigami.ScrollablePage {</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> id: view</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> supportsRefreshing: true</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> onRefreshingChanged: {</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> if (refreshing) {</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> myModel.refresh();</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> ListView {</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> // NOTE: MyModel doesn't come from the
components,</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> // it's purely an example on how it can
be used together</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> // some application logic that can
update the list model</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> // and signals when it's done.</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> model: MyModel {</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> onRefreshDone: view.refreshing =
false;</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> }</span>

</div>

<div id="foldopen00067" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00067"></span><span class="lineno">
<a href="classScrollablePage.html" class="line">67</a></span><span class="comment">
delegate: ItemDelegate {}</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> \[...\]</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> \endcode</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>KC.Page {

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span> id: root

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment">//BEGIN
properties</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"> \brief This property tells whether the
list is asking for a refresh.</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> This property will automatically be set
to true when the user pulls the list down enough,</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
<a href="classScrollablePage.html#a82e202e62441dd1d5b9ed169cb16de08"
class="line">81</a></span><span class="comment"> which in return, shows
a loading spinner. When this is set to true, it signals</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> the application logic to start its
refresh procedure.</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> default: \c false</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"> \note The application itself will have
to set back this property to false when done.</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
<a href="classScrollablePage.html#af265f67b083f126e44d96a51283b1dcc"
class="line">87</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classScrollablePage.html#a82e202e62441dd1d5b9ed169cb16de08"
class="code hl_property">refreshing</a>:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> \brief This property sets whether
scrollable page supports "pull down to refresh" behaviour.</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> default: \c false</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
<a href="classScrollablePage.html#aa11d487f9fa9d517107239335d831479"
class="line">95</a></span> <span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classScrollablePage.html#af265f67b083f126e44d96a51283b1dcc"
class="code hl_property">supportsRefreshing</a>:
<span class="keyword">false</span>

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
98</span><span class="comment"> \brief This property holds the main
Flickable item of this page.</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> here for compatibility; will be removed
in KF6.</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> \deprecated</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
<span class="keyword">property</span> Flickable
<a href="classScrollablePage.html#aa11d487f9fa9d517107239335d831479"
class="code hl_property">flickable</a>: Flickable {}
<span class="comment">// FIXME KF6: this empty flickable exists for
compatibility reasons. some apps assume flickable exists right from the
beginning but ScrollView internally assumes it does not</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
onFlickableChanged: scrollView.contentItem = flickable;

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> \brief This property sets the vertical
scrollbar policy.</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
<a href="classScrollablePage.html#a375f7d3b1675e3a2976c8f8a6b6079ef"
class="line">110</a></span><span class="comment"> \sa
Qt.ScrollBarPolicy</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> Possible values:</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"> \value QQC2.ScrollBar.AsNeeded The
scroll bar is only shown when the content is too large to fit.</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
<a href="classScrollablePage.html#a65d18be06394c53f2c3deb8fed7c6557"
class="line">114</a></span><span class="comment"> \value
QQC2.ScrollBar.AlwaysOff The scroll bar is never shown.</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"> \value QQC2.ScrollBar.AlwaysOn The
scroll bar is always shown.</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>
<span class="keyword">property</span>
<span class="keywordtype">int</span>
<a href="classScrollablePage.html#a375f7d3b1675e3a2976c8f8a6b6079ef"
class="code hl_property">verticalScrollBarPolicy</a>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"> \brief Set if the vertical scrollbar
should be interactable.</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classScrollablePage.html#a65d18be06394c53f2c3deb8fed7c6557"
class="code hl_property">verticalScrollBarInteractive</a>:
Platform.Settings.style !==
<span class="stringliteral">'Material'</span>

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
125</span><span class="comment"> \brief This property sets the
horizontal scrollbar policy.</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
<a href="classScrollablePage.html#a263470a750b4625f8e29f2018878335e"
class="line">127</a></span><span class="comment"> \sa
Qt::ScrollBarPolicy</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="comment"> Possible values:</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"> \value QQC2.ScrollBar.AsNeeded The
scroll bar is only shown when the content is too large to fit.</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
<a href="classScrollablePage.html#afa5fde71151330bbb6ebde11fa00cbd2"
class="line">131</a></span><span class="comment"> \value
QQC2.ScrollBar.AlwaysOff The scroll bar is never shown.</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="comment"> \value QQC2.ScrollBar.AlwaysOn The
scroll bar is always shown.</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
<a href="classScrollablePage.html#ad7f955144bddc579446d78b7e1eb64c0"
class="line">134</a></span><span class="comment"> The default value is
ScrollBar.AlwaysOff</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
135</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>
<span class="keyword">property</span>
<span class="keywordtype">int</span>
<a href="classScrollablePage.html#a263470a750b4625f8e29f2018878335e"
class="code hl_property">horizontalScrollBarPolicy</a>:
QQC2.ScrollBar.AlwaysOff

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
139</span><span class="comment"> \brief Set if the horizontal scrollbar
should be interactable.</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
140</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
<a href="classScrollablePage.html#afa507ea357282b463b8091b20be35470"
class="line">141</a></span> <span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classScrollablePage.html#afa5fde71151330bbb6ebde11fa00cbd2"
class="code hl_property">horizontalScrollBarInteractive</a>:
Platform.Settings.style !==
<span class="stringliteral">'Material'</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>
<span class="keywordflow">default</span>
<span class="keyword">property</span> alias
<a href="classScrollablePage.html#ad7f955144bddc579446d78b7e1eb64c0"
class="code hl_property">scrollablePageData</a>: itemsParent.data

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>
<span class="keyword">property</span> alias scrollablePageChildren:
itemsParent.children

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="comment"> \deprecated</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
148</span><span class="comment"> here for compatibility; will be removed
in KF6.</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
149</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>
<span class="keyword">property</span> QtObject
<a href="classScrollablePage.html#afa507ea357282b463b8091b20be35470"
class="code hl_property">mainItem</a>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>
onMainItemChanged: {

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>
print(<span class="stringliteral">"Warning: the mainItem property is
deprecated"</span>);

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>
<a href="classScrollablePage.html#ad7f955144bddc579446d78b7e1eb64c0"
class="code hl_property">scrollablePageData</a>.push(<a href="classScrollablePage.html#afa507ea357282b463b8091b20be35470"
class="code hl_property">mainItem</a>);

</div>

<div class="line">

<span id="l00154"></span><span class="lineno">
<a href="classScrollablePage.html#a4823feb4621d33dae6408c7bca8a3968"
class="line">154</a></span> }

</div>

<div class="line">

<span id="l00155"></span><span class="lineno">
155</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno">
156</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00157"></span><span class="lineno">
157</span><span class="comment"> \brief This property sets whether it is
possible to navigate the items in a view that support it.</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno">
158</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno">
159</span><span class="comment"> If true, and if flickable is an item
view (e.g. ListView, GridView), it will be possible</span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno">
160</span><span class="comment"> to navigate the view current items with
keyboard up/down arrow buttons.</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno">
161</span><span class="comment"> Also, any key event will be forwarded
to the current list item.</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno">
162</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno">
163</span><span class="comment"> default: \c true</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno">
164</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span> keyboardNavigationEnabled:
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00166"></span><span class="lineno">
166</span><span class="comment">//END properties</span>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno">
168</span><span class="comment">//BEGIN
FUNCTIONS</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno">
169</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno">
170</span><span class="comment"> This method checks whether a particular
child item is in view, and scrolls</span>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno">
171</span><span class="comment"> the page to center the item if it is
not.</span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno">
172</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno">
173</span><span class="comment"> If the page is a View, the view should
handle this by itself, but if the page is a</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno">
174</span><span class="comment"> manually handled layout, this needs to
be done manually. Otherwise, if the user</span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno">
175</span><span class="comment"> passes focus to an item with e.g.
keyboard navigation, this may be outside the</span>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno">
176</span><span class="comment"> visible area.</span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno">
177</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno">
178</span><span class="comment"> When called, this method will place the
visible area such that the item at the</span>

</div>

<div class="line">

<span id="l00179"></span><span class="lineno">
179</span><span class="comment"> center if any part of it is currently
outside. If the item is larger than the viewable</span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno">
180</span><span class="comment"> area in either direction, the area will
be scrolled such that the top left corner</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno">
181</span><span class="comment"> is visible.</span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno">
182</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno">
183</span><span class="comment"> \qml</span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno">
184</span><span class="comment"> Kirigami.ScrollablePage {</span>

</div>

<div class="line">

<span id="l00185"></span><span class="lineno">
185</span><span class="comment"> id: page</span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno">
186</span><span class="comment"> ColumnLayout {</span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno">
187</span><span class="comment"> Repeater {</span>

</div>

<div class="line">

<span id="l00188"></span><span class="lineno">
188</span><span class="comment"> model: 100</span>

</div>

<div class="line">

<span id="l00189"></span><span class="lineno">
189</span><span class="comment"> delegate: QQC2.Button {</span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno">
190</span><span class="comment"> text: modelData</span>

</div>

<div class="line">

<span id="l00191"></span><span class="lineno">
191</span><span class="comment"> onFocusChanged: if (focus)
page.ensureVisible(this)</span>

</div>

<div class="line">

<span id="l00192"></span><span class="lineno">
192</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno">
<a href="classScrollablePage.html#a0eda2325794d8f294cacc40844c93cf3"
class="line">193</a></span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00194"></span><span class="lineno">
194</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00195"></span><span class="lineno">
195</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00196"></span><span class="lineno">
196</span><span class="comment"> \endqml</span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno">
197</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00198"></span><span class="lineno">
198</span><span class="comment"> \a item The item that should be in the
visible area of the flickable. Item coordinates need to be in the
flickable's coordinate system.</span>

</div>

<div class="line">

<span id="l00199"></span><span class="lineno">
199</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00200"></span><span class="lineno">
200</span><span class="comment"> \a xOffset (optional) Offsets to align
the item's and the flickable's coordinate system</span>

</div>

<div class="line">

<span id="l00201"></span><span class="lineno">
201</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00202"></span><span class="lineno">
202</span><span class="comment"> \a yOffset (optional) Offsets to align
the item's and the flickable's coordinate system</span>

</div>

<div class="line">

<span id="l00203"></span><span class="lineno">
203</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span> function
<a href="classScrollablePage.html#a0eda2325794d8f294cacc40844c93cf3"
class="code hl_function">ensureVisible</a>(item: Item, xOffset:
<span class="keywordtype">int</span>, yOffset:
<span class="keywordtype">int</span>) {

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span> var
actualItemX = item.x + (xOffset ?? 0)

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span> var
actualItemY = item.y + (yOffset ?? 0)

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span> var
viewXPosition = (item.width \<= root.flickable.width)

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span> ?
Math.round(actualItemX + item.width / 2 - root.flickable.width / 2)

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span> : actualItemX

</div>

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span> var
viewYPosition = (item.height \<= root.flickable.height)

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span> ?
Math.round(actualItemY + item.height / 2 - root.flickable.height / 2)

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span> : actualItemY

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span>
<span class="keywordflow">if</span> (actualItemX \<
root.flickable.contentX) {

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span>
root.flickable.contentX = Math.max(0, viewXPosition)

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> ((actualItemX + item.width -
scrollView.QQC2.ScrollBar.vertical.width) \> (root.flickable.contentX +
root.flickable.width)) {

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span>
root.flickable.contentX = Math.min(root.flickable.contentWidth -
root.flickable.width, viewXPosition)

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span> }

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span>
<span class="keywordflow">if</span> (actualItemY \<
root.flickable.contentY) {

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span>
root.flickable.contentY = Math.max(0, viewYPosition)

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> ((actualItemY + item.height -
scrollView.QQC2.ScrollBar.horizontal.height) \>
(root.flickable.contentY + root.flickable.height)) {

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>
root.flickable.contentY = Math.min(root.flickable.contentHeight -
root.flickable.height, viewYPosition)

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span> }

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span>
root.flickable.returnToBounds()

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span> }

</div>

<div class="line">

<span id="l00225"></span><span class="lineno">
225</span><span class="comment">//END FUNCTIONS</span>

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span> implicitWidth:
flickable?.contentItem?.implicitWidth

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span> ??
Math.max(implicitBackgroundWidth + leftInset + rightInset,

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span> contentWidth +
leftPadding + rightPadding,

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span>
implicitHeaderWidth,

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span>
implicitFooterWidth)

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span>

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span>
implicitHeight: Math.max(implicitBackgroundHeight + topInset +
bottomInset,

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span>
contentHeight + topPadding + bottomPadding

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span> +
(implicitHeaderHeight \> 0 ? implicitHeaderHeight + spacing : 0)

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span> +
(implicitFooterHeight \> 0 ? implicitFooterHeight + spacing : 0))

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span>

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span> contentHeight:
flickable?.contentHeight ?? 0

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span>

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span>
Platform.Theme.inherit: <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span>
Platform.Theme.colorSet:
flickable?.hasOwnProperty(<span class="stringliteral">"model"</span>) ?
Platform.Theme.View : Platform.Theme.Window

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span>

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span>
Keys.forwardTo: {

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span>
<span class="keywordflow">if</span> (root.keyboardNavigationEnabled &&
root.flickable) {

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span>
<span class="keywordflow">if</span>
((<span class="stringliteral">"currentItem"</span> in root.flickable) &&
root.flickable.currentItem) {

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>
<span class="keywordflow">return</span> \[ root.flickable.currentItem,
root.flickable \];

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span>
<span class="keywordflow">return</span> \[ root.flickable \];

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span> }

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span>
<span class="keywordflow">return</span> \[\];

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span> }

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span> }

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span>

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span> contentItem:
QQC2.ScrollView {

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span> id: scrollView

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span> anchors {

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span> top:
root.header?.visible

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span> ?
root.header.bottom

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span> : parent.top

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span> bottom:
root.footer?.visible ? root.footer.top : parent.bottom

</div>

<div class="line">

<span id="l00262"></span><span class="lineno"> 262</span> left:
parent.left

</div>

<div class="line">

<span id="l00263"></span><span class="lineno"> 263</span> right:
parent.right

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span> }

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span> clip:
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span>
QQC2.ScrollBar.horizontal.policy: root.horizontalScrollBarPolicy

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span>
QQC2.ScrollBar.horizontal.interactive:
root.horizontalScrollBarInteractive

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span>
QQC2.ScrollBar.vertical.policy: root.verticalScrollBarPolicy

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span>
QQC2.ScrollBar.vertical.interactive: root.verticalScrollBarInteractive

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span> }

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span>

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span> data: \[

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span>
<span class="comment">// Has to be a MouseArea that accepts events
otherwise touch events on Wayland will get lost</span>

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span> MouseArea {

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span> id:
scrollingArea

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span> width:
root.horizontalScrollBarPolicy === QQC2.ScrollBar.AlwaysOff ?
root.flickable.width : Math.max(root.flickable.width, implicitWidth)

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span> height:
Math.max(root.flickable.height, implicitHeight)

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span>
implicitHeight: {

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span> let implicit =
0;

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
child of itemsParent.visibleChildren) {

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span>
<span class="keywordflow">if</span> (child.implicitHeight \> 0) {

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span> implicit =
Math.max(implicit, child.implicitHeight);

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span> }

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span> }

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span>
<span class="keywordflow">return</span> implicit +
itemsParent.anchors.topMargin + itemsParent.anchors.bottomMargin;

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span> }

</div>

<div class="line">

<span id="l00287"></span><span class="lineno"> 287</span> Item {

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span> id:
itemsParent

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> 289</span>
<span class="keyword">property</span> Flickable flickable

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span> anchors {

</div>

<div class="line">

<span id="l00291"></span><span class="lineno"> 291</span> fill: parent

</div>

<div class="line">

<span id="l00292"></span><span class="lineno"> 292</span> topMargin:
root.topPadding

</div>

<div class="line">

<span id="l00293"></span><span class="lineno"> 293</span> leftMargin:
root.leftPadding

</div>

<div class="line">

<span id="l00294"></span><span class="lineno"> 294</span> rightMargin:
root.rightPadding

</div>

<div class="line">

<span id="l00295"></span><span class="lineno"> 295</span> bottomMargin:
root.bottomPadding

</div>

<div class="line">

<span id="l00296"></span><span class="lineno"> 296</span> }

</div>

<div class="line">

<span id="l00297"></span><span class="lineno"> 297</span>
onChildrenChanged: {

</div>

<div class="line">

<span id="l00298"></span><span class="lineno"> 298</span>
<span class="keyword">const</span> child = children\[children.length -
1\];

</div>

<div class="line">

<span id="l00299"></span><span class="lineno"> 299</span>
<span class="keywordflow">if</span> (child instanceof QQC2.ScrollView) {

</div>

<div class="line">

<span id="l00300"></span><span class="lineno"> 300</span>
print(<span class="stringliteral">"Warning: it's not supported to have
ScrollViews inside a ScrollablePage"</span>)

</div>

<div class="line">

<span id="l00301"></span><span class="lineno"> 301</span> }

</div>

<div class="line">

<span id="l00302"></span><span class="lineno"> 302</span> }

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> 303</span> }

</div>

<div class="line">

<span id="l00304"></span><span class="lineno"> 304</span> Binding {

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span> target:
root.flickable

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span> property:
<span class="stringliteral">"bottomMargin"</span>

</div>

<div class="line">

<span id="l00307"></span><span class="lineno"> 307</span> value:
root.bottomPadding

</div>

<div class="line">

<span id="l00308"></span><span class="lineno"> 308</span> restoreMode:
Binding.RestoreBinding

</div>

<div class="line">

<span id="l00309"></span><span class="lineno"> 309</span> }

</div>

<div class="line">

<span id="l00310"></span><span class="lineno"> 310</span> },

</div>

<div class="line">

<span id="l00311"></span><span class="lineno"> 311</span>

</div>

<div class="line">

<span id="l00312"></span><span class="lineno"> 312</span> Loader {

</div>

<div class="line">

<span id="l00313"></span><span class="lineno"> 313</span> id:
busyIndicatorLoader

</div>

<div class="line">

<span id="l00314"></span><span class="lineno"> 314</span> active:
root.supportsRefreshing

</div>

<div class="line">

<span id="l00315"></span><span class="lineno"> 315</span>
sourceComponent: <a href="classPullDownIndicator.html"
class="code hl_class">PullDownIndicator</a> {

</div>

<div class="line">

<span id="l00316"></span><span class="lineno"> 316</span> parent: root

</div>

<div class="line">

<span id="l00317"></span><span class="lineno"> 317</span> active:
root.refreshing

</div>

<div class="line">

<span id="l00318"></span><span class="lineno"> 318</span> refreshing:
root.refreshing

</div>

<div class="line">

<span id="l00319"></span><span class="lineno"> 319</span> onTriggered:
root.refreshing = <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00320"></span><span class="lineno"> 320</span> }

</div>

<div class="line">

<span id="l00321"></span><span class="lineno"> 321</span> }

</div>

<div class="line">

<span id="l00322"></span><span class="lineno"> 322</span> \]

</div>

<div class="line">

<span id="l00323"></span><span class="lineno"> 323</span>

</div>

<div class="line">

<span id="l00324"></span><span class="lineno"> 324</span>
Component.onCompleted: {

</div>

<div class="line">

<span id="l00325"></span><span class="lineno"> 325</span> let
flickableFound = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00326"></span><span class="lineno"> 326</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
child of itemsParent.data) {

</div>

<div class="line">

<span id="l00327"></span><span class="lineno"> 327</span>
<span class="keywordflow">if</span> (child instanceof Flickable) {

</div>

<div class="line">

<span id="l00328"></span><span class="lineno"> 328</span>
<span class="comment">// If there were more flickable children, take the
last one, as behavior compatibility</span>

</div>

<div class="line">

<span id="l00329"></span><span class="lineno"> 329</span>
<span class="comment">// with old internal ScrollView</span>

</div>

<div class="line">

<span id="l00330"></span><span class="lineno"> 330</span>
child.activeFocusOnTab = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00331"></span><span class="lineno"> 331</span> root.flickable
= child;

</div>

<div class="line">

<span id="l00332"></span><span class="lineno"> 332</span> flickableFound
= <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00333"></span><span class="lineno"> 333</span>
<span class="keywordflow">if</span> (child instanceof ListView) {

</div>

<div class="line">

<span id="l00334"></span><span class="lineno"> 334</span>
child.keyNavigationEnabled = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00335"></span><span class="lineno"> 335</span>
child.keyNavigationWraps = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00336"></span><span class="lineno"> 336</span> }

</div>

<div class="line">

<span id="l00337"></span><span class="lineno"> 337</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (child instanceof Item) {

</div>

<div class="line">

<span id="l00338"></span><span class="lineno"> 338</span>
child.anchors.left = itemsParent.left;

</div>

<div class="line">

<span id="l00339"></span><span class="lineno"> 339</span>
child.anchors.right = itemsParent.right;

</div>

<div class="line">

<span id="l00340"></span><span class="lineno"> 340</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (child instanceof KT.OverlaySheet) {

</div>

<div class="line">

<span id="l00341"></span><span class="lineno"> 341</span>
<span class="comment">// Reparent sheets, needs to be done before
Component.onCompleted</span>

</div>

<div class="line">

<span id="l00342"></span><span class="lineno"> 342</span>
<span class="keywordflow">if</span> (child.parent === itemsParent \|\|
child.parent === null) {

</div>

<div class="line">

<span id="l00343"></span><span class="lineno"> 343</span> child.parent =
root;

</div>

<div class="line">

<span id="l00344"></span><span class="lineno"> 344</span> }

</div>

<div class="line">

<span id="l00345"></span><span class="lineno"> 345</span> }

</div>

<div class="line">

<span id="l00346"></span><span class="lineno"> 346</span> }

</div>

<div class="line">

<span id="l00347"></span><span class="lineno"> 347</span>

</div>

<div class="line">

<span id="l00348"></span><span class="lineno"> 348</span>
<span class="keywordflow">if</span> (flickableFound) {

</div>

<div class="line">

<span id="l00349"></span><span class="lineno"> 349</span>
scrollView.contentItem = root.flickable;

</div>

<div class="line">

<span id="l00350"></span><span class="lineno"> 350</span>
root.flickable.parent = scrollView;

</div>

<div class="line">

<span id="l00351"></span><span class="lineno"> 351</span>
<span class="comment">// The flickable needs focus only if the page
didn't already explicitly set focus to some other control (eg a text
field in the header)</span>

</div>

<div class="line">

<span id="l00352"></span><span class="lineno"> 352</span>
Qt.callLater(() =\> {

</div>

<div class="line">

<span id="l00353"></span><span class="lineno"> 353</span>
<span class="keywordflow">if</span> (root.activeFocus) {

</div>

<div class="line">

<span id="l00354"></span><span class="lineno"> 354</span>
root.flickable.forceActiveFocus();

</div>

<div class="line">

<span id="l00355"></span><span class="lineno"> 355</span> }

</div>

<div class="line">

<span id="l00356"></span><span class="lineno"> 356</span> });

</div>

<div class="line">

<span id="l00357"></span><span class="lineno"> 357</span>
<span class="comment">// Some existing code incorrectly uses
anchors</span>

</div>

<div class="line">

<span id="l00358"></span><span class="lineno"> 358</span>
root.flickable.anchors.fill = undefined;

</div>

<div class="line">

<span id="l00359"></span><span class="lineno"> 359</span>
root.flickable.anchors.top = undefined;

</div>

<div class="line">

<span id="l00360"></span><span class="lineno"> 360</span>
root.flickable.anchors.left = undefined;

</div>

<div class="line">

<span id="l00361"></span><span class="lineno"> 361</span>
root.flickable.anchors.right = undefined;

</div>

<div class="line">

<span id="l00362"></span><span class="lineno"> 362</span>
root.flickable.anchors.bottom = undefined;

</div>

<div class="line">

<span id="l00363"></span><span class="lineno"> 363</span>
scrollingArea.visible = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00364"></span><span class="lineno"> 364</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00365"></span><span class="lineno"> 365</span>
scrollView.contentItem = root.flickable;

</div>

<div class="line">

<span id="l00366"></span><span class="lineno"> 366</span>
scrollingArea.parent = root.flickable.contentItem;

</div>

<div class="line">

<span id="l00367"></span><span class="lineno"> 367</span>
scrollingArea.visible = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00368"></span><span class="lineno"> 368</span>
root.flickable.contentHeight = Qt.binding(() =\>
scrollingArea.implicitHeight - root.flickable.topMargin -
root.flickable.bottomMargin);

</div>

<div class="line">

<span id="l00369"></span><span class="lineno"> 369</span>
scrollView.forceActiveFocus(Qt.TabFocusReason); <span class="comment">//
QTBUG-44043 : Focus on currentItem instead of pageStack itself</span>

</div>

<div class="line">

<span id="l00370"></span><span class="lineno"> 370</span> }

</div>

<div class="line">

<span id="l00371"></span><span class="lineno"> 371</span>
root.flickable.flickableDirection = Flickable.VerticalFlick;

</div>

<div class="line">

<span id="l00372"></span><span class="lineno"> 372</span>

</div>

<div class="line">

<span id="l00373"></span><span class="lineno"> 373</span>
<span class="comment">// HACK: Qt's default flick deceleration is too
high, and we can't change it from plasma-integration, see
QTBUG-121500</span>

</div>

<div class="line">

<span id="l00374"></span><span class="lineno"> 374</span>
root.flickable.flickDeceleration = 1500;

</div>

<div class="line">

<span id="l00375"></span><span class="lineno"> 375</span>
root.flickable.maximumFlickVelocity = 5000;

</div>

<div class="line">

<span id="l00376"></span><span class="lineno"> 376</span> }

</div>

<div class="line">

<span id="l00377"></span><span class="lineno"> 377</span>}

</div>

<div id="aclassPullDownIndicator_html" class="ttc">

<div class="ttname">

[PullDownIndicator](classPullDownIndicator.html)

</div>

<div class="ttdoc">

A pull-down to refresh indicator that can be added to any Flickable or
ScrollablePage.

</div>

<div class="ttdef">

**Definition**
[PullDownIndicator.qml:15](PullDownIndicator_8qml_source.html#l00015)

</div>

</div>

<div id="aclassScrollablePage_html_a0eda2325794d8f294cacc40844c93cf3"
class="ttc">

<div class="ttname">

[ScrollablePage::ensureVisible](classScrollablePage.html#a0eda2325794d8f294cacc40844c93cf3)

</div>

<div class="ttdeci">

void ensureVisible(Item item, int xOffset, int yOffset)

</div>

</div>

<div id="aclassScrollablePage_html_a263470a750b4625f8e29f2018878335e"
class="ttc">

<div class="ttname">

[ScrollablePage::horizontalScrollBarPolicy](classScrollablePage.html#a263470a750b4625f8e29f2018878335e)

</div>

<div class="ttdeci">

int horizontalScrollBarPolicy

</div>

<div class="ttdoc">

This property sets the horizontal scrollbar policy.

</div>

<div class="ttdef">

**Definition** [ScrollablePage.qml:127](#l00127)

</div>

</div>

<div id="aclassScrollablePage_html_a375f7d3b1675e3a2976c8f8a6b6079ef"
class="ttc">

<div class="ttname">

[ScrollablePage::verticalScrollBarPolicy](classScrollablePage.html#a375f7d3b1675e3a2976c8f8a6b6079ef)

</div>

<div class="ttdeci">

int verticalScrollBarPolicy

</div>

<div class="ttdoc">

This property sets the vertical scrollbar policy.

</div>

<div class="ttdef">

**Definition** [ScrollablePage.qml:110](#l00110)

</div>

</div>

<div id="aclassScrollablePage_html_a65d18be06394c53f2c3deb8fed7c6557"
class="ttc">

<div class="ttname">

[ScrollablePage::verticalScrollBarInteractive](classScrollablePage.html#a65d18be06394c53f2c3deb8fed7c6557)

</div>

<div class="ttdeci">

bool verticalScrollBarInteractive

</div>

<div class="ttdoc">

Set if the vertical scrollbar should be interactable.

</div>

<div class="ttdef">

**Definition** [ScrollablePage.qml:114](#l00114)

</div>

</div>

<div id="aclassScrollablePage_html_a82e202e62441dd1d5b9ed169cb16de08"
class="ttc">

<div class="ttname">

[ScrollablePage::refreshing](classScrollablePage.html#a82e202e62441dd1d5b9ed169cb16de08)

</div>

<div class="ttdeci">

bool refreshing

</div>

<div class="ttdoc">

This property tells whether the list is asking for a refresh.

</div>

<div class="ttdef">

**Definition** [ScrollablePage.qml:81](#l00081)

</div>

</div>

<div id="aclassScrollablePage_html_aa11d487f9fa9d517107239335d831479"
class="ttc">

<div class="ttname">

[ScrollablePage::flickable](classScrollablePage.html#aa11d487f9fa9d517107239335d831479)

</div>

<div class="ttdeci">

Flickable flickable

</div>

<div class="ttdoc">

This property holds the main Flickable item of this page.

</div>

<div class="ttdef">

**Definition** [ScrollablePage.qml:95](#l00095)

</div>

</div>

<div id="aclassScrollablePage_html_ad7f955144bddc579446d78b7e1eb64c0"
class="ttc">

<div class="ttname">

[ScrollablePage::scrollablePageData](classScrollablePage.html#ad7f955144bddc579446d78b7e1eb64c0)

</div>

<div class="ttdeci">

alias scrollablePageData

</div>

<div class="ttdef">

**Definition** [ScrollablePage.qml:134](#l00134)

</div>

</div>

<div id="aclassScrollablePage_html_af265f67b083f126e44d96a51283b1dcc"
class="ttc">

<div class="ttname">

[ScrollablePage::supportsRefreshing](classScrollablePage.html#af265f67b083f126e44d96a51283b1dcc)

</div>

<div class="ttdeci">

bool supportsRefreshing

</div>

<div class="ttdoc">

This property sets whether scrollable page supports "pull down to
refresh" behaviour.

</div>

<div class="ttdef">

**Definition** [ScrollablePage.qml:87](#l00087)

</div>

</div>

<div id="aclassScrollablePage_html_afa507ea357282b463b8091b20be35470"
class="ttc">

<div class="ttname">

[ScrollablePage::mainItem](classScrollablePage.html#afa507ea357282b463b8091b20be35470)

</div>

<div class="ttdeci">

QtObject mainItem

</div>

<div class="ttdef">

**Definition** [ScrollablePage.qml:141](#l00141)

</div>

</div>

<div id="aclassScrollablePage_html_afa5fde71151330bbb6ebde11fa00cbd2"
class="ttc">

<div class="ttname">

[ScrollablePage::horizontalScrollBarInteractive](classScrollablePage.html#afa5fde71151330bbb6ebde11fa00cbd2)

</div>

<div class="ttdeci">

bool horizontalScrollBarInteractive

</div>

<div class="ttdoc">

Set if the horizontal scrollbar should be interactable.

</div>

<div class="ttdef">

**Definition** [ScrollablePage.qml:131](#l00131)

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
