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

AbstractApplicationWindow.qml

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

<span id="l00007"></span><span class="lineno">
7</span><span class="keyword">import</span> QtQuick

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>import
QtQuick.Controls as QQC2

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>import
QtQuick.Templates as T

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
org.kde.kirigami.controls as Controls

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>import "private"
as P

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> \qmltype
AbstractApplicationWindow</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \inherits QQC2.ApplicationWindow</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \brief A window that provides some basic
features needed for all apps.</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> Use this class only if you are
implementing a custom content item and don’t need</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> any of the standard semantics and
features of ApplicationWindow.</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> Otherwise, use ApplicationWindow.</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> It's usually used as a root QML
component for the application.</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> It provides support for a central page
stack, side drawers, and</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> basic support for the Android back
button.</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> Setting a width and height property on
the ApplicationWindow</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> will set its initial size, but it won't
set it as an automatically binding.</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> to resize programmatically the
ApplicationWindow they need to</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> be assigned again in an imperative
fashion</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> Example usage:</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> \code</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> Kirigami.ApplicationWindow {</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> \[...\]</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> globalDrawer: Kirigami.GlobalDrawer
{</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> actions: \[</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> text: "View"</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> icon.name: "view-list-icons"</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> text: "action 1"</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> text: "action 2"</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> text: "action 3"</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> },</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> text: "Sync"</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> icon.name: "folder-sync"</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> \]</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> contextDrawer: Kirigami.ContextDrawer
{</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> id: contextDrawer</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> pageStack: PageStack {</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> ...</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> \[...\]</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> }</span>

</div>

<div id="foldopen00073" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00073"></span><span class="lineno">
<a href="classAbstractApplicationWindow.html" class="line">73</a></span><span class="comment">
\endcode</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span>QQC2.ApplicationWindow {

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> id: root

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment">//BEGIN
properties</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> \brief This property holds the stack
used to allocate the pages and to manage the</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> <a
href="classAbstractApplicationWindow.html#aec3c00b64e8ce80f994af432fe1cbe1c"
class="line">82</a></span><span class="comment"> transitions between
them.</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> Put a container here, such as
QtQuick.Controls.StackView.</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>
<span class="keyword">property</span> Item <a
href="classAbstractApplicationWindow.html#aec3c00b64e8ce80f994af432fe1cbe1c"
class="code hl_property">pageStack</a>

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
89</span><span class="comment"> \brief This property sets whether the
standard chrome of the app is visible.</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> <a
href="classAbstractApplicationWindow.html#a261e7be59c90ff212d59841d68548f80"
class="line">90</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> These are the action button, the drawer
handles, and the application header.</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> \default true</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span> <a
href="classAbstractApplicationWindow.html#a261e7be59c90ff212d59841d68548f80"
class="code hl_property">controlsVisible</a>:
<span class="keyword">true</span>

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
98</span><span class="comment"> \brief This property holds the drawer
for global actions.</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> <a
href="classAbstractApplicationWindow.html#ab21581689214968c3e789583a88d0fb4"
class="line">99</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> This drawer can be opened by sliding
from the left screen edge</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> or by dragging the ActionButton to the
right.</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"> \note It is recommended to use the
GlobalDrawer here.</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
<span class="keyword">property</span> OverlayDrawer <a
href="classAbstractApplicationWindow.html#ab21581689214968c3e789583a88d0fb4"
class="code hl_property">globalDrawer</a>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> <a
href="classAbstractApplicationWindow.html#aa9e22abbd8b2565974b38cbb102063c6"
class="line">107</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> \brief This property tells whether the
application is in "widescreen" mode.</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"> This is enabled on desktops or
horizontal tablets.</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> \note Different styles can have their
own logic for deciding this.</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span> <a
href="classAbstractApplicationWindow.html#aa9e22abbd8b2565974b38cbb102063c6"
class="code hl_property">wideScreen</a>: width \>=
Platform.Units.gridUnit \* 60

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"> \brief This property holds the drawer
for context-dependent actions.</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"> The drawer that will be opened by
sliding from the right screen edge</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"> or by dragging the ActionButton to the
left.</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span><span class="comment"> \note It is recommended to use the
ContextDrawer type here.</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="comment"> The contents of the context drawer
should depend from what page is</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="comment"> loaded in the main pageStack.</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="comment"> Example usage:</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="comment"> \code</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="comment"> Kirigami.ApplicationWindow {</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"> contextDrawer: Kirigami.ContextDrawer
{</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
134</span><span class="comment"> enabled: true</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
135</span><span class="comment"> actions: \[</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
136</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment"> icon.name: "edit"</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="comment"> text: "Action text"</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
139</span><span class="comment"> onTriggered: {</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
140</span><span class="comment"> // do stuff</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
141</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
142</span><span class="comment"> },</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
143</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
144</span><span class="comment"> icon.name: "edit"</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="comment"> text: "Action text"</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="comment"> onTriggered: {</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> <a
href="classAbstractApplicationWindow.html#a720a272bf30b30aa64e8cf771b5a1807"
class="line">147</a></span><span class="comment"> // do stuff</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
148</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
149</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
150</span><span class="comment"> \]</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno">
151</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> <a
href="classAbstractApplicationWindow.html#a2c9f2384e4664aea685d9a7af27da764"
class="line">152</a></span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno">
153</span><span class="comment"> \endcode</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno">
154</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>
<span class="keyword">property</span> OverlayDrawer <a
href="classAbstractApplicationWindow.html#a720a272bf30b30aa64e8cf771b5a1807"
class="code hl_property">contextDrawer</a>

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
158</span><span class="comment"> The same as Overlay.overlay.</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno">
159</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span> readonly
<span class="keyword">property</span> Item <a
href="classAbstractApplicationWindow.html#a2c9f2384e4664aea685d9a7af27da764"
class="code hl_property">overlay</a>: T.Overlay.overlay

</div>

<div class="line">

<span id="l00161"></span><span class="lineno">
161</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno">
162</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno">
163</span><span class="comment"> This property holds a standard action
that will quit the application when triggered.</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno">
164</span><span class="comment"> Its properties have the following
values:</span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno">
165</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00166"></span><span class="lineno">
166</span><span class="comment"> \code</span>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno">
167</span><span class="comment"> Action {</span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> <a
href="classAbstractApplicationWindow.html#a907f6b0264576c24fadced3d220faf37"
class="line">168</a></span><span class="comment"> text: "Quit"</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno">
169</span><span class="comment"> icon.name:
"application-exit-symbolic"</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno">
170</span><span class="comment"> shortcut: StandardKey.Quit</span>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno">
171</span><span class="comment"> // ...</span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno">
172</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno">
173</span><span class="comment"> \endcode</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno">
174</span><span class="comment"> \since 5.76</span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno">
175</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span> readonly
<span class="keyword">property</span> Controls.Action <a
href="classAbstractApplicationWindow.html#a907f6b0264576c24fadced3d220faf37"
class="code hl_property">quitAction</a>: Controls.Action {

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span> text:
qsTr(<span class="stringliteral">"Quit"</span>)

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span> icon.name:
<span class="stringliteral">"application-exit"</span>;

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span> shortcut:
StandardKey.Quit

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span> onTriggered:
root.close();

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span> }

</div>

<div class="line">

<span id="l00182"></span><span class="lineno">
182</span><span class="comment">//END properties</span>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno">
184</span><span class="comment">//BEGIN
functions</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00185"></span><span class="lineno">
185</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno">
186</span><span class="comment"> \qmlmethod void
showPassiveNotification(string message, int timeout, string actionText,
var callBack)</span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno">
187</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> <a
href="classAbstractApplicationWindow.html#a8ab455ab09378a016c34f467653760e5"
class="line">188</a></span><span class="comment"> \brief This function
shows a little passive notification at the bottom of the app
window</span>

</div>

<div class="line">

<span id="l00189"></span><span class="lineno">
189</span><span class="comment"> lasting for few seconds, with an
optional action button.</span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno">
190</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00191"></span><span class="lineno">
191</span><span class="comment"> \a message The text message to be shown
to the user.</span>

</div>

<div class="line">

<span id="l00192"></span><span class="lineno">
192</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno">
193</span><span class="comment"> \a timeout How long to show the
message:</span>

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> <a
href="classAbstractApplicationWindow.html#a15aff7a1987c8fe044625a0d127ea56e"
class="line">194</a></span><span class="comment"> possible values:
"short", "long", or the number of milliseconds.</span>

</div>

<div class="line">

<span id="l00195"></span><span class="lineno">
195</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00196"></span><span class="lineno">
196</span><span class="comment"> \a actionText Text in the action
button, if any.</span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno">
197</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00198"></span><span class="lineno">
198</span><span class="comment"> \a callBack A JavaScript function that
will be executed when the</span>

</div>

<div class="line">

<span id="l00199"></span><span class="lineno">
199</span><span class="comment"> user clicks the button.</span>

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> <a
href="classAbstractApplicationWindow.html#a6c93046b69c735e003c2cf28fbca7581"
class="line">200</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span> function <a
href="classAbstractApplicationWindow.html#a8ab455ab09378a016c34f467653760e5"
class="code hl_function">showPassiveNotification</a>(message, timeout,
actionText, callBack) {

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>
notificationsObject.showNotification(message, timeout, actionText,
callBack);

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span> }

</div>

<div class="line">

<span id="l00204"></span><span class="lineno">
204</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00205"></span><span class="lineno">
205</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00206"></span><span class="lineno">
206</span><span class="comment"> \brief This function hides the passive
notification at specified index, if any is shown.</span>

</div>

<div class="line">

<span id="l00207"></span><span class="lineno">
207</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00208"></span><span class="lineno">
208</span><span class="comment"> \a index Index of the notification to
hide. Default is 0 (oldest notification).</span>

</div>

<div class="line">

<span id="l00209"></span><span class="lineno">
209</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span> function
hidePassiveNotification(index = 0) {

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span>
notificationsObject.hideNotification(index);

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span> }

</div>

<div class="line">

<span id="l00213"></span><span class="lineno">
213</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00214"></span><span class="lineno">
214</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00215"></span><span class="lineno">
215</span><span class="comment"> \brief This function returns
application window's object anywhere in the application.</span>

</div>

<div class="line">

<span id="l00216"></span><span class="lineno">
216</span><span class="comment"> Returns a pointer to this application
window</span>

</div>

<div class="line">

<span id="l00217"></span><span class="lineno">
217</span><span class="comment"> can be used anywhere in the
application.</span>

</div>

<div class="line">

<span id="l00218"></span><span class="lineno">
218</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span> function
applicationWindow() {

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span>
<span class="keywordflow">return</span> root;

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span> }

</div>

<div class="line">

<span id="l00222"></span><span class="lineno">
222</span><span class="comment">//END functions</span>

</div>

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span>

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span>
LayoutMirroring.enabled: Application.layoutDirection === Qt.RightToLeft

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span>
LayoutMirroring.childrenInherit: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span> color:
Platform.Theme.backgroundColor

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span>

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span>
P.PassiveNotificationsManager {

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span> id:
notificationsObject

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span>

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span>
anchors.bottom: parent.bottom

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span>
anchors.horizontalCenter: parent.horizontalCenter

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span>

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span> parent:
T.Overlay.overlay \|\| root

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span> z: 99999

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span> }

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span>

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span>
<span class="comment">// This is to make ApplicationWindow actually
assign pageStack, as it replaces the property</span>

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span>
<span class="keyword">property</span> alias \_\_pageStackAlias:
root.pageStack

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span> contentItem.z:
1

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span>
contentItem.anchors.fill: contentItem.parent

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span>
contentItem.anchors.topMargin: header?.visible ? header.height : 0

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span>
contentItem.anchors.leftMargin: root.globalDrawer &&
root.globalDrawer.modal === <span class="keyword">false</span> &&
(!root.pageStack \|\| root.pageStack.leftSidebar !== root.globalDrawer)
? root.globalDrawer.width \* root.globalDrawer.position : 0

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span>
contentItem.anchors.rightMargin: root.contextDrawer &&
root.contextDrawer.modal === false ? root.contextDrawer.width \*
root.contextDrawer.position : 0

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>
contentItem.anchors.bottomMargin: footer && footer.visible ?
footer.height : 0

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span>

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span> Binding {

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span> target:
root.header

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span> property:
<span class="stringliteral">"x"</span>

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span> value:
-root.contentItem.x

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span> }

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span> Binding {

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span> target:
root.footer

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span> property:
<span class="stringliteral">"x"</span>

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span> value:
-root.contentItem.x

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span> }

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span>

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span>
<span class="comment">// Don't use root.overlay property here. For one,
we know that in a window</span>

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span>
<span class="comment">// it will always be the same as
T.Overlay.overlay; secondly Drawers</span>

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span>
<span class="comment">// don't care about being contained/parented to
anything else anyway.</span>

</div>

<div class="line">

<span id="l00262"></span><span class="lineno"> 262</span>
onGlobalDrawerChanged: {

</div>

<div class="line">

<span id="l00263"></span><span class="lineno"> 263</span>
<span class="keywordflow">if</span> (globalDrawer) {

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span>
globalDrawer.parent = Qt.binding(() =\> T.Overlay.overlay);

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span> }

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span> }

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span>
onContextDrawerChanged: {

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span>
<span class="keywordflow">if</span> (contextDrawer) {

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span>
contextDrawer.parent = Qt.binding(() =\> T.Overlay.overlay);

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span> }

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span> }

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span>
onPageStackChanged: {

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span>
<span class="keywordflow">if</span> (pageStack) {

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span>
<span class="comment">// contentItem is declared as CONSTANT, so binding
isn't needed.</span>

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span>
pageStack.parent = contentItem;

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

<span id="l00279"></span><span class="lineno"> 279</span> width:
Platform.Settings.isMobile ? Platform.Units.gridUnit \* 30 :
Platform.Units.gridUnit \* 55

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span> height:
Platform.Settings.isMobile ? Platform.Units.gridUnit \* 45 :
Platform.Units.gridUnit \* 40

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span> visible:
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span>

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span>
<span class="comment">// This is needed because discover in mobile mode
does not</span>

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span>
<span class="comment">// close with the global drawer open.</span>

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span> Shortcut {

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span> sequences:
\[root.quitAction.shortcut\]

</div>

<div class="line">

<span id="l00287"></span><span class="lineno"> 287</span> enabled:
root.quitAction.enabled

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span> context:
Qt.ApplicationShortcut

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> 289</span> onActivated:
root.close();

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span> }

</div>

<div class="line">

<span id="l00291"></span><span class="lineno"> 291</span>}

</div>

<div id="aclassAbstractApplicationWindow_html_a261e7be59c90ff212d59841d68548f80"
class="ttc">

<div class="ttname">

[AbstractApplicationWindow::controlsVisible](classAbstractApplicationWindow.html#a261e7be59c90ff212d59841d68548f80)

</div>

<div class="ttdeci">

bool controlsVisible

</div>

<div class="ttdoc">

This property sets whether the standard chrome of the app is visible.

</div>

<div class="ttdef">

**Definition** [AbstractApplicationWindow.qml:90](#l00090)

</div>

</div>

<div id="aclassAbstractApplicationWindow_html_a2c9f2384e4664aea685d9a7af27da764"
class="ttc">

<div class="ttname">

[AbstractApplicationWindow::overlay](classAbstractApplicationWindow.html#a2c9f2384e4664aea685d9a7af27da764)

</div>

<div class="ttdeci">

Item overlay

</div>

<div class="ttdef">

**Definition** [AbstractApplicationWindow.qml:152](#l00152)

</div>

</div>

<div id="aclassAbstractApplicationWindow_html_a720a272bf30b30aa64e8cf771b5a1807"
class="ttc">

<div class="ttname">

[AbstractApplicationWindow::contextDrawer](classAbstractApplicationWindow.html#a720a272bf30b30aa64e8cf771b5a1807)

</div>

<div class="ttdeci">

OverlayDrawer contextDrawer

</div>

<div class="ttdoc">

This property holds the drawer for context-dependent actions.

</div>

<div class="ttdef">

**Definition** [AbstractApplicationWindow.qml:147](#l00147)

</div>

</div>

<div id="aclassAbstractApplicationWindow_html_a8ab455ab09378a016c34f467653760e5"
class="ttc">

<div class="ttname">

[AbstractApplicationWindow::showPassiveNotification](classAbstractApplicationWindow.html#a8ab455ab09378a016c34f467653760e5)

</div>

<div class="ttdeci">

void showPassiveNotification(message, timeout, actionText, callBack)

</div>

<div class="ttdoc">

This function shows a little passive notification at the bottom of the
app window lasting for few sec...

</div>

</div>

<div id="aclassAbstractApplicationWindow_html_a907f6b0264576c24fadced3d220faf37"
class="ttc">

<div class="ttname">

[AbstractApplicationWindow::quitAction](classAbstractApplicationWindow.html#a907f6b0264576c24fadced3d220faf37)

</div>

<div class="ttdeci">

ControlsAction quitAction

</div>

<div class="ttdef">

**Definition** [AbstractApplicationWindow.qml:168](#l00168)

</div>

</div>

<div id="aclassAbstractApplicationWindow_html_aa9e22abbd8b2565974b38cbb102063c6"
class="ttc">

<div class="ttname">

[AbstractApplicationWindow::wideScreen](classAbstractApplicationWindow.html#aa9e22abbd8b2565974b38cbb102063c6)

</div>

<div class="ttdeci">

bool wideScreen

</div>

<div class="ttdoc">

This property tells whether the application is in "widescreen" mode.

</div>

<div class="ttdef">

**Definition** [AbstractApplicationWindow.qml:107](#l00107)

</div>

</div>

<div id="aclassAbstractApplicationWindow_html_ab21581689214968c3e789583a88d0fb4"
class="ttc">

<div class="ttname">

[AbstractApplicationWindow::globalDrawer](classAbstractApplicationWindow.html#ab21581689214968c3e789583a88d0fb4)

</div>

<div class="ttdeci">

OverlayDrawer globalDrawer

</div>

<div class="ttdoc">

This property holds the drawer for global actions.

</div>

<div class="ttdef">

**Definition** [AbstractApplicationWindow.qml:99](#l00099)

</div>

</div>

<div id="aclassAbstractApplicationWindow_html_aec3c00b64e8ce80f994af432fe1cbe1c"
class="ttc">

<div class="ttname">

[AbstractApplicationWindow::pageStack](classAbstractApplicationWindow.html#aec3c00b64e8ce80f994af432fe1cbe1c)

</div>

<div class="ttdeci">

Item pageStack

</div>

<div class="ttdoc">

This property holds the stack used to allocate the pages and to manage
the transitions between them.

</div>

<div class="ttdef">

**Definition** [AbstractApplicationWindow.qml:82](#l00082)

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
