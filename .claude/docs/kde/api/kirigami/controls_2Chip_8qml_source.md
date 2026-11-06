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

controls/Chip.qml

</div>

</div>

</div>

<div class="contents">

<div class="fragment">

<div class="line">

<span id="l00001"></span><span class="lineno">
1</span><span class="comment">// SPDX-FileCopyrightText: 2022 Felipe
Kinoshita \<kinofhek@gmail.com\></span>

</div>

<div class="line">

<span id="l00002"></span><span class="lineno">
2</span><span class="comment">// SPDX-License-Identifier:
LGPL-2.0-or-later</span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno"> 3</span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="keyword">import</span> QtQuick

</div>

<div class="line">

<span id="l00005"></span><span class="lineno"> 5</span>import
QtQuick.Controls as QQC2

</div>

<div class="line">

<span id="l00006"></span><span class="lineno"> 6</span>import
QtQuick.Layouts

</div>

<div class="line">

<span id="l00007"></span><span class="lineno"> 7</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>import
org.kde.kirigami.platform as Platform

</div>

<div id="foldopen00009" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00009"></span><span class="lineno">
<a href="classChip.html" class="line">9</a></span>import
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
org.kde.kirigami.templates as KT

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import "private"
as P

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>KT.Chip {

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span> id: chip

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span> implicitWidth:
Math.max(implicitBackgroundWidth + leftInset + rightInset,

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>
implicitContentWidth + leftPadding + rightPadding,

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>
implicitIndicatorWidth)

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span> implicitHeight:
Math.max(implicitBackgroundHeight + topInset + bottomInset,

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>
implicitContentHeight + topPadding + bottomPadding,

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>
implicitIndicatorHeight)

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span> checkable:
chip.interactive &&
\!<a href="classChip.html#a52d1f981b391bed04cbf0df6cf56186e"
class="code hl_property">closable</a>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span> hoverEnabled:
chip.interactive

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> down:
chip.interactive && pressed

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>
<span class="keyword">property</span> alias labelItem: label

</div>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span> icon.width:
Platform.Units.iconSizes.small

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> icon.height:
Platform.Units.iconSizes.small

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> spacing:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> leftPadding:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> +
((!iconItem.visible && !mirrored) \|\| (!indicator.visible && mirrored)

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> ?
Platform.Units.smallSpacing : 0)

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> +
(indicator.visible && mirrored ? implicitIndicatorWidth : 0)

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> rightPadding:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> +
((!iconItem.visible && mirrored) \|\| (!indicator.visible && !mirrored)

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span> ?
Platform.Units.smallSpacing : 0)

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> +
(indicator.visible && !mirrored ? implicitIndicatorWidth : 0)

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span> indicator:
QQC2.ToolButton {

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> x:
chip.mirrored ? 0 : parent.width - width

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> y:
Math.round((parent.height - height) / 2)

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> visible:
chip.closable

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> text:
qsTr(<span class="stringliteral">"Remove"</span>)

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span> icon.name:
<span class="stringliteral">"edit-delete-remove"</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span> icon.width:
Platform.Units.iconSizes.sizeForLabels

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> icon.height:
Platform.Units.iconSizes.sizeForLabels

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> display:
QQC2.AbstractButton.IconOnly

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span> onClicked:
chip.removed()

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> }

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span> contentItem:
RowLayout {

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> spacing:
chip.spacing

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> Primitives.Icon
{

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span> id: iconItem

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> visible: valid
&& chip.display !== QQC2.AbstractButton.TextOnly

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> implicitWidth:
chip.icon.width

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> implicitHeight:
chip.icon.height

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span> color:
chip.icon.color

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span> isMask:
chip.iconMask

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span> source:
chip.icon.name \|\| chip.icon.source

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span> }

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span> QQC2.Label {

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> id: label

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> visible:
text.length \> 0 && chip.display !== QQC2.AbstractButton.IconOnly

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>
verticalAlignment: Text.AlignVCenter

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>
horizontalAlignment: Text.AlignHCenter

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> text: chip.text

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span> color:
Platform.Theme.textColor

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> elide:
Text.ElideRight

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span> }

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> }

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> background:
P.DefaultChipBackground {}

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>}

</div>

<div id="aclassChip_html_a52d1f981b391bed04cbf0df6cf56186e" class="ttc">

<div class="ttname">

[Chip::closable](classChip.html#a52d1f981b391bed04cbf0df6cf56186e)

</div>

<div class="ttdeci">

bool closable

</div>

<div class="ttdoc">

This property holds the label item; used for accessing the usual Text
properties.

</div>

<div class="ttdef">

**Definition**
[templates/Chip.qml:70](templates_2Chip_8qml_source.html#l00070)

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
