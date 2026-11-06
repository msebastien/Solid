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

MenuDialog.qml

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
2</span><span class="comment"> SPDX-FileCopyrightText: 2021 Devin Lin
\<espidev@gmail.com\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment"> SPDX-FileCopyrightText: 2023 ivan
tkachenko \<me@ratijas.tk\></span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="comment"> SPDX-License-Identifier:
LGPL-2.0-or-later</span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno">
5</span><span class="comment">\*/</span>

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
org.kde.kirigami.controls as KirigamiControls

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>import
org.kde.kirigami.dialogs as KirigamiDialogs

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \qmltype MenuDialog</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \inqmlmodule
org.kde.kirigami.dialogs</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> \brief A dialog that prompts users with
a context menu, with</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> list items that perform actions.</span>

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
26</span><span class="comment"> Kirigami.MenuDialog {</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> title: i18n("Track Options")</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> actions: \[</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> icon.name: "media-playback-start"</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> text: i18nc("Start playback of the
selected track", "Play")</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> tooltip: i18n("Start playback of the
selected track")</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> },</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> enabled: false</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> icon.name: "document-open-folder"</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> text: i18nc("Show the file for this song
in the file manager", "Show in folder")</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> tooltip: i18n("Show the file for this
song in the file manager")</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> },</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> icon.name: "documentinfo"</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> text: i18nc("Show track metadata", "View
details")</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> tooltip: i18n("Show track
metadata")</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> },</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> icon.name: "list-add"</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> text: i18nc("Add the track to the queue,
right after the current track", "Play next")</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> tooltip: i18n("Add the track to the
queue, right after the current track")</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> },</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> icon.name: "list-add"</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> text: i18nc("Enqueue current track",
"Add to queue")</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> tooltip: i18n("Enqueue current
track")</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> \]</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> \endqml</span>

</div>

<div id="foldopen00059" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00059"></span><span class="lineno">
<a href="classMenuDialog.html" class="line">59</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> \sa Dialog</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> \sa PromptDialog</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span>KirigamiDialogs.Dialog {

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span> id: root

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
<a href="classMenuDialog.html#a00749d1b00953c7fee6a844d9b5f781a"
class="line">65</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> \qmlproperty list\<Action\>
actions</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> \brief This property holds the actions
displayed in the context menu.</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> property
list\<T.Action\>
<a href="classMenuDialog.html#a00749d1b00953c7fee6a844d9b5f781a"
class="code hl_property">actions</a>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
<a href="classMenuDialog.html#ac68b9b3aba1e9a14363ce2a6d2ff2d96"
class="line">72</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \qmlproperty Item
MenuDialog::contentHeader</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> \brief This property holds the content
header, which appears above the actions.</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> but below the header bar.</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>
<span class="keyword">property</span> alias
<a href="classMenuDialog.html#ac68b9b3aba1e9a14363ce2a6d2ff2d96"
class="code hl_property">contentHeader</a>: columnHeader.contentItem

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
<a href="classMenuDialog.html#aa8ef523fe06294fc24670eea3b9f71ec"
class="line">81</a></span><span class="comment"> \qmlproperty Control
MenuDialog::contentHeaderControl</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> \brief This property holds the content
header.</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> This makes it possible to access its
internal properties to, for example, change its padding:</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"> contentHeaderControl.topPadding</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
<span class="keyword">property</span> alias
<a href="classMenuDialog.html#aa8ef523fe06294fc24670eea3b9f71ec"
class="code hl_property">contentHeaderControl</a>: columnHeader

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>

</div>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> preferredWidth:
Platform.Units.gridUnit \* 20

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span> padding: 0

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> ColumnLayout {

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> id: column

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> spacing: 0

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span> QQC2.Control {

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> id:
columnHeader

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> topPadding: 0

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span> leftPadding: 0

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span> rightPadding:
0

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span> bottomPadding:
0

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span> }

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span> Repeater {

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span> model:
root.actions

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span> delegate:
QQC2.ItemDelegate {

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span> required
<span class="keyword">property</span> T.Action modelData

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
Layout.preferredHeight: Platform.Units.gridUnit \* 2

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> action:
modelData

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span> visible:
(modelData as KirigamiControls.Action)?.visible ??
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span> icon.width:
Platform.Units.gridUnit

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span> icon.height:
Platform.Units.gridUnit

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>
horizontalPadding: Platform.Units.largeSpacing +
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span> leftPadding:
undefined

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span> rightPadding:
undefined

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>
QQC2.ToolTip.text: (modelData as KirigamiControls.Action)?.tooltip ??
<span class="stringliteral">""</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>
QQC2.ToolTip.visible: QQC2.ToolTip.text.length \> 0 &&
(Platform.Settings.tabletMode ? pressed : hovered)

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
QQC2.ToolTip.delay: Platform.Settings.tabletMode ?
Application.styleHints.mousePressAndHoldInterval :
Platform.Units.toolTipDelay

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span> onClicked:
root.close()

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>
Accessible.onPressAction: {

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>
modelData.trigger();

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span> clicked();

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span> }

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span> }

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span> }

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span> }

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>
standardButtons: QQC2.DialogButtonBox.NoButton

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>
showCloseButton: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>}

</div>

<div id="aclassMenuDialog_html_a00749d1b00953c7fee6a844d9b5f781a"
class="ttc">

<div class="ttname">

[MenuDialog::actions](classMenuDialog.html#a00749d1b00953c7fee6a844d9b5f781a)

</div>

<div class="ttdeci">

listTAction actions

</div>

<div class="ttdoc">

This property holds the actions displayed in the context menu.

</div>

<div class="ttdef">

**Definition** [MenuDialog.qml:65](#l00065)

</div>

</div>

<div id="aclassMenuDialog_html_aa8ef523fe06294fc24670eea3b9f71ec"
class="ttc">

<div class="ttname">

[MenuDialog::contentHeaderControl](classMenuDialog.html#aa8ef523fe06294fc24670eea3b9f71ec)

</div>

<div class="ttdeci">

alias contentHeaderControl

</div>

<div class="ttdoc">

This property holds the content header.

</div>

<div class="ttdef">

**Definition** [MenuDialog.qml:81](#l00081)

</div>

</div>

<div id="aclassMenuDialog_html_ac68b9b3aba1e9a14363ce2a6d2ff2d96"
class="ttc">

<div class="ttname">

[MenuDialog::contentHeader](classMenuDialog.html#ac68b9b3aba1e9a14363ce2a6d2ff2d96)

</div>

<div class="ttdeci">

alias contentHeader

</div>

<div class="ttdoc">

This property holds the content header, which appears above the actions.
but below the header bar.

</div>

<div class="ttdef">

**Definition** [MenuDialog.qml:72](#l00072)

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
