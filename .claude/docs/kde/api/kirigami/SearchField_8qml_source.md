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

SearchField.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2019
Carl-Lucien Schwan \<carl@carlschwan.eu\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment"> \* SPDX-FileCopyrightText: 2022 Felipe
Kinoshita \<kinofhek@gmail.com\></span>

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
org.kde.kirigami.controls as KC

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"> \qmltype SearchField</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> \inherits ActionTextField</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \brief Standard TextField following the
KDE HIG.</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> By default uses Ctrl+F as the focus
keyboard shortcut and "Search…" as a placeholder text.</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> Example usage for the search field
component:</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> \code</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> Kirigami.SearchField {</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> id: searchField</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> onAccepted: console.log("Search text is
" + searchField.text)</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> \endcode</span>

</div>

<div id="foldopen00031" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00031"></span><span class="lineno">
<a href="classSearchField.html" class="line">31</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span>KC.ActionTextField {

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> id:
root<span class="comment"></span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> \brief This property sets whether the
accepted signal is fired automatically</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> when the text is changed.</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> Setting this to false will require that
the user presses return or enter</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> (the same way a TextInput works).</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> default: \c true</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
<a href="classSearchField.html#ae4831729897017a6207724b08af3ba63"
class="line">44</a></span><span class="comment"> \since 5.81</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span> property bool
autoAccept: true

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> \brief This property sets whether to
delay automatic acceptance of the search input.</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> Set this to true if your search is
expensive (such as for online</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> operations or in exceptionally slow data
sets) and want to delay it</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> for 2.5 seconds.</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> \note If you must have immediate
feedback (filter-style), use the</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> text property directly instead of
accepted()</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> default: \c false</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
<a href="classSearchField.html#a5a6e019b1b1b212633761d28c4253fef"
class="line">59</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> \since 5.81</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span> property bool
delaySearch: false

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>
<span class="comment">// padding to accommodate search icon
nicely</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span> leftPadding: if
(Application.layoutDirection === Qt.RightToLeft) {

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> return
\_rightActionsRow.width + Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> } else {

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> return
searchIcon.width + Platform.Units.smallSpacing \* 3

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> }

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> rightPadding:
if (Application.layoutDirection === Qt.RightToLeft) {

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> return
searchIcon.width + Platform.Units.smallSpacing \* 3

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span> } else {

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> return
\_rightActionsRow.width + Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span> }

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>

</div>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span> Primitives.Icon
{

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> id: searchIcon

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> anchors.left:
root.left

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>
anchors.leftMargin: Platform.Units.smallSpacing \* 2

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>
anchors.verticalCenter: root.verticalCenter

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>
anchors.verticalCenterOffset: Math.round((root.topPadding -
root.bottomPadding) / 2)

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span> implicitHeight:
Platform.Units.iconSizes.sizeForLabels

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span> implicitWidth:
Platform.Units.iconSizes.sizeForLabels

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span> color:
root.placeholderTextColor

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> source:
"search"

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> }

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>
placeholderText: qsTr(<span class="stringliteral">"Search…"</span>)

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>
Accessible.name: qsTr(<span class="stringliteral">"Search"</span>)

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>
Accessible.searchEdit: true

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> focusSequences:
\[StandardKey.Find\]

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>
inputMethodHints: Qt.ImhNoPredictiveText

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> EnterKey.type:
Qt.EnterKeySearch

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span> rightActions:
\[

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>
KC.<a href="classAction.html" class="code hl_class">Action</a> {

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> icon.name:
root.LayoutMirroring.enabled ?
<span class="stringliteral">"edit-clear-locationbar-ltr"</span> :
<span class="stringliteral">"edit-clear-locationbar-rtl"</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span> visible:
root.text.length \> 0

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> text:
qsTr(<span class="stringliteral">"Clear search"</span>)

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span> onTriggered: {

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span> root.clear();

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
<span class="comment">// Since we are always sending the accepted signal
here (whether or not the user has requested</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
<span class="comment">// that the accepted signal be delayed), stop the
delay timer that gets started by the text changing</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>
<span class="comment">// above, so that we don't end up sending two of
those in rapid succession.</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
fireSearchDelay.stop();

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
root.accepted();

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span> }

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span> }

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span> \]

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span> Timer {

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span> id:
fireSearchDelay

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span> interval:
root.delaySearch ? Platform.Units.humanMoment :
Platform.Units.shortDuration

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> running:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span> repeat:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span> onTriggered: {

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>
<span class="keywordflow">if</span> (root.acceptableInput) {

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>
root.accepted();

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span> }

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span> }

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span> }

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span> onAccepted: {

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>
fireSearchDelay.running = <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span> }

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span> onTextChanged:
{

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
<span class="keywordflow">if</span> (root.autoAccept) {

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>
fireSearchDelay.restart();

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>
fireSearchDelay.stop();

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span> }

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span> }

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>}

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
