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

SubtitleDelegate.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2023 Arjen
Hiemstra \<ahiemstra@heimr.nl\></span>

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
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="comment"> \qmltype SubtitleDelegate</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment"> \inqmlmodule
org.kde.kirigami.delegates</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> \brief A convenience wrapper combining
QtQuick Controls ItemDelegate and IconTitleSubtitle.</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> This is an intentionally minimal wrapper
that replaces the ItemDelegate's</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> contentItem with an IconTitleSubtitle
and adds a subtitle property.</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> If you wish to customize the layout
further, create your own ItemDelegate</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> subclass with the contentItem property
set to the content of your choice.</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> This can include IconTitleSubtitle
inside a Layout, for example.</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \note If you don't need a subtitle, use
ItemDelegate directly.</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> \sa TitleSubtitle</span>

</div>

<div id="foldopen00027" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00027"></span><span class="lineno">
<a href="classSubtitleDelegate.html" class="line">27</a></span><span class="comment">
\sa IconTitleSubtitle</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span>QQC2.ItemDelegate {

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> id: delegate

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>
<span class="comment">// Developer note: This is intentional kept
incredibly minimal as we want to</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>
<span class="comment">// reuse as much of upstream ItemDelegate as
possible, the only extra thing</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>
<span class="comment">// being the subtitle property. Should that ever
become an upstream feature,</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>
<span class="comment">// these controls will be removed in favour of
using upstream's implementation</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>
<span class="comment">// directly.</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
<a href="classSubtitleDelegate.html#ac41cc5480f46c11ac53b1cd76cce2085"
class="line">37</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> The subtitle to display.</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span> property string
subtitle

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>
QQC2.ToolTip.text: text + (subtitle.length \> 0 ? "\n\n" +
<a href="classSubtitleDelegate.html#ac41cc5480f46c11ac53b1cd76cce2085"
class="code hl_property">subtitle</a> :
<span class="stringliteral">""</span>)

</div>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
QQC2.ToolTip.visible: (Platform.Settings.tabletMode ? down : hovered) &&
(contentItem?.truncated ?? false)

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>
QQC2.ToolTip.delay: Platform.Units.toolTipDelay

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span> contentItem:
<a href="classIconTitleSubtitle.html"
class="code hl_class">IconTitleSubtitle</a> {

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> icon:
icon.fromControlsIcon(delegate.icon)

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> title:
delegate.text

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
<a href="classSubtitleDelegate.html#ac41cc5480f46c11ac53b1cd76cce2085"
class="code hl_property">subtitle</a>:
delegate.<a href="classSubtitleDelegate.html#ac41cc5480f46c11ac53b1cd76cce2085"
class="code hl_property">subtitle</a>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> selected:
delegate.highlighted \|\| delegate.down

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span> font:
delegate.font

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span> }

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>}

</div>

<div id="aclassIconTitleSubtitle_html" class="ttc">

<div class="ttname">

[IconTitleSubtitle](classIconTitleSubtitle.html)

</div>

<div class="ttdoc">

A simple item containing an icon, title and subtitle.

</div>

<div class="ttdef">

**Definition**
[IconTitleSubtitle.qml:60](IconTitleSubtitle_8qml_source.html#l00060)

</div>

</div>

<div id="aclassSubtitleDelegate_html_ac41cc5480f46c11ac53b1cd76cce2085"
class="ttc">

<div class="ttname">

[SubtitleDelegate::subtitle](classSubtitleDelegate.html#ac41cc5480f46c11ac53b1cd76cce2085)

</div>

<div class="ttdeci">

string subtitle

</div>

<div class="ttdef">

**Definition** [SubtitleDelegate.qml:37](#l00037)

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
