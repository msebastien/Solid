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

SearchDialog.qml

</div>

</div>

</div>

<div class="contents">

<div class="fragment">

<div class="line">

<span id="l00001"></span><span class="lineno">
1</span><span class="comment">// SPDX-FileCopyrightText: 2023 Tobias
Fella \<tobias.fella@kde.org\></span>

</div>

<div class="line">

<span id="l00002"></span><span class="lineno">
2</span><span class="comment">// SPDX-FileCopyrightText: 2024 Carl
Schwan \<carl@carlschwan.eu\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment">// SPDX-License-Identifier:
LGPL-2.0-or-later</span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno"> 4</span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno"> 5</span>pragma
ComponentBehavior: Bound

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
QtQuick.Layouts

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>import
org.kde.kirigami.controls as KirigamiControls

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>import
org.kde.kirigami.primitives as Primitives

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
16</span><span class="comment"> \qmltype SearchDialog</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \inqmlmodule
org.kde.kirigami.dialogs</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \brief A dialog to let's you do a global
search across your applications</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> documents, chat rooms and more.</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> Example usage for a chat app where we
want to quickly search for a room.</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \qml</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> import QtQuick</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> import org.kde.kitemmodels as
KItemModels</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> Kirigami.SearchDialog {</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> id: root</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> onTextChanged: {</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> sortModel.filterString = text;</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> onAccepted:
listView.currentItem.clicked()</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> emptyText: i18nc("Placeholder message",
"No room found.")</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> model: KItemModels.KSortFilterProxyModel
{</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> id: sortModel</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> sourceModel: RoomModel { }</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> delegate: RoomDelegate {</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> onClicked: root.close()</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> Shortcut {</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> sequence: "Ctrl+K"</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> onActivated: root.open()</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \endqml</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> \image searchdialog.png</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> \note This component is unsuitable on
mobile. Instead on mobile prefer to</span>

</div>

<div id="foldopen00059" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00059"></span><span class="lineno">
<a href="classSearchDialog.html" class="line">59</a></span><span class="comment">
use a separate page for the search.</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> \note By default, the title and
standardButtons property are ignored.</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> \since 6.3</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>QQC2.Dialog {

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
<a href="classSearchDialog.html#a547a6be7e1d3ea8f7f5a1aa02df777b9"
class="line">65</a></span> id: root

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
68</span><span class="comment"> \qmlproperty model
SearchDialog::model</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> This property holds an alias to the
model of the internal ListView.</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
<a href="classSearchDialog.html#a8bcc41bd879399ad531406a8a1d55f2d"
class="line">70</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> property alias
model: listView.model

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> \qmlproperty Component
SearchDialog::delegate</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
<a href="classSearchDialog.html#a0ca0675f619c258d81e2ddc58de9ae5c"
class="line">75</a></span><span class="comment"> This property holds an
alias to the delegate component of the internal ListView.</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> property alias
delegate: listView.delegate

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> \qmlproperty Item
SearchDialog::currentItem</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> This property holds an alias to the
currentItem component of the internal ListView.</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span> property alias
currentItem: listView.currentItem

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
<a href="classSearchDialog.html#a7116add1459cc19187b12d26bdce0d65"
class="line">84</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"> \qmlproperty enumeration
SearchDialog::section.criteria</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> \qmlproperty Component
SearchDialog::section.delegate</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> \qmlproperty enumneration
SearchDialog::section.labelPositioning</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
<a href="classSearchDialog.html#a51ea9d21cd19244be217ada86d6582ee"
class="line">89</a></span><span class="comment"> \qmlproperty string
SearchDialog::section.property</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> This property holds an alias to the
section component of the internal ListView.</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> property alias
section: listView.section

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
<a href="classSearchDialog.html#aed39245f50757ef1fa533e7a3ef800d9"
class="line">96</a></span><span class="comment"> \qmlproperty string
SearchDialog::text</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"> This property holds an alias to the
content of the search field.</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> property alias
text: searchField.text

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> \qmlproperty list\<Action\>
SearchDialog::searchFieldLeftActions</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
<a href="classSearchDialog.html#ae211a275f220527e49623400bbd0f7f9"
class="line">103</a></span><span class="comment"> This property holds an
alias to the left actions of the search field.</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="comment"> \sa ActionTextField::leftActions</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span> property alias
searchFieldLeftActions: searchField.leftActions

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
<a href="classSearchDialog.html#a77d571e0d0543eff11842b13e77f138b"
class="line">108</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"> \qmlproperty list\<Action\>
SearchDialog::searchFieldRightActions</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"> This property holds an alias to the
right actions of the search field.</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
<a href="classSearchDialog.html#a95de4340c93e82229659e2ab675edcf8"
class="line">113</a></span><span class="comment"> \sa
ActionTextField::rightActions</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span> property alias
searchFieldRightActions: searchField.rightActions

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
118</span><span class="comment"> \qmlproperty string
SearchDialog::searchFieldPlaceholderText</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
<a href="classSearchDialog.html#a3b0e24b2a706fedd4477be4f0c4c2131"
class="line">119</a></span><span class="comment"> The placeholder text
shown in the (empty) search field.</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span> property alias
searchFieldPlaceholderText: searchField.placeholderText

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="comment"> \qmlproperty int
SearchDialog::count</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="comment"> This property holds the number of
search results displayed in the internal ListView.</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span> property alias
count: listView.count

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
<a href="classSearchDialog.html#a86b263ec88e13c3fd84055f787631a05"
class="line">130</a></span><span class="comment"> \qmlproperty string
SearchDialog::emptyText</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span><span class="comment"> This property holds an alias to the
placeholder message text displayed</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="comment"> when the internal list view is
empty.</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span> property alias
emptyText: placeholder.text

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
137</span><span class="comment"> \qmlproperty string
SearchDialog::emptyIcon.name</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="comment"> \qmlproperty string
SearchDialog::emptyIcon.source</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
139</span><span class="comment"> \qmlproperty int
SearchDialog::emptyIcon.width</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
<a href="classSearchDialog.html#acc648365380b33f6d5cf4af2a7ae2e26"
class="line">140</a></span><span class="comment"> \qmlproperty int
SearchDialog::emptyIcon.height</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
141</span><span class="comment"> \qmlproperty color
SearchDialog::emptyIcon.color</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
142</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
143</span><span class="comment"> This property holds an alias to the
placeholder message icon displayed</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
144</span><span class="comment"> when the internal list view is
empty.</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span> property alias
emptyIcon: placeholder.icon

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
148</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
149</span><span class="comment"> \qmlproperty Action
SearchDialog::emptyHelpfulAction</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
150</span><span class="comment"> \brief Helpful action when the list is
empty</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno">
151</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno">
152</span><span class="comment"> This property holds an alias to the
helpful action of the placeholder message</span>

</div>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno">
153</span><span class="comment"> when the internal list view is
empty.</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno">
154</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno">
155</span><span class="comment"> \since 6.10</span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno">
156</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span> property alias
emptyHelpfulAction: placeholder.helpfulAction

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span> width:
Math.min(Platform.Units.gridUnit \* 35, parent.width - leftMargin -
rightMargin)

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span> height:
Math.min(Platform.Units.gridUnit \* 20, parent.height)

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span> padding: 0

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span> header: null

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span> footer: null

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>
standardButtons: QQC2.Dialog.NoButton

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>
anchors.centerIn: parent

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span> modal: true

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span> onOpened: {

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>
searchField.forceActiveFocus();

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>
searchField.text = <span class="stringliteral">""</span>;

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span>
listView.currentIndex = 0;

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span> }

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span> contentItem:
ColumnLayout {

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span> spacing: 0

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>
KirigamiControls.SearchField {

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span> id:
searchField

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span> background:
null

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span>

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span>
Layout.margins: Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span>
Keys.onDownPressed: {

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span>
<span class="keyword">const</span> listViewHadFocus =
listView.activeFocus;

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span>
listView.forceActiveFocus();

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span>
<span class="keywordflow">if</span> (listView.currentIndex \<
listView.count - 1) {

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>
<span class="comment">// don't move to the next entry when we just
changed focus from the search field to the list view</span>

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span>
<span class="keywordflow">if</span> (listViewHadFocus) {

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span>
listView.currentIndex++;

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span> }

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span>
listView.currentIndex = 0;

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span> }

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span> }

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>
Keys.onUpPressed: {

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span>
listView.forceActiveFocus();

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span>
<span class="keywordflow">if</span> (listView.currentIndex === 0) {

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span>
listView.currentIndex = listView.count - 1;

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span>
listView.currentIndex--;

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span> }

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span> }

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span>
Keys.onPressed: (event) =\> {

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span>
<span class="keywordflow">switch</span> (event.key) {

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span>
<span class="keywordflow">case</span> Qt.Key_PageDown:

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span>
listView.forceActiveFocus();

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span>
listView.currentIndex = Math.min(listView.count - 1,
listView.currentIndex + Math.floor(listView.height /
listView.currentItem.height));

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span>
<span class="keyword">event</span>.accepted =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span>
<span class="keywordflow">case</span> Qt.Key_PageUp:

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span>
listView.forceActiveFocus();

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span>
listView.currentIndex = Math.max(0, listView.currentIndex -
Math.floor(listView.height / listView.currentItem.height));

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span>
<span class="keyword">event</span>.accepted =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span> }

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span> }

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span>

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span> focusSequence:
<span class="stringliteral">""</span>

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>
focusSequences: \[\]

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span> autoAccept:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span>

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span> onAccepted:
root.accepted()

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span> }

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span>

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span>
Primitives.Separator {

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span> }

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span>

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span>
QQC2.ScrollView {

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span>
Layout.fillHeight: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span>
Keys.forwardTo: searchField

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span>

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span> ListView {

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span> id: listView

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span>

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span> currentIndex:
0

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span> clip:
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>
highlightMoveDuration: 200

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span>
Keys.forwardTo: searchField

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span>
keyNavigationEnabled: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span>

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span>
KirigamiControls.PlaceholderMessage {

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span> id:
placeholder

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span>
anchors.centerIn: parent

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span> width:
parent.width - Platform.Units.gridUnit \* 4

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span> icon.name:
<span class="stringliteral">'system-search-symbolic'</span>

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span> visible:
listView.count === 0 && text.length \> 0

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span> }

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

<span id="l00260"></span><span class="lineno"> 260</span>}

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
