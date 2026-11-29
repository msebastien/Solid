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

IconPropertiesGroup.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2017 Marco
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

<span id="l00008"></span><span class="lineno"> 8</span>import QtQml

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>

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
12</span><span class="comment"> \qmltype IconPropertiesGroup</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment"> \inqmlmodule
org.kde.kirigami.primitives</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> \brief An object to be used as a grouped
property compatible with QtQuickControls "icon" grouped property.</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> Kirigami components which expose an icon
grouped property use this class.</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> Use it if you are writing a component
that exposes an icon that you wish to have an</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> icon property compatible with
QtQuickControls one, with name, source, color,</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> width and height properties.</span>

</div>

<div id="foldopen00021" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00021"></span><span class="lineno">
<a href="classIconPropertiesGroup.html" class="line">21</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \since 6.17</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment">\*/</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>QtObject
{<span class="comment"></span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> \qmlproperty string name</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> This property holds a freedesktop theme
compatible name for the icon.</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> <a
href="classIconPropertiesGroup.html#a00175a0e0d22e25735ff710098b24eba"
class="line">29</a></span><span class="comment"> It is the preferred
source for the icon</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> property string
name

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> \qmlproperty var source</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> <a
href="classIconPropertiesGroup.html#a3409c817a6b1fce805182dae9499cd89"
class="line">36</a></span><span class="comment"> This property can hold
a full path to the icon, a QImage or a QIcon representing</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> the icon. Use this with care and prefer
name when possible</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> property var
source

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> \qmlproperty color color</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> <a
href="classIconPropertiesGroup.html#a16cc3dc6a7a4ce4da3e6d782f4fcd30d"
class="line">43</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> This property holds a color for the
icon.</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> Only monochrome svg icons can be
dynamically recolored.</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span> property color
color: Qt.rgba(0, 0, 0, 0)

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> \qmlproperty real width</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> <a
href="classIconPropertiesGroup.html#adb3425095a9f2c4d29030f909d301bab"
class="line">51</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> This property holds the preferred width
for the icon.</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> This is a size hint for the icon. It
depends from the control implementation</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> how this is enforced or not.</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> property real
width

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> <a
href="classIconPropertiesGroup.html#ae9102157b572b963f927091b892ac62b"
class="line">59</a></span><span class="comment"> \qmlproperty real
height</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> This property holds the preferred height
for the icon.</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> This is a size hint for the icon. It
depends from the control implementation</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> how this is enforced or not.</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span> property real
height

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> \qmlmethod IconPropertiesGroup
IconPropertiesGroup::fromControlsIcon(var icon)</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> \a icon The icon to bind to.</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> This method is used to bind an icon from
a QtQuickControls to an IconPropertiesGroup</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> to have them to be kept in sync, use it
as follows:</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> \qml</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> import QtQuick</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> import QtQuick.Controls as QQC</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> Item {</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> Kirigami.PlaceholderMessage {</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> icon:
icon.fromControlsIcon(button.icon)</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> <a
href="classIconPropertiesGroup.html#a9d04cf1d46441b18b6daf0909fbf244f"
class="line">83</a></span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> QQC.Button {</span>

</div>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> id.button</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> \endqml</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> function
fromControlsIcon(icon) {

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span> name =
Qt.binding(() =\> icon.name)

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> source =
Qt.binding(() =\> icon.source)

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> color =
Qt.binding(() =\> icon.color)

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> width =
Qt.binding(() =\> icon.width)

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span> height =
Qt.binding(() =\> icon.height)

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> return this

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span> }

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>}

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
