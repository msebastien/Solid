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

actionhelper.cpp

</div>

</div>

</div>

<div class="contents">

<div class="fragment">

<div class="line">

<span id="l00001"></span><span class="lineno">
1</span><span class="comment">// SPDX-FileCopyrightText: 2024 Carl
Schwan \<carl@carlschwan.eu\></span>

</div>

<div class="line">

<span id="l00002"></span><span class="lineno">
2</span><span class="comment">// SPDX-License-Identifier:
LGPL-2.1-or-later</span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno"> 3</span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="preprocessor">\#include "actionhelper.h"</span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno"> 5</span>

</div>

<div class="line">

<span id="l00006"></span><span class="lineno">
6</span>ActionHelper::ActionHelper(QObject \*parent)

</div>

<div class="line">

<span id="l00007"></span><span class="lineno"> 7</span> :
QObject(parent)

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>{

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>}

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>QString
ActionHelper::nativeKey(<span class="keyword">const</span> QKeySequence
&keys)

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>{

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>
<span class="keywordflow">return</span> keys.toString();

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>}

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>QString
ActionHelper::iconName(<span class="keyword">const</span> QIcon
&icon)<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>
<span class="keywordflow">return</span> icon.name();

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>}

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span>QList\<QKeySequence\> ActionHelper::alternateShortcuts(QAction
\*action)<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>
<span class="keywordflow">if</span> (!action \|\|
action-\>shortcuts().length() \<= 1) {

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>
<span class="keywordflow">return</span> {};

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>
<span class="keywordflow">return</span> action-\>shortcuts().mid(1);

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span> }

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>}

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="preprocessor">\#include
"moc_actionhelper.cpp"</span>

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
