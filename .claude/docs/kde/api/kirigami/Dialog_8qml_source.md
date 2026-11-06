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

Dialog.qml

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
2</span><span class="comment"> SPDX-FileCopyrightText: 2021 Devin Lin
\<espidev@gmail.com\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment"> SPDX-FileCopyrightText: 2021 Noah Davis
\<noahadvs@gmail.com\></span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="comment"> SPDX-FileCopyrightText: 2022 ivan
tkachenko \<me@ratijas.tk\></span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno">
5</span><span class="comment"> SPDX-License-Identifier: LGPL-2.1-only OR
LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL</span>

</div>

<div class="line">

<span id="l00006"></span><span class="lineno">
6</span><span class="comment">\*/</span>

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

<span id="l00010"></span><span class="lineno"> 10</span>import QtQml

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
QtQuick.Controls as QQC2

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>import
org.kde.kirigami as Kirigami

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>import
org.kde.kirigami.controls as KirigamiControls

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>import
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>import
org.kde.kirigami.dialogs as KDialogs

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> \qmltype Dialog</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \inqmlmodule
org.kde.kirigami.dialogs</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> \inherits Dialog</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> \brief Popup dialog that is used for
short tasks and user interaction.</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> Dialog consists of three components: the
header, the content,</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> and the footer.</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> By default, the header is a heading with
text specified by the</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> title property.</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> By default, the footer consists of a row
of buttons specified by</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> the standardButtons and
customFooterActions properties.</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> The implicitHeight and implicitWidth of
the dialog contentItem is</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> the primary hint used for the dialog
size. The dialog will be the</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> minimum size required for the header,
footer and content unless</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> it is larger than maximumHeight and
maximumWidth. Use</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> preferredHeight and preferredWidth in
order to manually specify</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> a size for the dialog.</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> If the content height exceeds the
maximum height of the dialog, the</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> dialog's contents will become
scrollable.</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> If the contentItem is a ListView, the
dialog will take care of the</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> necessary scrollbars and scrolling
behaviour. Do not attempt</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> to nest ListViews (it must be the top
level item), as the scrolling</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> behaviour will not be handled. Use
ListView's header and footer instead.</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> Example for a selection dialog:</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> \qml</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> import QtQuick</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> import QtQuick.Layouts</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> import QtQuick.Controls as QQC2</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> Kirigami.Dialog {</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> title: i18n("Dialog")</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> padding: 0</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> preferredWidth: Kirigami.Units.gridUnit
\* 16</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> standardButtons: Kirigami.Dialog.Ok \|
Kirigami.Dialog.Cancel</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> onAccepted: console.log("OK button
pressed")</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> onRejected:
console.log("Rejected")</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> ColumnLayout {</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> spacing: 0</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> Repeater {</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> model: 5</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> delegate: QQC2.CheckDelegate {</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> topPadding: Kirigami.Units.smallSpacing
\* 2</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> bottomPadding:
Kirigami.Units.smallSpacing \* 2</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> Layout.fillWidth: true</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> text: modelData</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> \endqml</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> Example with scrolling (ListView
scrolling behaviour is handled by the Dialog):</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"> \qml</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> import QtQuick</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> import QtQuick.Layouts</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"> import QtQuick.Controls as QQC2</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> Kirigami.Dialog {</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> id: scrollableDialog</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> title: i18n("Select Number")</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"> ListView {</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"> id: listView</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"> // hints for the dialog
dimensions</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"> implicitWidth: Kirigami.Units.gridUnit
\* 16</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> implicitHeight: Kirigami.Units.gridUnit
\* 16</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> model: 100</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"> delegate: QQC2.RadioDelegate {</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"> topPadding: Kirigami.Units.smallSpacing
\* 2</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="comment"> bottomPadding:
Kirigami.Units.smallSpacing \* 2</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"> implicitWidth: listView.width</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"> text: modelData</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"> \endqml</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"> There are also sub-components of the
Dialog that target specific usecases,</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"> and can reduce boilerplate code if
used.</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"> \sa PromptDialog</span>

</div>

<div id="foldopen00117" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00117"></span><span class="lineno">
<a href="classDialog.html" class="line">117</a></span><span class="comment">
\sa MenuDialog</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>T.Dialog {

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span> id: root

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
<a href="classDialog.html#a892a88a503153f56a8f6ff19853de2ec"
class="line">124</a></span><span class="comment"> \qmlproperty
list\<QtObject\> Dialog::dialogData</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="comment"> \brief This property holds the dialog's
contents; includes Items and QtObjects.</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span> default
property alias dialogData: contentControl.contentData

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
130</span><span class="comment"> \qmlproperty list\<Item\>
Dialog::dialogChildren</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span><span class="comment"> \brief This property holds the content
items of the dialog.</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
<a href="classDialog.html#accb754ac38c41ac073cdeddbfaa97fcb"
class="line">132</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"> The initial height and width of the
dialog is calculated from the</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
134</span><span class="comment"> implicitWidth and implicitHeight of the
content.</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
135</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span> property alias
dialogChildren: contentControl.contentChildren

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
139</span><span class="comment"> \brief This property sets the absolute
maximum height the dialog can have.</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
140</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
141</span><span class="comment"> The height restriction is solely
applied on the content, so if the</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
142</span><span class="comment"> maximum height given is not larger than
the height of the header and</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
143</span><span class="comment"> footer, it will be ignored.</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
<a href="classDialog.html#a4149b433725cab8ba284e6720594c4c0"
class="line">144</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="comment"> This is the window height, subtracted
by largeSpacing on both the top</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="comment"> and bottom.</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span> readonly
property real absoluteMaximumHeight: ((parent && parent.height) \|\|
Infinity) - Platform.Units.largeSpacing \* 2

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
149</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
150</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno">
151</span><span class="comment"> \brief This property holds the absolute
maximum width the dialog can have.</span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno">
<a href="classDialog.html#a59ba4cdd901f34992e06148d9a18a6ee"
class="line">152</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno">
153</span><span class="comment"> By default, it is the window width,
subtracted by largeSpacing on both</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno">
154</span><span class="comment"> the top and bottom.</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno">
155</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span> readonly
property real absoluteMaximumWidth: ((parent && parent.width) \|\|
Infinity) - Platform.Units.largeSpacing \* 2

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span> readonly
property real \_\_borderWidth: !root.hasOwnProperty("popupType") \|\|
popupType === T.Popup.Item ? 1 : 0

</div>

<div class="line">

<span id="l00159"></span><span class="lineno">
159</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno">
160</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno">
161</span><span class="comment"> \brief This property holds the maximum
height the dialog can have</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno">
162</span><span class="comment"> (including the header and
footer).</span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno">
<a href="classDialog.html#a6b4be976d707ab2f49c5101fdb675b1e"
class="line">163</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno">
164</span><span class="comment"> The height restriction is solely
enforced on the content, so if the</span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno">
165</span><span class="comment"> maximum height given is not larger than
the height of the header and</span>

</div>

<div class="line">

<span id="l00166"></span><span class="lineno">
166</span><span class="comment"> footer, it will be ignored.</span>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno">
167</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno">
168</span><span class="comment"> By default, this is
absoluteMaximumHeight.</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno">
<a href="classDialog.html#a566c545188d1e39e4618eb4b1efad0c1"
class="line">169</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span> property real
<a href="classDialog.html#a6b4be976d707ab2f49c5101fdb675b1e"
class="code hl_property">maximumHeight</a>:
<a href="classDialog.html#a4149b433725cab8ba284e6720594c4c0"
class="code hl_property">absoluteMaximumHeight</a>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno">
171</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno">
172</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno">
173</span><span class="comment"> \brief This property holds the maximum
width the dialog can have.</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno">
174</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno">
175</span><span class="comment"> By default, this is
absoluteMaximumWidth.</span>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno">
176</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span> property real
<a href="classDialog.html#a566c545188d1e39e4618eb4b1efad0c1"
class="code hl_property">maximumWidth</a>:
<a href="classDialog.html#a59ba4cdd901f34992e06148d9a18a6ee"
class="code hl_property">absoluteMaximumWidth</a>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno">
178</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00179"></span><span class="lineno">
<a href="classDialog.html#ad905f82314d09f73805313b3d2cf805e"
class="line">179</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno">
180</span><span class="comment"> \brief This property holds the
preferred height of the dialog.</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno">
181</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno">
182</span><span class="comment"> The content will receive a hint for how
tall it should be to have</span>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno">
183</span><span class="comment"> the dialog to be this height.</span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno">
184</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00185"></span><span class="lineno">
185</span><span class="comment"> If the content, header or footer
require more space, then the height</span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno">
186</span><span class="comment"> of the dialog will expand to the
necessary amount of space.</span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno">
187</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span> property real
<a href="classDialog.html#ad905f82314d09f73805313b3d2cf805e"
class="code hl_property">preferredHeight</a>: -1

</div>

<div class="line">

<span id="l00189"></span><span class="lineno">
<a href="classDialog.html#a61ef03f65bfaa3b4c60555e238fc6eba"
class="line">189</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno">
190</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00191"></span><span class="lineno">
191</span><span class="comment"> \brief This property holds the
preferred width of the dialog.</span>

</div>

<div class="line">

<span id="l00192"></span><span class="lineno">
192</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno">
<a href="classDialog.html#a7d51a6b516429aafead7728db43ddbbb"
class="line">193</a></span><span class="comment"> The content will
receive a hint for how wide it should be to have</span>

</div>

<div class="line">

<span id="l00194"></span><span class="lineno">
194</span><span class="comment"> the dialog be this wide.</span>

</div>

<div class="line">

<span id="l00195"></span><span class="lineno">
195</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00196"></span><span class="lineno">
196</span><span class="comment"> If the content, header or footer
require more space, then the width</span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno">
<a href="classDialog.html#ac931bca3a687c37bb05449920fb23b32"
class="line">197</a></span><span class="comment"> of the dialog will
expand to the necessary amount of space.</span>

</div>

<div class="line">

<span id="l00198"></span><span class="lineno">
198</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span> property real
<a href="classDialog.html#a61ef03f65bfaa3b4c60555e238fc6eba"
class="code hl_property">preferredWidth</a>: -1

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>

</div>

<div class="line">

<span id="l00201"></span><span class="lineno">
<a href="classDialog.html#ae1659d9939598f8f9f368c15f5d5c317"
class="line">201</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00202"></span><span class="lineno">
202</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00203"></span><span class="lineno">
203</span><span class="comment"> \brief This property holds the
component to the left of the footer buttons.</span>

</div>

<div class="line">

<span id="l00204"></span><span class="lineno">
204</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00205"></span><span class="lineno">
<a href="classDialog.html#a0cf858ddd7017637a16eb1f5066f9a82"
class="line">205</a></span> property Component
<a href="classDialog.html#a7d51a6b516429aafead7728db43ddbbb"
class="code hl_property">footerLeadingComponent</a>

</div>

<div class="line">

<span id="l00206"></span><span class="lineno">
206</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00207"></span><span class="lineno">
207</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00208"></span><span class="lineno">
208</span><span class="comment"> \brief his property holds the component
to the right of the footer buttons.</span>

</div>

<div class="line">

<span id="l00209"></span><span class="lineno">
209</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span> property
Component <a href="classDialog.html#ac931bca3a687c37bb05449920fb23b32"
class="code hl_property">footerTrailingComponent</a>

</div>

<div class="line">

<span id="l00211"></span><span class="lineno">
211</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00212"></span><span class="lineno">
212</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00213"></span><span class="lineno">
213</span><span class="comment"> \brief This property sets whether to
show the close button in the header.</span>

</div>

<div class="line">

<span id="l00214"></span><span class="lineno">
214</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span> property bool
<a href="classDialog.html#ae1659d9939598f8f9f368c15f5d5c317"
class="code hl_property">showCloseButton</a>: true

</div>

<div class="line">

<span id="l00216"></span><span class="lineno">
216</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00217"></span><span class="lineno">
217</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00218"></span><span class="lineno">
218</span><span class="comment"> \brief This property sets whether the
footer button style should be flat.</span>

</div>

<div class="line">

<span id="l00219"></span><span class="lineno">
219</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span> property bool
<a href="classDialog.html#a0cf858ddd7017637a16eb1f5066f9a82"
class="code hl_property">flatFooterButtons</a>: false

</div>

<div class="line">

<span id="l00221"></span><span class="lineno">
221</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00222"></span><span class="lineno">
222</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00223"></span><span class="lineno">
223</span><span class="comment"> \brief This property holds the custom
actions displayed in the footer.</span>

</div>

<div class="line">

<span id="l00224"></span><span class="lineno">
224</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00225"></span><span class="lineno">
225</span><span class="comment"> Example usage:</span>

</div>

<div class="line">

<span id="l00226"></span><span class="lineno">
226</span><span class="comment"> \code</span>

</div>

<div class="line">

<span id="l00227"></span><span class="lineno">
227</span><span class="comment"> import QtQuick</span>

</div>

<div class="line">

<span id="l00228"></span><span class="lineno">
228</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00229"></span><span class="lineno">
229</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00230"></span><span class="lineno">
230</span><span class="comment"> Kirigami.PromptDialog {</span>

</div>

<div class="line">

<span id="l00231"></span><span class="lineno">
231</span><span class="comment"> id: dialog</span>

</div>

<div class="line">

<span id="l00232"></span><span class="lineno">
232</span><span class="comment"> title: i18n("Confirm Playback")</span>

</div>

<div class="line">

<span id="l00233"></span><span class="lineno">
233</span><span class="comment"> subtitle: i18n("Are you sure you want
to play this song? It's really loud!")</span>

</div>

<div class="line">

<span id="l00234"></span><span class="lineno">
234</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00235"></span><span class="lineno">
<a href="classDialog.html#ad07be7313b109bece3832937b2e58947"
class="line">235</a></span><span class="comment"> standardButtons:
Kirigami.Dialog.Cancel</span>

</div>

<div class="line">

<span id="l00236"></span><span class="lineno">
236</span><span class="comment"> customFooterActions: \[</span>

</div>

<div class="line">

<span id="l00237"></span><span class="lineno">
237</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00238"></span><span class="lineno">
238</span><span class="comment"> text: i18n("Play")</span>

</div>

<div class="line">

<span id="l00239"></span><span class="lineno">
239</span><span class="comment"> icon.name:
"media-playback-start"</span>

</div>

<div class="line">

<span id="l00240"></span><span class="lineno">
240</span><span class="comment"> onTriggered: {</span>

</div>

<div class="line">

<span id="l00241"></span><span class="lineno">
241</span><span class="comment"> //...</span>

</div>

<div class="line">

<span id="l00242"></span><span class="lineno">
242</span><span class="comment"> dialog.close();</span>

</div>

<div class="line">

<span id="l00243"></span><span class="lineno">
243</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00244"></span><span class="lineno">
244</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00245"></span><span class="lineno">
245</span><span class="comment"> \]</span>

</div>

<div class="line">

<span id="l00246"></span><span class="lineno">
246</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00247"></span><span class="lineno">
247</span><span class="comment"> \endcode</span>

</div>

<div class="line">

<span id="l00248"></span><span class="lineno">
248</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00249"></span><span class="lineno">
249</span><span class="comment"> \sa Action</span>

</div>

<div class="line">

<span id="l00250"></span><span class="lineno">
250</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span> property
list\<T.Action\>
<a href="classDialog.html#ad07be7313b109bece3832937b2e58947"
class="code hl_property">customFooterActions</a>

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span>

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span>
<span class="comment">// DialogButtonBox should NOT contain invisible
buttons, because in Qt 6</span>

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span>
<span class="comment">// ListView preserves space even for invisible
items.</span>

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span> readonly
property list\<T.Action\> \_\_visibleCustomFooterActions:
<a href="classDialog.html#ad07be7313b109bece3832937b2e58947"
class="code hl_property">customFooterActions</a>

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span> .filter(action
=\> !(action instanceof KirigamiControls.Action) \|\| action?.visible)

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span>

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span> function
standardButton(button): T.AbstractButton {

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span>
<span class="comment">// in case a footer is redefined</span>

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span> if (footer
instanceof T.DialogButtonBox) {

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span>
<span class="keywordflow">return</span> (footer as
T.DialogButtonBox).standardButton(button);

</div>

<div class="line">

<span id="l00262"></span><span class="lineno"> 262</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (footer === footerToolBar) {

</div>

<div class="line">

<span id="l00263"></span><span class="lineno"> 263</span>
<span class="keywordflow">return</span>
dialogButtonBox.standardButton(button);

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span>
<span class="keywordflow">return</span> null;

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span> }

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span> }

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span>

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span> function
customFooterButton(action: T.Action): T.AbstractButton {

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span> if (!action) {

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span>
<span class="comment">// Even if there's a null object in the list of
actions, we should</span>

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span>
<span class="comment">// not return a button for it.</span>

</div>

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span>
<span class="keywordflow">return</span> null;

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span> }

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span>
<span class="keyword">const</span> index =
\_\_visibleCustomFooterActions.indexOf(action);

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span>
<span class="keywordflow">if</span> (index \< 0) {

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span>
<span class="keywordflow">return</span> null;

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span> }

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span>
<span class="keywordflow">return</span>
customFooterButtons.itemAt(index) as T.AbstractButton;

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span> }

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span>

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span> z:
Kirigami.OverlayZStacking.z

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span>

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span>
<span class="comment">// calculate dimensions and in case footer is
wider than content, use that</span>

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span> implicitWidth:
Math.max(implicitContentWidth, implicitFooterWidth,
implicitHeaderWidth) + leftPadding + rightPadding
<span class="comment">// maximum width enforced from our content (one
source of truth) to avoid binding loops</span>

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span>
implicitHeight: implicitContentHeight + topPadding + bottomPadding

</div>

<div class="line">

<span id="l00287"></span><span class="lineno"> 287</span> +
(implicitHeaderHeight \> 0 ? implicitHeaderHeight + spacing : 0)

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span> +
(implicitFooterHeight \> 0 ? implicitFooterHeight + spacing : 0);

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> 289</span>

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span>
<span class="comment">// misc. dialog settings</span>

</div>

<div class="line">

<span id="l00291"></span><span class="lineno"> 291</span> closePolicy:
QQC2.Popup.CloseOnEscape \| QQC2.Popup.CloseOnReleaseOutside

</div>

<div class="line">

<span id="l00292"></span><span class="lineno"> 292</span> modal:
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00293"></span><span class="lineno"> 293</span> clip:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00294"></span><span class="lineno"> 294</span> padding: 0

</div>

<div class="line">

<span id="l00295"></span><span class="lineno"> 295</span>
horizontalPadding: \_\_borderWidth + padding

</div>

<div class="line">

<span id="l00296"></span><span class="lineno"> 296</span>

</div>

<div class="line">

<span id="l00297"></span><span class="lineno"> 297</span>
<span class="comment">// determine parent so that popup knows which
window to popup in</span>

</div>

<div class="line">

<span id="l00298"></span><span class="lineno"> 298</span>
<span class="comment">// we want to open the dialog in the center of the
window, if possible</span>

</div>

<div class="line">

<span id="l00299"></span><span class="lineno"> 299</span> parent: typeof
applicationWindow === <span class="stringliteral">"function"</span> ?
applicationWindow().overlay : undefined

</div>

<div class="line">

<span id="l00300"></span><span class="lineno"> 300</span>

</div>

<div class="line">

<span id="l00301"></span><span class="lineno"> 301</span>
<span class="comment">// center dialog</span>

</div>

<div class="line">

<span id="l00302"></span><span class="lineno"> 302</span> x: parent ?
Math.round(((parent && parent.width) - width) / 2) : 0

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> 303</span> y: parent ?
Math.round(((parent && parent.height) - implicitHeight) / 2) +
Platform.Units.gridUnit \* 2 \* (1 - opacity) : 0
<span class="comment">// move animation</span>

</div>

<div class="line">

<span id="l00304"></span><span class="lineno"> 304</span>

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span>
<span class="comment">// dialog enter and exit transitions</span>

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span> enter:
Transition {

</div>

<div class="line">

<span id="l00307"></span><span class="lineno"> 307</span>
NumberAnimation { property:
<span class="stringliteral">"opacity"</span>; from: 0; to: 1;
easing.type: Easing.InOutQuad; duration: Platform.Units.longDuration }

</div>

<div class="line">

<span id="l00308"></span><span class="lineno"> 308</span> }

</div>

<div class="line">

<span id="l00309"></span><span class="lineno"> 309</span> exit:
Transition {

</div>

<div class="line">

<span id="l00310"></span><span class="lineno"> 310</span>
NumberAnimation { property:
<span class="stringliteral">"opacity"</span>; from: 1; to: 0;
easing.type: Easing.InOutQuad; duration: Platform.Units.longDuration }

</div>

<div class="line">

<span id="l00311"></span><span class="lineno"> 311</span> }

</div>

<div class="line">

<span id="l00312"></span><span class="lineno"> 312</span>

</div>

<div class="line">

<span id="l00313"></span><span class="lineno"> 313</span>
<span class="comment">// black background, fades in and out</span>

</div>

<div class="line">

<span id="l00314"></span><span class="lineno"> 314</span>
QQC2.Overlay.modal: Rectangle {

</div>

<div class="line">

<span id="l00315"></span><span class="lineno"> 315</span> color:
Qt.rgba(0, 0, 0, 0.3)

</div>

<div class="line">

<span id="l00316"></span><span class="lineno"> 316</span>

</div>

<div class="line">

<span id="l00317"></span><span class="lineno"> 317</span>
<span class="comment">// the opacity of the item is changed internally
by QQuickPopup on open/close</span>

</div>

<div class="line">

<span id="l00318"></span><span class="lineno"> 318</span> Behavior on
opacity {

</div>

<div class="line">

<span id="l00319"></span><span class="lineno"> 319</span>
OpacityAnimator {

</div>

<div class="line">

<span id="l00320"></span><span class="lineno"> 320</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00321"></span><span class="lineno"> 321</span> easing.type:
Easing.InOutQuad

</div>

<div class="line">

<span id="l00322"></span><span class="lineno"> 322</span> }

</div>

<div class="line">

<span id="l00323"></span><span class="lineno"> 323</span> }

</div>

<div class="line">

<span id="l00324"></span><span class="lineno"> 324</span> }

</div>

<div class="line">

<span id="l00325"></span><span class="lineno"> 325</span>

</div>

<div class="line">

<span id="l00326"></span><span class="lineno"> 326</span>
<span class="comment">// dialog view background</span>

</div>

<div class="line">

<span id="l00327"></span><span class="lineno"> 327</span> background:
Primitives.ShadowedRectangle {

</div>

<div class="line">

<span id="l00328"></span><span class="lineno"> 328</span> id: rect

</div>

<div class="line">

<span id="l00329"></span><span class="lineno"> 329</span>
Platform.Theme.colorSet: Platform.Theme.View

</div>

<div class="line">

<span id="l00330"></span><span class="lineno"> 330</span>
Platform.Theme.inherit: <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00331"></span><span class="lineno"> 331</span> color:
Platform.Theme.backgroundColor

</div>

<div class="line">

<span id="l00332"></span><span class="lineno"> 332</span> radius:
!root.hasOwnProperty(<span class="stringliteral">"popupType"</span>)
\|\| root.popupType === T.Popup.Item ? Platform.Units.cornerRadius : 0

</div>

<div class="line">

<span id="l00333"></span><span class="lineno"> 333</span> shadow {

</div>

<div class="line">

<span id="l00334"></span><span class="lineno"> 334</span> size: radius
\* 2

</div>

<div class="line">

<span id="l00335"></span><span class="lineno"> 335</span> color:
Qt.rgba(0, 0, 0, 0.3)

</div>

<div class="line">

<span id="l00336"></span><span class="lineno"> 336</span> yOffset: 1

</div>

<div class="line">

<span id="l00337"></span><span class="lineno"> 337</span> }

</div>

<div class="line">

<span id="l00338"></span><span class="lineno"> 338</span>

</div>

<div class="line">

<span id="l00339"></span><span class="lineno"> 339</span> border {

</div>

<div class="line">

<span id="l00340"></span><span class="lineno"> 340</span> width:
root.\_\_borderWidth

</div>

<div class="line">

<span id="l00341"></span><span class="lineno"> 341</span> color:
Platform.ColorUtils.linearInterpolation(Platform.Theme.backgroundColor,
Platform.Theme.textColor, Platform.Theme.frameContrast);

</div>

<div class="line">

<span id="l00342"></span><span class="lineno"> 342</span> }

</div>

<div class="line">

<span id="l00343"></span><span class="lineno"> 343</span> }

</div>

<div class="line">

<span id="l00344"></span><span class="lineno"> 344</span>

</div>

<div class="line">

<span id="l00345"></span><span class="lineno"> 345</span>
<span class="comment">// dialog content</span>

</div>

<div class="line">

<span id="l00346"></span><span class="lineno"> 346</span> contentItem:
QQC2.ScrollView {

</div>

<div class="line">

<span id="l00347"></span><span class="lineno"> 347</span> id:
contentControl

</div>

<div class="line">

<span id="l00348"></span><span class="lineno"> 348</span>

</div>

<div class="line">

<span id="l00349"></span><span class="lineno"> 349</span>
<span class="comment">// ensure view colour scheme, and background
color</span>

</div>

<div class="line">

<span id="l00350"></span><span class="lineno"> 350</span>
Platform.Theme.inherit: <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00351"></span><span class="lineno"> 351</span>
Platform.Theme.colorSet: Platform.Theme.View

</div>

<div class="line">

<span id="l00352"></span><span class="lineno"> 352</span>

</div>

<div class="line">

<span id="l00353"></span><span class="lineno"> 353</span>
QQC2.ScrollBar.horizontal.policy: QQC2.ScrollBar.AlwaysOff

</div>

<div class="line">

<span id="l00354"></span><span class="lineno"> 354</span>

</div>

<div class="line">

<span id="l00355"></span><span class="lineno"> 355</span>
<span class="comment">// height of everything else in the dialog other
than the content</span>

</div>

<div class="line">

<span id="l00356"></span><span class="lineno"> 356</span>
<span class="keyword">property</span> real otherHeights:
(root.header?.height ?? 0) + (root.footer?.height ?? 0) +
root.topPadding + root.bottomPadding;

</div>

<div class="line">

<span id="l00357"></span><span class="lineno"> 357</span>

</div>

<div class="line">

<span id="l00358"></span><span class="lineno"> 358</span>
<span class="keyword">property</span> real calculatedMaximumWidth:
Math.min(root.absoluteMaximumWidth, root.maximumWidth) -
root.leftPadding - root.rightPadding

</div>

<div class="line">

<span id="l00359"></span><span class="lineno"> 359</span>
<span class="keyword">property</span> real calculatedMaximumHeight:
Math.min(root.absoluteMaximumHeight, root.maximumHeight) -
root.topPadding - root.bottomPadding

</div>

<div class="line">

<span id="l00360"></span><span class="lineno"> 360</span>
<span class="keyword">property</span> real calculatedImplicitWidth:
implicitContentWidth + leftPadding + rightPadding

</div>

<div class="line">

<span id="l00361"></span><span class="lineno"> 361</span>
<span class="keyword">property</span> real calculatedImplicitHeight:
implicitContentHeight + topPadding + bottomPadding

</div>

<div class="line">

<span id="l00362"></span><span class="lineno"> 362</span>

</div>

<div class="line">

<span id="l00363"></span><span class="lineno"> 363</span>
onContentItemChanged: {

</div>

<div class="line">

<span id="l00364"></span><span class="lineno"> 364</span>
<span class="keyword">const</span> contentFlickable = contentItem as
Flickable;

</div>

<div class="line">

<span id="l00365"></span><span class="lineno"> 365</span>
<span class="keywordflow">if</span> (contentFlickable) {

</div>

<div class="line">

<span id="l00366"></span><span class="lineno"> 366</span>
<span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00367"></span><span class="lineno">
367</span><span class="comment"> Why this is necessary? A Flickable
mainItem syncs its size with the contents only on startup,</span>

</div>

<div class="line">

<span id="l00368"></span><span class="lineno">
368</span><span class="comment"> and if the contents can change their
size dynamically afterwards (wrapping text does that),</span>

</div>

<div class="line">

<span id="l00369"></span><span class="lineno">
369</span><span class="comment"> the contentsize will be wrong see BUG
477257.</span>

</div>

<div class="line">

<span id="l00370"></span><span class="lineno">
370</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00371"></span><span class="lineno">
371</span><span class="comment"> We also don't do this declaratively but
only we are sure a contentItem is declared/created as just</span>

</div>

<div class="line">

<span id="l00372"></span><span class="lineno">
372</span><span class="comment"> accessing the property would create an
internal Flickable, making it impossible to assign custom</span>

</div>

<div class="line">

<span id="l00373"></span><span class="lineno">
373</span><span class="comment"> flickables/listviews to the
Dialog.</span>

</div>

<div class="line">

<span id="l00374"></span><span class="lineno">
374</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00375"></span><span class="lineno"> 375</span>
contentFlickable.contentHeight = Qt.binding(() =\>
calculatedImplicitHeight);

</div>

<div class="line">

<span id="l00376"></span><span class="lineno"> 376</span>

</div>

<div class="line">

<span id="l00377"></span><span class="lineno"> 377</span>
contentFlickable.clip = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00378"></span><span class="lineno"> 378</span> }

</div>

<div class="line">

<span id="l00379"></span><span class="lineno"> 379</span> }

</div>

<div class="line">

<span id="l00380"></span><span class="lineno"> 380</span>

</div>

<div class="line">

<span id="l00381"></span><span class="lineno"> 381</span>
<span class="comment">// how do we deal with the scrollbar width?</span>

</div>

<div class="line">

<span id="l00382"></span><span class="lineno"> 382</span>
<span class="comment">// - case 1: the dialog itself has the
preferredWidth set</span>

</div>

<div class="line">

<span id="l00383"></span><span class="lineno"> 383</span>
<span class="comment">// -\> we hint a width to the content so it
shrinks to give space to the scrollbar</span>

</div>

<div class="line">

<span id="l00384"></span><span class="lineno"> 384</span>
<span class="comment">// - case 2: preferredWidth not set, so we are
using the content's implicit width</span>

</div>

<div class="line">

<span id="l00385"></span><span class="lineno"> 385</span>
<span class="comment">// -\> we expand the dialog's width to accommodate
the scrollbar width (to respect the content's desired width)</span>

</div>

<div class="line">

<span id="l00386"></span><span class="lineno"> 386</span>

</div>

<div class="line">

<span id="l00387"></span><span class="lineno"> 387</span>
<span class="comment">// don't enforce preferred width and height if not
set (-1), and expand to a larger implicit size</span>

</div>

<div class="line">

<span id="l00388"></span><span class="lineno"> 388</span>
<span class="keyword">property</span> real preferredWidth:
Math.max(root.preferredWidth, calculatedImplicitWidth)

</div>

<div class="line">

<span id="l00389"></span><span class="lineno"> 389</span>
<span class="keyword">property</span> real preferredHeight:
Math.max(root.preferredHeight - otherHeights, calculatedImplicitHeight)

</div>

<div class="line">

<span id="l00390"></span><span class="lineno"> 390</span>

</div>

<div class="line">

<span id="l00391"></span><span class="lineno"> 391</span>
<span class="keyword">property</span> real maximumWidth:
calculatedMaximumWidth

</div>

<div class="line">

<span id="l00392"></span><span class="lineno"> 392</span>
<span class="keyword">property</span> real maximumHeight:
calculatedMaximumHeight - otherHeights <span class="comment">// we
enforce maximum height solely from the content</span>

</div>

<div class="line">

<span id="l00393"></span><span class="lineno"> 393</span>

</div>

<div class="line">

<span id="l00394"></span><span class="lineno"> 394</span> implicitWidth:
Math.min(preferredWidth, maximumWidth)

</div>

<div class="line">

<span id="l00395"></span><span class="lineno"> 395</span>
implicitHeight: Math.min(preferredHeight, maximumHeight)

</div>

<div class="line">

<span id="l00396"></span><span class="lineno"> 396</span>

</div>

<div class="line">

<span id="l00397"></span><span class="lineno"> 397</span>
<span class="comment">// give an implied width and height to the
contentItem so that features like word wrapping/eliding work</span>

</div>

<div class="line">

<span id="l00398"></span><span class="lineno"> 398</span>
<span class="comment">// cannot placed directly in contentControl as a
child, so we must use a property</span>

</div>

<div class="line">

<span id="l00399"></span><span class="lineno"> 399</span>
<span class="keyword">property</span> var widthHint: Binding {

</div>

<div class="line">

<span id="l00400"></span><span class="lineno"> 400</span> target:
contentControl.contentChildren\[0\] \|\| null

</div>

<div class="line">

<span id="l00401"></span><span class="lineno"> 401</span> property:
<span class="stringliteral">"width"</span>

</div>

<div class="line">

<span id="l00402"></span><span class="lineno"> 402</span> value:
contentControl.width - contentControl.leftPadding -
contentControl.rightPadding

</div>

<div class="line">

<span id="l00403"></span><span class="lineno"> 403</span> restoreMode:
Binding.RestoreBinding

</div>

<div class="line">

<span id="l00404"></span><span class="lineno"> 404</span> }

</div>

<div class="line">

<span id="l00405"></span><span class="lineno"> 405</span> }

</div>

<div class="line">

<span id="l00406"></span><span class="lineno"> 406</span>

</div>

<div class="line">

<span id="l00407"></span><span class="lineno"> 407</span> header:
KDialogs.DialogHeader {

</div>

<div class="line">

<span id="l00408"></span><span class="lineno"> 408</span> visible:
!root.hasOwnProperty(<span class="stringliteral">"popupType"</span>)
\|\| root.popupType === T.Popup.Item

</div>

<div class="line">

<span id="l00409"></span><span class="lineno"> 409</span> dialog: root

</div>

<div class="line">

<span id="l00410"></span><span class="lineno"> 410</span> contentItem:
KDialogs.DialogHeaderTopContent {

</div>

<div class="line">

<span id="l00411"></span><span class="lineno"> 411</span> dialog: root

</div>

<div class="line">

<span id="l00412"></span><span class="lineno"> 412</span> }

</div>

<div class="line">

<span id="l00413"></span><span class="lineno"> 413</span> }

</div>

<div class="line">

<span id="l00414"></span><span class="lineno"> 414</span>

</div>

<div class="line">

<span id="l00415"></span><span class="lineno"> 415</span>
<span class="comment">// use top level control rather than toolbar,
since toolbar causes button rendering glitches</span>

</div>

<div class="line">

<span id="l00416"></span><span class="lineno"> 416</span> footer:
T.Control {

</div>

<div class="line">

<span id="l00417"></span><span class="lineno"> 417</span> id:
footerToolBar

</div>

<div class="line">

<span id="l00418"></span><span class="lineno"> 418</span>

</div>

<div class="line">

<span id="l00419"></span><span class="lineno"> 419</span>
<span class="comment">// if there is nothing in the footer, still
maintain a height so that we can create a rounded bottom buffer for the
dialog</span>

</div>

<div class="line">

<span id="l00420"></span><span class="lineno"> 420</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span> bufferMode:
!root.footerLeadingComponent && !dialogButtonBox.visible

</div>

<div class="line">

<span id="l00421"></span><span class="lineno"> 421</span>
implicitHeight: bufferMode ? Math.round(Platform.Units.smallSpacing / 2)
: implicitContentHeight + topPadding + bottomPadding

</div>

<div class="line">

<span id="l00422"></span><span class="lineno"> 422</span> implicitWidth:
footerLayout.implicitWidth + leftPadding + rightPadding

</div>

<div class="line">

<span id="l00423"></span><span class="lineno"> 423</span>

</div>

<div class="line">

<span id="l00424"></span><span class="lineno"> 424</span> padding:
!bufferMode ? Platform.Units.largeSpacing : 0

</div>

<div class="line">

<span id="l00425"></span><span class="lineno"> 425</span>

</div>

<div class="line">

<span id="l00426"></span><span class="lineno"> 426</span> contentItem:
RowLayout {

</div>

<div class="line">

<span id="l00427"></span><span class="lineno"> 427</span> id:
footerLayout

</div>

<div class="line">

<span id="l00428"></span><span class="lineno"> 428</span> spacing:
footerToolBar.spacing

</div>

<div class="line">

<span id="l00429"></span><span class="lineno"> 429</span>
<span class="comment">// Don't let user interact with footer during
transitions</span>

</div>

<div class="line">

<span id="l00430"></span><span class="lineno"> 430</span> enabled:
root.opened

</div>

<div class="line">

<span id="l00431"></span><span class="lineno"> 431</span>

</div>

<div class="line">

<span id="l00432"></span><span class="lineno"> 432</span> Loader {

</div>

<div class="line">

<span id="l00433"></span><span class="lineno"> 433</span> id:
leadingLoader

</div>

<div class="line">

<span id="l00434"></span><span class="lineno"> 434</span>
sourceComponent: root.footerLeadingComponent

</div>

<div class="line">

<span id="l00435"></span><span class="lineno"> 435</span> }

</div>

<div class="line">

<span id="l00436"></span><span class="lineno"> 436</span>

</div>

<div class="line">

<span id="l00437"></span><span class="lineno"> 437</span>
<span class="comment">// footer buttons</span>

</div>

<div class="line">

<span id="l00438"></span><span class="lineno"> 438</span>
QQC2.DialogButtonBox {

</div>

<div class="line">

<span id="l00439"></span><span class="lineno"> 439</span>
<span class="comment">// we don't explicitly set padding, to let the
style choose the padding</span>

</div>

<div class="line">

<span id="l00440"></span><span class="lineno"> 440</span> id:
dialogButtonBox

</div>

<div class="line">

<span id="l00441"></span><span class="lineno"> 441</span>
standardButtons: root.standardButtons

</div>

<div class="line">

<span id="l00442"></span><span class="lineno"> 442</span> visible: count
\> 0

</div>

<div class="line">

<span id="l00443"></span><span class="lineno"> 443</span> padding: 0

</div>

<div class="line">

<span id="l00444"></span><span class="lineno"> 444</span>

</div>

<div class="line">

<span id="l00445"></span><span class="lineno"> 445</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00446"></span><span class="lineno"> 446</span>
Layout.alignment: dialogButtonBox.alignment

</div>

<div class="line">

<span id="l00447"></span><span class="lineno"> 447</span>

</div>

<div class="line">

<span id="l00448"></span><span class="lineno"> 448</span> position:
QQC2.DialogButtonBox.Footer

</div>

<div class="line">

<span id="l00449"></span><span class="lineno"> 449</span>

</div>

<div class="line">

<span id="l00450"></span><span class="lineno"> 450</span>
<span class="comment">// ensure themes don't add a background, since it
can lead to visual inconsistencies</span>

</div>

<div class="line">

<span id="l00451"></span><span class="lineno"> 451</span>
<span class="comment">// with the rest of the dialog</span>

</div>

<div class="line">

<span id="l00452"></span><span class="lineno"> 452</span> background:
null

</div>

<div class="line">

<span id="l00453"></span><span class="lineno"> 453</span>

</div>

<div class="line">

<span id="l00454"></span><span class="lineno"> 454</span>
<span class="comment">// we need to hook all of the buttonbox events to
the dialog events</span>

</div>

<div class="line">

<span id="l00455"></span><span class="lineno"> 455</span> onAccepted:
root.accept()

</div>

<div class="line">

<span id="l00456"></span><span class="lineno"> 456</span> onRejected:
root.reject()

</div>

<div class="line">

<span id="l00457"></span><span class="lineno"> 457</span> onApplied:
root.applied()

</div>

<div class="line">

<span id="l00458"></span><span class="lineno"> 458</span> onDiscarded:
root.discarded()

</div>

<div class="line">

<span id="l00459"></span><span class="lineno"> 459</span>
onHelpRequested: root.helpRequested()

</div>

<div class="line">

<span id="l00460"></span><span class="lineno"> 460</span> onReset:
root.reset()

</div>

<div class="line">

<span id="l00461"></span><span class="lineno"> 461</span>

</div>

<div class="line">

<span id="l00462"></span><span class="lineno"> 462</span>
<span class="comment">// add custom footer buttons</span>

</div>

<div class="line">

<span id="l00463"></span><span class="lineno"> 463</span> Repeater {

</div>

<div class="line">

<span id="l00464"></span><span class="lineno"> 464</span> id:
customFooterButtons

</div>

<div class="line">

<span id="l00465"></span><span class="lineno"> 465</span> model:
root.\_\_visibleCustomFooterActions

</div>

<div class="line">

<span id="l00466"></span><span class="lineno"> 466</span>
<span class="comment">// we have to use Button instead of ToolButton,
because ToolButton has no visual distinction when disabled</span>

</div>

<div class="line">

<span id="l00467"></span><span class="lineno"> 467</span> delegate:
QQC2.Button {

</div>

<div class="line">

<span id="l00468"></span><span class="lineno"> 468</span> required
<span class="keyword">property</span> T.Action modelData

</div>

<div class="line">

<span id="l00469"></span><span class="lineno"> 469</span>

</div>

<div class="line">

<span id="l00470"></span><span class="lineno"> 470</span> flat:
root.flatFooterButtons

</div>

<div class="line">

<span id="l00471"></span><span class="lineno"> 471</span> action:
modelData

</div>

<div class="line">

<span id="l00472"></span><span class="lineno"> 472</span> }

</div>

<div class="line">

<span id="l00473"></span><span class="lineno"> 473</span> }

</div>

<div class="line">

<span id="l00474"></span><span class="lineno"> 474</span> }

</div>

<div class="line">

<span id="l00475"></span><span class="lineno"> 475</span>

</div>

<div class="line">

<span id="l00476"></span><span class="lineno"> 476</span> Loader {

</div>

<div class="line">

<span id="l00477"></span><span class="lineno"> 477</span> id:
trailingLoader

</div>

<div class="line">

<span id="l00478"></span><span class="lineno"> 478</span>
sourceComponent: root.footerTrailingComponent

</div>

<div class="line">

<span id="l00479"></span><span class="lineno"> 479</span> }

</div>

<div class="line">

<span id="l00480"></span><span class="lineno"> 480</span> }

</div>

<div class="line">

<span id="l00481"></span><span class="lineno"> 481</span>

</div>

<div class="line">

<span id="l00482"></span><span class="lineno"> 482</span> background:
Item {

</div>

<div class="line">

<span id="l00483"></span><span class="lineno"> 483</span>
Primitives.Separator {

</div>

<div class="line">

<span id="l00484"></span><span class="lineno"> 484</span> id:
footerSeparator

</div>

<div class="line">

<span id="l00485"></span><span class="lineno"> 485</span> visible:
<span class="keywordflow">if</span> (footerToolBar.bufferMode) {

</div>

<div class="line">

<span id="l00486"></span><span class="lineno"> 486</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00487"></span><span class="lineno"> 487</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (root.contentItem instanceof T.Pane
\|\| root.contentItem instanceof Flickable) {

</div>

<div class="line">

<span id="l00488"></span><span class="lineno"> 488</span>
<span class="keyword">const</span> itemContentHeight = (root.contentItem
as T.Pane)?.contentHeight ?? (root.contentItem as
Flickable)?.contentHeight

</div>

<div class="line">

<span id="l00489"></span><span class="lineno"> 489</span>
<span class="keywordflow">return</span> root.contentItem.height \<
itemContentHeight;

</div>

<div class="line">

<span id="l00490"></span><span class="lineno"> 490</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00491"></span><span class="lineno"> 491</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00492"></span><span class="lineno"> 492</span> }

</div>

<div class="line">

<span id="l00493"></span><span class="lineno"> 493</span> width:
parent.width

</div>

<div class="line">

<span id="l00494"></span><span class="lineno"> 494</span> anchors.top:
parent.top

</div>

<div class="line">

<span id="l00495"></span><span class="lineno"> 495</span> }

</div>

<div class="line">

<span id="l00496"></span><span class="lineno"> 496</span> }

</div>

<div class="line">

<span id="l00497"></span><span class="lineno"> 497</span> }

</div>

<div class="line">

<span id="l00498"></span><span class="lineno"> 498</span>}

</div>

<div id="aclassDialog_html_a0cf858ddd7017637a16eb1f5066f9a82"
class="ttc">

<div class="ttname">

[Dialog::flatFooterButtons](classDialog.html#a0cf858ddd7017637a16eb1f5066f9a82)

</div>

<div class="ttdeci">

bool flatFooterButtons

</div>

<div class="ttdoc">

This property sets whether the footer button style should be flat.

</div>

<div class="ttdef">

**Definition** [Dialog.qml:205](#l00205)

</div>

</div>

<div id="aclassDialog_html_a4149b433725cab8ba284e6720594c4c0"
class="ttc">

<div class="ttname">

[Dialog::absoluteMaximumHeight](classDialog.html#a4149b433725cab8ba284e6720594c4c0)

</div>

<div class="ttdeci">

real absoluteMaximumHeight

</div>

<div class="ttdoc">

This property sets the absolute maximum height the dialog can have.

</div>

<div class="ttdef">

**Definition** [Dialog.qml:144](#l00144)

</div>

</div>

<div id="aclassDialog_html_a566c545188d1e39e4618eb4b1efad0c1"
class="ttc">

<div class="ttname">

[Dialog::maximumWidth](classDialog.html#a566c545188d1e39e4618eb4b1efad0c1)

</div>

<div class="ttdeci">

real maximumWidth

</div>

<div class="ttdoc">

This property holds the maximum width the dialog can have.

</div>

<div class="ttdef">

**Definition** [Dialog.qml:169](#l00169)

</div>

</div>

<div id="aclassDialog_html_a59ba4cdd901f34992e06148d9a18a6ee"
class="ttc">

<div class="ttname">

[Dialog::absoluteMaximumWidth](classDialog.html#a59ba4cdd901f34992e06148d9a18a6ee)

</div>

<div class="ttdeci">

real absoluteMaximumWidth

</div>

<div class="ttdoc">

This property holds the absolute maximum width the dialog can have.

</div>

<div class="ttdef">

**Definition** [Dialog.qml:152](#l00152)

</div>

</div>

<div id="aclassDialog_html_a61ef03f65bfaa3b4c60555e238fc6eba"
class="ttc">

<div class="ttname">

[Dialog::preferredWidth](classDialog.html#a61ef03f65bfaa3b4c60555e238fc6eba)

</div>

<div class="ttdeci">

real preferredWidth

</div>

<div class="ttdoc">

This property holds the preferred width of the dialog.

</div>

<div class="ttdef">

**Definition** [Dialog.qml:189](#l00189)

</div>

</div>

<div id="aclassDialog_html_a6b4be976d707ab2f49c5101fdb675b1e"
class="ttc">

<div class="ttname">

[Dialog::maximumHeight](classDialog.html#a6b4be976d707ab2f49c5101fdb675b1e)

</div>

<div class="ttdeci">

real maximumHeight

</div>

<div class="ttdoc">

This property holds the maximum height the dialog can have (including
the header and footer).

</div>

<div class="ttdef">

**Definition** [Dialog.qml:163](#l00163)

</div>

</div>

<div id="aclassDialog_html_a7d51a6b516429aafead7728db43ddbbb"
class="ttc">

<div class="ttname">

[Dialog::footerLeadingComponent](classDialog.html#a7d51a6b516429aafead7728db43ddbbb)

</div>

<div class="ttdeci">

Component footerLeadingComponent

</div>

<div class="ttdoc">

This property holds the component to the left of the footer buttons.

</div>

<div class="ttdef">

**Definition** [Dialog.qml:193](#l00193)

</div>

</div>

<div id="aclassDialog_html_ac931bca3a687c37bb05449920fb23b32"
class="ttc">

<div class="ttname">

[Dialog::footerTrailingComponent](classDialog.html#ac931bca3a687c37bb05449920fb23b32)

</div>

<div class="ttdeci">

Component footerTrailingComponent

</div>

<div class="ttdoc">

his property holds the component to the right of the footer buttons.

</div>

<div class="ttdef">

**Definition** [Dialog.qml:197](#l00197)

</div>

</div>

<div id="aclassDialog_html_ad07be7313b109bece3832937b2e58947"
class="ttc">

<div class="ttname">

[Dialog::customFooterActions](classDialog.html#ad07be7313b109bece3832937b2e58947)

</div>

<div class="ttdeci">

listTAction customFooterActions

</div>

<div class="ttdoc">

This property holds the custom actions displayed in the footer.

</div>

<div class="ttdef">

**Definition** [Dialog.qml:235](#l00235)

</div>

</div>

<div id="aclassDialog_html_ad905f82314d09f73805313b3d2cf805e"
class="ttc">

<div class="ttname">

[Dialog::preferredHeight](classDialog.html#ad905f82314d09f73805313b3d2cf805e)

</div>

<div class="ttdeci">

real preferredHeight

</div>

<div class="ttdoc">

This property holds the preferred height of the dialog.

</div>

<div class="ttdef">

**Definition** [Dialog.qml:179](#l00179)

</div>

</div>

<div id="aclassDialog_html_ae1659d9939598f8f9f368c15f5d5c317"
class="ttc">

<div class="ttname">

[Dialog::showCloseButton](classDialog.html#ae1659d9939598f8f9f368c15f5d5c317)

</div>

<div class="ttdeci">

bool showCloseButton

</div>

<div class="ttdoc">

This property sets whether to show the close button in the header.

</div>

<div class="ttdef">

**Definition** [Dialog.qml:201](#l00201)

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
