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

texturecache.cpp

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2011 Marco
Martin \<mart@kde.org\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment"> \* SPDX-FileCopyrightText: 2014 Aleix Pol
Gonzalez \<aleixpol@blue-systems.com\></span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="comment"> \* SPDX-FileCopyrightText: 2020 Carson
Black \<uhhadd@gmail.com\></span>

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
9</span><span class="preprocessor">\#include "texturecache.h"</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<QImage\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span>std::shared_ptr\<QSGTexture\>
TextureCache::loadTexture(QQuickWindow \*window,
<span class="keyword">const</span> QImage &image,
QQuickWindow::CreateTextureOptions options)

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>{

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>
<span class="keywordflow">if</span> (image.isNull()) {

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span> }

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>
<span class="keyword">auto</span> <span class="keywordtype">id</span> =
qMakePair(image.cacheKey(), window);

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>
std::shared_ptr\<QSGTexture\> texture =
s_cache.value(<span class="keywordtype">id</span>).lock();

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>
<span class="keywordflow">if</span> (!texture) {

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>
<span class="keyword">auto</span> cleanAndDelete = \[id\](QSGTexture
\*texture) {

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>
s_cache.remove(<span class="keywordtype">id</span>);

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>
<span class="keyword">delete</span> texture;

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> };

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span> texture =
std::shared_ptr\<QSGTexture\>(window-\>createTextureFromImage(image,
options), cleanAndDelete);

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> s_cache\[id\] =
texture;

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span> }

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>
<span class="comment">// if we have a cache in an atlas but our request
cannot use an atlassed texture</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>
<span class="comment">// create a new texture and use that</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>
<span class="comment">// don't use removedFromAtlas() as that requires
keeping a reference to the non atlased version</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>
<span class="keywordflow">if</span> (!(options &
QQuickWindow::TextureCanUseAtlas) && texture-\>isAtlasTexture()) {

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> texture =
std::shared_ptr\<QSGTexture\>(window-\>createTextureFromImage(image,
options));

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> }

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
<span class="keywordflow">return</span> texture;

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>}

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span>std::shared_ptr\<QSGTexture\>
TextureCache::loadTexture(QQuickWindow \*window,
<span class="keyword">const</span> QImage &image)

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>{

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>
<span class="keywordflow">return</span> loadTexture(window, image, {});

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>}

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
