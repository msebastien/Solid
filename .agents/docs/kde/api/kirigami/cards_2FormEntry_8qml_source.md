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

cards/FormEntry.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2026 Marco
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
QtQuick.Controls as QQC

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
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>import
org.kde.kirigami.layouts as KirigamiLayouts

</div>

<div id="foldopen00014" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00014"></span><span class="lineno">
<a href="classFormEntry.html" class="line">14</a></span>import
org.kde.kirigami.forms.private.templates as FT

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>FT.FormEntry {

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span> id: root

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span> implicitWidth:
Math.max(contentItemWrapper.implicitWidth + Platform.Units.largeSpacing
\* 2, Platform.Units.gridUnit \* 20 + Platform.Units.largeSpacing \* 2)

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span> implicitHeight:
impl.implicitHeight

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>

</div>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>
Layout.fillWidth: true

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span> hovered:
impl.hovered

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>
<span class="comment">//Internal: never rely on this</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span> readonly
property real \_\_textLabelWidth: root.fullWidth ? 0 :
label.implicitWidth

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span> QQC.Label {

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> id: label

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> anchors {

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> top: parent.top

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> right:
parent.left

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> rightMargin:
-impl.leftPadding + Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> topMargin:
root.contentItem.KirigamiLayouts.FormData.buddyFor.y +
root.contentItem.KirigamiLayouts.FormData.buddyFor.height/2 -
label.height/2 + contentItemWrapper.y + impl.topPadding

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> }

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> visible:
text.length \> 0 && !root.fullWidth && !(impl.formLayout?.\_\_collapsed
?? true)

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
Primitives.MnemonicData.enabled: {

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> const buddy =
root.contentItem?.KirigamiLayouts.FormData.buddyFor as Item;

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>
<span class="keywordflow">if</span> (buddy && buddy.enabled &&
buddy.visible && buddy.activeFocusOnTab) {

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
<span class="comment">// Only set mnemonic if the buddy doesn't already
have one.</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>
<span class="keyword">const</span> buddyMnemonic =
buddy.Primitives.MnemonicData;

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>
<span class="keywordflow">return</span> !buddyMnemonic.label \|\|
!buddyMnemonic.enabled;

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span> }

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span> }

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>
Primitives.MnemonicData.controlType: Primitives.MnemonicData.FormLabel

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>
Primitives.MnemonicData.label: root.title

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span> text:
Primitives.MnemonicData.richTextLabel

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> wrapMode:
Text.WordWrap

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
Accessible.name: Primitives.MnemonicData.plainTextLabel

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>
<span class="comment">// We should use this instead of the binding but
this makes qt crash due to QTBUG-146127</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>
<span class="comment">// Accessible.labelFor: visible ? root.contentItem
: null</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span> Shortcut {

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> sequence:
label.Primitives.MnemonicData.sequence

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span> onActivated: {

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>
<span class="keyword">const</span> buddy =
root.contentItem?.KirigamiLayouts.FormData.buddyFor;

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
buddy.forceActiveFocus(Qt.ShortcutFocusReason);

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>
<span class="keywordflow">if</span> (buddy instanceof T.AbstractButton)
{

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
buddy.animateClick();

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (buddy instanceof T.ComboBox) {

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>
buddy.popup.open();

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span> }

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> }

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> }

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> }

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>
<span class="comment">// Replace with Accessible.labelFor once
QTBUG-146127 is fixed</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> Binding {

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span> target:
root.contentItem.Accessible

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> property:
<span class="stringliteral">"labelledBy"</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span> value:
label.visible ? label : inlineLabel

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> }

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> T.ItemDelegate
{

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> id: impl

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> anchors.fill:
parent

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> implicitWidth:
mainLayout.implicitWidth + leftPadding + rightPadding

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> implicitHeight:
mainLayout.implicitHeight + topPadding + bottomPadding

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span> padding:
Platform.Units.largeSpacing + Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span> leftPadding:
impl.formLayout.\_\_collapsed \|\| root.fullWidth ? padding :
root.parent?.\_\_assignedWidthForLabels + Platform.Units.largeSpacing \*
2

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> readonly
<span class="keyword">property</span>
<span class="keywordtype">bool</span> nextIsFormEntry:
root.parent?.visibleChildren\[root.parent.visibleChildren.indexOf(root) +
1\] instanceof
<a href="classFormEntry.html" class="code hl_class">FormEntry</a> ??
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> readonly
<span class="keyword">property</span>
<span class="keywordtype">bool</span> prevIsFormEntry:
root.parent?.visibleChildren\[root.parent.visibleChildren.indexOf(root) -
1\] instanceof
<a href="classFormEntry.html" class="code hl_class">FormEntry</a> ??
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span> topPadding:
prevIsFormEntry ? Platform.Units.largeSpacing :
Platform.Units.largeSpacing + Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> bottomPadding:
nextIsFormEntry ? Platform.Units.largeSpacing :
Platform.Units.largeSpacing + Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> readonly
<span class="keyword">property</span>
<a href="classForm.html" class="code hl_class">Form</a> formLayout: {

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> let candidate =
root.parent

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>
<span class="keywordflow">while</span> (candidate) {

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>
<span class="keywordflow">if</span> (candidate instanceof
<a href="classForm.html" class="code hl_class">Form</a>) {

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>
<span class="keywordflow">return</span> candidate as
<a href="classForm.html" class="code hl_class">Form</a>;

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span> }

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span> candidate =
candidate.parent

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> }

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>
<span class="keywordflow">return</span> null

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> }

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span> hoverEnabled:
!Platform.Settings.hasTransientTouchInput

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span> onClicked: {

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>
<span class="keywordflow">if</span> (!root.clickEnabled) {

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span> }

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
<span class="keyword">const</span> buddy =
root.contentItem?.KirigamiLayouts.FormData.buddyFor;

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>
buddy.forceActiveFocus(Qt.ShortcutFocusReason);

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>
<span class="keywordflow">if</span> (buddy instanceof T.AbstractButton)
{

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>
buddy.animateClick();

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (buddy instanceof T.ComboBox) {

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
buddy.popup.open();

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span> }

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span> root.clicked()

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span> }

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span> contentItem:
GridLayout {

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span> id: mainLayout

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span> readonly
<span class="keyword">property</span> real spacing:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span> columnSpacing:
spacing

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span> rowSpacing:
spacing

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span> columns: 1 +
leadingItems.visible + trailingItems.visible

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span> QQC.Label {

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span> id:
inlineLabel

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>
Layout.columnSpan: mainLayout.columns

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span> visible:
text.length \> 0 && (root.fullWidth \|\| (impl.formLayout?.\_\_collapsed
?? <span class="keyword">true</span>))

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span> text:
label.Primitives.MnemonicData.richTextLabel

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span> wrapMode:
Text.WordWrap

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>
Accessible.name: label.Primitives.MnemonicData.plainTextLabel

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span> }

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span> RowLayout {

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span> id:
leadingItems

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>
Layout.rowSpan: subtitleLabel.visible ? 2 : 1

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span> visible:
children.length \> 0 && width \> 0

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span> spacing:
parent.spacing

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span> children:
root.leadingItems

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span> }

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span> QQC.Control {

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span> id:
contentItemWrapper

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span> leftPadding: 0

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span> rightPadding:
0

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span> topPadding: 0

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span> bottomPadding:
0

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span> spacing:
parent.spacing <span class="comment">// Ensure that
\`contentItem.parent.spacing\` works</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span> implicitWidth:
contentItem.Layout.preferredWidth \> 0 ?
contentItem.Layout.preferredWidth : contentItem.implicitWidth

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>
Layout.fillWidth: contentItem.Layout.fillWidth

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>
Layout.minimumWidth: contentItem.Layout.minimumWidth

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>
Layout.preferredWidth: contentItem.Layout.preferredWidth

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>
Layout.maximumWidth: contentItem.Layout.maximumWidth

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>
Layout.alignment: Qt.AlignVCenter

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span> visible:
contentItem

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span> contentItem:
root.contentItem

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span> Binding {

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span> when:
contentItemWrapper.contentItem instanceof QQC.Switch

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span> target:
contentItemWrapper.contentItem

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span> property:
<span class="stringliteral">"LayoutMirroring.enabled"</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span> value:
contentItemWrapper.contentItem instanceof QQC.Switch

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span> ?
Application.layoutDirection === Qt.LeftToRight

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span> :
Application.layoutDirection === Qt.RightToLeft

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span> }

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span> }

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span> RowLayout {

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span> id:
trailingItems

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span>
Layout.rowSpan: subtitleLabel.visible ? 2 : 1

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>
Layout.minimumWidth: visible ? implicitWidth : 0

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>
Layout.alignment: Qt.AlignVCenter \| Qt.AlignRight

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span> visible:
children.length \> 0 && width \> 0

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span> spacing:
parent.spacing

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span> children:
root.trailingItems

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span> }

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span> QQC.Label {

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span> id:
subtitleLabel

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>
Layout.fillWidth: true

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span> visible:
text.length \> 0

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span> color:
Platform.Theme.disabledTextColor

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span> text:
root.subtitle

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span> wrapMode:
Text.WordWrap

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span> elide:
Text.ElideRight

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span> leftPadding:
Application.layoutDirection === Qt.LeftToRight &&
!(root.contentItem.KirigamiLayouts.FormData.buddyFor instanceof
QQC.Switch)

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span> ?
(root.contentItem.KirigamiLayouts.FormData.buddyFor?.indicator?.width ??
0) + (root.contentItem.KirigamiLayouts.FormData.buddyFor?.spacing ?? 0)

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span> : padding

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span> rightPadding:
Application.layoutDirection === Qt.LeftToRight &&
root.contentItem.KirigamiLayouts.FormData.buddyFor instanceof QQC.Switch

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span> ?
(root.contentItem.KirigamiLayouts.FormData.buddyFor?.indicator?.width ??
0) + (root.contentItem.KirigamiLayouts.FormData.buddyFor?.spacing ?? 0)

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span> : padding

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>
onLinkActivated: (link) =\> Qt.openUrlExternally(link)

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span> HoverHandler {

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span> cursorShape:
parent.hoveredLink.length \> 0 ? Qt.PointingHandCursor : Qt.ArrowCursor

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span> }

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span> }

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span> }

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span> background:
Rectangle {

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span> color:
Platform.Theme.textColor

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span> opacity:
root.clickEnabled && (impl.hovered \|\| impl.down) ? (impl.down \|\|
root.contentItem?.KirigamiLayouts.FormData.buddyFor?.down ? 0.1 : 0.05)
: 0

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span> readonly
property bool first: root.parent.children\[0\] === root

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span> readonly
property bool last: root.parent.children\[root.parent.children.length -
1\] === root

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span> topLeftRadius:
first ? Platform.Units.cornerRadius : 0

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span>
topRightRadius: topLeftRadius

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span>
bottomLeftRadius: last ? Platform.Units.cornerRadius : 0

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span>
bottomRightRadius: bottomLeftRadius

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span> Behavior on
opacity {

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span>
OpacityAnimator {

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span> easing.type:
Easing.InOutQuad

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span> }

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span> }

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span> }

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span> }

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span>}

</div>

<div id="aclassFormEntry_html" class="ttc">

<div class="ttname">

[FormEntry](classFormEntry.html)

</div>

<div class="ttdoc">

The base type of all Form entries.

</div>

<div class="ttdef">

**Definition** [cards/FormEntry.qml:14](#l00014)

</div>

</div>

<div id="aclassForm_html" class="ttc">

<div class="ttname">

[Form](classForm.html)

</div>

<div class="ttdoc">

The base class for Form conforming to the Kirigami Human Interface
Guidelines.

</div>

<div class="ttdef">

**Definition** [cards/Form.qml:8](cards_2Form_8qml_source.html#l00008)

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
