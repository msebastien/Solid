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

DrawerHandle.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2023 Marco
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
QtQuick.Controls as QQC2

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
org.kde.kirigami.templates as KT

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>import
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>Item {

</div>

<div id="foldopen00015" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00015"></span><span class="lineno"> <a
href="classorg_1_1kde_1_1kirigami_1_1templates_1_1private_1_1DrawerHandle.html"
class="line">15</a></span> id: root

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>
<span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \* This property is used to set when the
tooltip is visible.</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \* It exists because the text is changed
while the tooltip is still visible.</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span> property bool
displayToolTip: true

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>
<span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \* The drawer this handle will
control</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>
<span class="comment">// Should be KT.OverlayDrawer, but can't due to
"Cyclic dependency"</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span> property
T.Drawer drawer

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> <a
href="classorg_1_1kde_1_1kirigami_1_1templates_1_1private_1_1DrawerHandle.html#af10a566abfdf94017744732f1af61602"
class="line">29</a></span> readonly property T.Overlay overlay:
drawer.T.Overlay.overlay

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>
<span class="comment">// Above the Overlay when modal but below when
non-modal and when the drawer is closed</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>
<span class="comment">// so that other overlays can be above it.</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> parent:
overlay?.parent ?? null

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> z: overlay ?
overlay.z + (drawer?.modal && (drawer as KT.OverlayDrawer)?.drawerOpen ?
1 : - 1) : 0

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> QQC2.ToolButton
{

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> id: button

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
anchors.centerIn: parent

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> flat: false

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span> icon.name:
root.drawer.position \> 0 ? root.drawer.handleOpenIcon.name :
root.drawer.handleClosedIcon.name

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> icon.source:
root.drawer.position \> 0 ? root.drawer.handleOpenIcon.source ?? "" :
root.drawer.handleClosedIcon.source ??
"<span class="stringliteral">"</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="stringliteral"> icon.width:
root.drawer.handleOpenIcon.width</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="stringliteral"> icon.height:
root.drawer.handleOpenIcon.height</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="stringliteral"> Accessible.name:
QQC2.ToolTip.text</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="stringliteral"> onClicked: {</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="stringliteral"> root.displayToolTip =
false;</span>

</div>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="stringliteral"> Qt.callLater(() =\> {</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="stringliteral"> const oDrawer = root.drawer as
KT.OverlayDrawer</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="stringliteral"> oDrawer.drawerOpen =
!oDrawer.drawerOpen;</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="stringliteral"> })</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="stringliteral"> Keys.onEscapePressed: {</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="stringliteral"> if (root.drawer.closePolicy &
T.Popup.CloseOnEscape) {</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="stringliteral"> root.drawer.drawerOpen =
false;</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="stringliteral"> QQC2.ToolTip.visible:
root.displayToolTip && hovered</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="stringliteral"> QQC2.ToolTip.text: {</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="stringliteral"> const oDrawer = root.drawer as
KT.OverlayDrawer</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="stringliteral"> return oDrawer.drawerOpen ?
oDrawer.handleOpenToolTip : oDrawer.handleClosedToolTip</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="stringliteral"> QQC2.ToolTip.delay:
Platform.Units.toolTipDelay</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="stringliteral"> DragHandler {</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="stringliteral"> target: null</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="stringliteral"> acceptedDevices:
PointerDevice.TouchScreen \| PointerDevice.Stylus</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="stringliteral"> xAxis {</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="stringliteral"> enabled: root.drawer.edge ===
Qt.LeftEdge \|\| root.drawer.edge === Qt.RightEdge</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="stringliteral"> minimum: 0</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="stringliteral"> maximum:
root.drawer.contentItem.width</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="stringliteral"> onActiveValueChanged: (delta) =\>
{</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="stringliteral"> let positionDelta = delta /
root.drawer.contentItem.width;</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="stringliteral"> if (root.drawer.edge ===
Qt.RightEdge) {</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="stringliteral"> positionDelta \*= -1;</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="stringliteral"> root.drawer.position +=
positionDelta;</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="stringliteral"> yAxis.enabled: false</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="stringliteral"> onGrabChanged: (transition, point)
=\> {</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="stringliteral"> switch (transition) {</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="stringliteral"> case
PointerDevice.GrabExclusive:</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="stringliteral"> case
PointerDevice.GrabPassive:</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="stringliteral"> root.drawer.peeking = true;</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="stringliteral"> break;</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="stringliteral"> case
PointerDevice.UngrabExclusive:</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="stringliteral"> case
PointerDevice.UngrabPassive:</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="stringliteral"> case
PointerDevice.CancelGrabExclusive:</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="stringliteral"> case
PointerDevice.CancelGrabPassive:</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="stringliteral"> root.drawer.peeking =
false;</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="stringliteral"> break;</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="stringliteral"> default:</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="stringliteral"> break;</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="stringliteral"> property Item handleAnchor:
{</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="stringliteral"> if (typeof applicationWindow ===
"</span>undefined<span class="stringliteral">") {</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="stringliteral"> return null;</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="stringliteral"> const window =
applicationWindow();</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="stringliteral"> const globalToolBar =
window.pageStack?.globalToolBar;</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="stringliteral"> if (!globalToolBar) {</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="stringliteral"> return null;</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="stringliteral"> return (drawer.edge ===
Qt.LeftEdge && !LayoutMirroring.enabled) \|\| (drawer.edge ===
Qt.RightEdge && LayoutMirroring.enabled)</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="stringliteral"> ?
globalToolBar.leftHandleAnchor</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="stringliteral"> :
globalToolBar.rightHandleAnchor;</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="stringliteral"> enabled: (drawer as
KT.OverlayDrawer).handleVisible</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="stringliteral"> x: {</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="stringliteral"> switch (drawer.edge) {</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="stringliteral"> case Qt.LeftEdge:</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="stringliteral"> return drawer.background.width \*
drawer.position + Platform.Units.smallSpacing;</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span><span class="stringliteral"> case Qt.RightEdge:</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="stringliteral"> return parent.width -
(drawer.background.width \* drawer.position) - width -
Platform.Units.smallSpacing;</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="stringliteral"> default:</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="stringliteral"> return 0;</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="stringliteral"> Binding {</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="stringliteral"> when: root.handleAnchor &&
root.anchors.bottom</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span><span class="stringliteral"> target: root</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="stringliteral"> property:
"</span>y<span class="stringliteral">"</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="stringliteral"> value: root.handleAnchor ?
root.handleAnchor.Primitives.ScenePosition.y : 0</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
134</span><span class="stringliteral"> restoreMode:
Binding.RestoreBinding</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
135</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
136</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="stringliteral"> anchors {</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="stringliteral"> bottom: handleAnchor ? undefined
: parent.bottom</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
139</span><span class="stringliteral"> bottomMargin: {</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
140</span><span class="stringliteral"> if (typeof applicationWindow ===
"</span>undefined<span class="stringliteral">") {</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
141</span><span class="stringliteral"> return undefined;</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
142</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
143</span><span class="stringliteral"> const window =
applicationWindow();</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
144</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="stringliteral"> let margin =
Platform.Units.smallSpacing;</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="stringliteral"> if (window.footer) {</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="stringliteral"> margin = window.footer.height +
Platform.Units.smallSpacing;</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
148</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
149</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
150</span><span class="stringliteral"> if (drawer.parent &&
drawer.height \< drawer.parent.height) {</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno">
151</span><span class="stringliteral"> margin = drawer.parent.height -
drawer.height - drawer.y + Platform.Units.smallSpacing;</span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno">
152</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno">
153</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno">
154</span><span class="stringliteral"> if (!window \|\|
!window.pageStack \|\|</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno">
155</span><span class="stringliteral"> !window.pageStack.contentItem
\|\|</span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno">
156</span><span class="stringliteral">
!window.pageStack.contentItem.itemAt) {</span>

</div>

<div class="line">

<span id="l00157"></span><span class="lineno">
157</span><span class="stringliteral"> return margin;</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno">
158</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno">
159</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno">
160</span><span class="stringliteral"> let item;</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno">
161</span><span class="stringliteral"> if (window.pageStack.layers.depth
\> 1) {</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno">
162</span><span class="stringliteral"> item =
window.pageStack.layers.currentItem;</span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno">
163</span><span class="stringliteral"> } else {</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno">
164</span><span class="stringliteral"> item =
window.pageStack.contentItem.itemAt(window.pageStack.contentItem.contentX +
x, 0);</span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno">
165</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00166"></span><span class="lineno">
166</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno">
167</span><span class="stringliteral"> // try to take the last
item</span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno">
168</span><span class="stringliteral"> if (!item) {</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno">
169</span><span class="stringliteral"> item =
window.pageStack.lastItem;</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno">
170</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno">
171</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno">
172</span><span class="stringliteral"> let pageFooter = item &&
item.page ? item.page.footer : (item ? item.footer : undefined);</span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno">
173</span><span class="stringliteral"> if (pageFooter && drawer.parent)
{</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno">
174</span><span class="stringliteral"> margin = drawer.height \<
drawer.parent.height ? margin : margin + pageFooter.height</span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno">
175</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno">
176</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno">
177</span><span class="stringliteral"> return margin;</span>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno">
178</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00179"></span><span class="lineno">
179</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno">
180</span><span class="stringliteral"> Behavior on bottomMargin {</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno">
181</span><span class="stringliteral"> NumberAnimation {</span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno">
182</span><span class="stringliteral"> duration:
Platform.Units.shortDuration</span>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno">
183</span><span class="stringliteral"> easing.type:
Easing.InOutQuad</span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno">
184</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00185"></span><span class="lineno">
185</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno">
186</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno">
187</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00188"></span><span class="lineno">
188</span><span class="stringliteral"> visible: drawer.enabled &&
drawer.modal && (drawer.edge === Qt.LeftEdge \|\| drawer.edge ===
Qt.RightEdge) && opacity \> 0</span>

</div>

<div class="line">

<span id="l00189"></span><span class="lineno">
189</span><span class="stringliteral"> width: handleAnchor?.visible ?
handleAnchor.width : Platform.Units.iconSizes.smallMedium +
Platform.Units.smallSpacing \* 2</span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno">
190</span><span class="stringliteral"> height: handleAnchor?.visible ?
handleAnchor.height : width</span>

</div>

<div class="line">

<span id="l00191"></span><span class="lineno">
191</span><span class="stringliteral"> // NOTE: check on pageStack.depth
is to keep and hack elisa is doing working</span>

</div>

<div class="line">

<span id="l00192"></span><span class="lineno">
192</span><span class="stringliteral"> opacity: handleAnchor &&
applicationWindow()?.pageStack.depth \> 0</span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno">
193</span><span class="stringliteral"> ? drawer.position \* (root.drawer
as KT.OverlayDrawer).handleVisible</span>

</div>

<div class="line">

<span id="l00194"></span><span class="lineno">
194</span><span class="stringliteral"> : 1</span>

</div>

<div class="line">

<span id="l00195"></span><span class="lineno">
195</span><span class="stringliteral"></span>

</div>

<div class="line">

<span id="l00196"></span><span class="lineno">
196</span><span class="stringliteral"> transform: Translate {</span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno">
197</span><span class="stringliteral"> x: (root.drawer as
KT.OverlayDrawer).handleVisible ? 0 : (root.drawer.edge === Qt.LeftEdge
? -Math.max(root.width, button.width) : Math.max(root.width,
button.width))</span>

</div>

<div class="line">

<span id="l00198"></span><span class="lineno">
198</span><span class="stringliteral"> Behavior on x {</span>

</div>

<div class="line">

<span id="l00199"></span><span class="lineno">
199</span><span class="stringliteral"> NumberAnimation {</span>

</div>

<div class="line">

<span id="l00200"></span><span class="lineno">
200</span><span class="stringliteral"> duration:
Platform.Units.longDuration</span>

</div>

<div class="line">

<span id="l00201"></span><span class="lineno">
201</span><span class="stringliteral"> easing.type: !(root.drawer as
KT.OverlayDrawer).handleVisible ? Easing.OutQuad : Easing.InQuad</span>

</div>

<div class="line">

<span id="l00202"></span><span class="lineno">
202</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00203"></span><span class="lineno">
203</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00204"></span><span class="lineno">
204</span><span class="stringliteral"> }</span>

</div>

<div class="line">

<span id="l00205"></span><span class="lineno">
205</span><span class="stringliteral">}</span>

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
