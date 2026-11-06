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

PagePoolAction.qml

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

<span id="l00006"></span><span class="lineno"> 6</span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno">
7</span><span class="keyword">import</span> QtQuick

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>import QtQml

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>import
QtQuick.Templates as T

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
org.kde.kirigami.controls as KC

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment"> \qmltype PagePoolAction</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> \inherits Action</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \brief An action used to load Pages
coming from a common PagePool</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> in a PageRow or QtQuickControls2
StackView.</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"></span>

</div>

<div id="foldopen00020" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00020"></span><span class="lineno">
<a href="classPagePoolAction.html" class="line">20</a></span><span class="comment">
\sa PagePool</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>KC.Action {

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span> id: root

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment">//BEGIN
properties</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
<a href="classPagePoolAction.html#a007ddf5d943c73205a64550f3ff8bc7c"
class="line">26</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> \brief This property holds the url or
filename of the page that this action will load.</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span> property string
page

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> \brief This property holds the PagePool
object used by this PagePoolAction.</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> PagePool will make sure only one
instance of the page identified by the page url will be created and
reused.</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
<a href="classPagePoolAction.html#a24a00bceac6ab58e3bc24045143b08f2"
class="line">35</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> PagePool's lastLoaderUrl property will
be used to control the mutual exclusivity of the checked</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> state of the PagePoolAction instances
sharing the same PagePool.</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> property
KC.PagePool pagePool

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> The pageStack property accepts either a
Kirigami.PageRow or a QtQuickControls2 StackView;</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> the component that will instantiate the
pages, which has to work with a stack logic.</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
<a href="classPagePoolAction.html#ac59602391a913e476152d136e55e98b0"
class="line">44</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> Kirigami.PageRow is recommended, but
will work with QtQuicControls2 StackView as well.</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> default: bound to ApplicationWindow's
global pageStack, which is a PageRow by default</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> property Item
pageStack: typeof applicationWindow !== 'undefined' ?
applicationWindow().pageStack : null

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
<a href="classPagePoolAction.html#aa7cd5fec92c18c2aa65330e921de085a"
class="line">52</a></span><span class="comment"> \qmlproperty Page
basePage</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> \brief This property sets the page in
the pageStack after which</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> new pages will be pushed.</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> All pages present after the given
basePage will be removed from the pageStack</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> property T.Page
basePage

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> This property holds a function that
generate the property values for the created page</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> when it is pushed onto the
Kirigami.PagePool.</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> Example usage:</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> \qml</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> Kirigami.PagePoolAction {</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> text: i18n("Security")</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> icon.name: "security-low"</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> page:
Qt.resolvedUrl("Security.qml")</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> initialProperties: {</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
<a href="classPagePoolAction.html#a39c68cc2ba31b29e1f503be703be37a9"
class="line">71</a></span><span class="comment"> return {</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> room: root.room</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> \endqml</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> property var
initialProperties

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> \brief This property sets whether
PagePoolAction will use the layers property</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> implemented by the pageStack.</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
<a href="classPagePoolAction.html#a1a082ec63041be0d513e041a25878a65"
class="line">83</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> This is intended for use with PageRow
layers to allow PagePoolActions to</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> push context-specific pages onto the
layers stack.</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> default: \c false</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"> \since 5.70</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
<a href="classPagePoolAction.html#a39b385d0637fd635aa6534b1c12cb9f5"
class="line">90</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span> property bool
useLayers: false

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment">//END properties</span>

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
95</span><span class="comment"> \qmlmethod Item
PagePoolAction::pageItem()</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
<a href="classPagePoolAction.html#a52ede9d9b9c72d397beef2d036616ced"
class="line">96</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"> Returns the page item held in the
PagePool or null if it has not been loaded yet.</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> function
pageItem(): Item {

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span> return
pagePool.pageForUrl(page)

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> }

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
<a href="classPagePoolAction.html#ac6646d4030864399e789d3e430e647ea"
class="line">103</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"> \qmlmethod bool
PagePoolAction::layerContainsPage()</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="comment"> Returns \c true if the page has been
loaded and placed on \c pageStack.layers</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"> and useLayers is true, otherwise
returns \c null.</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"> \*/</span>

</div>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span> function
layerContainsPage(): bool {

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span> if (!useLayers
\|\| !pageStack.hasOwnProperty("layers")) {

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span> }

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
<span class="keyword">const</span> pageItem = this.pageItem();

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
<span class="keyword">const</span> item = pageStack.layers.find(item =\>
item === pageItem);

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>
<span class="keywordflow">return</span> item !== null;

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> }

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"> \qmlmethod bool
PagePoolAction::stackContainsPage()</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment"> Returns \c true if the page has been
loaded and placed on the pageStack,</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span><span class="comment"> otherwise returns \c null.</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span> function
stackContainsPage(): bool {

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span> if (useLayers)
{

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span> }

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
<span class="keywordflow">return</span>
pageStack.columnView.containsItem(pagePool.pageForUrl(page));

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span> }

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span> checkable:
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span> onTriggered: {

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>
<span class="keywordflow">if</span> (page.length === 0 \|\| !pagePool
\|\| !pageStack) {

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span> }

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>
<span class="comment">// User intends to "go back" to this layer.</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>
<span class="keyword">const</span> pageItem = this.pageItem();

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>
<span class="keywordflow">if</span> (layerContainsPage() && pageItem !==
pageStack.layers.currentItem) {

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>
pageStack.layers.replace(pageItem, pageItem); <span class="comment">//
force pop above</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span> }

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span>
<span class="comment">// User intends to "go back" to this page.</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>
<span class="keywordflow">if</span> (stackContainsPage()) {

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>
<span class="keywordflow">if</span>
(pageStack.hasOwnProperty(<span class="stringliteral">"layers"</span>))
{

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>
pageStack.layers.clear();

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span> }

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span> }

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>
<span class="keyword">const</span> stack = useLayers ? pageStack.layers
: pageStack

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>
<span class="keywordflow">if</span> (pageItem != null &&
stack.currentItem == pageItem) {

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span> }

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>
<span class="keywordflow">if</span> (initialProperties &&
typeof(initialProperties) !==
<span class="stringliteral">"object"</span>) {

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>
console.warn(<span class="stringliteral">"initialProperties must be of
type object"</span>);

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span> }

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>
<span class="keywordflow">if</span>
(!stack.hasOwnProperty(<span class="stringliteral">"pop"</span>) \|\|
typeof stack.pop !== <span class="stringliteral">"function"</span> \|\|
!stack.hasOwnProperty(<span class="stringliteral">"push"</span>) \|\|
typeof stack.push !== <span class="stringliteral">"function"</span>) {

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span> }

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>
<span class="keywordflow">if</span> (pagePool.isLocalUrl(page)) {

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>
<span class="keywordflow">if</span> (basePage) {

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>
stack.pop(basePage);

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (!useLayers) {

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span> stack.clear();

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span> }

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span>
stack.push(initialProperties

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span> ?
pagePool.loadPageWithProperties(page, initialProperties)

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span> :
pagePool.loadPage(page));

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span>
<span class="keyword">const</span> callback = item =\> {

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span>
<span class="keywordflow">if</span> (basePage) {

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>
stack.pop(basePage);

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (!useLayers) {

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span> stack.clear();

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span> }

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span>
stack.push(item);

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span> };

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span>
<span class="keywordflow">if</span> (initialProperties) {

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span>
pagePool.loadPage(page, initialProperties, callback);

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>
pagePool.loadPage(page, callback);

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span> }

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span> }

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span> }

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span>

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span>
<span class="comment">// Exposing this as a property is required as
Action does not have a default property</span>

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>
<span class="keyword">property</span> QtObject \_private: QtObject {

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span> id: \_private

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span> function
setChecked(checked) {

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span> root.checked =
checked;

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span> }

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span>

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span> function
clearLayers() {

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span>
root.pageStack.layers.clear();

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span> }

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span>

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span>
<span class="keyword">property</span> list\<Connections\> connections:
\[

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span> Connections {

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span> target:
root.pageStack

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span>

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span> function
onCurrentItemChanged() {

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span>
<span class="keywordflow">if</span> (root.useLayers) {

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span>
<span class="keywordflow">if</span> (root.layerContainsPage()) {

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span>
\_private.clearLayers();

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span> }

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span>
<span class="keywordflow">if</span> (root.checkable) {

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>
\_private.setChecked(<span class="keyword">false</span>);

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span> }

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span>

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span>
<span class="keywordflow">if</span> (root.checkable) {

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>
\_private.setChecked(root.stackContainsPage());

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

<span id="l00230"></span><span class="lineno"> 230</span> },

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span> Connections {

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span> enabled:
root.pageStack.hasOwnProperty(<span class="stringliteral">"layers"</span>)

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span> target:
root.pageStack.layers

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span>

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span> function
onCurrentItemChanged() {

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span>
<span class="keywordflow">if</span> (root.useLayers && root.checkable) {

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span>
\_private.setChecked(root.layerContainsPage());

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span>

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span>
<span class="keywordflow">if</span> (root.pageStack.layers.depth === 1
&& root.stackContainsPage()) {

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span>
\_private.setChecked(<span class="keyword">true</span>);

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span> }

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span> }

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span> }

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span> }

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span> \]

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span> }

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span>}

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
