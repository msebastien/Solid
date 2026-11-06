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

ListItemDragHandle.qml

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
3</span><span class="comment"> \* SPDX-FileCopyrightText: 2024 Filipe
Azevedo \<pasnox@gmail.com\></span>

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

<span id="l00008"></span><span class="lineno">
8</span><span class="keyword">import</span> QtQuick

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
org.kde.kirigami.primitives as Primitives<span class="comment"></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="comment"> \qmltype ListItemDragHandle</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> \brief A handle to reorder items in a
view.</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> Implements a drag handle supposed to be
in items in ListViews to reorder items.</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> The ListView must visualize a model
which supports item reordering,</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> such as ListModel.move() or
QAbstractItemModel instances with moveRows() correctly
implemented.</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> In order for ListItemDragHandle to work
correctly, the listItem that is being dragged</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> should not directly be the delegate of
the ListView, but a child of it.</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> \code</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> import QtQuick</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> import QtQuick.Layouts</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> import QtQuick.Controls as QQC2</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> ...</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> Component {</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> id: delegateComponent</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> QQC2.ItemDelegate {</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> id: listItem</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> contentItem: RowLayout {</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> Kirigami.ListItemDragHandle {</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> listItem: listItem</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> listView: mainList</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> onMoveRequested: (oldIndex, newIndex)
=\> {</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> listModel.move(oldIndex, newIndex,
1);</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> QQC2.Label {</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> text: model.label</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> ListView {</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> id: mainList</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> model: ListModel {</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> id: listModel</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> ListElement {</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> label: "Item 1"</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> ListElement {</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> label: "Item 2"</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> ListElement {</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> label: "Item 3"</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> //this is optional to make list items
animated when reordered</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> moveDisplaced: Transition {</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> YAnimator {</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> duration:
Kirigami.Units.longDuration</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> easing.type: Easing.InOutQuad</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> delegate: Loader {</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> width: mainList.width</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> sourceComponent:
delegateComponent</span>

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
76</span><span class="comment"> ...</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> \endcode</span>

</div>

<div id="foldopen00078" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00078"></span><span class="lineno">
<a href="classListItemDragHandle.html" class="line">78</a></span><span class="comment">
\*/</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>Item {

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> id: root

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> \brief This property holds the delegate
that will be dragged around.</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
<a href="classListItemDragHandle.html#ae8aa38932660276b66d033339a2b3afd"
class="line">85</a></span><span class="comment"> \note This item must be
a child of the actual ListView's delegate.</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> property Item
listItem

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
<a href="classListItemDragHandle.html#ace12ac658f1f1b0f7801e1eb5683b65a"
class="line">89</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> \brief This property holds the ListView
that the delegate belong to.</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> property
ListView listView

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
<a href="classListItemDragHandle.html#a89642eb24d7e05934cb64fbe6d8bdf2b"
class="line">93</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"> \brief This property holds the fact that
we are doing incremental move requests or not.</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span> property bool
incrementalMoves: true

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
<a href="classListItemDragHandle.html#a9cc31d695c6493a63e6ac48c978d03e6"
class="line">98</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> \brief This property holds the fact
that the handle is being dragged.</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span> readonly
property alias dragActive: mouseArea.drag.active

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="comment"> \brief This signal is emitted when the
drag handle wants to move the item in the model.</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"> The following example does the move in
the case a ListModel is used:</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> \code</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"> onMoveRequested: (oldIndex, newIndex)
=\> {</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"> listModel.move(oldIndex, newIndex,
1);</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> \endcode</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
<a href="classListItemDragHandle.html#a2d4d56cbc7e01cff49dac009d8af0c4a"
class="line">113</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"> \a oldIndex The index the item is
currently at.</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"> \a newIndex The index we want to move
the item to.</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span> signal
moveRequested(int oldIndex, int newIndex)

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
121</span><span class="comment"> \brief This signal is emitted when the
drag operation is complete and the item has been</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
<a href="classListItemDragHandle.html#a8d1d753e9b6df9ae17014a384c2d1ac2"
class="line">122</a></span><span class="comment"> dropped in the new
final position.</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="comment"> \a oldIndex The index the item is
currently at.</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><span class="comment"> \a newIndex The index we want to drop
the item to.</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span> signal
dropped(int oldIndex, int newIndex)

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span> implicitWidth:
Platform.Units.iconSizes.smallMedium

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>
implicitHeight: Platform.Units.iconSizes.smallMedium

</div>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span> MouseArea {

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span> id: mouseArea

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span> anchors.fill:
parent

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span> drag {

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span> target:
root.listItem

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span> axis:
Drag.YAxis

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span> minimumY: 0

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span> }

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span> cursorShape:
pressed ? Qt.ClosedHandCursor : Qt.OpenHandCursor

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span>
preventStealing: true

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span> QtObject {

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span> id:
\_previousMove

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span> property int
oldIndex: -1

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span> property int
newIndex: -1

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span> function
reset() {

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>
\_previousMove.oldIndex = -1;

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>
\_previousMove.newIndex = -1;

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span> }

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span> }

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>
Primitives.Icon {

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span> id: internal

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span> anchors.fill:
parent

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span> source:
<span class="stringliteral">"handle-sort"</span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span> opacity:
mouseArea.pressed \|\| (!Platform.Settings.tabletMode &&
root.listItem.hovered) ? 1 : 0.6

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>
<span class="keyword">property</span> real startY

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>
<span class="keyword">property</span> real mouseDownY

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>
<span class="keyword">property</span> Item originalParent

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>
<span class="keyword">property</span> real listItemLastY

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span> draggingUp

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span> function
arrangeItem() {

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>
<span class="keyword">const</span> newIndex = root.listView.indexAt(1,
root.listView.contentItem.mapFromItem(root.listItem, 0,
root.listItem.height / 2).y);

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span>
<span class="keywordflow">if</span> (newIndex \> -1 &&
((root.incrementalMoves && internal.draggingUp && newIndex \< index)
\|\|

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span>
(root.incrementalMoves && !internal.draggingUp && newIndex \> index)
\|\|

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span>
(!root.incrementalMoves && newIndex \< root.listView.count))) {

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span>
<span class="keywordflow">if</span> (\_previousMove.oldIndex === index
&& \_previousMove.newIndex === newIndex) {

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span> }

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>
\_previousMove.oldIndex = index;

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span>
\_previousMove.newIndex = newIndex;

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span>
root.moveRequested(index, newIndex);

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span> }

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span> }

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span> }

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span>

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span> onPressed:
mouse =\> {

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span>
dropAnimation.stop();

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span>
internal.originalParent = root.listItem.parent;

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>
root.listItem.parent = root.listView;

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span>
root.listItem.y =
internal.originalParent.mapToItem(root.listItem.parent, root.listItem.x,
root.listItem.y).y;

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span>
internal.originalParent.z = 99;

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span>
internal.startY = root.listItem.y;

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span>
internal.listItemLastY = root.listItem.y;

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span>
internal.mouseDownY = mouse.y;

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>
<span class="comment">// while dragging listItem's height could
change</span>

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span>
<span class="comment">// we want a const maximumY during the dragging
time</span>

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>
mouseArea.drag.maximumY = root.listView.height - root.listItem.height;

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span> }

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span>

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span>
onPositionChanged: mouse =\> {

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span>
<span class="keywordflow">if</span> (!pressed \|\| root.listItem.y ===
internal.listItemLastY) {

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span> }

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span>

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span>
internal.draggingUp = root.listItem.y \< internal.listItemLastY

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span>
internal.listItemLastY = root.listItem.y;

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span>

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span>
internal.arrangeItem();

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span>

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span>
<span class="comment">// autoscroll when the dragging item reaches the
listView's top/bottom boundary</span>

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span>
scrollTimer.running = (root.listView.contentHeight \>
root.listView.height)

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span> &&
((root.listItem.y === 0 && !root.listView.atYBeginning)

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span> \|\|
(root.listItem.y === mouseArea.drag.maximumY && !root.listView.atYEnd));

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span> }

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span>

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span> onReleased:
mouse =\> dropped()

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span> onCanceled:
dropped()

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span>

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span> function
dropped() {

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span>
root.listItem.y = internal.originalParent.mapFromItem(root.listItem, 0,
0).y;

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>
root.listItem.parent = internal.originalParent;

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span>
dropAnimation.running = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span>
scrollTimer.running = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span>
root.dropped(\_previousMove.oldIndex, \_previousMove.newIndex);

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span>
\_previousMove.reset();

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span> }

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span>

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span>
SequentialAnimation {

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span> id:
dropAnimation

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span> YAnimator {

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span> target:
root.listItem

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span> from:
root.listItem.y

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span> to: 0

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span> easing.type:
Easing.InOutQuad

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span> }

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span> PropertyAction
{

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span> target:
root.listItem.parent

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span> property:
<span class="stringliteral">"z"</span>

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span> value: 0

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

<span id="l00249"></span><span class="lineno"> 249</span> Timer {

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span> id:
scrollTimer

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span>

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span> interval: 50

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span> repeat:
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span>

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span> onTriggered: {

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span>
<span class="keywordflow">if</span> (internal.draggingUp) {

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span>
root.listView.contentY -= Platform.Units.gridUnit;

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span>
<span class="keywordflow">if</span> (root.listView.atYBeginning) {

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span>
root.listView.positionViewAtBeginning();

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span> stop();

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span> }

</div>

<div class="line">

<span id="l00262"></span><span class="lineno"> 262</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00263"></span><span class="lineno"> 263</span>
root.listView.contentY += Platform.Units.gridUnit;

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span>
<span class="keywordflow">if</span> (root.listView.atYEnd) {

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span>
root.listView.positionViewAtEnd();

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span> stop();

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span> }

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span> }

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span>
internal.arrangeItem();

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span> }

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span> }

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span> }

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span>}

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
