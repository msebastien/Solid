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

HandleButton.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2018 Marco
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
QtQuick.Controls as QQC

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>import
org.kde.kirigami.controls as KC

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
org.kde.kirigami.templates as KT

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import "../" as
P

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span>P.PrivateActionToolButton {

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span> id: root

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>
<span class="keyword">property</span> KT.OverlayDrawer drawer

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span> icon.name:
drawer?.position === 1 ? (drawer?.handleOpenIcon.name ??
<span class="stringliteral">""</span>) : (drawer?.handleClosedIcon.name
?? <span class="stringliteral">""</span>)

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span> icon.source:
drawer?.position === 1 ? (drawer?.handleOpenIcon.source ??
<span class="stringliteral">""</span>) :
(drawer?.handleClosedIcon.source ??
<span class="stringliteral">""</span>)

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span> action:
KC.<a href="classAction.html" class="code hl_class">Action</a> {

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span> children:
root.drawer && (root.drawer as
KC.<a href="classGlobalDrawer.html" class="code hl_class">GlobalDrawer</a>)?.isMenu
? (root.drawer as
KC.<a href="classGlobalDrawer.html" class="code hl_class">GlobalDrawer</a>).actions
: \[\]

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span> tooltip: {

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>
<span class="keywordflow">if</span> (root.drawer && (root.drawer as
KC.GlobalDrawer)?.isMenu) {

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span> return checked
? qsTr(<span class="stringliteral">"Close menu"</span>) :
qsTr(<span class="stringliteral">"Open menu"</span>);

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> }

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span> return
(root.QQC.ApplicationWindow.window as
KC.ApplicationWindow)?.globalDrawer?.handleClosedToolTip \|\|
<span class="stringliteral">""</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> }

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span> }

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> onClicked: {

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>
<span class="keywordflow">if</span> (!drawer \|\| (root.drawer as
KC.GlobalDrawer)?.isMenu) {

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> }

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>
<span class="keywordflow">if</span> (drawer.visible) {

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> drawer.close();

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
<span class="comment">// CallLater is necessary for when the DragHandler
still had grab</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>
Qt.callLater(drawer.open);

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span> }

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span> }

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> Connections {

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
<span class="comment">// Only target the GlobalDrawer when it \*is\* a
GlobalDrawer, since</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>
<span class="comment">// it can be something else, and that something
else probably</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>
<span class="comment">// doesn't have an isMenuChanged() signal.</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span> target:
root.drawer as KC.GlobalDrawer

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> function
onIsMenuChanged() {

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>
<span class="keywordflow">if</span> (!(root.drawer as
KC.GlobalDrawer).isMenu && root.menu) {

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
root.menu.dismiss()

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> }

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span> }

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span> }

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> DragHandler {

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span> target: null

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>
acceptedDevices: PointerDevice.TouchScreen

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> xAxis {

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> enabled:
root.drawer && (root.drawer.edge === Qt.LeftEdge \|\| root.drawer.edge
=== Qt.RightEdge)

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span> minimum: 0

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span> maximum:
root.drawer?.contentItem.width ?? 0

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>
onActiveValueChanged: (delta) =\> {

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span> let
positionDelta = delta / root.drawer.contentItem.width;

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>
<span class="keywordflow">if</span> (root.drawer.edge === Qt.RightEdge)
{

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> positionDelta
\*= -1;

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> }

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>
root.drawer.position += positionDelta;

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> }

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> }

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> yAxis.enabled:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span> onGrabChanged:
(transition, point) =\> {

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>
<span class="keywordflow">switch</span> (transition) {

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>
<span class="keywordflow">case</span> PointerDevice.GrabExclusive:

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>
<span class="keywordflow">case</span> PointerDevice.GrabPassive:

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>
root.drawer.peeking = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>
<span class="keywordflow">case</span> PointerDevice.UngrabExclusive:

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>
<span class="keywordflow">case</span> PointerDevice.UngrabPassive:

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>
<span class="keywordflow">case</span> PointerDevice.CancelGrabExclusive:

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>
<span class="keywordflow">case</span> PointerDevice.CancelGrabPassive:

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>
root.drawer.peeking = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
<span class="keywordflow">default</span>:

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> }

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> }

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span> }

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>}

</div>

<div id="aclassAction_html" class="ttc">

<div class="ttname">

[Action](classAction.html)

</div>

<div class="ttdoc">

An item that represents an abstract Action.

</div>

<div class="ttdef">

**Definition** [Action.qml:21](Action_8qml_source.html#l00021)

</div>

</div>

<div id="aclassGlobalDrawer_html" class="ttc">

<div class="ttname">

[GlobalDrawer](classGlobalDrawer.html)

</div>

<div class="ttdoc">

A specialized form of the Drawer intended for showing an application's
always-available global action...

</div>

<div class="ttdef">

**Definition**
[GlobalDrawer.qml:53](GlobalDrawer_8qml_source.html#l00053)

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
