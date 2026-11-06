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

GlobalDrawer.qml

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

<span id="l00006"></span><span class="lineno"> 6</span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno"> 7</span>pragma
ComponentBehavior: Bound

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="keyword">import</span> QtQuick

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
QtQuick.Controls as QQC2

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
QtQuick.Layouts

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>import
QtQuick.Templates as T

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>import
org.kde.kirigami.controls as KC

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>import
org.kde.kirigami.layouts as KL

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>import
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>import "private"
as KP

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
20</span><span class="comment"> \qmltype GlobalDrawer</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \inherits OverlayDrawer</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \brief A specialized form of the Drawer
intended for showing an application's</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> always-available global actions.</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> Think of it like a mobile version of a
desktop application's menubar.</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> Example usage:</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> \code</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> Kirigami.ApplicationWindow {</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> globalDrawer: Kirigami.GlobalDrawer
{</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> actions: \[</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> text: "View"</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> icon.name: "view-list-icons"</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> text: "action 1"</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> text: "action 2"</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> text: "action 3"</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> },</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> text: "Sync"</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> icon.name: "folder-sync"</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> }</span>

</div>

<div id="foldopen00053" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00053"></span><span class="lineno">
<a href="classGlobalDrawer.html" class="line">53</a></span><span class="comment">
\]</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> \endcode</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>KC.OverlayDrawer
{

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> id: root

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span> edge:
Application.layoutDirection === Qt.RightToLeft ? Qt.RightEdge :
Qt.LeftEdge

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>
handleClosedIcon.source: null

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>
handleOpenIcon.source: null

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> leftPadding:
root.edge === Qt.LeftEdge ? parent.SafeArea.margins.left : 0

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> topPadding:
parent.SafeArea.margins.top

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
<a href="classGlobalDrawer.html#a2c45be80be0fcef164b11ef106221b1e"
class="line">68</a></span> rightPadding: root.edge === Qt.RightEdge ?
parent.SafeArea.margins.right : 0

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> bottomPadding:
parent.SafeArea.margins.bottom

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> handleVisible:
{

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>
<span class="comment">// When drawer is inline with content and opened,
there is no point is showing handle.</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
<a href="classGlobalDrawer.html#a74b6f0180ea5e9c024c8ccff8a39e36b"
class="line">73</a></span> <span class="keywordflow">if</span> (!modal
&& drawerOpen) {

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> }

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>
<span class="comment">// GlobalDrawer can be hidden by
controlsVisible...</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>
<span class="keywordflow">if</span> (typeof applicationWindow ===
<span class="stringliteral">"function"</span>) {

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>
<span class="keyword">const</span> w = applicationWindow();

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>
<span class="keywordflow">if</span> (w && !w.controlsVisible) {

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span> }

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span> }

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>
<span class="comment">// ...but it still performs additional
checks.</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>
<span class="keywordflow">return</span> !isMenu;

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> }

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span> enabled:
!isMenu

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment">//BEGIN
properties</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> \brief This property holds the title
displayed at the top of the drawer.</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>
<span class="keyword">property</span>
<span class="keywordtype">string</span> title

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
98</span><span class="comment"> \brief This property holds an icon to be
displayed alongside the title.</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"> \sa Icon::source</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>
<span class="keyword">property</span> var titleIcon

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"> \qmlproperty list\<Action\>
GlobalDrawer::actions</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="comment"> \brief This property holds the actions
displayed in the drawer.</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"> The list of actions can be nested
having a tree structure.</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> A tree depth bigger than 2 is
discouraged.</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"> Example usage:</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
<a href="classGlobalDrawer.html#a0a412959273b5ed75f0d64de64753558"
class="line">111</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> \code</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"> Kirigami.ApplicationWindow {</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"> globalDrawer: Kirigami.GlobalDrawer
{</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"> actions: \[</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"> text: "View"</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"> icon.name: "view-list-icons"</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
<a href="classGlobalDrawer.html#a193f9e76a4fc117ffca835d3db5218a6"
class="line">121</a></span><span class="comment"> Kirigami.Action
{</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span><span class="comment"> text: "action 1"</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="comment"> text: "action 2"</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><span class="comment"> text: "action 3"</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"> },</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
<a href="classGlobalDrawer.html#a6c6b4d6e5537a240d4e940c51eeb0a01"
class="line">131</a></span><span class="comment"> Kirigami.Action
{</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="comment"> text: "Sync"</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"> icon.name: "folder-sync"</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
134</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
135</span><span class="comment"> \]</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
136</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="comment"> \endcode</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
139</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>
<span class="keyword">property</span> list\<T.Action\>
<a href="classGlobalDrawer.html#a0a412959273b5ed75f0d64de64753558"
class="code hl_property">actions</a>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
141</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
142</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
143</span><span class="comment"> \qmlproperty Item
GlobalDrawer::header</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
144</span><span class="comment"> \brief This property holds an item that
will always be displayed at the top of the drawer.</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="comment"> If the drawer contents can be scrolled,
this item will stay still and won't scroll.</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
148</span><span class="comment"> \note This property is mainly intended
for toolbars.</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
149</span><span class="comment"> \since 2.12</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
150</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>
<span class="keyword">property</span> alias
<a href="classGlobalDrawer.html#a193f9e76a4fc117ffca835d3db5218a6"
class="code hl_property">header</a>: mainLayout.header

</div>

<div class="line">

<span id="l00152"></span><span class="lineno">
152</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno">
<a href="classGlobalDrawer.html#a9a024e533fbfa07237095802e4182092"
class="line">153</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno">
154</span><span class="comment"> \qmlproperty Item
GlobalDrawer::footer</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno">
155</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno">
156</span><span class="comment"> \brief This property holds an item that
will always be displayed at the bottom of the drawer.</span>

</div>

<div class="line">

<span id="l00157"></span><span class="lineno">
157</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno">
158</span><span class="comment"> If the drawer contents can be scrolled,
this item will stay still and won't scroll.</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno">
159</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno">
160</span><span class="comment"> \note This property is mainly intended
for toolbars.</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno">
161</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span>
<span class="keyword">property</span> alias
<a href="classGlobalDrawer.html#a6c6b4d6e5537a240d4e940c51eeb0a01"
class="code hl_property">footer</a>: mainLayout.footer

</div>

<div class="line">

<span id="l00163"></span><span class="lineno">
163</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno">
164</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno">
165</span><span class="comment"> \qmlproperty list\<QtObject\>
GlobalDrawer::topContent</span>

</div>

<div class="line">

<span id="l00166"></span><span class="lineno">
166</span><span class="comment"> \brief This property holds items that
are displayed above the actions.</span>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno">
167</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno">
168</span><span class="comment"> Example usage:</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno">
169</span><span class="comment"> \code</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno">
170</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno">
171</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno">
172</span><span class="comment"> Kirigami.ApplicationWindow {</span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno">
173</span><span class="comment"> \[...\]</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno">
174</span><span class="comment"> globalDrawer: Kirigami.GlobalDrawer
{</span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno">
175</span><span class="comment"> actions: \[...\]</span>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno">
176</span><span class="comment"> topContent: \[Button {</span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno">
<a href="classGlobalDrawer.html#aeabcbeb4b6ee0b4fed6dc5ec55ee7798"
class="line">177</a></span><span class="comment"> text: "Button"</span>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno">
178</span><span class="comment"> onClicked: //do stuff</span>

</div>

<div class="line">

<span id="l00179"></span><span class="lineno">
179</span><span class="comment"> }\]</span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno">
180</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno">
181</span><span class="comment"> \[...\]</span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno">
182</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno">
183</span><span class="comment"> \endcode</span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno">
184</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span>
<span class="keyword">property</span> alias
<a href="classGlobalDrawer.html#a9a024e533fbfa07237095802e4182092"
class="code hl_property">topContent</a>:
<a href="classGlobalDrawer.html#a9a024e533fbfa07237095802e4182092"
class="code hl_property">topContent</a>.data

</div>

<div class="line">

<span id="l00186"></span><span class="lineno">
186</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno">
187</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00188"></span><span class="lineno">
188</span><span class="comment"> \qmlproperty list\<QtObject\>
GlobalDrawer::content</span>

</div>

<div class="line">

<span id="l00189"></span><span class="lineno">
189</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno">
<a href="classGlobalDrawer.html#ac783775c3bdb516ab4ed6c8bdf386268"
class="line">190</a></span><span class="comment"> \brief This property
holds items that are displayed under the actions.</span>

</div>

<div class="line">

<span id="l00191"></span><span class="lineno">
191</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00192"></span><span class="lineno">
192</span><span class="comment"> Example usage:</span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno">
193</span><span class="comment"> \code</span>

</div>

<div class="line">

<span id="l00194"></span><span class="lineno">
194</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00195"></span><span class="lineno">
195</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00196"></span><span class="lineno">
196</span><span class="comment"> Kirigami.ApplicationWindow {</span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno">
197</span><span class="comment"> \[...\]</span>

</div>

<div class="line">

<span id="l00198"></span><span class="lineno">
198</span><span class="comment"> globalDrawer: Kirigami.GlobalDrawer
{</span>

</div>

<div class="line">

<span id="l00199"></span><span class="lineno">
199</span><span class="comment"> actions: \[...\]</span>

</div>

<div class="line">

<span id="l00200"></span><span class="lineno">
200</span><span class="comment"> Button {</span>

</div>

<div class="line">

<span id="l00201"></span><span class="lineno">
201</span><span class="comment"> text: "Button"</span>

</div>

<div class="line">

<span id="l00202"></span><span class="lineno">
202</span><span class="comment"> onClicked: //do stuff</span>

</div>

<div class="line">

<span id="l00203"></span><span class="lineno">
203</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00204"></span><span class="lineno">
<a href="classGlobalDrawer.html#ac3d9113281d3f428321d875d12e35680"
class="line">204</a></span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00205"></span><span class="lineno">
205</span><span class="comment"> \[...\]</span>

</div>

<div class="line">

<span id="l00206"></span><span class="lineno">
206</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00207"></span><span class="lineno">
207</span><span class="comment"> \endcode</span>

</div>

<div class="line">

<span id="l00208"></span><span class="lineno">
208</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span>
<span class="keywordflow">default</span>
<span class="keyword">property</span> alias
<a href="classGlobalDrawer.html#aeabcbeb4b6ee0b4fed6dc5ec55ee7798"
class="code hl_property">content</a>: mainContent.data

</div>

<div class="line">

<span id="l00210"></span><span class="lineno">
210</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00211"></span><span class="lineno">
211</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00212"></span><span class="lineno">
212</span><span class="comment"> \brief This property sets whether
content items at the top should be shown.</span>

</div>

<div class="line">

<span id="l00213"></span><span class="lineno">
213</span><span class="comment"> when the drawer is collapsed as a
sidebar.</span>

</div>

<div class="line">

<span id="l00214"></span><span class="lineno">
214</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00215"></span><span class="lineno">
<a href="classGlobalDrawer.html#aca4767aa71c79b1f5b03feb62f1d4906"
class="line">215</a></span><span class="comment"> If you want to keep
some items visible and some invisible, set this to</span>

</div>

<div class="line">

<span id="l00216"></span><span class="lineno">
216</span><span class="comment"> false and control the
visibility/opacity of individual items,</span>

</div>

<div class="line">

<span id="l00217"></span><span class="lineno">
217</span><span class="comment"> binded to the collapsed
property.</span>

</div>

<div class="line">

<span id="l00218"></span><span class="lineno">
218</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00219"></span><span class="lineno">
219</span><span class="comment"> default: false</span>

</div>

<div class="line">

<span id="l00220"></span><span class="lineno">
<a href="classGlobalDrawer.html#ae18b568f3ea08f1442bd1dfd87fe1aaa"
class="line">220</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00221"></span><span class="lineno">
221</span><span class="comment"> \since 2.5</span>

</div>

<div class="line">

<span id="l00222"></span><span class="lineno">
222</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classGlobalDrawer.html#ac783775c3bdb516ab4ed6c8bdf386268"
class="code hl_property">showTopContentWhenCollapsed</a>:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00224"></span><span class="lineno">
224</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00225"></span><span class="lineno">
225</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00226"></span><span class="lineno">
226</span><span class="comment"> \brief This property sets whether
content items at the bottom should be shown.</span>

</div>

<div class="line">

<span id="l00227"></span><span class="lineno">
227</span><span class="comment"> when the drawer is collapsed as a
sidebar.</span>

</div>

<div class="line">

<span id="l00228"></span><span class="lineno">
228</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00229"></span><span class="lineno">
229</span><span class="comment"> If you want to keep some items visible
and some invisible, set this to</span>

</div>

<div class="line">

<span id="l00230"></span><span class="lineno">
230</span><span class="comment"> false and control the
visibility/opacity of individual items,</span>

</div>

<div class="line">

<span id="l00231"></span><span class="lineno">
231</span><span class="comment"> binded to the collapsed
property.</span>

</div>

<div class="line">

<span id="l00232"></span><span class="lineno">
232</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00233"></span><span class="lineno">
233</span><span class="comment"> default: false</span>

</div>

<div class="line">

<span id="l00234"></span><span class="lineno">
<a href="classGlobalDrawer.html#ae8e7da12ce457e1786765bb9379cbc8e"
class="line">234</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00235"></span><span class="lineno">
235</span><span class="comment"> \sa content</span>

</div>

<div class="line">

<span id="l00236"></span><span class="lineno">
236</span><span class="comment"> \since 2.5</span>

</div>

<div class="line">

<span id="l00237"></span><span class="lineno">
237</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classGlobalDrawer.html#ac3d9113281d3f428321d875d12e35680"
class="code hl_property">showContentWhenCollapsed</a>:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span>

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span>
<span class="comment">// TODO</span>

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span> showHeaderWhenCollapsed:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00242"></span><span class="lineno">
242</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00243"></span><span class="lineno">
<a href="classGlobalDrawer.html#a68af582ddc4d8861016aad65bf78dd92"
class="line">243</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00244"></span><span class="lineno">
244</span><span class="comment"> \brief This property sets whether
activating a leaf action resets the</span>

</div>

<div class="line">

<span id="l00245"></span><span class="lineno">
245</span><span class="comment"> menu to show leaf's parent
actions.</span>

</div>

<div class="line">

<span id="l00246"></span><span class="lineno">
246</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00247"></span><span class="lineno">
247</span><span class="comment"> A leaf action is an action without any
child actions.</span>

</div>

<div class="line">

<span id="l00248"></span><span class="lineno">
248</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00249"></span><span class="lineno">
<a href="classGlobalDrawer.html#ae4d1ccf366c382b61ac976d94e051b4a"
class="line">249</a></span><span class="comment"> default: true</span>

</div>

<div class="line">

<span id="l00250"></span><span class="lineno">
250</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classGlobalDrawer.html#aca4767aa71c79b1f5b03feb62f1d4906"
class="code hl_property">resetMenuOnTriggered</a>:
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00252"></span><span class="lineno">
252</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00253"></span><span class="lineno">
253</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00254"></span><span class="lineno">
254</span><span class="comment"> \brief This property points to the
action acting as a submenu</span>

</div>

<div class="line">

<span id="l00255"></span><span class="lineno">
255</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span> readonly
<span class="keyword">property</span> T.Action
<a href="classGlobalDrawer.html#ae18b568f3ea08f1442bd1dfd87fe1aaa"
class="code hl_property">currentSubMenu</a>:
stackView.currentItem?.current ?? null

</div>

<div class="line">

<span id="l00257"></span><span class="lineno">
257</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00258"></span><span class="lineno">
258</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00259"></span><span class="lineno">
259</span><span class="comment"> \brief This property sets whether the
drawer becomes a menu.</span>

</div>

<div class="line">

<span id="l00260"></span><span class="lineno">
260</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00261"></span><span class="lineno">
261</span><span class="comment"> Prior to 6.21 this option had no effect
for mobile applications.</span>

</div>

<div class="line">

<span id="l00262"></span><span class="lineno">
262</span><span class="comment"> If you wish to keep that behaviour you
can use something like:</span>

</div>

<div class="line">

<span id="l00263"></span><span class="lineno">
263</span><span class="comment"> \code</span>

</div>

<div class="line">

<span id="l00264"></span><span class="lineno">
264</span><span class="comment"> isMenu:
!Platform.Settings.isMobile</span>

</div>

<div class="line">

<span id="l00265"></span><span class="lineno">
265</span><span class="comment"> \endcode</span>

</div>

<div class="line">

<span id="l00266"></span><span class="lineno">
266</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00267"></span><span class="lineno">
267</span><span class="comment"> default: \c false</span>

</div>

<div class="line">

<span id="l00268"></span><span class="lineno">
268</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00269"></span><span class="lineno">
269</span><span class="comment"> \since 2.11</span>

</div>

<div class="line">

<span id="l00270"></span><span class="lineno">
270</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classGlobalDrawer.html#ae8e7da12ce457e1786765bb9379cbc8e"
class="code hl_property">isMenu</a>: <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00272"></span><span class="lineno">
272</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00273"></span><span class="lineno">
273</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00274"></span><span class="lineno">
274</span><span class="comment"> \brief This property sets the
visibility of the collapse button</span>

</div>

<div class="line">

<span id="l00275"></span><span class="lineno">
275</span><span class="comment"> when the drawer collapsible.</span>

</div>

<div class="line">

<span id="l00276"></span><span class="lineno">
<a href="classGlobalDrawer.html#ac893e28833ef788d0445ce75650075d6"
class="line">276</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00277"></span><span class="lineno">
277</span><span class="comment"> default: true</span>

</div>

<div class="line">

<span id="l00278"></span><span class="lineno">
278</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00279"></span><span class="lineno">
279</span><span class="comment"> \since 2.12</span>

</div>

<div class="line">

<span id="l00280"></span><span class="lineno">
280</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classGlobalDrawer.html#a68af582ddc4d8861016aad65bf78dd92"
class="code hl_property">collapseButtonVisible</a>:
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00282"></span><span class="lineno">
282</span><span class="comment">//END properties</span>

</div>

<div class="line">

<span id="l00283"></span><span class="lineno">
283</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00284"></span><span class="lineno">
284</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00285"></span><span class="lineno">
285</span><span class="comment"> \qmlmethod void
GlobalDrawer::resetMenu()</span>

</div>

<div class="line">

<span id="l00286"></span><span class="lineno">
286</span><span class="comment"> \brief This function reverts the menu
back to its initial state.</span>

</div>

<div class="line">

<span id="l00287"></span><span class="lineno">
287</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span> function
<a href="classGlobalDrawer.html#ae4d1ccf366c382b61ac976d94e051b4a"
class="code hl_function">resetMenu</a>() {

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> 289</span>
stackView.pop(stackView.get(0, T.StackView.DontLoad));

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span>
<span class="keywordflow">if</span> (root.modal) {

</div>

<div class="line">

<span id="l00291"></span><span class="lineno"> 291</span>
root.drawerOpen = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00292"></span><span class="lineno"> 292</span> }

</div>

<div class="line">

<span id="l00293"></span><span class="lineno"> 293</span> }

</div>

<div class="line">

<span id="l00294"></span><span class="lineno"> 294</span>

</div>

<div class="line">

<span id="l00295"></span><span class="lineno"> 295</span>
<span class="comment">//BEGIN
FUNCTIONS</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00296"></span><span class="lineno">
296</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00297"></span><span class="lineno">
297</span><span class="comment"> \brief This method checks whether a
particular drawer entry is in view, and scrolls</span>

</div>

<div class="line">

<span id="l00298"></span><span class="lineno">
298</span><span class="comment"> the drawer to center the item if it is
not.</span>

</div>

<div class="line">

<span id="l00299"></span><span class="lineno">
299</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00300"></span><span class="lineno">
300</span><span class="comment"> Drawer items supplied through the
actions property will handle this automatically,</span>

</div>

<div class="line">

<span id="l00301"></span><span class="lineno">
301</span><span class="comment"> but items supplied in topContent will
need to call this explicitly on receiving focus</span>

</div>

<div class="line">

<span id="l00302"></span><span class="lineno">
302</span><span class="comment"> Otherwise, if the user passes focus to
the item with e.g. keyboard navigation, it may</span>

</div>

<div class="line">

<span id="l00303"></span><span class="lineno">
303</span><span class="comment"> be outside the visible area.</span>

</div>

<div class="line">

<span id="l00304"></span><span class="lineno">
304</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00305"></span><span class="lineno">
305</span><span class="comment"> When called, this method will place the
visible area such that the item at the</span>

</div>

<div class="line">

<span id="l00306"></span><span class="lineno">
306</span><span class="comment"> center if any part of it is currently
outside.</span>

</div>

<div class="line">

<span id="l00307"></span><span class="lineno">
307</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00308"></span><span class="lineno">
308</span><span class="comment"> \code</span>

</div>

<div class="line">

<span id="l00309"></span><span class="lineno">
309</span><span class="comment"> QQC2.ItemDelegate {</span>

</div>

<div class="line">

<span id="l00310"></span><span class="lineno">
310</span><span class="comment"> id: item</span>

</div>

<div class="line">

<span id="l00311"></span><span class="lineno">
311</span><span class="comment"> // ...</span>

</div>

<div class="line">

<span id="l00312"></span><span class="lineno">
312</span><span class="comment"> onFocusChanged: if (focus)
drawer.ensureVisible(item)</span>

</div>

<div class="line">

<span id="l00313"></span><span class="lineno">
313</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00314"></span><span class="lineno">
314</span><span class="comment"> \endcode</span>

</div>

<div class="line">

<span id="l00315"></span><span class="lineno">
315</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00316"></span><span class="lineno">
316</span><span class="comment"> \a item The item that should be in the
visible area of the drawer. Item coordinates need to be in the
coordinate system of the drawer's flickable.</span>

</div>

<div class="line">

<span id="l00317"></span><span class="lineno">
317</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00318"></span><span class="lineno">
318</span><span class="comment"> \a yOffset Offset to align the item's
and the flickable's coordinate system (optional)</span>

</div>

<div class="line">

<span id="l00319"></span><span class="lineno">
319</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00320"></span><span class="lineno"> 320</span>
<span class="comment">//END FUNCTIONS</span>

</div>

<div class="line">

<span id="l00321"></span><span class="lineno"> 321</span>

</div>

<div class="line">

<span id="l00322"></span><span class="lineno"> 322</span> function
ensureVisible(item: Item, yOffset: <span class="keywordtype">int</span>)
{

</div>

<div class="line">

<span id="l00323"></span><span class="lineno"> 323</span> var
actualItemY = item.y + (yOffset ?? 0)

</div>

<div class="line">

<span id="l00324"></span><span class="lineno"> 324</span> var
viewYPosition = (item.height \<= mainFlickable.height)

</div>

<div class="line">

<span id="l00325"></span><span class="lineno"> 325</span> ?
Math.round(actualItemY + item.height / 2 - mainFlickable.height / 2)

</div>

<div class="line">

<span id="l00326"></span><span class="lineno"> 326</span> : actualItemY

</div>

<div class="line">

<span id="l00327"></span><span class="lineno"> 327</span>
<span class="keywordflow">if</span> (actualItemY \<
mainFlickable.contentY) {

</div>

</div>

<div class="line">

<span id="l00328"></span><span class="lineno"> 328</span>
mainFlickable.contentY = Math.max(0, viewYPosition)

</div>

<div class="line">

<span id="l00329"></span><span class="lineno"> 329</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> ((actualItemY + item.height) \>
(mainFlickable.contentY + mainFlickable.height)) {

</div>

<div class="line">

<span id="l00330"></span><span class="lineno"> 330</span>
mainFlickable.contentY = Math.min(mainFlickable.contentHeight -
mainFlickable.height, viewYPosition)

</div>

<div class="line">

<span id="l00331"></span><span class="lineno"> 331</span> }

</div>

<div class="line">

<span id="l00332"></span><span class="lineno"> 332</span>
mainFlickable.returnToBounds()

</div>

<div class="line">

<span id="l00333"></span><span class="lineno"> 333</span> }

</div>

<div class="line">

<span id="l00334"></span><span class="lineno"> 334</span>

</div>

<div class="line">

<span id="l00335"></span><span class="lineno"> 335</span>
<span class="comment">// rightPadding: !Platform.Settings.isMobile &&
mainFlickable.contentHeight \> mainFlickable.height ?
Kirigami.Units.gridUnit : Kirigami.Units.smallSpacing</span>

</div>

<div class="line">

<span id="l00336"></span><span class="lineno"> 336</span>

</div>

<div class="line">

<span id="l00337"></span><span class="lineno"> 337</span>
Platform.Theme.colorSet: modal ? Platform.Theme.Window :
Platform.Theme.View

</div>

<div class="line">

<span id="l00338"></span><span class="lineno"> 338</span>

</div>

<div class="line">

<span id="l00339"></span><span class="lineno"> 339</span>
onIsMenuChanged: drawerOpen = <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00340"></span><span class="lineno"> 340</span>

</div>

<div class="line">

<span id="l00341"></span><span class="lineno"> 341</span> collapsedSize:
collapsedSizeHint.implicitWidth

</div>

<div class="line">

<span id="l00342"></span><span class="lineno"> 342</span>

</div>

<div class="line">

<span id="l00343"></span><span class="lineno"> 343</span>
handleOpenIcon.name:
<span class="stringliteral">"window-close-symbolic"</span>

</div>

<div class="line">

<span id="l00344"></span><span class="lineno"> 344</span>
handleClosedIcon.name:
<span class="stringliteral">"application-menu-symbolic"</span>

</div>

<div class="line">

<span id="l00345"></span><span class="lineno"> 345</span>

</div>

<div class="line">

<span id="l00346"></span><span class="lineno"> 346</span> Component {

</div>

<div class="line">

<span id="l00347"></span><span class="lineno"> 347</span> id:
menuComponent

</div>

<div class="line">

<span id="l00348"></span><span class="lineno"> 348</span>

</div>

<div class="line">

<span id="l00349"></span><span class="lineno"> 349</span> ColumnLayout {

</div>

<div class="line">

<span id="l00350"></span><span class="lineno"> 350</span> id: menuColumn

</div>

<div class="line">

<span id="l00351"></span><span class="lineno"> 351</span>

</div>

<div class="line">

<span id="l00352"></span><span class="lineno"> 352</span>
<span class="keyword">property</span> alias model: actionsRepeater.model

</div>

<div class="line">

<span id="l00353"></span><span class="lineno"> 353</span>
<span class="keyword">property</span> T.Action current

</div>

<div class="line">

<span id="l00354"></span><span class="lineno"> 354</span>
<span class="keyword">property</span>
<span class="keywordtype">int</span> level: 0

</div>

<div class="line">

<span id="l00355"></span><span class="lineno"> 355</span>

</div>

<div class="line">

<span id="l00356"></span><span class="lineno"> 356</span> spacing: 0

</div>

<div class="line">

<span id="l00357"></span><span class="lineno"> 357</span>
Layout.maximumHeight: Layout.minimumHeight

</div>

<div class="line">

<span id="l00358"></span><span class="lineno"> 358</span>

</div>

<div class="line">

<span id="l00359"></span><span class="lineno"> 359</span>
QQC2.ItemDelegate {

</div>

<div class="line">

<span id="l00360"></span><span class="lineno"> 360</span> id: backItem

</div>

<div class="line">

<span id="l00361"></span><span class="lineno"> 361</span>

</div>

<div class="line">

<span id="l00362"></span><span class="lineno"> 362</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00363"></span><span class="lineno"> 363</span> visible:
menuColumn.level \> 0

</div>

<div class="line">

<span id="l00364"></span><span class="lineno"> 364</span> icon.name:
mirrored ? <span class="stringliteral">"go-previous-symbolic-rtl"</span>
: <span class="stringliteral">"go-previous-symbolic"</span>

</div>

<div class="line">

<span id="l00365"></span><span class="lineno"> 365</span>

</div>

<div class="line">

<span id="l00366"></span><span class="lineno"> 366</span> text:
Primitives.MnemonicData.richTextLabel

</div>

<div class="line">

<span id="l00367"></span><span class="lineno"> 367</span>
Accessible.name: Primitives.MnemonicData.plainTextLabel

</div>

<div class="line">

<span id="l00368"></span><span class="lineno"> 368</span>
activeFocusOnTab: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00369"></span><span class="lineno"> 369</span>

</div>

<div class="line">

<span id="l00370"></span><span class="lineno"> 370</span>
Primitives.MnemonicData.enabled: enabled && visible

</div>

<div class="line">

<span id="l00371"></span><span class="lineno"> 371</span>
Primitives.MnemonicData.controlType: Primitives.MnemonicData.MenuItem

</div>

<div class="line">

<span id="l00372"></span><span class="lineno"> 372</span>
Primitives.MnemonicData.label:
qsTr(<span class="stringliteral">"Back"</span>)

</div>

<div class="line">

<span id="l00373"></span><span class="lineno"> 373</span>

</div>

<div class="line">

<span id="l00374"></span><span class="lineno"> 374</span> onClicked:
stackView.pop()

</div>

<div class="line">

<span id="l00375"></span><span class="lineno"> 375</span>

</div>

<div class="line">

<span id="l00376"></span><span class="lineno"> 376</span>
Keys.onEnterPressed: stackView.pop()

</div>

<div class="line">

<span id="l00377"></span><span class="lineno"> 377</span>
Keys.onReturnPressed: stackView.pop()

</div>

<div class="line">

<span id="l00378"></span><span class="lineno"> 378</span>

</div>

<div class="line">

<span id="l00379"></span><span class="lineno"> 379</span>
Keys.onDownPressed: nextItemInFocusChain().focus = true

</div>

<div class="line">

<span id="l00380"></span><span class="lineno"> 380</span>
Keys.onUpPressed: nextItemInFocusChain(false).focus = true

</div>

<div class="line">

<span id="l00381"></span><span class="lineno"> 381</span> }

</div>

<div class="line">

<span id="l00382"></span><span class="lineno"> 382</span>

</div>

<div class="line">

<span id="l00383"></span><span class="lineno"> 383</span> Shortcut {

</div>

<div class="line">

<span id="l00384"></span><span class="lineno"> 384</span> sequence:
backItem.Primitives.MnemonicData.sequence

</div>

<div class="line">

<span id="l00385"></span><span class="lineno"> 385</span> onActivated:
backItem.clicked()

</div>

<div class="line">

<span id="l00386"></span><span class="lineno"> 386</span> }

</div>

<div class="line">

<span id="l00387"></span><span class="lineno"> 387</span>

</div>

<div class="line">

<span id="l00388"></span><span class="lineno"> 388</span> Repeater {

</div>

<div class="line">

<span id="l00389"></span><span class="lineno"> 389</span> id:
actionsRepeater

</div>

<div class="line">

<span id="l00390"></span><span class="lineno"> 390</span>

</div>

<div class="line">

<span id="l00391"></span><span class="lineno"> 391</span> readonly
<span class="keyword">property</span>
<span class="keywordtype">bool</span> withSections: {

</div>

<div class="line">

<span id="l00392"></span><span class="lineno"> 392</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
action of root.actions) {

</div>

<div class="line">

<span id="l00393"></span><span class="lineno"> 393</span>
<span class="keywordflow">if</span>
(action.hasOwnProperty(<span class="stringliteral">"expandible"</span>)
&& action.expandible) {

</div>

<div class="line">

<span id="l00394"></span><span class="lineno"> 394</span>
<span class="keywordflow">return</span>
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00395"></span><span class="lineno"> 395</span> }

</div>

<div class="line">

<span id="l00396"></span><span class="lineno"> 396</span> }

</div>

<div class="line">

<span id="l00397"></span><span class="lineno"> 397</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00398"></span><span class="lineno"> 398</span> }

</div>

<div class="line">

<span id="l00399"></span><span class="lineno"> 399</span>

</div>

<div class="line">

<span id="l00400"></span><span class="lineno"> 400</span> model:
root.actions

</div>

<div class="line">

<span id="l00401"></span><span class="lineno"> 401</span>

</div>

<div class="line">

<span id="l00402"></span><span class="lineno"> 402</span> delegate:
ActionDelegate {

</div>

<div class="line">

<span id="l00403"></span><span class="lineno"> 403</span> required
<span class="keyword">property</span> T.Action modelData

</div>

<div class="line">

<span id="l00404"></span><span class="lineno"> 404</span>

</div>

<div class="line">

<span id="l00405"></span><span class="lineno"> 405</span> tAction:
modelData

</div>

<div class="line">

<span id="l00406"></span><span class="lineno"> 406</span> withSections:
actionsRepeater.withSections

</div>

<div class="line">

<span id="l00407"></span><span class="lineno"> 407</span> backItem:
backItem

</div>

<div class="line">

<span id="l00408"></span><span class="lineno"> 408</span> }

</div>

<div class="line">

<span id="l00409"></span><span class="lineno"> 409</span> }

</div>

<div class="line">

<span id="l00410"></span><span class="lineno"> 410</span> }

</div>

<div class="line">

<span id="l00411"></span><span class="lineno"> 411</span> }

</div>

<div class="line">

<span id="l00412"></span><span class="lineno"> 412</span>

</div>

<div class="line">

<span id="l00413"></span><span class="lineno"> 413</span> component
ActionDelegate : ColumnLayout {

</div>

<div class="line">

<span id="l00414"></span><span class="lineno"> 414</span> id: delegate

</div>

<div class="line">

<span id="l00415"></span><span class="lineno"> 415</span>

</div>

<div class="line">

<span id="l00416"></span><span class="lineno"> 416</span> required
<span class="keyword">property</span>
<span class="keywordtype">int</span> index

</div>

<div class="line">

<span id="l00417"></span><span class="lineno"> 417</span> required
<span class="keyword">property</span> T.Action tAction

</div>

<div class="line">

<span id="l00418"></span><span class="lineno"> 418</span> required
<span class="keyword">property</span>
<span class="keywordtype">bool</span> withSections

</div>

<div class="line">

<span id="l00419"></span><span class="lineno"> 419</span>

</div>

<div class="line">

<span id="l00420"></span><span class="lineno"> 420</span>
<span class="keyword">property</span> Item backItem

</div>

<div class="line">

<span id="l00421"></span><span class="lineno"> 421</span>

</div>

<div class="line">

<span id="l00422"></span><span class="lineno"> 422</span> readonly
<span class="keyword">property</span> KC.Action kAction: tAction as
KC.Action

</div>

<div class="line">

<span id="l00423"></span><span class="lineno"> 423</span>

</div>

<div class="line">

<span id="l00424"></span><span class="lineno"> 424</span> readonly
<span class="keyword">property</span>
<span class="keywordtype">bool</span> isExpanded: {

</div>

<div class="line">

<span id="l00425"></span><span class="lineno"> 425</span>
<span class="keywordflow">return</span> !root.collapsed

</div>

<div class="line">

<span id="l00426"></span><span class="lineno"> 426</span> && kAction

</div>

<div class="line">

<span id="l00427"></span><span class="lineno"> 427</span> &&
kAction.expandible

</div>

<div class="line">

<span id="l00428"></span><span class="lineno"> 428</span> &&
kAction.children.length \> 0;

</div>

<div class="line">

<span id="l00429"></span><span class="lineno"> 429</span> }

</div>

<div class="line">

<span id="l00430"></span><span class="lineno"> 430</span>

</div>

<div class="line">

<span id="l00431"></span><span class="lineno"> 431</span> visible:
kAction?.visible ?? <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00432"></span><span class="lineno"> 432</span>

</div>

<div class="line">

<span id="l00433"></span><span class="lineno"> 433</span>
BaseGlobalDrawerActionItem {

</div>

<div class="line">

<span id="l00434"></span><span class="lineno"> 434</span>
Platform.Theme.colorSet: !root.modal && !root.collapsed &&
delegate.withSections

</div>

<div class="line">

<span id="l00435"></span><span class="lineno"> 435</span> ?
Platform.Theme.Window : parent.Platform.Theme.colorSet

</div>

<div class="line">

<span id="l00436"></span><span class="lineno"> 436</span>

</div>

<div class="line">

<span id="l00437"></span><span class="lineno"> 437</span> visible:
!delegate.isExpanded

</div>

<div class="line">

<span id="l00438"></span><span class="lineno"> 438</span>

</div>

<div class="line">

<span id="l00439"></span><span class="lineno"> 439</span> tAction:
delegate.tAction

</div>

<div class="line">

<span id="l00440"></span><span class="lineno"> 440</span>
drawerCollapsed: root.collapsed

</div>

<div class="line">

<span id="l00441"></span><span class="lineno"> 441</span>

</div>

<div class="line">

<span id="l00442"></span><span class="lineno"> 442</span>
onCheckedChanged: {

</div>

<div class="line">

<span id="l00443"></span><span class="lineno"> 443</span>
<span class="comment">// move every checked item into view</span>

</div>

<div class="line">

<span id="l00444"></span><span class="lineno"> 444</span>
<span class="keywordflow">if</span> (checked && topContent.height +
delegate.backItem.height + (delegate.index + 1) \* height -
mainFlickable.contentY \> mainFlickable.height) {

</div>

<div class="line">

<span id="l00445"></span><span class="lineno"> 445</span>
mainFlickable.contentY += height

</div>

<div class="line">

<span id="l00446"></span><span class="lineno"> 446</span> }

</div>

<div class="line">

<span id="l00447"></span><span class="lineno"> 447</span> }

</div>

<div class="line">

<span id="l00448"></span><span class="lineno"> 448</span>

</div>

<div class="line">

<span id="l00449"></span><span class="lineno"> 449</span>
onFocusChanged: {

</div>

<div class="line">

<span id="l00450"></span><span class="lineno"> 450</span>
<span class="keywordflow">if</span> (focus) {

</div>

<div class="line">

<span id="l00451"></span><span class="lineno"> 451</span>
root.ensureVisible (delegate, topContent.height +
(delegate.backItem.visible ? delegate.backItem.height : 0))

</div>

<div class="line">

<span id="l00452"></span><span class="lineno"> 452</span> }

</div>

<div class="line">

<span id="l00453"></span><span class="lineno"> 453</span> }

</div>

<div class="line">

<span id="l00454"></span><span class="lineno"> 454</span> }

</div>

<div class="line">

<span id="l00455"></span><span class="lineno"> 455</span>

</div>

<div class="line">

<span id="l00456"></span><span class="lineno"> 456</span> Item {

</div>

<div class="line">

<span id="l00457"></span><span class="lineno"> 457</span> id: headerItem

</div>

<div class="line">

<span id="l00458"></span><span class="lineno"> 458</span>

</div>

<div class="line">

<span id="l00459"></span><span class="lineno"> 459</span> visible:
delegate.isExpanded

</div>

<div class="line">

<span id="l00460"></span><span class="lineno"> 460</span>
implicitHeight: sectionHeader.implicitHeight

</div>

<div class="line">

<span id="l00461"></span><span class="lineno"> 461</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00462"></span><span class="lineno"> 462</span>

</div>

<div class="line">

<span id="l00463"></span><span class="lineno"> 463</span>
KC.ListSectionHeader {

</div>

<div class="line">

<span id="l00464"></span><span class="lineno"> 464</span> id:
sectionHeader

</div>

<div class="line">

<span id="l00465"></span><span class="lineno"> 465</span>

</div>

<div class="line">

<span id="l00466"></span><span class="lineno"> 466</span> anchors.fill:
parent

</div>

<div class="line">

<span id="l00467"></span><span class="lineno"> 467</span>
Platform.Theme.colorSet: root.modal ? Platform.Theme.View :
Platform.Theme.Window

</div>

<div class="line">

<span id="l00468"></span><span class="lineno"> 468</span>

</div>

<div class="line">

<span id="l00469"></span><span class="lineno"> 469</span> contentItem:
RowLayout {

</div>

<div class="line">

<span id="l00470"></span><span class="lineno"> 470</span> spacing:
sectionHeader.spacing

</div>

<div class="line">

<span id="l00471"></span><span class="lineno"> 471</span>

</div>

<div class="line">

<span id="l00472"></span><span class="lineno"> 472</span>
Primitives.Icon {

</div>

<div class="line">

<span id="l00473"></span><span class="lineno"> 473</span>
<span class="keyword">property</span>
<span class="keywordtype">int</span> size:
Platform.Units.iconSizes.smallMedium

</div>

<div class="line">

<span id="l00474"></span><span class="lineno"> 474</span>
Layout.minimumHeight: size

</div>

<div class="line">

<span id="l00475"></span><span class="lineno"> 475</span>
Layout.maximumHeight: size

</div>

<div class="line">

<span id="l00476"></span><span class="lineno"> 476</span>
Layout.minimumWidth: size

</div>

<div class="line">

<span id="l00477"></span><span class="lineno"> 477</span>
Layout.maximumWidth: size

</div>

<div class="line">

<span id="l00478"></span><span class="lineno"> 478</span> source:
delegate.tAction.icon.name \|\| delegate.tAction.icon.source

</div>

<div class="line">

<span id="l00479"></span><span class="lineno"> 479</span> }

</div>

<div class="line">

<span id="l00480"></span><span class="lineno"> 480</span>

</div>

<div class="line">

<span id="l00481"></span><span class="lineno"> 481</span> KC.Heading {

</div>

<div class="line">

<span id="l00482"></span><span class="lineno"> 482</span> level: 4

</div>

<div class="line">

<span id="l00483"></span><span class="lineno"> 483</span> text:
delegate.tAction.text

</div>

<div class="line">

<span id="l00484"></span><span class="lineno"> 484</span> elide:
Text.ElideRight

</div>

<div class="line">

<span id="l00485"></span><span class="lineno"> 485</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00486"></span><span class="lineno"> 486</span> }

</div>

<div class="line">

<span id="l00487"></span><span class="lineno"> 487</span> }

</div>

<div class="line">

<span id="l00488"></span><span class="lineno"> 488</span> }

</div>

<div class="line">

<span id="l00489"></span><span class="lineno"> 489</span> }

</div>

<div class="line">

<span id="l00490"></span><span class="lineno"> 490</span>

</div>

<div class="line">

<span id="l00491"></span><span class="lineno"> 491</span> Repeater {

</div>

<div class="line">

<span id="l00492"></span><span class="lineno"> 492</span> model:
delegate.isExpanded ? (delegate.kAction?.children ?? null) : null

</div>

<div class="line">

<span id="l00493"></span><span class="lineno"> 493</span>

</div>

<div class="line">

<span id="l00494"></span><span class="lineno"> 494</span>
NestedActionDelegate {

</div>

<div class="line">

<span id="l00495"></span><span class="lineno"> 495</span> required
property T.<a href="classAction.html" class="code hl_class">Action</a>
modelData

</div>

<div class="line">

<span id="l00496"></span><span class="lineno"> 496</span>

</div>

<div class="line">

<span id="l00497"></span><span class="lineno"> 497</span> tAction:
modelData

</div>

<div class="line">

<span id="l00498"></span><span class="lineno"> 498</span> withSections:
delegate.withSections

</div>

<div class="line">

<span id="l00499"></span><span class="lineno"> 499</span> }

</div>

<div class="line">

<span id="l00500"></span><span class="lineno"> 500</span> }

</div>

<div class="line">

<span id="l00501"></span><span class="lineno"> 501</span> }

</div>

<div class="line">

<span id="l00502"></span><span class="lineno"> 502</span>

</div>

<div class="line">

<span id="l00503"></span><span class="lineno"> 503</span> component
BaseGlobalDrawerActionItem: KP.GlobalDrawerActionItem {

</div>

<div class="line">

<span id="l00504"></span><span class="lineno"> 504</span> id: actionItem

</div>

<div class="line">

<span id="l00505"></span><span class="lineno"> 505</span>
drawerCollapsed: root.collapsed

</div>

<div class="line">

<span id="l00506"></span><span class="lineno"> 506</span>
Layout.fillWidth: true

</div>

<div class="line">

<span id="l00507"></span><span class="lineno"> 507</span>

</div>

<div class="line">

<span id="l00508"></span><span class="lineno"> 508</span>
onActionsMenuVisibleChanged: visible =\> {

</div>

<div class="line">

<span id="l00509"></span><span class="lineno"> 509</span>
<span class="keywordflow">if</span> (visible) {

</div>

<div class="line">

<span id="l00510"></span><span class="lineno"> 510</span>
stackView.openSubMenu = actionItem.actionsMenu;

</div>

<div class="line">

<span id="l00511"></span><span class="lineno"> 511</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (stackView.openSubMenu ===
actionItem.actionsMenu) {

</div>

<div class="line">

<span id="l00512"></span><span class="lineno"> 512</span>
stackView.openSubMenu = null;

</div>

<div class="line">

<span id="l00513"></span><span class="lineno"> 513</span> }

</div>

<div class="line">

<span id="l00514"></span><span class="lineno"> 514</span> }

</div>

<div class="line">

<span id="l00515"></span><span class="lineno"> 515</span>

</div>

<div class="line">

<span id="l00516"></span><span class="lineno"> 516</span>
onActionTriggered: {

</div>

<div class="line">

<span id="l00517"></span><span class="lineno"> 517</span>
<span class="keywordflow">if</span> (hasChildren) {

</div>

<div class="line">

<span id="l00518"></span><span class="lineno"> 518</span>
<span class="keywordflow">if</span> (root.collapsed) {

</div>

<div class="line">

<span id="l00519"></span><span class="lineno"> 519</span>
<span class="keywordflow">if</span> (actionsMenu.actions.length \> 0 &&
!actionsMenu.visible) {

</div>

<div class="line">

<span id="l00520"></span><span class="lineno"> 520</span>
stackView.openSubMenu = actionsMenu;

</div>

<div class="line">

<span id="l00521"></span><span class="lineno"> 521</span>
actionsMenu.popup(<span class="keyword">this</span>, width, 0);

</div>

<div class="line">

<span id="l00522"></span><span class="lineno"> 522</span> }

</div>

<div class="line">

<span id="l00523"></span><span class="lineno"> 523</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00524"></span><span class="lineno"> 524</span>
stackView.push(menuComponent, {

</div>

<div class="line">

<span id="l00525"></span><span class="lineno"> 525</span> model:
kAction?.children ?? \[\],

</div>

<div class="line">

<span id="l00526"></span><span class="lineno"> 526</span> level: level +
1,

</div>

<div class="line">

<span id="l00527"></span><span class="lineno"> 527</span> current:
tAction,

</div>

<div class="line">

<span id="l00528"></span><span class="lineno"> 528</span> });

</div>

<div class="line">

<span id="l00529"></span><span class="lineno"> 529</span> }

</div>

<div class="line">

<span id="l00530"></span><span class="lineno"> 530</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (root.resetMenuOnTriggered) {

</div>

<div class="line">

<span id="l00531"></span><span class="lineno"> 531</span>
root.resetMenu();

</div>

<div class="line">

<span id="l00532"></span><span class="lineno"> 532</span> }

</div>

<div class="line">

<span id="l00533"></span><span class="lineno"> 533</span> }

</div>

<div class="line">

<span id="l00534"></span><span class="lineno"> 534</span>

</div>

<div class="line">

<span id="l00535"></span><span class="lineno"> 535</span>
onHoveredChanged: {

</div>

<div class="line">

<span id="l00536"></span><span class="lineno"> 536</span>
<span class="keywordflow">if</span> (!hovered) {

</div>

<div class="line">

<span id="l00537"></span><span class="lineno"> 537</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00538"></span><span class="lineno"> 538</span> }

</div>

<div class="line">

<span id="l00539"></span><span class="lineno"> 539</span>
<span class="keywordflow">if</span> (stackView.openSubMenu) {

</div>

<div class="line">

<span id="l00540"></span><span class="lineno"> 540</span>
stackView.openSubMenu.visible = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00541"></span><span class="lineno"> 541</span>

</div>

<div class="line">

<span id="l00542"></span><span class="lineno"> 542</span>
<span class="keywordflow">if</span> (actionsMenu.count \> 0) {

</div>

<div class="line">

<span id="l00543"></span><span class="lineno"> 543</span>
actionsMenu.popup(<span class="keyword">this</span>, width, 0);

</div>

<div class="line">

<span id="l00544"></span><span class="lineno"> 544</span> }

</div>

<div class="line">

<span id="l00545"></span><span class="lineno"> 545</span> }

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

<span id="l00549"></span><span class="lineno"> 549</span> component
NestedActionDelegate : BaseGlobalDrawerActionItem {

</div>

<div class="line">

<span id="l00550"></span><span class="lineno"> 550</span> required
<span class="keyword">property</span>
<span class="keywordtype">bool</span> withSections

</div>

<div class="line">

<span id="l00551"></span><span class="lineno"> 551</span>

</div>

<div class="line">

<span id="l00552"></span><span class="lineno"> 552</span> opacity:
!root.collapsed

</div>

<div class="line">

<span id="l00553"></span><span class="lineno"> 553</span> leftPadding:
withSections && !root.collapsed && !root.modal ? padding \* 2 : padding
\* 4

</div>

<div class="line">

<span id="l00554"></span><span class="lineno"> 554</span> }

</div>

<div class="line">

<span id="l00555"></span><span class="lineno"> 555</span>

</div>

<div class="line">

<span id="l00556"></span><span class="lineno"> 556</span> contentItem:
KL.HeaderFooterLayout {

</div>

<div class="line">

<span id="l00557"></span><span class="lineno"> 557</span> id: mainLayout

</div>

<div class="line">

<span id="l00558"></span><span class="lineno"> 558</span>

</div>

<div class="line">

<span id="l00559"></span><span class="lineno"> 559</span> anchors {

</div>

<div class="line">

<span id="l00560"></span><span class="lineno"> 560</span> fill: parent

</div>

<div class="line">

<span id="l00561"></span><span class="lineno"> 561</span> topMargin:
(root.collapsed && !root.showHeaderWhenCollapsed ? -contentItem.y : 0) +
root.topPadding

</div>

<div class="line">

<span id="l00562"></span><span class="lineno"> 562</span> bottomMargin:
root.bottomPadding

</div>

<div class="line">

<span id="l00563"></span><span class="lineno"> 563</span> leftMargin:
root.leftPadding

</div>

<div class="line">

<span id="l00564"></span><span class="lineno"> 564</span> rightMargin:
root.rightPadding

</div>

<div class="line">

<span id="l00565"></span><span class="lineno"> 565</span> }

</div>

<div class="line">

<span id="l00566"></span><span class="lineno"> 566</span>

</div>

<div class="line">

<span id="l00567"></span><span class="lineno"> 567</span> Behavior on
anchors.topMargin {

</div>

<div class="line">

<span id="l00568"></span><span class="lineno"> 568</span>
NumberAnimation {

</div>

<div class="line">

<span id="l00569"></span><span class="lineno"> 569</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00570"></span><span class="lineno"> 570</span> easing.type:
Easing.InOutQuad

</div>

<div class="line">

<span id="l00571"></span><span class="lineno"> 571</span> }

</div>

<div class="line">

<span id="l00572"></span><span class="lineno"> 572</span> }

</div>

<div class="line">

<span id="l00573"></span><span class="lineno"> 573</span>

</div>

<div class="line">

<span id="l00574"></span><span class="lineno"> 574</span> header:
RowLayout {

</div>

<div class="line">

<span id="l00575"></span><span class="lineno"> 575</span> visible:
root.title.length \> 0 \|\| Boolean(root.titleIcon)

</div>

<div class="line">

<span id="l00576"></span><span class="lineno"> 576</span> spacing:
Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00577"></span><span class="lineno"> 577</span>

</div>

<div class="line">

<span id="l00578"></span><span class="lineno"> 578</span>
Primitives.<a href="classIcon.html" class="code hl_class">Icon</a> {

</div>

<div class="line">

<span id="l00579"></span><span class="lineno"> 579</span> source:
root.titleIcon

</div>

<div class="line">

<span id="l00580"></span><span class="lineno"> 580</span> }

</div>

<div class="line">

<span id="l00581"></span><span class="lineno"> 581</span>

</div>

<div class="line">

<span id="l00582"></span><span class="lineno"> 582</span>
KC.<a href="classHeading.html" class="code hl_class">Heading</a> {

</div>

<div class="line">

<span id="l00583"></span><span class="lineno"> 583</span> text:
root.title

</div>

<div class="line">

<span id="l00584"></span><span class="lineno"> 584</span> elide:
Text.ElideRight

</div>

<div class="line">

<span id="l00585"></span><span class="lineno"> 585</span> visible:
!root.collapsed

</div>

<div class="line">

<span id="l00586"></span><span class="lineno"> 586</span>
Layout.fillWidth: true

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

<span id="l00590"></span><span class="lineno"> 590</span> contentItem:
QQC2.ScrollView {

</div>

<div class="line">

<span id="l00591"></span><span class="lineno"> 591</span> id: scrollView

</div>

<div class="line">

<span id="l00592"></span><span class="lineno"> 592</span>

</div>

<div class="line">

<span id="l00593"></span><span class="lineno"> 593</span>
<span class="comment">//ensure the attached property exists</span>

</div>

<div class="line">

<span id="l00594"></span><span class="lineno"> 594</span>
Platform.Theme.inherit: true

</div>

<div class="line">

<span id="l00595"></span><span class="lineno"> 595</span>

</div>

<div class="line">

<span id="l00596"></span><span class="lineno"> 596</span>
<span class="comment">// HACK: workaround for
https://bugreports.qt.io/browse/QTBUG-83890</span>

</div>

<div class="line">

<span id="l00597"></span><span class="lineno"> 597</span>
QQC2.ScrollBar.horizontal.policy: QQC2.ScrollBar.AlwaysOff

</div>

<div class="line">

<span id="l00598"></span><span class="lineno"> 598</span>

</div>

<div class="line">

<span id="l00599"></span><span class="lineno"> 599</span> implicitWidth:
Math.min(mainColumn.implicitWidth, root.parent.width \* 0.8)

</div>

<div class="line">

<span id="l00600"></span><span class="lineno"> 600</span> Behavior on
implicitWidth {

</div>

<div class="line">

<span id="l00601"></span><span class="lineno"> 601</span>
NumberAnimation {

</div>

<div class="line">

<span id="l00602"></span><span class="lineno"> 602</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00603"></span><span class="lineno"> 603</span> easing.type:
Easing.InOutQuad

</div>

<div class="line">

<span id="l00604"></span><span class="lineno"> 604</span> }

</div>

<div class="line">

<span id="l00605"></span><span class="lineno"> 605</span> }

</div>

<div class="line">

<span id="l00606"></span><span class="lineno"> 606</span> Flickable {

</div>

<div class="line">

<span id="l00607"></span><span class="lineno"> 607</span> id:
mainFlickable

</div>

<div class="line">

<span id="l00608"></span><span class="lineno"> 608</span>

</div>

<div class="line">

<span id="l00609"></span><span class="lineno"> 609</span> contentWidth:
width

</div>

<div class="line">

<span id="l00610"></span><span class="lineno"> 610</span> contentHeight:
mainColumn.Layout.minimumHeight

</div>

<div class="line">

<span id="l00611"></span><span class="lineno"> 611</span>

</div>

<div class="line">

<span id="l00612"></span><span class="lineno"> 612</span> clip:
(mainLayout.header?.visible ?? false) \|\| (mainLayout.footer?.visible
?? false)

</div>

<div class="line">

<span id="l00613"></span><span class="lineno"> 613</span>

</div>

<div class="line">

<span id="l00614"></span><span class="lineno"> 614</span> ColumnLayout {

</div>

<div class="line">

<span id="l00615"></span><span class="lineno"> 615</span> id: mainColumn

</div>

<div class="line">

<span id="l00616"></span><span class="lineno"> 616</span> width:
mainFlickable.width

</div>

<div class="line">

<span id="l00617"></span><span class="lineno"> 617</span> spacing: 0

</div>

<div class="line">

<span id="l00618"></span><span class="lineno"> 618</span> height:
Math.max(scrollView.height, Layout.minimumHeight)

</div>

<div class="line">

<span id="l00619"></span><span class="lineno"> 619</span>

</div>

<div class="line">

<span id="l00620"></span><span class="lineno"> 620</span>
<span class="comment">// This item exists only as size hint for the
collapsed size</span>

</div>

<div class="line">

<span id="l00621"></span><span class="lineno"> 621</span>
<span class="comment">// In order to be sure on the collapsed width we
want,</span>

</div>

<div class="line">

<span id="l00622"></span><span class="lineno"> 622</span>
<span class="comment">// we need an actual dummy item that can be
referenced to get a size hint</span>

</div>

<div class="line">

<span id="l00623"></span><span class="lineno"> 623</span>
QQC2.ItemDelegate {

</div>

<div class="line">

<span id="l00624"></span><span class="lineno"> 624</span> id:
collapsedSizeHint

</div>

<div class="line">

<span id="l00625"></span><span class="lineno"> 625</span> icon.name:
<span class="stringliteral">"sidebar-expand-left"</span>

</div>

<div class="line">

<span id="l00626"></span><span class="lineno"> 626</span> visible: false

</div>

<div class="line">

<span id="l00627"></span><span class="lineno"> 627</span>
Accessible.ignored: true

</div>

<div class="line">

<span id="l00628"></span><span class="lineno"> 628</span> }

</div>

<div class="line">

<span id="l00629"></span><span class="lineno"> 629</span>

</div>

<div class="line">

<span id="l00630"></span><span class="lineno"> 630</span> ColumnLayout {

</div>

<div class="line">

<span id="l00631"></span><span class="lineno"> 631</span> id: topContent

</div>

<div class="line">

<span id="l00632"></span><span class="lineno"> 632</span>

</div>

<div class="line">

<span id="l00633"></span><span class="lineno"> 633</span> spacing: 0

</div>

<div class="line">

<span id="l00634"></span><span class="lineno"> 634</span>

</div>

<div class="line">

<span id="l00635"></span><span class="lineno"> 635</span>
Layout.alignment: Qt.AlignHCenter \| Qt.AlignTop

</div>

<div class="line">

<span id="l00636"></span><span class="lineno"> 636</span>
Layout.leftMargin: root.leftPadding

</div>

<div class="line">

<span id="l00637"></span><span class="lineno"> 637</span>
Layout.rightMargin: root.rightPadding

</div>

<div class="line">

<span id="l00638"></span><span class="lineno"> 638</span>
Layout.bottomMargin: Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00639"></span><span class="lineno"> 639</span>
Layout.topMargin: root.topPadding

</div>

<div class="line">

<span id="l00640"></span><span class="lineno"> 640</span>
Layout.fillWidth: true

</div>

<div class="line">

<span id="l00641"></span><span class="lineno"> 641</span>
Layout.fillHeight: true

</div>

<div class="line">

<span id="l00642"></span><span class="lineno"> 642</span>
Layout.preferredHeight: implicitHeight \* opacity

</div>

<div class="line">

<span id="l00643"></span><span class="lineno"> 643</span>
<span class="comment">// NOTE: why this? just Layout.fillWidth: true
doesn't seem sufficient</span>

</div>

<div class="line">

<span id="l00644"></span><span class="lineno"> 644</span>
<span class="comment">// as items are added only after this column
creation</span>

</div>

<div class="line">

<span id="l00645"></span><span class="lineno"> 645</span>
Layout.minimumWidth: parent.width - root.leftPadding - root.rightPadding

</div>

<div class="line">

<span id="l00646"></span><span class="lineno"> 646</span>

</div>

<div class="line">

<span id="l00647"></span><span class="lineno"> 647</span> visible:
children.length \> 0 && childrenRect.height \> 0 && opacity \> 0

</div>

<div class="line">

<span id="l00648"></span><span class="lineno"> 648</span> opacity:
!root.collapsed \|\| root.showTopContentWhenCollapsed

</div>

<div class="line">

<span id="l00649"></span><span class="lineno"> 649</span>

</div>

<div class="line">

<span id="l00650"></span><span class="lineno"> 650</span> Behavior on
opacity {

</div>

<div class="line">

<span id="l00651"></span><span class="lineno"> 651</span>
<span class="comment">// not an animator as is binded</span>

</div>

<div class="line">

<span id="l00652"></span><span class="lineno"> 652</span>
NumberAnimation {

</div>

<div class="line">

<span id="l00653"></span><span class="lineno"> 653</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00654"></span><span class="lineno"> 654</span> easing.type:
Easing.InOutQuad

</div>

<div class="line">

<span id="l00655"></span><span class="lineno"> 655</span> }

</div>

<div class="line">

<span id="l00656"></span><span class="lineno"> 656</span> }

</div>

<div class="line">

<span id="l00657"></span><span class="lineno"> 657</span> }

</div>

<div class="line">

<span id="l00658"></span><span class="lineno"> 658</span>

</div>

<div class="line">

<span id="l00659"></span><span class="lineno"> 659</span> T.StackView {

</div>

<div class="line">

<span id="l00660"></span><span class="lineno"> 660</span> id: stackView

</div>

<div class="line">

<span id="l00661"></span><span class="lineno"> 661</span>

</div>

<div class="line">

<span id="l00662"></span><span class="lineno"> 662</span> property
KP.ActionsMenu openSubMenu

</div>

<div class="line">

<span id="l00663"></span><span class="lineno"> 663</span>

</div>

<div class="line">

<span id="l00664"></span><span class="lineno"> 664</span> clip: true

</div>

<div class="line">

<span id="l00665"></span><span class="lineno"> 665</span>
Layout.fillWidth: true

</div>

<div class="line">

<span id="l00666"></span><span class="lineno"> 666</span>
Layout.minimumHeight: currentItem ? currentItem.implicitHeight : 0

</div>

<div class="line">

<span id="l00667"></span><span class="lineno"> 667</span>
Layout.maximumHeight: Layout.minimumHeight

</div>

<div class="line">

<span id="l00668"></span><span class="lineno"> 668</span>

</div>

<div class="line">

<span id="l00669"></span><span class="lineno"> 669</span> initialItem:
menuComponent

</div>

<div class="line">

<span id="l00670"></span><span class="lineno"> 670</span> implicitWidth:
currentItem.implicitWidth

</div>

<div class="line">

<span id="l00671"></span><span class="lineno"> 671</span>

</div>

<div class="line">

<span id="l00672"></span><span class="lineno"> 672</span>
<span class="comment">// NOTE: it's important those are NumberAnimation
and not XAnimators</span>

</div>

<div class="line">

<span id="l00673"></span><span class="lineno"> 673</span>
<span class="comment">// as while the animation is running the drawer
may close, and</span>

</div>

<div class="line">

<span id="l00674"></span><span class="lineno"> 674</span>
<span class="comment">// the animator would stop when not drawing see
BUG 381576</span>

</div>

<div class="line">

<span id="l00675"></span><span class="lineno"> 675</span> popEnter:
Transition {

</div>

<div class="line">

<span id="l00676"></span><span class="lineno"> 676</span>
ParallelAnimation {

</div>

<div class="line">

<span id="l00677"></span><span class="lineno"> 677</span>
NumberAnimation { property: <span class="stringliteral">"x"</span>;
from: (stackView.mirrored ? -1 : 1) \* -stackView.width; to: 0;
duration: Platform.Units.veryLongDuration;
easing.<a href="classHeading.html#aad0b3b60fc153728c81c94e33fab0e77"
class="code hl_property">type</a>: Easing.OutCubic }

</div>

<div class="line">

<span id="l00678"></span><span class="lineno"> 678</span>
NumberAnimation { property:
<span class="stringliteral">"opacity"</span>; from: 0; to: 1; duration:
Platform.Units.veryLongDuration; easing.type: Easing.OutCubic }

</div>

<div class="line">

<span id="l00679"></span><span class="lineno"> 679</span> }

</div>

<div class="line">

<span id="l00680"></span><span class="lineno"> 680</span> }

</div>

<div class="line">

<span id="l00681"></span><span class="lineno"> 681</span>

</div>

<div class="line">

<span id="l00682"></span><span class="lineno"> 682</span> popExit:
Transition {

</div>

<div class="line">

<span id="l00683"></span><span class="lineno"> 683</span>
ParallelAnimation {

</div>

<div class="line">

<span id="l00684"></span><span class="lineno"> 684</span>
NumberAnimation { property: <span class="stringliteral">"x"</span>;
from: 0; to: (stackView.mirrored ? -1 : 1) \* stackView.width; duration:
Platform.Units.veryLongDuration; easing.type: Easing.OutCubic }

</div>

<div class="line">

<span id="l00685"></span><span class="lineno"> 685</span>
NumberAnimation { property:
<span class="stringliteral">"opacity"</span>; from: 1; to: 0; duration:
Platform.Units.veryLongDuration; easing.type: Easing.OutCubic }

</div>

<div class="line">

<span id="l00686"></span><span class="lineno"> 686</span> }

</div>

<div class="line">

<span id="l00687"></span><span class="lineno"> 687</span> }

</div>

<div class="line">

<span id="l00688"></span><span class="lineno"> 688</span>

</div>

<div class="line">

<span id="l00689"></span><span class="lineno"> 689</span> pushEnter:
Transition {

</div>

<div class="line">

<span id="l00690"></span><span class="lineno"> 690</span>
ParallelAnimation {

</div>

<div class="line">

<span id="l00691"></span><span class="lineno"> 691</span>
NumberAnimation { property: <span class="stringliteral">"x"</span>;
from: (stackView.mirrored ? -1 : 1) \* stackView.width; to: 0; duration:
Platform.Units.veryLongDuration; easing.type: Easing.OutCubic }

</div>

<div class="line">

<span id="l00692"></span><span class="lineno"> 692</span>
NumberAnimation { property:
<span class="stringliteral">"opacity"</span>; from: 0; to: 1; duration:
Platform.Units.veryLongDuration; easing.type: Easing.OutCubic }

</div>

<div class="line">

<span id="l00693"></span><span class="lineno"> 693</span> }

</div>

<div class="line">

<span id="l00694"></span><span class="lineno"> 694</span> }

</div>

<div class="line">

<span id="l00695"></span><span class="lineno"> 695</span>

</div>

<div class="line">

<span id="l00696"></span><span class="lineno"> 696</span> pushExit:
Transition {

</div>

<div class="line">

<span id="l00697"></span><span class="lineno"> 697</span>
ParallelAnimation {

</div>

<div class="line">

<span id="l00698"></span><span class="lineno"> 698</span>
NumberAnimation { property: <span class="stringliteral">"x"</span>;
from: 0; to: (stackView.mirrored ? -1 : 1) \* -stackView.width;
duration: Platform.Units.veryLongDuration; easing.type: Easing.OutCubic
}

</div>

<div class="line">

<span id="l00699"></span><span class="lineno"> 699</span>
NumberAnimation { property:
<span class="stringliteral">"opacity"</span>; from: 1; to: 0; duration:
Platform.Units.veryLongDuration; easing.type: Easing.OutCubic }

</div>

<div class="line">

<span id="l00700"></span><span class="lineno"> 700</span> }

</div>

<div class="line">

<span id="l00701"></span><span class="lineno"> 701</span> }

</div>

<div class="line">

<span id="l00702"></span><span class="lineno"> 702</span>

</div>

<div class="line">

<span id="l00703"></span><span class="lineno"> 703</span> replaceEnter:
Transition {

</div>

<div class="line">

<span id="l00704"></span><span class="lineno"> 704</span>
ParallelAnimation {

</div>

<div class="line">

<span id="l00705"></span><span class="lineno"> 705</span>
NumberAnimation { property: <span class="stringliteral">"x"</span>;
from: (stackView.mirrored ? -1 : 1) \* stackView.width; to: 0; duration:
Platform.Units.veryLongDuration; easing.type: Easing.OutCubic }

</div>

<div class="line">

<span id="l00706"></span><span class="lineno"> 706</span>
NumberAnimation { property:
<span class="stringliteral">"opacity"</span>; from: 0; to: 1; duration:
Platform.Units.veryLongDuration; easing.type: Easing.OutCubic }

</div>

<div class="line">

<span id="l00707"></span><span class="lineno"> 707</span> }

</div>

<div class="line">

<span id="l00708"></span><span class="lineno"> 708</span> }

</div>

<div class="line">

<span id="l00709"></span><span class="lineno"> 709</span>

</div>

<div class="line">

<span id="l00710"></span><span class="lineno"> 710</span> replaceExit:
Transition {

</div>

<div class="line">

<span id="l00711"></span><span class="lineno"> 711</span>
ParallelAnimation {

</div>

<div class="line">

<span id="l00712"></span><span class="lineno"> 712</span>
NumberAnimation { property: <span class="stringliteral">"x"</span>;
from: 0; to: (stackView.mirrored ? -1 : 1) \* -stackView.width;
duration: Platform.Units.veryLongDuration; easing.type: Easing.OutCubic
}

</div>

<div class="line">

<span id="l00713"></span><span class="lineno"> 713</span>
NumberAnimation { property:
<span class="stringliteral">"opacity"</span>; from: 0; to: 1; duration:
Platform.Units.veryLongDuration; easing.type: Easing.OutCubic }

</div>

<div class="line">

<span id="l00714"></span><span class="lineno"> 714</span> }

</div>

<div class="line">

<span id="l00715"></span><span class="lineno"> 715</span> }

</div>

<div class="line">

<span id="l00716"></span><span class="lineno"> 716</span> }

</div>

<div class="line">

<span id="l00717"></span><span class="lineno"> 717</span>

</div>

<div class="line">

<span id="l00718"></span><span class="lineno"> 718</span> Item {

</div>

<div class="line">

<span id="l00719"></span><span class="lineno"> 719</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00720"></span><span class="lineno"> 720</span>
Layout.fillHeight: root.actions.length \> 0

</div>

<div class="line">

<span id="l00721"></span><span class="lineno"> 721</span>
Layout.minimumHeight: Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00722"></span><span class="lineno"> 722</span> }

</div>

<div class="line">

<span id="l00723"></span><span class="lineno"> 723</span>

</div>

<div class="line">

<span id="l00724"></span><span class="lineno"> 724</span> ColumnLayout {

</div>

<div class="line">

<span id="l00725"></span><span class="lineno"> 725</span> id:
mainContent

</div>

<div class="line">

<span id="l00726"></span><span class="lineno"> 726</span>
Layout.alignment: Qt.AlignHCenter

</div>

<div class="line">

<span id="l00727"></span><span class="lineno"> 727</span>
Layout.leftMargin: root.leftPadding

</div>

<div class="line">

<span id="l00728"></span><span class="lineno"> 728</span>
Layout.rightMargin: root.rightPadding

</div>

<div class="line">

<span id="l00729"></span><span class="lineno"> 729</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00730"></span><span class="lineno"> 730</span>
Layout.fillHeight: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00731"></span><span class="lineno"> 731</span>
<span class="comment">// NOTE: why this? just Layout.fillWidth: true
doesn't seem sufficient</span>

</div>

<div class="line">

<span id="l00732"></span><span class="lineno"> 732</span>
<span class="comment">// as items are added only after this column
creation</span>

</div>

<div class="line">

<span id="l00733"></span><span class="lineno"> 733</span>
Layout.minimumWidth: parent.width - root.leftPadding - root.rightPadding

</div>

<div class="line">

<span id="l00734"></span><span class="lineno"> 734</span> visible:
children.length \> 0 && (opacity \> 0 \|\| mainContentAnimator.running)

</div>

<div class="line">

<span id="l00735"></span><span class="lineno"> 735</span> opacity:
!root.collapsed \|\| root.showContentWhenCollapsed

</div>

<div class="line">

<span id="l00736"></span><span class="lineno"> 736</span> Behavior on
opacity {

</div>

<div class="line">

<span id="l00737"></span><span class="lineno"> 737</span>
OpacityAnimator {

</div>

<div class="line">

<span id="l00738"></span><span class="lineno"> 738</span> id:
mainContentAnimator

</div>

<div class="line">

<span id="l00739"></span><span class="lineno"> 739</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00740"></span><span class="lineno"> 740</span> easing.type:
Easing.InOutQuad

</div>

<div class="line">

<span id="l00741"></span><span class="lineno"> 741</span> }

</div>

<div class="line">

<span id="l00742"></span><span class="lineno"> 742</span> }

</div>

<div class="line">

<span id="l00743"></span><span class="lineno"> 743</span> }

</div>

<div class="line">

<span id="l00744"></span><span class="lineno"> 744</span>

</div>

<div class="line">

<span id="l00745"></span><span class="lineno"> 745</span> Item {

</div>

<div class="line">

<span id="l00746"></span><span class="lineno"> 746</span>
Layout.minimumWidth: Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00747"></span><span class="lineno"> 747</span>
Layout.minimumHeight: root.bottomPadding

</div>

<div class="line">

<span id="l00748"></span><span class="lineno"> 748</span> }

</div>

<div class="line">

<span id="l00749"></span><span class="lineno"> 749</span>

</div>

<div class="line">

<span id="l00750"></span><span class="lineno"> 750</span>
QQC2.ToolButton {

</div>

<div class="line">

<span id="l00751"></span><span class="lineno"> 751</span>
Layout.fillWidth: true

</div>

<div class="line">

<span id="l00752"></span><span class="lineno"> 752</span>

</div>

<div class="line">

<span id="l00753"></span><span class="lineno"> 753</span> icon.name: {

</div>

<div class="line">

<span id="l00754"></span><span class="lineno"> 754</span>
<span class="keywordflow">if</span> (root.collapsible &&
root.collapseButtonVisible) {

</div>

<div class="line">

<span id="l00755"></span><span class="lineno"> 755</span>
<span class="comment">// Check for edge regardless of
RTL/locale/mirrored status,</span>

</div>

<div class="line">

<span id="l00756"></span><span class="lineno"> 756</span>
<span class="comment">// because edge can be set externally.</span>

</div>

<div class="line">

<span id="l00757"></span><span class="lineno"> 757</span>
<span class="keyword">const</span> mirrored = root.edge ===
Qt.RightEdge;

</div>

<div class="line">

<span id="l00758"></span><span class="lineno"> 758</span>

</div>

<div class="line">

<span id="l00759"></span><span class="lineno"> 759</span>
<span class="keywordflow">if</span> (root.collapsed) {

</div>

<div class="line">

<span id="l00760"></span><span class="lineno"> 760</span>
<span class="keywordflow">return</span> mirrored ?
<span class="stringliteral">"sidebar-expand-right"</span> :
<span class="stringliteral">"sidebar-expand-left"</span>;

</div>

<div class="line">

<span id="l00761"></span><span class="lineno"> 761</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00762"></span><span class="lineno"> 762</span>
<span class="keywordflow">return</span> mirrored ?
<span class="stringliteral">"sidebar-collapse-right"</span> :
<span class="stringliteral">"sidebar-collapse-left"</span>;

</div>

<div class="line">

<span id="l00763"></span><span class="lineno"> 763</span> }

</div>

<div class="line">

<span id="l00764"></span><span class="lineno"> 764</span> }

</div>

<div class="line">

<span id="l00765"></span><span class="lineno"> 765</span>
<span class="keywordflow">return</span>
<span class="stringliteral">""</span>;

</div>

<div class="line">

<span id="l00766"></span><span class="lineno"> 766</span> }

</div>

<div class="line">

<span id="l00767"></span><span class="lineno"> 767</span>

</div>

<div class="line">

<span id="l00768"></span><span class="lineno"> 768</span> visible:
root.collapsible && root.collapseButtonVisible

</div>

<div class="line">

<span id="l00769"></span><span class="lineno"> 769</span> text:
root.collapsed ? <span class="stringliteral">""</span> :
qsTr(<span class="stringliteral">"Close Sidebar"</span>)

</div>

<div class="line">

<span id="l00770"></span><span class="lineno"> 770</span>

</div>

<div class="line">

<span id="l00771"></span><span class="lineno"> 771</span> onClicked:
root.collapsed = !root.collapsed

</div>

<div class="line">

<span id="l00772"></span><span class="lineno"> 772</span>

</div>

<div class="line">

<span id="l00773"></span><span class="lineno"> 773</span>
QQC2.ToolTip.visible: root.collapsed && (Platform.Settings.tabletMode ?
pressed : hovered)

</div>

<div class="line">

<span id="l00774"></span><span class="lineno"> 774</span>
QQC2.ToolTip.text: qsTr(<span class="stringliteral">"Open
Sidebar"</span>)

</div>

<div class="line">

<span id="l00775"></span><span class="lineno"> 775</span>
QQC2.ToolTip.delay: Platform.Units.toolTipDelay

</div>

<div class="line">

<span id="l00776"></span><span class="lineno"> 776</span> }

</div>

<div class="line">

<span id="l00777"></span><span class="lineno"> 777</span> }

</div>

<div class="line">

<span id="l00778"></span><span class="lineno"> 778</span> }

</div>

<div class="line">

<span id="l00779"></span><span class="lineno"> 779</span> }

</div>

<div class="line">

<span id="l00780"></span><span class="lineno"> 780</span> }

</div>

<div class="line">

<span id="l00781"></span><span class="lineno"> 781</span>}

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

<div id="aclassGlobalDrawer_html_a0a412959273b5ed75f0d64de64753558"
class="ttc">

<div class="ttname">

[GlobalDrawer::actions](classGlobalDrawer.html#a0a412959273b5ed75f0d64de64753558)

</div>

<div class="ttdeci">

listTAction actions

</div>

<div class="ttdoc">

This property holds the actions displayed in the drawer.

</div>

<div class="ttdef">

**Definition** [GlobalDrawer.qml:111](#l00111)

</div>

</div>

<div id="aclassGlobalDrawer_html_a193f9e76a4fc117ffca835d3db5218a6"
class="ttc">

<div class="ttname">

[GlobalDrawer::header](classGlobalDrawer.html#a193f9e76a4fc117ffca835d3db5218a6)

</div>

<div class="ttdeci">

alias header

</div>

<div class="ttdoc">

This property holds an item that will always be displayed at the top of
the drawer.

</div>

<div class="ttdef">

**Definition** [GlobalDrawer.qml:121](#l00121)

</div>

</div>

<div id="aclassGlobalDrawer_html_a68af582ddc4d8861016aad65bf78dd92"
class="ttc">

<div class="ttname">

[GlobalDrawer::collapseButtonVisible](classGlobalDrawer.html#a68af582ddc4d8861016aad65bf78dd92)

</div>

<div class="ttdeci">

bool collapseButtonVisible

</div>

<div class="ttdoc">

This property sets the visibility of the collapse button when the drawer
collapsible.

</div>

<div class="ttdef">

**Definition** [GlobalDrawer.qml:243](#l00243)

</div>

</div>

<div id="aclassGlobalDrawer_html_a6c6b4d6e5537a240d4e940c51eeb0a01"
class="ttc">

<div class="ttname">

[GlobalDrawer::footer](classGlobalDrawer.html#a6c6b4d6e5537a240d4e940c51eeb0a01)

</div>

<div class="ttdeci">

alias footer

</div>

<div class="ttdoc">

This property holds an item that will always be displayed at the bottom
of the drawer.

</div>

<div class="ttdef">

**Definition** [GlobalDrawer.qml:131](#l00131)

</div>

</div>

<div id="aclassGlobalDrawer_html_a9a024e533fbfa07237095802e4182092"
class="ttc">

<div class="ttname">

[GlobalDrawer::topContent](classGlobalDrawer.html#a9a024e533fbfa07237095802e4182092)

</div>

<div class="ttdeci">

alias topContent

</div>

<div class="ttdoc">

This property holds items that are displayed above the actions.

</div>

<div class="ttdef">

**Definition** [GlobalDrawer.qml:153](#l00153)

</div>

</div>

<div id="aclassGlobalDrawer_html_ac3d9113281d3f428321d875d12e35680"
class="ttc">

<div class="ttname">

[GlobalDrawer::showContentWhenCollapsed](classGlobalDrawer.html#ac3d9113281d3f428321d875d12e35680)

</div>

<div class="ttdeci">

bool showContentWhenCollapsed

</div>

<div class="ttdoc">

This property sets whether content items at the bottom should be shown.
when the drawer is collapsed ...

</div>

<div class="ttdef">

**Definition** [GlobalDrawer.qml:204](#l00204)

</div>

</div>

<div id="aclassGlobalDrawer_html_ac783775c3bdb516ab4ed6c8bdf386268"
class="ttc">

<div class="ttname">

[GlobalDrawer::showTopContentWhenCollapsed](classGlobalDrawer.html#ac783775c3bdb516ab4ed6c8bdf386268)

</div>

<div class="ttdeci">

bool showTopContentWhenCollapsed

</div>

<div class="ttdoc">

This property sets whether content items at the top should be shown.
when the drawer is collapsed as ...

</div>

<div class="ttdef">

**Definition** [GlobalDrawer.qml:190](#l00190)

</div>

</div>

<div id="aclassGlobalDrawer_html_aca4767aa71c79b1f5b03feb62f1d4906"
class="ttc">

<div class="ttname">

[GlobalDrawer::resetMenuOnTriggered](classGlobalDrawer.html#aca4767aa71c79b1f5b03feb62f1d4906)

</div>

<div class="ttdeci">

bool resetMenuOnTriggered

</div>

<div class="ttdoc">

This property sets whether activating a leaf action resets the menu to
show leaf's parent actions.

</div>

<div class="ttdef">

**Definition** [GlobalDrawer.qml:215](#l00215)

</div>

</div>

<div id="aclassGlobalDrawer_html_ae18b568f3ea08f1442bd1dfd87fe1aaa"
class="ttc">

<div class="ttname">

[GlobalDrawer::currentSubMenu](classGlobalDrawer.html#ae18b568f3ea08f1442bd1dfd87fe1aaa)

</div>

<div class="ttdeci">

TAction currentSubMenu

</div>

<div class="ttdoc">

This property points to the action acting as a submenu.

</div>

<div class="ttdef">

**Definition** [GlobalDrawer.qml:220](#l00220)

</div>

</div>

<div id="aclassGlobalDrawer_html_ae4d1ccf366c382b61ac976d94e051b4a"
class="ttc">

<div class="ttname">

[GlobalDrawer::resetMenu](classGlobalDrawer.html#ae4d1ccf366c382b61ac976d94e051b4a)

</div>

<div class="ttdeci">

void resetMenu()

</div>

<div class="ttdoc">

This function reverts the menu back to its initial state.

</div>

</div>

<div id="aclassGlobalDrawer_html_ae8e7da12ce457e1786765bb9379cbc8e"
class="ttc">

<div class="ttname">

[GlobalDrawer::isMenu](classGlobalDrawer.html#ae8e7da12ce457e1786765bb9379cbc8e)

</div>

<div class="ttdeci">

bool isMenu

</div>

<div class="ttdoc">

This property sets whether the drawer becomes a menu.

</div>

<div class="ttdef">

**Definition** [GlobalDrawer.qml:234](#l00234)

</div>

</div>

<div id="aclassGlobalDrawer_html_aeabcbeb4b6ee0b4fed6dc5ec55ee7798"
class="ttc">

<div class="ttname">

[GlobalDrawer::content](classGlobalDrawer.html#aeabcbeb4b6ee0b4fed6dc5ec55ee7798)

</div>

<div class="ttdeci">

alias content

</div>

<div class="ttdoc">

This property holds items that are displayed under the actions.

</div>

<div class="ttdef">

**Definition** [GlobalDrawer.qml:177](#l00177)

</div>

</div>

<div id="aclassHeading_html" class="ttc">

<div class="ttname">

[Heading](classHeading.html)

</div>

<div class="ttdoc">

A pre-formatted label used for titles and section headers.

</div>

<div class="ttdef">

**Definition**
[controls/Heading.qml:9](controls_2Heading_8qml_source.html#l00009)

</div>

</div>

<div id="aclassHeading_html_aad0b3b60fc153728c81c94e33fab0e77"
class="ttc">

<div class="ttname">

[Heading::type](classHeading.html#aad0b3b60fc153728c81c94e33fab0e77)

</div>

<div class="ttdeci">

int type

</div>

<div class="ttdoc">

This property holds the heading type.

</div>

<div class="ttdef">

**Definition**
[templates/Heading.qml:85](templates_2Heading_8qml_source.html#l00085)

</div>

</div>

<div id="aclassIcon_html" class="ttc">

<div class="ttname">

[Icon](classIcon.html)

</div>

<div class="ttdoc">

Class for rendering an icon supporting many different sources.

</div>

<div class="ttdef">

**Definition** [icon.h:45](icon_8h_source.html#l00044)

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
