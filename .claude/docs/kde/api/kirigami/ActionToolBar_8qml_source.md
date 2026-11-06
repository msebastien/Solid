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

ActionToolBar.qml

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
QtQuick.Layouts

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
QtQuick.Controls as QQC2

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>import
QtQuick.Templates as T

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>import
org.kde.kirigami.controls as KC

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>import
org.kde.kirigami.layouts as KL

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
19</span><span class="comment"> \qmltype ActionToolBar</span>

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
22</span><span class="comment"> \brief A toolbar built from a list of
actions.</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> Creates a toolbar out of a list of \l
actions. Each item is a</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> QtQuick.Controls.ToolButton by default,
but this can be overridden by setting</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> the Action.displayComponent property on
that item's Action.</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> The default behavior of ActionToolBar is
to display as many items as possible,</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> placing the ones that don't fit into an
overflow menu. You can control this</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> behavior by setting the displayHint
property on an item's Action. For example,</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> when setting the DisplayHint.KeepVisible
display hint, ActionToolBar will try</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> to keep that action's item in view as
long as possible, transforming it into</span>

</div>

<div id="foldopen00033" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00033"></span><span class="lineno">
<a href="classActionToolBar.html" class="line">33</a></span><span class="comment">
an icon-only button if a button with an icon and text doesn't
fit.</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> \since 2.5</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>QQC2.Control {

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span> id: root

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment">//BEGIN
properties</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> \qmlproperty list\<Action\>
ActionToolBar::actions</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> \brief This property holds a list of
visible actions.</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
<a href="classActionToolBar.html#a041569018dd77c16c375b2ec80492cf4"
class="line">45</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> The ActionToolBar will try to display as
many actions as possible.</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> The ones that don't fit will go into an
overflow menu.</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> readonly
<span class="keyword">property</span> alias
<a href="classActionToolBar.html#a041569018dd77c16c375b2ec80492cf4"
class="code hl_property">actions</a>: layout.actions

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
<a href="classActionToolBar.html#a1a524cb4be525dfb9b4fa0a4c0164513"
class="line">52</a></span><span class="comment"> This property holds
whether the buttons will have a flat/ToolButton style</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> appearance.</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> default: \c true</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classActionToolBar.html#a1a524cb4be525dfb9b4fa0a4c0164513"
class="code hl_property">flat</a>: <span class="keyword">true</span>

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
60</span><span class="comment"> This property determines how the icon
and text are displayed within the button.</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> Permitted values are:</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> \list</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> \li Button.IconOnly</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> \li Button.TextOnly</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> \li Button.TextBesideIcon</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> \li Button.TextUnderIcon</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
<a href="classActionToolBar.html#a45a71980ded22aca2681c689577d1a51"
class="line">68</a></span><span class="comment"> \endlist</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> default: \c
Controls.Button.TextBesideIcon</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> \sa AbstractButton</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>
<span class="keyword">property</span>
<span class="keywordtype">int</span>
<a href="classActionToolBar.html#a45a71980ded22aca2681c689577d1a51"
class="code hl_property">display</a>: QQC2.Button.TextBesideIcon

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
77</span><span class="comment"> \qmlproperty Qt::Alignment
ActionToolBar::alignment</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"> \brief This property holds the alignment
of the buttons.</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> When there is more space available than
required by the visible delegates,</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> we need to determine how to place the
delegates.</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
<a href="classActionToolBar.html#a23223477cf053d3a31d1a36bfb687b9d"
class="line">84</a></span><span class="comment"> When there is more
space available than required by the visible action delegates,</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> we need to determine where to position
them.</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> default: \c Qt.AlignLeft</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"> \sa Qt::AlignmentFlag</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>
<span class="keyword">property</span> alias
<a href="classActionToolBar.html#a23223477cf053d3a31d1a36bfb687b9d"
class="code hl_property">alignment</a>: layout.alignment

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> \brief This property holds the position
of the toolbar.</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"> If this ActionToolBar is the contentItem
of a QQC2 ToolBar, the position</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"> is automatically bound to the ToolBar's
position.</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
<a href="classActionToolBar.html#a609fa026f202ac3e0181813c4f67abb3"
class="line">99</a></span><span class="comment"> Permitted values
are:</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> \list</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> \li ToolBar.Header: The toolbar is at
the top, as a window or page header.</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> \li ToolBar.Footer: The toolbar is at
the bottom, as a window or page footer.</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"> \endlist</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="comment"> default: \c QQC2.ToolBar.Header</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
<span class="keyword">property</span>
<span class="keywordtype">int</span>
<a href="classActionToolBar.html#a609fa026f202ac3e0181813c4f67abb3"
class="code hl_property">position</a>: (parent as
T.ToolBar)?.<a href="classActionToolBar.html#a609fa026f202ac3e0181813c4f67abb3"
class="code hl_property">position</a> ?? QQC2.ToolBar.Header

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"> \qmlproperty int
ActionToolBar::maximumContentWidth</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
<a href="classActionToolBar.html#aee4c5fe469d9a48ec9d60a43cfe0f8f3"
class="line">112</a></span><span class="comment"> \brief This property
holds the maximum width of the content.</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"> If the ActionToolBar's width is larger
than this value, empty space will</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"> be added on the sides, according to the
Alignment property.</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"> The value of this property is derived
from the ActionToolBar's actions and</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"> their properties.</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
<a href="classActionToolBar.html#adacb661cce32c4284235b1d2a62cbdc8"
class="line">120</a></span> readonly property alias
<a href="classActionToolBar.html#aee4c5fe469d9a48ec9d60a43cfe0f8f3"
class="code hl_property">maximumContentWidth</a>: layout.implicitWidth

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="comment"> This property holds the name of the
icon to use for the overflow menu button.</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="comment"> default: \c overflow-menu</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
<a href="classActionToolBar.html#a25dc0c17d5ef2fe93acfe6a0ddb17643"
class="line">126</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="comment"> \since 5.65</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span> property
string
<a href="classActionToolBar.html#adacb661cce32c4284235b1d2a62cbdc8"
class="code hl_property">overflowIconName</a>:
<span class="stringliteral">"overflow-menu"</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="comment"> \qmlproperty int
ActionToolbar::visibleWidth</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"> This property holds the combined width
of all visible delegates.</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
134</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span> readonly
property alias
<a href="classActionToolBar.html#a25dc0c17d5ef2fe93acfe6a0ddb17643"
class="code hl_property">visibleWidth</a>:
layout.<a href="classActionToolBar.html#a25dc0c17d5ef2fe93acfe6a0ddb17643"
class="code hl_property">visibleWidth</a>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
136</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="comment"> \qmlproperty enumeration
ActionToolBar::heightMode</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
139</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
140</span><span class="comment"> \brief This property determines how to
handle items that do not match</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
141</span><span class="comment"> the ActionToolBar's height.</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
<a href="classActionToolBar.html#ac31dec99b63fabb23ef0a1a24540ce06"
class="line">142</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
143</span><span class="comment"> Permitted values are:</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
144</span><span class="comment"> \list</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="comment"> \li HeightMode.AlwaysCenter</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="comment"> \li HeightMode.AlwaysFill</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="comment"> \li HeightMode.ConstrainIfLarger</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
148</span><span class="comment"> \endlist</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
149</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
150</span><span class="comment"> default: \c
HeightMode::ConstrainIfLarger</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno">
151</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span> property alias
<a href="classActionToolBar.html#ac31dec99b63fabb23ef0a1a24540ce06"
class="code hl_property">heightMode</a>:
layout.<a href="classActionToolBar.html#ac31dec99b63fabb23ef0a1a24540ce06"
class="code hl_property">heightMode</a>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno">
153</span><span class="comment">//END properties</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>
implicitHeight: layout.implicitHeight + bottomPadding + topPadding

</div>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span> implicitWidth:
layout.implicitWidth + leftPadding + rightPadding

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>
Layout.minimumWidth: layout.minimumWidth

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>
Layout.preferredWidth: 0

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>
Layout.fillWidth: true

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span> leftPadding: 0

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span> rightPadding:
0

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span> topPadding: 0

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span> bottomPadding:
0

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span> contentItem:
KL.<a href="classToolBarLayout.html"
class="code hl_class">ToolBarLayout</a> {

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span> id: layout

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span> spacing:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>
layoutDirection: root.mirrored ? Qt.RightToLeft : Qt.LeftToRight

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span> fullDelegate:
P.PrivateActionToolButton {

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>
<a href="classActionToolBar.html#a1a524cb4be525dfb9b4fa0a4c0164513"
class="code hl_property">flat</a>:
root.<a href="classActionToolBar.html#a1a524cb4be525dfb9b4fa0a4c0164513"
class="code hl_property">flat</a>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>
<a href="classActionToolBar.html#a45a71980ded22aca2681c689577d1a51"
class="code hl_property">display</a>:
root.<a href="classActionToolBar.html#a45a71980ded22aca2681c689577d1a51"
class="code hl_property">display</a>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span>
<a href="classActionToolBar.html#a609fa026f202ac3e0181813c4f67abb3"
class="code hl_property">position</a>:
root.<a href="classActionToolBar.html#a609fa026f202ac3e0181813c4f67abb3"
class="code hl_property">position</a>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span> action:
KL.<a href="classToolBarLayout.html"
class="code hl_class">ToolBarLayout</a>.action as T.Action

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span> }

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span>

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span> iconDelegate:
P.PrivateActionToolButton {

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span>
<a href="classActionToolBar.html#a1a524cb4be525dfb9b4fa0a4c0164513"
class="code hl_property">flat</a>:
root.<a href="classActionToolBar.html#a1a524cb4be525dfb9b4fa0a4c0164513"
class="code hl_property">flat</a>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>
<a href="classActionToolBar.html#a45a71980ded22aca2681c689577d1a51"
class="code hl_property">display</a>: QQC2.Button.IconOnly

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>
<a href="classActionToolBar.html#a609fa026f202ac3e0181813c4f67abb3"
class="code hl_property">position</a>:
root.<a href="classActionToolBar.html#a609fa026f202ac3e0181813c4f67abb3"
class="code hl_property">position</a>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span> action:
KL.<a href="classToolBarLayout.html"
class="code hl_class">ToolBarLayout</a>.action as T.Action

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span>

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span> showMenuArrow:
false

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span> menuActions: {

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span>
<span class="keyword">const</span> kAction = action as KC.Action

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span>
<span class="keywordflow">if</span> (kAction?.displayComponent) {

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span>
<span class="keywordflow">return</span> \[action\]

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span> }

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span>
<span class="keywordflow">if</span> (kAction) {

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>
<span class="keywordflow">return</span> kAction.children;

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span> }

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span>
<span class="keywordflow">return</span> \[\]

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span> }

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span> }

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span>
separatorDelegate: QQC2.ToolSeparator {}

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span> moreButton:
P.PrivateActionToolButton {

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span> flat:
root.flat

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span>
Accessible.role: Accessible.ButtonMenu

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span> position:
root.position

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span>

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span> action:
KC.Action {

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span> tooltip:
qsTr(<span class="stringliteral">"More Actions"</span>)

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span> icon.name:
root.overflowIconName

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span> displayHint:
KL.<a href="classDisplayHint.html" class="code hl_class">DisplayHint</a>.IconOnly
\|
KL.<a href="classDisplayHint.html" class="code hl_class">DisplayHint</a>.HideChildIndicator

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span> }

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span>

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span>
Accessible.name: (action as
KC.<a href="classAction.html" class="code hl_class">Action</a>).tooltip

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span>

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span> menuActions:
root.actions

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span>

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span> menuComponent:
P.ActionsMenu {

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span> x:
root.position === QQC2.ToolBar.Footer ? parent.width - width : 0

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span> y:
root.position === QQC2.ToolBar.Footer ? -height : 0

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>
submenuComponent: P.ActionsMenu {

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span> id:
actionsMenu

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span>

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span> Binding {

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span> target:
actionsMenu.parentItem

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span> property:
<span class="stringliteral">"visible"</span>

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span> value:
layout.hiddenActions.includes(actionsMenu.parentAction)

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span> &&
((actionsMenu.parentAction as KC.Action)?.visible ??
<span class="keyword">true</span>)

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span> restoreMode:
Binding.RestoreBinding

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span> }

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span>

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span> Binding {

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span> target:
actionsMenu.parentItem

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span> property:
<span class="stringliteral">"autoExclusive"</span>

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span> value: (action
as
KC.<a href="classAction.html" class="code hl_class">Action</a>)?.autoExclusive
?? false

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span> restoreMode:
Binding.RestoreBinding

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span> }

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span> }

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span>

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span> itemDelegate:
P.ActionMenuItem {

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span> visible:
layout.hiddenActions.includes(action)

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span> && ((action as
KC.<a href="classAction.html" class="code hl_class">Action</a>)?.visible
?? true)

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span> autoExclusive:
(action as
KC.<a href="classAction.html" class="code hl_class">Action</a>).autoExclusive
?? false

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span> }

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span>

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>
loaderDelegate: Loader {

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span> property
T.<a href="classAction.html" class="code hl_class">Action</a> action

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span> height:
visible ? implicitHeight : 0

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span> visible:
layout.hiddenActions.includes(action)

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span> && ((action as
KC.<a href="classAction.html" class="code hl_class">Action</a>)?.visible
?? true)

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span> }

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span>

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span>
separatorDelegate: QQC2.MenuSeparator {

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span> property
T.<a href="classAction.html" class="code hl_class">Action</a> action

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span> visible:
layout.hiddenActions.includes(action)

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span> && ((action as
KC.<a href="classAction.html" class="code hl_class">Action</a>)?.visible
?? true)

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span> }

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span> }

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span> }

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span> }

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span>}

</div>

<div id="aclassActionToolBar_html_a041569018dd77c16c375b2ec80492cf4"
class="ttc">

<div class="ttname">

[ActionToolBar::actions](classActionToolBar.html#a041569018dd77c16c375b2ec80492cf4)

</div>

<div class="ttdeci">

alias actions

</div>

<div class="ttdoc">

This property holds a list of visible actions.

</div>

<div class="ttdef">

**Definition** [ActionToolBar.qml:45](#l00045)

</div>

</div>

<div id="aclassActionToolBar_html_a1a524cb4be525dfb9b4fa0a4c0164513"
class="ttc">

<div class="ttname">

[ActionToolBar::flat](classActionToolBar.html#a1a524cb4be525dfb9b4fa0a4c0164513)

</div>

<div class="ttdeci">

bool flat

</div>

<div class="ttdef">

**Definition** [ActionToolBar.qml:52](#l00052)

</div>

</div>

<div id="aclassActionToolBar_html_a23223477cf053d3a31d1a36bfb687b9d"
class="ttc">

<div class="ttname">

[ActionToolBar::alignment](classActionToolBar.html#a23223477cf053d3a31d1a36bfb687b9d)

</div>

<div class="ttdeci">

alias alignment

</div>

<div class="ttdoc">

This property holds the alignment of the buttons.

</div>

<div class="ttdef">

**Definition** [ActionToolBar.qml:84](#l00084)

</div>

</div>

<div id="aclassActionToolBar_html_a25dc0c17d5ef2fe93acfe6a0ddb17643"
class="ttc">

<div class="ttname">

[ActionToolBar::visibleWidth](classActionToolBar.html#a25dc0c17d5ef2fe93acfe6a0ddb17643)

</div>

<div class="ttdeci">

alias visibleWidth

</div>

<div class="ttdef">

**Definition** [ActionToolBar.qml:126](#l00126)

</div>

</div>

<div id="aclassActionToolBar_html_a45a71980ded22aca2681c689577d1a51"
class="ttc">

<div class="ttname">

[ActionToolBar::display](classActionToolBar.html#a45a71980ded22aca2681c689577d1a51)

</div>

<div class="ttdeci">

int display

</div>

<div class="ttdef">

**Definition** [ActionToolBar.qml:68](#l00068)

</div>

</div>

<div id="aclassActionToolBar_html_a609fa026f202ac3e0181813c4f67abb3"
class="ttc">

<div class="ttname">

[ActionToolBar::position](classActionToolBar.html#a609fa026f202ac3e0181813c4f67abb3)

</div>

<div class="ttdeci">

int position

</div>

<div class="ttdoc">

This property holds the position of the toolbar.

</div>

<div class="ttdef">

**Definition** [ActionToolBar.qml:99](#l00099)

</div>

</div>

<div id="aclassActionToolBar_html_ac31dec99b63fabb23ef0a1a24540ce06"
class="ttc">

<div class="ttname">

[ActionToolBar::heightMode](classActionToolBar.html#ac31dec99b63fabb23ef0a1a24540ce06)

</div>

<div class="ttdeci">

alias heightMode

</div>

<div class="ttdoc">

This property determines how to handle items that do not match the
ActionToolBar's height.

</div>

<div class="ttdef">

**Definition** [ActionToolBar.qml:142](#l00142)

</div>

</div>

<div id="aclassActionToolBar_html_adacb661cce32c4284235b1d2a62cbdc8"
class="ttc">

<div class="ttname">

[ActionToolBar::overflowIconName](classActionToolBar.html#adacb661cce32c4284235b1d2a62cbdc8)

</div>

<div class="ttdeci">

string overflowIconName

</div>

<div class="ttdef">

**Definition** [ActionToolBar.qml:120](#l00120)

</div>

</div>

<div id="aclassActionToolBar_html_aee4c5fe469d9a48ec9d60a43cfe0f8f3"
class="ttc">

<div class="ttname">

[ActionToolBar::maximumContentWidth](classActionToolBar.html#aee4c5fe469d9a48ec9d60a43cfe0f8f3)

</div>

<div class="ttdeci">

alias maximumContentWidth

</div>

<div class="ttdoc">

This property holds the maximum width of the content.

</div>

<div class="ttdef">

**Definition** [ActionToolBar.qml:112](#l00112)

</div>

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

<div id="aclassDisplayHint_html" class="ttc">

<div class="ttname">

[DisplayHint](classDisplayHint.html)

</div>

<div class="ttdoc">

Hints for implementations using Actions indicating preferences about how
to display the action.

</div>

<div class="ttdef">

**Definition** [displayhint.h:31](displayhint_8h_source.html#l00030)

</div>

</div>

<div id="aclassToolBarLayout_html" class="ttc">

<div class="ttname">

[ToolBarLayout](classToolBarLayout.html)

</div>

<div class="ttdoc">

An item that creates delegates for actions and lays them out in a row.

</div>

<div class="ttdef">

**Definition** [toolbarlayout.h:47](toolbarlayout_8h_source.html#l00046)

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
