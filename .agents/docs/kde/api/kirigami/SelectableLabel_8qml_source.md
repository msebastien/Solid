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

SelectableLabel.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2022 Fushan
Wen \<qydwhotmail@gmail.com\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment"> \* SPDX-FileCopyrightText: 2023 ivan
tkachenko \<me@ratijas.tk\></span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="comment"> \* SPDX-FileCopyrightText: 2024 Akseli
Lahtinen \<akselmo@akselmo.dev\></span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno">
5</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00006"></span><span class="lineno">
6</span><span class="comment"> \* SPDX-License-Identifier:
LGPL-2.0-or-later</span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno">
7</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>pragma
ComponentBehavior: Bound

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="keyword">import</span> QtQuick

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>import
QtQuick.Controls as QQC2

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>import
QtQuick.Templates as T

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \qmltype SelectableLabel</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \brief This is a label which supports
text selection.</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> The label uses TextEdit component, which
is wrapped inside a Control component.</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> Example usage:</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> \code</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> Kirigami.SelectableLabel {</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> text: "Label"</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> \endcode</span>

</div>

<div id="foldopen00031" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00031"></span><span class="lineno">
<a href="classSelectableLabel.html" class="line">31</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> \sa
https://bugreports.qt.io/browse/QTBUG-14077</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> \since 5.95</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>QQC2.Control {

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> id: root

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
<span class="comment">//TODO KF7: Cleanup from unnecessary properties we
dont need to expose for a label</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>
activeFocusOnTab: false

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span> padding:
undefined

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> topPadding:
undefined

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> leftPadding:
undefined

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> rightPadding:
undefined

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> bottomPadding:
undefined

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
Accessible.name: textEdit.text

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>
Accessible.role: Accessible.StaticText

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>
Accessible.selectableText: true

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
Accessible.editable: false

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> property alias
readOnly: textEdit.readOnly

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> property alias
selectByMouse: textEdit.selectByMouse

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span> property alias
color: textEdit.color

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> property alias
selectedTextColor: textEdit.selectedTextColor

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
69</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> property alias
selectionColor: textEdit.selectionColor

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span> property alias
text: textEdit.text

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> property alias
baseUrl: textEdit.baseUrl

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span> property var
cursorShape

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> property alias
horizontalAlignment: textEdit.horizontalAlignment

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> property alias
verticalAlignment: textEdit.verticalAlignment

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> property alias
textFormat: textEdit.textFormat

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span> property alias
wrapMode: textEdit.wrapMode

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span> property alias
activeFocusOnPress: textEdit.activeFocusOnPress

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span> property alias
cursorDelegate: textEdit.cursorDelegate

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span> property alias
cursorPosition: textEdit.cursorPosition

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span> property alias
cursorVisible: textEdit.cursorVisible

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span> property alias
inputMethodHints: textEdit.inputMethodHints

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
<a href="classSelectableLabel.html#a2396b90ae8c3b66fb3ecf1be56b99d45"
class="line">119</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span> property alias
mouseSelectionMode: textEdit.mouseSelectionMode

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
<a href="classSelectableLabel.html#acdaa8bacfa66cad098e5d5c7570a6af8"
class="line">123</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span> property alias
overwriteMode: textEdit.overwriteMode

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
<a href="classSelectableLabel.html#a2bc7f07e73541f5e20e8a467db798387"
class="line">127</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span> property alias
persistentSelection: textEdit.persistentSelection

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
<a href="classSelectableLabel.html#af140c67e004808370192c921816ea458"
class="line">131</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span> property alias
renderType: textEdit.renderType

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
<a href="classSelectableLabel.html#a148dad19338114737334074aee6a5784"
class="line">135</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
136</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span> property alias
selectByKeyboard: textEdit.selectByKeyboard

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
<a href="classSelectableLabel.html#a55e8388062c66643210d27c644c43e94"
class="line">139</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
140</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
141</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span> property alias
tabStopDistance: textEdit.tabStopDistance

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
<a href="classSelectableLabel.html#a85dddee70218b85482ee462b31d8891f"
class="line">143</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
144</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span> property alias
textMargin: textEdit.textMargin

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
<a href="classSelectableLabel.html#a5311f4afc7ad6ed0d1a399c0e3c2eb00"
class="line">147</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
148</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
149</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span> readonly
property alias canPaste: textEdit.canPaste

</div>

<div class="line">

<span id="l00151"></span><span class="lineno">
<a href="classSelectableLabel.html#a3760f4bbb96b98733cafed6e964ecef8"
class="line">151</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno">
152</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno">
153</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span> readonly
property alias canRedo: textEdit.canRedo

</div>

<div class="line">

<span id="l00155"></span><span class="lineno">
<a href="classSelectableLabel.html#a7bf1f561625cdcc9ad5af03adfd99505"
class="line">155</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno">
156</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00157"></span><span class="lineno">
157</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span> readonly
property alias canUndo: textEdit.canUndo

</div>

<div class="line">

<span id="l00159"></span><span class="lineno">
<a href="classSelectableLabel.html#aacccfa8bd35a0e02873c46d80e83989c"
class="line">159</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno">
160</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno">
161</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span> readonly
property alias inputMethodComposing: textEdit.inputMethodComposing

</div>

<div class="line">

<span id="l00163"></span><span class="lineno">
<a href="classSelectableLabel.html#a34cbc664f7a61638d63af317be8a02f2"
class="line">163</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno">
164</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno">
165</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span> readonly
property alias length: textEdit.length

</div>

<div class="line">

<span id="l00167"></span><span class="lineno">
<a href="classSelectableLabel.html#a69dea18e73fe61f36d221cf89589fd26"
class="line">167</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno">
168</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno">
169</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span> readonly
property alias lineCount: textEdit.lineCount

</div>

<div class="line">

<span id="l00171"></span><span class="lineno">
<a href="classSelectableLabel.html#a532d75503df70c7f1213fe2f4d1b008c"
class="line">171</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno">
172</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno">
173</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span> readonly
property alias selectionEnd: textEdit.selectionEnd

</div>

<div class="line">

<span id="l00175"></span><span class="lineno">
<a href="classSelectableLabel.html#aac65668f09ec2e8168fad01c99cafcaa"
class="line">175</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno">
176</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno">
177</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span> readonly
property alias selectionStart: textEdit.selectionStart

</div>

<div class="line">

<span id="l00179"></span><span class="lineno">
<a href="classSelectableLabel.html#a52e2efc19ee6d4ec0479beb7346b7d33"
class="line">179</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno">
180</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno">
181</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span> readonly
property alias contentHeight: textEdit.contentHeight

</div>

<div class="line">

<span id="l00183"></span><span class="lineno">
<a href="classSelectableLabel.html#a72b620b1a8950dcd4e4aded8778a923c"
class="line">183</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno">
184</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00185"></span><span class="lineno">
185</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span> readonly
property alias contentWidth: textEdit.contentWidth

</div>

<div class="line">

<span id="l00187"></span><span class="lineno">
187</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00188"></span><span class="lineno">
188</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00189"></span><span class="lineno">
189</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span> readonly
property alias hoveredLink: textEdit.hoveredLink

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
193</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span> readonly
property alias preeditText: textEdit.preeditText

</div>

<div class="line">

<span id="l00195"></span><span class="lineno">
195</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00196"></span><span class="lineno">
196</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno">
197</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span> readonly
property alias selectedText: textEdit.selectedText

</div>

<div class="line">

<span id="l00199"></span><span class="lineno">
199</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00200"></span><span class="lineno">
200</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00201"></span><span class="lineno">
201</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span> readonly
property alias cursorRectangle: textEdit.cursorRectangle

</div>

<div class="line">

<span id="l00203"></span><span class="lineno">
203</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00204"></span><span class="lineno">
204</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00205"></span><span class="lineno">
205</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span> readonly
property alias cursorSelection: textEdit.cursorSelection

</div>

<div class="line">

<span id="l00207"></span><span class="lineno">
207</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00208"></span><span class="lineno">
208</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00209"></span><span class="lineno">
209</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span> readonly
property alias effectiveHorizontalAlignment:
textEdit.effectiveHorizontalAlignment

</div>

<div class="line">

<span id="l00211"></span><span class="lineno">
211</span><span class="comment"></span>

</div>

</div>

<div class="line">

<span id="l00212"></span><span class="lineno">
212</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00213"></span><span class="lineno">
213</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span> readonly
property alias textDocument: textEdit.textDocument

</div>

<div class="line">

<span id="l00215"></span><span class="lineno">
215</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00216"></span><span class="lineno">
216</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00217"></span><span class="lineno">
217</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span> signal
editingFinished()

</div>

<div class="line">

<span id="l00219"></span><span class="lineno">
219</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00220"></span><span class="lineno">
220</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00221"></span><span class="lineno">
221</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span> signal
clicked()

</div>

<div class="line">

<span id="l00223"></span><span class="lineno">
223</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00224"></span><span class="lineno">
224</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00225"></span><span class="lineno">
225</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span> signal
linkActivated(string link)

</div>

<div class="line">

<span id="l00227"></span><span class="lineno">
227</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00228"></span><span class="lineno">
228</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00229"></span><span class="lineno">
229</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span> signal
linkHovered(string link)

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span>

</div>

<div class="line">

<span id="l00232"></span><span class="lineno">
232</span><span class="comment">//BEGIN TextArea dummy entries</span>

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span> property var
flickable: undefined

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span> property var
placeholderText: undefined

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span> property var
placeholderTextColor: undefined

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span>

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span> signal
pressAndHold(MouseEvent event)

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span> signal
pressed(MouseEvent event)

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span> signal
released(MouseEvent event)

</div>

<div class="line">

<span id="l00240"></span><span class="lineno">
240</span><span class="comment">//END TextArea dummy entries</span>

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span>

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span> contentItem:
TextEdit {

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span> id: textEdit

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span>

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span> property alias
cursorShape: hoverHandler.cursorShape

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span>
activeFocusOnTab: root.activeFocusOnTab

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span> color:
Platform.Theme.textColor

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span> readOnly: true

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span> selectByMouse:
true

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span> padding: 0

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span>
selectedTextColor: Platform.Theme.highlightedTextColor

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span>
selectionColor: Platform.Theme.highlightColor

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span> textFormat:
TextEdit.AutoText

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span>
verticalAlignment: TextEdit.AlignTop

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span> wrapMode:
TextEdit.WordWrap

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span> font:
root.font

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span>
persistentSelection: contextMenu.visible

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span>

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span>
onLinkActivated: root.linkActivated(textEdit.hoveredLink)

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span> onLinkHovered:
root.linkHovered(textEdit.hoveredLink)

</div>

<div class="line">

<span id="l00262"></span><span class="lineno"> 262</span>
onEditingFinished: root.editingFinished()

</div>

<div class="line">

<span id="l00263"></span><span class="lineno"> 263</span>

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span> HoverHandler {

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span> id:
hoverHandler

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span> cursorShape:
root.cursorShape ? root.cursorShape : (textEdit.hoveredLink ?
Qt.PointingHandCursor : Qt.IBeamCursor)

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span> }

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span>

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span> TapHandler {

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span> id:
leftClickAndPressTapHandler

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span>

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span>
<span class="comment">// For custom click actions we want selection to
be turned off</span>

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span> enabled:
!textEdit.selectByMouse

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span>

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span>
acceptedDevices: PointerDevice.Mouse \| PointerDevice.TouchPad \|
PointerDevice.Stylus

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span>
acceptedButtons: Qt.LeftButton

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span>

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span> onTapped:
root.clicked()

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span> }

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span>

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span> TapHandler {

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span> enabled:
textEdit.selectByMouse

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span>

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span>
acceptedDevices: PointerDevice.Mouse \| PointerDevice.TouchPad \|
PointerDevice.Stylus

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span>
acceptedButtons: Qt.RightButton

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span>

</div>

<div class="line">

<span id="l00287"></span><span class="lineno"> 287</span>
onPressedChanged: if (pressed) {

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span>
contextMenu.popup();

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> 289</span> }

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span> }

</div>

<div class="line">

<span id="l00291"></span><span class="lineno"> 291</span>

</div>

<div class="line">

<span id="l00292"></span><span class="lineno"> 292</span> QQC2.Menu {

</div>

<div class="line">

<span id="l00293"></span><span class="lineno"> 293</span> id:
contextMenu

</div>

<div class="line">

<span id="l00294"></span><span class="lineno"> 294</span> QQC2.MenuItem
{

</div>

<div class="line">

<span id="l00295"></span><span class="lineno"> 295</span> action:
T.Action {

</div>

<div class="line">

<span id="l00296"></span><span class="lineno"> 296</span> icon.name:
<span class="stringliteral">"edit-copy-symbolic"</span>

</div>

<div class="line">

<span id="l00297"></span><span class="lineno"> 297</span> text:
qsTr(<span class="stringliteral">"Copy"</span>)

</div>

<div class="line">

<span id="l00298"></span><span class="lineno"> 298</span> shortcut:
StandardKey.Copy

</div>

<div class="line">

<span id="l00299"></span><span class="lineno"> 299</span> enabled:
root.visible && textEdit.selectedText.length \> 0 &&
(textEdit.activeFocus \|\| contextMenu.activeFocus)

</div>

<div class="line">

<span id="l00300"></span><span class="lineno"> 300</span> }

</div>

<div class="line">

<span id="l00301"></span><span class="lineno"> 301</span> onTriggered: {

</div>

<div class="line">

<span id="l00302"></span><span class="lineno"> 302</span>
textEdit.copy();

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> 303</span>
textEdit.deselect();

</div>

<div class="line">

<span id="l00304"></span><span class="lineno"> 304</span> }

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span> }

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span>
QQC2.MenuSeparator {}

</div>

<div class="line">

<span id="l00307"></span><span class="lineno"> 307</span> QQC2.MenuItem
{

</div>

<div class="line">

<span id="l00308"></span><span class="lineno"> 308</span> action:
T.Action {

</div>

<div class="line">

<span id="l00309"></span><span class="lineno"> 309</span> icon.name:
<span class="stringliteral">"edit-select-all-symbolic"</span>

</div>

<div class="line">

<span id="l00310"></span><span class="lineno"> 310</span> text:
qsTr(<span class="stringliteral">"Select All"</span>)

</div>

<div class="line">

<span id="l00311"></span><span class="lineno"> 311</span> shortcut:
StandardKey.SelectAll

</div>

<div class="line">

<span id="l00312"></span><span class="lineno"> 312</span> enabled:
root.visible && (textEdit.activeFocus \|\| contextMenu.activeFocus)

</div>

<div class="line">

<span id="l00313"></span><span class="lineno"> 313</span> }

</div>

<div class="line">

<span id="l00314"></span><span class="lineno"> 314</span> onTriggered: {

</div>

<div class="line">

<span id="l00315"></span><span class="lineno"> 315</span>
textEdit.selectAll();

</div>

<div class="line">

<span id="l00316"></span><span class="lineno"> 316</span> }

</div>

<div class="line">

<span id="l00317"></span><span class="lineno"> 317</span> }

</div>

<div class="line">

<span id="l00318"></span><span class="lineno"> 318</span> }

</div>

<div class="line">

<span id="l00319"></span><span class="lineno"> 319</span>

</div>

<div class="line">

<span id="l00320"></span><span class="lineno"> 320</span>
QQC2.ToolTip.delay: Platform.Units.toolTipDelay

</div>

<div class="line">

<span id="l00321"></span><span class="lineno"> 321</span>
QQC2.ToolTip.visible: textEdit.hoveredLink

</div>

<div class="line">

<span id="l00322"></span><span class="lineno"> 322</span>

</div>

<div class="line">

<span id="l00323"></span><span class="lineno"> 323</span> Binding {

</div>

<div class="line">

<span id="l00324"></span><span class="lineno"> 324</span> id:
toolTipXBinding

</div>

<div class="line">

<span id="l00325"></span><span class="lineno"> 325</span>

</div>

<div class="line">

<span id="l00326"></span><span class="lineno"> 326</span>
<span class="comment">// QQC2.ToolTip.toolTip is global and we don't own
it. We need to make sure that our x and y bindings are active only when
\*we\* are showing tooltip</span>

</div>

<div class="line">

<span id="l00327"></span><span class="lineno"> 327</span> readonly
<span class="keyword">property</span>
<span class="keywordtype">bool</span> overrideToolTipCoordinates:
textEdit.QQC2.ToolTip.toolTip.parent === textEdit

</div>

<div class="line">

<span id="l00328"></span><span class="lineno"> 328</span>
<span class="comment">// Cursor x position at which the tooltip is
shown. Written once when tooltip is shown</span>

</div>

<div class="line">

<span id="l00329"></span><span class="lineno"> 329</span>
<span class="keyword">property</span>
<span class="keywordtype">int</span> toolTipOriginX: 0

</div>

<div class="line">

<span id="l00330"></span><span class="lineno"> 330</span>

</div>

<div class="line">

<span id="l00331"></span><span class="lineno"> 331</span> target:
textEdit.QQC2.ToolTip.toolTip

</div>

<div class="line">

<span id="l00332"></span><span class="lineno"> 332</span> property:
<span class="stringliteral">"x"</span>

</div>

<div class="line">

<span id="l00333"></span><span class="lineno"> 333</span> value:
toolTipOriginX - Math.round(textEdit.QQC2.ToolTip.toolTip.implicitWidth
/ 2)

</div>

<div class="line">

<span id="l00334"></span><span class="lineno"> 334</span> when:
overrideToolTipCoordinates

</div>

<div class="line">

<span id="l00335"></span><span class="lineno"> 335</span> }

</div>

<div class="line">

<span id="l00336"></span><span class="lineno"> 336</span>

</div>

<div class="line">

<span id="l00337"></span><span class="lineno"> 337</span> Binding {

</div>

<div class="line">

<span id="l00338"></span><span class="lineno"> 338</span> id:
toolTipYBinding

</div>

<div class="line">

<span id="l00339"></span><span class="lineno"> 339</span>

</div>

<div class="line">

<span id="l00340"></span><span class="lineno"> 340</span>
<span class="comment">// Cursor y position at which the tooltip is
shown. Written once when tooltip is shown</span>

</div>

<div class="line">

<span id="l00341"></span><span class="lineno"> 341</span>
<span class="keyword">property</span>
<span class="keywordtype">int</span> toolTipOriginY: 0

</div>

<div class="line">

<span id="l00342"></span><span class="lineno"> 342</span>

</div>

<div class="line">

<span id="l00343"></span><span class="lineno"> 343</span> target:
textEdit.QQC2.ToolTip.toolTip

</div>

<div class="line">

<span id="l00344"></span><span class="lineno"> 344</span> property:
<span class="stringliteral">"y"</span>

</div>

<div class="line">

<span id="l00345"></span><span class="lineno"> 345</span> value:
toolTipOriginY - textEdit.QQC2.ToolTip.toolTip.implicitHeight -
Platform.Units.gridUnit

</div>

<div class="line">

<span id="l00346"></span><span class="lineno"> 346</span> when:
toolTipXBinding.overrideToolTipCoordinates

</div>

<div class="line">

<span id="l00347"></span><span class="lineno"> 347</span> }

</div>

<div class="line">

<span id="l00348"></span><span class="lineno"> 348</span>

</div>

<div class="line">

<span id="l00349"></span><span class="lineno"> 349</span>
onHoveredLinkChanged: {

</div>

<div class="line">

<span id="l00350"></span><span class="lineno"> 350</span>
<span class="keywordflow">if</span> (textEdit.hoveredLink) {

</div>

<div class="line">

<span id="l00351"></span><span class="lineno"> 351</span>
<span class="comment">// Don't reset tooltip text when it's empty so
that it doesn't disappear immediately while tooltip is fading out</span>

</div>

<div class="line">

<span id="l00352"></span><span class="lineno"> 352</span>
QQC2.ToolTip.text = textEdit.hoveredLink

</div>

<div class="line">

<span id="l00353"></span><span class="lineno"> 353</span>
<span class="comment">// hoverHandler.point.position is not updated yet
when onHoveredLinkChanged is called, delay using callLater</span>

</div>

<div class="line">

<span id="l00354"></span><span class="lineno"> 354</span>
Qt.callLater(() =\> {

</div>

<div class="line">

<span id="l00355"></span><span class="lineno"> 355</span>
toolTipXBinding.toolTipOriginX = hoverHandler.point.position.x

</div>

<div class="line">

<span id="l00356"></span><span class="lineno"> 356</span>
toolTipYBinding.toolTipOriginY = hoverHandler.point.position.y

</div>

<div class="line">

<span id="l00357"></span><span class="lineno"> 357</span> })

</div>

<div class="line">

<span id="l00358"></span><span class="lineno"> 358</span> }

</div>

<div class="line">

<span id="l00359"></span><span class="lineno"> 359</span> }

</div>

<div class="line">

<span id="l00360"></span><span class="lineno"> 360</span> }

</div>

<div class="line">

<span id="l00361"></span><span class="lineno"> 361</span>}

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
