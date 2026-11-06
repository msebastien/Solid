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

ListSectionHeader.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2019 Björn
Feber \<bfeber@protonmail.com\></span>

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
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>import
org.kde.kirigami.controls as KC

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
15</span><span class="comment"> \qmltype ListSectionHeader</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \brief A section delegate for the
primitive ListView component.</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> It's intended to make all listviews look
coherent.</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> Any additional content items will be
positioned in a row at the trailing side</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> of this component.</span>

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
27</span><span class="comment"> import QtQuick</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> import QtQuick.Controls as QQC2</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> ListView {</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> section.delegate:
Kirigami.ListSectionHeader {</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> text: section</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> QQC2.Button {</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> text: "Button 1"</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> QQC2.Button {</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> text: "Button 2"</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> }</span>

</div>

<div id="foldopen00043" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00043"></span><span class="lineno">
<a href="classListSectionHeader.html" class="line">43</a></span><span class="comment">
\endcode</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span>QQC2.ItemDelegate {

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span> id: listSection

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> \brief This property sets the text of
the ListView's section header.</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> \a string label</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
<a href="classListSectionHeader.html#a7175852485a8f274a23f2523c97109fb"
class="line">52</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> \deprecated\[6.2\] Use base type's
AbstractButton::text property directly</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span> @Deprecated {
reason: "Use base type's AbstractButton::text property directly" }

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>
<span class="keyword">property</span> alias label: listSection.text

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>
<span class="keywordflow">default</span>
<span class="keyword">property</span> alias \_contents: rowLayout.data

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> hoverEnabled:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>

</div>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
activeFocusOnTab: <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span> icon {

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span> width:
Platform.Units.iconSizes.smallMedium

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> height:
Platform.Units.iconSizes.smallMedium

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> }

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>
<span class="comment">// we do not need a background</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> background:
Item {}

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span> topPadding:
Platform.Units.largeSpacing + Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>
Accessible.role: Accessible.Heading

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span> contentItem:
RowLayout {

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> id: rowLayout

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> spacing:
Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> Primitives.Icon
{

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>
Layout.alignment: Qt.AlignVCenter

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span> implicitWidth:
listSection.icon.width

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span> implicitHeight:
listSection.icon.height

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span> color:
listSection.icon.color

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span> source:
listSection.icon.name.length \> 0 ? listSection.icon.name :
listSection.icon.source

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> visible: valid

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> }

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span> KC.Heading {

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>
Layout.maximumWidth: rowLayout.width

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>
Layout.alignment: Qt.AlignVCenter

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> opacity: 0.75

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> level: 5

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> type:
KC.Heading.Primary

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span> text:
listSection.text

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> elide:
Text.ElideRight

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>
<span class="comment">// we override the Primary type's font weight
(DemiBold) for Bold for contrast with small text</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> font.weight:
Font.Bold

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>
Accessible.ignored: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span> }

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
Primitives.Separator {

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>
Layout.alignment: Qt.AlignVCenter

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
Accessible.ignored: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span> }

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span> }

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>}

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
