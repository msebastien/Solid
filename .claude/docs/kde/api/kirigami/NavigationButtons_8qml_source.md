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

NavigationButtons.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2025 Marco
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

<span id="l00006"></span><span class="lineno"> 6</span>pragma
ComponentBehavior: Bound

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
QtQuick.Controls as QQC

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

<span id="l00015"></span><span class="lineno"> 15</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>Loader {

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span> id: root

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span> required
property Item page

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span> required
property KC.PageRow pageStack

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span> active: {

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span> if (!pageStack)
{

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span> return false;

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> }

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>
<span class="comment">// We are in a layer, show buttons</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>
<span class="comment">// page can be null when the nav buttons are in
the breadcrumbs header</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>
<span class="keywordflow">if</span> (page && page.QQC.StackView.view) {

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>
<span class="keywordflow">return</span>
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> }

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>
<span class="comment">// The application doesn't want nav buttons</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>
<span class="keywordflow">if</span>
(pageStack.globalToolBar.showNavigationButtons ===
KC.ApplicationHeaderStyle.NoNavigationButtons) {

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> }

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
<span class="comment">//Don't show back button on pinned pages</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>
<span class="keywordflow">if</span> (page.KL.ColumnView.pinned &&
pageStack.columnView.columnResizeMode !== KL.ColumnView.SingleColumn) {

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span> }

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>
<span class="keyword">const</span> leadingPinned =
page?.KL.ColumnView.view?.leadingVisibleItem?.KL.ColumnView.pinned &&
pageStack.columnView.columnResizeMode !== KL.ColumnView.SingleColumn

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> ?
page.KL.ColumnView.view.leadingVisibleItem

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> : null;

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>
<span class="keyword">const</span> leadingPinnedWidth =
leadingPinned?.width ?? 0

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
<span class="keyword">const</span> firstIndex = leadingPinned ?
leadingPinned.KL.ColumnView.index + 1 : 0

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>
<span class="comment">// If we are on the first page and we don't want
to show the forward button, don't</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
<span class="comment">// show the back button either</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
<span class="keywordflow">if</span>
(!(pageStack.globalToolBar.showNavigationButtons &
KC.ApplicationHeaderStyle.ShowForwardButton) &&

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
page.KL.ColumnView.index === firstIndex) {

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> }

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>
<span class="comment">// If we are in single page mode, always show if
depth \> 1</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
<span class="keywordflow">if</span>
(pageStack.columnView.columnResizeMode === KL.ColumnView.SingleColumn) {

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>
<span class="keywordflow">return</span> pageStack.depth \> 1;

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> }

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>
<span class="comment">// Condition: the contents have to be bigger than
what the ColumnView can show</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
<span class="comment">// The gridUnit wiggle room is used to not flicker
the button visibility during an animated resize for instance due to a
sidebar collapse</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>
<span class="keyword">const</span> overflows =
pageStack.columnView.contentWidth \> pageStack.columnView.width +
Platform.Units.gridUnit;

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>
<span class="comment">// Index will be 0 at the first page in the row,
-1 in a page belonging to a layer</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>
<span class="keywordflow">if</span> (!page \|\| page.KL.ColumnView.index
\<= firstIndex) {

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
<span class="keywordflow">return</span> overflows \|\|
pageStack.columnView.contentX \> 0;

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> }

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>
<span class="comment">// Condition: the page previous of this one is at
least half scrolled away</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>
<span class="keyword">const</span> previousPage =
pageStack.get(page.KL.ColumnView.index - 1);

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span> let
firstVisible = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>
<span class="keywordflow">if</span> (LayoutMirroring.enabled) {

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span> firstVisible =
pageStack.width - (page.x + page.width - pageStack.columnView.contentX -
leadingPinnedWidth) \< previousPage.width / 2;

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span> firstVisible =
previousPage.x - pageStack.columnView.contentX - leadingPinnedWidth \<
-previousPage.width / 2;

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> }

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>
<span class="keywordflow">return</span> overflows && firstVisible;

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> }

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span> visible: active

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
sourceComponent: RowLayout {

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span> id: layout

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> spacing:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span> component
NavButton: QQC.ToolButton {

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> id: navButton

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span> display:
QQC.ToolButton.IconOnly

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> QQC.ToolTip {

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> visible:
navButton.hovered

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span> text:
navButton.text

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> delay:
Platform.Units.toolTipDelay

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span> y:
parent.height

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span> }

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> }

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span> NavButton {

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> icon.name:
(LayoutMirroring.enabled ?
<span class="stringliteral">"go-previous-symbolic-rtl"</span> :
<span class="stringliteral">"go-previous-symbolic"</span>)

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span> text:
qsTr(<span class="stringliteral">"Navigate Back"</span>)

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span> enabled: {

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span> let isScrolled
= !LayoutMirroring.enabled ? root.pageStack.columnView.contentX \> 0

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span> :
root.pageStack.columnView.contentWidth -
root.pageStack.columnView.contentX !== root.pageStack.columnView.width

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>
<span class="keywordflow">return</span> root.page.QQC.StackView.view
\|\| (root.pageStack.depth \> 1 && isScrolled);

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span> }

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span> visible:
root.page.QQC.StackView.view \|\|
root.pageStack.globalToolBar.showNavigationButtons &
KC.ApplicationHeaderStyle.ShowBackButton

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span> onClicked: {

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>
<span class="comment">// When we are in a layer, pressing back doesn't
change the index on the main ColumnView</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>
<span class="keywordflow">if</span> (!root.page.QQC.StackView.view) {

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>
root.pageStack.currentIndex = root.page.KL.ColumnView.index;

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span> }

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
root.pageStack.goBack();

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span> }

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> }

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span> NavButton {

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span> icon.name:
(LayoutMirroring.enabled ?
<span class="stringliteral">"go-next-symbolic-rtl"</span> :
<span class="stringliteral">"go-next-symbolic"</span>)

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span> text:
qsTr(<span class="stringliteral">"Navigate Forward"</span>)

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span> enabled:
root.pageStack.currentIndex \< root.pageStack.depth - 1

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>
<span class="comment">// Visible when the application enabled it \*and\*
we are not in a layer</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span> visible:
!root.page.QQC.StackView.view &&
root.pageStack.globalToolBar.showNavigationButtons &
KC.ApplicationHeaderStyle.ShowForwardButton

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span> onClicked: {

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>
root.pageStack.currentIndex = root.page.KL.ColumnView.index;

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>
root.pageStack.goForward();

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span> }

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span> }

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span> }

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>}

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>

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
