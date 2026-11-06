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

ApplicationItem.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2017 Marco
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
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>import
org.kde.kirigami.controls as KC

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
12</span><span class="comment"> \qmltype ApplicationItem</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"> \inherits AbstractApplicationItem</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> \brief An item that provides the
features of ApplicationWindow without the window itself.</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> This allows embedding into a larger
application.</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> It's based around the PageRow component
that allows adding/removing of pages.</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> Example usage:</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \code</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> Kirigami.ApplicationItem {</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> globalDrawer: Kirigami.GlobalDrawer
{</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> actions: \[</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> text: "View"</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> icon.name: "view-list-icons"</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> text: "action 1"</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> text: "action 2"</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> text: "action 3"</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> },</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> text: "Sync"</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> icon.name: "folder-sync"</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> \]</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> contextDrawer: Kirigami.ContextDrawer
{</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> id: contextDrawer</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> pageStack.initialPage: Kirigami.Page
{</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> mainAction: Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> icon.name: "edit"</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> onTriggered: {</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> // do stuff</span>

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
59</span><span class="comment"> contextualActions: \[</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> icon.name: "edit"</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> text: "Action text"</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> onTriggered: {</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> // do stuff</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> },</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> icon.name: "edit"</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> text: "Action text"</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> onTriggered: {</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> // do stuff</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> \]</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> // ...</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> }</span>

</div>

<div id="foldopen00078" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00078"></span><span class="lineno">
<a href="classApplicationItem.html" class="line">78</a></span><span class="comment">
\endcode</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment">\*/</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span>KC.AbstractApplicationItem {

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> id: root

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> \qmlproperty PageRow
ApplicationItem::pageStack</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"> \brief This property holds the PageRow
used to allocate the pages and</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> manage the transitions between
them.</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"> It's using a PageRow, while having the
same API as PageStack,</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> it positions the pages as adjacent
columns, with as many columns</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> as can fit in the screen. An handheld
device would usually have a single</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
<a href="classApplicationItem.html#ab57daa0fc52b535e8a812732d3a56bc9"
class="line">92</a></span><span class="comment"> fullscreen column, a
tablet device would have many tiled columns.</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> readonly
property alias pageStack: \_\_pageStack

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>
<span class="comment">// Redefines here as here we can know a pointer to
PageRow</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span> wideScreen:
width \>= applicationWindow().pageStack.defaultColumnWidth \* 2

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>

</div>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>
Component.onCompleted: {

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>
pageStack.currentItem?.forceActiveFocus();

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> }

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span> KC.PageRow {

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span> id:
\_\_pageStack

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span> anchors {

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span> fill: parent

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span> }

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span> function
goBack() {

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>
<span class="comment">// NOTE: drawers are handling the back button by
themselves</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>
<span class="keyword">const</span> backEvent = {accepted:
<span class="keyword">false</span>}

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>
<span class="keywordflow">if</span> (root.pageStack.currentIndex \>= 1)
{

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
(root.pageStack.currentItem as
<a href="classPage.html" class="code hl_class">Page</a>).backRequested(backEvent);

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
<span class="keywordflow">if</span> (!backEvent.accepted) {

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>
root.pageStack.flickBack();

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>
backEvent.accepted = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span> }

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span> }

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>
<span class="keywordflow">if</span> (Platform.Settings.isMobile &&
!backEvent.accepted && Qt.platform.os !==
<span class="stringliteral">"ios"</span>) {

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span> Qt.quit();

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span> }

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span> }

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span> function
goForward() {

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>
root.pageStack.currentIndex = Math.min(root.pageStack.depth - 1,
root.pageStack.currentIndex + 1);

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span> }

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>
Keys.onBackPressed: <span class="keyword">event</span> =\> {

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span> goBack();

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>
<span class="keyword">event</span>.accepted =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span> }

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span> Shortcut {

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span> sequences:
\[StandardKey.Forward\]

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span> onActivated:
\_\_pageStack.goForward();

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span> }

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span> Shortcut {

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span> sequences:
\[StandardKey.Back\]

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span> onActivated:
\_\_pageStack.goBack();

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span> }

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span> background:
Rectangle {

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span> color:
root.color

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span> }

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span> focus:
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span> }

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>}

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
