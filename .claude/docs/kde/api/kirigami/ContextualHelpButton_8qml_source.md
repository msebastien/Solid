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

ContextualHelpButton.qml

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
2</span><span class="comment"> SPDX-FileCopyrightText: 2020 Felix Ernst
\<fe.a.ernst@gmail.com\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment"> SPDX-FileCopyrightText: 2024 Nate Graham
\<nate@kde.org\></span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="comment"> SPDX-FileCopyrightText: 2024 ivan
tkachenko \<me@ratijas.tk\></span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno">
5</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00006"></span><span class="lineno">
6</span><span class="comment"> SPDX-License-Identifier:
LGPL-2.0-or-later</span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno">
7</span><span class="comment">\*/</span>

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
org.kde.kirigami as Kirigami

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>import
org.kde.kirigami.platform as Platform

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
16</span><span class="comment"> \qmltype ContextualHelpButton</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \brief An inline help button that shows
a tooltip when clicked.</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> Use this component when you want to
explain details or usage of a feature of</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> the UI, but the explanation is too long
to fit in an inline label, and too</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> important to put in a hover tooltip and
risk the user missing it.</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> \image ContextualHelpButton.png "Example
of ContextualHelpButton usage"</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> Example usage:</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> \qml</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> import QtQuick.Controls as QQC2</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> import QtQuick.Layouts</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> RowLayout {</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> spacing:
Kirigami.Units.smallSpacing</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> QQC2.CheckBox {</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> text: i18n("Allow screen tearing in
fullscreen windows")</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> Kirigami.ContextualHelpButton {</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> toolTipText: i18n("With most displays,
screen tearing reduces latency at the cost of some visual fidelity at
high framerates. Note that not all graphics drivers support this
setting.")</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"></span>

</div>

<div id="foldopen00045" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00045"></span><span class="lineno">
<a href="classContextualHelpButton.html" class="line">45</a></span><span class="comment">
\endqml</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>QQC2.ToolButton
{

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> id: root

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> <a
href="classContextualHelpButton.html#a6ce4bb38955d34742fa44c61beb672e2"
class="line">50</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> \qmlproperty string
ContextualHelpButton::toolTipText</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> property alias
toolTipText: toolTip.text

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

<span id="l00058"></span><span class="lineno"> 58</span> property bool
toolTipVisible: false

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> text:
qsTr("Show Contextual Help")

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span> icon.name:
<span class="stringliteral">"help-contextual-symbolic"</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span> display:
QQC2.ToolButton.IconOnly

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>
Accessible.description: <a
href="classContextualHelpButton.html#a6ce4bb38955d34742fa44c61beb672e2"
class="code hl_property">toolTipText</a>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> onReleased: {

</div>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> toolTip.delay =
toolTipVisible ? Platform.Units.toolTipDelay : 0;

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> toolTipVisible
= !toolTipVisible;

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> }

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>
onActiveFocusChanged: {

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> toolTip.delay =
Platform.Units.toolTipDelay;

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span> toolTipVisible
= <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> }

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>
Layout.maximumHeight: implicitHeight

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>
Layout.fillHeight: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> QQC2.ToolTip {

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> id: toolTip

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> clip:
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> z:
Kirigami.OverlayZStacking.z

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> visible:
root.hovered \|\| root.toolTipVisible \|\| toolTipHandler.hovered

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>
onVisibleChanged: {

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>
<span class="keywordflow">if</span> (!visible && root.toolTipVisible) {

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
root.toolTipVisible = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span> delay =
Platform.Units.toolTipDelay;

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> }

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> }

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span> timeout: -1
<span class="comment">// Don't disappear while the user might still be
reading it!</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> HoverHandler {

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>
<span class="comment">// Also keep the tooltip open while hovering
it</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>
<span class="comment">// Fixes the flickering when the popup covers the
button</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> id:
toolTipHandler

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> enabled:
!root.toolTipVisible <span class="comment">// Only if activated by
hovering</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span> }

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> }

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span> MouseArea {

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> anchors.fill:
parent

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span> hoverEnabled:
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> cursorShape:
Qt.WhatsThisCursor

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>
acceptedButtons: Qt.NoButton

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span> }

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>}

</div>

<div id="aclassContextualHelpButton_html_a6ce4bb38955d34742fa44c61beb672e2"
class="ttc">

<div class="ttname">

[ContextualHelpButton::toolTipText](classContextualHelpButton.html#a6ce4bb38955d34742fa44c61beb672e2)

</div>

<div class="ttdeci">

alias toolTipText

</div>

<div class="ttdef">

**Definition** [ContextualHelpButton.qml:50](#l00050)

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
