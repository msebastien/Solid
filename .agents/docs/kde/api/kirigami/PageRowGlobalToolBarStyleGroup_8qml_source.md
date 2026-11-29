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

PageRowGlobalToolBarStyleGroup.qml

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
org.kde.kirigami.layouts as KL

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>QtObject {

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span> id:
globalToolBar

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span> property int
style: KC.ApplicationHeaderStyle.None

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span> readonly
property int actualStyle: {

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span> if (style ===
KC.ApplicationHeaderStyle.Auto) {

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span> if
(!Platform.Settings.isMobile) {

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span> return
KC.ApplicationHeaderStyle.ToolBar

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span> } else if
(root.wideMode) {

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span> return
KC.ApplicationHeaderStyle.Titles

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span> } else {

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span> return
KC.ApplicationHeaderStyle.Breadcrumb

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span> }

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> }

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> return style;

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span> }

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>
<span class="comment">/\* @property
kirigami::ApplicationHeaderStyle::NavigationButtons \*/</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>
<span class="keyword">property</span>
<span class="keywordtype">int</span> showNavigationButtons:
(!Platform.Settings.isMobile \|\| Qt.platform.os ===
<span class="stringliteral">"ios"</span>)

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> ?
(KC.ApplicationHeaderStyle.ShowBackButton \|
KC.ApplicationHeaderStyle.ShowForwardButton)

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> :
KC.ApplicationHeaderStyle.NoNavigationButtons

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span> separatorVisible:
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>
<span class="comment">//Unfortunately we can't access
pageRow.globalToolbar.Platform.Theme directly in a declarative
way</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>
<span class="keyword">property</span>
<span class="keywordtype">int</span> colorSet: Platform.Theme.Header

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>
<span class="comment">// whether or not the header should be</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>
<span class="comment">// "pushed" back when scrolling using the</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
<span class="comment">// touch screen</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span> hideWhenTouchScrolling:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>
<span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> \* If true, when any kind of toolbar is
shown, the drawer handles will be shown inside the toolbar, if they're
present</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span> canContainHandles:
<span class="keyword">true</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
<span class="keyword">property</span>
<span class="keywordtype">int</span> toolbarActionAlignment:
Qt.AlignRight

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>
<span class="keyword">property</span>
<span class="keywordtype">int</span> toolbarActionHeightMode:
KL.ToolBarLayout.ConstrainIfLarger

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
<span class="keyword">property</span> real minimumHeight: 0

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>
<span class="comment">// NOTE: This 40 comes from Breeze but there are
not magic units to get it from for now</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
<span class="keyword">property</span> real preferredHeight:
(Platform.Settings.style ===
<span class="stringliteral">"Material"</span> ?
Platform.Units.largeSpacing \* 8 : 40 + 6)

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> + (safeArea ?
safeArea.margins.top : 0) <span class="comment">// 6 is
ToolBar_ItemMargin in BreezeMetrics</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
<span class="keyword">property</span> real maximumHeight:
preferredHeight

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>
<span class="comment">// Sets the minimum leading padding for the title
in a page header</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
<span class="keyword">property</span>
<span class="keywordtype">int</span> titleLeftPadding:
Platform.Units.gridUnit

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
<span class="comment">// safe area margins from the item containing the
toolbar</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>
<span class="keyword">property</span> SafeArea safeArea

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>}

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
