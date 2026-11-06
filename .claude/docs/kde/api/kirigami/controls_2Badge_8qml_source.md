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

controls/Badge.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2025-2026 Nate
Graham \<nate@kde.org\></span>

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
QtQuick.Controls as QQC2

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
org.kde.kirigami.platform as Platform

</div>

<div id="foldopen00012" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00012"></span><span class="lineno">
<a href="classBadge.html" class="line">12</a></span>import
org.kde.kirigami.templates as KT

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>import
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>KT.Badge {

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span> id: root

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span> padding:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span> topPadding:
padding

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>
<span class="comment">// Extra horizontal padding looks better when
pill-shaped with icons and long labels</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>
horizontalPadding: internal.pillShaped && !internal.circular &&
internal.labelVisible ? (padding + Platform.Units.smallSpacing) :
padding

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span> leftPadding:
horizontalPadding + (LayoutMirroring.enabled ?
internal.extraTrailingPadding : 0)

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span> rightPadding:
horizontalPadding + (LayoutMirroring.enabled ? 0 :
internal.extraTrailingPadding)

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> bottomPadding:
padding

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span> spacing:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>

</div>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span> font.bold: true

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> font.pointSize:
Platform.Theme.smallFont.pointSize

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> font.family:
Platform.Theme.smallFont.family

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> QtObject {

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> id: internal

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>
<span class="comment">// Size and layout</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> property bool
pillShaped

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span> Binding on
pillShaped {

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> value:
root.text.length === 0 \|\| label.lineCount === 1

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span> delayed: true
<span class="comment">// avoids binding loop; text may use two lines
until the control resizes</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span> }

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> readonly
property bool labelVisible: root.text.length \> 0

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> readonly
property bool circular: root.implicitContentWidth + root.padding \* 2
\<= root.implicitHeight

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> readonly
property int extraTrailingPadding: internal.pillShaped && icon.visible
&& labelVisible ? Platform.Units.smallSpacing : 0

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>
<span class="comment">// Colors</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
<span class="comment">// TODO: use unmodified semantically appropriate
colors from the color scheme, once they exist</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> readonly
property color borderColor: {

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> if
(root.customColor !==
Qt.color("transparent<span class="stringliteral">")) {</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="stringliteral"> return
Platform.ColorUtils.linearInterpolation(root.customColor,
Platform.Theme.textColor, 0.5)</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="stringliteral"> switch (root.type) {</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="stringliteral"> case
KT.Badge.Type.Positive:</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="stringliteral"> return
Platform.Theme.positiveTextColor;</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="stringliteral"> case KT.Badge.Type.Warning:</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="stringliteral"> return
Platform.Theme.neutralTextColor;</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="stringliteral"> case KT.Badge.Type.Error:</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="stringliteral"> return
Platform.Theme.negativeTextColor;</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="stringliteral"> default:</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="stringliteral"> return
Platform.Theme.activeTextColor;</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="stringliteral"> readonly property color
backgroundColor: root.customColor !==
Qt.color("</span>transparent<span class="stringliteral">")</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="stringliteral"> ? root.customColor</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="stringliteral"> :
Platform.ColorUtils.tintWithAlpha(Platform.Theme.backgroundColor,
borderColor, 0.2)</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="stringliteral"> readonly property color textColor:
{</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="stringliteral"> if (root.customTextColor !==
Qt.color("</span>transparent<span class="stringliteral">")) {</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="stringliteral"> return
root.customTextColor;</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="stringliteral"> let baseTextColor =
Platform.Theme.textColor</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="stringliteral"> // Ensure readability on arbitrary
background colors, overriding</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="stringliteral"> // the theme's text color if
needed</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="stringliteral"> if
(Platform.ColorUtils.brightnessForColor(backgroundColor) ==
Platform.ColorUtils.brightnessForColor(baseTextColor)) {</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="stringliteral"> baseTextColor =
Platform.ColorUtils.brightnessForColor(backgroundColor) ==
Platform.ColorUtils.Light ? "</span>black<span class="stringliteral">" :
"</span>white<span class="stringliteral">"</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="stringliteral"> // 0.17 is the lowest we can go
and still achieve WCAG AAA contrast ratio with the default colors</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="stringliteral">
Platform.ColorUtils.linearInterpolation(baseTextColor, backgroundColor,
0.17)</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="stringliteral"> // Match styling of
Kirigami.InlineMessage</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="stringliteral"> background: Rectangle {</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="stringliteral"> border.width: 1</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="stringliteral"> border.color:
internal.borderColor</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="stringliteral"> color:
internal.backgroundColor</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="stringliteral"> radius: internal.pillShaped ?
root.height / 2 : Platform.Units.cornerRadius</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="stringliteral"> contentItem: RowLayout {</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="stringliteral"> spacing: root.spacing</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="stringliteral"> Primitives.Icon {</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="stringliteral"> id: icon</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="stringliteral"> Layout.preferredWidth:
root.icon.width</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="stringliteral"> Layout.preferredHeight:
root.icon.height</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="stringliteral"> Layout.alignment:
internal.pillShaped ? Qt.AlignHCenter : Qt.AlignTop</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="stringliteral"> visible: source.length \>
0</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="stringliteral"> source: root.icon.name \|\|
root.icon.source \|\| "</span><span class="stringliteral">"</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="stringliteral"> isMask: root.icon.color !==
Qt.color("</span>transparent<span class="stringliteral">") \|\|
root.icon.name.endsWith("</span>-symbolic<span class="stringliteral">")</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="stringliteral"> color: root.icon.color !==
Qt.color("</span>transparent<span class="stringliteral">") ?
root.icon.color : internal.textColor</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="stringliteral"> QQC2.Label {</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="stringliteral"> id: label</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="stringliteral"> Layout.fillWidth: true</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="stringliteral"> visible: text.length \> 0</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="stringliteral"> text: root.text</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="stringliteral"> color: internal.textColor</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="stringliteral"> font: root.font</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span><span class="stringliteral"> wrapMode: Text.Wrap</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="stringliteral"> horizontalAlignment: icon.valid ?
Text.AlignLeft : Text.AlignHCenter</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="stringliteral"> textFormat: Text.PlainText</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="stringliteral">}</span>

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
