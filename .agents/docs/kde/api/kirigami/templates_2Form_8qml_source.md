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

templates/Form.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2026 Marco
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
QtQuick.Layouts

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
org.kde.kirigami.forms as Forms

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
13</span><span class="comment"> \qmltype Form</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"> \inqmlmodule
org.kde.kirigami.forms</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> \brief The base class for Form
conforming to the</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> Kirigami Human Interface
Guidelines.</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> This is the base element for forms, used
for instance in settings pages.</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> We usually have a Page that contains a
single Form,</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> which in turn contains one or more
FormGroup, each formGroup containing one or more FormEntry.</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> Example usage:</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \qml</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> import QtQuick.Controls as QQC</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> Kirigami.Form {</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> Kirigami.FormGroup {</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> title: "Global Settings"</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> Kirigami.FormEntry {</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> contentItem: QQC.CheckBox {</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> text: "Show Sidebar"</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> Kirigami.FormEntry {</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> contentItem: QQC.CheckBox {</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> text: "Auto Save"</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> Kirigami.FormGroup {</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> title: "Theme Options"</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> Kirigami.FormEntry {</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> title: "Colors"</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> contentItem: QQC.CheckBox {</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> text: "Dark Theme"</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> Kirigami.FormSeparator {}</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> Kirigami.FormEntry {</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> contentItem: QQC.CheckBox {</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> text: "High Contrast"</span>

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
56</span><span class="comment"> ...</span>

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
59</span><span class="comment"> \endqml</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> \sa FormGroup</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> \sa FormEntry</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> \since 6.24</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment">\*/</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>Item {

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span> id: root

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
<a href="classForm.html#a1ea59bd684a73169a5c661c676bbed68"
class="line">66</a></span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
<span class="comment">// Implementation detail, don't document</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> default
property alias entries: layout.data

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>
Accessible.role: Accessible.Form

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> implicitWidth:
layout.implicitWidth + Platform.Units.smallSpacing \* 2

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span> implicitHeight:
layout.implicitHeight + Platform.Units.smallSpacing \* 2

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>
<span class="comment">// Internal, don't document</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> property bool
\_\_collapsed: false

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> onWidthChanged:
layout.relayoutLabels()

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> ColumnLayout {

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> id: layout

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> property real
labelWidth: 0

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span> property real
twinImplicitWidth: 0

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>
onImplicitWidthChanged: relayoutLabels()

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span> function
relayoutLabels() {

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span> let w = 0;

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>
<span class="keywordflow">for</span> (let entry of children) {

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> w = Math.max(w,
entry?.\_\_maxTextLabelWidth ?? 0);

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span> }

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>
<span class="keywordflow">if</span>
(root.Forms.FormAlignmentGroup.group) {

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>
<span class="keywordflow">for</span> (let form of
root.Forms.FormAlignmentGroup.group.forms) {

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>
<span class="keywordflow">if</span> (!(form instanceof
<a href="classForm.html" class="code hl_class">Form</a>) \|\|
!form.visible) {

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>
<span class="keywordflow">continue</span>;

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> }

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>
<span class="keywordflow">for</span> (let entry of form.entries) {

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> w = Math.max(w,
entry?.\_\_maxTextLabelWidth ?? 0);

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span> }

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span> }

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> }

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> labelWidth =
w;

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>
<span class="keywordflow">for</span> (let entry of children) {

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>
<span class="keywordflow">if</span>
(<span class="stringliteral">"\_\_assignedWidthForLabels"</span> in
entry) {

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
entry.\_\_assignedWidthForLabels = Math.round(w);

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span> }

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span> }

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
<span class="keywordflow">if</span>
(root.Forms.FormAlignmentGroup.group) {

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
<span class="keywordflow">for</span> (let form of
root.Forms.FormAlignmentGroup.group.forms) {

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>
<span class="keywordflow">if</span> (!(form instanceof
<a href="classForm.html" class="code hl_class">Form</a>) \|\|
!form.visible) {

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>
<span class="keywordflow">continue</span>;

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span> }

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
twinImplicitWidth = Math.max(twinImplicitWidth,
form.children\[0\]?.implicitWidth);

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span> }

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span> }

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>
root.\_\_collapsed = Math.max(implicitWidth, twinImplicitWidth) \>
root.width;

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span> }

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span> anchors {

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span> top:
parent.top

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span> topMargin:
Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>
horizontalCenter: parent.horizontalCenter

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span> }

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span> width:
root.\_\_collapsed

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span> ?
Math.min(implicitWidth, parent.width, Platform.Units.gridUnit \* 30)

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span> :
Math.min(Math.max(implicitWidth, twinImplicitWidth), parent.width)

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span> spacing:
Platform.Units.largeSpacing + Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span> }

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>}

</div>

<div id="aclassForm_html" class="ttc">

<div class="ttname">

[Form](classForm.html)

</div>

<div class="ttdoc">

The base class for Form conforming to the Kirigami Human Interface
Guidelines.

</div>

<div class="ttdef">

**Definition** [cards/Form.qml:8](cards_2Form_8qml_source.html#l00008)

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
