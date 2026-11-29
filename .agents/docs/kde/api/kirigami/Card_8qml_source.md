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

Card.qml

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
QtQuick.Controls as QQC2

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>import
QtQuick.Layouts

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
QtQuick.Templates as T

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
org.kde.kirigami.controls as KC

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>import
org.kde.kirigami.layouts as KL

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>import "private"
as P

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
16</span><span class="comment"> \qmltype Card</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \inherits AbstractCard</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \brief Card with a standard
layout.</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> Card implements a particular
standardized layout inside an AbstractCard, with</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> pre-defined header and footer
items.</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> The header is an image that can contain
an optional title and icon, accessible</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> via the \l banner grouped
property.</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> The footer will show a series of
ToolButtons (and eventually an overflow menu)</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> representing the \c action property's
actions.</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> Override the \c contentItem with the
content you want to be displayed in the</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> card between the pre-made header and
footer.</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> Overriding the \c header and \c footer
properties is discouraged, as this will</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> result in the \c title, \c icon, and \c
actions properties having no effect.</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> If you want to make your own completely
custom layout, use \l AbstractCard</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> instead.</span>

</div>

<div id="foldopen00039" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00039"></span><span class="lineno">
<a href="classCard.html" class="line">39</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> \since 2.4</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>KC.AbstractCard
{

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> id: root

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> \brief This property holds the clickable
actions that will be available in</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> the footer.</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
<a href="classCard.html#ac27eb4465273df5ecd0a739cbbdf3163"
class="line">48</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> The actions will be represented by a
list of ToolButtons with an overflow</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> menu when not all of them will fit in
the available space.</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
<span class="keyword">property</span> list\<T.Action\>
<a href="classCard.html#ac27eb4465273df5ecd0a739cbbdf3163"
class="code hl_property">actions</a>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> \qmlproperty url
Card::banner.source</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> \qmlproperty string
Card::banner.titleIcon</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> \qmlproperty string
Card::banner.title</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> \qmlproperty Qt.Alignment
Card::banner.titleAlignment</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> \qmlproperty int
Card::banner.titleLevel</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> \qmlproperty QtQuick.Text.wrapMode
Card::banner.titleWrapMode</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> \brief This grouped property controls
the banner image present in the header.</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> It also has the full set of properties
that QtQuick.Image has, such as sourceSize and fillMode.</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> \list</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> \li source: The source for the image. It
understands any URL valid for an Image component.</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> \li titleIcon: The optional icon to put
in the banner, either a freedesktop-compatible</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> icon name (recommended) or any URL
supported by QtQuick.Image.</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> \li title: The title for the banner,
shown as contrasting text over the image.</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> \li titleAlignment: The alignment of the
title inside the image. Default: \c {Qt.AlignTop \|
Qt.AlignLeft}.</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> \li titleLevel: The Kirigami.Heading
level for the title, ranging from 1 (big) to 5 (small). Default: \c
1.</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
<a href="classCard.html#a31683569f18e8b43de48b61d28a91847"
class="line">73</a></span><span class="comment"> \li titleWrapMode:
Whether the header text should be able to wrap. Default: \c
Text.NoWrap.</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> \endlist</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> readonly
<span class="keyword">property</span> alias
<a href="classCard.html#a31683569f18e8b43de48b61d28a91847"
class="code hl_property">banner</a>: bannerImage

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>
Accessible.name:
<a href="classCard.html#a31683569f18e8b43de48b61d28a91847"
class="code hl_property">banner</a>.title

</div>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> header:
KL.Padding {

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span> id: headerItem

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span> topPadding:
-root.topPadding + root.background.border.width

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span> leftPadding:
-root.leftPadding + root.background.border.width

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span> rightPadding:
-root.rightPadding + root.background.border.width

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> bottomPadding:
root.contentItem ? 0 : -root.bottomPadding +
root.background.border.width

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span> contentItem:
P.BannerImage {

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span> id: bannerImage

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span> implicitWidth:
Layout.preferredWidth

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> implicitHeight:
(source.toString().length \> 0 && sourceSize.width \> 0 &&
sourceSize.height \> 0 ? width / (sourceSize.width / sourceSize.height)
: Layout.minimumHeight) + headerItem.topPadding +
headerItem.bottomPadding

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> readonly
<span class="keyword">property</span> real widthWithBorder: width +
root.background.border.width \* 2

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span> readonly
<span class="keyword">property</span> real heightWithBorder: height +
root.background.border.width \* 2

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> readonly
<span class="keyword">property</span> real radiusFromBackground:
root.background.radius - root.background.border.width

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>
corners.topLeftRadius: radiusFromBackground

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>
corners.topRightRadius: radiusFromBackground

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>
corners.bottomLeftRadius: radiusFromBackground

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>
corners.bottomRightRadius: heightWithBorder \< root.height ? 0 :
radiusFromBackground

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span> checkable:
root.checkable

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span> checked:
root.checkable && root.checked

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span> onToggled:
checked =\> {

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span> root.checked =
checked;

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
root.toggled(checked);

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span> }

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span> }

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span> }

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
onHeaderChanged: {

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
<span class="keywordflow">if</span> (!header) {

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> }

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>
header.anchors.topMargin = Qt.binding(() =\> -root.topPadding);

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>
header.anchors.leftMargin = Qt.binding(() =\> -root.leftPadding);

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>
header.anchors.rightMargin = Qt.binding(() =\> -root.rightPadding);

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>
header.anchors.bottomMargin = Qt.binding(() =\> 0);

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span> }

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span> footer:
KC.ActionToolBar {

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span> id:
actionsToolBar

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span> actions:
root.actions

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span> position:
QQC2.ToolBar.Footer

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span> }

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>}

</div>

<div id="aclassCard_html_a31683569f18e8b43de48b61d28a91847" class="ttc">

<div class="ttname">

[Card::banner](classCard.html#a31683569f18e8b43de48b61d28a91847)

</div>

<div class="ttdeci">

alias banner

</div>

<div class="ttdoc">

This grouped property controls the banner image present in the header.

</div>

<div class="ttdef">

**Definition** [Card.qml:73](#l00073)

</div>

</div>

<div id="aclassCard_html_ac27eb4465273df5ecd0a739cbbdf3163" class="ttc">

<div class="ttname">

[Card::actions](classCard.html#ac27eb4465273df5ecd0a739cbbdf3163)

</div>

<div class="ttdeci">

listTAction actions

</div>

<div class="ttdoc">

This property holds the clickable actions that will be available in the
footer.

</div>

<div class="ttdef">

**Definition** [Card.qml:48](#l00048)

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
