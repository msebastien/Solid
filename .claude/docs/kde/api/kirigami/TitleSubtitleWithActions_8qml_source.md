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

TitleSubtitleWithActions.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2010 Marco
Martin \<notmart@gmail.com\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment"> \* SPDX-FileCopyrightText: 2022 ivan
tkachenko \<me@ratijas.tk\></span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="comment"> \* SPDX-FileCopyrightText: 2023 Arjen
Hiemstra \<ahiemstra@heimr.nl\></span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno">
5</span><span class="comment"> \* SPDX-FileCopyrightText: 2025 Akseli
Lahtinen \<akselmo@akselmo.dev\></span>

</div>

<div class="line">

<span id="l00006"></span><span class="lineno">
6</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno">
7</span><span class="comment"> \* SPDX-License-Identifier:
LGPL-2.0-or-later</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="comment"> \*/</span>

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
QtQuick.Templates as T

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>import
QtQuick.Layouts

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>import
org.kde.kirigami.controls as KirigamiControls

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment">\qmltype TitleSubtitleWithActions</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment">\inqmlmodule
org.kde.kirigami.delegates</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment">\brief A simple title delegate that has
trailing actions.</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment">This is meant to be used in lists for
items that have actions.</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment">For example lists of usernames, with any
related actions after them,</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment">such as rename and delete actions.</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment">Example usage as contentItem of an
ItemDelegate:</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment">\qml</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment">ItemDelegate {</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> id: itemDelegate</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> icon: "user"</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> text: i18nc("@title:row",
"Konqi")</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> readonly property string subtitle:
i18nc("@label", "The Konqueror")</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> Accessible.description: subtitle</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment">
Kirigami.Theme.useAlternateBackgroundColor: true</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> onClicked: \[...\]</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> contentItem:
Kirigami.TitleSubtitleWithActions {</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> title: itemDelegate.title</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> subtitle: itemDelegate.subtitle</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> elide: Text.ElideRight</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> selected: itemDelegate.pressed \|\|
itemDelegate.highlighted</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> actions: \[</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> icon.name: "edit-entry-symbolic"</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> text: i18nc("@action:button", "Modify
user…")</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> onTriggered: \[...\]</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> tooltip: text</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> },</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> icon.name:
"edit-delete-remove-symbolic"</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> text: i18nc("@action:button", "Remove
user…")</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> onTriggered: \[...\]</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> tooltip: text</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> displayHint:
Kirigami.DisplayHint.IconOnly</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> \]</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment">}</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment">\endqml</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment">\sa IconTitleSubtitle</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment">\sa TitleSubtitle</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment">\sa ActionToolBar</span>

</div>

<div id="foldopen00066" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00066"></span><span class="lineno">
<a href="classTitleSubtitleWithActions.html" class="line">66</a></span><span class="comment">\since
6.22</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment">\*/</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>Item {

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> id: root

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \qmlproperty list\<Action\>
TitleSubtitleWithActions::actions</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> \brief This property holds a list of
visible actions.</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> These actions will be given to
ActionToolBar.</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"> To make an action be icons-only,
set</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"> \c displayHint:
Kirigami.DisplayHint.IconOnly on it.</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> <a
href="classTitleSubtitleWithActions.html#a67da34fab3f15aa1d60a30890d5f0b30"
class="line">81</a></span><span class="comment"> Empty by default, so no
actions will be present.</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> \sa ActionToolBar</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> <a
href="classTitleSubtitleWithActions.html#ad62e826134b095b6d99ececb1dcf79cc"
class="line">85</a></span> property list\<T.Action\> <a
href="classTitleSubtitleWithActions.html#a67da34fab3f15aa1d60a30890d5f0b30"
class="code hl_property">actions</a>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> The title to display.</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> required
<span class="keyword">property</span>
<span class="keywordtype">string</span> <a
href="classTitleSubtitleWithActions.html#ad62e826134b095b6d99ececb1dcf79cc"
class="code hl_property">title</a>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> <a
href="classTitleSubtitleWithActions.html#aba45fdfa3f7c120164fd3b12877820d7"
class="line">91</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> The subtitle to display.</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"> default: Empty \c string, so no subtitle
is shown</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> <a
href="classTitleSubtitleWithActions.html#ad8a2908a8cc1c0cfdf919cc39c6a829e"
class="line">97</a></span> <span class="keyword">property</span>
<span class="keywordtype">string</span> <a
href="classTitleSubtitleWithActions.html#aba45fdfa3f7c120164fd3b12877820d7"
class="code hl_property">subtitle</a>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> Should this item be displayed in a
selected style?</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> default: \c false</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> <a
href="classTitleSubtitleWithActions.html#a5005e9d77c1be4ddec2c8968448ae41a"
class="line">104</a></span> <span class="keyword">property</span>
<span class="keywordtype">bool</span> <a
href="classTitleSubtitleWithActions.html#ad8a2908a8cc1c0cfdf919cc39c6a829e"
class="code hl_property">selected</a>:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"> The text elision mode used for both the
title and subtitle.</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> \qmlproperty enumeration
TitleSubtitleWithActions::elide</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"> default: \c Text.ElideRight</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>
<span class="keyword">property</span>
<span class="keywordtype">int</span> <a
href="classTitleSubtitleWithActions.html#a5005e9d77c1be4ddec2c8968448ae41a"
class="code hl_property">elide</a>: Text.ElideRight

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"> This property determines how the icon
and text are displayed within the button.</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"> \qmlproperty enumeration
TitleSubtitleWithActions::displayHint</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"> Permitted values are:</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"> \list</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"> \li Button.IconOnly</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment"> \li Button.TextOnly</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> <a
href="classTitleSubtitleWithActions.html#ade33204f765e07ff5117cbcd7ef60030"
class="line">122</a></span><span class="comment"> \li
Button.TextBesideIcon</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="comment"> \li Button.TextUnderIcon</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="comment"> \endlist</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><span class="comment"> default: \c
Button.TextBesideIcon</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> <a
href="classTitleSubtitleWithActions.html#ac45e0984a5f0b761e5f0930861b34178"
class="line">128</a></span><span class="comment"> \sa
ActionToolBar</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="comment"> \sa AbstractButton</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>
<span class="keyword">property</span> alias <a
href="classTitleSubtitleWithActions.html#ade33204f765e07ff5117cbcd7ef60030"
class="code hl_property">displayHint</a>: actionToolBar.display

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
134</span><span class="comment"> \qmlproperty enumeration
TitleSubtitleWithActions::textFormat</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
135</span><span class="comment"> The way the text property for the title
and subtitle should be displayed.</span>

</div>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
136</span><span class="comment"> \since 6.31</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>
<span class="keyword">property</span> alias <a
href="classTitleSubtitleWithActions.html#ac45e0984a5f0b761e5f0930861b34178"
class="code hl_property">textFormat</a>: titleSubtitle.textFormat

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span> implicitWidth:
layout.implicitWidth

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>
implicitHeight: layout.implicitHeight

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span> RowLayout {

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span> id: layout

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span> anchors.fill:
root

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span> spacing:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>
<a href="classTitleSubtitle.html"
class="code hl_class">TitleSubtitle</a> {

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span> id:
titleSubtitle

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>
Layout.maximumWidth: Math.ceil(implicitWidth)

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>
Layout.alignment: Qt.AlignLeft

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span> <a
href="classTitleSubtitleWithActions.html#ad62e826134b095b6d99ececb1dcf79cc"
class="code hl_property">title</a>: root.title

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span> <a
href="classTitleSubtitleWithActions.html#aba45fdfa3f7c120164fd3b12877820d7"
class="code hl_property">subtitle</a>: root.subtitle

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span> <a
href="classTitleSubtitleWithActions.html#a5005e9d77c1be4ddec2c8968448ae41a"
class="code hl_property">elide</a>: root.elide

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span> <a
href="classTitleSubtitleWithActions.html#ad8a2908a8cc1c0cfdf919cc39c6a829e"
class="code hl_property">selected</a>: root.selected

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span> }

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>
KirigamiControls.ActionToolBar {

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span> id:
actionToolBar

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span>
Layout.fillHeight: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span> <a
href="classTitleSubtitleWithActions.html#a67da34fab3f15aa1d60a30890d5f0b30"
class="code hl_property">actions</a>: root.actions

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span> alignment:
Qt.AlignRight

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span> flat:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span> }

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span> }

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>}

</div>

<div id="aclassTitleSubtitleWithActions_html_a5005e9d77c1be4ddec2c8968448ae41a"
class="ttc">

<div class="ttname">

[TitleSubtitleWithActions::elide](classTitleSubtitleWithActions.html#a5005e9d77c1be4ddec2c8968448ae41a)

</div>

<div class="ttdeci">

int elide

</div>

<div class="ttdef">

**Definition** [TitleSubtitleWithActions.qml:104](#l00104)

</div>

</div>

<div id="aclassTitleSubtitleWithActions_html_a67da34fab3f15aa1d60a30890d5f0b30"
class="ttc">

<div class="ttname">

[TitleSubtitleWithActions::actions](classTitleSubtitleWithActions.html#a67da34fab3f15aa1d60a30890d5f0b30)

</div>

<div class="ttdeci">

listTAction actions

</div>

<div class="ttdoc">

This property holds a list of visible actions.

</div>

<div class="ttdef">

**Definition** [TitleSubtitleWithActions.qml:81](#l00081)

</div>

</div>

<div id="aclassTitleSubtitleWithActions_html_aba45fdfa3f7c120164fd3b12877820d7"
class="ttc">

<div class="ttname">

[TitleSubtitleWithActions::subtitle](classTitleSubtitleWithActions.html#aba45fdfa3f7c120164fd3b12877820d7)

</div>

<div class="ttdeci">

string subtitle

</div>

<div class="ttdef">

**Definition** [TitleSubtitleWithActions.qml:91](#l00091)

</div>

</div>

<div id="aclassTitleSubtitleWithActions_html_ac45e0984a5f0b761e5f0930861b34178"
class="ttc">

<div class="ttname">

[TitleSubtitleWithActions::textFormat](classTitleSubtitleWithActions.html#ac45e0984a5f0b761e5f0930861b34178)

</div>

<div class="ttdeci">

alias textFormat

</div>

<div class="ttdef">

**Definition** [TitleSubtitleWithActions.qml:128](#l00128)

</div>

</div>

<div id="aclassTitleSubtitleWithActions_html_ad62e826134b095b6d99ececb1dcf79cc"
class="ttc">

<div class="ttname">

[TitleSubtitleWithActions::title](classTitleSubtitleWithActions.html#ad62e826134b095b6d99ececb1dcf79cc)

</div>

<div class="ttdeci">

string title

</div>

<div class="ttdef">

**Definition** [TitleSubtitleWithActions.qml:85](#l00085)

</div>

</div>

<div id="aclassTitleSubtitleWithActions_html_ad8a2908a8cc1c0cfdf919cc39c6a829e"
class="ttc">

<div class="ttname">

[TitleSubtitleWithActions::selected](classTitleSubtitleWithActions.html#ad8a2908a8cc1c0cfdf919cc39c6a829e)

</div>

<div class="ttdeci">

bool selected

</div>

<div class="ttdef">

**Definition** [TitleSubtitleWithActions.qml:97](#l00097)

</div>

</div>

<div id="aclassTitleSubtitleWithActions_html_ade33204f765e07ff5117cbcd7ef60030"
class="ttc">

<div class="ttname">

[TitleSubtitleWithActions::displayHint](classTitleSubtitleWithActions.html#ade33204f765e07ff5117cbcd7ef60030)

</div>

<div class="ttdeci">

alias displayHint

</div>

<div class="ttdef">

**Definition** [TitleSubtitleWithActions.qml:122](#l00122)

</div>

</div>

<div id="aclassTitleSubtitle_html" class="ttc">

<div class="ttname">

[TitleSubtitle](classTitleSubtitle.html)

</div>

<div class="ttdoc">

A simple item containing a title and subtitle label.

</div>

<div class="ttdef">

**Definition**
[TitleSubtitle.qml:44](TitleSubtitle_8qml_source.html#l00044)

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
