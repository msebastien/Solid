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

templates/Avatar.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2020 Carson
Black \<uhhadd@gmail.com\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment"> \* SPDX-FileCopyrightText: 2023 ivan
tkachenko \<me@ratijas.tk\></span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="comment"> \* SPDX-FileCopyrightText: 2026 Marco
Martin \<mart@kde.org\></span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno">
5</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00006"></span><span class="lineno">
6</span><span class="comment"> \* SPDX-License-Identifier:
LGPL-2.0-or-later</span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno">
7</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="keyword">import</span> QtQuick

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
QtQuick.Templates as T

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
QtQuick.Controls as QQC

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>import
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> \qmltype Avatar</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \brief An element that represents a
user, either with initials, an icon, or a profile image.</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>T.Control {

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span> id: root

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment">//BEGIN
properties</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> \brief This property holds the given
name of a user.</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
<a href="classAvatar.html#a8b66ef7722f29a46abb8de8c988474c2"
class="line">27</a></span><span class="comment"> The user's name will be
used for generating initials and to provide the</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> accessible name for assistive
technology.</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> property string
name

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
<a href="classAvatar.html#a99342b9a28c373892cda1ded2e0b229b"
class="line">33</a></span><span class="comment"> \qmlproperty url
source</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> \brief This property holds the source of
the user's profile picture; an image.</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> \sa {Image::source}
{Image.source}</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> property string
source

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> \qmlproperty string
Page::icon.name</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> \qmlproperty string
Page::icon.source</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> \qmlproperty int Page::icon.width</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
<a href="classAvatar.html#a3433052e85a7dd2dae1520406b37d2b5"
class="line">43</a></span><span class="comment"> \qmlproperty int
Page::icon.height</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> \qmlproperty color
Page::icon.color</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> \brief This holds the icon that
represents this page.</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> property
Primitives.IconPropertiesGroup icon: Primitives.IconPropertiesGroup {

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
<a href="classAvatar.html#a760499a9d6e4480b0a05de838f036fd2"
class="line">49</a></span> name: "user"

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span> }

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> \qmlproperty bool cache</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \brief This property sets whether the
provided image should be cached.</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> \sa {Image::cache} {Image.cache}</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
<a href="classAvatar.html#a0fa177a3fcb161dc04bb1e825cc39cb0"
class="line">56</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classAvatar.html#a760499a9d6e4480b0a05de838f036fd2"
class="code hl_property">cache</a>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> \qmlproperty bool asynchronous</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> \brief Load the image
asynchronously.</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
<a href="classAvatar.html#a17f985c69b7e0dfc8fef2806b744c268"
class="line">62</a></span><span class="comment"> \sa
{Image::asynchronous} {Image.asynchronous}</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> \since 1.7.0</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classAvatar.html#a0fa177a3fcb161dc04bb1e825cc39cb0"
class="code hl_property">asynchronous</a>:
<span class="keyword">true</span>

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
<a href="classAvatar.html#ad717d844ddfbce8d8893caa3c2a0e4d8"
class="line">68</a></span><span class="comment"> \qmlproperty int
sourceSize</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> \brief This property holds the source
size of the user's profile picture.</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> \sa {Image::sourceSize}
{Image.sourceSize}</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>
<span class="keyword">property</span> size
<a href="classAvatar.html#a17f985c69b7e0dfc8fef2806b744c268"
class="code hl_property">sourceSize</a>: {

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> width: width

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span> height: height

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> }

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"> \brief This property holds the color to
use for this avatar.</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> If not explicitly set, this defaults to
generating a color from the name.</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>
<span class="keyword">property</span> color color:
Primitives.NameUtils.colorsFromString(name)

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span> implicitWidth:
Platform.Units.iconSizes.large

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span> implicitHeight:
Platform.Units.iconSizes.large

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>
Accessible.role: Accessible.Graphic

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
Accessible.name: name

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>}

</div>

<div id="aclassAvatar_html_a0fa177a3fcb161dc04bb1e825cc39cb0"
class="ttc">

<div class="ttname">

[Avatar::asynchronous](classAvatar.html#a0fa177a3fcb161dc04bb1e825cc39cb0)

</div>

<div class="ttdeci">

bool asynchronous

</div>

<div class="ttdoc">

Load the image asynchronously.

</div>

<div class="ttdef">

**Definition** [templates/Avatar.qml:56](#l00056)

</div>

</div>

<div id="aclassAvatar_html_a17f985c69b7e0dfc8fef2806b744c268"
class="ttc">

<div class="ttname">

[Avatar::sourceSize](classAvatar.html#a17f985c69b7e0dfc8fef2806b744c268)

</div>

<div class="ttdeci">

size sourceSize

</div>

<div class="ttdoc">

This property holds the source size of the user's profile picture.

</div>

<div class="ttdef">

**Definition** [templates/Avatar.qml:62](#l00062)

</div>

</div>

<div id="aclassAvatar_html_a760499a9d6e4480b0a05de838f036fd2"
class="ttc">

<div class="ttname">

[Avatar::cache](classAvatar.html#a760499a9d6e4480b0a05de838f036fd2)

</div>

<div class="ttdeci">

bool cache

</div>

<div class="ttdoc">

This property sets whether the provided image should be cached.

</div>

<div class="ttdef">

**Definition** [templates/Avatar.qml:49](#l00049)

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
