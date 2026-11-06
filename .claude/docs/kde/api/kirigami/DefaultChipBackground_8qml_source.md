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

DefaultChipBackground.qml

</div>

</div>

</div>

<div class="contents">

<div class="fragment">

<div class="line">

<span id="l00001"></span><span class="lineno">
1</span><span class="comment">// SPDX-FileCopyrightText: 2022 Felipe
Kinoshita \<kinofhek@gmail.com\></span>

</div>

<div class="line">

<span id="l00002"></span><span class="lineno">
2</span><span class="comment">// SPDX-License-Identifier:
LGPL-2.0-or-later</span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno"> 3</span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="keyword">import</span> QtQuick

</div>

<div class="line">

<span id="l00005"></span><span class="lineno"> 5</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00006"></span><span class="lineno"> 6</span>import
org.kde.kirigami.templates as KT

</div>

<div class="line">

<span id="l00007"></span><span class="lineno"> 7</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>Rectangle {

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>
<span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="comment"> \brief This property holds the chip's
default background color.</span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span> property color
defaultColor: Platform.Theme.backgroundColor

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>
<span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> \brief This property holds the color of
the Chip's background when it is being pressed.</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \sa QtQuick.AbstractButton::down</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span> property color
pressedColor: Qt.rgba(Platform.Theme.highlightColor.r,
Platform.Theme.highlightColor.g, Platform.Theme.highlightColor.b, 0.3)

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>
<span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \brief This property holds the color of
the Chip's background when it is checked.</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> \sa
QtQuick.AbstractButton::checked</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> property color
checkedColor: Qt.rgba(Platform.Theme.highlightColor.r,
Platform.Theme.highlightColor.g, Platform.Theme.highlightColor.b, 0.2)

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>
<span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> \brief This property holds the chip's
default border color.</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> property color
defaultBorderColor:
Platform.ColorUtils.linearInterpolation(Platform.Theme.backgroundColor,
Platform.Theme.textColor, Platform.Theme.frameContrast)

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>
<span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> \brief This property holds the color of
the Chip's border when it is checked.</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> \sa
QtQuick.AbstractButton::checked</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> property color
checkedBorderColor: Qt.rgba(Platform.Theme.highlightColor.r,
Platform.Theme.highlightColor.g, Platform.Theme.highlightColor.b, 0.9)

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
<span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> \brief This property holds the color of
the Chip's border when it is being pressed.</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> \sa QtQuick.AbstractButton::down</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> property color
pressedBorderColor: Qt.rgba(Platform.Theme.highlightColor.r,
Platform.Theme.highlightColor.g, Platform.Theme.highlightColor.b, 0.7)

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
<span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> \* \brief This property holds the color
of the Chip's border when it is hovered.</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> \* \sa QtQuick.Control::hovered</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> property color
hoveredBorderColor: Platform.Theme.hoverColor

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span> color: {

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> const chip =
parent as KT.Chip

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span> if (chip.down)
{

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span> return
pressedColor

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> } else if
(chip.checked) {

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span> return
checkedColor

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> } else {

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span> return
defaultColor

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> }

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> }

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> border.color: {

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span> const chip =
parent as KT.Chip

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span> if (chip.down)
{

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span> return
pressedBorderColor

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span> } else if
(chip.checked) {

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span> return
checkedBorderColor

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> } else if
(chip.hovered) {

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> return
hoveredBorderColor

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> } else {

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> return
defaultBorderColor

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> }

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> }

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span> border.width: 1

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> radius:
Platform.Units.cornerRadius

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>}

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
