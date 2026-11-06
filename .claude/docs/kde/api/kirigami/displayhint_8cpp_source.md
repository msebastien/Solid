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

displayhint.cpp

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2016 Marco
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
7</span><span class="preprocessor">\#include "displayhint.h"</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include
"moc_displayhint.cpp"</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<QVariant\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>

</div>

<div id="foldopen00013" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00013"></span><span class="lineno">
<a href="classDisplayHint.html#a67ad4f5c71514b2558a36a86a0786751"
class="line">13</a></span><span class="keywordtype">bool</span>
<a href="classDisplayHint.html#a67ad4f5c71514b2558a36a86a0786751"
class="code hl_function">DisplayHint::displayHintSet</a>(DisplayHints
values, Hint hint)

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>{

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>
<span class="keywordflow">return</span>
<a href="classDisplayHint.html#a4666e851b1e12b9a15ca16cb5ec8e6e4"
class="code hl_function">isDisplayHintSet</a>(values, hint);

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>}

</div>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>

</div>

<div id="foldopen00018" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00018"></span><span class="lineno">
<a href="classDisplayHint.html#a7a07d08ee27dbcec71ffd9b93b961d0d"
class="line">18</a></span><span class="keywordtype">bool</span>
<a href="classDisplayHint.html#a67ad4f5c71514b2558a36a86a0786751"
class="code hl_function">DisplayHint::displayHintSet</a>(QObject
\*<span class="keywordtype">object</span>, DisplayHint::Hint hint)

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>{

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>
<span class="keywordflow">if</span>
(\!<span class="keywordtype">object</span>) {

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span> }

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>
<span class="keyword">auto</span> <span class="keyword">property</span>
=
<span class="keywordtype">object</span>-\>property(<span class="stringliteral">"displayHint"</span>);

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>
<span class="keywordflow">if</span> (property.isValid()) {

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>
<span class="keywordflow">return</span>
<a href="classDisplayHint.html#a4666e851b1e12b9a15ca16cb5ec8e6e4"
class="code hl_function">isDisplayHintSet</a>(DisplayHints{<span class="keyword">property</span>.toInt()},
hint);

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span> }

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>}

</div>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>

</div>

<div id="foldopen00032" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00032"></span><span class="lineno">
<a href="classDisplayHint.html#a4666e851b1e12b9a15ca16cb5ec8e6e4"
class="line">32</a></span><span class="keywordtype">bool</span>
<a href="classDisplayHint.html#a4666e851b1e12b9a15ca16cb5ec8e6e4"
class="code hl_function">DisplayHint::isDisplayHintSet</a>(DisplayHint::DisplayHints
values, DisplayHint::Hint hint)

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>{

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>
<span class="keywordflow">if</span> (hint == DisplayHint::AlwaysHide &&
(values & DisplayHint::KeepVisible)) {

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> }

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
<span class="keywordflow">return</span> values & hint;

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>}

</div>

</div>

<div id="aclassDisplayHint_html_a4666e851b1e12b9a15ca16cb5ec8e6e4"
class="ttc">

<div class="ttname">

[DisplayHint::isDisplayHintSet](classDisplayHint.html#a4666e851b1e12b9a15ca16cb5ec8e6e4)

</div>

<div class="ttdeci">

static bool isDisplayHintSet(DisplayHints values, Hint hint)

</div>

<div class="ttdef">

**Definition** [displayhint.cpp:32](#l00032)

</div>

</div>

<div id="aclassDisplayHint_html_a67ad4f5c71514b2558a36a86a0786751"
class="ttc">

<div class="ttname">

[DisplayHint::displayHintSet](classDisplayHint.html#a67ad4f5c71514b2558a36a86a0786751)

</div>

<div class="ttdeci">

Q_INVOKABLE bool displayHintSet(DisplayHints values, Hint hint)

</div>

<div class="ttdef">

**Definition** [displayhint.cpp:13](#l00013)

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
