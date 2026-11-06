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

flat/FormGroup.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2025 Marco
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
org.kde.kirigami.controls as KirigamiControls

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
org.kde.kirigami.forms.private.templates as FT

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>FT.FormGroup {

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span> id: root

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>
Layout.fillWidth: true

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>
<span class="comment">// Don't document this, should never be used
directly</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span> default
property alias entries: innerLayout.data

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span> implicitWidth:
layout.implicitWidth

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span> implicitHeight:
layout.implicitHeight

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>
<span class="comment">// Internal</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> readonly
property real \_\_maxTextLabelWidth: innerLayout.labelWidth

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>
<span class="comment">// Internal</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> property real
\_\_assignedWidthForLabels: 0

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>
<span class="comment">// Internal</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> readonly
property real \_\_formSpacing: root.parent?.spacing ??
Platform.Units.largeSpacing + Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> ColumnLayout {

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> id: layout

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> anchors.fill:
parent

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> spacing: 0

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>
Primitives.Separator {

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span> visible:
root.parent?.visibleChildren\[0\] !== root && root.title.length === 0

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>
Layout.fillWidth: true

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span> Layout.margins:
Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
Layout.topMargin: root.\_\_formSpacing

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>
Layout.bottomMargin: root.\_\_formSpacing

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> }

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
KirigamiControls.Heading {

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>
Layout.fillWidth: true

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>
Layout.topMargin: root.\_\_formSpacing

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
Layout.bottomMargin: Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> level: 3

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>
horizontalAlignment: Text.AlignHCenter

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span> type:
KirigamiControls.Heading.Primary

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> visible:
text.length \> 0

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span> text:
root.title

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span> }

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> ColumnLayout {

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span> id: innerLayout

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>
Layout.fillWidth: true

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
Layout.fillHeight: true

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>
Layout.preferredWidth: innerLayout.implicitWidthWithInvisible +
root.\_\_assignedWidthForLabels

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
Layout.preferredHeight: innerLayout.implicitHeight

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> property real
labelWidth: 0

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>
<span class="comment">// Consider also invisible items when</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span> property real
implicitWidthWithInvisible: 0

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>
onImplicitWidthChanged: {

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span> let w = 0;

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>
implicitWidthWithInvisible = 0

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>
<span class="keywordflow">for</span> (let entry of children) {

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> w = Math.max(w,
entry?.\_\_textLabelWidth ?? 0);

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>
implicitWidthWithInvisible = Math.max(implicitWidthWithInvisible,
entry.implicitWidth, entry.Layout.preferredWidth)

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> }

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> labelWidth = w;

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> }

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span> spacing:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> }

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span> }

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>}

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
