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

PullDownIndicator.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2023 Connor
Carney \<hello@connorcarney.com\></span>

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
QtQuick.Shapes as QQShapes

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
org.kde.kirigami.controls as KC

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
14</span><span class="comment"> \brief A pull-down to refresh indicator
that can be added to any Flickable or ScrollablePage.</span>

</div>

<div id="foldopen00015" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00015"></span><span class="lineno">
<a href="classPullDownIndicator.html" class="line">15</a></span><span class="comment">
\internal</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>Item {

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span> id: root

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>
<span class="comment">//BEGIN
properties</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \brief The flickable that this indicator
is attached to.</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
<a href="classPullDownIndicator.html#a6de3191775112089c8eb83a85c2b1c04"
class="line">23</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> If this is not set, the indicator will
search for a Flickable in its parent chain.</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> property
Flickable flickable: {

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span> let candidate =
parent

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> while
(candidate) {

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span> if (candidate
instanceof Flickable) {

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> return
candidate as Flickable

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> } else if
(candidate instanceof KC.ScrollablePage) {

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
<a href="classPullDownIndicator.html#ac25fb4635d1461a53b03cc75dc50b115"
class="line">32</a></span> return (candidate as
KC.ScrollablePage).flickable as Flickable

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> }

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> candidate =
candidate.parent

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> }

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> return null;

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
<a href="classPullDownIndicator.html#a92ce465e0dc7107322382b3ef8a54158"
class="line">37</a></span> }

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> \brief Whether to show the busy
indicator at the top of the flickable</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> This should be set to true whenever a
refresh is in progress. It should typically</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
<a href="classPullDownIndicator.html#a5dc1128be165333614099a450be1fe22"
class="line">43</a></span><span class="comment"> be set to true when
triggered() is emitted, and set to false when the refresh is</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> complete. This is not done automatically
because the refresh may be triggered</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> from outside the indicator.</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classPullDownIndicator.html#ac25fb4635d1461a53b03cc75dc50b115"
class="code hl_property">active</a>: <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
<a href="classPullDownIndicator.html#a8b847e25a6386e8ef161a930072f202a"
class="line">50</a></span><span class="comment"> \brief How far the
flickable has been pulled down, between 0 (not at all) and 1 (where a
refresh is triggered).</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span> readonly
<span class="keyword">property</span> real
<a href="classPullDownIndicator.html#a92ce465e0dc7107322382b3ef8a54158"
class="code hl_property">progress</a>:
\!<a href="classPullDownIndicator.html#a5dc1128be165333614099a450be1fe22"
class="code hl_property">refreshing</a> ?
Math.min(-Math.min(<a href="classPullDownIndicator.html#a6de3191775112089c8eb83a85c2b1c04"
class="code hl_property">flickable</a>?.verticalOvershoot ?? 0, 0) /
indicatorContainer.height, 1) : 0

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
<a href="classPullDownIndicator.html#a503733f01b21742a1cd3820c56410908"
class="line">54</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> \brief Whether the Flickable or
ScrollablePage is actively asking for a refresh</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> This should be bound to a
ScrollablePage's refreshing value.</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classPullDownIndicator.html#a5dc1128be165333614099a450be1fe22"
class="code hl_property">refreshing</a>:
<span class="keyword">false</span>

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
62</span><span class="comment"> \brief Time to wait after the flickable
has been pulled down before triggering a refresh</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> This gives the user a chance to back out
of the refresh if they release the flickable</span>

</div>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> before the refreshDelay has
elapsed.</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
<span class="keyword">property</span>
<span class="keywordtype">int</span>
<a href="classPullDownIndicator.html#a8b847e25a6386e8ef161a930072f202a"
class="code hl_property">refreshDelay</a>: 500

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> \brief emitted when the flickable is
pulled down far enough to trigger a refresh</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span> signal
<a href="classPullDownIndicator.html#a503733f01b21742a1cd3820c56410908"
class="code hl_signal">triggered</a>()

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>
<span class="comment">//END properties</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> Item {

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span> id:
indicatorContainer

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> parent:
root.flickable

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> anchors {

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> bottom: (parent
as Flickable)?.contentItem?.top

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> bottomMargin:
root.flickable.topMargin

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> }

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span> width:
root.flickable?.width

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span> height:
Platform.Units.gridUnit \* 4

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>
QQC2.BusyIndicator {

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> id:
busyIndicator

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> z: 1

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
anchors.centerIn: parent

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span> running:
root.active

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> visible:
root.active

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>
<span class="comment">// Android busywidget QQC seems to be broken at
custom sizes</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> }

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> QQShapes.Shape
{

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> id:
spinnerProgress

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span> anchors {

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> fill:
busyIndicator

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span> margins:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span> }

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> visible:
!root.active && root.progress \> 0

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>
QQShapes.ShapePath {

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> strokeWidth:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span> strokeColor:
Platform.Theme.highlightColor

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span> fillColor:
<span class="stringliteral">"transparent"</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span> PathAngleArc {

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span> centerX:
spinnerProgress.width / 2

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span> centerY:
spinnerProgress.height / 2

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span> radiusX:
spinnerProgress.width / 2 - Platform.Units.smallSpacing / 2

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span> radiusY:
spinnerProgress.height / 2 - Platform.Units.smallSpacing / 2

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span> startAngle: 0

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span> sweepAngle:
360 \* root.progress

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span> }

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span> }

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
onProgressChanged: {

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>
<span class="keywordflow">if</span> (!root.active && root.progress
\>= 1) {

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>
refreshTriggerTimer.running = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>
refreshTriggerTimer.running = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span> }

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span> }

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span> states: \[

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span> State {

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span> name:
<span class="stringliteral">"active"</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span> when:
root.active

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>
PropertyChanges {

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>
indicatorContainer.anchors.bottomMargin: root.flickable.topMargin -
indicatorContainer.height

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span> }

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>
PropertyChanges {

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>
<span class="keyword">explicit</span>: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>
<span class="comment">// this is not a loop because of explicit:true
above</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>
<span class="comment">// It adds the height of the indicator to the
topMargin of the flickable</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>
<span class="comment">// when we enter the active state; the change is
automatically reversed</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>
<span class="comment">// when returning to the base state.</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>
root.flickable.topMargin: indicatorContainer.height +
root.flickable.topMargin

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span> }

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span> }

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span> \]

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span> transitions:
\[

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span> Transition {

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span> from:
<span class="stringliteral">""</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span> to:
<span class="stringliteral">"active"</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span> enabled:
root.flickable.verticalOvershoot \>= 0

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span> reversible:
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>
NumberAnimation {

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span> target:
root.flickable

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span> properties:
<span class="stringliteral">"topMargin"</span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span> easing.type:
Easing.InOutQuad

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span> duration:
Platform.Units.longDuration

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span> }

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span> }

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span> \]

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span> Timer {

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span> id:
refreshTriggerTimer

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span> interval:
root.refreshDelay

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span> onTriggered: {

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>
<span class="keywordflow">if</span> (!root.active && root.progress
\>= 1) {

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span>
root.triggered()

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span> }

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span> }

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span> }

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>}

</div>

<div id="aclassPullDownIndicator_html_a503733f01b21742a1cd3820c56410908"
class="ttc">

<div class="ttname">

[PullDownIndicator::triggered](classPullDownIndicator.html#a503733f01b21742a1cd3820c56410908)

</div>

<div class="ttdeci">

void triggered()

</div>

<div class="ttdoc">

emitted when the flickable is pulled down far enough to trigger a
refresh

</div>

</div>

<div id="aclassPullDownIndicator_html_a5dc1128be165333614099a450be1fe22"
class="ttc">

<div class="ttname">

[PullDownIndicator::refreshing](classPullDownIndicator.html#a5dc1128be165333614099a450be1fe22)

</div>

<div class="ttdeci">

bool refreshing

</div>

<div class="ttdoc">

Whether the Flickable or ScrollablePage is actively asking for a
refresh.

</div>

<div class="ttdef">

**Definition** [PullDownIndicator.qml:43](#l00043)

</div>

</div>

<div id="aclassPullDownIndicator_html_a6de3191775112089c8eb83a85c2b1c04"
class="ttc">

<div class="ttname">

[PullDownIndicator::flickable](classPullDownIndicator.html#a6de3191775112089c8eb83a85c2b1c04)

</div>

<div class="ttdeci">

Flickable flickable

</div>

<div class="ttdoc">

The flickable that this indicator is attached to.

</div>

<div class="ttdef">

**Definition** [PullDownIndicator.qml:23](#l00023)

</div>

</div>

<div id="aclassPullDownIndicator_html_a8b847e25a6386e8ef161a930072f202a"
class="ttc">

<div class="ttname">

[PullDownIndicator::refreshDelay](classPullDownIndicator.html#a8b847e25a6386e8ef161a930072f202a)

</div>

<div class="ttdeci">

int refreshDelay

</div>

<div class="ttdoc">

Time to wait after the flickable has been pulled down before triggering
a refresh.

</div>

<div class="ttdef">

**Definition** [PullDownIndicator.qml:50](#l00050)

</div>

</div>

<div id="aclassPullDownIndicator_html_a92ce465e0dc7107322382b3ef8a54158"
class="ttc">

<div class="ttname">

[PullDownIndicator::progress](classPullDownIndicator.html#a92ce465e0dc7107322382b3ef8a54158)

</div>

<div class="ttdeci">

real progress

</div>

<div class="ttdoc">

How far the flickable has been pulled down, between 0 (not at all) and 1
(where a refresh is triggere...

</div>

<div class="ttdef">

**Definition** [PullDownIndicator.qml:37](#l00037)

</div>

</div>

<div id="aclassPullDownIndicator_html_ac25fb4635d1461a53b03cc75dc50b115"
class="ttc">

<div class="ttname">

[PullDownIndicator::active](classPullDownIndicator.html#ac25fb4635d1461a53b03cc75dc50b115)

</div>

<div class="ttdeci">

bool active

</div>

<div class="ttdoc">

Whether to show the busy indicator at the top of the flickable.

</div>

<div class="ttdef">

**Definition** [PullDownIndicator.qml:32](#l00032)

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
