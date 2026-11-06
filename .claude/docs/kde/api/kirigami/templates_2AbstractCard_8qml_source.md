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

templates/AbstractCard.qml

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
QtQuick.Templates as T

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
org.kde.kirigami.layouts as KirigamiLayouts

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
14</span><span class="comment"> \qmltype AbstractCard</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> \inherits ItemDelegate</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \brief The base item for all kinds of
cards.</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> A card is a visual object that groups
its contents into a logical unit,</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> connecting them all together visually.
Cards can be interactive and clickable,</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> or visual only, purely used for
grouping.</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> AbstractCard is an empty card, providing
just the styling and basic</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> properties. Use an AbstractCard when you
want the visual styling and grouping</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> of a card, but plan to fill it with your
own custom content layout. Content is</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> organized into three properties: \c
header, \c contentItem, and \c footer.</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> The \l Card component provides a
standard layout if your needs are less custom.</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> \since 2.4</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>T.ItemDelegate {

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> id: root

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment">//BEGIN
properties</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> \qmlproperty Item header</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> \brief This property holds an item that
serves as a header.</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> This item will be positioned on top if
headerOrientation is Qt.Vertical</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> or on the left if it is
Qt.Horizontal.</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
<a href="classAbstractCard.html#aa6ad7e97ac40cdd11ef04e38e0a937a2"
class="line">43</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> \default null</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span> property alias
header: headerFooterLayout.header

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
49</span><span class="comment"> \brief This property sets the card's
orientation.</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> \list</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> \li Qt.Vertical: the header will be
positioned on top</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> \li Qt.Horizontal: the header will be
positioned on the leading side</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
<a href="classAbstractCard.html#a8d1328bcab476675be79d899286e1765"
class="line">53</a></span><span class="comment"> \endlist</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> \default Qt.Vertical</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span> property int
headerOrientation: Qt.Vertical

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> \qmlproperty Item footer</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> \brief This property holds an item that
serves as a footer.</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
<a href="classAbstractCard.html#adb2ca584c4e4363f1aed250a44cfcf0b"
class="line">63</a></span><span class="comment"> This item will be
positioned at the bottom if headerOrientation is Qt.Vertical</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> or on the right if it is
Qt.Horizontal.</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> \default null</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> property alias
footer: headerFooterLayout.footer

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> \brief This property sets whether
clicking or tapping on the card shows</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> visual click feedback.</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
<a href="classAbstractCard.html#a43d80af4bc23baaa6512dce677b74971"
class="line">73</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> Use this if you want the card to perform
an action in its \c onClicked signal</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> handler.</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> \default false</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> property bool
showClickFeedback: false

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment">//END properties</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>
Layout.fillWidth: true

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span> implicitWidth:
Math.max(implicitBackgroundWidth + leftInset + rightInset,

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>
outerPaddingLayout.implicitWidth)

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> implicitHeight:
Math.max(implicitBackgroundHeight + topInset + bottomInset,

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
outerPaddingLayout.implicitHeight)

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> hoverEnabled:
!Platform.Settings.tabletMode && showClickFeedback

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>
Platform.Theme.inherit: false

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>
Platform.Theme.colorSet: Platform.Theme.View

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span> width:
ListView.view ? ListView.view.width - ListView.view.leftMargin -
ListView.view.rightMargin : undefined

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> padding:
Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>
<span class="comment">// Card component repurposes control's contentItem
property, so it has to</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>
<span class="comment">// reimplement content layout and its padding
manually.</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>
KirigamiLayouts.Padding {

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> id:
outerPaddingLayout

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span> anchors.fill:
parent

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span> topPadding:
root.topPadding

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span> leftPadding:
root.leftPadding

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span> rightPadding:
root.rightPadding

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span> bottomPadding:
root.bottomPadding

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span> contentItem:
KirigamiLayouts.HeaderFooterLayout {

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span> id:
headerFooterLayout

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span> contentItem:
KirigamiLayouts.Padding {

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span> id:
innerPaddingLayout

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> contentItem:
root.contentItem

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>
<span class="comment">// Hide it altogether, so that vertical padding
won't be</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>
<span class="comment">// included in control's total implicit
height.</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span> visible:
contentItem !== null

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span> topPadding:
headerFooterLayout.header ? Platform.Units.largeSpacing : 0

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span> bottomPadding:
headerFooterLayout.footer ? Platform.Units.largeSpacing : 0

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span> }

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span> }

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span> }

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
<span class="comment">// HACK: A Control like this ItemDelegate tries to
manage its</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>
<span class="comment">// contentItem's positioning, so we need to
override that. This is</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>
<span class="comment">// equivalent to declaring x/y/width/height
bindings in QQC2 style</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>
<span class="comment">// implementations.</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span> Connections {

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span> target:
root.contentItem

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span> function
onXChanged() {

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>
root.contentItem.x = 0;

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span> }

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span> function
onYChanged() {

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>
root.contentItem.y = Qt.binding(() =\> innerPaddingLayout.topPadding);

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span> }

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span> }

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>}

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
