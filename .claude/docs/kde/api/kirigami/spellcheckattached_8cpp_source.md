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

spellcheckattached.cpp

</div>

</div>

</div>

<div class="contents">

<div class="fragment">

<div class="line">

<span id="l00001"></span><span class="lineno">
1</span><span class="comment">// SPDX-FileCopyrightText: 2021 Carl
Schwan \<carl@carlschwan.eu\></span>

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
4</span><span class="preprocessor">\#include
"spellcheckattached.h"</span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno">
5</span><span class="preprocessor">\#include \<QQuickItem\></span>

</div>

<div class="line">

<span id="l00006"></span><span class="lineno"> 6</span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno">
7</span>SpellCheckAttached::SpellCheckAttached(QObject \*parent)

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span> :
QObject(parent)

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>{

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>}

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span>SpellCheckAttached::~SpellCheckAttached()

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>{

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>}

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="keywordtype">void</span>
SpellCheckAttached::setEnabled(<span class="keywordtype">bool</span>
enabled)

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>{

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>
<span class="keywordflow">if</span>
(<a href="classSpellCheckAttached.html#a0ce3a3d1debea70deaf230667f60912b"
class="code hl_property">enabled</a> == m_enabled) {

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span> }

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span> m_enabled =
<a href="classSpellCheckAttached.html#a0ce3a3d1debea70deaf230667f60912b"
class="code hl_property">enabled</a>;

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span> Q_EMIT
enabledChanged();

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>}

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="keywordtype">bool</span>
<a href="classSpellCheckAttached.html#a0ce3a3d1debea70deaf230667f60912b"
class="code hl_property">SpellCheckAttached::enabled</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>
<span class="keywordflow">return</span> m_enabled;

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>}

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><a href="classSpellCheckAttached.html"
class="code hl_class">SpellCheckAttached</a>
\*SpellCheckAttached::qmlAttachedProperties(QObject
\*<span class="keywordtype">object</span>)

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>{

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>
<span class="keywordflow">return</span> <span class="keyword">new</span>
SpellCheckAttached(<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>}

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="preprocessor">\#include
"moc_spellcheckattached.cpp"</span>

</div>

<div id="aclassSpellCheckAttached_html" class="ttc">

<div class="ttname">

[SpellCheckAttached](classSpellCheckAttached.html)

</div>

<div class="ttdoc">

This attached property contains hints for spell checker.

</div>

<div class="ttdef">

**Definition**
[spellcheckattached.h:34](spellcheckattached_8h_source.html#l00033)

</div>

</div>

<div id="aclassSpellCheckAttached_html_a0ce3a3d1debea70deaf230667f60912b"
class="ttc">

<div class="ttname">

[SpellCheckAttached::enabled](classSpellCheckAttached.html#a0ce3a3d1debea70deaf230667f60912b)

</div>

<div class="ttdeci">

QML_ELEMENTbool enabled

</div>

<div class="ttdef">

**Definition**
[spellcheckattached.h:52](spellcheckattached_8h_source.html#l00052)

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
