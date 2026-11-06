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

softwarerectanglenode.h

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2025 Arjen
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
9</span><span class="preprocessor">\#include \<QImage\></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QQuickWindow\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<QSGRenderNode\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="preprocessor">\#include "shadernode.h"</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="keyword">class </span>ShaderMaterial;

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \* A scene graph node that implements
rendering a rectangle with a color and</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \* texture for the software
renderer.</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="keyword">class </span>SoftwareRectangleNode :
<span class="keyword">public</span> QSGRenderNode

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>{

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>
SoftwareRectangleNode();

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>
<span class="keywordtype">void</span> setWindow(QQuickWindow \*window);

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> QRectF rect()
<span class="keyword">const override</span>;

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>
<span class="keywordtype">void</span>
setRect(<span class="keyword">const</span> QRectF &rect);

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>
<span class="keywordtype">void</span>
setColor(<span class="keyword">const</span> QColor &color);

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>
<span class="keywordtype">void</span>
setImage(<span class="keyword">const</span> QImage &image);

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>
<span class="keywordtype">void</span>
setTextureProvider(QSGTextureProvider \*provider);

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>
<span class="keywordtype">void</span> setRadius(qreal radius);

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>
<span class="keywordtype">void</span> setBorderWidth(qreal width);

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>
<span class="keywordtype">void</span>
setBorderColor(<span class="keyword">const</span> QColor &color);

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> RenderingFlags
flags() <span class="keyword">const override</span>;

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
<span class="keywordtype">void</span> preprocess()
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>
<span class="keywordtype">void</span>
render(<span class="keyword">const</span> RenderState \*state)
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="keyword">private</span>:

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>
<span class="keywordtype">void</span> cleanupImageNode();

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> QQuickWindow
\*m_window = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span> QSGImageNode
\*m_imageNode = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
ShaderNode::TextureInfo m_textureInfo;

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> QRectF m_rect;

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
<span class="comment">// QImage m_image;</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> qreal m_radius
= 0.0;

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span> qreal
m_borderWidth = 0.0;

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span> QColor m_color
= Qt::transparent;

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> QColor
m_borderColor = Qt::transparent;

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>};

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
