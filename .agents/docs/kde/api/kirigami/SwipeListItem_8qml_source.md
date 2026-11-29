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

SwipeListItem.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2019 Marco
Martin \<notmart@gmail.com\></span>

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
QtQuick.Controls as QQC2

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
QtQuick.Layouts

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
QtQuick.Templates as T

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
org.kde.kirigami.controls as KC

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>import "private"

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
18</span><span class="comment"> \qmltype SwipeListItem</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> \deprecated Don't use items of type
SwipeListItem, it will be removed in the future.</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> Use instead simpler ItemDelegate
instances, with contents from org.kde.kirigami.delegates</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> when needed.</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> An item delegate intended to support
extra actions obtainable</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> by uncovering them by dragging away the
item with the handle.</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> This acts as a container for normal list
items.</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> Example usage:</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> \code</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> ListView {</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> model: myModel</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> delegate: SwipeListItem {</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> QQC2.Label {</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> text: model.text</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> actions: \[</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> Action {</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> icon.name: "document-decrypt"</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> onTriggered: print("Action 1
clicked")</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> },</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> Action {</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> icon.name: model.action2Icon</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> onTriggered: //do something</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> \]</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> }</span>

</div>

<div id="foldopen00049" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00049"></span><span class="lineno">
<a href="classSwipeListItem.html" class="line">49</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> \endcode</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment">\*/</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span>QQC2.SwipeDelegate {

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> id: listItem

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment">//BEGIN
properties</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> \qmlproperty bool
SwipeListItem::supportsMouseEvents</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> \brief This property sets whether the
item should emit signals related to mouse interaction.</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
<a href="classSwipeListItem.html#a37b7f388b05041a7f97447453cc2662b"
class="line">60</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> \default true</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> \deprecated Use hoverEnabled
instead.</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>
<span class="keyword">property</span> alias
<a href="classSwipeListItem.html#a37b7f388b05041a7f97447453cc2662b"
class="code hl_property">supportsMouseEvents</a>: listItem.hoverEnabled

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> \qmlproperty bool
SwipeListItem::containsMouse</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> \brief This property tells whether the
cursor is currently hovering over the item.</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
<a href="classSwipeListItem.html#aa9fde4251a11f44a4016be4bce526897"
class="line">71</a></span><span class="comment"> On mobile touch
devices, this will be true only when pressed.</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \sa ItemDelegate::hovered</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> \deprecated use the hovered property
instead.</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span> readonly
<span class="keyword">property</span> alias
<a href="classSwipeListItem.html#aa9fde4251a11f44a4016be4bce526897"
class="code hl_property">containsMouse</a>: listItem.hovered

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"> \brief This property sets whether
instances of this list item will alternate</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
<a href="classSwipeListItem.html#a7d6f020fcd00aae5049fd71db33eabf8"
class="line">80</a></span><span class="comment"> between two colors,
helping readability.</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> It is suggested to use this only when
implementing a view with multiple columns.</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> \default false</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classSwipeListItem.html#a7d6f020fcd00aae5049fd71db33eabf8"
class="code hl_property">alternatingBackground</a>:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"> \brief This property sets whether this
item is a section delegate.</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
<a href="classSwipeListItem.html#aca85f70b4eced5ac888052cd33c00474"
class="line">90</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> Setting this to true will make the list
item look like a "title" for items under it.</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> \default false</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"> \sa ListSectionHeader</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classSwipeListItem.html#aca85f70b4eced5ac888052cd33c00474"
class="code hl_property">sectionDelegate</a>:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
<a href="classSwipeListItem.html#a43a92e7fc279441640c2f066edd71cfb"
class="line">98</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> \brief This property sets whether the
separator is visible.</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> The separator is a line between this
and the item under it.</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"> \default false</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
<a href="classSwipeListItem.html#aba1e5864e0701515826b8e2c09383a6d"
class="line">106</a></span> <span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classSwipeListItem.html#a43a92e7fc279441640c2f066edd71cfb"
class="code hl_property">separatorVisible</a>:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"> \brief This property holds the
background color of the list item.</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"> It is advised to use the default
value.</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"> \default
Kirigami.Theme.backgroundColor</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
<a href="classSwipeListItem.html#a983190e9bef65bcbecf1207823b44510"
class="line">115</a></span> <span class="keyword">property</span> color
<a href="classSwipeListItem.html#aba1e5864e0701515826b8e2c09383a6d"
class="code hl_property">backgroundColor</a>:
Platform.Theme.backgroundColor

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"> \brief This property holds the
background color to be used when</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"> background alternating is
enabled.</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment"> It is advised to use the default
value.</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span><span class="comment"> \default:
Kirigami.Theme.alternateBackgroundColor</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
<a href="classSwipeListItem.html#a48274a42ac9f2f5b73dcf89beca1ad78"
class="line">123</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>
<span class="keyword">property</span> color
<a href="classSwipeListItem.html#a983190e9bef65bcbecf1207823b44510"
class="code hl_property">alternateBackgroundColor</a>:
Platform.Theme.alternateBackgroundColor

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><span class="comment"> \brief This property holds the color of
the background</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="comment"> when the item is pressed or
selected.</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span><span class="comment"> It is advised to use the default
value.</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="comment"> \default
Kirigami.Theme.highlightColor</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
<a href="classSwipeListItem.html#a3531adb89e74fd0ed5dd10686dd68348"
class="line">133</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>
<span class="keyword">property</span> color
<a href="classSwipeListItem.html#a48274a42ac9f2f5b73dcf89beca1ad78"
class="code hl_property">activeBackgroundColor</a>:
Platform.Theme.highlightColor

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
137</span><span class="comment"> \brief This property holds the color of
the text in the item.</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
139</span><span class="comment"> It is advised to use the default
value.</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
140</span><span class="comment"> \default Theme.textColor</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
141</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
142</span><span class="comment"> If custom text elements are inserted in
a SwipeListItem,</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
<a href="classSwipeListItem.html#a7363176f6d6dbc0bfd5de65c7e48c957"
class="line">143</a></span><span class="comment"> their color will have
to be manually set with this property.</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
144</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span>
<span class="keyword">property</span> color
<a href="classSwipeListItem.html#a3531adb89e74fd0ed5dd10686dd68348"
class="code hl_property">textColor</a>: Platform.Theme.textColor

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
148</span><span class="comment"> \brief This property holds the color of
the text when the item is pressed or selected.</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
149</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
150</span><span class="comment"> It is advised to use the default
value.</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno">
151</span><span class="comment"> default:
Kirigami.Theme.highlightedTextColor</span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno">
152</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno">
<a href="classSwipeListItem.html#ad392ab913f6a07ce275c66c0ccf60f72"
class="line">153</a></span><span class="comment"> If custom text
elements are inserted in a SwipeListItem,</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno">
154</span><span class="comment"> their color property will have to be
manually bound with this property</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno">
155</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>
<span class="keyword">property</span> color
<a href="classSwipeListItem.html#a7363176f6d6dbc0bfd5de65c7e48c957"
class="code hl_property">activeTextColor</a>:
Platform.Theme.highlightedTextColor

</div>

<div class="line">

<span id="l00157"></span><span class="lineno">
157</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno">
158</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno">
159</span><span class="comment"> \brief This property tells whether
actions are visible and interactive.</span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno">
<a href="classSwipeListItem.html#a703b86c14a5cb647e86a95db9e981a1d"
class="line">160</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno">
161</span><span class="comment"> True if it's possible to see and
interact with the item's actions.</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno">
162</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno">
163</span><span class="comment"> Actions become hidden while editing of
an item, for example.</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno">
164</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno">
165</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span> readonly
<span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classSwipeListItem.html#ad392ab913f6a07ce275c66c0ccf60f72"
class="code hl_property">actionsVisible</a>:
actionsLayout.hasVisibleActions

</div>

<div class="line">

<span id="l00167"></span><span class="lineno">
<a href="classSwipeListItem.html#af843519b91a3b1919a9784a61e427bf5"
class="line">167</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno">
168</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno">
169</span><span class="comment"> \brief This property sets whether
actions behind this SwipeListItem will always be visible.</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno">
170</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno">
171</span><span class="comment"> default: true in desktop and tablet
mode</span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno">
172</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno">
173</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classSwipeListItem.html#a703b86c14a5cb647e86a95db9e981a1d"
class="code hl_property">alwaysVisibleActions</a>:
!Platform.Settings.isMobile

</div>

<div class="line">

<span id="l00175"></span><span class="lineno">
175</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno">
<a href="classSwipeListItem.html#abc462ae6b17859e8de545a4a2cf3b140"
class="line">176</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno">
177</span><span class="comment"> \brief This property holds actions of
the list item.</span>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno">
178</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00179"></span><span class="lineno">
179</span><span class="comment"> At most 4 actions can be revealed when
sliding away the list item;</span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno">
180</span><span class="comment"> others will be shown in the overflow
menu.</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno">
181</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>
<span class="keyword">property</span> list\<T.Action\>
<a href="classSwipeListItem.html#af843519b91a3b1919a9784a61e427bf5"
class="code hl_property">actions</a>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno">
183</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno">
184</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00185"></span><span class="lineno">
185</span><span class="comment"> \qmlproperty real
SwipeListItem::overlayWidth</span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno">
186</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno">
187</span><span class="comment"> \brief This property holds the width of
the overlay.</span>

</div>

<div class="line">

<span id="l00188"></span><span class="lineno">
188</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00189"></span><span class="lineno">
189</span><span class="comment"> The value can represent the width of
the handle component or the action layout.</span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno">
190</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span> readonly
<span class="keyword">property</span> alias
<a href="classSwipeListItem.html#abc462ae6b17859e8de545a4a2cf3b140"
class="code hl_property">overlayWidth</a>: overlayLoader.width

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno">
193</span><span class="comment">//END properties</span>

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span>
<span class="keyword">property</span> ListView listView;

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span>
LayoutMirroring.childrenInherit: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span>

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span> hoverEnabled:
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>
implicitHeight: Math.max(actionsLayout.implicitHeight,
implicitContentHeight) + topPadding + bottomPadding

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span> implicitWidth:
actionsLayout.implicitWidth + implicitContentWidth + padding \* 2

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span> width: parent
? parent.width : implicitWidth

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span> rightPadding:
mirrored ? undefined : overlayLoader.width + padding +
Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span> leftPadding:
mirrored ? overlayLoader.width + padding + Platform.Units.largeSpacing :
undefined

</div>

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span>

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span>

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span>
Keys.onTabPressed: (event) =\> {

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span>
<span class="keywordflow">if</span> (actionsLayout.hasVisibleActions) {

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span>
actionsLayout.children\[0\].tabbedFromDelegate =
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span>
actionsLayout.children\[0\].forceActiveFocus(Qt.TabFocusReason)

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span>
<span class="keyword">event</span>.accepted =
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span> }

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span> }

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span>

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span>
Keys.onPressed: (event) =\> {

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span>
<span class="keywordflow">if</span> ((actionsLayout.hasVisibleActions &&
activeFocus && event.key == Qt.Key_Right && Application.layoutDirection
== Qt.LeftToRight) \|\|

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span>
(actionsLayout.hasVisibleActions && activeFocus && event.key ==
Qt.Key_Left && Application.layoutDirection == Qt.RightToLeft)) {

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span>
<span class="keywordflow">for</span> (var target = 0; target \<
actionsRep.count; target ++) {

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span>
<span class="keywordflow">if</span>
(actionsLayout.children\[target\].visible) {

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>
<span class="keywordflow">break</span>

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span> }

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span> }

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span>
<span class="keywordflow">if</span> (target \< actionsRep.count) {

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span>
actionsLayout.children\[target\].forceActiveFocus(Qt.TabFocusReason)

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>
<span class="keyword">event</span>.accepted =
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span> }

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span> }

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span> }

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span>

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span> QtObject {

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span> id: internal

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span>

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span>
<span class="keyword">property</span> Flickable view:
listItem.ListView.view \|\| (listItem.parent ?
(listItem.parent.ListView.view \|\| (listItem.parent instanceof
Flickable ? listItem.parent : null)) : null) as Flickable

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span>

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span> function
viewHasPropertySwipeFilter(): <span class="keywordtype">bool</span> {

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span>
<span class="keywordflow">return</span> view && view.parent &&
view.parent.parent && <span class="stringliteral">"\_swipeFilter"</span>
in view.parent.parent;

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span> }

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span>

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span> readonly
<span class="keyword">property</span> QtObject swipeFilterItem:
(viewHasPropertySwipeFilter() && view.parent.parent.\_swipeFilter) ?
view.parent.parent.\_swipeFilter : null

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span>

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span> readonly
property bool edgeEnabled: swipeFilterItem ? swipeFilterItem.currentItem
=== listItem \|\| swipeFilterItem.currentItem === listItem.parent :
false

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span>

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span>
<span class="comment">// install the SwipeItemEventFilter</span>

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span> onViewChanged:
{

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>
<span class="keywordflow">if</span> (listItem.alwaysVisibleActions \|\|
!Platform.Settings.tabletMode) {

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span> }

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span>
<span class="keywordflow">if</span> (viewHasPropertySwipeFilter() &&
Platform.Settings.tabletMode &&
!internal.view.parent.parent.\_swipeFilter) {

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span>
<span class="keyword">const</span> component =
Qt.createComponent(Qt.resolvedUrl(<span class="stringliteral">"../private/SwipeItemEventFilter.qml"</span>));

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span>
internal.view.parent.parent.\_swipeFilter =
component.createObject(internal.view.parent.parent);

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span>
component.destroy();

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span> }

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span> }

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span> }

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span>

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span> Connections {

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span> target:
Platform.Settings

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span> function
onTabletModeChanged() {

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span>
<span class="keywordflow">if</span>
(!internal.viewHasPropertySwipeFilter()) {

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00262"></span><span class="lineno"> 262</span> }

</div>

<div class="line">

<span id="l00263"></span><span class="lineno"> 263</span>
<span class="keywordflow">if</span> (Platform.Settings.tabletMode) {

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span>
<span class="keywordflow">if</span> (!internal.swipeFilterItem) {

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span>
<span class="keyword">const</span> component =
Qt.createComponent(Qt.resolvedUrl(<span class="stringliteral">"../private/SwipeItemEventFilter.qml"</span>));

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span>
listItem.ListView.view.parent.parent.\_swipeFilter =
component.createObject(listItem.ListView.view.parent.parent);

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span>
component.destroy();

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span> }

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span>
<span class="keywordflow">if</span>
(listItem.ListView.view.parent.parent.\_swipeFilter) {

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span>
listItem.ListView.view.parent.parent.\_swipeFilter.destroy();

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span> slideAnim.to =
0;

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span>
slideAnim.restart();

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span> }

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span> }

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span> }

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span> }

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span>

</div>

<div class="line">

<span id="l00279"></span><span class="lineno">
279</span><span class="comment">//BEGIN items</span>

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span> Loader {

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span> id:
overlayLoader

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span> readonly
<span class="keyword">property</span>
<span class="keywordtype">int</span> paddingOffset: (visible ? width :
0) + Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span> readonly
property var theAlias: anchors

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span>

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span> states: State
{

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span> name:
<span class="stringliteral">"reanchored"</span>

</div>

<div class="line">

<span id="l00287"></span><span class="lineno"> 287</span> AnchorChanges
{

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span> target:
overlayLoader

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> 289</span> anchors.left:
listItem.mirrored ? undefined : listItem.contentItem.right

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span> anchors.right:
listItem.mirrored ? listItem.contentItem.left : undefined

</div>

<div class="line">

<span id="l00291"></span><span class="lineno"> 291</span> anchors.top:
parent.top

</div>

<div class="line">

<span id="l00292"></span><span class="lineno"> 292</span>
anchors.bottom: parent.bottom

</div>

<div class="line">

<span id="l00293"></span><span class="lineno"> 293</span> }

</div>

<div class="line">

<span id="l00294"></span><span class="lineno"> 294</span>
PropertyChanges {

</div>

<div class="line">

<span id="l00295"></span><span class="lineno"> 295</span>
overlayLoader.anchors.leftMargin: Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00296"></span><span class="lineno"> 296</span>
overlayLoader.anchors.rightMargin: Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00297"></span><span class="lineno"> 297</span>
overlayLoader.anchors.topMargin: listItem.topPadding

</div>

<div class="line">

<span id="l00298"></span><span class="lineno"> 298</span>
overlayLoader.anchors.bottomMargin: listItem.bottomPadding

</div>

<div class="line">

<span id="l00299"></span><span class="lineno"> 299</span> }

</div>

<div class="line">

<span id="l00300"></span><span class="lineno"> 300</span> }

</div>

<div class="line">

<span id="l00301"></span><span class="lineno"> 301</span>
Component.onCompleted: overlayLoader.state =
<span class="stringliteral">"reanchored"</span>

</div>

<div class="line">

<span id="l00302"></span><span class="lineno"> 302</span>

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> 303</span>
LayoutMirroring.enabled: false

</div>

<div class="line">

<span id="l00304"></span><span class="lineno"> 304</span>

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span> parent:
listItem

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span> z:
listItem.contentItem ? listItem.contentItem.z + 1 : 0

</div>

<div class="line">

<span id="l00307"></span><span class="lineno"> 307</span> width: item ?
item.implicitWidth : actionsLayout.implicitWidth

</div>

<div class="line">

<span id="l00308"></span><span class="lineno"> 308</span> active:
!listItem.alwaysVisibleActions && Platform.Settings.tabletMode

</div>

<div class="line">

<span id="l00309"></span><span class="lineno"> 309</span> visible:
listItem.actionsVisible && opacity \> 0

</div>

<div class="line">

<span id="l00310"></span><span class="lineno"> 310</span> asynchronous:
true

</div>

<div class="line">

<span id="l00311"></span><span class="lineno"> 311</span>
sourceComponent: handleComponent

</div>

<div class="line">

<span id="l00312"></span><span class="lineno"> 312</span> opacity:
listItem.alwaysVisibleActions \|\| Platform.Settings.tabletMode \|\|
listItem.hovered ? 1 : 0

</div>

<div class="line">

<span id="l00313"></span><span class="lineno"> 313</span> Behavior on
opacity {

</div>

<div class="line">

<span id="l00314"></span><span class="lineno"> 314</span>
OpacityAnimator {

</div>

<div class="line">

<span id="l00315"></span><span class="lineno"> 315</span> id:
opacityAnim

</div>

<div class="line">

<span id="l00316"></span><span class="lineno"> 316</span> duration:
Platform.Units.veryShortDuration

</div>

<div class="line">

<span id="l00317"></span><span class="lineno"> 317</span> easing.type:
Easing.InOutQuad

</div>

<div class="line">

<span id="l00318"></span><span class="lineno"> 318</span> }

</div>

<div class="line">

<span id="l00319"></span><span class="lineno"> 319</span> }

</div>

<div class="line">

<span id="l00320"></span><span class="lineno"> 320</span> }

</div>

<div class="line">

<span id="l00321"></span><span class="lineno"> 321</span>

</div>

<div class="line">

<span id="l00322"></span><span class="lineno"> 322</span> Component {

</div>

<div class="line">

<span id="l00323"></span><span class="lineno"> 323</span> id:
handleComponent

</div>

<div class="line">

<span id="l00324"></span><span class="lineno"> 324</span>

</div>

<div class="line">

<span id="l00325"></span><span class="lineno"> 325</span> MouseArea {

</div>

<div class="line">

<span id="l00326"></span><span class="lineno"> 326</span> id: dragButton

</div>

<div class="line">

<span id="l00327"></span><span class="lineno"> 327</span> implicitWidth:
Platform.Units.iconSizes.smallMedium

</div>

<div class="line">

<span id="l00328"></span><span class="lineno"> 328</span>

</div>

<div class="line">

<span id="l00329"></span><span class="lineno"> 329</span>
preventStealing: true

</div>

<div class="line">

<span id="l00330"></span><span class="lineno"> 330</span> readonly
property real openPosition: (listItem.width - width -
listItem.leftPadding \* 2)/listItem.width

</div>

<div class="line">

<span id="l00331"></span><span class="lineno"> 331</span> property real
startX: 0

</div>

<div class="line">

<span id="l00332"></span><span class="lineno"> 332</span> property real
lastPosition: 0

</div>

<div class="line">

<span id="l00333"></span><span class="lineno"> 333</span> property bool
openIntention

</div>

<div class="line">

<span id="l00334"></span><span class="lineno"> 334</span>

</div>

<div class="line">

<span id="l00335"></span><span class="lineno"> 335</span> onPressed:
mouse =\> {

</div>

<div class="line">

<span id="l00336"></span><span class="lineno"> 336</span> startX =
mapToItem(listItem, 0, 0).x;

</div>

<div class="line">

<span id="l00337"></span><span class="lineno"> 337</span> }

</div>

<div class="line">

<span id="l00338"></span><span class="lineno"> 338</span> onClicked:
mouse =\> {

</div>

<div class="line">

<span id="l00339"></span><span class="lineno"> 339</span>
<span class="keywordflow">if</span> (Math.abs(mapToItem(listItem, 0,
0).x - startX) \> Application.styleHints.startDragDistance) {

</div>

<div class="line">

<span id="l00340"></span><span class="lineno"> 340</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00341"></span><span class="lineno"> 341</span> }

</div>

<div class="line">

<span id="l00342"></span><span class="lineno"> 342</span>
<span class="keywordflow">if</span> (listItem.mirrored) {

</div>

<div class="line">

<span id="l00343"></span><span class="lineno"> 343</span>
<span class="keywordflow">if</span> (listItem.swipe.position \< 0.5) {

</div>

<div class="line">

<span id="l00344"></span><span class="lineno"> 344</span> slideAnim.to =
openPosition

</div>

<div class="line">

<span id="l00345"></span><span class="lineno"> 345</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00346"></span><span class="lineno"> 346</span> slideAnim.to =
0

</div>

<div class="line">

<span id="l00347"></span><span class="lineno"> 347</span> }

</div>

<div class="line">

<span id="l00348"></span><span class="lineno"> 348</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00349"></span><span class="lineno"> 349</span>
<span class="keywordflow">if</span> (listItem.swipe.position \> -0.5) {

</div>

<div class="line">

<span id="l00350"></span><span class="lineno"> 350</span> slideAnim.to =
-openPosition

</div>

<div class="line">

<span id="l00351"></span><span class="lineno"> 351</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00352"></span><span class="lineno"> 352</span> slideAnim.to =
0

</div>

<div class="line">

<span id="l00353"></span><span class="lineno"> 353</span> }

</div>

<div class="line">

<span id="l00354"></span><span class="lineno"> 354</span> }

</div>

<div class="line">

<span id="l00355"></span><span class="lineno"> 355</span>
slideAnim.restart();

</div>

<div class="line">

<span id="l00356"></span><span class="lineno"> 356</span> }

</div>

<div class="line">

<span id="l00357"></span><span class="lineno"> 357</span>
onPositionChanged: mouse =\> {

</div>

<div class="line">

<span id="l00358"></span><span class="lineno"> 358</span>
<span class="keyword">const</span> pos = mapToItem(listItem, mouse.x,
mouse.y);

</div>

<div class="line">

<span id="l00359"></span><span class="lineno"> 359</span>

</div>

<div class="line">

<span id="l00360"></span><span class="lineno"> 360</span>
<span class="keywordflow">if</span> (listItem.mirrored) {

</div>

<div class="line">

<span id="l00361"></span><span class="lineno"> 361</span>
listItem.swipe.position = Math.max(0, Math.min(openPosition, (pos.x /
listItem.width)));

</div>

<div class="line">

<span id="l00362"></span><span class="lineno"> 362</span> openIntention
= listItem.swipe.position \> lastPosition;

</div>

<div class="line">

<span id="l00363"></span><span class="lineno"> 363</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00364"></span><span class="lineno"> 364</span>
listItem.swipe.position = Math.min(0, Math.max(-openPosition, (pos.x /
(listItem.width - listItem.rightPadding) - 1)));

</div>

<div class="line">

<span id="l00365"></span><span class="lineno"> 365</span> openIntention
= listItem.swipe.position \< lastPosition;

</div>

<div class="line">

<span id="l00366"></span><span class="lineno"> 366</span> }

</div>

<div class="line">

<span id="l00367"></span><span class="lineno"> 367</span> lastPosition =
listItem.swipe.position;

</div>

<div class="line">

<span id="l00368"></span><span class="lineno"> 368</span> }

</div>

<div class="line">

<span id="l00369"></span><span class="lineno"> 369</span> onReleased:
mouse =\> {

</div>

<div class="line">

<span id="l00370"></span><span class="lineno"> 370</span>
<span class="keywordflow">if</span> (listItem.mirrored) {

</div>

<div class="line">

<span id="l00371"></span><span class="lineno"> 371</span>
<span class="keywordflow">if</span> (openIntention) {

</div>

<div class="line">

<span id="l00372"></span><span class="lineno"> 372</span> slideAnim.to =
openPosition

</div>

<div class="line">

<span id="l00373"></span><span class="lineno"> 373</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00374"></span><span class="lineno"> 374</span> slideAnim.to =
0

</div>

<div class="line">

<span id="l00375"></span><span class="lineno"> 375</span> }

</div>

<div class="line">

<span id="l00376"></span><span class="lineno"> 376</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00377"></span><span class="lineno"> 377</span>
<span class="keywordflow">if</span> (openIntention) {

</div>

<div class="line">

<span id="l00378"></span><span class="lineno"> 378</span> slideAnim.to =
-openPosition

</div>

<div class="line">

<span id="l00379"></span><span class="lineno"> 379</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00380"></span><span class="lineno"> 380</span> slideAnim.to =
0

</div>

<div class="line">

<span id="l00381"></span><span class="lineno"> 381</span> }

</div>

<div class="line">

<span id="l00382"></span><span class="lineno"> 382</span> }

</div>

<div class="line">

<span id="l00383"></span><span class="lineno"> 383</span>
slideAnim.restart();

</div>

<div class="line">

<span id="l00384"></span><span class="lineno"> 384</span> }

</div>

<div class="line">

<span id="l00385"></span><span class="lineno"> 385</span>

</div>

<div class="line">

<span id="l00386"></span><span class="lineno"> 386</span>
Primitives.Icon {

</div>

<div class="line">

<span id="l00387"></span><span class="lineno"> 387</span> id: handleIcon

</div>

<div class="line">

<span id="l00388"></span><span class="lineno"> 388</span> anchors.fill:
parent

</div>

<div class="line">

<span id="l00389"></span><span class="lineno"> 389</span> selected:
listItem.checked \|\| (listItem.down && !listItem.checked &&
!listItem.sectionDelegate)

</div>

<div class="line">

<span id="l00390"></span><span class="lineno"> 390</span> source:
(listItem.mirrored ? (listItem.background.x \<
listItem.background.width/2 ?
<span class="stringliteral">"overflow-menu-right"</span> :
<span class="stringliteral">"overflow-menu-left"</span>) :
(listItem.background.x \< -listItem.background.width/2 ?
<span class="stringliteral">"overflow-menu-right"</span> :
<span class="stringliteral">"overflow-menu-left"</span>))

</div>

<div class="line">

<span id="l00391"></span><span class="lineno"> 391</span> }

</div>

<div class="line">

<span id="l00392"></span><span class="lineno"> 392</span>

</div>

<div class="line">

<span id="l00393"></span><span class="lineno"> 393</span> Connections {

</div>

<div class="line">

<span id="l00394"></span><span class="lineno"> 394</span> id:
swipeFilterConnection

</div>

<div class="line">

<span id="l00395"></span><span class="lineno"> 395</span>

</div>

<div class="line">

<span id="l00396"></span><span class="lineno"> 396</span> target:
internal.edgeEnabled ? internal.swipeFilterItem : null

</div>

<div class="line">

<span id="l00397"></span><span class="lineno"> 397</span> function
onPeekChanged() {

</div>

<div class="line">

<span id="l00398"></span><span class="lineno"> 398</span>
<span class="keywordflow">if</span> (!listItem.actionsVisible) {

</div>

<div class="line">

<span id="l00399"></span><span class="lineno"> 399</span> return;

</div>

<div class="line">

<span id="l00400"></span><span class="lineno"> 400</span> }

</div>

<div class="line">

<span id="l00401"></span><span class="lineno"> 401</span>

</div>

<div class="line">

<span id="l00402"></span><span class="lineno"> 402</span> if
(listItem.mirrored) {

</div>

<div class="line">

<span id="l00403"></span><span class="lineno"> 403</span>
listItem.swipe.position = Math.max(0, Math.min(dragButton.openPosition,
internal.swipeFilterItem.peek));

</div>

<div class="line">

<span id="l00404"></span><span class="lineno"> 404</span>
dragButton.openIntention = listItem.swipe.position \>
dragButton.lastPosition;

</div>

<div class="line">

<span id="l00405"></span><span class="lineno"> 405</span>

</div>

<div class="line">

<span id="l00406"></span><span class="lineno"> 406</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00407"></span><span class="lineno"> 407</span>
listItem.swipe.position = Math.min(0, Math.max(-dragButton.openPosition,
-internal.swipeFilterItem.peek));

</div>

<div class="line">

<span id="l00408"></span><span class="lineno"> 408</span>
dragButton.openIntention = listItem.swipe.position \<
dragButton.lastPosition;

</div>

<div class="line">

<span id="l00409"></span><span class="lineno"> 409</span> }

</div>

<div class="line">

<span id="l00410"></span><span class="lineno"> 410</span>

</div>

<div class="line">

<span id="l00411"></span><span class="lineno"> 411</span>
dragButton.lastPosition = listItem.swipe.position;

</div>

<div class="line">

<span id="l00412"></span><span class="lineno"> 412</span> }

</div>

<div class="line">

<span id="l00413"></span><span class="lineno"> 413</span> function
onPressed(mouse) {

</div>

<div class="line">

<span id="l00414"></span><span class="lineno"> 414</span>
<span class="keywordflow">if</span> (internal.edgeEnabled) {

</div>

<div class="line">

<span id="l00415"></span><span class="lineno"> 415</span>
dragButton.pressed(mouse);

</div>

<div class="line">

<span id="l00416"></span><span class="lineno"> 416</span> }

</div>

<div class="line">

<span id="l00417"></span><span class="lineno"> 417</span> }

</div>

<div class="line">

<span id="l00418"></span><span class="lineno"> 418</span> function
onClicked(mouse) {

</div>

<div class="line">

<span id="l00419"></span><span class="lineno"> 419</span>
<span class="keywordflow">if</span> (Math.abs(listItem.background.x) \<
Platform.Units.gridUnit && internal.edgeEnabled) {

</div>

<div class="line">

<span id="l00420"></span><span class="lineno"> 420</span>
dragButton.clicked(mouse);

</div>

<div class="line">

<span id="l00421"></span><span class="lineno"> 421</span> }

</div>

<div class="line">

<span id="l00422"></span><span class="lineno"> 422</span> }

</div>

<div class="line">

<span id="l00423"></span><span class="lineno"> 423</span> function
onReleased(mouse) {

</div>

<div class="line">

<span id="l00424"></span><span class="lineno"> 424</span>
<span class="keywordflow">if</span> (internal.edgeEnabled) {

</div>

<div class="line">

<span id="l00425"></span><span class="lineno"> 425</span>
dragButton.released(mouse);

</div>

<div class="line">

<span id="l00426"></span><span class="lineno"> 426</span> }

</div>

<div class="line">

<span id="l00427"></span><span class="lineno"> 427</span> }

</div>

<div class="line">

<span id="l00428"></span><span class="lineno"> 428</span> function
onCurrentItemChanged() {

</div>

<div class="line">

<span id="l00429"></span><span class="lineno"> 429</span>
<span class="keywordflow">if</span> (!internal.edgeEnabled) {

</div>

<div class="line">

<span id="l00430"></span><span class="lineno"> 430</span> slideAnim.to =
0;

</div>

<div class="line">

<span id="l00431"></span><span class="lineno"> 431</span>
slideAnim.restart();

</div>

<div class="line">

<span id="l00432"></span><span class="lineno"> 432</span> }

</div>

<div class="line">

<span id="l00433"></span><span class="lineno"> 433</span> }

</div>

<div class="line">

<span id="l00434"></span><span class="lineno"> 434</span> }

</div>

<div class="line">

<span id="l00435"></span><span class="lineno"> 435</span> }

</div>

<div class="line">

<span id="l00436"></span><span class="lineno"> 436</span> }

</div>

<div class="line">

<span id="l00437"></span><span class="lineno"> 437</span>

</div>

<div class="line">

<span id="l00438"></span><span class="lineno"> 438</span>
<span class="comment">// TODO: expose in API?</span>

</div>

<div class="line">

<span id="l00439"></span><span class="lineno"> 439</span> Component {

</div>

<div class="line">

<span id="l00440"></span><span class="lineno"> 440</span> id:
actionsBackgroundDelegate

</div>

<div class="line">

<span id="l00441"></span><span class="lineno"> 441</span> Item {

</div>

<div class="line">

<span id="l00442"></span><span class="lineno"> 442</span> anchors.fill:
parent

</div>

<div class="line">

<span id="l00443"></span><span class="lineno"> 443</span> z: 1

</div>

<div class="line">

<span id="l00444"></span><span class="lineno"> 444</span>

</div>

<div class="line">

<span id="l00445"></span><span class="lineno"> 445</span> readonly
<span class="keyword">property</span> Item contentItem: swipeBackground

</div>

<div class="line">

<span id="l00446"></span><span class="lineno"> 446</span> Rectangle {

</div>

<div class="line">

<span id="l00447"></span><span class="lineno"> 447</span> id:
swipeBackground

</div>

<div class="line">

<span id="l00448"></span><span class="lineno"> 448</span> anchors {

</div>

<div class="line">

<span id="l00449"></span><span class="lineno"> 449</span> top:
parent.top

</div>

<div class="line">

<span id="l00450"></span><span class="lineno"> 450</span> bottom:
parent.bottom

</div>

<div class="line">

<span id="l00451"></span><span class="lineno"> 451</span> }

</div>

<div class="line">

<span id="l00452"></span><span class="lineno"> 452</span> clip:
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00453"></span><span class="lineno"> 453</span> color:
parent.pressed ? Qt.darker(Platform.Theme.backgroundColor, 1.1) :
Qt.darker(Platform.Theme.backgroundColor, 1.05)

</div>

<div class="line">

<span id="l00454"></span><span class="lineno"> 454</span> x:
listItem.mirrored ? listItem.background.x - width :
(listItem.background.x + listItem.background.width)

</div>

<div class="line">

<span id="l00455"></span><span class="lineno"> 455</span> width:
Math.abs(listItem.background.x)

</div>

<div class="line">

<span id="l00456"></span><span class="lineno"> 456</span>

</div>

<div class="line">

<span id="l00457"></span><span class="lineno"> 457</span> TapHandler {

</div>

<div class="line">

<span id="l00458"></span><span class="lineno"> 458</span> onTapped:
listItem.swipe.close()

</div>

<div class="line">

<span id="l00459"></span><span class="lineno"> 459</span> }

</div>

<div class="line">

<span id="l00460"></span><span class="lineno"> 460</span> EdgeShadow {

</div>

<div class="line">

<span id="l00461"></span><span class="lineno"> 461</span> edge:
Qt.TopEdge

</div>

<div class="line">

<span id="l00462"></span><span class="lineno"> 462</span> visible:
background.x != 0

</div>

<div class="line">

<span id="l00463"></span><span class="lineno"> 463</span> anchors {

</div>

<div class="line">

<span id="l00464"></span><span class="lineno"> 464</span> right:
parent.right

</div>

<div class="line">

<span id="l00465"></span><span class="lineno"> 465</span> left:
parent.left

</div>

<div class="line">

<span id="l00466"></span><span class="lineno"> 466</span> top:
parent.top

</div>

<div class="line">

<span id="l00467"></span><span class="lineno"> 467</span> }

</div>

<div class="line">

<span id="l00468"></span><span class="lineno"> 468</span> }

</div>

<div class="line">

<span id="l00469"></span><span class="lineno"> 469</span> EdgeShadow {

</div>

<div class="line">

<span id="l00470"></span><span class="lineno"> 470</span> edge:
listItem.mirrored ? Qt.RightEdge : Qt.LeftEdge

</div>

<div class="line">

<span id="l00471"></span><span class="lineno"> 471</span>

</div>

<div class="line">

<span id="l00472"></span><span class="lineno"> 472</span> x:
listItem.mirrored ? parent.width - width : 0

</div>

<div class="line">

<span id="l00473"></span><span class="lineno"> 473</span> visible:
background.x != 0

</div>

<div class="line">

<span id="l00474"></span><span class="lineno"> 474</span> anchors {

</div>

<div class="line">

<span id="l00475"></span><span class="lineno"> 475</span> top:
parent.top

</div>

<div class="line">

<span id="l00476"></span><span class="lineno"> 476</span> bottom:
parent.bottom

</div>

<div class="line">

<span id="l00477"></span><span class="lineno"> 477</span> }

</div>

<div class="line">

<span id="l00478"></span><span class="lineno"> 478</span> }

</div>

<div class="line">

<span id="l00479"></span><span class="lineno"> 479</span> }

</div>

<div class="line">

<span id="l00480"></span><span class="lineno"> 480</span>

</div>

<div class="line">

<span id="l00481"></span><span class="lineno"> 481</span> visible:
listItem.swipe.position != 0

</div>

<div class="line">

<span id="l00482"></span><span class="lineno"> 482</span> }

</div>

<div class="line">

<span id="l00483"></span><span class="lineno"> 483</span> }

</div>

<div class="line">

<span id="l00484"></span><span class="lineno"> 484</span>

</div>

<div class="line">

<span id="l00485"></span><span class="lineno"> 485</span>

</div>

<div class="line">

<span id="l00486"></span><span class="lineno"> 486</span> RowLayout {

</div>

<div class="line">

<span id="l00487"></span><span class="lineno"> 487</span> id:
actionsLayout

</div>

<div class="line">

<span id="l00488"></span><span class="lineno"> 488</span>

</div>

<div class="line">

<span id="l00489"></span><span class="lineno"> 489</span>
LayoutMirroring.enabled: listItem.mirrored

</div>

<div class="line">

<span id="l00490"></span><span class="lineno"> 490</span> anchors {

</div>

<div class="line">

<span id="l00491"></span><span class="lineno"> 491</span> right:
parent.right

</div>

<div class="line">

<span id="l00492"></span><span class="lineno"> 492</span> top:
parent.top

</div>

<div class="line">

<span id="l00493"></span><span class="lineno"> 493</span> bottom:
parent.bottom

</div>

<div class="line">

<span id="l00494"></span><span class="lineno"> 494</span> }

</div>

<div class="line">

<span id="l00495"></span><span class="lineno"> 495</span> visible:
parent !== listItem

</div>

<div class="line">

<span id="l00496"></span><span class="lineno"> 496</span> parent:
!listItem.alwaysVisibleActions && Platform.Settings.tabletMode

</div>

<div class="line">

<span id="l00497"></span><span class="lineno"> 497</span> ?
listItem.swipe.leftItem?.contentItem \|\|
listItem.swipe.rightItem?.contentItem \|\| listItem

</div>

<div class="line">

<span id="l00498"></span><span class="lineno"> 498</span> :
overlayLoader

</div>

<div class="line">

<span id="l00499"></span><span class="lineno"> 499</span>

</div>

<div class="line">

<span id="l00500"></span><span class="lineno"> 500</span> property bool
hasVisibleActions: false

</div>

<div class="line">

<span id="l00501"></span><span class="lineno"> 501</span> property int
indexInListView: (typeof index !==
<span class="stringliteral">'undefined'</span> && index !== null) ?
index : -1 <span class="comment">// might not be set if using required
properties</span>

</div>

<div class="line">

<span id="l00502"></span><span class="lineno"> 502</span>

</div>

<div class="line">

<span id="l00503"></span><span class="lineno"> 503</span> function
updateVisibleActions(definitelyVisible: bool) {

</div>

<div class="line">

<span id="l00504"></span><span class="lineno"> 504</span>
hasVisibleActions = definitelyVisible \|\|
listItem.actions.some(isActionVisible);

</div>

<div class="line">

<span id="l00505"></span><span class="lineno"> 505</span> }

</div>

<div class="line">

<span id="l00506"></span><span class="lineno"> 506</span>

</div>

<div class="line">

<span id="l00507"></span><span class="lineno"> 507</span> function
isActionVisible(action: T.Action): bool {

</div>

<div class="line">

<span id="l00508"></span><span class="lineno"> 508</span> return (action
as
KC.<a href="classAction.html" class="code hl_class">Action</a>)?.visible
?? true;

</div>

<div class="line">

<span id="l00509"></span><span class="lineno"> 509</span> }

</div>

<div class="line">

<span id="l00510"></span><span class="lineno"> 510</span>

</div>

<div class="line">

<span id="l00511"></span><span class="lineno"> 511</span> Repeater {

</div>

<div class="line">

<span id="l00512"></span><span class="lineno"> 512</span> id: actionsRep

</div>

<div class="line">

<span id="l00513"></span><span class="lineno"> 513</span> model:
listItem.actions

</div>

<div class="line">

<span id="l00514"></span><span class="lineno"> 514</span>

</div>

<div class="line">

<span id="l00515"></span><span class="lineno"> 515</span> delegate:
QQC2.ToolButton {

</div>

<div class="line">

<span id="l00516"></span><span class="lineno"> 516</span> required
<span class="keyword">property</span> T.Action modelData

</div>

<div class="line">

<span id="l00517"></span><span class="lineno"> 517</span> required
<span class="keyword">property</span>
<span class="keywordtype">int</span> index

</div>

<div class="line">

<span id="l00518"></span><span class="lineno"> 518</span>

</div>

<div class="line">

<span id="l00519"></span><span class="lineno"> 519</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span> tabbedFromDelegate:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00520"></span><span class="lineno"> 520</span>

</div>

<div class="line">

<span id="l00521"></span><span class="lineno"> 521</span> action:
modelData

</div>

<div class="line">

<span id="l00522"></span><span class="lineno"> 522</span> display:
T.AbstractButton.IconOnly

</div>

<div class="line">

<span id="l00523"></span><span class="lineno"> 523</span> visible: {

</div>

<div class="line">

<span id="l00524"></span><span class="lineno"> 524</span> let newVisible
= actionsLayout.isActionVisible(action)

</div>

<div class="line">

<span id="l00525"></span><span class="lineno"> 525</span>
actionsLayout.updateVisibleActions(newVisible)

</div>

<div class="line">

<span id="l00526"></span><span class="lineno"> 526</span>
<span class="keywordflow">return</span> newVisible

</div>

<div class="line">

<span id="l00527"></span><span class="lineno"> 527</span> }

</div>

<div class="line">

<span id="l00528"></span><span class="lineno"> 528</span>

</div>

<div class="line">

<span id="l00529"></span><span class="lineno"> 529</span>
Component.onCompleted: actionsLayout.updateVisibleActions(visible);

</div>

<div class="line">

<span id="l00530"></span><span class="lineno"> 530</span>
Component.onDestruction: actionsLayout.updateVisibleActions(visible);

</div>

<div class="line">

<span id="l00531"></span><span class="lineno"> 531</span>

</div>

<div class="line">

<span id="l00532"></span><span class="lineno"> 532</span>
QQC2.ToolTip.delay: Platform.Units.toolTipDelay

</div>

<div class="line">

<span id="l00533"></span><span class="lineno"> 533</span>
QQC2.ToolTip.visible: (Platform.Settings.tabletMode ? pressed : hovered)
&& QQC2.ToolTip.text.length \> 0

</div>

<div class="line">

<span id="l00534"></span><span class="lineno"> 534</span>
QQC2.ToolTip.text: (action as
KC.<a href="classAction.html" class="code hl_class">Action</a>)?.tooltip
?? action?.text ?? <span class="stringliteral">""</span>

</div>

<div class="line">

<span id="l00535"></span><span class="lineno"> 535</span>

</div>

<div class="line">

<span id="l00536"></span><span class="lineno"> 536</span> onClicked: {

</div>

<div class="line">

<span id="l00537"></span><span class="lineno"> 537</span> slideAnim.to =
0;

</div>

<div class="line">

<span id="l00538"></span><span class="lineno"> 538</span>
slideAnim.restart();

</div>

<div class="line">

<span id="l00539"></span><span class="lineno"> 539</span> }

</div>

<div class="line">

<span id="l00540"></span><span class="lineno"> 540</span>

</div>

<div class="line">

<span id="l00541"></span><span class="lineno"> 541</span>
Keys.onBacktabPressed: (event) =\> {

</div>

<div class="line">

<span id="l00542"></span><span class="lineno"> 542</span>
<span class="keywordflow">if</span> (tabbedFromDelegate) {

</div>

<div class="line">

<span id="l00543"></span><span class="lineno"> 543</span>
listItem.forceActiveFocus(Qt.BacktabFocusReason)

</div>

<div class="line">

<span id="l00544"></span><span class="lineno"> 544</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00545"></span><span class="lineno"> 545</span>
<span class="keyword">event</span>.accepted =
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00546"></span><span class="lineno"> 546</span> }

</div>

<div class="line">

<span id="l00547"></span><span class="lineno"> 547</span> }

</div>

<div class="line">

<span id="l00548"></span><span class="lineno"> 548</span>

</div>

<div class="line">

<span id="l00549"></span><span class="lineno"> 549</span>
Keys.onPressed: (event) =\> {

</div>

<div class="line">

<span id="l00550"></span><span class="lineno"> 550</span>
<span class="keywordflow">if</span> ((Application.layoutDirection ==
Qt.LeftToRight && event.key == Qt.Key_Left) \|\|

</div>

<div class="line">

<span id="l00551"></span><span class="lineno"> 551</span>
(Application.layoutDirection == Qt.RightToLeft && event.key ==
Qt.Key_Right)) {

</div>

<div class="line">

<span id="l00552"></span><span class="lineno"> 552</span>
<span class="keywordflow">for</span> (var target = index -1; target\>=0;
target--) {

</div>

<div class="line">

<span id="l00553"></span><span class="lineno"> 553</span>
<span class="keywordflow">if</span> (target == -1 \|\|
actionsLayout.children\[target\].visible) {

</div>

<div class="line">

<span id="l00554"></span><span class="lineno"> 554</span>
<span class="keywordflow">break</span>

</div>

<div class="line">

<span id="l00555"></span><span class="lineno"> 555</span> }

</div>

<div class="line">

<span id="l00556"></span><span class="lineno"> 556</span> }

</div>

<div class="line">

<span id="l00557"></span><span class="lineno"> 557</span>
<span class="keywordflow">if</span> (target == -1) {

</div>

<div class="line">

<span id="l00558"></span><span class="lineno"> 558</span>
listItem.forceActiveFocus(Qt.BacktabFocusReason)

</div>

<div class="line">

<span id="l00559"></span><span class="lineno"> 559</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00560"></span><span class="lineno"> 560</span>
actionsLayout.children\[target\].tabbedFromDelegate = tabbedFromDelegate

</div>

<div class="line">

<span id="l00561"></span><span class="lineno"> 561</span>
actionsLayout.children\[target\].forceActiveFocus(Qt.TabFocusReason)

</div>

<div class="line">

<span id="l00562"></span><span class="lineno"> 562</span> }

</div>

<div class="line">

<span id="l00563"></span><span class="lineno"> 563</span>
<span class="keyword">event</span>.accepted =
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00564"></span><span class="lineno"> 564</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> ((Application.layoutDirection ==
Qt.LeftToRight && event.key == Qt.Key_Right) \|\|

</div>

<div class="line">

<span id="l00565"></span><span class="lineno"> 565</span>
(Application.layoutDirection == Qt.RightToLeft && event.key ==
Qt.Key_Left)) {

</div>

<div class="line">

<span id="l00566"></span><span class="lineno"> 566</span> var
found=<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00567"></span><span class="lineno"> 567</span>
<span class="keywordflow">for</span> (var target = index +1;
target\<actionsRep.count; target++) {

</div>

<div class="line">

<span id="l00568"></span><span class="lineno"> 568</span>
<span class="keywordflow">if</span>
(actionsLayout.children\[target\].visible) {

</div>

<div class="line">

<span id="l00569"></span><span class="lineno"> 569</span>
<span class="keywordflow">break</span>

</div>

<div class="line">

<span id="l00570"></span><span class="lineno"> 570</span> }

</div>

<div class="line">

<span id="l00571"></span><span class="lineno"> 571</span> }

</div>

<div class="line">

<span id="l00572"></span><span class="lineno"> 572</span>
<span class="keywordflow">if</span> (target \< (actionsRep.count)) {

</div>

<div class="line">

<span id="l00573"></span><span class="lineno"> 573</span>
actionsLayout.children\[target\].tabbedFromDelegate = tabbedFromDelegate

</div>

<div class="line">

<span id="l00574"></span><span class="lineno"> 574</span>
actionsLayout.children\[target\].forceActiveFocus(Qt.TabFocusReason)

</div>

<div class="line">

<span id="l00575"></span><span class="lineno"> 575</span>
<span class="keyword">event</span>.accepted =
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00576"></span><span class="lineno"> 576</span> }

</div>

<div class="line">

<span id="l00577"></span><span class="lineno"> 577</span> }

</div>

<div class="line">

<span id="l00578"></span><span class="lineno"> 578</span> }

</div>

<div class="line">

<span id="l00579"></span><span class="lineno"> 579</span>

</div>

<div class="line">

<span id="l00580"></span><span class="lineno"> 580</span>
Keys.onUpPressed: (event) =\> {

</div>

<div class="line">

<span id="l00581"></span><span class="lineno"> 581</span>
<span class="keywordflow">if</span> (listItem.listView &&
actionsLayout.indexInListView \>= 0) {

</div>

<div class="line">

<span id="l00582"></span><span class="lineno"> 582</span>
listItem.listView.currentIndex = actionsLayout.indexInListView

</div>

<div class="line">

<span id="l00583"></span><span class="lineno"> 583</span> }

</div>

<div class="line">

<span id="l00584"></span><span class="lineno"> 584</span>
<span class="keyword">event</span>.accepted =
<span class="keyword">false</span> <span class="comment">// pass to
ListView</span>

</div>

<div class="line">

<span id="l00585"></span><span class="lineno"> 585</span> }

</div>

<div class="line">

<span id="l00586"></span><span class="lineno"> 586</span>

</div>

<div class="line">

<span id="l00587"></span><span class="lineno"> 587</span>
Keys.onDownPressed: (event) =\> {

</div>

<div class="line">

<span id="l00588"></span><span class="lineno"> 588</span>
<span class="keywordflow">if</span> (listItem.listView &&
actionsLayout.indexInListView \>= 0) {

</div>

<div class="line">

<span id="l00589"></span><span class="lineno"> 589</span>
listItem.listView.currentIndex = actionsLayout.indexInListView

</div>

<div class="line">

<span id="l00590"></span><span class="lineno"> 590</span> }

</div>

<div class="line">

<span id="l00591"></span><span class="lineno"> 591</span>
<span class="keyword">event</span>.accepted =
<span class="keyword">false</span> <span class="comment">// pass to
ListView</span>

</div>

<div class="line">

<span id="l00592"></span><span class="lineno"> 592</span> }

</div>

<div class="line">

<span id="l00593"></span><span class="lineno"> 593</span>

</div>

<div class="line">

<span id="l00594"></span><span class="lineno"> 594</span>
onActiveFocusChanged: {

</div>

<div class="line">

<span id="l00595"></span><span class="lineno"> 595</span>
<span class="keywordflow">if</span> (focus && listItem.listView) {

</div>

<div class="line">

<span id="l00596"></span><span class="lineno"> 596</span>
listItem.listView.positionViewAtIndex(actionsLayout.indexInListView,
ListView.Contain)

</div>

<div class="line">

<span id="l00597"></span><span class="lineno"> 597</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (!focus) {

</div>

<div class="line">

<span id="l00598"></span><span class="lineno"> 598</span>
tabbedFromDelegate = <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00599"></span><span class="lineno"> 599</span> }

</div>

<div class="line">

<span id="l00600"></span><span class="lineno"> 600</span> }

</div>

<div class="line">

<span id="l00601"></span><span class="lineno"> 601</span>

</div>

<div class="line">

<span id="l00602"></span><span class="lineno"> 602</span>
Accessible.name: text

</div>

<div class="line">

<span id="l00603"></span><span class="lineno"> 603</span>
Accessible.description: (action as KC.Action)?.tooltip ??
<span class="stringliteral">""</span>

</div>

<div class="line">

<span id="l00604"></span><span class="lineno"> 604</span> }

</div>

<div class="line">

<span id="l00605"></span><span class="lineno"> 605</span> }

</div>

<div class="line">

<span id="l00606"></span><span class="lineno"> 606</span> }

</div>

<div class="line">

<span id="l00607"></span><span class="lineno"> 607</span>

</div>

<div class="line">

<span id="l00608"></span><span class="lineno"> 608</span> swipe {

</div>

<div class="line">

<span id="l00609"></span><span class="lineno"> 609</span> enabled:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00610"></span><span class="lineno"> 610</span> right:
listItem.alwaysVisibleActions \|\| listItem.mirrored \|\|
!Platform.Settings.tabletMode ? null : actionsBackgroundDelegate

</div>

<div class="line">

<span id="l00611"></span><span class="lineno"> 611</span> left:
listItem.alwaysVisibleActions \|\| listItem.mirrored &&
Platform.Settings.tabletMode ? actionsBackgroundDelegate : null

</div>

<div class="line">

<span id="l00612"></span><span class="lineno"> 612</span> }

</div>

<div class="line">

<span id="l00613"></span><span class="lineno"> 613</span>
NumberAnimation {

</div>

<div class="line">

<span id="l00614"></span><span class="lineno"> 614</span> id: slideAnim

</div>

<div class="line">

<span id="l00615"></span><span class="lineno"> 615</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00616"></span><span class="lineno"> 616</span> easing.type:
Easing.InOutQuad

</div>

<div class="line">

<span id="l00617"></span><span class="lineno"> 617</span> target:
listItem.swipe

</div>

<div class="line">

<span id="l00618"></span><span class="lineno"> 618</span> property:
<span class="stringliteral">"position"</span>

</div>

<div class="line">

<span id="l00619"></span><span class="lineno"> 619</span> from:
listItem.swipe.position

</div>

<div class="line">

<span id="l00620"></span><span class="lineno"> 620</span> }

</div>

<div class="line">

<span id="l00621"></span><span class="lineno">
621</span><span class="comment">//END items</span>

</div>

<div class="line">

<span id="l00622"></span><span class="lineno"> 622</span>

</div>

<div class="line">

<span id="l00623"></span><span class="lineno"> 623</span>
Component.onCompleted: {

</div>

<div class="line">

<span id="l00624"></span><span class="lineno"> 624</span> listView: {

</div>

<div class="line">

<span id="l00625"></span><span class="lineno"> 625</span>
<span class="keywordflow">for</span> (var targetItem = listItem;
(targetItem.ListView.view === null); targetItem = targetItem.parent) {

</div>

<div class="line">

<span id="l00626"></span><span class="lineno"> 626</span> }

</div>

<div class="line">

<span id="l00627"></span><span class="lineno"> 627</span> listView =
targetItem.ListView.view

</div>

<div class="line">

<span id="l00628"></span><span class="lineno"> 628</span> }

</div>

<div class="line">

<span id="l00629"></span><span class="lineno"> 629</span> }

</div>

<div class="line">

<span id="l00630"></span><span class="lineno"> 630</span>}

</div>

<div id="aclassAction_html" class="ttc">

<div class="ttname">

[Action](classAction.html)

</div>

<div class="ttdoc">

An item that represents an abstract Action.

</div>

<div class="ttdef">

**Definition** [Action.qml:21](Action_8qml_source.html#l00021)

</div>

</div>

<div id="aclassSwipeListItem_html_a3531adb89e74fd0ed5dd10686dd68348"
class="ttc">

<div class="ttname">

[SwipeListItem::textColor](classSwipeListItem.html#a3531adb89e74fd0ed5dd10686dd68348)

</div>

<div class="ttdeci">

color textColor

</div>

<div class="ttdoc">

This property holds the color of the text in the item.

</div>

<div class="ttdef">

**Definition** [SwipeListItem.qml:133](#l00133)

</div>

</div>

<div id="aclassSwipeListItem_html_a37b7f388b05041a7f97447453cc2662b"
class="ttc">

<div class="ttname">

[SwipeListItem::supportsMouseEvents](classSwipeListItem.html#a37b7f388b05041a7f97447453cc2662b)

</div>

<div class="ttdeci">

alias supportsMouseEvents

</div>

<div class="ttdoc">

This property sets whether the item should emit signals related to mouse
interaction.

</div>

<div class="ttdef">

**Definition** [SwipeListItem.qml:60](#l00060)

</div>

</div>

<div id="aclassSwipeListItem_html_a43a92e7fc279441640c2f066edd71cfb"
class="ttc">

<div class="ttname">

[SwipeListItem::separatorVisible](classSwipeListItem.html#a43a92e7fc279441640c2f066edd71cfb)

</div>

<div class="ttdeci">

bool separatorVisible

</div>

<div class="ttdoc">

This property sets whether the separator is visible.

</div>

<div class="ttdef">

**Definition** [SwipeListItem.qml:98](#l00098)

</div>

</div>

<div id="aclassSwipeListItem_html_a48274a42ac9f2f5b73dcf89beca1ad78"
class="ttc">

<div class="ttname">

[SwipeListItem::activeBackgroundColor](classSwipeListItem.html#a48274a42ac9f2f5b73dcf89beca1ad78)

</div>

<div class="ttdeci">

color activeBackgroundColor

</div>

<div class="ttdoc">

This property holds the color of the background when the item is pressed
or selected.

</div>

<div class="ttdef">

**Definition** [SwipeListItem.qml:123](#l00123)

</div>

</div>

<div id="aclassSwipeListItem_html_a703b86c14a5cb647e86a95db9e981a1d"
class="ttc">

<div class="ttname">

[SwipeListItem::alwaysVisibleActions](classSwipeListItem.html#a703b86c14a5cb647e86a95db9e981a1d)

</div>

<div class="ttdeci">

bool alwaysVisibleActions

</div>

<div class="ttdoc">

This property sets whether actions behind this SwipeListItem will always
be visible.

</div>

<div class="ttdef">

**Definition** [SwipeListItem.qml:160](#l00160)

</div>

</div>

<div id="aclassSwipeListItem_html_a7363176f6d6dbc0bfd5de65c7e48c957"
class="ttc">

<div class="ttname">

[SwipeListItem::activeTextColor](classSwipeListItem.html#a7363176f6d6dbc0bfd5de65c7e48c957)

</div>

<div class="ttdeci">

color activeTextColor

</div>

<div class="ttdoc">

This property holds the color of the text when the item is pressed or
selected.

</div>

<div class="ttdef">

**Definition** [SwipeListItem.qml:143](#l00143)

</div>

</div>

<div id="aclassSwipeListItem_html_a7d6f020fcd00aae5049fd71db33eabf8"
class="ttc">

<div class="ttname">

[SwipeListItem::alternatingBackground](classSwipeListItem.html#a7d6f020fcd00aae5049fd71db33eabf8)

</div>

<div class="ttdeci">

bool alternatingBackground

</div>

<div class="ttdoc">

This property sets whether instances of this list item will alternate
between two colors,...

</div>

<div class="ttdef">

**Definition** [SwipeListItem.qml:80](#l00080)

</div>

</div>

<div id="aclassSwipeListItem_html_a983190e9bef65bcbecf1207823b44510"
class="ttc">

<div class="ttname">

[SwipeListItem::alternateBackgroundColor](classSwipeListItem.html#a983190e9bef65bcbecf1207823b44510)

</div>

<div class="ttdeci">

color alternateBackgroundColor

</div>

<div class="ttdoc">

This property holds the background color to be used when background
alternating is enabled.

</div>

<div class="ttdef">

**Definition** [SwipeListItem.qml:115](#l00115)

</div>

</div>

<div id="aclassSwipeListItem_html_aa9fde4251a11f44a4016be4bce526897"
class="ttc">

<div class="ttname">

[SwipeListItem::containsMouse](classSwipeListItem.html#aa9fde4251a11f44a4016be4bce526897)

</div>

<div class="ttdeci">

alias containsMouse

</div>

<div class="ttdoc">

This property tells whether the cursor is currently hovering over the
item.

</div>

<div class="ttdef">

**Definition** [SwipeListItem.qml:71](#l00071)

</div>

</div>

<div id="aclassSwipeListItem_html_aba1e5864e0701515826b8e2c09383a6d"
class="ttc">

<div class="ttname">

[SwipeListItem::backgroundColor](classSwipeListItem.html#aba1e5864e0701515826b8e2c09383a6d)

</div>

<div class="ttdeci">

color backgroundColor

</div>

<div class="ttdoc">

This property holds the background color of the list item.

</div>

<div class="ttdef">

**Definition** [SwipeListItem.qml:106](#l00106)

</div>

</div>

<div id="aclassSwipeListItem_html_abc462ae6b17859e8de545a4a2cf3b140"
class="ttc">

<div class="ttname">

[SwipeListItem::overlayWidth](classSwipeListItem.html#abc462ae6b17859e8de545a4a2cf3b140)

</div>

<div class="ttdeci">

alias overlayWidth

</div>

<div class="ttdoc">

This property holds the width of the overlay.

</div>

<div class="ttdef">

**Definition** [SwipeListItem.qml:176](#l00176)

</div>

</div>

<div id="aclassSwipeListItem_html_aca85f70b4eced5ac888052cd33c00474"
class="ttc">

<div class="ttname">

[SwipeListItem::sectionDelegate](classSwipeListItem.html#aca85f70b4eced5ac888052cd33c00474)

</div>

<div class="ttdeci">

bool sectionDelegate

</div>

<div class="ttdoc">

This property sets whether this item is a section delegate.

</div>

<div class="ttdef">

**Definition** [SwipeListItem.qml:90](#l00090)

</div>

</div>

<div id="aclassSwipeListItem_html_ad392ab913f6a07ce275c66c0ccf60f72"
class="ttc">

<div class="ttname">

[SwipeListItem::actionsVisible](classSwipeListItem.html#ad392ab913f6a07ce275c66c0ccf60f72)

</div>

<div class="ttdeci">

bool actionsVisible

</div>

<div class="ttdoc">

This property tells whether actions are visible and interactive.

</div>

<div class="ttdef">

**Definition** [SwipeListItem.qml:153](#l00153)

</div>

</div>

<div id="aclassSwipeListItem_html_af843519b91a3b1919a9784a61e427bf5"
class="ttc">

<div class="ttname">

[SwipeListItem::actions](classSwipeListItem.html#af843519b91a3b1919a9784a61e427bf5)

</div>

<div class="ttdeci">

listTAction actions

</div>

<div class="ttdoc">

This property holds actions of the list item.

</div>

<div class="ttdef">

**Definition** [SwipeListItem.qml:167](#l00167)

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
