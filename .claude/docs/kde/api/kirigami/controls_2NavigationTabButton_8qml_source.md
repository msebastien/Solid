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

controls/NavigationTabButton.qml

</div>

</div>

</div>

<div class="contents">

<div class="fragment">

<div class="line">

<span id="l00001"></span><span class="lineno">
1</span><span class="comment">/\* SPDX-FileCopyrightText: 2021 Devin Lin
\<espidev@gmail.com\></span>

</div>

<div class="line">

<span id="l00002"></span><span class="lineno">
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2021 Noah
Davis \<noahadvs@gmail.com\></span>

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

<span id="l00006"></span><span class="lineno">
6</span><span class="keyword">import</span> QtQuick

</div>

<div class="line">

<span id="l00007"></span><span class="lineno"> 7</span>import
QtQuick.Layouts

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>import
QtQuick.Controls as QQC2

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>import
QtQuick.Templates as T

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
org.kde.kirigami.templates as KT

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
org.kde.kirigami.platform as Platform

</div>

<div id="foldopen00012" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00012"></span><span class="lineno">
<a href="classNavigationTabButton.html" class="line">12</a></span>import
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span>KT.NavigationTabButton {

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span> id: control

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>
<span class="comment">// FIXME: all those internal properties should go,
and the button should style itself in a more standard way</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>
<span class="comment">// probably similar to view items</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span> readonly
property color \_\_foregroundColor: Platform.Theme.textColor

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span> readonly
property color \_\_highlightForegroundColor: Platform.Theme.textColor

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span> readonly
property color \_\_pressedColor: Qt.alpha(Platform.Theme.highlightColor,
0.3)

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span> readonly
property color \_\_hoverSelectColor:
Qt.alpha(Platform.Theme.highlightColor, 0.2)

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> readonly
property color \_\_borderColor: Platform.Theme.highlightColor

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> readonly
property color \_\_selectedOutlineBorderColor: Qt.alpha(\_\_borderColor,
0.5)

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> readonly
property real \_\_verticalMargins: (display ===
T.AbstractButton.TextBesideIcon) ? Platform.Units.largeSpacing : 0

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> implicitWidth:
Math.max(implicitBackgroundWidth + leftInset + rightInset,

</div>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>
implicitContentWidth + leftPadding + rightPadding)

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> implicitHeight:
Math.max(implicitBackgroundHeight + topInset + bottomInset,

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>
implicitContentHeight + topPadding + bottomPadding)

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> display:
T.AbstractButton.TextUnderIcon

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>
Platform.Theme.colorSet: Platform.Theme.Window

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
Platform.Theme.inherit: false

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span> hoverEnabled:
true

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> padding:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> spacing:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> leftInset:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span> rightInset:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span> topInset:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> bottomInset:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span> icon.height:
display === T.AbstractButton.TextBesideIcon ?
Platform.Units.iconSizes.small : Platform.Units.iconSizes.smallMedium

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> icon.width:
display === T.AbstractButton.TextBesideIcon ?
Platform.Units.iconSizes.small : Platform.Units.iconSizes.smallMedium

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span> icon.color:
checked ? \_\_highlightForegroundColor : \_\_foregroundColor

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> background:
Item {

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
Platform.Theme.colorSet: Platform.Theme.Button

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>
Platform.Theme.inherit: false

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> implicitHeight:
control.display === T.AbstractButton.TextBesideIcon ? 0 :
Platform.Units.gridUnit \* 3

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>
<span class="comment">// Outline for keyboard navigation</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span> Rectangle {

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span> id: outline

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span> anchors.fill:
buttonBackground

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>
anchors.margins: -2 <span class="comment">// Needs to lie outside of the
button border, and not overlap into the button</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> radius:
Platform.Units.cornerRadius

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> color:
'transparent'

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> border.color:
control.visualFocus ? control.\_\_selectedOutlineBorderColor :
"transparent"

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> border.width: 3

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> }

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> Rectangle {

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span> id:
buttonBackground

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> anchors.fill:
parent

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> radius:
Platform.Units.cornerRadius

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> color:
control.down ? control.\_\_pressedColor : (control.checked \|\|
control.hovered ? control.\_\_hoverSelectColor :
<span class="stringliteral">"transparent"</span>)

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> border.color:
(control.checked \|\| control.down) ? control.\_\_borderColor : color

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> border.width: 1

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span> Behavior on
color { ColorAnimation { duration: Platform.Units.shortDuration } }

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span> Behavior on
border.color { ColorAnimation { duration: Platform.Units.shortDuration }
}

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

<span id="l00088"></span><span class="lineno"> 88</span> contentItem:
GridLayout {

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span> columnSpacing:
0

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> rowSpacing:
(label.visible && label.lineCount \> 1) ? 0 : control.spacing

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>
<span class="comment">// if this is a row or a column</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> columns:
control.display !== T.AbstractButton.TextBesideIcon ? 1 : 2

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>
Primitives.<a href="classIcon.html" class="code hl_class">Icon</a> {

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> id: icon

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span> source:
control.icon.name \|\| control.icon.source

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span> visible:
(control.icon.name.length \> 0 \|\|
control.icon.source.toString().length \> 0) && control.display !==
T.AbstractButton.TextOnly

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> color:
control.icon.color

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>
Layout.topMargin: control.\_\_verticalMargins

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>
Layout.bottomMargin: control.\_\_verticalMargins

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>
Layout.leftMargin: (control.display === T.AbstractButton.TextBesideIcon)
? Platform.Units.gridUnit : 0

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
Layout.rightMargin: (control.display ===
T.AbstractButton.TextBesideIcon) ? Platform.Units.gridUnit : 0

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>
Layout.alignment: {

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
<span class="keywordflow">if</span> (control.display ===
T.AbstractButton.TextBesideIcon) {

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
<span class="comment">// row layout</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span> return
Qt.AlignVCenter \| Qt.AlignRight;

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>
<span class="comment">// column layout</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span> return
Qt.AlignHCenter \| ((!label.visible \|\| label.lineCount \> 1) ?
Qt.AlignVCenter : Qt.AlignBottom);

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span> }

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span> }

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>
implicitHeight: source ? control.icon.height : 0

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> implicitWidth:
source ? control.icon.width : 0

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span> Behavior on
color { ColorAnimation { duration: Platform.Units.shortDuration } }

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span> }

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span> QQC2.Label {

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span> id: label

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span> text:
control.Primitives.MnemonicData.richTextLabel

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>
Accessible.name: control.Primitives.MnemonicData.plainTextLabel

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>
horizontalAlignment: (control.display ===
T.AbstractButton.TextBesideIcon) ? Text.AlignLeft : Text.AlignHCenter

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span> visible:
control.display !== T.AbstractButton.IconOnly

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span> wrapMode:
Text.Wrap

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span> elide:
Text.ElideMiddle

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span> color:
control.checked ? control.\_\_highlightForegroundColor :
control.\_\_foregroundColor

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>
font.pointSize: !icon.visible && control.display ===
T.AbstractButton.TextUnderIcon

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span> ?
Platform.Theme.defaultFont.pointSize \* 1.20 <span class="comment">//
1.20 is equivalent to level 2 heading</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span> :
Platform.Theme.defaultFont.pointSize

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span> Behavior on
color { ColorAnimation { duration: Platform.Units.shortDuration } }

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>
Layout.topMargin: control.\_\_verticalMargins

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>
Layout.bottomMargin: control.\_\_verticalMargins

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>
Layout.alignment: {

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>
<span class="keywordflow">if</span> (control.display ===
T.AbstractButton.TextBesideIcon) {

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>
<span class="comment">// row layout</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>
<span class="keywordflow">return</span> Qt.AlignVCenter \| Qt.AlignLeft;

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>
<span class="comment">// column layout</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>
<span class="keywordflow">return</span> icon.visible ? Qt.AlignHCenter
\| Qt.AlignTop : Qt.AlignCenter;

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span> }

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span> }

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>
Accessible.ignored: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span> }

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span> }

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>}

</div>

<div id="aclassIcon_html" class="ttc">

<div class="ttname">

[Icon](classIcon.html)

</div>

<div class="ttdoc">

Class for rendering an icon supporting many different sources.

</div>

<div class="ttdef">

**Definition** [icon.h:45](icon_8h_source.html#l00044)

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
