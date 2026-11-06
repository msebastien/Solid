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

flat/FormEntry.qml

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

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>import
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
mainLayout.implicitHeight

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>
Layout.fillWidth: true

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>
<span class="comment">//Internal: never rely on this</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> readonly
property real \_\_textLabelWidth: root.fullWidth ? 0 :
label.implicitWidth

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span> QQC.Label {

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> id: label

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span> anchors {

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> top: parent.top

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> right:
mainLayout.left

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> rightMargin:
Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> topMargin:
root.contentItem?.parent.y +
root.contentItem?.KirigamiLayouts.FormData.buddyFor.y + layout.y +
root.contentItem?.KirigamiLayouts.FormData.buddyFor.height/2 -
label.height/2 ?? 0

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> }

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> visible:
text.length \> 0 && (!mainLayout.formLayout?.\_\_collapsed ?? true) &&
!root.fullWidth

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>
Primitives.MnemonicData.enabled: {

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> const buddy =
root.contentItem?.KirigamiLayouts.FormData.buddyFor as Item;

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
<span class="keywordflow">if</span> (buddy && buddy.enabled &&
buddy.visible && buddy.activeFocusOnTab) {

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>
<span class="comment">// Only set mnemonic if the buddy doesn't already
have one.</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>
<span class="keyword">const</span> buddyMnemonic =
buddy.Primitives.MnemonicData;

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
<span class="keywordflow">return</span> !buddyMnemonic.label \|\|
!buddyMnemonic.enabled;

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> }

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> }

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>
Primitives.MnemonicData.controlType: Primitives.MnemonicData.FormLabel

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
Primitives.MnemonicData.label: root.title

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> text:
Primitives.MnemonicData.richTextLabel

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>
Accessible.name: Primitives.MnemonicData.plainTextLabel

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
<span class="comment">// We should use this instead of the binding but
this makes qt crash due to QTBUG-146127</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
<span class="comment">// Accessible.labelFor: visible ? root.contentItem
: null</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span> Shortcut {

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span> sequence:
label.Primitives.MnemonicData.sequence

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> onActivated: {

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
<span class="keyword">const</span> buddy =
root.contentItem?.KirigamiLayouts.FormData.buddyFor;

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>
<span class="keywordflow">if</span> (!buddy) {

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> }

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

<span id="l00068"></span><span class="lineno"> 68</span> TapHandler {

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> onTapped: {

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>
<span class="keywordflow">if</span> (!root.clickEnabled) {

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span> }

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>
<span class="keyword">const</span> buddy =
root.contentItem?.KirigamiLayouts.FormData.buddyFor;

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>
<span class="keywordflow">if</span> (!buddy) {

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span> }

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>
buddy.forceActiveFocus(Qt.ShortcutFocusReason);

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> root.clicked();

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> }

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> }

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> }

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>
<span class="comment">// Replace with Accessible.labelFor once
QTBUG-146127 is fixed</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span> Binding {

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span> target:
root.contentItem?.Accessible ?? null

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> property:
<span class="stringliteral">"labelledBy"</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> value:
label.visible ? label : titleLabel

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span> }

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> RowLayout {

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span> id: mainLayout

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> anchors {

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> left:
parent.left

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> right:
parent.right

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span> top: parent.top

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> bottom:
parent.bottom

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span> leftMargin:
!mainLayout.formLayout \|\| mainLayout.formLayout.\_\_collapsed \|\|
root.fullWidth \|\| !formGroup ? padding :
formGroup.\_\_assignedWidthForLabels + Platform.Units.largeSpacing \* 2

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span> }

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span> spacing:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span> readonly
<span class="keyword">property</span>
<a href="classForm.html" class="code hl_class">Form</a> formLayout: {

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span> let candidate
= root.parent;

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
<span class="keywordflow">if</span> (!candidate) {

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
<span class="keywordflow">return</span> null;

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span> }

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
<span class="keywordflow">while</span> (candidate) {

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
<span class="keywordflow">if</span> (candidate instanceof
<a href="classForm.html" class="code hl_class">Form</a>) {

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
<span class="keywordflow">return</span> candidate as
<a href="classForm.html" class="code hl_class">Form</a>;

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span> }

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span> candidate =
candidate.parent

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span> }

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
console.warn(<span class="stringliteral">"Warning: FormEntry not inside
a Form"</span>)

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
<span class="keywordflow">return</span> null

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span> }

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> readonly
<span class="keyword">property</span> Item formGroup: {

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span> let candidate
= root.parent;

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>
<span class="keywordflow">if</span> (!candidate) {

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>
<span class="keywordflow">return</span> null;

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span> }

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>
<span class="keywordflow">while</span> (candidate) {

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>
<span class="keywordflow">if</span> (candidate instanceof
<a href="classFormGroup.html" class="code hl_class">FormGroup</a>) {

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>
<span class="keywordflow">return</span> candidate;

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span> }

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span> candidate =
candidate.parent

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span> }

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>
console.warn(<span class="stringliteral">"Warning: FormEntry not inside
a FormGroup"</span>)

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
<span class="keywordflow">return</span> null

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span> }

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span> RowLayout {

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span> id:
leadingItems

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span> visible:
children.length \> 0

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span> spacing:
parent.spacing

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span> children:
root.leadingItems

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span> }

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span> ColumnLayout {

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span> id: layout

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span> spacing:
parent.spacing

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>
Layout.minimumWidth: contentItemWrapper.Layout.minimumWidth

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>
Layout.preferredWidth: contentItemWrapper.implicitWidth

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span>
Layout.maximumWidth: contentItemWrapper.Layout.maximumWidth

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span> Binding {

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span> readonly
<span class="keyword">property</span>
<span class="keywordtype">bool</span> firstEntry:
root.parent?.children\[0\] === root

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span> when:
firstEntry

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>
titleLabel.topPadding: 0

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span> }

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span> QQC.Label {

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span> id: titleLabel

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span> topPadding:
Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span> visible:
((mainLayout.formLayout?.\_\_collapsed ??
<span class="keyword">true</span>) \|\| root.fullWidth) && text.length
\> 0

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span> text:
label.Primitives.MnemonicData.richTextLabel

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span> }

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span> RowLayout {

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span> id:
contentItemAndTrailingLayout

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>
Layout.fillWidth: true

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span> spacing:
parent.spacing

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span> QQC.Control {

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span> id:
contentItemWrapper

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span> leftPadding: 0

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span> rightPadding:
0

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span> topPadding: 0

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span> bottomPadding:
0

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span> spacing:
parent.spacing <span class="comment">// Ensure that
\`contentItem.parent.spacing\` works</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span> implicitWidth:
contentItem?.Layout.preferredWidth \> 0 ?
(contentItem?.Layout.preferredWidth ?? 0) : (contentItem?.implicitWidth
?? 0)

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span>
Layout.fillWidth: contentItem?.Layout.fillWidth ?? false

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span>
Layout.minimumWidth: contentItem?.Layout.minimumWidth ?? -1

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span>
Layout.maximumWidth: contentItem?.Layout.maximumWidth ?? -1

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span> contentItem:
root.contentItem

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span> }

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span> RowLayout {

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span> id:
trailingItems

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>
Layout.fillHeight: true

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span>
Layout.maximumHeight: Infinity

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span>
Layout.minimumWidth: implicitWidth

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span> visible:
children.length \> 0

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span> spacing:
parent.spacing

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span> children:
root.trailingItems

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span> }

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span> }

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span> QQC.Label {

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>
Layout.fillWidth: true

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span> font:
Platform.Theme.smallFont

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span> wrapMode:
Text.WordWrap

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span> elide:
Text.ElideRight

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span> visible:
text.length \> 0

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span> text:
root.subtitle

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span> leftPadding:

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span>
Application.layoutDirection === Qt.LeftToRight

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span> ?
(root.contentItem?.KirigamiLayouts.FormData.buddyFor?.indicator?.width
?? 0) + (root.contentItem?.KirigamiLayouts.FormData.buddyFor?.spacing ??
0)

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span> : padding

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span> rightPadding:
Application.layoutDirection === Qt.RightToLeft

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span> ?
(root.contentItem?.KirigamiLayouts.FormData.buddyFor?.indicator?.width
?? 0) + (root.contentItem?.KirigamiLayouts.FormData.buddyFor?.spacing ??
0)

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span> : padding

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span>
onLinkActivated: (link) =\> Qt.openUrlExternally(link)

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span> HoverHandler {

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span> cursorShape:
parent.hoveredLink.length \> 0 ? Qt.PointingHandCursor : Qt.ArrowCursor

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span> }

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span> }

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span> }

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span> }

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span>}

</div>

<div id="aclassFormGroup_html" class="ttc">

<div class="ttname">

[FormGroup](classFormGroup.html)

</div>

<div class="ttdoc">

The container class that identifies a container of related controls in a
form.

</div>

<div class="ttdef">

**Definition**
[cards/FormGroup.qml:12](cards_2FormGroup_8qml_source.html#l00012)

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
