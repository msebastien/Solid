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

controls/Avatar.qml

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
QtQuick.Controls as QQC

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>import
org.kde.kirigami.templates as KT

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
org.kde.kirigami.platform as Platform

</div>

<div id="foldopen00011" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00011"></span><span class="lineno">
<a href="classAvatar.html" class="line">11</a></span>import
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>KT.Avatar {

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span> id: root

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>

</div>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span> padding: 1

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span> contentItem:
Item {

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span> QQC.Label {

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span> anchors.fill:
parent

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span> visible:
avatarImage.status !== Image.Ready

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span> text:
Primitives.NameUtils.initialsFromString(root.name)

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> textFormat:
Text.PlainText

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> color:
root.color

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> fontSizeMode:
Text.Fit

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>
verticalAlignment: Text.AlignVCenter

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>
horizontalAlignment: Text.AlignHCenter

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> }

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> Primitives.Icon
{

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> anchors.fill:
parent

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>
anchors.margins: Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> source:
root.icon.name \|\| root.icon.source

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span> visible:
avatarImage.status !== Image.Ready &&
Primitives.NameUtils.isStringUnsuitableForInitials(root.name)

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span> color:
root.color

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span> }

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> Image {

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> id: avatarImage

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span> anchors.fill:
parent

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> visible: status
=== Image.Ready

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span> source:
root.source

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> cache:
root.cache

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span> asynchronous:
root.asynchronous

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span> sourceSize:
root.sourceSize

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span> fillMode:
Image.PreserveAspectCrop

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> mipmap: true

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> layer {

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> enabled:
GraphicsInfo.api !== GraphicsInfo.Software

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> effect:
Primitives.ShadowedTexture {

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span> radius:
Math.min(width, height)

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span> }

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span> }

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span> }

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span> }

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> background:
Rectangle {

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> visible:
!root.\_\_showImage

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> anchors.fill:
parent

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> radius:
Math.min(width, height)

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span> border.width: 1

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> border.color:
root.color

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span> color:
Platform.ColorUtils.tintWithAlpha(Platform.Theme.backgroundColor,
border.color, 0.07)

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> }

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>}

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
