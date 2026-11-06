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

shadowedtexture.h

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2020 Arjen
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
7</span><span class="preprocessor">\#pragma once</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include
"shadowedrectangle.h"</span>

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
12</span><span class="comment"> \* \qmltype ShadowedTexture</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment"> \* \inqmlmodule
org.kde.kirigami.primitives</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> \* \brief A rectangle with a shadow,
using a Item as texture.</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \* This item will render a source item,
with a shadow below it. The rendering is done</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \* using distance fields, which provide
greatly improved performance. The shadow is</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \* rendered outside of the item's
bounds, so the item's width and height are the</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \* rectangle's width and height.</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \* \inherits ShadowedRectangle</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \* \since 5.69</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00026" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00026"></span><span class="lineno">
<a href="classShadowedTexture.html" class="line">26</a></span><span class="keyword">class
</span>ShadowedTexture : <span class="keyword">public</span>
ShadowedRectangle

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>{

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> Q_OBJECT

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span> QML_ELEMENT

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> \* \qmlproperty Item
ShadowedTexture::source</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> \* This property holds the source item
that will get rendered with the</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> \* shadow.</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
<a href="classShadowedTexture.html#ab8c8217f59f95104af149e8d2562a089"
class="line">37</a></span> Q_PROPERTY(QQuickItem
\*<a href="classShadowedTexture.html#ab8c8217f59f95104af149e8d2562a089"
class="code hl_property">source</a> READ
<a href="classShadowedTexture.html#ab8c8217f59f95104af149e8d2562a089"
class="code hl_property">source</a> WRITE setSource NOTIFY sourceChanged
FINAL)

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>
ShadowedTexture(QQuickItem \*parent =
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
~ShadowedTexture() <span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> QQuickItem
\*<a href="classShadowedTexture.html#ab8c8217f59f95104af149e8d2562a089"
class="code hl_property">source</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
<span class="keywordtype">void</span> setSource(QQuickItem \*newSource);

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> Q_SIGNAL
<span class="keywordtype">void</span> sourceChanged();

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="keyword">protected</span>:

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> QSGNode
\*updatePaintNode(QSGNode \*node, QQuickItem::UpdatePaintNodeData
\*data) <span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="keyword">private</span>:

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> QQuickItem
\*m_source = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
<span class="keywordtype">bool</span> m_sourceChanged =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>};

</div>

</div>

<div id="aclassShadowedTexture_html_ab8c8217f59f95104af149e8d2562a089"
class="ttc">

<div class="ttname">

[ShadowedTexture::source](classShadowedTexture.html#ab8c8217f59f95104af149e8d2562a089)

</div>

<div class="ttdeci">

QML_ELEMENTQQuickItem \* source

</div>

<div class="ttdef">

**Definition** [shadowedtexture.h:37](#l00037)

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
