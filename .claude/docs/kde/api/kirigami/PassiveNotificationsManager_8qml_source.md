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

PassiveNotificationsManager.qml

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
QtQuick.Controls as QQC2

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
QtQuick.Templates as T

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
QtQuick.Layouts

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>import
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> \brief PassiveNotificationsManager is
meant to display small, passive and inline notifications in the
app.</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> It is used to show messages of limited
importance that make sense only when</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> the user is using the application and
wouldn't be suited as a global</span>

</div>

<div id="foldopen00020" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00020"></span><span class="lineno">
<a href="classPassiveNotificationsManager.html" class="line">20</a></span><span class="comment">
system-wide notification.</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> \internal</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment">\*/</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>Item {

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> <a
href="classPassiveNotificationsManager.html#a6c1a038149bdb0a108e429be00f40d53"
class="line">24</a></span> id: root

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> readonly
property int maximumNotificationWidth: {

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> <a
href="classPassiveNotificationsManager.html#a564dbdcbe76b2aa7c894b1adc6797694"
class="line">27</a></span> if (Platform.Settings.isMobile) {

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> return
applicationWindow().width - Platform.Units.largeSpacing \* 4

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span> } else {

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> return
Math.min(Platform.Units.gridUnit \* 25, applicationWindow().width / 1.5)

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> }

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> }

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> <a
href="classPassiveNotificationsManager.html#a82afbfccd48953c247054ba00075f4d4"
class="line">33</a></span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> readonly
property int maximumNotificationCount: 4

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> function
showNotification(message, timeout, actionText, callBack) {

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> if (!message) {

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span> return;

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> }

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span> let interval =
7000;

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>
<span class="keywordflow">if</span> (timeout ===
<span class="stringliteral">"short"</span>) {

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> interval =
4000;

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (timeout ===
<span class="stringliteral">"long"</span>) {

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span> interval =
12000;

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (timeout \> 0) {

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> interval =
timeout;

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> }

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
<span class="comment">// this wrapper is necessary because of Qt casting
a function into an object</span>

</div>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
<span class="keyword">const</span> callBackWrapperObj =
callBackWrapper.createObject(listView, { callBack })

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>
<span class="comment">// set empty string & function for qml not to
complain</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
notificationsModel.append({

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> text: message,

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
actionButtonText: actionText \|\| <span class="stringliteral">""</span>,

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> closeInterval:
interval,

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
callBackWrapper: callBackWrapperObj

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> })

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>
<span class="comment">// remove the oldest notification if new
notification count would exceed 3</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
<span class="keywordflow">if</span> (notificationsModel.count ===
maximumNotificationCount) {

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>
<span class="keywordflow">if</span> ((listView.itemAtIndex(0) as
T.Control).hovered === <span class="keyword">true</span>) {

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>
hideNotification(1)

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>
hideNotification()

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> }

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> }

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> }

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
72</span><span class="comment"> \* \brief Remove a notification at
specific index. By default, index is set to 0.</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span> function
hideNotification(index = 0) {

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>
<span class="keywordflow">if</span> (index \>= 0 &&
notificationsModel.count \> index) {

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>
<span class="keyword">const</span> callBackWrapperObj =
notificationsModel.get(index).callBackWrapper

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>
<span class="keywordflow">if</span> (callBackWrapperObj) {

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>
callBackWrapperObj.destroy()

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> }

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>
notificationsModel.remove(index)

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> }

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span> }

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
<span class="comment">// we have to set height to show more than one
notification</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span> height:
Math.min(applicationWindow().height, Platform.Units.gridUnit \* 10)

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> implicitHeight:
listView.implicitHeight

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span> implicitWidth:
listView.implicitWidth

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>
Platform.Theme.inherit: <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>
Platform.Theme.colorSet: Platform.Theme.Complementary

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> ListModel {

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> id:
notificationsModel

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span> }

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span> ListView {

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span> id: listView

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span> anchors.fill:
parent

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>
anchors.bottomMargin: Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span> leftMargin:
SafeArea.margins.left

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span> rightMargin:
SafeArea.margins.right

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span> topMargin:
SafeArea.margins.top

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span> bottomMargin:
SafeArea.margins.bottom

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span> implicitWidth:
root.maximumNotificationWidth

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span> spacing:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span> model:
notificationsModel

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>
verticalLayoutDirection: ListView.BottomToTop

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>
keyNavigationEnabled: <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span> reuseItems:
<span class="keyword">false</span> <span class="comment">// do not reuse
items, otherwise delegates do not hide themselves properly</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span> focus:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span> interactive:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span> add:
Transition {

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span> id:
addAnimation

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>
ParallelAnimation {

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>
alwaysRunToEnd: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>
NumberAnimation {

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span> property:
<span class="stringliteral">"opacity"</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span> from: 0

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span> to: 1

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span> easing.type:
Easing.OutCubic

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span> }

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
NumberAnimation {

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span> property:
<span class="stringliteral">"y"</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span> from:
addAnimation.ViewTransition.destination.y - Platform.Units.gridUnit \* 3

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span> easing.type:
Easing.OutCubic

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span> }

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span> }

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span> }

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span> displaced:
Transition {

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>
ParallelAnimation {

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>
alwaysRunToEnd: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>
NumberAnimation {

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span> property:
<span class="stringliteral">"y"</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span> easing.type:
Easing.InOutCubic

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span> }

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>
NumberAnimation {

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span> property:
<span class="stringliteral">"opacity"</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span> to: 1

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span> }

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span> }

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span> }

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span> remove:
Transition {

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>
ParallelAnimation {

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>
alwaysRunToEnd: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>
NumberAnimation {

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span> property:
<span class="stringliteral">"opacity"</span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span> from: 1

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span> to: 0

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span> easing.type:
Easing.InCubic

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span> }

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>
NumberAnimation {

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span> property:
<span class="stringliteral">"y"</span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span> to:
Platform.Units.gridUnit \* 3

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span> easing.type:
Easing.InCubic

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span> }

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span> PropertyAction
{

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span> property:
<span class="stringliteral">"transformOrigin"</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span> value:
Item.Bottom

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span> }

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>
PropertyAnimation {

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span> property:
<span class="stringliteral">"scale"</span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span> from: 1

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span> to: 0

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span> easing.type:
Easing.InCubic

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span> }

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span> }

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span> }

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span> delegate:
QQC2.Control {

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span> id: delegate

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span> required
<span class="keyword">property</span>
<span class="keywordtype">int</span> index

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span> required
<span class="keyword">property</span>
<span class="keywordtype">int</span> closeInterval

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span> required
<span class="keyword">property</span>
<span class="keywordtype">string</span> text

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span> required
<span class="keyword">property</span>
<span class="keywordtype">string</span> actionButtonText

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span> required
<span class="keyword">property</span> CallBackWrapper callBackWrapper

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span>

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span> hoverEnabled:
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span>
<span class="comment">// We force the delegate to be not visible
when</span>

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span>
<span class="comment">// created, as this could cause some
flickering</span>

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span>
<span class="comment">// otherwise; instead, we rely on \`add\`
and</span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span>
<span class="comment">// \`displaced\` animations to change the
opacity.</span>

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span> opacity:
Platform.Units.longDuration \> 0 ? 0 : 1

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span>

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span>
anchors.horizontalCenter: parent ? parent.horizontalCenter : undefined

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span> width:
Math.min(implicitWidth, root.maximumNotificationWidth)

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span>
implicitHeight: {

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span>
<span class="comment">// HACK: contentItem.implicitHeight needs to be
updated manually for some reason</span>

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>
<span class="keywordtype">void</span> contentItem.implicitHeight;

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span>
<span class="keywordflow">return</span>
Math.max(implicitBackgroundHeight + topInset + bottomInset,

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>
implicitContentHeight + topPadding + bottomPadding);

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span> }

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span> z: {

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span>
<span class="keywordflow">if</span> (delegate.hovered) {

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span>
<span class="keywordflow">return</span> 2;

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (delegate.index === 0) {

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span>
<span class="keywordflow">return</span> 1;

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span>
<span class="keywordflow">return</span> 0;

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span> }

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span> }

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span>

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span> leftPadding:
Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span> rightPadding:
Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span> topPadding:
Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span> bottomPadding:
Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span>

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span> contentItem:
RowLayout {

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span> id: mainLayout

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span>
Platform.Theme.inherit: <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span>
Platform.Theme.colorSet: root.Platform.Theme.colorSet

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span>

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span> spacing:
Platform.Units.mediumSpacing

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span> TapHandler {

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span>
acceptedButtons: Qt.LeftButton

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span> onTapped:
eventPoint =\> root.hideNotification(delegate.index)

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span> }

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span> Timer {

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span> id: timer

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span> interval:
delegate.closeInterval

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span> running:
!delegate.hovered

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span> onTriggered:
root.hideNotification(delegate.index)

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span> }

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span>

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span> QQC2.Label {

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span> id: label

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span> text:
delegate.text

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span> elide:
Text.ElideRight

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span> wrapMode:
Text.Wrap

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span>
Layout.alignment: Qt.AlignVCenter

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span> }

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span> QQC2.Button {

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span> id:
actionButton

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span> text:
delegate.actionButtonText

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span> visible:
text.length \> 0

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span>
Layout.alignment: Qt.AlignVCenter

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span> onClicked: {

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span>
<span class="keyword">const</span> callBack =
delegate.callBackWrapper.callBack

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span>
root.hideNotification(delegate.index)

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span>
<span class="keywordflow">if</span> (callBack && (typeof callBack ===
<span class="stringliteral">"function"</span>)) {

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span> callBack();

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span> }

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span> }

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span> }

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span> }

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span> background:
Primitives.ShadowedRectangle {

</div>

<div class="line">

<span id="l00262"></span><span class="lineno"> 262</span>
Platform.Theme.inherit: <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00263"></span><span class="lineno"> 263</span>
Platform.Theme.colorSet: root.Platform.Theme.colorSet

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span> shadow {

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span> size:
Platform.Units.gridUnit/2

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span> color:
Qt.rgba(0, 0, 0, 0.4)

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span> yOffset: 2

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span> }

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span> radius:
Platform.Units.cornerRadius

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span> color:
Platform.Theme.backgroundColor

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span> opacity: 0.9

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span> }

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span> }

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span> }

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span> component
CallBackWrapper: QtObject {

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span>
<span class="keyword">property</span> var callBack

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span> }

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span> Component {

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span> id:
callBackWrapper

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span>
CallBackWrapper { }

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span> }

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span>}

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span>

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
