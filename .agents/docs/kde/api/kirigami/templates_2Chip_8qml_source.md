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

templates/Chip.qml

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
QtQuick.Templates as T

</div>

<div class="line">

<span id="l00006"></span><span class="lineno">
6</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno">
7</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="comment"> \qmltype Chip</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="comment"> \inherits AbstractButton</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="comment"> \brief A compact element that represents
an attribute, action, or filter.</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"> Should be used in a group of multiple
elements. e.g when displaying tags in a image viewer.</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> Example usage:</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \image ChipExample.png</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \qml</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> import QtQuick</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> Flow {</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> spacing:
Kirigami.Units.largeSpacing</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> ListModel {</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> id: chipsModel</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> ListElement { text: "One"; closable:
true }</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> ListElement { text: "Two"; closable:
true }</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> ListElement { text: "Info One";
closable: false; interactive: false }</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> ListElement { text: "Info Two";
closable: false; interactive: false }</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> ListElement { text: "Option One";
closable: false; interactive: true }</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> ListElement { text: "Option Two";
closable: false; interactive: true }</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> Repeater {</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> model: chipsModel</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> Kirigami.Chip {</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> required property var model</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> text: model.text</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> icon.name: "tag-symbolic"</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> closable: model.closable</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> interactive: model.interactive</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> onClicked: {</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> // ...</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> onRemoved: {</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> // ...</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> \endqml</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> \since 2.19</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>T.AbstractButton
{

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span> id: chip

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>
<span class="comment">// TODO qdoc this should be a property of the
template</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> \qmlproperty Label
Chip::labelItem</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> \brief This property holds the label
item; used for accessing the usual Text properties.</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
<a href="classChip.html#a52d1f981b391bed04cbf0df6cf56186e"
class="line">70</a></span><span class="comment"> \brief This property
holds whether or not to display a close button.</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> default: \c true</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span> property bool
closable: true

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
<a href="classChip.html#a62da1517deb7cde4498aef5e9a7b2dcb"
class="line">76</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> \brief This property holds whether the
icon should be masked or not. This controls the Kirigami.Icon.isMask
property.</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"> default: \c false</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> property bool
iconMask: false

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
<a href="classChip.html#ab5cc3dbc921c9368aeebc58aaf005279"
class="line">82</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> \brief This property holds whether the
Chip should react to input or not. If set to false, click and hover
events will be ignored.</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
<a href="classChip.html#a7cea992df440dd10c6a62b619bfc7128"
class="line">86</a></span><span class="comment"> default: \c true</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span> property bool
interactive: true

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> \brief This signal is emitted when the
close button has been clicked.</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> signal
removed()

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>}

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
