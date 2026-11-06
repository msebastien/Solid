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

GlobalDrawerActionItem.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2015 Marco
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

<span id="l00007"></span><span class="lineno"> 7</span>pragma
ComponentBehavior: Bound

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="keyword">import</span> QtQuick

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
QtQuick.Controls as QQC2

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
QtQuick.Layouts

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>import
QtQuick.Templates as T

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

<span id="l00015"></span><span class="lineno"> 15</span>import
org.kde.kirigami.controls as KC

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span>QQC2.ItemDelegate {

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span> id: listItem

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span> required
property T.Action tAction

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span> required
property bool drawerCollapsed

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>
<span class="comment">// \`as\` case operator is still buggy</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span> readonly
property KC.Action kAction: tAction as KC.Action

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> readonly
property bool actionVisible: kAction?.visible ?? true

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> readonly
property bool isSeparator: kAction?.separator ?? false

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span> readonly
property bool isExpandable: kAction?.expandible ?? false

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> readonly
property bool hasChildren: kAction ? kAction.children.length \> 0 :
false

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span> readonly
property bool hasVisibleMenu: actionsMenu?.visible ?? false

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> readonly
property bool hasToolTip: kAction ? kAction.tooltip !== "" : false

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> signal
actionsMenuVisibleChanged(bool visible)

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> signal
actionTriggered

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> checked:
checkedBinding()

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> highlighted:
checked

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>
activeFocusOnTab: true

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> contentItem:
RowLayout {

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span> spacing:
Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> Primitives.Icon
{

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> id: iconItem

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> color:
listItem.tAction.icon.color

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> source:
listItem.tAction.icon.name \|\| listItem.tAction.icon.source

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span> readonly
property int size: Platform.Units.iconSizes.smallMedium

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>
Layout.minimumHeight: size

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>
Layout.maximumHeight: size

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
Layout.minimumWidth: size

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
Layout.maximumWidth: size

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span> selected:
(listItem.highlighted \|\| listItem.checked \|\| listItem.down)

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> visible: source
!== undefined && !listItem.isSeparator

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span> }

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span> QQC2.Label {

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> id: labelItem

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> visible:
!listItem.isSeparator

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> text: width \>
height \* 2 ? listItem.Primitives.MnemonicData.richTextLabel :
<span class="stringliteral">""</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>
Accessible.name: listItem.Primitives.MnemonicData.plainTextLabel

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
Layout.preferredWidth: metrics.width

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>
Layout.preferredHeight: metrics.height

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>
Layout.minimumWidth: 0

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>
<span class="comment">// Work around Qt bug where left aligned text is
not right aligned</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>
<span class="comment">// in RTL mode unless horizontalAlignment is
explicitly set.</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
<span class="comment">//
https://bugreports.qt.io/browse/QTBUG-95873</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>
horizontalAlignment: Text.AlignLeft

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> color:
(listItem.highlighted \|\| listItem.checked \|\| listItem.down) ?
Platform.Theme.highlightedTextColor : Platform.Theme.textColor

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span> elide:
Text.ElideRight

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> font:
listItem.font

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span> opacity: {

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>
<span class="keywordflow">if</span> (listItem.drawerCollapsed) {

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>
<span class="keywordflow">return</span> 0;

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (!listItem.enabled) {

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>
<span class="keywordflow">return</span> 0.75;

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>
<span class="keywordflow">return</span> 1.0;

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> }

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span> }

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span> TextMetrics {

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span> id: metrics

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span> text:
listItem.Primitives.MnemonicData.mnemonicLabel

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> font:
labelItem.font

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> }

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span> Behavior on
opacity {

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span> NumberAnimation
{

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> duration:
Platform.Units.longDuration/2

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span> easing.type:
Easing.InOutQuad

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> }

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> }

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> }

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>
Primitives.Separator {

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span> id:
separatorAction

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> visible:
listItem.isSeparator

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> }

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>
Primitives.Icon {

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span> isMask:
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
Layout.alignment: Qt.AlignVCenter

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>
Layout.leftMargin: !listItem.drawerCollapsed ? 0 : -width

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
Layout.preferredHeight: !listItem.drawerCollapsed ?
Platform.Units.iconSizes.small : Platform.Units.iconSizes.small/2

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span> opacity: 0.75

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span> selected:
listItem.checked \|\| listItem.down

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>
Layout.preferredWidth: Layout.preferredHeight

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span> source:
listItem.mirrored ?
<span class="stringliteral">"go-next-symbolic-rtl"</span> :
<span class="stringliteral">"go-next-symbolic"</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span> visible:
(!listItem.isExpandable \|\| listItem.drawerCollapsed) &&
!listItem.isSeparator && listItem.hasChildren

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span> }

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span> }

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>
Accessible.name: Primitives.MnemonicData.plainTextLabel

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>
Primitives.MnemonicData.enabled: enabled && visible

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>
Primitives.MnemonicData.controlType: Primitives.MnemonicData.MenuItem

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>
Primitives.MnemonicData.label: tAction?.text ??
<span class="stringliteral">""</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span> Shortcut {

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span> sequence:
listItem.Primitives.MnemonicData.sequence

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span> onActivated:
listItem.clicked()

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span> }

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>
<span class="keyword">property</span> ActionsMenu actionsMenu:
ActionsMenu {

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span> x:
Application.layoutDirection === Qt.RightToLeft ? -width : listItem.width

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span> actions:
listItem.kAction?.children ?? \[\]

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>
submenuComponent: ActionsMenu {}

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>
onVisibleChanged: listItem.actionsMenuVisibleChanged(visible)

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span> }

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>
<span class="comment">// TODO: animate the hide by collapse</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span> visible:
actionVisible && opacity \> 0

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span> opacity:
!listItem.drawerCollapsed \|\| iconItem.source.toString().length \> 0

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span> Behavior on
opacity {

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>
NumberAnimation {

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span> duration:
Platform.Units.longDuration / 2

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span> easing.type:
Easing.InOutQuad

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span> }

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span> }

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span> enabled:
tAction?.enabled ?? <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span> hoverEnabled:
(!isExpandable \|\| listItem.drawerCollapsed) &&
!Platform.Settings.tabletMode && !isSeparator

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>
font.pointSize: isExpandable ? Platform.Theme.defaultFont.pointSize \*
1.30 : Platform.Theme.defaultFont.pointSize

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span> height:
implicitHeight \* opacity

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span> QQC2.ToolTip {

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span> visible:
!listItem.isSeparator

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span> &&
(listItem.hasToolTip \|\| listItem.drawerCollapsed)

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span> &&
!listItem.hasVisibleMenu

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span> &&
listItem.hovered

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span> && text.length
\> 0

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span> text:
(listItem.kAction?.tooltip \|\| listItem.tAction?.text) ??
<span class="stringliteral">""</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span> delay:
Platform.Units.toolTipDelay

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span> y:
(listItem.height - height) / 2

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span> x:
Application.layoutDirection === Qt.RightToLeft ? -width : listItem.width

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span> }

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span> onClicked:
trigger()

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span>
Accessible.onPressAction: trigger()

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>
Keys.onEnterPressed: event =\> trigger()

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>
Keys.onReturnPressed: event =\> trigger()

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span> function
trigger() {

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>
tAction?.trigger();

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>
listItem.actionTriggered()

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span> checked =
Qt.binding(() =\> checkedBinding());

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span> }

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span> function
checkedBinding(): bool {

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span> return
(tAction?.checked \|\| actionsMenu?.visible) ?? false;

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span> }

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span>
Keys.onDownPressed: <span class="keyword">event</span> =\>
nextItemInFocusChain().focus = <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>
Keys.onUpPressed: <span class="keyword">event</span> =\>
nextItemInFocusChain(<span class="keyword">false</span>).focus =
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>}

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
