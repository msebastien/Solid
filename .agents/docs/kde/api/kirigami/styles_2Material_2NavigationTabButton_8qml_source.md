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

styles/Material/NavigationTabButton.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2026 Carl
Schwan \<carl@carlschwan.eu\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment"> \* SPDX-License-Identifier:
LGPL-2.0-or-later</span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno"> 5</span>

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
QtQuick.Layouts

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
QtQuick.Controls.Material

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
QtQuick.Templates as T

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>import
org.kde.kirigami.templates as KT

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>import
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span>KT.NavigationTabButton {

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span> id: control

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span> readonly
property color \_foregroundColor: Qt.alpha(Material.foreground, !enabled
? 0.38 : checked ? 1 : 0.8)

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span> readonly
property real \_stateOpacity: !enabled ? 0 : down \|\| visualFocus ?
0.12 : hovered ? 0.08 : 0

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span> readonly
property bool \_hasIcon: icon.name.length \> 0 \|\|
icon.source.toString().length \> 0

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span> implicitWidth:
Math.max(implicitBackgroundWidth + leftInset + rightInset,

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>
implicitContentWidth + leftPadding + rightPadding)

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> implicitHeight:
Math.max(implicitBackgroundHeight + topInset + bottomInset,

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>
implicitContentHeight + topPadding + bottomPadding)

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> display:
T.AbstractButton.TextUnderIcon

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span> hoverEnabled:
true

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>
horizontalPadding: 0

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>
verticalPadding: Platform.Units.mediumSpacing

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> spacing:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> icon.width:
Platform.Units.iconSizes.smallMedium

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> icon.height:
Platform.Units.iconSizes.smallMedium

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> icon.color:
\_foregroundColor

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> font.pixelSize:
12

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span> font.weight:
Font.Medium

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span> background:
Rectangle {

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span> implicitHeight:
Platform.Units.largeSpacing \* 8

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> radius: height
/ 2

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> color:
control.display === T.AbstractButton.TextOnly && control.checked

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> ?
Qt.alpha(control.Material.accent, 0.16) : "transparent"

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> border.width:
control.display === T.AbstractButton.TextOnly && control.visualFocus ? 2
: 0

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span> border.color:
control.Material.accent

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span> }

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> contentItem:
GridLayout {

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span> columns:
control.display === T.AbstractButton.TextBesideIcon ? 2 : 1

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> columnSpacing:
Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span> rowSpacing:
control.spacing

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> Item {

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span> id:
iconContainer

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span> visible:
control.\_hasIcon && control.display !== T.AbstractButton.TextOnly

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> implicitWidth:
Platform.Units.largeSpacing \* 7

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> implicitHeight:
Math.max(Platform.Units.largeSpacing \* 4,
navigationIcon.implicitHeight)

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>
Layout.maximumWidth: implicitWidth

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>
Layout.alignment: Qt.AlignCenter

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span> Rectangle {

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span> id:
activeIndicator

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span> objectName:
<span class="stringliteral">"activeIndicator"</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> anchors.fill:
parent

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> radius: height
/ 2

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> color:
control.checked ? Qt.alpha(control.Material.accent, control.enabled ?
0.16 : 0.08) : <span class="stringliteral">"transparent"</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> Behavior on
color {

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span> ColorAnimation
{ duration: Platform.Units.shortDuration }

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> }

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> Rectangle {

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span> anchors.fill:
parent

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> radius:
parent.radius

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> color:
Qt.alpha(control.Material.foreground, control.\_stateOpacity)

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> border.width:
control.visualFocus ? 2 : 0

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> border.color:
control.Material.accent

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span> Behavior on
color {

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span> ColorAnimation
{ duration: Platform.Units.shortDuration }

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span> }

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span> }

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> }

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span> Primitives.Icon
{

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span> id:
navigationIcon

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>
anchors.centerIn: parent

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> source:
control.icon.name \|\| control.icon.source

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> implicitWidth:
control.icon.width

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> implicitHeight:
control.icon.height

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span> color:
control.icon.color

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> }

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span> }

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> Label {

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span> text:
control.Primitives.MnemonicData.richTextLabel

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> color:
control.\_foregroundColor

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span> font:
control.font

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>
verticalAlignment: Text.AlignVCenter

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
horizontalAlignment: control.display === T.AbstractButton.TextBesideIcon
? Text.AlignLeft : Text.AlignHCenter

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span> visible:
control.display !== T.AbstractButton.IconOnly

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span> elide:
Text.ElideRight

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span> leftPadding:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span> rightPadding:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
Layout.preferredHeight: Platform.Units.largeSpacing \* 2

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>
Layout.alignment: Qt.AlignCenter

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>
Accessible.ignored: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span> }

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span> }

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>}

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
