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

styleselector.h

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2021 Arjen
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
7</span><span class="preprocessor">\#ifndef STYLESELECTOR_H</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#define STYLESELECTOR_H</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QStringList\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<QUrl\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="preprocessor">\#include
"kirigamiplatform_export.h"</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="keyword">class </span>QUrl;

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="keyword">namespace </span>Kirigami

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>{

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="keyword">namespace </span>Platform

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>{

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="keyword">class </span>KIRIGAMIPLATFORM_EXPORT
StyleSelector

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>{

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>
<span class="keyword">static</span> QString style();

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>
<span class="keyword">static</span> QStringList styleChain();

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>
<span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> \* Find the URL of a component contained
in a specific submodule.</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>
<span class="keyword">static</span> QUrl
componentUrlForModule(<span class="keyword">const</span> QString
&module, <span class="keyword">const</span> QString &fileName);

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>
<span class="keyword">static</span> QString
resolveFilePath(<span class="keyword">const</span> QString &path);

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>
<span class="keyword">static</span> QString installRoot();

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="preprocessor">\#if
KIRIGAMIPLATFORM_ENABLE_DEPRECATED_SINCE(6, 24)</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
KIRIGAMIPLATFORM_DEPRECATED_VERSION(6, 24,
<span class="stringliteral">"Use componentUrlForModule"</span>)

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> static QUrl
componentUrl(const QString &fileName);

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
KIRIGAMIPLATFORM_DEPRECATED_VERSION(6, 24,
<span class="stringliteral">"No longer used"</span>)

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> static
<span class="keywordtype">void</span> setBaseUrl(const QUrl &baseUrl);

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
KIRIGAMIPLATFORM_DEPRECATED_VERSION(6, 24,
<span class="stringliteral">"Does the same as resolveFilePath
now"</span>)

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> static QString
resolveFileUrl(const QString &path);

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="preprocessor">\#endif</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="keyword">private</span>:

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>
<span class="keyword">inline</span> <span class="keyword">static</span>
QStringList s_styleChain;

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>};

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>}

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>}

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="preprocessor">\#endif
</span><span class="comment">// STYLESELECTOR_H</span>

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
