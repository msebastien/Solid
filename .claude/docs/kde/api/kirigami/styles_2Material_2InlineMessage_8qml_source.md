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

styles/Material/InlineMessage.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2018 Eike Hein
\<hein@kde.org\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment"> \* SPDX-FileCopyrightText: 2018 Marco
Martin \<mart@kde.org\></span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="comment"> \* SPDX-FileCopyrightText: 2018 Kai Uwe
Broulik \<kde@privat.broulik.de\></span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno">
5</span><span class="comment"> \* SPDX-FileCopyrightText: 2026 Carl
Schwan \<carl@carlschwan.eu\></span>

</div>

<div class="line">

<span id="l00006"></span><span class="lineno">
6</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno">
7</span><span class="comment"> \* SPDX-License-Identifier:
LGPL-2.0-or-later</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>pragma
ComponentBehavior: Bound

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="keyword">import</span> QtQuick

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>import
QtQuick.Controls.Material

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>import
org.kde.kirigami.controls as KC

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>import
org.kde.kirigami.templates as KT

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>KT.InlineMessage
{

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span> id: root

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span> readonly
property int \_severityColor: {

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span> switch (type) {

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span> case
KC.MessageType.Positive:

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span> return
Material.Green;

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>
<span class="keywordflow">case</span> KC.MessageType.Warning:

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>
<span class="keywordflow">return</span> Material.Orange;

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>
<span class="keywordflow">case</span> KC.MessageType.Error:

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>
<span class="keywordflow">return</span> Material.Red;

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>
<span class="keywordflow">default</span>:

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>
<span class="keywordflow">return</span> Material.LightBlue;

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> }

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> }

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> readonly
<span class="keyword">property</span>
<span class="keywordtype">bool</span> \_dark: Material.theme ===
Material.Dark

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> readonly
<span class="keyword">property</span> color \_iconColor:
Material.color(\_severityColor, \_dark ? Material.Shade200 :
Material.Shade700)

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> leftInset:
Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> rightInset:
Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span> leftPadding:
leftInset + Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> rightPadding:
rightInset + Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>
verticalPadding: Platform.Units.smallSpacing \* 2

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>
Platform.Theme.inherit: <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>
Platform.Theme.textColor: Material.color(\_severityColor, \_dark ?
Material.Shade100 : Material.Shade900)

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> icon.color:
\_iconColor

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span> background:
Rectangle {

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span> border.width: 0

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> color:
Qt.tint(root.Material.background, Qt.alpha(root.\_iconColor, 0.12))

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> radius:
Platform.Units.cornerRadius

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span> }

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>}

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
