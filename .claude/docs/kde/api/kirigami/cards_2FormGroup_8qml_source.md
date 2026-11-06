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

cards/FormGroup.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2026 Marco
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
QtQuick.Layouts

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>import
org.kde.kirigami.controls as KC

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
org.kde.kirigami.layouts as KirigamiLayouts

</div>

<div id="foldopen00012" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00012"></span><span class="lineno">
<a href="classFormGroup.html" class="line">12</a></span>import
org.kde.kirigami.forms.private.templates as FT

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>FT.FormGroup {

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span> id: root

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
<a href="classFormGroup.html#a3a1ec00c77b987419626bca930c373dc"
class="line">17</a></span> Layout.fillWidth: true

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span> default
property alias entries: innerLayout.data

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>
<span class="comment">// remove the margins in order to not have
relayouting loops</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span> implicitWidth:
Math.max(Platform.Units.gridUnit \* 30, layout.implicitWidth -
Layout.leftMargin - Layout.rightMargin)

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span> implicitHeight:
layout.implicitHeight

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>

</div>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span> readonly
property real \_\_maxTextLabelWidth: innerLayout.labelWidth

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> property alias
\_\_assignedWidthForLabels: innerLayout.\_\_assignedWidthForLabels

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>
KirigamiLayouts.HeaderFooterLayout {

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> id: layout

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span> anchors.fill:
parent

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> property bool
compactMargins: parentLayout.width \>= parentLayout.parent.width

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> property
ColumnLayout parentLayout: root.parent as ColumnLayout

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> spacing:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> header:
KC.Heading {

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> level: 5

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> leftPadding:
Platform.Units.cornerRadius + (layout.compactMargins ?
Platform.Units.largeSpacing : 0)

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> font.weight:
Font.DemiBold

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span> visible:
text.length \> 0

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> text:
root.title

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span> }

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span> contentItem:
KC.AbstractCard {

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> padding: 0

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> implicitWidth:
innerLayout.implicitWidth + \_\_assignedWidthForLabels

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> rightInset:
layout.compactMargins ? -Platform.Units.largeSpacing : 0

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> leftInset:
rightInset

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span> contentItem:
ColumnLayout {

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span> id: innerLayout

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> property real
labelWidth: 0

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> property real
\_\_assignedWidthForLabels: 0

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
onImplicitWidthChanged: {

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> let w = 0;

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
<span class="keywordflow">for</span> (let entry of children) {

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span> w = Math.max(w,
entry?.\_\_textLabelWidth ?? 0);

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> }

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span> labelWidth = w;

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> }

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span> spacing: 0

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> }

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> }

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> }

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>}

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
