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

PageRowGlobalToolBarUI.qml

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
org.kde.kirigami.templates as KT

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span>KC.AbstractApplicationHeader {

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span> id: header

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span> readonly
property int leftReservedSpace: {

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span> let space =
Platform.Units.smallSpacing;

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>
<span class="keywordflow">if</span> (leftHandleAnchor.visible) {

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span> space +=
leftHandleAnchor.width;

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span> }

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>
<span class="keywordflow">return</span> space

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span> }

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span> readonly
<span class="keyword">property</span>
<span class="keywordtype">int</span> rightReservedSpace:
rightHandleAnchor.visible ? rightHandleAnchor.width +
Platform.Units.smallSpacing : 0

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span> readonly
<span class="keyword">property</span> alias leftHandleAnchor:
leftHandleAnchor

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> readonly
<span class="keyword">property</span> alias rightHandleAnchor:
rightHandleAnchor

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span> readonly
<span class="keyword">property</span>
<span class="keywordtype">bool</span> breadcrumbVisible: layerIsMainRow
&& breadcrumbLoader.active

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> readonly
<span class="keyword">property</span>
<span class="keywordtype">bool</span> layerIsMainRow:
(root.layers.currentItem.hasOwnProperty(<span class="stringliteral">"columnView"</span>))
? root.layers.currentItem.columnView === root.columnView :
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span> readonly
<span class="keyword">property</span> Item currentItem: layerIsMainRow ?
root.columnView : root.layers.currentItem

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> function
\_\_shouldHandleAnchorBeVisible(handleAnchor: Item, drawerProperty:
<span class="keywordtype">string</span>, itemProperty:
<span class="keywordtype">string</span>): bool {

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> if (typeof
applicationWindow !== <span class="stringliteral">"function"</span>) {

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> }

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>
<span class="keyword">const</span> w = applicationWindow();

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>
<span class="keywordflow">if</span> (!w) {

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span> }

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>
<span class="keyword">const</span> drawer = w\[drawerProperty\] as
KT.OverlayDrawer;

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>
<span class="keywordflow">if</span> (!drawer \|\| !drawer.enabled \|\|
!drawer.handleVisible \|\| drawer.handle.handleAnchor !== handleAnchor)
{

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> }

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>
<span class="keyword">const</span> item =
breadcrumbLoader.pageRow?.\[itemProperty\] as Item;

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
<span class="keyword">const</span> style = item?.globalToolBarStyle ??
KC.ApplicationHeaderStyle.None;

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>
<span class="keywordflow">return</span> globalToolBar.canContainHandles
\|\| style === KC.ApplicationHeaderStyle.ToolBar;

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span> }

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>
Primitives.AlignedSize.height: visible ? implicitHeight : 0

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> minimumHeight:
globalToolBar.minimumHeight

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
preferredHeight: globalToolBar.preferredHeight

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> maximumHeight:
globalToolBar.maximumHeight

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
separatorVisible: globalToolBar.separatorVisible

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>
background.visible: breadcrumbLoader.active

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>
Platform.Theme.colorSet: globalToolBar.colorSet

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> Item {

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span> id:
leftHandleAnchor

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> anchors.left:
parent.left

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> visible:
header.\_\_shouldHandleAnchorBeVisible(leftHandleAnchor,
<span class="stringliteral">"globalDrawer"</span>,
<span class="stringliteral">"leadingVisibleItem"</span>)

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span> width: height

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span> height:
parent.height

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span> }

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span> Item {

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> id:
rightHandleAnchor

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> visible:
header.\_\_shouldHandleAnchorBeVisible(rightHandleAnchor,
<span class="stringliteral">"contextDrawer"</span>,
<span class="stringliteral">"trailingVisibleItem"</span>)

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> width: height

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> height:
parent.height

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> }

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> Loader {

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span> id:
breadcrumbLoader

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> anchors.fill:
parent

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>
<span class="keyword">property</span> KC.PageRow pageRow: root

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> asynchronous:
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> active:
header.layerIsMainRow

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span> &&
globalToolBar.actualStyle === KC.ApplicationHeaderStyle.Breadcrumb

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span> &&
header.currentItem

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span> &&
header.currentItem.globalToolBarStyle !== KC.ApplicationHeaderStyle.None

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> source:
Qt.resolvedUrl(<span class="stringliteral">"BreadcrumbControl.qml"</span>)

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> }

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>}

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
