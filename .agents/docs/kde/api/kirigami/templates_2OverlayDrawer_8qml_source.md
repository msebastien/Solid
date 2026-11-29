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

templates/OverlayDrawer.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2012 Marco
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
QtQuick.Templates as T

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>import
QtQuick.Controls as QQC2

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
org.kde.kirigami as Kirigami

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>import "private"
as KTP

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> \qmltype OverlayDrawer</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \inherits Drawer</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \brief A Drawer used to expose
additional UI elements needed for</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> small secondary tasks for which the main
UI elements are not needed.</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> For example in Okular Mobile, an Overlay
Drawer is used to display</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> thumbnails of all pages within a
document along with a search field.</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> This is used for the distinct task of
navigating to another page.</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>T.Drawer {

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> id: root

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment">//BEGIN
properties</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
<a href="classOverlayDrawer.html#a212a7b7c6b6158761ea2f2a05d59e484"
class="line">32</a></span><span class="comment"> \brief This property
tells whether the drawer is open and visible.</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> default: \c false</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classOverlayDrawer.html#a212a7b7c6b6158761ea2f2a05d59e484"
class="code hl_property">drawerOpen</a>: !modal

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> \brief This property tells whether the
drawer is in a state between open</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> and closed.</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> The drawer is visible but not completely
open. This is usually the case when</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
<a href="classOverlayDrawer.html#a195782e13e1c66874bb9d93af35de02b"
class="line">43</a></span><span class="comment"> the user is dragging
the drawer from a screen edge, so the user is "peeking"</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> at what's in the drawer.</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> default: \c false</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
<a href="classOverlayDrawer.html#a71077985397be36df5bfcee5e8234d99"
class="line">48</a></span> <span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classOverlayDrawer.html#a195782e13e1c66874bb9d93af35de02b"
class="code hl_property">peeking</a>: <span class="keyword">false</span>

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
51</span><span class="comment"> \brief This property tells whether the
drawer is currently opening or closing itself.</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span> readonly
<span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classOverlayDrawer.html#a71077985397be36df5bfcee5e8234d99"
class="code hl_property">animating</a> : enterAnimation.animating \|\|
exitAnimation.animating \|\| positionResetAnim.running

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> \brief This property holds whether the
drawer can be collapsed to a</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> very thin, usually icon only
sidebar.</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
<a href="classOverlayDrawer.html#a8f5e0e3f85184ff43b050c593a69ea51"
class="line">58</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> Only modal drawers are collapsible.
Collapsible is not supported in</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> the mobile mode.</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> \since 2.5</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classOverlayDrawer.html#a8f5e0e3f85184ff43b050c593a69ea51"
class="code hl_property">collapsible</a>:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> \brief This property tells whether the
drawer is collapsed to a</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> very thin sidebar, usually icon
only.</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> When true, the drawer will be collapsed
to a very thin sidebar,</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> usually icon only.</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> Only collapsible drawers can be
collapsed.</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
<a href="classOverlayDrawer.html#a696fdced6f725a011730e800555f922c"
class="line">75</a></span><span class="comment"> When collapsed, drawers
can't be manually resized even when</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> interactiveResizeEnabled is true</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"> default: \c false</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> \sa collapsible</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classOverlayDrawer.html#a696fdced6f725a011730e800555f922c"
class="code hl_property">collapsed</a>:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
<a href="classOverlayDrawer.html#ad9f230e4d1ad2a80807086771a876dd0"
class="line">84</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> \brief This property holds the size of
the collapsed drawer.</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> For vertical drawers this will be the
width of the drawer and for horizontal</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> drawers this will be the height of the
drawer.</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> default: Units.iconSizes.medium, just
enough to accommodate medium sized icons</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>
<span class="keyword">property</span>
<span class="keywordtype">int</span>
<a href="classOverlayDrawer.html#ad9f230e4d1ad2a80807086771a876dd0"
class="code hl_property">collapsedSize</a>:
Platform.Units.iconSizes.medium

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"> \qmlproperty string icon.name</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"> \qmlproperty var icon.source</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"> \qmlproperty color icon.color</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"> \qmlproperty real icon.width</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"> \qmlproperty real icon.height</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> \qmlproperty function
icon.fromControlsIcon</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> This property holds the options for
handle's open icon.</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"> If no custom icon is set, a menu icon
is shown for the application globalDrawer</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="comment"> and an overflow menu icon is shown for
the contextDrawer.</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"> That's the default for the GlobalDrawer
and ContextDrawer components respectively.</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
<a href="classOverlayDrawer.html#aa9db5f23c58e5ea1156485ac9c12ae7d"
class="line">107</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> For OverlayDrawer the default is
view-right-close or view-left-close depending on</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"> the drawer location</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"> \since 2.5</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"> \include iconpropertiesgroup.qdocinc
grouped-properties</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span> readonly
<span class="keyword">property</span> Primitives.IconPropertiesGroup
<a href="classOverlayDrawer.html#aa9db5f23c58e5ea1156485ac9c12ae7d"
class="code hl_property">handleOpenIcon</a>:
Primitives.IconPropertiesGroup {

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> name:
root.edge === Qt.RightEdge ?
<span class="stringliteral">"view-right-close"</span> :
<span class="stringliteral">"view-left-close"</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span> width:
Platform.Units.iconSizes.smallMedium

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span> height: width

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span> }

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span><span class="comment"> \qmlproperty string
handleClosedIcon.name</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="comment"> \qmlproperty var
handleClosedIcon.source</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="comment"> \qmlproperty color
handleClosedIcon.color</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="comment"> \qmlproperty real
handleClosedIcon.width</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
<a href="classOverlayDrawer.html#aaaa51eacc0327eb33ddd9cb8a5bbc082"
class="line">126</a></span><span class="comment"> \qmlproperty real
handleClosedIcon.height</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="comment"> \qmlproperty function
handleClosedIcon.fromControlsIcon</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="comment"> This grouped property holds the
description of an optional icon.</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
<a href="classOverlayDrawer.html#a51eb95008d85014cf8b5b16ca81e9c72"
class="line">131</a></span><span class="comment"> If no custom icon is
set, an X icon is shown,</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="comment"> which will morph into the Menu or
overflow icons.</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
134</span><span class="comment"> For OverlayDrawer the default is
view-right-new or view-left-new depending on</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
135</span><span class="comment"> the drawer location.</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
<a href="classOverlayDrawer.html#a27aaf2024a4249329d245cd3d052d729"
class="line">136</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment"> \since 2.5</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>
<span class="keyword">property</span> Primitives.IconPropertiesGroup
<a href="classOverlayDrawer.html#aaaa51eacc0327eb33ddd9cb8a5bbc082"
class="code hl_property">handleClosedIcon</a>:
Primitives.IconPropertiesGroup {

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span> name:
root.edge === Qt.RightEdge ?
<span class="stringliteral">"view-right-new"</span> :
<span class="stringliteral">"view-left-new"</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span> width:
Platform.Units.iconSizes.smallMedium

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span> height: width

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
<a href="classOverlayDrawer.html#ae1e2d3062a3f116a41e68df378b0daff"
class="line">143</a></span> }

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
144</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="comment"> \brief This property holds the tooltip
displayed when the drawer is open.</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="comment"> \since 2.15</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
148</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span>
<span class="keyword">property</span>
<span class="keywordtype">string</span> handleOpenToolTip:
qsTr(<span class="stringliteral">"Close drawer"</span>)

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
<a href="classOverlayDrawer.html#ad18b9b01f2d31fc0d5f0f85aa1de8738"
class="line">150</a></span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno">
152</span><span class="comment"> \brief This property holds the tooltip
displayed when the drawer is closed.</span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno">
153</span><span class="comment"> \since 2.15</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno">
<a href="classOverlayDrawer.html#ac9f9164196ac2bb02f74daffa3712b9f"
class="line">154</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span> property
<span class="keywordtype">string</span>
<a href="classOverlayDrawer.html#a27aaf2024a4249329d245cd3d052d729"
class="code hl_property">handleClosedToolTip</a>:
qsTr(<span class="stringliteral">"Open drawer"</span>)

</div>

<div class="line">

<span id="l00156"></span><span class="lineno">
156</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00157"></span><span class="lineno">
157</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno">
158</span><span class="comment"> \brief This property holds whether the
handle is visible, to make opening the</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno">
159</span><span class="comment"> drawer easier.</span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno">
160</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno">
<a href="classOverlayDrawer.html#a0b0160b00578982fdf115c00893dc296"
class="line">161</a></span><span class="comment"> Currently supported
only on left and right drawers.</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno">
162</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span> property
<span class="keywordtype">bool</span>
<a href="classOverlayDrawer.html#ae1e2d3062a3f116a41e68df378b0daff"
class="code hl_property">handleVisible</a>: {

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span>
<span class="keywordflow">if</span> (!interactive \|\| (!modal &&
<a href="classOverlayDrawer.html#a212a7b7c6b6158761ea2f2a05d59e484"
class="code hl_property">drawerOpen</a>)) {

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span> }

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>
<span class="keywordflow">if</span> (typeof applicationWindow ===
<span class="stringliteral">"function"</span>) {

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>
<span class="keyword">const</span> w = applicationWindow();

</div>

<div class="line">

<span id="l00169"></span><span class="lineno">
<a href="classOverlayDrawer.html#a1a05d618ebe87a93a34143229c03ea07"
class="line">169</a></span> <span class="keywordflow">if</span> (w) {

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>
<span class="keywordflow">return</span> w.controlsVisible;

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span> }

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span> }

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>
<span class="comment">// For a generic-purpose OverlayDrawer its handle
is visible by default</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>
<span class="keywordflow">return</span>
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span> }

</div>

<div class="line">

<span id="l00176"></span><span class="lineno">
176</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno">
177</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno">
<a href="classOverlayDrawer.html#aea7a063e262cbd731ab063a0e20d7757"
class="line">178</a></span><span class="comment"> \brief When true it
will be possible to resize the drawer by dragging its edge with the
mouse</span>

</div>

<div class="line">

<span id="l00179"></span><span class="lineno">
179</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno">
180</span><span class="comment"> When the drawer is collapsed, drawers
can't be manually resized even when</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno">
181</span><span class="comment"> interactiveResizeEnabled is true</span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno">
182</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classOverlayDrawer.html#ad18b9b01f2d31fc0d5f0f85aa1de8738"
class="code hl_property">interactiveResizeEnabled</a>:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno">
<a href="classOverlayDrawer.html#a4d06104d243d821030f911b0b7526599"
class="line">184</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00185"></span><span class="lineno">
185</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno">
186</span><span class="comment"> \brief True when the user is resizing
the drawer with the mouse</span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno">
187</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span>
<span class="keyword">property</span> alias
<a href="classOverlayDrawer.html#ac9f9164196ac2bb02f74daffa3712b9f"
class="code hl_property">interactiveResizing</a>: resizeHandle.pressed

</div>

<div class="line">

<span id="l00189"></span><span class="lineno">
189</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno">
190</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00191"></span><span class="lineno">
191</span><span class="comment"> \brief The minimum size (width or
height, depending on the edge) this drawer is allowed to be
resized</span>

</div>

<div class="line">

<span id="l00192"></span><span class="lineno">
192</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno">
193</span><span class="comment"> For left and right drawers the default
is Platform.Units.gridUnit \* 8</span>

</div>

<div class="line">

<span id="l00194"></span><span class="lineno">
194</span><span class="comment"> For top and bottom drawers the default
is Platform.Units.gridUnit \* 4</span>

</div>

<div class="line">

<span id="l00195"></span><span class="lineno">
195</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span>
<span class="keyword">property</span> real
<a href="classOverlayDrawer.html#a0b0160b00578982fdf115c00893dc296"
class="code hl_property">minimumSize</a>: {

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span>
<span class="keywordflow">switch</span> (edge) {

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span>
<span class="keywordflow">case</span> Qt.TopEdge:

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span>
<span class="keywordflow">case</span> Qt.BottomEdge:

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>
<span class="keywordflow">return</span> Platform.Units.gridUnit \* 4;

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span>
<span class="keywordflow">default</span>:

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>
<span class="keywordflow">return</span> Platform.Units.gridUnit \* 8;

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span> }

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span> }

</div>

<div class="line">

<span id="l00205"></span><span class="lineno">
205</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00206"></span><span class="lineno">
206</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00207"></span><span class="lineno">
207</span><span class="comment"> \brief The size (width or height,
depending on the edge) the drawer wants to have when on left or right
edges and not collapsed.</span>

</div>

<div class="line">

<span id="l00208"></span><span class="lineno">
208</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00209"></span><span class="lineno">
209</span><span class="comment"> Wnen interactiveResizing is true and
the app wants to restore its saved custom drawer size, it should write
to this property, width, height, implicitWidth and implicitHeight should
not be touched.</span>

</div>

<div class="line">

<span id="l00210"></span><span class="lineno">
210</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00211"></span><span class="lineno">
211</span><span class="comment"> Default value is -1, which means the
drawer will be sized following its contents size hints</span>

</div>

<div class="line">

<span id="l00212"></span><span class="lineno">
212</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span>
<span class="keyword">property</span> real preferredSize: -1

</div>

<div class="line">

<span id="l00214"></span><span class="lineno">
214</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00215"></span><span class="lineno">
215</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00216"></span><span class="lineno">
216</span><span class="comment"> \brief The maximum size (width or
height, depending on the edge) this drawer is allowed to be
resized</span>

</div>

<div class="line">

<span id="l00217"></span><span class="lineno">
217</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00218"></span><span class="lineno">
218</span><span class="comment"> For left and right drawers the default
is the minimum between Platform.Units.gridUnit \* 25</span>

</div>

<div class="line">

<span id="l00219"></span><span class="lineno">
219</span><span class="comment"> and 80% of the window width</span>

</div>

<div class="line">

<span id="l00220"></span><span class="lineno">
220</span><span class="comment"> For Top and bottom drawers the default
is the minimum between Platform.Units.gridUnit \* 15 and half of</span>

</div>

<div class="line">

<span id="l00221"></span><span class="lineno">
221</span><span class="comment"> the window height</span>

</div>

<div class="line">

<span id="l00222"></span><span class="lineno">
222</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span>
<span class="keyword">property</span> real maximumSize: {

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span>
<span class="keywordflow">switch</span> (edge) {

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span>
<span class="keywordflow">case</span> Qt.TopEdge:

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>
<span class="keywordflow">case</span> Qt.BottomEdge:

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span>
<span class="keywordflow">return</span>
Math.round(Math.min(T.ApplicationWindow.window.height \* 0.5,
Platform.Units.gridUnit \* 15));

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span>
<span class="keywordflow">default</span>:

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span>
<span class="keywordflow">return</span>
Math.round(Math.min(T.ApplicationWindow.window.width \* 0.8,
Platform.Units.gridUnit \* 25));

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span> }

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span> }

</div>

<div class="line">

<span id="l00232"></span><span class="lineno">
232</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00233"></span><span class="lineno">
233</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00234"></span><span class="lineno">
234</span><span class="comment"> \brief Readonly property that points to
the item that will act as a physical</span>

</div>

<div class="line">

<span id="l00235"></span><span class="lineno">
235</span><span class="comment"> handle for the Drawer.</span>

</div>

<div class="line">

<span id="l00236"></span><span class="lineno">
236</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span> readonly
<span class="keyword">property</span> Item handle: KTP.DrawerHandle {

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span> drawer: root

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span> }

</div>

<div class="line">

<span id="l00240"></span><span class="lineno">
240</span><span class="comment">//END properties</span>

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span>

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span> focus:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span> closePolicy:
modal ? T.Popup.CloseOnEscape \| T.Popup.CloseOnReleaseOutside :
T.Popup.NoAutoClose

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span>

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span>
<span class="comment">// FIXME: set to false when it does not lead to
blocking closePolicy.</span>

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>
<span class="comment">// See Kirigami bug: 454119</span>

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span> interactive:
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span>

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span> z:
Kirigami.OverlayZStacking.z

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span>

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span>
Platform.Theme.inherit: <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span>
Platform.Theme.colorSet: modal ? Platform.Theme.View :
Platform.Theme.Window

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span>
Platform.Theme.onColorSetChanged: {

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span>
contentItem.Platform.Theme.colorSet = Platform.Theme.colorSet

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span>
background.Platform.Theme.colorSet = Platform.Theme.colorSet

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span> }

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span>

</div>

<div class="line">

<span id="l00258"></span><span class="lineno">
258</span><span class="comment">//BEGIN reassign properties</span>

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span> padding:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span>

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span> y: modal ? 0 :
((T.ApplicationWindow.menuBar && T.ApplicationWindow.menuBar.visible ?
T.ApplicationWindow.menuBar.height : 0) + (T.ApplicationWindow.header &&
T.ApplicationWindow.header.visible ? T.ApplicationWindow.header.height :
0))

</div>

<div class="line">

<span id="l00262"></span><span class="lineno"> 262</span>

</div>

<div class="line">

<span id="l00263"></span><span class="lineno"> 263</span> height: parent
&& (root.edge === Qt.LeftEdge \|\| root.edge === Qt.RightEdge) ? (modal
? parent.height : (parent.height - y -
(T.<a href="classApplicationWindow.html"
class="code hl_class">ApplicationWindow</a>.footer ?
T.<a href="classApplicationWindow.html"
class="code hl_class">ApplicationWindow</a>.footer.height : 0))) :
implicitHeight

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span>

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span> parent: modal
\|\| edge === Qt.LeftEdge \|\| edge === Qt.RightEdge ? T.Overlay.overlay
: T.<a href="classApplicationWindow.html"
class="code hl_class">ApplicationWindow</a>.contentItem

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span>

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span> edge:
Qt.LeftEdge

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span> modal: true

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span>
<span class="comment">// Doesn't dim on isSidebarTransitioning to not
flash a dark background</span>

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span>
<span class="comment">// see https://bugs.kde.org/502260</span>

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span> dim: modal &&
!\_\_internal.isSidebarTransitioning

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span>

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span>
QQC2.Overlay.modal: Rectangle {

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span> color:
Qt.rgba(0, 0, 0, 0.35)

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span> }

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span>

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span> dragMargin:
enabled && (edge === Qt.LeftEdge \|\| edge === Qt.RightEdge) ?
Math.min(Platform.Units.gridUnit,
Application.styleHints.startDragDistance) : 0

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span>

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span> contentWidth:
contentItem.implicitWidth \|\| (contentChildren.length === 1 ?
contentChildren\[0\].implicitWidth : 0)

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span> contentHeight:
contentItem.implicitHeight \|\| (contentChildren.length === 1 ?
contentChildren\[0\].implicitHeight : 0)

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span>

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span> implicitWidth:
contentWidth + leftPadding + rightPadding

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span>
implicitHeight: contentHeight + topPadding + bottomPadding

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span>

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span> enter:
Transition {

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span> enabled:
!root.\_\_internal.isSidebarTransitioning

</div>

<div class="line">

<span id="l00287"></span><span class="lineno"> 287</span>
SequentialAnimation {

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span> id:
enterAnimation

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> 289</span>
<span class="comment">/\* NOTE: why this? the running status of the
enter transition is not relaible and</span>

</div>

<div class="line">

<span id="l00290"></span><span class="lineno">
290</span><span class="comment"> \* the SmoothedAnimation is always
marked as non running,</span>

</div>

<div class="line">

<span id="l00291"></span><span class="lineno">
291</span><span class="comment"> \* so the only way to get to a reliable
animating status is with this</span>

</div>

<div class="line">

<span id="l00292"></span><span class="lineno">
292</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00293"></span><span class="lineno"> 293</span> property bool
animating

</div>

<div class="line">

<span id="l00294"></span><span class="lineno"> 294</span> ScriptAction {

</div>

<div class="line">

<span id="l00295"></span><span class="lineno"> 295</span> script: {

</div>

<div class="line">

<span id="l00296"></span><span class="lineno"> 296</span>
enterAnimation.animating = <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00297"></span><span class="lineno"> 297</span>
<span class="comment">// on non modal dialog we don't want drawers in
the overlay</span>

</div>

<div class="line">

<span id="l00298"></span><span class="lineno"> 298</span>
<span class="keywordflow">if</span> (!root.modal) {

</div>

<div class="line">

<span id="l00299"></span><span class="lineno"> 299</span>
root.background.parent.parent = root.T.Overlay.overlay.parent

</div>

<div class="line">

<span id="l00300"></span><span class="lineno"> 300</span> }

</div>

<div class="line">

<span id="l00301"></span><span class="lineno"> 301</span> }

</div>

<div class="line">

<span id="l00302"></span><span class="lineno"> 302</span> }

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> 303</span>
NumberAnimation {

</div>

<div class="line">

<span id="l00304"></span><span class="lineno"> 304</span> easing.type:
Easing.OutQuad

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span> }

</div>

<div class="line">

<span id="l00307"></span><span class="lineno"> 307</span> ScriptAction {

</div>

<div class="line">

<span id="l00308"></span><span class="lineno"> 308</span> script:
enterAnimation.animating = <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00309"></span><span class="lineno"> 309</span> }

</div>

<div class="line">

<span id="l00310"></span><span class="lineno"> 310</span> }

</div>

<div class="line">

<span id="l00311"></span><span class="lineno"> 311</span> }

</div>

<div class="line">

<span id="l00312"></span><span class="lineno"> 312</span>

</div>

<div class="line">

<span id="l00313"></span><span class="lineno"> 313</span> exit:
Transition {

</div>

<div class="line">

<span id="l00314"></span><span class="lineno"> 314</span> enabled:
!root.\_\_internal.isSidebarTransitioning

</div>

<div class="line">

<span id="l00315"></span><span class="lineno"> 315</span>
SequentialAnimation {

</div>

<div class="line">

<span id="l00316"></span><span class="lineno"> 316</span> id:
exitAnimation

</div>

<div class="line">

<span id="l00317"></span><span class="lineno"> 317</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span> animating

</div>

<div class="line">

<span id="l00318"></span><span class="lineno"> 318</span> ScriptAction {

</div>

<div class="line">

<span id="l00319"></span><span class="lineno"> 319</span> script:
exitAnimation.animating = <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00320"></span><span class="lineno"> 320</span> }

</div>

<div class="line">

<span id="l00321"></span><span class="lineno"> 321</span>
NumberAnimation {

</div>

<div class="line">

<span id="l00322"></span><span class="lineno"> 322</span> easing.type:
Easing.InQuad

</div>

<div class="line">

<span id="l00323"></span><span class="lineno"> 323</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00324"></span><span class="lineno"> 324</span> }

</div>

<div class="line">

<span id="l00325"></span><span class="lineno"> 325</span> ScriptAction {

</div>

<div class="line">

<span id="l00326"></span><span class="lineno"> 326</span> script:
exitAnimation.animating = <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00327"></span><span class="lineno"> 327</span> }

</div>

<div class="line">

<span id="l00328"></span><span class="lineno"> 328</span> }

</div>

<div class="line">

<span id="l00329"></span><span class="lineno"> 329</span> }

</div>

<div class="line">

<span id="l00330"></span><span class="lineno">
330</span><span class="comment">//END reassign properties</span>

</div>

<div class="line">

<span id="l00331"></span><span class="lineno"> 331</span>

</div>

<div class="line">

<span id="l00332"></span><span class="lineno"> 332</span>

</div>

<div class="line">

<span id="l00333"></span><span class="lineno">
333</span><span class="comment">//BEGIN signal handlers</span>

</div>

<div class="line">

<span id="l00334"></span><span class="lineno"> 334</span>
onCollapsedChanged: {

</div>

<div class="line">

<span id="l00335"></span><span class="lineno"> 335</span>
<span class="keywordflow">if</span> (Platform.Settings.isMobile) {

</div>

<div class="line">

<span id="l00336"></span><span class="lineno"> 336</span> collapsed =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00337"></span><span class="lineno"> 337</span> }

</div>

<div class="line">

<span id="l00338"></span><span class="lineno"> 338</span>
<span class="keywordflow">if</span> (!\_\_internal.completed) {

</div>

<div class="line">

<span id="l00339"></span><span class="lineno"> 339</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00340"></span><span class="lineno"> 340</span> }

</div>

<div class="line">

<span id="l00341"></span><span class="lineno"> 341</span>
<span class="keywordflow">if</span> ((!collapsible \|\| modal) &&
collapsed) {

</div>

<div class="line">

<span id="l00342"></span><span class="lineno"> 342</span> collapsed =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00343"></span><span class="lineno"> 343</span> }

</div>

<div class="line">

<span id="l00344"></span><span class="lineno"> 344</span> }

</div>

<div class="line">

<span id="l00345"></span><span class="lineno"> 345</span>
onCollapsibleChanged: {

</div>

<div class="line">

<span id="l00346"></span><span class="lineno"> 346</span>
<span class="keywordflow">if</span> (Platform.Settings.isMobile) {

</div>

<div class="line">

<span id="l00347"></span><span class="lineno"> 347</span> collapsible =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00348"></span><span class="lineno"> 348</span> }

</div>

<div class="line">

<span id="l00349"></span><span class="lineno"> 349</span>
<span class="keywordflow">if</span> (!\_\_internal.completed) {

</div>

<div class="line">

<span id="l00350"></span><span class="lineno"> 350</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00351"></span><span class="lineno"> 351</span> }

</div>

<div class="line">

<span id="l00352"></span><span class="lineno"> 352</span>
<span class="keywordflow">if</span> (!collapsible) {

</div>

<div class="line">

<span id="l00353"></span><span class="lineno"> 353</span> collapsed =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00354"></span><span class="lineno"> 354</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (modal) {

</div>

<div class="line">

<span id="l00355"></span><span class="lineno"> 355</span> collapsible =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00356"></span><span class="lineno"> 356</span> }

</div>

<div class="line">

<span id="l00357"></span><span class="lineno"> 357</span> }

</div>

<div class="line">

<span id="l00358"></span><span class="lineno"> 358</span>
onModalChanged: {

</div>

<div class="line">

<span id="l00359"></span><span class="lineno"> 359</span>
<span class="keywordflow">if</span> (!\_\_internal.completed) {

</div>

<div class="line">

<span id="l00360"></span><span class="lineno"> 360</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00361"></span><span class="lineno"> 361</span> }

</div>

<div class="line">

<span id="l00362"></span><span class="lineno"> 362</span>
<span class="keywordflow">if</span> (modal) {

</div>

<div class="line">

<span id="l00363"></span><span class="lineno"> 363</span> collapsible =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00364"></span><span class="lineno"> 364</span> }

</div>

<div class="line">

<span id="l00365"></span><span class="lineno"> 365</span>
\_\_internal.isSidebarTransitioning = <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00366"></span><span class="lineno"> 366</span>
<span class="keywordflow">if</span> (modal) {

</div>

<div class="line">

<span id="l00367"></span><span class="lineno"> 367</span> position = 0

</div>

<div class="line">

<span id="l00368"></span><span class="lineno"> 368</span> drawerOpen =
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00369"></span><span class="lineno"> 369</span> }

</div>

<div class="line">

<span id="l00370"></span><span class="lineno"> 370</span> }

</div>

<div class="line">

<span id="l00371"></span><span class="lineno"> 371</span>

</div>

<div class="line">

<span id="l00372"></span><span class="lineno"> 372</span>
onPositionChanged: {

</div>

<div class="line">

<span id="l00373"></span><span class="lineno"> 373</span>
<span class="keywordflow">if</span> (peeking) {

</div>

<div class="line">

<span id="l00374"></span><span class="lineno"> 374</span> visible =
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00375"></span><span class="lineno"> 375</span> }

</div>

<div class="line">

<span id="l00376"></span><span class="lineno"> 376</span>
<span class="keywordflow">if</span> (!modal && !peeking && !animating) {

</div>

<div class="line">

<span id="l00377"></span><span class="lineno"> 377</span> position = 1;

</div>

<div class="line">

<span id="l00378"></span><span class="lineno"> 378</span> }

</div>

<div class="line">

<span id="l00379"></span><span class="lineno"> 379</span> }

</div>

<div class="line">

<span id="l00380"></span><span class="lineno"> 380</span>
onVisibleChanged: {

</div>

<div class="line">

<span id="l00381"></span><span class="lineno"> 381</span>
<span class="keywordflow">if</span> (peeking) {

</div>

<div class="line">

<span id="l00382"></span><span class="lineno"> 382</span> visible =
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00383"></span><span class="lineno"> 383</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00384"></span><span class="lineno"> 384</span> drawerOpen =
visible;

</div>

<div class="line">

<span id="l00385"></span><span class="lineno"> 385</span> }

</div>

<div class="line">

<span id="l00386"></span><span class="lineno"> 386</span>
<span class="keywordflow">if</span>
(\_\_internal.isSidebarTransitioning) {

</div>

<div class="line">

<span id="l00387"></span><span class="lineno"> 387</span> position =
visible ? 1 : 0

</div>

<div class="line">

<span id="l00388"></span><span class="lineno"> 388</span>
\_\_internal.isSidebarTransitioning = <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00389"></span><span class="lineno"> 389</span> }

</div>

<div class="line">

<span id="l00390"></span><span class="lineno"> 390</span> }

</div>

<div class="line">

<span id="l00391"></span><span class="lineno"> 391</span>
onPeekingChanged: {

</div>

<div class="line">

<span id="l00392"></span><span class="lineno"> 392</span>
<span class="keywordflow">if</span> (peeking) {

</div>

<div class="line">

<span id="l00393"></span><span class="lineno"> 393</span>
root.enter.enabled = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00394"></span><span class="lineno"> 394</span>
root.exit.enabled = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00395"></span><span class="lineno"> 395</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00396"></span><span class="lineno"> 396</span> drawerOpen =
position \> 0.5 ? 1 : 0;

</div>

<div class="line">

<span id="l00397"></span><span class="lineno"> 397</span>
positionResetAnim.running = <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00398"></span><span class="lineno"> 398</span>
root.enter.enabled = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00399"></span><span class="lineno"> 399</span>
root.exit.enabled = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00400"></span><span class="lineno"> 400</span> }

</div>

<div class="line">

<span id="l00401"></span><span class="lineno"> 401</span> }

</div>

<div class="line">

<span id="l00402"></span><span class="lineno"> 402</span>
onDrawerOpenChanged: {

</div>

<div class="line">

<span id="l00403"></span><span class="lineno"> 403</span>
<span class="comment">// sync this property only when the component is
properly loaded</span>

</div>

<div class="line">

<span id="l00404"></span><span class="lineno"> 404</span>
<span class="keywordflow">if</span> (!\_\_internal.completed) {

</div>

<div class="line">

<span id="l00405"></span><span class="lineno"> 405</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00406"></span><span class="lineno"> 406</span> }

</div>

<div class="line">

<span id="l00407"></span><span class="lineno"> 407</span>
positionResetAnim.running = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00408"></span><span class="lineno"> 408</span>
<span class="keywordflow">if</span> (drawerOpen) {

</div>

<div class="line">

<span id="l00409"></span><span class="lineno"> 409</span> open();

</div>

<div class="line">

<span id="l00410"></span><span class="lineno"> 410</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00411"></span><span class="lineno"> 411</span> close();

</div>

<div class="line">

<span id="l00412"></span><span class="lineno"> 412</span> }

</div>

<div class="line">

<span id="l00413"></span><span class="lineno"> 413</span>
Qt.callLater(() =\> root.handle.displayToolTip =
<span class="keyword">true</span>)

</div>

<div class="line">

<span id="l00414"></span><span class="lineno"> 414</span> }

</div>

<div class="line">

<span id="l00415"></span><span class="lineno"> 415</span>

</div>

<div class="line">

<span id="l00416"></span><span class="lineno"> 416</span>
Component.onCompleted: {

</div>

<div class="line">

<span id="l00417"></span><span class="lineno"> 417</span>
<span class="comment">// if defined as drawerOpen by default in QML,
don't animate</span>

</div>

<div class="line">

<span id="l00418"></span><span class="lineno"> 418</span>
<span class="keywordflow">if</span> (root.drawerOpen) {

</div>

<div class="line">

<span id="l00419"></span><span class="lineno"> 419</span>
root.enter.enabled = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00420"></span><span class="lineno"> 420</span> root.visible =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00421"></span><span class="lineno"> 421</span> root.position
= 1;

</div>

<div class="line">

<span id="l00422"></span><span class="lineno"> 422</span>
root.enter.enabled = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00423"></span><span class="lineno"> 423</span> }

</div>

<div class="line">

<span id="l00424"></span><span class="lineno"> 424</span>
\_\_internal.completed = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00425"></span><span class="lineno"> 425</span>
contentItem.Platform.Theme.colorSet = Platform.Theme.colorSet;

</div>

<div class="line">

<span id="l00426"></span><span class="lineno"> 426</span>
background.Platform.Theme.colorSet = Platform.Theme.colorSet;

</div>

<div class="line">

<span id="l00427"></span><span class="lineno"> 427</span> }

</div>

<div class="line">

<span id="l00428"></span><span class="lineno">
428</span><span class="comment">//END signal handlers</span>

</div>

<div class="line">

<span id="l00429"></span><span class="lineno"> 429</span>

</div>

<div class="line">

<span id="l00430"></span><span class="lineno"> 430</span>
<span class="comment">// this is as hidden as it can get here</span>

</div>

<div class="line">

<span id="l00431"></span><span class="lineno"> 431</span>

</div>

<div class="line">

<span id="l00432"></span><span class="lineno"> 432</span> component
Internal: QtObject {

</div>

<div class="line">

<span id="l00433"></span><span class="lineno"> 433</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span> completed

</div>

<div class="line">

<span id="l00434"></span><span class="lineno"> 434</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span> isSidebarTransitioning

</div>

<div class="line">

<span id="l00435"></span><span class="lineno"> 435</span>
<span class="keyword">property</span> SequentialAnimation
positionResetAnim

</div>

<div class="line">

<span id="l00436"></span><span class="lineno"> 436</span> }

</div>

<div class="line">

<span id="l00437"></span><span class="lineno"> 437</span>

</div>

<div class="line">

<span id="l00438"></span><span class="lineno"> 438</span>
<span class="keyword">property</span> Internal \_\_internal: Internal {

</div>

<div class="line">

<span id="l00439"></span><span class="lineno"> 439</span>
<span class="comment">//here in order to not be accessible from
outside</span>

</div>

<div class="line">

<span id="l00440"></span><span class="lineno"> 440</span> completed:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00441"></span><span class="lineno"> 441</span>
isSidebarTransitioning: <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00442"></span><span class="lineno"> 442</span>
positionResetAnim: SequentialAnimation {

</div>

<div class="line">

<span id="l00443"></span><span class="lineno"> 443</span> id:
positionResetAnim

</div>

<div class="line">

<span id="l00444"></span><span class="lineno"> 444</span>
<span class="keyword">property</span> alias to: internalAnim.to

</div>

<div class="line">

<span id="l00445"></span><span class="lineno"> 445</span>
NumberAnimation {

</div>

<div class="line">

<span id="l00446"></span><span class="lineno"> 446</span> id:
internalAnim

</div>

<div class="line">

<span id="l00447"></span><span class="lineno"> 447</span> target: root

</div>

<div class="line">

<span id="l00448"></span><span class="lineno"> 448</span> to:
root.drawerOpen ? 1 : 0

</div>

<div class="line">

<span id="l00449"></span><span class="lineno"> 449</span> property:
<span class="stringliteral">"position"</span>

</div>

<div class="line">

<span id="l00450"></span><span class="lineno"> 450</span> duration:
(root.position)\*Platform.Units.longDuration

</div>

<div class="line">

<span id="l00451"></span><span class="lineno"> 451</span> }

</div>

<div class="line">

<span id="l00452"></span><span class="lineno"> 452</span> ScriptAction {

</div>

<div class="line">

<span id="l00453"></span><span class="lineno"> 453</span> script: {

</div>

<div class="line">

<span id="l00454"></span><span class="lineno"> 454</span>
root.drawerOpen = internalAnim.to !== 0;

</div>

<div class="line">

<span id="l00455"></span><span class="lineno"> 455</span> }

</div>

<div class="line">

<span id="l00456"></span><span class="lineno"> 456</span> }

</div>

<div class="line">

<span id="l00457"></span><span class="lineno"> 457</span> }

</div>

<div class="line">

<span id="l00458"></span><span class="lineno"> 458</span> readonly
<span class="keyword">property</span> Item statesItem: Item {

</div>

<div class="line">

<span id="l00459"></span><span class="lineno"> 459</span> states: \[

</div>

<div class="line">

<span id="l00460"></span><span class="lineno"> 460</span> State {

</div>

<div class="line">

<span id="l00461"></span><span class="lineno"> 461</span> when:
root.collapsed

</div>

<div class="line">

<span id="l00462"></span><span class="lineno"> 462</span>
PropertyChanges {

</div>

<div class="line">

<span id="l00463"></span><span class="lineno"> 463</span>
root.implicitWidth: root.edge === Qt.TopEdge \|\| root.edge ===
Qt.BottomEdge ? root.T.ApplicationWindow.window.width :
Math.min(root.collapsedSize + root.leftPadding + root.rightPadding,
Math.round(root.T.ApplicationWindow.window.width\*0.8))

</div>

<div class="line">

<span id="l00464"></span><span class="lineno"> 464</span>

</div>

<div class="line">

<span id="l00465"></span><span class="lineno"> 465</span>
root.implicitHeight: root.edge === Qt.LeftEdge \|\| root.edge ===
Qt.RightEdge ? root.T.ApplicationWindow.window.height :
Math.min(root.collapsedSize + root.topPadding + root.bottomPadding,
Math.round(root.T.ApplicationWindow.window.height\*0.8))

</div>

<div class="line">

<span id="l00466"></span><span class="lineno"> 466</span> }

</div>

<div class="line">

<span id="l00467"></span><span class="lineno"> 467</span> },

</div>

<div class="line">

<span id="l00468"></span><span class="lineno"> 468</span> State {

</div>

<div class="line">

<span id="l00469"></span><span class="lineno"> 469</span> when:
!root.collapsed

</div>

<div class="line">

<span id="l00470"></span><span class="lineno"> 470</span>
PropertyChanges {

</div>

<div class="line">

<span id="l00471"></span><span class="lineno"> 471</span>
root.implicitWidth: {

</div>

<div class="line">

<span id="l00472"></span><span class="lineno"> 472</span>
<span class="keywordflow">if</span> (root.edge === Qt.TopEdge \|\|
root.edge === Qt.BottomEdge) {

</div>

<div class="line">

<span id="l00473"></span><span class="lineno"> 473</span>
<span class="keywordflow">return</span>
root.T.ApplicationWindow.window?.width ?? Platform.Units.gridUnit \* 30;

</div>

<div class="line">

<span id="l00474"></span><span class="lineno"> 474</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00475"></span><span class="lineno"> 475</span>
<span class="keyword">const</span> implicitWidth = root.preferredSize \>
0 ? root.preferredSize : contentItem.implicitWidth;

</div>

<div class="line">

<span id="l00476"></span><span class="lineno"> 476</span>
<span class="keywordflow">return</span> Math.max(root.minimumSize,
Math.min(implicitWidth + root.leftPadding + root.rightPadding,
root.maximumSize))

</div>

<div class="line">

<span id="l00477"></span><span class="lineno"> 477</span> }

</div>

<div class="line">

<span id="l00478"></span><span class="lineno"> 478</span> }

</div>

<div class="line">

<span id="l00479"></span><span class="lineno"> 479</span>

</div>

<div class="line">

<span id="l00480"></span><span class="lineno"> 480</span>
root.implicitHeight: {

</div>

<div class="line">

<span id="l00481"></span><span class="lineno"> 481</span>
<span class="keywordflow">if</span> (root.edge === Qt.LeftEdge \|\|
root.edge === Qt.RightEdge) {

</div>

<div class="line">

<span id="l00482"></span><span class="lineno"> 482</span>
<span class="keywordflow">return</span>
root.T.ApplicationWindow.window?.height ?? Platform.Units.gridUnit \* 5;

</div>

<div class="line">

<span id="l00483"></span><span class="lineno"> 483</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00484"></span><span class="lineno"> 484</span>
<span class="keyword">const</span> implicitHeight = root.preferredSize
\> 0 ? root.preferredSize : contentItem.implicitHeight;

</div>

<div class="line">

<span id="l00485"></span><span class="lineno"> 485</span>
<span class="keywordflow">return</span> Math.max(root.minimumSize,
Math.min(implicitHeight + root.topPadding + root.bottomPadding,
root.maximumSize))

</div>

<div class="line">

<span id="l00486"></span><span class="lineno"> 486</span> }

</div>

<div class="line">

<span id="l00487"></span><span class="lineno"> 487</span> }

</div>

<div class="line">

<span id="l00488"></span><span class="lineno"> 488</span>

</div>

<div class="line">

<span id="l00489"></span><span class="lineno"> 489</span>
root.contentWidth: root.contentItem.implicitWidth \|\|
(root.contentChildren.length === 1 ? contentChildren\[0\].implicitWidth
: 0)

</div>

<div class="line">

<span id="l00490"></span><span class="lineno"> 490</span>
root.contentHeight: root.contentItem.implicitHeight \|\|
(root.contentChildren.length === 1 ? contentChildren\[0\].implicitHeight
: 0)

</div>

<div class="line">

<span id="l00491"></span><span class="lineno"> 491</span> }

</div>

<div class="line">

<span id="l00492"></span><span class="lineno"> 492</span> }

</div>

<div class="line">

<span id="l00493"></span><span class="lineno"> 493</span> \]

</div>

<div class="line">

<span id="l00494"></span><span class="lineno"> 494</span> transitions:
Transition {

</div>

<div class="line">

<span id="l00495"></span><span class="lineno"> 495</span> reversible:
true

</div>

<div class="line">

<span id="l00496"></span><span class="lineno"> 496</span> enabled:
root.collapsible === true

</div>

<div class="line">

<span id="l00497"></span><span class="lineno"> 497</span>
NumberAnimation {

</div>

<div class="line">

<span id="l00498"></span><span class="lineno"> 498</span> properties:
root.edge === Qt.TopEdge \|\| root.edge === Qt.BottomEdge ?
<span class="stringliteral">"implicitHeight"</span> :
<span class="stringliteral">"implicitWidth"</span>

</div>

<div class="line">

<span id="l00499"></span><span class="lineno"> 499</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00500"></span><span class="lineno"> 500</span> easing.type:
Easing.InOutQuad

</div>

<div class="line">

<span id="l00501"></span><span class="lineno"> 501</span> }

</div>

<div class="line">

<span id="l00502"></span><span class="lineno"> 502</span> }

</div>

<div class="line">

<span id="l00503"></span><span class="lineno"> 503</span> }

</div>

<div class="line">

<span id="l00504"></span><span class="lineno"> 504</span> readonly
property MouseArea resizeHandle: MouseArea {

</div>

<div class="line">

<span id="l00505"></span><span class="lineno"> 505</span> id:
resizeHandle

</div>

<div class="line">

<span id="l00506"></span><span class="lineno"> 506</span>
anchors.margins: -Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00507"></span><span class="lineno"> 507</span> parent:
root.background.parent

</div>

<div class="line">

<span id="l00508"></span><span class="lineno"> 508</span> z: 999

</div>

<div class="line">

<span id="l00509"></span><span class="lineno"> 509</span> visible:
root.interactiveResizeEnabled && !root.collapsed

</div>

<div class="line">

<span id="l00510"></span><span class="lineno"> 510</span> width:
Platform.Units.smallSpacing \* 2

</div>

<div class="line">

<span id="l00511"></span><span class="lineno"> 511</span> height:
Platform.Units.smallSpacing \* 2

</div>

<div class="line">

<span id="l00512"></span><span class="lineno"> 512</span> cursorShape: {

</div>

<div class="line">

<span id="l00513"></span><span class="lineno"> 513</span>
<span class="keywordflow">switch</span> (root.edge) {

</div>

<div class="line">

<span id="l00514"></span><span class="lineno"> 514</span>
<span class="keywordflow">case</span> Qt.TopEdge:

</div>

<div class="line">

<span id="l00515"></span><span class="lineno"> 515</span>
<span class="keywordflow">case</span> Qt.BottomEdge:

</div>

<div class="line">

<span id="l00516"></span><span class="lineno"> 516</span>
<span class="keywordflow">return</span> Qt.SplitVCursor;

</div>

<div class="line">

<span id="l00517"></span><span class="lineno"> 517</span>
<span class="keywordflow">default</span>:

</div>

<div class="line">

<span id="l00518"></span><span class="lineno"> 518</span>
<span class="keywordflow">return</span> Qt.SplitHCursor;

</div>

<div class="line">

<span id="l00519"></span><span class="lineno"> 519</span> }

</div>

<div class="line">

<span id="l00520"></span><span class="lineno"> 520</span> }

</div>

<div class="line">

<span id="l00521"></span><span class="lineno"> 521</span>
preventStealing: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00522"></span><span class="lineno"> 522</span>
<span class="keyword">property</span> real startX

</div>

<div class="line">

<span id="l00523"></span><span class="lineno"> 523</span>
<span class="keyword">property</span> real startY

</div>

<div class="line">

<span id="l00524"></span><span class="lineno"> 524</span>
<span class="keyword">property</span> real startWidth;

</div>

<div class="line">

<span id="l00525"></span><span class="lineno"> 525</span>
<span class="keyword">property</span> real startHeight;

</div>

<div class="line">

<span id="l00526"></span><span class="lineno"> 526</span>

</div>

<div class="line">

<span id="l00527"></span><span class="lineno"> 527</span> onPressed:
mouse =\> {

</div>

<div class="line">

<span id="l00528"></span><span class="lineno"> 528</span>
<span class="keyword">const</span> pos = mapToItem(null, mouse.x,
mouse.y);

</div>

<div class="line">

<span id="l00529"></span><span class="lineno"> 529</span> startX =
pos.x;

</div>

<div class="line">

<span id="l00530"></span><span class="lineno"> 530</span> startY =
pos.y;

</div>

<div class="line">

<span id="l00531"></span><span class="lineno"> 531</span> startWidth =
root.width;

</div>

<div class="line">

<span id="l00532"></span><span class="lineno"> 532</span> startHeight =
root.height;

</div>

<div class="line">

<span id="l00533"></span><span class="lineno"> 533</span> }

</div>

<div class="line">

<span id="l00534"></span><span class="lineno"> 534</span>
onPositionChanged: mouse =\> {

</div>

<div class="line">

<span id="l00535"></span><span class="lineno"> 535</span>
<span class="keyword">const</span> pos = mapToItem(null, mouse.x,
mouse.y);

</div>

<div class="line">

<span id="l00536"></span><span class="lineno"> 536</span>
<span class="keywordflow">switch</span> (root.edge) {

</div>

<div class="line">

<span id="l00537"></span><span class="lineno"> 537</span>
<span class="keywordflow">case</span> Qt.TopEdge:

</div>

<div class="line">

<span id="l00538"></span><span class="lineno"> 538</span>
root.preferredSize = startHeight + pos.y - startY;

</div>

<div class="line">

<span id="l00539"></span><span class="lineno"> 539</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00540"></span><span class="lineno"> 540</span>
<span class="keywordflow">case</span> Qt.BottomEdge:

</div>

<div class="line">

<span id="l00541"></span><span class="lineno"> 541</span>
root.preferredSize = startHeight - pos.y + startY;

</div>

<div class="line">

<span id="l00542"></span><span class="lineno"> 542</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00543"></span><span class="lineno"> 543</span>
<span class="keywordflow">case</span> Qt.RightEdge:

</div>

<div class="line">

<span id="l00544"></span><span class="lineno"> 544</span>
root.preferredSize = startWidth - pos.x + startX;

</div>

<div class="line">

<span id="l00545"></span><span class="lineno"> 545</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00546"></span><span class="lineno"> 546</span>
<span class="keywordflow">case</span> Qt.LeftEdge:

</div>

<div class="line">

<span id="l00547"></span><span class="lineno"> 547</span>
<span class="keywordflow">default</span>:

</div>

<div class="line">

<span id="l00548"></span><span class="lineno"> 548</span>
root.preferredSize = startWidth + pos.x - startX;

</div>

<div class="line">

<span id="l00549"></span><span class="lineno"> 549</span> }

</div>

<div class="line">

<span id="l00550"></span><span class="lineno"> 550</span> }

</div>

<div class="line">

<span id="l00551"></span><span class="lineno"> 551</span>

</div>

<div class="line">

<span id="l00552"></span><span class="lineno"> 552</span> states: \[

</div>

<div class="line">

<span id="l00553"></span><span class="lineno"> 553</span> State {

</div>

<div class="line">

<span id="l00554"></span><span class="lineno"> 554</span> when:
root.edge === Qt.LeftEdge

</div>

<div class="line">

<span id="l00555"></span><span class="lineno"> 555</span> AnchorChanges
{

</div>

<div class="line">

<span id="l00556"></span><span class="lineno"> 556</span> target:
resizeHandle

</div>

<div class="line">

<span id="l00557"></span><span class="lineno"> 557</span> anchors.top:
root.background.top

</div>

<div class="line">

<span id="l00558"></span><span class="lineno"> 558</span> anchors.right:
root.background.right

</div>

<div class="line">

<span id="l00559"></span><span class="lineno"> 559</span>
anchors.bottom: root.background.bottom

</div>

<div class="line">

<span id="l00560"></span><span class="lineno"> 560</span> }

</div>

<div class="line">

<span id="l00561"></span><span class="lineno"> 561</span> },

</div>

<div class="line">

<span id="l00562"></span><span class="lineno"> 562</span> State {

</div>

<div class="line">

<span id="l00563"></span><span class="lineno"> 563</span> when:
root.edge === Qt.RightEdge

</div>

<div class="line">

<span id="l00564"></span><span class="lineno"> 564</span> AnchorChanges
{

</div>

<div class="line">

<span id="l00565"></span><span class="lineno"> 565</span> target:
resizeHandle

</div>

<div class="line">

<span id="l00566"></span><span class="lineno"> 566</span> anchors.top:
root.background.top

</div>

<div class="line">

<span id="l00567"></span><span class="lineno"> 567</span> anchors.left:
root.background.left

</div>

<div class="line">

<span id="l00568"></span><span class="lineno"> 568</span>
anchors.bottom: root.background.bottom

</div>

<div class="line">

<span id="l00569"></span><span class="lineno"> 569</span> }

</div>

<div class="line">

<span id="l00570"></span><span class="lineno"> 570</span> },

</div>

<div class="line">

<span id="l00571"></span><span class="lineno"> 571</span> State {

</div>

<div class="line">

<span id="l00572"></span><span class="lineno"> 572</span> when:
root.edge === Qt.TopEdge

</div>

<div class="line">

<span id="l00573"></span><span class="lineno"> 573</span> AnchorChanges
{

</div>

<div class="line">

<span id="l00574"></span><span class="lineno"> 574</span> target:
resizeHandle

</div>

<div class="line">

<span id="l00575"></span><span class="lineno"> 575</span> anchors.left:
root.background.left

</div>

<div class="line">

<span id="l00576"></span><span class="lineno"> 576</span> anchors.right:
root.background.right

</div>

<div class="line">

<span id="l00577"></span><span class="lineno"> 577</span>
anchors.bottom: root.background.bottom

</div>

<div class="line">

<span id="l00578"></span><span class="lineno"> 578</span> }

</div>

<div class="line">

<span id="l00579"></span><span class="lineno"> 579</span> }

</div>

<div class="line">

<span id="l00580"></span><span class="lineno"> 580</span> ,

</div>

<div class="line">

<span id="l00581"></span><span class="lineno"> 581</span> State {

</div>

<div class="line">

<span id="l00582"></span><span class="lineno"> 582</span> when:
root.edge === Qt.BottomEdge

</div>

<div class="line">

<span id="l00583"></span><span class="lineno"> 583</span> AnchorChanges
{

</div>

<div class="line">

<span id="l00584"></span><span class="lineno"> 584</span> target:
resizeHandle

</div>

<div class="line">

<span id="l00585"></span><span class="lineno"> 585</span> anchors.left:
root.background.left

</div>

<div class="line">

<span id="l00586"></span><span class="lineno"> 586</span> anchors.right:
root.background.right

</div>

<div class="line">

<span id="l00587"></span><span class="lineno"> 587</span> anchors.top:
root.background.top

</div>

<div class="line">

<span id="l00588"></span><span class="lineno"> 588</span> }

</div>

<div class="line">

<span id="l00589"></span><span class="lineno"> 589</span> }

</div>

<div class="line">

<span id="l00590"></span><span class="lineno"> 590</span> \]

</div>

<div class="line">

<span id="l00591"></span><span class="lineno"> 591</span> }

</div>

<div class="line">

<span id="l00592"></span><span class="lineno"> 592</span> }

</div>

<div class="line">

<span id="l00593"></span><span class="lineno"> 593</span>}

</div>

<div id="aclassApplicationWindow_html" class="ttc">

<div class="ttname">

[ApplicationWindow](classApplicationWindow.html)

</div>

<div class="ttdoc">

A window that provides some basic features needed for all apps.

</div>

<div class="ttdef">

**Definition**
[ApplicationWindow.qml:88](ApplicationWindow_8qml_source.html#l00088)

</div>

</div>

<div id="aclassOverlayDrawer_html_a0b0160b00578982fdf115c00893dc296"
class="ttc">

<div class="ttname">

[OverlayDrawer::minimumSize](classOverlayDrawer.html#a0b0160b00578982fdf115c00893dc296)

</div>

<div class="ttdeci">

real minimumSize

</div>

<div class="ttdoc">

The minimum size (width or height, depending on the edge) this drawer is
allowed to be resized.

</div>

<div class="ttdef">

**Definition** [templates/OverlayDrawer.qml:161](#l00161)

</div>

</div>

<div id="aclassOverlayDrawer_html_a195782e13e1c66874bb9d93af35de02b"
class="ttc">

<div class="ttname">

[OverlayDrawer::peeking](classOverlayDrawer.html#a195782e13e1c66874bb9d93af35de02b)

</div>

<div class="ttdeci">

bool peeking

</div>

<div class="ttdoc">

This property tells whether the drawer is in a state between open and
closed.

</div>

<div class="ttdef">

**Definition** [templates/OverlayDrawer.qml:43](#l00043)

</div>

</div>

<div id="aclassOverlayDrawer_html_a212a7b7c6b6158761ea2f2a05d59e484"
class="ttc">

<div class="ttname">

[OverlayDrawer::drawerOpen](classOverlayDrawer.html#a212a7b7c6b6158761ea2f2a05d59e484)

</div>

<div class="ttdeci">

bool drawerOpen

</div>

<div class="ttdoc">

This property tells whether the drawer is open and visible.

</div>

<div class="ttdef">

**Definition** [templates/OverlayDrawer.qml:32](#l00032)

</div>

</div>

<div id="aclassOverlayDrawer_html_a27aaf2024a4249329d245cd3d052d729"
class="ttc">

<div class="ttname">

[OverlayDrawer::handleClosedToolTip](classOverlayDrawer.html#a27aaf2024a4249329d245cd3d052d729)

</div>

<div class="ttdeci">

string handleClosedToolTip

</div>

<div class="ttdoc">

This property holds the tooltip displayed when the drawer is closed.

</div>

<div class="ttdef">

**Definition** [templates/OverlayDrawer.qml:136](#l00136)

</div>

</div>

<div id="aclassOverlayDrawer_html_a696fdced6f725a011730e800555f922c"
class="ttc">

<div class="ttname">

[OverlayDrawer::collapsed](classOverlayDrawer.html#a696fdced6f725a011730e800555f922c)

</div>

<div class="ttdeci">

bool collapsed

</div>

<div class="ttdoc">

This property tells whether the drawer is collapsed to a very thin
sidebar, usually icon only.

</div>

<div class="ttdef">

**Definition** [templates/OverlayDrawer.qml:75](#l00075)

</div>

</div>

<div id="aclassOverlayDrawer_html_a71077985397be36df5bfcee5e8234d99"
class="ttc">

<div class="ttname">

[OverlayDrawer::animating](classOverlayDrawer.html#a71077985397be36df5bfcee5e8234d99)

</div>

<div class="ttdeci">

bool animating

</div>

<div class="ttdoc">

This property tells whether the drawer is currently opening or closing
itself.

</div>

<div class="ttdef">

**Definition** [templates/OverlayDrawer.qml:48](#l00048)

</div>

</div>

<div id="aclassOverlayDrawer_html_a8f5e0e3f85184ff43b050c593a69ea51"
class="ttc">

<div class="ttname">

[OverlayDrawer::collapsible](classOverlayDrawer.html#a8f5e0e3f85184ff43b050c593a69ea51)

</div>

<div class="ttdeci">

bool collapsible

</div>

<div class="ttdoc">

This property holds whether the drawer can be collapsed to a very thin,
usually icon only sidebar.

</div>

<div class="ttdef">

**Definition** [templates/OverlayDrawer.qml:58](#l00058)

</div>

</div>

<div id="aclassOverlayDrawer_html_aa9db5f23c58e5ea1156485ac9c12ae7d"
class="ttc">

<div class="ttname">

[OverlayDrawer::handleOpenIcon](classOverlayDrawer.html#aa9db5f23c58e5ea1156485ac9c12ae7d)

</div>

<div class="ttdeci">

PrimitivesIconPropertiesGroup handleOpenIcon

</div>

<div class="ttdef">

**Definition** [templates/OverlayDrawer.qml:107](#l00107)

</div>

</div>

<div id="aclassOverlayDrawer_html_aaaa51eacc0327eb33ddd9cb8a5bbc082"
class="ttc">

<div class="ttname">

[OverlayDrawer::handleClosedIcon](classOverlayDrawer.html#aaaa51eacc0327eb33ddd9cb8a5bbc082)

</div>

<div class="ttdeci">

PrimitivesIconPropertiesGroup handleClosedIcon

</div>

<div class="ttdef">

**Definition** [templates/OverlayDrawer.qml:126](#l00126)

</div>

</div>

<div id="aclassOverlayDrawer_html_ac9f9164196ac2bb02f74daffa3712b9f"
class="ttc">

<div class="ttname">

[OverlayDrawer::interactiveResizing](classOverlayDrawer.html#ac9f9164196ac2bb02f74daffa3712b9f)

</div>

<div class="ttdeci">

alias interactiveResizing

</div>

<div class="ttdoc">

True when the user is resizing the drawer with the mouse.

</div>

<div class="ttdef">

**Definition** [templates/OverlayDrawer.qml:154](#l00154)

</div>

</div>

<div id="aclassOverlayDrawer_html_ad18b9b01f2d31fc0d5f0f85aa1de8738"
class="ttc">

<div class="ttname">

[OverlayDrawer::interactiveResizeEnabled](classOverlayDrawer.html#ad18b9b01f2d31fc0d5f0f85aa1de8738)

</div>

<div class="ttdeci">

bool interactiveResizeEnabled

</div>

<div class="ttdoc">

When true it will be possible to resize the drawer by dragging its edge
with the mouse.

</div>

<div class="ttdef">

**Definition** [templates/OverlayDrawer.qml:150](#l00150)

</div>

</div>

<div id="aclassOverlayDrawer_html_ad9f230e4d1ad2a80807086771a876dd0"
class="ttc">

<div class="ttname">

[OverlayDrawer::collapsedSize](classOverlayDrawer.html#ad9f230e4d1ad2a80807086771a876dd0)

</div>

<div class="ttdeci">

int collapsedSize

</div>

<div class="ttdoc">

This property holds the size of the collapsed drawer.

</div>

<div class="ttdef">

**Definition** [templates/OverlayDrawer.qml:84](#l00084)

</div>

</div>

<div id="aclassOverlayDrawer_html_ae1e2d3062a3f116a41e68df378b0daff"
class="ttc">

<div class="ttname">

[OverlayDrawer::handleVisible](classOverlayDrawer.html#ae1e2d3062a3f116a41e68df378b0daff)

</div>

<div class="ttdeci">

bool handleVisible

</div>

<div class="ttdoc">

This property holds whether the handle is visible, to make opening the
drawer easier.

</div>

<div class="ttdef">

**Definition** [templates/OverlayDrawer.qml:143](#l00143)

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
