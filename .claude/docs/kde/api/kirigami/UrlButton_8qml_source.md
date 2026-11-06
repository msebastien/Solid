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

UrlButton.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2018 Aleix Pol
Gonzalez \<aleixpol@blue-systems.com\></span>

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
org.kde.kirigami.controls as KC

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
org.kde.kirigami.private as KirigamiPrivate

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>import
QtQuick.Controls as QQC2

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> \qmltype UrlButton</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \inherits LinkButton</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \brief A link to a URL or other remote
resource.</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> UrlButton will open the URL when
left-clicked, tapped, or activated with the</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> keyboard. It will show a context menu
with a "Copy" action when right-clicked.</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"></span>

</div>

<div id="foldopen00023" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00023"></span><span class="lineno">
<a href="classUrlButton.html" class="line">23</a></span><span class="comment">
\since 5.63</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>KC.LinkButton {

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> id: button

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> This property holds the URL to open when
clicked or tapped.</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
<a href="classUrlButton.html#af6a3d6ede9219a4a25cdc0f087340813"
class="line">30</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> default: empty string; set a URL to make
it work.</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> property string
url

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> This property holds whether the URL is
an external link.</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> External links will have a small icon on
their right to show that the</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> link goes to an external website.</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
<a href="classUrlButton.html#a66e5c5a04829f9040df2dad8d78dd398"
class="line">40</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> default: \c true</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> \since 6.11</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> property bool
externalLink: true

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span> text: url

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span> enabled:
url.length \> 0

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> visible:
text.length \> 0

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>
acceptedButtons: Qt.LeftButton \| Qt.RightButton

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
Accessible.name: text

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
Accessible.description: text !== url

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span> ? qsTr("Open
link %1",
<span class="stringliteral">"@info:whatsthis"</span>).arg(<a href="classUrlButton.html#af6a3d6ede9219a4a25cdc0f087340813"
class="code hl_property">url</a>)

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> :
qsTr(<span class="stringliteral">"Open link"</span>,
<span class="stringliteral">"@info:whatsthis"</span>)

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> rightPadding:
icon.visible && !LayoutMirroring.enabled

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span> ? icon.size +
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> : 0

</div>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> leftPadding:
icon.visible && LayoutMirroring.enabled

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> ? icon.size +
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span> : 0

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>
LayoutMirroring.childrenInherit: true

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>
Primitives.<a href="classIcon.html" class="code hl_class">Icon</a> {

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> id: icon

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> readonly
<span class="keyword">property</span>
<span class="keywordtype">int</span> size:
Platform.Units.iconSizes.sizeForLabels

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> width: size

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> height: size

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> visible:
button.externalLink && button.url.length \> 0

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> source:
LayoutMirroring.enabled ?
<span class="stringliteral">"open-link-symbolic-rtl"</span> :
<span class="stringliteral">"open-link-symbolic"</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span> fallback:
<span class="stringliteral">"link-symbolic"</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> color:
button.<a href="classIcon.html#a3d2456bbe8dd3ff3b43b4637591b6ed5"
class="code hl_property">color</a>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> anchors.right:
button.mouseArea.right

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>
anchors.verticalCenter: button.verticalCenter

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> }

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span> onPressed:
mouse =\> {

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
<span class="keywordflow">if</span> (mouse.button === Qt.RightButton) {

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span> menu.popup();

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> }

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> }

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span> onClicked:
mouse =\> {

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>
<span class="keywordflow">if</span> (mouse.button !== Qt.RightButton) {

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>
Qt.openUrlExternally(url);

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> }

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> }

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>
QQC2.ToolTip.visible: button.text !== button.url && button.url.length \>
0 && button.mouseArea.containsMouse

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>
QQC2.ToolTip.delay: Platform.Units.toolTipDelay

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>
QQC2.ToolTip.text: button.url

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> QQC2.Menu {

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span> id: menu

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> QQC2.MenuItem
{

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span> text:
qsTr(<span class="stringliteral">"Copy Link to Clipboard"</span>)

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span> icon.name:
<span class="stringliteral">"edit-copy"</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span> onClicked:
KirigamiPrivate.CopyHelperPrivate.copyTextToClipboard(button.url)

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span> }

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span> }

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>}

</div>

<div id="aclassIcon_html" class="ttc">

<div class="ttname">

[Icon](classIcon.html)

</div>

<div class="ttdoc">

Class for rendering an icon supporting many different sources.

</div>

<div class="ttdef">

**Definition** [icon.h:45](icon_8h_source.html#l00044)

</div>

</div>

<div id="aclassIcon_html_a3d2456bbe8dd3ff3b43b4637591b6ed5" class="ttc">

<div class="ttname">

[Icon::color](classIcon.html#a3d2456bbe8dd3ff3b43b4637591b6ed5)

</div>

<div class="ttdeci">

QColor color

</div>

<div class="ttdef">

**Definition** [icon.h:172](icon_8h_source.html#l00172)

</div>

</div>

<div id="aclassUrlButton_html_af6a3d6ede9219a4a25cdc0f087340813"
class="ttc">

<div class="ttname">

[UrlButton::url](classUrlButton.html#af6a3d6ede9219a4a25cdc0f087340813)

</div>

<div class="ttdeci">

string url

</div>

<div class="ttdef">

**Definition** [UrlButton.qml:30](#l00030)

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
