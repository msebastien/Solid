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

controls/Heading.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2012 Sebastian
Kügler \<sebas@kde.org\></span>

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

<span id="l00008"></span><span class="lineno"> 8</span>import
org.kde.kirigami.platform as Platform

</div>

<div id="foldopen00009" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00009"></span><span class="lineno">
<a href="classHeading.html" class="line">9</a></span>import
org.kde.kirigami.templates as KT

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>KT.Heading {

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span> id: heading

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>

</div>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span> font.pointSize:
{

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span> let factor = 1;

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>
<span class="keywordflow">switch</span> (heading.level) {

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>
<span class="keywordflow">case</span> 1:

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span> factor = 1.35;

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>
<span class="keywordflow">case</span> 2:

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span> factor = 1.20;

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>
<span class="keywordflow">case</span> 3:

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span> factor = 1.15;

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>
<span class="keywordflow">case</span> 4:

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span> factor = 1.10;

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>
<span class="keywordflow">default</span>:

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> }

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>
<span class="keywordflow">return</span>
Platform.Theme.defaultFont.pointSize \* factor;

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> }

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> font.weight:
type ===
<a href="classHeading.html" class="code hl_class">Heading</a>.<a href="classHeading.html#a58dcdcbaa694ec8b177af747a1c9263b"
class="code hl_enumeration">Type</a>.Primary ? Font.DemiBold :
Font.Normal

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> opacity: type
===
<a href="classHeading.html" class="code hl_class">Heading</a>.<a href="classHeading.html#a58dcdcbaa694ec8b177af747a1c9263b"
class="code hl_enumeration">Type</a>.Secondary ? 0.75 : 1

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>}

</div>

<div id="aclassHeading_html" class="ttc">

<div class="ttname">

[Heading](classHeading.html)

</div>

<div class="ttdoc">

A pre-formatted label used for titles and section headers.

</div>

<div class="ttdef">

**Definition** [controls/Heading.qml:9](#l00009)

</div>

</div>

<div id="aclassHeading_html_a58dcdcbaa694ec8b177af747a1c9263b"
class="ttc">

<div class="ttname">

[Heading::Type](classHeading.html#a58dcdcbaa694ec8b177af747a1c9263b)

</div>

<div class="ttdeci">

Type

</div>

<div class="ttdoc">

This enumeration defines heading types.

</div>

<div class="ttdef">

**Definition**
[templates/Heading.qml:63](templates_2Heading_8qml_source.html#l00063)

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
