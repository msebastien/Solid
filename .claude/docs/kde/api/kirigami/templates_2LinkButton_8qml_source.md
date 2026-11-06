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

templates/LinkButton.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2018 Aleix Pol
Gonzalez \<aleixpol@blue-systems.com\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment"> \* SPDX-FileCopyrightText: 2026 Akseli
Lahtinen \<akselmo@akselmo.dev\></span>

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
QtQuick.Controls as QQC2

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
QtQuick.Templates as T

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
org.kde.kirigami.platform as Platform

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
14</span><span class="comment"> \qmltype LinkButton</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> \brief A button that looks like a
link.</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> It uses the color scheme's link color,
and triggers an action when clicked.</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> This component should not be used
directly; prefer an actual button to</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> navigate within the app or trigger
actions, and prefer a \l UrlButton to</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> display a link to a web site or other
remote resource. See also</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> \l
https://develop.kde.org/hig/getting_input/#signaling-interactivity</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> \since 5.52</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>QQC2.Label {

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> id: control

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> \qmlproperty Action action</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> An action that will be triggered when
the button is clicked</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
<a href="classLinkButton.html#abed9c7ab08e00eb9e93ba03eb6bf61cb"
class="line">33</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> default: \c null; set an action to make
it work.</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> property
T.Action action

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> \qmlproperty Qt::MouseButtons
LinkButton::acceptedButtons</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> \brief This property holds the mouse
buttons that the mouse area reacts to.</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
<a href="classLinkButton.html#a983440af4ac6070ef23bcf4c7b3b5578"
class="line">41</a></span><span class="comment"> \sa
MouseArea::acceptedButtons</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> default: \c Qt.LeftButton</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> property alias
acceptedButtons: area.acceptedButtons

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
<a href="classLinkButton.html#af549990bf6ce0a72177e448d89830728"
class="line">46</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> \qmlproperty MouseArea
LinkButton::mouseArea</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> \brief This property holds the mouse
area element covering the button.</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> property alias
mouseArea: area

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
<a href="classLinkButton.html#a15dbd198d784b5369761341f132f94ca"
class="line">53</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> This property holds the normal color of
the link when not pressed</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> or disabled.</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> default: \c
Kirigami.Theme.linkColor</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
<a href="classLinkButton.html#acb2f7bcbc6fc2ebb2c5bd4ffb4d512c0"
class="line">59</a></span> property color normalColor:
Platform.Theme.linkColor

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> This property holds the color of the
link while pressed.</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> default: Whatever the normal color is
set to, but 200% darker.</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
<a href="classLinkButton.html#ae2fcbfcbb77a31a85a506add5e5a3eb5"
class="line">65</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> property color
pressedColor: Qt.darker(normalColor)

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> This property holds the color of the
link when disabled.</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> default: \c
Kirigami.Theme.textColor</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> property color
disabledColor: Platform.Theme.textColor

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>
activeFocusOnTab: true

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>
Accessible.role: Accessible.Button

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>
Accessible.name: text

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>
Accessible.onPressAction: clicked({

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> button:
Qt.LeftButton

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> })

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span> text:
action?.text ?? ""

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span> enabled:
action?.enabled ?? true

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span> onClicked:
action?.trigger()

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> color: if
(!enabled) {

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span> return
control.disabledColor;

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span> } else if
(area.containsPress) {

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> return
control.pressedColor;

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span> } else {

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> return
control.normalColor;

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> }

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span> signal
pressed(var mouse)

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> signal
clicked(var mouse)

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span> Keys.onPressed:
event =\> {

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>
<span class="keywordflow">switch</span> (event.key) {

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>
<span class="keywordflow">case</span> Qt.Key_Space:

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>
<span class="keywordflow">case</span> Qt.Key_Enter:

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>
<span class="keywordflow">case</span> Qt.Key_Return:

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>
<span class="keywordflow">case</span> Qt.Key_Select:

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
control.clicked({

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span> button:
Qt.LeftButton

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span> });

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
<span class="keyword">event</span>.accepted =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
<span class="keywordflow">case</span> Qt.Key_Menu:

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>
control.pressed({

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span> button:
Qt.RightButton

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span> });

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
<span class="keyword">event</span>.accepted =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span> }

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> }

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span> MouseArea {

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span> id: area

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span> width:
control.contentWidth + control.leftPadding + control.rightPadding

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span> height:
control.implicitHeight

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span> x: {

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>
<span class="keywordflow">switch</span>
(control.effectiveHorizontalAlignment) {

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>
<span class="keywordflow">case</span> Text.AlignLeft:

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>
<span class="keywordflow">case</span> Text.AlignJustify:

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>
<span class="keywordflow">return</span> 0;

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>
<span class="keywordflow">case</span> Text.AlignRight:

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
<span class="keywordflow">return</span> control.width - width;

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>
<span class="keywordflow">case</span> Text.AlignHCenter:

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>
<span class="keywordflow">return</span> (control.width - width) / 2;

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span> }

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span> }

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span> hoverEnabled:
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span> cursorShape:
Qt.PointingHandCursor

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span> onClicked:
mouse =\> control.clicked(mouse)

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span> onPressed:
mouse =\> control.pressed(mouse)

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span> }

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>}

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
