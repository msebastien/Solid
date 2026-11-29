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

ActionTextField.qml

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

<span id="l00010"></span><span class="lineno"> 10</span>import
QtQuick.Templates as T

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>import
org.kde.kirigami.controls as KC

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> \qmltype ActionTextField</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \brief An advanced control to create
custom textfields with inline buttons.</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> ActionTextField can display inline
action buttons on the leading or trailing</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> sides, and is used as the base class for
other kinds of specialized text</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> fields, including \l SearchField and \l
PasswordField.</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> Each action's \c {text} property will be
displayed in a tooltip on hover.</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> Example usage:</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> \code</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> Kirigami.ActionTextField {</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> id: inputField</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> placeholderText: i18n("Enter
name")</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> rightActions: Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> icon.name: "edit-clear"</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> visible: inputField.text.length \>
0</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> onTriggered: {</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> inputField.clear();</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> inputField.accepted();</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> onAccepted: console.log("Entered text is
" + inputField.text);</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> \endcode</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"></span>

</div>

<div id="foldopen00048" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00048"></span><span class="lineno">
<a href="classActionTextField.html" class="line">48</a></span><span class="comment">
\since 5.56</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>QQC2.TextField {

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> id: root

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \qmlproperty keysequence
ActionTextField::focusSequence</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> This property holds a shortcut sequence
that will focus the text field.</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> \since 5.56</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
<a href="classActionTextField.html#a166016003146f975e238435a419121f7"
class="line">57</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> By default no shortcut is set.</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> property alias
focusSequence: focusShortcut.sequence

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> \qmlproperty list\<keysequence\>
ActionTextField::focusSequences</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> This property holds multiple shortcut
sequences that will focus the text field.</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
<a href="classActionTextField.html#ac90adf37e4993ee7655a963a94485853"
class="line">65</a></span><span class="comment"> \since 6.18</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> By default no shortcut is set.</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> property alias
focusSequences: focusShortcut.sequences

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> \qmlproperty list\<Action\>
leftActions</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> This property holds a list of actions
that will be displayed on the</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> leading side of the text field.</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
<a href="classActionTextField.html#ae624fe7c70a653d73a609e9eac899b90"
class="line">76</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> By default this list is empty.</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"> \since 5.56</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> property
list\<T.Action\>
<a href="classActionTextField.html#ae624fe7c70a653d73a609e9eac899b90"
class="code hl_property">leftActions</a>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> \qmlproperty list\<Action\>
rightActions</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"> This property holds a list of actions
that will be displayed on the</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
<a href="classActionTextField.html#adb76cba116b1db22f54ebc5408a17694"
class="line">87</a></span><span class="comment"> trailing side of the
text field.</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"> By default this list is empty.</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> \since 5.56</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>
<span class="keyword">property</span> list\<T.Action\>
<a href="classActionTextField.html#adb76cba116b1db22f54ebc5408a17694"
class="code hl_property">rightActions</a>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>
<span class="keyword">property</span> alias \_leftActionsRow:
leftActionsRow

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>
<span class="keyword">property</span> alias \_rightActionsRow:
rightActionsRow

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span> hoverEnabled:
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>
horizontalAlignment: Qt.AlignLeft

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>
LayoutMirroring.enabled: Application.layoutDirection === Qt.RightToLeft

</div>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>
LayoutMirroring.childrenInherit: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span> leftPadding:
Platform.Units.smallSpacing + (LayoutMirroring.enabled ? rightActionsRow
: leftActionsRow).width

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span> rightPadding:
Platform.Units.smallSpacing + (LayoutMirroring.enabled ? leftActionsRow
: rightActionsRow).width

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span> Behavior on
leftPadding {

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span> enabled:
Platform.Units.longDuration \> 0

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
NumberAnimation {

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span> easing.type:
Easing.InOutQuad

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span> }

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span> }

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span> Behavior on
rightPadding {

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> enabled:
Platform.Units.longDuration \> 0

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>
NumberAnimation {

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span> easing.type:
Easing.InOutQuad

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span> }

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span> }

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span> Shortcut {

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span> id:
focusShortcut

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span> enabled:
root.visible && root.enabled

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span> onActivated: {

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>
root.forceActiveFocus(Qt.ShortcutFocusReason)

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
root.selectAll()

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span> }

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>
<span class="comment">// here to make it private</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span> component
InlineActionIcon: QQC2.ToolButton {

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span> required
<span class="keyword">property</span> T.Action modelData

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span> icon.width:
Platform.Units.iconSizes.sizeForLabels

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span> icon.height:
Platform.Units.iconSizes.sizeForLabels

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>
Layout.fillHeight: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>
Layout.preferredWidth: implicitHeight

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span> icon.name:
modelData.icon.name.length \> 0 ? modelData.icon.name :
modelData.icon.source

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span> text:
modelData.text

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span> display:
QQC2.ToolButton.IconOnly

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span> visible:
(modelData as KC.Action)?.visible ?? <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span> enabled:
modelData.enabled

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span> focusPolicy:
Qt.TabFocus

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span> onClicked:
modelData.trigger()

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>
QQC2.ToolTip.visible: (hovered \|\| activeFocus) && (text.length \> 0)

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>
QQC2.ToolTip.text: text

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>
QQC2.ToolTip.delay: Platform.Units.toolTipDelay

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span> }

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span> }

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>
QQC2.ToolTip.visible: focusShortcut.nativeText.length \> 0 &&
root.text.length === 0 && !rightActionsRow.hovered &&
!leftActionsRow.hovered && hovered

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>
QQC2.ToolTip.text: focusShortcut.nativeText

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>
QQC2.ToolTip.delay: Platform.Settings.tabletMode ?
Application.styleHints.mousePressAndHoldInterval :
Platform.Units.toolTipDelay

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span> RowLayout {

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span> id:
leftActionsRow

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span> anchors {

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span> margins: 1

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span> top:
parent.top

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span> left:
parent.left

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span> bottom:
parent.bottom

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span> }

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span> visible:
root.leftActions.length \> 0

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span> spacing:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span>
layoutDirection: Qt.LeftToRight

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span> Repeater {

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span> model:
root.leftActions

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span>
InlineActionIcon { }

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span> }

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span> }

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span> RowLayout {

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span> id:
rightActionsRow

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span> anchors {

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span> margins: 1

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span> top:
parent.top

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span> right:
parent.right

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span> bottom:
parent.bottom

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span> }

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span> visible:
root.rightActions.length \> 0

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span> spacing:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span>
layoutDirection: Qt.RightToLeft

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span>

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span> Repeater {

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span> model:
root.rightActions

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>
InlineActionIcon { }

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span> }

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span> }

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span>}

</div>

<div id="aclassActionTextField_html_adb76cba116b1db22f54ebc5408a17694"
class="ttc">

<div class="ttname">

[ActionTextField::rightActions](classActionTextField.html#adb76cba116b1db22f54ebc5408a17694)

</div>

<div class="ttdeci">

listTAction rightActions

</div>

<div class="ttdef">

**Definition** [ActionTextField.qml:87](#l00087)

</div>

</div>

<div id="aclassActionTextField_html_ae624fe7c70a653d73a609e9eac899b90"
class="ttc">

<div class="ttname">

[ActionTextField::leftActions](classActionTextField.html#ae624fe7c70a653d73a609e9eac899b90)

</div>

<div class="ttdeci">

listTAction leftActions

</div>

<div class="ttdef">

**Definition** [ActionTextField.qml:76](#l00076)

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
