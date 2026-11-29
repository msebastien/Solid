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

templates/NavigationTabBar.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2021 Devin Lin
\<espidev@gmail.com\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment"> \* SPDX-FileCopyrightText: 2026 Akseli
Lahtinen \<akselmo@akselmo.dev\></span>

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

<span id="l00010"></span><span class="lineno"> 10</span>import QtQml

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
QtQuick.Layouts

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>import
QtQuick.Controls as QQC

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>import
QtQuick.Templates as T

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>import
org.kde.kirigami.controls as Controls

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>import
org.kde.kirigami.templates as KT

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \qmltype NavigationTabBar</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \brief Page navigation tab-bar, used as
an alternative to sidebars for 3-5 elements. A NavigationTabBar can be
both used as a footer or a header for a page. It can be combined with
secondary toolbars above (if in the footer) to provide page
actions.</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> Example usage:</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> \qml</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> import QtQuick</span>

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
30</span><span class="comment"> Kirigami.ApplicationWindow {</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> title: "Clock"</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> pageStack.initialPage: worldPage</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> Kirigami.Page {</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> id: worldPage</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> title: "World"</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> visible: false</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> Kirigami.Page {</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> id: timersPage</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> title: "Timers"</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> visible: false</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> Kirigami.Page {</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> id: stopwatchPage</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> title: "Stopwatch"</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> visible: false</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> Kirigami.Page {</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> id: alarmsPage</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> title: "Alarms"</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> visible: false</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> footer: Kirigami.NavigationTabBar
{</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> actions: \[</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> icon.name: "globe"</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> text: "World"</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> checked: worldPage.visible</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> onTriggered: {</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> if (!worldPage.visible) {</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> while (pageStack.depth \> 0) {</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> pageStack.pop();</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> pageStack.push(worldPage);</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> },</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> icon.name: "player-time"</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> text: "Timers"</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> checked: timersPage.visible</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> onTriggered: {</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> if (!timersPage.visible) {</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> while (pageStack.depth \> 0) {</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"> pageStack.pop();</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> pageStack.push(timersPage);</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> },</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> icon.name: "chronometer"</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"> text: "Stopwatch"</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> checked: stopwatchPage.visible</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> onTriggered: {</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"> if (!stopwatchPage.visible) {</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> while (pageStack.depth \> 0) {</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> pageStack.pop();</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> pageStack.push(stopwatchPage);</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"> },</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"> icon.name: "notifications"</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"> text: "Alarms"</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> checked: alarmsPage.visible</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> onTriggered: {</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> if (!alarmsPage.visible) {</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"> while (pageStack.depth \> 0) {</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"> pageStack.pop();</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"> pageStack.push(alarmsPage);</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"> \]</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment">\endqml</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"> A NavigationTabBar can also be combined
with a QtQuick SwipeView, through which swiping between Pages becomes
possible.</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"> Example usage with a SwipeView:</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"> \qml</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment">import QtQuick</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment">import QtQuick.Controls as QQC</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment">import QtQuick.Layouts</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span><span class="comment">import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="comment">Kirigami.Page {</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="comment"> title: "Clock"</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><span class="comment"> QQC.SwipeView {</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="comment"> id: swipeView</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><span class="comment"> anchors.fill: parent</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="comment"> clip: true</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"> onCurrentIndexChanged:
footer.currentIndex = currentIndex</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span><span class="comment"> Kirigami.Page {</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="comment"> id: worldPage</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"> title: "World"</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
134</span><span class="comment"> QQC.Label {</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
135</span><span class="comment"> anchors.centerIn: parent</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
136</span><span class="comment"> text: "Current Page: World"</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
139</span><span class="comment"> Kirigami.Page {</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
140</span><span class="comment"> \[...\]</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
141</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
142</span><span class="comment"> ...</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
143</span><span class="comment"> Kirigami.Page {</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
144</span><span class="comment"> id: alarmsPage</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="comment"> title: "Alarms"</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="comment"> QQC.Label {</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="comment"> anchors.centerIn: parent</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
148</span><span class="comment"> text: "Current Page: Alarms"</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
149</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
150</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno">
151</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno">
152</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno">
153</span><span class="comment"> footer: Kirigami.NavigationTabBar
{</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno">
154</span><span class="comment"> actions: \[</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno">
155</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno">
156</span><span class="comment"> icon.name: "globe"</span>

</div>

<div class="line">

<span id="l00157"></span><span class="lineno">
157</span><span class="comment"> text: "World"</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno">
158</span><span class="comment"> checked: true</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno">
159</span><span class="comment"> onTriggered: swipeView.currentIndex =
footer.currentIndex</span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno">
160</span><span class="comment"> },</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno">
161</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno">
162</span><span class="comment"> \[...\]</span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno">
163</span><span class="comment"> },</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno">
164</span><span class="comment"> ...</span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno">
165</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00166"></span><span class="lineno">
166</span><span class="comment"> icon.name: "notifications"</span>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno">
167</span><span class="comment"> text: "Alarms"</span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno">
168</span><span class="comment"> onTriggered: swipeView.currentIndex =
footer.currentIndex</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno">
169</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno">
170</span><span class="comment"> \]</span>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno">
171</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno">
172</span><span class="comment">}</span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno">
173</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno">
174</span><span class="comment"> \endqml</span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno">
175</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno">
176</span><span class="comment"> \sa NavigationTabButton</span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno">
177</span><span class="comment"> \since 5.87</span>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno">
178</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span>QQC.ToolBar {

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span> id: root

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno">
183</span><span class="comment">//BEGIN
properties</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno">
<a href="classNavigationTabBar.html#a34c3b8823075b33d0707539bcf54fedc"
class="line">184</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00185"></span><span class="lineno">
185</span><span class="comment"> \qmlproperty list\<Action\>
actions</span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno">
186</span><span class="comment"> \brief This property holds the list of
actions to be displayed in the toolbar.</span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno">
187</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00188"></span><span class="lineno">
188</span><span class="comment"> If the \c checked attribute in the
action is set to \c true, the tab will be highlighted/selected.</span>

</div>

<div class="line">

<span id="l00189"></span><span class="lineno">
189</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span> property
list\<T.Action\>
<a href="classNavigationTabBar.html#a34c3b8823075b33d0707539bcf54fedc"
class="code hl_property">actions</a>

</div>

<div class="line">

<span id="l00191"></span><span class="lineno">
191</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00192"></span><span class="lineno">
192</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno">
<a href="classNavigationTabBar.html#a2a1b35432c346e17c72956e2edb66841"
class="line">193</a></span><span class="comment"> \qmlproperty
list\<Action\> visibleActions</span>

</div>

<div class="line">

<span id="l00194"></span><span class="lineno">
194</span><span class="comment"> \brief This property holds a subset of
visible actions of the list of actions.</span>

</div>

<div class="line">

<span id="l00195"></span><span class="lineno">
195</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00196"></span><span class="lineno">
196</span><span class="comment"> An action is considered visible if it
is either a Kirigami.Action with</span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno">
197</span><span class="comment"> \c visible property set to true, or it
is a plain QQC.Action.</span>

</div>

<div class="line">

<span id="l00198"></span><span class="lineno">
<a href="classNavigationTabBar.html#ad9dd99f2ab8a65fd1036593e7ab24d2f"
class="line">198</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span> readonly
<span class="keyword">property</span> list\<T.Action\>
<a href="classNavigationTabBar.html#a2a1b35432c346e17c72956e2edb66841"
class="code hl_property">visibleActions</a>:
<a href="classNavigationTabBar.html#a34c3b8823075b33d0707539bcf54fedc"
class="code hl_property">actions</a>

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>
<span class="comment">// Note: instanceof check implies \`!==
null\`</span>

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span> .filter(action
=\> action instanceof Controls.Action

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span> ?
action.visible

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span> : action !==
null

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span> )

</div>

<div class="line">

<span id="l00205"></span><span class="lineno">
<a href="classNavigationTabBar.html#a02486b8e5bbe11cad30f71461fdd563a"
class="line">205</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00206"></span><span class="lineno">
206</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00207"></span><span class="lineno">
207</span><span class="comment"> \brief The property holds the maximum
width of the toolbar actions, before margins are added.</span>

</div>

<div class="line">

<span id="l00208"></span><span class="lineno">
208</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span>
<span class="keyword">property</span> real
<a href="classNavigationTabBar.html#ad9dd99f2ab8a65fd1036593e7ab24d2f"
class="code hl_property">maximumContentWidth</a>: {

</div>

<div class="line">

<span id="l00210"></span><span class="lineno">
<a href="classNavigationTabBar.html#aa2b3f408f3e927d261f6e0a84f77d3a6"
class="line">210</a></span> <span class="keyword">const</span>
minDelegateWidth = Platform.Units.gridUnit \* 5;

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span>
<span class="comment">// Always have at least the width of 5 items, so
that small amounts of actions look natural.</span>

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span>
<span class="keywordflow">return</span> minDelegateWidth \*
Math.max(<a href="classNavigationTabBar.html#a2a1b35432c346e17c72956e2edb66841"
class="code hl_property">visibleActions</a>.length, 5);

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span> }

</div>

<div class="line">

<span id="l00214"></span><span class="lineno">
214</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00215"></span><span class="lineno">
215</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00216"></span><span class="lineno">
<a href="classNavigationTabBar.html#a3f6d059e7c4eb967ef1b7f5d356e9a2f"
class="line">216</a></span><span class="comment"> \brief This property
holds the index of currently checked tab.</span>

</div>

<div class="line">

<span id="l00217"></span><span class="lineno">
217</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00218"></span><span class="lineno">
218</span><span class="comment"> If the index set is out of bounds, or
the triggered signal did not change any checked property of an action,
the index</span>

</div>

<div class="line">

<span id="l00219"></span><span class="lineno">
219</span><span class="comment"> will remain the same.</span>

</div>

<div class="line">

<span id="l00220"></span><span class="lineno">
220</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>
<span class="keyword">property</span>
<span class="keywordtype">int</span>
<a href="classNavigationTabBar.html#a02486b8e5bbe11cad30f71461fdd563a"
class="code hl_property">currentIndex</a>:
<a href="classNavigationTabBar.html#a3f6d059e7c4eb967ef1b7f5d356e9a2f"
class="code hl_property">tabGroup</a>.checkedButton &&
<a href="classNavigationTabBar.html#a3f6d059e7c4eb967ef1b7f5d356e9a2f"
class="code hl_property">tabGroup</a>.buttons.length \> 0 ?
(<a href="classNavigationTabBar.html#a3f6d059e7c4eb967ef1b7f5d356e9a2f"
class="code hl_property">tabGroup</a>.checkedButton as
<a href="classNavigationTabButton.html"
class="code hl_class">NavigationTabButton</a>).tabIndex : -1

</div>

<div class="line">

<span id="l00222"></span><span class="lineno">
<a href="classNavigationTabBar.html#a2c3a4c5a8de7ac82c28849be7a17b9a4"
class="line">222</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00223"></span><span class="lineno">
223</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00224"></span><span class="lineno">
224</span><span class="comment"> \brief This property holds the number
of tab buttons.</span>

</div>

<div class="line">

<span id="l00225"></span><span class="lineno">
225</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span> readonly
property int
<a href="classNavigationTabBar.html#aa2b3f408f3e927d261f6e0a84f77d3a6"
class="code hl_property">count</a>:
<a href="classNavigationTabBar.html#a3f6d059e7c4eb967ef1b7f5d356e9a2f"
class="code hl_property">tabGroup</a>.buttons.length

</div>

<div class="line">

<span id="l00227"></span><span class="lineno">
227</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00228"></span><span class="lineno">
<a href="classNavigationTabBar.html#afb37f8561460052c3ce8f0c87362376d"
class="line">228</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00229"></span><span class="lineno">
229</span><span class="comment"> \qmlproperty ButtonGroup
tabGroup</span>

</div>

<div class="line">

<span id="l00230"></span><span class="lineno">
230</span><span class="comment"> \brief This property holds the
ButtonGroup used to manage the tabs.</span>

</div>

<div class="line">

<span id="l00231"></span><span class="lineno">
231</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span> readonly
property T.ButtonGroup
<a href="classNavigationTabBar.html#a3f6d059e7c4eb967ef1b7f5d356e9a2f"
class="code hl_property">tabGroup</a>:
<a href="classNavigationTabBar.html#a3f6d059e7c4eb967ef1b7f5d356e9a2f"
class="code hl_property">tabGroup</a>

</div>

<div class="line">

<span id="l00233"></span><span class="lineno">
233</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00234"></span><span class="lineno">
234</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00235"></span><span class="lineno">
235</span><span class="comment"> \brief This property holds the
calculated width that buttons on the tab bar use.</span>

</div>

<div class="line">

<span id="l00236"></span><span class="lineno">
236</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00237"></span><span class="lineno">
237</span><span class="comment"> \since 5.102</span>

</div>

<div class="line">

<span id="l00238"></span><span class="lineno">
238</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span> property real
<a href="classNavigationTabBar.html#a2c3a4c5a8de7ac82c28849be7a17b9a4"
class="code hl_property">buttonWidth</a>: {

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span>
<span class="comment">// Counting buttons because Repeaters can be
counted among visibleChildren</span>

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span> let
visibleButtonCount = 0;

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span>
<span class="keyword">const</span> minWidth = contentItem.height \*
0.75;

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
visibleChild of contentItem.visibleChildren) {

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span>
<span class="keywordflow">if</span> (contentItem.width /
visibleButtonCount \>= minWidth && <span class="comment">// make buttons
go off the screen if there is physically no room for them</span>

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span> visibleChild
instanceof T.AbstractButton) { <span class="comment">// Checking for
AbstractButtons because any AbstractButton can act as a tab</span>

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>
++visibleButtonCount;

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span> }

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span> }

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span>

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span>
<span class="keywordflow">if</span> (visibleButtonCount == 0) {

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span>
<span class="keywordflow">return</span> 0;

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span> }

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span>

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span>
<span class="keywordflow">return</span> Math.round(contentItem.width /
visibleButtonCount);

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span> }

</div>

<div class="line">

<span id="l00256"></span><span class="lineno">
256</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00257"></span><span class="lineno">
257</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00258"></span><span class="lineno">
258</span><span class="comment"> \\ \*brief Property for the delegate
component that will be instantiated inside tab bar.</span>

</div>

<div class="line">

<span id="l00259"></span><span class="lineno">
259</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00260"></span><span class="lineno">
260</span><span class="comment"> \since 6.23</span>

</div>

<div class="line">

<span id="l00261"></span><span class="lineno">
261</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00262"></span><span class="lineno"> 262</span>
<span class="keyword">property</span> Component delegate:
Controls.NavigationTabButton {

</div>

<div class="line">

<span id="l00263"></span><span class="lineno"> 263</span> id: delegate

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span>

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span> required
<span class="keyword">property</span> T.Action modelData

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span>

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span> parent:
root.contentItem

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span> action:
modelData

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span>
<span class="comment">// Workaround setting the action when checkable is
not explicitly set making tabs uncheckable</span>

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span>
onActionChanged: action.checkable = <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span>

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span>
Layout.minimumWidth: root.buttonWidth

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span>
Layout.maximumWidth: root.buttonWidth

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span>
Layout.fillHeight: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span> }

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span>

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span> contentWidth:
root.maximumContentWidth

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span>

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span> position: {

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span>
<span class="keywordflow">if</span>
(QQC.ApplicationWindow.window?.footer === root) {

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span>
<span class="keywordflow">return</span> QQC.ToolBar.Footer

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (parent?.footer === root) {

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span>
<span class="keywordflow">return</span> QQC.ToolBar.Footer

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (parent?.parent?.footer === parent)
{

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span>
<span class="keywordflow">return</span> QQC.ToolBar.Footer

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00287"></span><span class="lineno"> 287</span>
<span class="keywordflow">return</span> QQC.ToolBar.Header

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span> }

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> 289</span> }

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span>

</div>

<div class="line">

<span id="l00291"></span><span class="lineno"> 291</span> contentItem:
RowLayout {

</div>

<div class="line">

<span id="l00292"></span><span class="lineno"> 292</span> id: rowLayout

</div>

<div class="line">

<span id="l00293"></span><span class="lineno"> 293</span> spacing:
root.spacing

</div>

<div class="line">

<span id="l00294"></span><span class="lineno"> 294</span> }

</div>

<div class="line">

<span id="l00295"></span><span class="lineno">
295</span><span class="comment">//END properties</span>

</div>

<div class="line">

<span id="l00296"></span><span class="lineno"> 296</span>

</div>

<div class="line">

<span id="l00297"></span><span class="lineno"> 297</span>
onCurrentIndexChanged: {

</div>

<div class="line">

<span id="l00298"></span><span class="lineno"> 298</span>
<span class="keywordflow">if</span> (currentIndex === -1) {

</div>

<div class="line">

<span id="l00299"></span><span class="lineno"> 299</span>
<span class="keywordflow">if</span> (tabGroup.checkState !==
Qt.Unchecked) {

</div>

<div class="line">

<span id="l00300"></span><span class="lineno"> 300</span>
tabGroup.checkState = Qt.Unchecked;

</div>

<div class="line">

<span id="l00301"></span><span class="lineno"> 301</span> }

</div>

<div class="line">

<span id="l00302"></span><span class="lineno"> 302</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> 303</span> }

</div>

<div class="line">

<span id="l00304"></span><span class="lineno"> 304</span>
<span class="keywordflow">if</span> (!tabGroup.checkedButton \|\|
(tabGroup.checkedButton as KT.NavigationTabButton).tabIndex !==
currentIndex) {

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span>
<span class="keyword">const</span> buttonForCurrentIndex =
tabGroup.buttons\[currentIndex\]

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span>
<span class="keywordflow">if</span> (buttonForCurrentIndex.action) {

</div>

<div class="line">

<span id="l00307"></span><span class="lineno"> 307</span>
<span class="comment">// trigger also toggles and causes clicked() to be
emitted</span>

</div>

<div class="line">

<span id="l00308"></span><span class="lineno"> 308</span>
buttonForCurrentIndex.action.trigger();

</div>

<div class="line">

<span id="l00309"></span><span class="lineno"> 309</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00310"></span><span class="lineno"> 310</span>
<span class="comment">// toggle() does not trigger the action,</span>

</div>

<div class="line">

<span id="l00311"></span><span class="lineno"> 311</span>
<span class="comment">// so don't use it if you want to use an
action.</span>

</div>

<div class="line">

<span id="l00312"></span><span class="lineno"> 312</span>
<span class="comment">// It also doesn't cause clicked() to be
emitted.</span>

</div>

<div class="line">

<span id="l00313"></span><span class="lineno"> 313</span>
buttonForCurrentIndex.toggle();

</div>

<div class="line">

<span id="l00314"></span><span class="lineno"> 314</span> }

</div>

<div class="line">

<span id="l00315"></span><span class="lineno"> 315</span> }

</div>

<div class="line">

<span id="l00316"></span><span class="lineno"> 316</span> }

</div>

<div class="line">

<span id="l00317"></span><span class="lineno"> 317</span>

</div>

<div class="line">

<span id="l00318"></span><span class="lineno"> 318</span>
<span class="comment">// Used to manage which tab is checked and change
the currentIndex</span>

</div>

<div class="line">

<span id="l00319"></span><span class="lineno"> 319</span> T.ButtonGroup
{

</div>

<div class="line">

<span id="l00320"></span><span class="lineno"> 320</span> id: tabGroup

</div>

<div class="line">

<span id="l00321"></span><span class="lineno"> 321</span> exclusive:
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00322"></span><span class="lineno"> 322</span> buttons:
root.contentItem.children.filter((child) =\> child !== instantiator)

</div>

<div class="line">

<span id="l00323"></span><span class="lineno"> 323</span>

</div>

<div class="line">

<span id="l00324"></span><span class="lineno"> 324</span>
onCheckedButtonChanged: {

</div>

<div class="line">

<span id="l00325"></span><span class="lineno"> 325</span>
<span class="keywordflow">if</span> (!checkedButton) {

</div>

<div class="line">

<span id="l00326"></span><span class="lineno"> 326</span>
<span class="keywordflow">return</span>

</div>

<div class="line">

<span id="l00327"></span><span class="lineno"> 327</span> }

</div>

<div class="line">

<span id="l00328"></span><span class="lineno"> 328</span>
<span class="keywordflow">if</span> (root.currentIndex !==
(checkedButton as KT.NavigationTabButton).tabIndex) {

</div>

<div class="line">

<span id="l00329"></span><span class="lineno"> 329</span>
root.currentIndex = (checkedButton as KT.NavigationTabButton).tabIndex;

</div>

<div class="line">

<span id="l00330"></span><span class="lineno"> 330</span> }

</div>

<div class="line">

<span id="l00331"></span><span class="lineno"> 331</span> }

</div>

<div class="line">

<span id="l00332"></span><span class="lineno"> 332</span> }

</div>

<div class="line">

<span id="l00333"></span><span class="lineno"> 333</span>

</div>

<div class="line">

<span id="l00334"></span><span class="lineno"> 334</span> function
nextTab() {

</div>

<div class="line">

<span id="l00335"></span><span class="lineno"> 335</span>
<span class="keywordflow">if</span> (root.currentIndex \<
root.count - 1) {

</div>

<div class="line">

<span id="l00336"></span><span class="lineno"> 336</span>
root.currentIndex += 1;

</div>

<div class="line">

<span id="l00337"></span><span class="lineno"> 337</span> }

</div>

<div class="line">

<span id="l00338"></span><span class="lineno"> 338</span> }

</div>

<div class="line">

<span id="l00339"></span><span class="lineno"> 339</span>

</div>

<div class="line">

<span id="l00340"></span><span class="lineno"> 340</span> function
previousTab() {

</div>

<div class="line">

<span id="l00341"></span><span class="lineno"> 341</span>
<span class="keywordflow">if</span> (root.currentIndex \> 0) {

</div>

<div class="line">

<span id="l00342"></span><span class="lineno"> 342</span>
root.currentIndex -= 1;

</div>

<div class="line">

<span id="l00343"></span><span class="lineno"> 343</span> }

</div>

<div class="line">

<span id="l00344"></span><span class="lineno"> 344</span> }

</div>

<div class="line">

<span id="l00345"></span><span class="lineno"> 345</span>

</div>

<div class="line">

<span id="l00346"></span><span class="lineno"> 346</span> Shortcut {

</div>

<div class="line">

<span id="l00347"></span><span class="lineno"> 347</span> sequences: \[

</div>

<div class="line">

<span id="l00348"></span><span class="lineno"> 348</span>
<span class="stringliteral">"Ctrl+PgDown"</span>,

</div>

<div class="line">

<span id="l00349"></span><span class="lineno"> 349</span>
<span class="stringliteral">"Ctrl+\]"</span>,

</div>

<div class="line">

<span id="l00350"></span><span class="lineno"> 350</span>
<span class="stringliteral">"Ctrl+Tab"</span>

</div>

<div class="line">

<span id="l00351"></span><span class="lineno"> 351</span> \]

</div>

<div class="line">

<span id="l00352"></span><span class="lineno"> 352</span> onActivated:
root.nextTab()

</div>

<div class="line">

<span id="l00353"></span><span class="lineno"> 353</span> }

</div>

<div class="line">

<span id="l00354"></span><span class="lineno"> 354</span>

</div>

<div class="line">

<span id="l00355"></span><span class="lineno"> 355</span> Shortcut {

</div>

<div class="line">

<span id="l00356"></span><span class="lineno"> 356</span> sequences: \[

</div>

<div class="line">

<span id="l00357"></span><span class="lineno"> 357</span>
<span class="stringliteral">"Ctrl+PgUp"</span>,

</div>

<div class="line">

<span id="l00358"></span><span class="lineno"> 358</span>
<span class="stringliteral">"Ctrl+\["</span>,

</div>

<div class="line">

<span id="l00359"></span><span class="lineno"> 359</span>
<span class="stringliteral">"Ctrl+Shift+Tab"</span>

</div>

<div class="line">

<span id="l00360"></span><span class="lineno"> 360</span> \]

</div>

<div class="line">

<span id="l00361"></span><span class="lineno"> 361</span> onActivated:
root.previousTab()

</div>

<div class="line">

<span id="l00362"></span><span class="lineno"> 362</span> }

</div>

<div class="line">

<span id="l00363"></span><span class="lineno"> 363</span>

</div>

<div class="line">

<span id="l00364"></span><span class="lineno"> 364</span>
<a href="classWheelHandler.html" class="code hl_class">WheelHandler</a>
{

</div>

<div class="line">

<span id="l00365"></span><span class="lineno"> 365</span> orientation:
Qt.Vertical \| Qt.Horizontal

</div>

<div class="line">

<span id="l00366"></span><span class="lineno"> 366</span>
<span class="keyword">property</span>
<span class="keywordtype">int</span> wheelDelta: 0

</div>

<div class="line">

<span id="l00367"></span><span class="lineno"> 367</span>
acceptedButtons: Qt.NoButton

</div>

<div class="line">

<span id="l00368"></span><span class="lineno"> 368</span>
acceptedDevices: PointerDevice.Mouse \| PointerDevice.TouchPad

</div>

<div class="line">

<span id="l00369"></span><span class="lineno"> 369</span> onWheel: wheel
=\> {

</div>

<div class="line">

<span id="l00370"></span><span class="lineno"> 370</span> wheelDelta +=
wheel.angleDelta.y \|\| wheel.angleDelta.x;

</div>

<div class="line">

<span id="l00371"></span><span class="lineno"> 371</span>
<span class="comment">// magic number 120 for common "one click"</span>

</div>

<div class="line">

<span id="l00372"></span><span class="lineno"> 372</span>
<span class="comment">// See:
https://doc.qt.io/qt-6/qml-qtquick-wheelevent.html#angleDelta-prop</span>

</div>

<div class="line">

<span id="l00373"></span><span class="lineno"> 373</span>
<span class="keywordflow">while</span> (wheelDelta \>= 120) {

</div>

<div class="line">

<span id="l00374"></span><span class="lineno"> 374</span> wheelDelta -=
120;

</div>

<div class="line">

<span id="l00375"></span><span class="lineno"> 375</span>
root.previousTab();

</div>

<div class="line">

<span id="l00376"></span><span class="lineno"> 376</span> }

</div>

<div class="line">

<span id="l00377"></span><span class="lineno"> 377</span>
<span class="keywordflow">while</span> (wheelDelta \<= -120) {

</div>

<div class="line">

<span id="l00378"></span><span class="lineno"> 378</span> wheelDelta +=
120;

</div>

<div class="line">

<span id="l00379"></span><span class="lineno"> 379</span>
root.nextTab();

</div>

<div class="line">

<span id="l00380"></span><span class="lineno"> 380</span> }

</div>

<div class="line">

<span id="l00381"></span><span class="lineno"> 381</span> }

</div>

<div class="line">

<span id="l00382"></span><span class="lineno"> 382</span> }

</div>

<div class="line">

<span id="l00383"></span><span class="lineno"> 383</span>

</div>

<div class="line">

<span id="l00384"></span><span class="lineno"> 384</span>
<span class="comment">// Using a Repeater here because Instantiator was
causing issues:</span>

</div>

<div class="line">

<span id="l00385"></span><span class="lineno"> 385</span>
<span class="comment">// NavigationTabButtons that were supposed to be
destroyed were still</span>

</div>

<div class="line">

<span id="l00386"></span><span class="lineno"> 386</span>
<span class="comment">// registered as buttons in tabGroup.</span>

</div>

<div class="line">

<span id="l00387"></span><span class="lineno"> 387</span>
<span class="comment">// NOTE: This will make Repeater show up as child
through visibleChildren</span>

</div>

<div class="line">

<span id="l00388"></span><span class="lineno"> 388</span> Repeater {

</div>

<div class="line">

<span id="l00389"></span><span class="lineno"> 389</span> id:
instantiator

</div>

<div class="line">

<span id="l00390"></span><span class="lineno"> 390</span> model:
root.visibleActions

</div>

<div class="line">

<span id="l00391"></span><span class="lineno"> 391</span> delegate:
root.delegate

</div>

<div class="line">

<span id="l00392"></span><span class="lineno"> 392</span> }

</div>

<div class="line">

<span id="l00393"></span><span class="lineno"> 393</span>}

</div>

<div id="aclassNavigationTabBar_html_a02486b8e5bbe11cad30f71461fdd563a"
class="ttc">

<div class="ttname">

[NavigationTabBar::currentIndex](classNavigationTabBar.html#a02486b8e5bbe11cad30f71461fdd563a)

</div>

<div class="ttdeci">

int currentIndex

</div>

<div class="ttdoc">

This property holds the index of currently checked tab.

</div>

<div class="ttdef">

**Definition** [templates/NavigationTabBar.qml:205](#l00205)

</div>

</div>

<div id="aclassNavigationTabBar_html_a2a1b35432c346e17c72956e2edb66841"
class="ttc">

<div class="ttname">

[NavigationTabBar::visibleActions](classNavigationTabBar.html#a2a1b35432c346e17c72956e2edb66841)

</div>

<div class="ttdeci">

listTAction visibleActions

</div>

<div class="ttdoc">

This property holds a subset of visible actions of the list of actions.

</div>

<div class="ttdef">

**Definition** [templates/NavigationTabBar.qml:193](#l00193)

</div>

</div>

<div id="aclassNavigationTabBar_html_a2c3a4c5a8de7ac82c28849be7a17b9a4"
class="ttc">

<div class="ttname">

[NavigationTabBar::buttonWidth](classNavigationTabBar.html#a2c3a4c5a8de7ac82c28849be7a17b9a4)

</div>

<div class="ttdeci">

real buttonWidth

</div>

<div class="ttdoc">

This property holds the calculated width that buttons on the tab bar
use.

</div>

<div class="ttdef">

**Definition** [templates/NavigationTabBar.qml:222](#l00222)

</div>

</div>

<div id="aclassNavigationTabBar_html_a34c3b8823075b33d0707539bcf54fedc"
class="ttc">

<div class="ttname">

[NavigationTabBar::actions](classNavigationTabBar.html#a34c3b8823075b33d0707539bcf54fedc)

</div>

<div class="ttdeci">

listTAction actions

</div>

<div class="ttdoc">

This property holds the list of actions to be displayed in the toolbar.

</div>

<div class="ttdef">

**Definition** [templates/NavigationTabBar.qml:184](#l00184)

</div>

</div>

<div id="aclassNavigationTabBar_html_a3f6d059e7c4eb967ef1b7f5d356e9a2f"
class="ttc">

<div class="ttname">

[NavigationTabBar::tabGroup](classNavigationTabBar.html#a3f6d059e7c4eb967ef1b7f5d356e9a2f)

</div>

<div class="ttdeci">

TButtonGroup tabGroup

</div>

<div class="ttdoc">

This property holds the ButtonGroup used to manage the tabs.

</div>

<div class="ttdef">

**Definition** [templates/NavigationTabBar.qml:216](#l00216)

</div>

</div>

<div id="aclassNavigationTabBar_html_aa2b3f408f3e927d261f6e0a84f77d3a6"
class="ttc">

<div class="ttname">

[NavigationTabBar::count](classNavigationTabBar.html#aa2b3f408f3e927d261f6e0a84f77d3a6)

</div>

<div class="ttdeci">

int count

</div>

<div class="ttdoc">

This property holds the number of tab buttons.

</div>

<div class="ttdef">

**Definition** [templates/NavigationTabBar.qml:210](#l00210)

</div>

</div>

<div id="aclassNavigationTabBar_html_ad9dd99f2ab8a65fd1036593e7ab24d2f"
class="ttc">

<div class="ttname">

[NavigationTabBar::maximumContentWidth](classNavigationTabBar.html#ad9dd99f2ab8a65fd1036593e7ab24d2f)

</div>

<div class="ttdeci">

real maximumContentWidth

</div>

<div class="ttdoc">

The property holds the maximum width of the toolbar actions, before
margins are added.

</div>

<div class="ttdef">

**Definition** [templates/NavigationTabBar.qml:198](#l00198)

</div>

</div>

<div id="aclassNavigationTabButton_html" class="ttc">

<div class="ttname">

[NavigationTabButton](classNavigationTabButton.html)

</div>

<div class="ttdoc">

Navigation buttons to be used for the NavigationTabBar component.

</div>

<div class="ttdef">

**Definition**
[controls/NavigationTabButton.qml:12](controls_2NavigationTabButton_8qml_source.html#l00012)

</div>

</div>

<div id="aclassWheelHandler_html" class="ttc">

<div class="ttname">

[WheelHandler](classWheelHandler.html)

</div>

<div class="ttdoc">

Handles scrolling for a Flickable and 2 attached ScrollBars.

</div>

<div class="ttdef">

**Definition** [wheelhandler.h:191](wheelhandler_8h_source.html#l00190)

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
