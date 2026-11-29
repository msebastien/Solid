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

ToolBarPageHeader.qml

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
QtQuick.Controls as QQC

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>import
QtQuick.Window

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
org.kde.kirigami.controls as KC

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>import
org.kde.kirigami.layouts as KL

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>import
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>import
org.kde.kirigami.templates as KT

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>import ".." as
KP

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span>KC.AbstractApplicationHeader {

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span> id: root

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>
<span class="comment">// pageRow.globalToolBar.\*Height already include
the paddings</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span> minimumHeight:
pageRow ? pageRow.globalToolBar.minimumHeight :
Platform.Units.iconSizes.medium + Platform.Units.smallSpacing \* 2

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span> maximumHeight:
pageRow ? pageRow.globalToolBar.maximumHeight : minimumHeight

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>
preferredHeight: pageRow ? pageRow.globalToolBar.preferredHeight :
minimumHeight

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>
separatorVisible: pageRow ? pageRow.globalToolBar.separatorVisible :
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>
Platform.Theme.colorSet: pageRow ? pageRow.globalToolBar.colorSet :
Platform.Theme.Header

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> implicitWidth:
layout.implicitWidth + Platform.Units.smallSpacing \* 2

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> implicitHeight:
Math.max(titleLoader.implicitHeight, toolBar.implicitHeight) +
Platform.Units.smallSpacing \* 2

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>
onActiveFocusChanged: <span class="keywordflow">if</span> (activeFocus
&& toolBar.actions.length \> 0) {

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>
toolBar.contentItem.visibleChildren\[0\].forceActiveFocus(Qt.TabFocusReason)

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> }

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span> leftPadding:
Platform.Units.mediumSpacing

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> rightPadding:
Platform.Units.mediumSpacing

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span> MouseArea {

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> anchors.fill:
parent

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> onPressed:
mouse =\> {

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
root.page.forceActiveFocus()

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> mouse.accepted
= <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span> }

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span> }

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> RowLayout {

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span> id: layout

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> anchors.fill:
parent

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span> spacing:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>
Primitives.Separator {

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span> id: separator

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>
Layout.fillHeight: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
<span class="comment">// This must appear at the control edges,
disregarding the padding</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>
Layout.leftMargin: -root.leftPadding

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
Platform.Theme.colorSet: Platform.Theme.Header

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>
Platform.Theme.inherit: <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span> visible:
root.pageRow?.separatorVisible && !navButtons.visible &&
root.page?.KL.ColumnView.view?.leadingVisibleItem !== root.page

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span> }

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span> HandleButton {

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span> id:
leadingHandle

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> drawer:
QQC.ApplicationWindow.window?.globalDrawer ?? null

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> visible: {

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>
<span class="keywordflow">if</span> (!root.pageRow) {

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> }

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> let
firstVisible = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>
<span class="keyword">const</span> previousPage =
root.pageRow.get(root.page.KL.ColumnView.index - 1);

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>
<span class="keywordflow">if</span> (previousPage) {

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span> firstVisible =
previousPage.x - root.pageRow.columnView.contentX \< -previousPage.width
/ 2;

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span> firstVisible =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> }

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>
<span class="keywordflow">return</span> drawer !== null

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> &&
((drawer.handleVisible && drawer.enabled) \|\| ((drawer as
KC.GlobalDrawer)?.isMenu ?? <span class="keyword">false</span>))

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> &&
(root.pageRow.columnView.columnResizeMode === KL.ColumnView.SingleColumn

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span> \|\|
firstVisible);

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span> }

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span> }

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>
NavigationButtons {

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> id: navButtons

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span> page: root.page

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span> pageStack:
root.pageRow

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> }

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> Loader {

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> id: titleLoader

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>
<span class="comment">// Don't need space on the first item</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>
Layout.alignment: Qt.AlignLeft \| Qt.AlignVCenter

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>
Layout.fillWidth: (item as Item)?.Layout.fillWidth ??
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>
Layout.minimumWidth: (item as Item)?.Layout.minimumWidth ?? -1

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>
Layout.preferredWidth: (item as Item)?.Layout.preferredWidth ?? -1

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>
Layout.maximumWidth: (item as Item)?.Layout.maximumWidth ?? -1

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>
Layout.leftMargin: {

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>
<span class="keywordflow">if</span> (!(item instanceof
KP.DefaultPageTitleDelegate)) {

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span> return 0;

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span> }

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span> if
(!root.pageRow \|\| navButtons.visible \|\| leadingHandle.visible) {

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span> return 0;

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span> }
<span class="keywordflow">else</span> if (separator.visible) {

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span> return
root.pageRow.globalToolBar.titleLeftPadding - layout.spacing -
root.leftPadding;

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span> }

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
<span class="keywordflow">return</span>
root.pageRow.globalToolBar.titleLeftPadding - root.leftPadding;

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span> }

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>
<span class="comment">// Don't load async to prevent jumpy behaviour on
slower devices as it loads in.</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
<span class="comment">// If the title delegate really needs to load
async, it should be its responsibility to do it itself.</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span> asynchronous:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>
sourceComponent: root.page?.titleDelegate ?? null

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> }

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>
KC.ActionToolBar {

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span> id: toolBar

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>
Layout.alignment: Qt.AlignVCenter

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>
Layout.fillHeight: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span> alignment:
root.pageRow?.globalToolBar.toolbarActionAlignment ?? Qt.AlignRight

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span> heightMode:
root.pageRow?.globalToolBar.toolbarActionHeightMode ??
KL.ToolBarLayout.ConstrainIfLarger

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span> actions:
root.page?.globalToolBarStyle === KC.ApplicationHeaderStyle.ToolBar ?
root.page.actions : \[\]

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span> }

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span> HandleButton {

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span> drawer:
QQC.ApplicationWindow.window?.contextDrawer ?? null

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span> visible:
drawer !== null

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span> &&
drawer.handleVisible && drawer.enabled

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span> &&
(pageStack.columnView.columnResizeMode === KL.ColumnView.SingleColumn

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span> \|\|
root.page.KL.ColumnView.view?.trailingVisibleItem === root.page)

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span> }

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span> }

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>}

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
