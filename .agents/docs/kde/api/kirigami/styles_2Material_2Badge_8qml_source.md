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

styles/Material/Badge.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2026 Carl
Schwan \<carl@carlschwan.eu\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment"> \* SPDX-License-Identifier:
LGPL-2.0-or-later</span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno"> 5</span>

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
QtQuick.Layouts

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
QtQuick.Controls.Material

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
org.kde.kirigami.templates as KT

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

<span id="l00014"></span><span class="lineno"> 14</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>KT.Badge {

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span> id: root

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span> readonly
property bool \_hasIcon: icon.name.length \> 0 \|\|
(icon.source?.toString().length ?? 0) \> 0

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span> readonly
property bool \_hasContent: text.length \> 0 \|\| \_hasIcon

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span> readonly
property color \_backgroundColor: {

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span> if (customColor
!== Qt.color("transparent")) {

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>
<span class="keywordflow">return</span> customColor;

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span> }

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>
<span class="keyword">const</span> shade = Material.theme ===
Material.Dark ? Material.Shade200 : Material.Shade700;

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>
<span class="keywordflow">switch</span> (type) {

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>
<span class="keywordflow">case</span> KT.Badge.Type.Positive:

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>
<span class="keywordflow">return</span> Material.color(Material.Green,
shade);

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>
<span class="keywordflow">case</span> KT.Badge.Type.Warning:

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>
<span class="keywordflow">return</span> Material.color(Material.Amber,
shade);

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>
<span class="keywordflow">default</span>:

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>
<span class="keywordflow">return</span> Material.color(Material.Red,
shade);

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> }

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> }

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> readonly
<span class="keyword">property</span> color \_textColor: customTextColor
!== Qt.color(<span class="stringliteral">"transparent"</span>) ?
customTextColor

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> :
Platform.ColorUtils.brightnessForColor(\_backgroundColor) ===
Platform.ColorUtils.Light ? <span class="stringliteral">"black"</span> :
<span class="stringliteral">"white"</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> implicitWidth:
Math.max(implicitBackgroundWidth + leftInset + rightInset,
implicitHeight,

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
implicitContentWidth + leftPadding + rightPadding)

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> implicitHeight:
Math.max(implicitBackgroundHeight + topInset + bottomInset,

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>
implicitContentHeight + topPadding + bottomPadding)

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> padding: 0

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>
verticalPadding: \_hasIcon ? Platform.Units.smallSpacing : 0

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
horizontalPadding: \_hasContent ? Platform.Units.smallSpacing : 0

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> spacing:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span> font {

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> family:
Platform.Theme.smallFont.family

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> pointSize:
Platform.Theme.smallFont.pointSize

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span> weight:
Font.Medium

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> }

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span> icon {

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> width:
Platform.Units.iconSizes.small

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span> height:
Platform.Units.iconSizes.small

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> }

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> background:
Rectangle {

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> implicitWidth:
implicitHeight

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> implicitHeight:
root.\_hasContent ? Platform.Units.iconSizes.small :
Platform.Units.mediumSpacing

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span> border.width: 0

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span> color:
root.\_backgroundColor

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span> radius:
label.lineCount \> 1 ? Platform.Units.cornerRadius : height / 2

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span> }

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> contentItem:
RowLayout {

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> spacing:
root.spacing

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> Primitives.Icon
{

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> visible:
root.\_hasIcon

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> source:
root.icon.name \|\| root.icon.source

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span> color:
root.icon.color !==
Qt.color(<span class="stringliteral">"transparent"</span>) ?
root.icon.color : root.\_textColor

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> isMask:
root.icon.color !==
Qt.color(<span class="stringliteral">"transparent"</span>) \|\|
root.icon.name.endsWith(<span class="stringliteral">"-symbolic"</span>)

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>
Layout.preferredWidth: root.icon.width

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>
Layout.preferredHeight: root.icon.height

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>
Layout.alignment: label.lineCount \> 1 ? Qt.AlignTop : Qt.AlignVCenter

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>
Accessible.ignored: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> }

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> Label {

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> id: label

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span> visible:
root.text.length \> 0

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span> text: root.text

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span> color:
root.\_textColor

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> font: root.font

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> wrapMode:
Text.Wrap

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span> textFormat:
Text.PlainText

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>
horizontalAlignment: root.\_hasIcon ? Text.AlignLeft : Text.AlignHCenter

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>
Accessible.ignored: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> }

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> }

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>}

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
