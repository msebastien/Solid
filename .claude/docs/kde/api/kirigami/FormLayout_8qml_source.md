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

FormLayout.qml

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
3</span><span class="comment"> \* SPDX-FileCopyrightText: 2022 ivan
tkachenko \<me@ratijas.tk\></span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno">
5</span><span class="comment"> \* SPDX-License-Identifier:
LGPL-2.0-or-later</span>

</div>

<div class="line">

<span id="l00006"></span><span class="lineno">
6</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno"> 7</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>pragma
ComponentBehavior: Bound

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="keyword">import</span> QtQuick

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

<span id="l00013"></span><span class="lineno"> 13</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>import
org.kde.kirigami.controls as KirigamiControls

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>import
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>import
org.kde.kirigami.layouts as KirigamiLayouts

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
20</span><span class="comment"> \qmltype FormLayout</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> \inqmlmodule
org.kde.kirigami.layouts</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> \brief The base class for Form layouts
conforming to the</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> Kirigami Human Interface
Guidelines.</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> The layout consists of two
columns:</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> the left column contains only
right-aligned</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> labels provided by a FormData attached
property,</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> the right column contains left-aligned
child types.</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> Child types can be sectioned using an
QtQuick.Item</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> or Kirigami.Separator with a
FormData</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> attached property, see
FormLayoutAttached::isSection for details.</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> Example usage:</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> \qml</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> import QtQuick.Controls as QQC2</span>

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
40</span><span class="comment"> Kirigami.FormLayout {</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> QQC2.TextField {</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> Kirigami.FormData.label: "Label:"</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> Kirigami.Separator {</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> Kirigami.FormData.label: "Section
Title"</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> Kirigami.FormData.isSection: true</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> QQC2.TextField {</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> Kirigami.FormData.label: "Label:"</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> QQC2.TextField {</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> }</span>

</div>

<div id="foldopen00053" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00053"></span><span class="lineno">
<a href="classFormLayout.html" class="line">53</a></span><span class="comment">
}</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \endqml</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> \sa FormData</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> \since 2.3</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>Item {

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> id: root

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> \brief This property tells whether the
form layout is in wide mode.</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> If true, the layout will be optimized
for a wide screen, such as</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> a desktop machine (the labels will be on
a left column,</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> the fields on a right column beside it),
if false (such as on a phone)</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> everything is laid out in a single
column.</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
<a href="classFormLayout.html#a29acfe57de3fd75b770d4aa4293be9c4"
class="line">69</a></span><span class="comment"> By default this
property automatically adjusts the layout</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> if there is enough screen space.</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> Set this to \c true for a convergent
design,</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> set this to \c false for a mobile-only
design.</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> property bool
wideMode: width \>= lay.wideImplicitWidth

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
<a href="classFormLayout.html#a0909bc18b1d8e661ab8343fe6aaaffc2"
class="line">77</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"> If for some implementation reason
multiple FormLayouts have to appear</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"> on the same page, they can have each
other in twinFormLayouts,</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> so they will vertically align with each
other perfectly</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> \since 5.53</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span> property
list\<Item\>
<a href="classFormLayout.html#a0909bc18b1d8e661ab8343fe6aaaffc2"
class="code hl_property">twinFormLayouts</a> <span class="comment">//
should be list\<FormLayout\> but we can't have a recursive
declaration</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>
onTwinFormLayoutsChanged: {

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
twinFormLayout of
<a href="classFormLayout.html#a0909bc18b1d8e661ab8343fe6aaaffc2"
class="code hl_property">twinFormLayouts</a>) {

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
<span class="keywordflow">if</span> (!(root in
twinFormLayout.children\[0\].reverseTwins)) {

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>
twinFormLayout.children\[0\].reverseTwins.push(root)

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> Qt.callLater(()
=\> twinFormLayout.children\[0\].reverseTwinsChanged());

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span> }

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> }

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> }

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>
<span class="keyword">property</span> KirigamiControls.ScrollablePage
scrollablePage: findAncestor(root, (item) =\> item instanceof
KirigamiControls.ScrollablePage) as KirigamiControls.ScrollablePage

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span> function
findAncestor(item: Item, predicate: <span class="comment">/\*function
Item =\> bool\*/</span> var): Item {

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span> let target =
item.parent

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> while (target
&& !predicate(target)) {

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span> target =
target.parent

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> }

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>
<span class="keywordflow">return</span> target

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span> }

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span> function
ensureVisible(item: Item): void {

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span> if (item &&
root.scrollablePage) {

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
<span class="keyword">const</span> itemPosition =
scrollablePage.flickable.contentItem.mapFromItem(item, 0, 0)

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
root.scrollablePage.ensureVisible(item, itemPosition.x - item.x,
itemPosition.y - item.y)

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span> }

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span> }

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span> Connections {

</div>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span> target:
root.Window

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span> enabled:
root.scrollablePage

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span> function
onActiveFocusItemChanged(): void {

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> if
(root.Window.activeFocusItem &&
root.findAncestor(root.Window.activeFocusItem, (item) =\> item ===
root)) {

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>
root.ensureVisible(root.Window.activeFocusItem)

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span> }

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span> }

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span> }

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>
Component.onDestruction: {

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
twinFormLayout of twinFormLayouts) {

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>
<span class="keyword">const</span> child = twinFormLayout.children\[0\];

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>
child.reverseTwins = child.reverseTwins.filter(value =\> value !==
root);

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span> }

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span> }

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span> implicitWidth:
lay.wideImplicitWidth

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>
implicitHeight: lay.implicitHeight

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>
Layout.preferredHeight: lay.implicitHeight

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>
Accessible.role: Accessible.Form

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span> GridLayout {

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span> id: lay

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>
<span class="keyword">property</span>
<span class="keywordtype">int</span> wideImplicitWidth

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span> columns:
root.wideMode ? 2 : 1

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span> rowSpacing:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span> columnSpacing:
Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>
<span class="comment">//TODO: use state machine</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span> Binding {

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span> when:
!root.wideMode

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span> target: lay

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span> property:
<span class="stringliteral">"width"</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>
<span class="comment">// Works out to 576px by default; any higher and
it's not really very narrow!</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span> value:
Math.min(lay.implicitWidth, Platform.Units.gridUnit \* 32, root.width)

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span> restoreMode:
Binding.RestoreBinding

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span> }

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span> Binding {

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span> when:
root.wideMode

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span> target: lay

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span> property:
<span class="stringliteral">"width"</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span> value:
root.implicitWidth

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span> restoreMode:
Binding.RestoreBinding

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span> }

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>
anchors.horizontalCenter: root.horizontalCenter

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>
<span class="keyword">property</span> var reverseTwins: \[\]

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>
<span class="keyword">property</span> var knownItems: \[\]

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span>
<span class="keyword">property</span> var buddies: \[\]

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>
<span class="keyword">property</span>
<span class="keywordtype">int</span> knownItemsImplicitWidth: {

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span> let hint = 0;

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
item of knownItems) {

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>
<span class="keywordflow">if</span> (typeof item.Layout ===
<span class="stringliteral">"undefined"</span>) {

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>
<span class="comment">// Items may have been dynamically destroyed.
Even</span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>
<span class="comment">// printing such zombie wrappers results in
a</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>
<span class="comment">// meaningless "TypeError: Type error". Normally
they</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>
<span class="comment">// should be cleaned up from the array, but it
would</span>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>
<span class="comment">// trigger a binding loop if done here.</span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span>
<span class="comment">//</span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>
<span class="comment">// This is, so far, the only way to detect
them.</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>
<span class="keywordflow">continue</span>;

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span> }

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span>
<span class="keyword">const</span> actualWidth =
item.Layout.preferredWidth \> 0

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span> ?
item.Layout.preferredWidth

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span> :
item.implicitWidth;

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span> hint =
Math.max(hint, item.Layout.minimumWidth, Math.min(actualWidth,
item.Layout.maximumWidth));

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span> }

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>
<span class="keywordflow">return</span> hint;

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span> }

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span>
<span class="keyword">property</span>
<span class="keywordtype">int</span> buddiesImplicitWidth: {

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span> let hint = 0;

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
buddy of buddies) {

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span>
<span class="keywordflow">if</span> (buddy.visible && buddy.item !==
null && !buddy.item.KirigamiLayouts.FormData.isSection) {

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span> hint =
Math.max(hint, buddy.implicitWidth);

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span> }

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span> }

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span>
<span class="keywordflow">return</span> hint;

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span> }

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span> readonly
<span class="keyword">property</span> var actualTwinFormLayouts: {

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span>
<span class="comment">// We need to copy that array by value</span>

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span>
<span class="keyword">const</span> list = lay.reverseTwins.slice();

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
parentLay of root.twinFormLayouts) {

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span>
<span class="keywordflow">if</span> (!parentLay \|\|
!parentLay.hasOwnProperty(<span class="stringliteral">"children"</span>))
{

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span>
<span class="keywordflow">continue</span>;

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span> }

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span>
list.push(parentLay);

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
childLay of parentLay.children\[0\].reverseTwins) {

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span>
<span class="keywordflow">if</span> (childLay && !(childLay in list)) {

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span>
list.push(childLay);

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span> }

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span> }

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span> }

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span>
<span class="keywordflow">return</span> list;

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span> }

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span>

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span> Timer {

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span> id:
hintCompression

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span> interval: 0

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span> onTriggered: {

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span>
<span class="keywordflow">if</span> (root.wideMode) {

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span>
lay.wideImplicitWidth = lay.implicitWidth;

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span> }

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span> }

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span> }

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span>
onImplicitWidthChanged: hintCompression.restart();

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>
<span class="comment">//This invisible row is used to sync alignment
between multiple layouts</span>

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span>

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span> Item {

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span> id:
leadingPlaceholder

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span>
Layout.preferredWidth: {

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span> let hint =
lay.buddiesImplicitWidth;

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
item of lay.actualTwinFormLayouts) {

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span>
<span class="keywordflow">if</span> (item &&
item.hasOwnProperty(<span class="stringliteral">"children"</span>)) {

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span> hint =
Math.max(hint, item.children\[0\].buddiesImplicitWidth);

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span> }

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span> }

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span>
<span class="keywordflow">return</span> hint;

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span> }

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span>
Layout.preferredHeight: 2

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span> }

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span> Item {

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span> id:
trailingPlaceholder

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span>
Layout.preferredWidth: {

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span> let hint =
Math.min(root.width, lay.knownItemsImplicitWidth);

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
item of lay.actualTwinFormLayouts) {

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span>
<span class="keywordflow">if</span>
(item.hasOwnProperty(<span class="stringliteral">"children"</span>)) {

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span> hint =
Math.max(hint, item.children\[0\].knownItemsImplicitWidth);

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span> }

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span> }

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span>
<span class="keywordflow">return</span> hint;

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span> }

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span>
Layout.preferredHeight: 2

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span> }

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span> }

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span>

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span> Item {

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span> id: temp

</div>

<div class="line">

<span id="l00253"></span><span class="lineno">
253</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00254"></span><span class="lineno">
254</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00255"></span><span class="lineno">
255</span><span class="comment"> \* The following two functions are used
in the label buddy items.</span>

</div>

<div class="line">

<span id="l00256"></span><span class="lineno">
256</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00257"></span><span class="lineno">
257</span><span class="comment"> \* They're in this mostly unused item
to keep them private to the FormLayout</span>

</div>

<div class="line">

<span id="l00258"></span><span class="lineno">
258</span><span class="comment"> \* without creating another
QObject.</span>

</div>

<div class="line">

<span id="l00259"></span><span class="lineno">
259</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00260"></span><span class="lineno">
260</span><span class="comment"> \* Normally, such complex things in
bindings are kinda bad for performance</span>

</div>

<div class="line">

<span id="l00261"></span><span class="lineno">
261</span><span class="comment"> \* but this is a fairly static
property. If for some reason an application</span>

</div>

<div class="line">

<span id="l00262"></span><span class="lineno">
262</span><span class="comment"> \* decides to obsessively change its
alignment, V8's JIT hotspot optimisations</span>

</div>

<div class="line">

<span id="l00263"></span><span class="lineno">
263</span><span class="comment"> \* will kick in.</span>

</div>

<div class="line">

<span id="l00264"></span><span class="lineno">
264</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00265"></span><span class="lineno">
265</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00266"></span><span class="lineno">
266</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00267"></span><span class="lineno">
267</span><span class="comment"> \* @param {Item} item</span>

</div>

<div class="line">

<span id="l00268"></span><span class="lineno">
268</span><span class="comment"> \* @returns {Qt::Alignment}</span>

</div>

<div class="line">

<span id="l00269"></span><span class="lineno">
269</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span> function
effectiveLayout(item: Item):
<span class="comment">/\*Qt.Alignment\*/</span> int {

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span> if (!item) {

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span>
<span class="keywordflow">return</span> 0;

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span> }

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span>
<span class="keyword">const</span> verticalAlignment =

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span>
item.KirigamiLayouts.FormData.labelAlignment !== 0

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span> ?
item.KirigamiLayouts.FormData.labelAlignment

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span> : Qt.AlignTop;

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span>

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span>
<span class="keywordflow">if</span>
(item.KirigamiLayouts.FormData.isSection) {

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span> return
Qt.AlignHCenter;

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span> }

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span> if
(root.wideMode) {

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span> return
Qt.AlignRight \| verticalAlignment;

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span> }

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span>
<span class="keywordflow">return</span> Qt.AlignLeft \| Qt.AlignBottom;

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span> }

</div>

<div class="line">

<span id="l00287"></span><span class="lineno">
287</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00288"></span><span class="lineno">
288</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00289"></span><span class="lineno">
289</span><span class="comment"> \* @param {Item} item</span>

</div>

<div class="line">

<span id="l00290"></span><span class="lineno">
290</span><span class="comment"> \* @returns vertical alignment of the
item passed as an argument.</span>

</div>

<div class="line">

<span id="l00291"></span><span class="lineno">
291</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00292"></span><span class="lineno"> 292</span> function
effectiveTextLayout(item: Item):
<span class="comment">/\*Qt.Alignment\*/</span> int {

</div>

<div class="line">

<span id="l00293"></span><span class="lineno"> 293</span> if (!item) {

</div>

<div class="line">

<span id="l00294"></span><span class="lineno"> 294</span>
<span class="keywordflow">return</span> 0;

</div>

<div class="line">

<span id="l00295"></span><span class="lineno"> 295</span> }

</div>

<div class="line">

<span id="l00296"></span><span class="lineno"> 296</span>
<span class="keywordflow">if</span> (root.wideMode &&
!item.KirigamiLayouts.FormData.isSection) {

</div>

<div class="line">

<span id="l00297"></span><span class="lineno"> 297</span> return
item.KirigamiLayouts.FormData.labelAlignment !== 0 ?
item.KirigamiLayouts.FormData.labelAlignment : Text.AlignVCenter;

</div>

<div class="line">

<span id="l00298"></span><span class="lineno"> 298</span> }

</div>

<div class="line">

<span id="l00299"></span><span class="lineno"> 299</span>
<span class="keywordflow">return</span> Text.AlignBottom;

</div>

<div class="line">

<span id="l00300"></span><span class="lineno"> 300</span> }

</div>

<div class="line">

<span id="l00301"></span><span class="lineno"> 301</span> }

</div>

<div class="line">

<span id="l00302"></span><span class="lineno"> 302</span>

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> 303</span> function
relayout() {

</div>

<div class="line">

<span id="l00304"></span><span class="lineno"> 304</span>
<span class="keyword">const</span> \_\_items = root.children;

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span>
<span class="comment">// exclude the layout and temp</span>

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span> let row = 0;

</div>

<div class="line">

<span id="l00307"></span><span class="lineno"> 307</span>
<span class="keywordflow">for</span> (let i = 2; i \< \_\_items.length;
++i) {

</div>

<div class="line">

<span id="l00308"></span><span class="lineno"> 308</span>
<span class="keyword">const</span> item = \_\_items\[i\];

</div>

<div class="line">

<span id="l00309"></span><span class="lineno"> 309</span>

</div>

<div class="line">

<span id="l00310"></span><span class="lineno"> 310</span>
<span class="keywordflow">if</span> (!(item instanceof Repeater)) {

</div>

<div class="line">

<span id="l00311"></span><span class="lineno"> 311</span>
item.Layout.row = row;

</div>

<div class="line">

<span id="l00312"></span><span class="lineno"> 312</span>
item.Layout.column = 1;

</div>

<div class="line">

<span id="l00313"></span><span class="lineno"> 313</span> row +=
root.wideMode && !(item as Item).KirigamiLayouts.FormData.isSection ? 1
: 2;

</div>

<div class="line">

<span id="l00314"></span><span class="lineno"> 314</span> }

</div>

<div class="line">

<span id="l00315"></span><span class="lineno"> 315</span>

</div>

<div class="line">

<span id="l00316"></span><span class="lineno"> 316</span>
<span class="comment">// skip items that are already there</span>

</div>

<div class="line">

<span id="l00317"></span><span class="lineno"> 317</span>
<span class="keywordflow">if</span> (lay.knownItems.indexOf(item) !== -1
\|\| item instanceof Repeater) {

</div>

<div class="line">

<span id="l00318"></span><span class="lineno"> 318</span>
<span class="keywordflow">continue</span>;

</div>

<div class="line">

<span id="l00319"></span><span class="lineno"> 319</span> }

</div>

<div class="line">

<span id="l00320"></span><span class="lineno"> 320</span>
lay.knownItems.push(item);

</div>

<div class="line">

<span id="l00321"></span><span class="lineno"> 321</span>

</div>

<div class="line">

<span id="l00322"></span><span class="lineno"> 322</span>
<span class="keyword">const</span> itemContainer =
itemComponent.createObject(lay, { item });

</div>

<div class="line">

<span id="l00323"></span><span class="lineno"> 323</span>
<span class="keyword">const</span> buddy =
buddyComponent.createObject(lay, { item, index: i - 2 });

</div>

<div class="line">

<span id="l00324"></span><span class="lineno"> 324</span>

</div>

<div class="line">

<span id="l00325"></span><span class="lineno"> 325</span>
lay.buddies.push(buddy);

</div>

<div class="line">

<span id="l00326"></span><span class="lineno"> 326</span> }

</div>

<div class="line">

<span id="l00327"></span><span class="lineno"> 327</span>

</div>

<div class="line">

<span id="l00328"></span><span class="lineno"> 328</span>
leadingPlaceholder.Layout.row = row

</div>

<div class="line">

<span id="l00329"></span><span class="lineno"> 329</span>
leadingPlaceholder.Layout.column = 0

</div>

<div class="line">

<span id="l00330"></span><span class="lineno"> 330</span>
trailingPlaceholder.Layout.row = Qt.binding(() =\> row + (root.wideMode
? 0 : 1))

</div>

<div class="line">

<span id="l00331"></span><span class="lineno"> 331</span>
trailingPlaceholder.Layout.column = Qt.binding(() =\> root.wideMode ? 1
: 0)

</div>

<div class="line">

<span id="l00332"></span><span class="lineno"> 332</span>

</div>

<div class="line">

<span id="l00333"></span><span class="lineno"> 333</span>
lay.knownItemsChanged();

</div>

<div class="line">

<span id="l00334"></span><span class="lineno"> 334</span>
lay.buddiesChanged();

</div>

<div class="line">

<span id="l00335"></span><span class="lineno"> 335</span>
hintCompression.restart();

</div>

<div class="line">

<span id="l00336"></span><span class="lineno"> 336</span> }

</div>

<div class="line">

<span id="l00337"></span><span class="lineno"> 337</span>

</div>

<div class="line">

<span id="l00338"></span><span class="lineno"> 338</span>
onChildrenChanged: relayout()

</div>

<div class="line">

<span id="l00339"></span><span class="lineno"> 339</span>
Component.onCompleted: {

</div>

<div class="line">

<span id="l00340"></span><span class="lineno"> 340</span> relayout()

</div>

<div class="line">

<span id="l00341"></span><span class="lineno"> 341</span>
hintCompression.triggered()

</div>

<div class="line">

<span id="l00342"></span><span class="lineno"> 342</span> }

</div>

<div class="line">

<span id="l00343"></span><span class="lineno"> 343</span>
onWideModeChanged: relayout()

</div>

<div class="line">

<span id="l00344"></span><span class="lineno"> 344</span>

</div>

<div class="line">

<span id="l00345"></span><span class="lineno"> 345</span> Component {

</div>

<div class="line">

<span id="l00346"></span><span class="lineno"> 346</span> id:
itemComponent

</div>

<div class="line">

<span id="l00347"></span><span class="lineno"> 347</span> Item {

</div>

<div class="line">

<span id="l00348"></span><span class="lineno"> 348</span> id: container

</div>

<div class="line">

<span id="l00349"></span><span class="lineno"> 349</span>

</div>

<div class="line">

<span id="l00350"></span><span class="lineno"> 350</span>
<span class="keyword">property</span> Item item

</div>

<div class="line">

<span id="l00351"></span><span class="lineno"> 351</span>

</div>

<div class="line">

<span id="l00352"></span><span class="lineno"> 352</span> Layout.row:
item?.Layout?.row + (root.wideMode &&
!item.KirigamiLayouts.FormData.isSection ? 0 : 1)

</div>

<div class="line">

<span id="l00353"></span><span class="lineno"> 353</span> Layout.column:
root.wideMode && !item?.KirigamiLayouts.FormData.isSection ? 1 : 0

</div>

<div class="line">

<span id="l00354"></span><span class="lineno"> 354</span>

</div>

<div class="line">

<span id="l00355"></span><span class="lineno"> 355</span> enabled:
item?.enabled ?? false

</div>

<div class="line">

<span id="l00356"></span><span class="lineno"> 356</span> visible:
item?.visible ?? false

</div>

<div class="line">

<span id="l00357"></span><span class="lineno"> 357</span>

</div>

<div class="line">

<span id="l00358"></span><span class="lineno"> 358</span>
<span class="comment">// NOTE: work around a GridLayout quirk which
doesn't lay out items with null size hints causing things to be laid out
incorrectly in some cases</span>

</div>

<div class="line">

<span id="l00359"></span><span class="lineno"> 359</span> implicitWidth:
item !== null ? Math.max(item.implicitWidth, 1) : 0

</div>

<div class="line">

<span id="l00360"></span><span class="lineno"> 360</span>
implicitHeight: item !== null ? Math.max(item.implicitHeight, 1) : 0

</div>

<div class="line">

<span id="l00361"></span><span class="lineno"> 361</span>
Layout.preferredWidth: item !== null ? Math.max(1,
item.Layout.preferredWidth \> 0 ? item.Layout.preferredWidth :
Math.ceil(item.implicitWidth)) : 0

</div>

<div class="line">

<span id="l00362"></span><span class="lineno"> 362</span>
Layout.preferredHeight: item !== null ? Math.max(1,
item.Layout.preferredHeight \> 0 ? item.Layout.preferredHeight :
Math.ceil(item.implicitHeight)) : 0

</div>

<div class="line">

<span id="l00363"></span><span class="lineno"> 363</span>

</div>

<div class="line">

<span id="l00364"></span><span class="lineno"> 364</span>
Layout.minimumWidth: item?.Layout.minimumWidth ?? 0

</div>

<div class="line">

<span id="l00365"></span><span class="lineno"> 365</span>
Layout.minimumHeight: item?.Layout.minimumHeight ?? 0

</div>

<div class="line">

<span id="l00366"></span><span class="lineno"> 366</span>

</div>

<div class="line">

<span id="l00367"></span><span class="lineno"> 367</span>
Layout.maximumWidth: item?.Layout.maximumWidth ?? 0

</div>

<div class="line">

<span id="l00368"></span><span class="lineno"> 368</span>
Layout.maximumHeight: item?.Layout.maximumHeight ?? 0

</div>

<div class="line">

<span id="l00369"></span><span class="lineno"> 369</span>

</div>

<div class="line">

<span id="l00370"></span><span class="lineno"> 370</span>
Layout.alignment: Qt.AlignLeft \| Qt.AlignVCenter

</div>

<div class="line">

<span id="l00371"></span><span class="lineno"> 371</span>
Layout.fillWidth: item !== null && (item instanceof TextInput \|\|
item.Layout.fillWidth \|\| item.KirigamiLayouts.FormData.isSection)

</div>

<div class="line">

<span id="l00372"></span><span class="lineno"> 372</span>
Layout.columnSpan: item?.KirigamiLayouts.FormData.isSection ?
lay.columns : 1

</div>

<div class="line">

<span id="l00373"></span><span class="lineno"> 373</span> onItemChanged:
{

</div>

<div class="line">

<span id="l00374"></span><span class="lineno"> 374</span>
<span class="keywordflow">if</span> (!item) {

</div>

<div class="line">

<span id="l00375"></span><span class="lineno"> 375</span>
container.destroy();

</div>

<div class="line">

<span id="l00376"></span><span class="lineno"> 376</span> }

</div>

<div class="line">

<span id="l00377"></span><span class="lineno"> 377</span> }

</div>

<div class="line">

<span id="l00378"></span><span class="lineno"> 378</span> onXChanged:
<span class="keywordflow">if</span> (item !== null) { item.x = x +
lay.x; }

</div>

<div class="line">

<span id="l00379"></span><span class="lineno"> 379</span>
<span class="comment">// Assume lay.y is always 0</span>

</div>

<div class="line">

<span id="l00380"></span><span class="lineno"> 380</span> onYChanged:
<span class="keywordflow">if</span> (item !== null) { item.y = y +
lay.y; }

</div>

<div class="line">

<span id="l00381"></span><span class="lineno"> 381</span>
onWidthChanged: <span class="keywordflow">if</span> (item !== null) {
item.width = width; }

</div>

<div class="line">

<span id="l00382"></span><span class="lineno"> 382</span>
Component.onCompleted: item.x = x + lay.x;

</div>

<div class="line">

<span id="l00383"></span><span class="lineno"> 383</span> Connections {

</div>

<div class="line">

<span id="l00384"></span><span class="lineno"> 384</span> target: lay

</div>

<div class="line">

<span id="l00385"></span><span class="lineno"> 385</span> function
onXChanged(): void {

</div>

<div class="line">

<span id="l00386"></span><span class="lineno"> 386</span> if
(container.item !== null) {

</div>

<div class="line">

<span id="l00387"></span><span class="lineno"> 387</span>
container.item.x = container.x + lay.x;

</div>

<div class="line">

<span id="l00388"></span><span class="lineno"> 388</span> }

</div>

<div class="line">

<span id="l00389"></span><span class="lineno"> 389</span> }

</div>

<div class="line">

<span id="l00390"></span><span class="lineno"> 390</span> }

</div>

<div class="line">

<span id="l00391"></span><span class="lineno"> 391</span> }

</div>

<div class="line">

<span id="l00392"></span><span class="lineno"> 392</span> }

</div>

<div class="line">

<span id="l00393"></span><span class="lineno"> 393</span> Component {

</div>

<div class="line">

<span id="l00394"></span><span class="lineno"> 394</span> id:
buddyComponent

</div>

<div class="line">

<span id="l00395"></span><span class="lineno"> 395</span>
KirigamiControls.Heading {

</div>

<div class="line">

<span id="l00396"></span><span class="lineno"> 396</span> id: labelItem

</div>

<div class="line">

<span id="l00397"></span><span class="lineno"> 397</span>

</div>

<div class="line">

<span id="l00398"></span><span class="lineno"> 398</span>
<span class="keyword">property</span> Item item

</div>

<div class="line">

<span id="l00399"></span><span class="lineno"> 399</span>
<span class="keyword">property</span>
<span class="keywordtype">int</span> index

</div>

<div class="line">

<span id="l00400"></span><span class="lineno"> 400</span>

</div>

<div class="line">

<span id="l00401"></span><span class="lineno"> 401</span> Layout.row:
item?.Layout?.row

</div>

<div class="line">

<span id="l00402"></span><span class="lineno"> 402</span> Layout.column:
0

</div>

<div class="line">

<span id="l00403"></span><span class="lineno"> 403</span>

</div>

<div class="line">

<span id="l00404"></span><span class="lineno"> 404</span> enabled: {

</div>

<div class="line">

<span id="l00405"></span><span class="lineno"> 405</span>
<span class="keyword">const</span> buddy =
item?.KirigamiLayouts.FormData.buddyFor;

</div>

<div class="line">

<span id="l00406"></span><span class="lineno"> 406</span>
<span class="keywordflow">if</span> (buddy) {

</div>

<div class="line">

<span id="l00407"></span><span class="lineno"> 407</span>
<span class="keywordflow">return</span> buddy.enabled;

</div>

<div class="line">

<span id="l00408"></span><span class="lineno"> 408</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00409"></span><span class="lineno"> 409</span>
<span class="keywordflow">return</span> item?.enabled ??
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00410"></span><span class="lineno"> 410</span> }

</div>

<div class="line">

<span id="l00411"></span><span class="lineno"> 411</span> }

</div>

<div class="line">

<span id="l00412"></span><span class="lineno"> 412</span> visible:
(item?.visible && (root.wideMode \|\| text.length \> 0)) ??
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00413"></span><span class="lineno"> 413</span>
Primitives.MnemonicData.enabled: {

</div>

<div class="line">

<span id="l00414"></span><span class="lineno"> 414</span>
<span class="keyword">const</span> buddy =
item?.KirigamiLayouts.FormData.buddyFor as Item;

</div>

<div class="line">

<span id="l00415"></span><span class="lineno"> 415</span>
<span class="keywordflow">if</span> (buddy && buddy.enabled &&
buddy.visible && buddy.activeFocusOnTab) {

</div>

<div class="line">

<span id="l00416"></span><span class="lineno"> 416</span>
<span class="comment">// Only set mnemonic if the buddy doesn't already
have one.</span>

</div>

<div class="line">

<span id="l00417"></span><span class="lineno"> 417</span>
<span class="keyword">const</span> buddyMnemonic =
buddy.Primitives.MnemonicData;

</div>

<div class="line">

<span id="l00418"></span><span class="lineno"> 418</span>
<span class="keywordflow">return</span> !buddyMnemonic.label \|\|
!buddyMnemonic.enabled;

</div>

<div class="line">

<span id="l00419"></span><span class="lineno"> 419</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00420"></span><span class="lineno"> 420</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00421"></span><span class="lineno"> 421</span> }

</div>

<div class="line">

<span id="l00422"></span><span class="lineno"> 422</span> }

</div>

<div class="line">

<span id="l00423"></span><span class="lineno"> 423</span>
Primitives.MnemonicData.controlType: Primitives.MnemonicData.FormLabel

</div>

<div class="line">

<span id="l00424"></span><span class="lineno"> 424</span>
Primitives.MnemonicData.label: item?.KirigamiLayouts.FormData.label ??
<span class="stringliteral">""</span>

</div>

<div class="line">

<span id="l00425"></span><span class="lineno"> 425</span> text:
Primitives.MnemonicData.richTextLabel

</div>

<div class="line">

<span id="l00426"></span><span class="lineno"> 426</span>
Accessible.name: Primitives.MnemonicData.plainTextLabel

</div>

<div class="line">

<span id="l00427"></span><span class="lineno"> 427</span> type:
item?.KirigamiLayouts.FormData.isSection ?
KirigamiControls.Heading.Type.Primary :
KirigamiControls.Heading.Type.Normal

</div>

<div class="line">

<span id="l00428"></span><span class="lineno"> 428</span>

</div>

<div class="line">

<span id="l00429"></span><span class="lineno"> 429</span> level:
item?.KirigamiLayouts.FormData.isSection ? 3 : 5

</div>

<div class="line">

<span id="l00430"></span><span class="lineno"> 430</span>

</div>

<div class="line">

<span id="l00431"></span><span class="lineno"> 431</span>
Layout.columnSpan: item?.KirigamiLayouts.FormData.isSection ?
lay.columns : 1

</div>

<div class="line">

<span id="l00432"></span><span class="lineno"> 432</span>
Layout.preferredHeight: {

</div>

<div class="line">

<span id="l00433"></span><span class="lineno"> 433</span>
<span class="keywordflow">if</span> (!item) {

</div>

<div class="line">

<span id="l00434"></span><span class="lineno"> 434</span>
<span class="keywordflow">return</span> 0;

</div>

<div class="line">

<span id="l00435"></span><span class="lineno"> 435</span> }

</div>

<div class="line">

<span id="l00436"></span><span class="lineno"> 436</span>
<span class="keywordflow">if</span>
(item.KirigamiLayouts.FormData.label.length \> 0) {

</div>

<div class="line">

<span id="l00437"></span><span class="lineno"> 437</span>
<span class="comment">// Add extra whitespace before textual section
headers, which</span>

</div>

<div class="line">

<span id="l00438"></span><span class="lineno"> 438</span>
<span class="comment">// looks better than separator lines</span>

</div>

<div class="line">

<span id="l00439"></span><span class="lineno"> 439</span>
<span class="keywordflow">if</span>
(item.KirigamiLayouts.FormData.isSection && labelItem.index !== 0) {

</div>

<div class="line">

<span id="l00440"></span><span class="lineno"> 440</span>
<span class="keywordflow">return</span> implicitHeight +
Platform.Units.largeSpacing \* 2;

</div>

<div class="line">

<span id="l00441"></span><span class="lineno"> 441</span> }

</div>

<div class="line">

<span id="l00442"></span><span class="lineno"> 442</span>
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (root.wideMode &&
!(item.KirigamiLayouts.FormData.buddyFor instanceof TextEdit)) {

</div>

<div class="line">

<span id="l00443"></span><span class="lineno"> 443</span>
<span class="keywordflow">return</span> Math.max(implicitHeight,
item.KirigamiLayouts.FormData.buddyFor?.height ?? implicitHeight)

</div>

<div class="line">

<span id="l00444"></span><span class="lineno"> 444</span> }

</div>

<div class="line">

<span id="l00445"></span><span class="lineno"> 445</span>
<span class="keywordflow">return</span> implicitHeight;

</div>

<div class="line">

<span id="l00446"></span><span class="lineno"> 446</span> }

</div>

<div class="line">

<span id="l00447"></span><span class="lineno"> 447</span>
<span class="keywordflow">return</span> Platform.Units.smallSpacing;

</div>

<div class="line">

<span id="l00448"></span><span class="lineno"> 448</span> }

</div>

<div class="line">

<span id="l00449"></span><span class="lineno"> 449</span>

</div>

<div class="line">

<span id="l00450"></span><span class="lineno"> 450</span>
Layout.alignment: temp.effectiveLayout(item)

</div>

<div class="line">

<span id="l00451"></span><span class="lineno"> 451</span>
verticalAlignment: temp.effectiveTextLayout(item)

</div>

<div class="line">

<span id="l00452"></span><span class="lineno"> 452</span>

</div>

<div class="line">

<span id="l00453"></span><span class="lineno"> 453</span>
Layout.fillWidth: !root.wideMode

</div>

<div class="line">

<span id="l00454"></span><span class="lineno"> 454</span> wrapMode:
Text.Wrap

</div>

<div class="line">

<span id="l00455"></span><span class="lineno"> 455</span>

</div>

<div class="line">

<span id="l00456"></span><span class="lineno"> 456</span>
Layout.topMargin: {

</div>

<div class="line">

<span id="l00457"></span><span class="lineno"> 457</span>
<span class="keywordflow">if</span> (!item) {

</div>

<div class="line">

<span id="l00458"></span><span class="lineno"> 458</span>
<span class="keywordflow">return</span> 0;

</div>

<div class="line">

<span id="l00459"></span><span class="lineno"> 459</span> }

</div>

<div class="line">

<span id="l00460"></span><span class="lineno"> 460</span>
<span class="keywordflow">if</span>
(item.KirigamiLayouts.FormData.buddyFor && root.wideMode &&
item.KirigamiLayouts.FormData.buddyFor.parent !== root) {

</div>

<div class="line">

<span id="l00461"></span><span class="lineno"> 461</span>
<span class="keywordflow">return</span>
item.KirigamiLayouts.FormData.buddyFor.y;

</div>

<div class="line">

<span id="l00462"></span><span class="lineno"> 462</span> }

</div>

<div class="line">

<span id="l00463"></span><span class="lineno"> 463</span>
<span class="keywordflow">if</span>
(item?.KirigamiLayouts.FormData.isSection && text.length \> 0) {

</div>

<div class="line">

<span id="l00464"></span><span class="lineno"> 464</span>
<span class="keywordflow">return</span> Platform.Units.largeSpacing \*
2;

</div>

<div class="line">

<span id="l00465"></span><span class="lineno"> 465</span> }

</div>

<div class="line">

<span id="l00466"></span><span class="lineno"> 466</span>
<span class="keywordflow">if</span> (index === 0 \|\| root.wideMode) {

</div>

<div class="line">

<span id="l00467"></span><span class="lineno"> 467</span>
<span class="keywordflow">return</span> 0;

</div>

<div class="line">

<span id="l00468"></span><span class="lineno"> 468</span> }

</div>

<div class="line">

<span id="l00469"></span><span class="lineno"> 469</span>
<span class="keywordflow">return</span> Platform.Units.largeSpacing \*
2;

</div>

<div class="line">

<span id="l00470"></span><span class="lineno"> 470</span> }

</div>

<div class="line">

<span id="l00471"></span><span class="lineno"> 471</span> onItemChanged:
{

</div>

<div class="line">

<span id="l00472"></span><span class="lineno"> 472</span>
<span class="keywordflow">if</span>
(item.Accessible.hasOwnProperty(<span class="stringliteral">"labelledBy"</span>))
{

</div>

<div class="line">

<span id="l00473"></span><span class="lineno"> 473</span>
item.Accessible.labelledBy = <span class="keyword">this</span>

</div>

<div class="line">

<span id="l00474"></span><span class="lineno"> 474</span> }

</div>

<div class="line">

<span id="l00475"></span><span class="lineno"> 475</span>

</div>

<div class="line">

<span id="l00476"></span><span class="lineno"> 476</span>
<span class="keywordflow">if</span> (!item) {

</div>

<div class="line">

<span id="l00477"></span><span class="lineno"> 477</span> destroy();

</div>

<div class="line">

<span id="l00478"></span><span class="lineno"> 478</span> }

</div>

<div class="line">

<span id="l00479"></span><span class="lineno"> 479</span> }

</div>

<div class="line">

<span id="l00480"></span><span class="lineno"> 480</span> Shortcut {

</div>

<div class="line">

<span id="l00481"></span><span class="lineno"> 481</span> sequence:
labelItem.Primitives.MnemonicData.sequence

</div>

<div class="line">

<span id="l00482"></span><span class="lineno"> 482</span> onActivated: {

</div>

<div class="line">

<span id="l00483"></span><span class="lineno"> 483</span>
<span class="keyword">const</span> buddy =
labelItem.item.KirigamiLayouts.FormData.buddyFor;

</div>

<div class="line">

<span id="l00484"></span><span class="lineno"> 484</span>

</div>

<div class="line">

<span id="l00485"></span><span class="lineno"> 485</span>
<span class="keyword">const</span> buttonBuddy = buddy as
T.AbstractButton;

</div>

<div class="line">

<span id="l00486"></span><span class="lineno"> 486</span>
<span class="comment">// animateClick is only in Qt 6.8,</span>

</div>

<div class="line">

<span id="l00487"></span><span class="lineno"> 487</span>
<span class="comment">// it also takes into account focus policy.</span>

</div>

<div class="line">

<span id="l00488"></span><span class="lineno"> 488</span>
<span class="keywordflow">if</span> (buttonBuddy &&
buttonBuddy.animateClick) {

</div>

<div class="line">

<span id="l00489"></span><span class="lineno"> 489</span>
buttonBuddy.animateClick();

</div>

<div class="line">

<span id="l00490"></span><span class="lineno"> 490</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00491"></span><span class="lineno"> 491</span>
buddy.forceActiveFocus(Qt.ShortcutFocusReason);

</div>

<div class="line">

<span id="l00492"></span><span class="lineno"> 492</span> }

</div>

<div class="line">

<span id="l00493"></span><span class="lineno"> 493</span> }

</div>

<div class="line">

<span id="l00494"></span><span class="lineno"> 494</span> }

</div>

<div class="line">

<span id="l00495"></span><span class="lineno"> 495</span> }

</div>

<div class="line">

<span id="l00496"></span><span class="lineno"> 496</span> }

</div>

<div class="line">

<span id="l00497"></span><span class="lineno"> 497</span>}

</div>

<div id="aclassFormLayout_html_a0909bc18b1d8e661ab8343fe6aaaffc2"
class="ttc">

<div class="ttname">

[FormLayout::twinFormLayouts](classFormLayout.html#a0909bc18b1d8e661ab8343fe6aaaffc2)

</div>

<div class="ttdeci">

list\< Item \> twinFormLayouts

</div>

<div class="ttdef">

**Definition** [FormLayout.qml:77](#l00077)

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
