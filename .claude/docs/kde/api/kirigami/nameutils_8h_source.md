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

nameutils.h

</div>

</div>

</div>

<div class="contents">

<div class="fragment">

<div class="line">

<span id="l00001"></span><span class="lineno">
1</span><span class="comment">// SPDX-FileCopyrightText: 2020 Carson
Black \<uhhadd@gmail.com\></span>

</div>

<div class="line">

<span id="l00002"></span><span class="lineno">
2</span><span class="comment">// SPDX-FileCopyrightText: 2026 Marco
Martin \<mart@kde.org\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment">//</span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="comment">// SPDX-License-Identifier:
LGPL-2.0-or-later</span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno"> 5</span>

</div>

<div class="line">

<span id="l00006"></span><span class="lineno">
6</span><span class="preprocessor">\#pragma once</span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno"> 7</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#include \<QColor\></span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include \<QObject\></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QVariant\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include
\<qqmlregistration.h\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"> \* \qmltype PagePool</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> \* \inqmlmodule
org.kde.kirigami.controls</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \* \brief Some utilities for processing
names.</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \* Given a string, typically a person
name, this can extract</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \* initials or assign a color for the
name, useful for avatars.</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \* \sa Avatar</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00024" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00024"></span><span class="lineno">
<a href="classNameUtils.html" class="line">24</a></span><span class="keyword">class
</span><a href="classNameUtils.html" class="code hl_class">NameUtils</a>
: <span class="keyword">public</span> QObject

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>{

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> Q_OBJECT

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span> QML_ELEMENT

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> QML_SINGLETON

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="keyword">public</span>:<span class="comment"></span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> \* \qmlmethod string
NameUtils::initialsFromString(string name)</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> \* Extract suitable initials from a
name, for instance the first letter</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> \* of the name plus the first letter of
the surname</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> Q_INVOKABLE
QString <a href="classNameUtils.html#a25ab8300c651c52c9dc4f495db258be6"
class="code hl_function">initialsFromString</a>(<span class="keyword">const</span>
QString &name);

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
40</span><span class="comment"> \* \qmlmethod color
NameUtils::colorsFromString(string name)</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> \* Give a possible color for the string,
use to have avatars of discernable colors</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> Q_INVOKABLE
QColor <a href="classNameUtils.html#a164cfa03a839f4ff1f2bc4c1c0628ac5"
class="code hl_function">colorsFromString</a>(<span class="keyword">const</span>
QString &name);

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> \* \qmlmethod bool
NameUtils::isStringUnsuitableForInitials(string name)</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> \* Returns true if the string is not
suitablefor initials, such as if is in parts of Unicode</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> \* this class doesn't understand</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span> Q_INVOKABLE
<span class="keywordtype">bool</span>
<a href="classNameUtils.html#abe70c1c0d4e910909e7336bb6a11a776"
class="code hl_function">isStringUnsuitableForInitials</a>(<span class="keyword">const</span>
QString &name);

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>};

</div>

</div>

<div id="aclassNameUtils_html" class="ttc">

<div class="ttname">

[NameUtils](classNameUtils.html)

</div>

<div class="ttdoc">

Some utilities for processing names.

</div>

<div class="ttdef">

**Definition** [nameutils.h:25](#l00024)

</div>

</div>

<div id="aclassNameUtils_html_a164cfa03a839f4ff1f2bc4c1c0628ac5"
class="ttc">

<div class="ttname">

[NameUtils::colorsFromString](classNameUtils.html#a164cfa03a839f4ff1f2bc4c1c0628ac5)

</div>

<div class="ttdeci">

Q_INVOKABLE QColor colorsFromString(const QString &name)

</div>

<div class="ttdef">

**Definition** [nameutils.cpp:101](nameutils_8cpp_source.html#l00101)

</div>

</div>

<div id="aclassNameUtils_html_a25ab8300c651c52c9dc4f495db258be6"
class="ttc">

<div class="ttname">

[NameUtils::initialsFromString](classNameUtils.html#a25ab8300c651c52c9dc4f495db258be6)

</div>

<div class="ttdeci">

Q_INVOKABLE QString initialsFromString(const QString &name)

</div>

<div class="ttdef">

**Definition** [nameutils.cpp:24](nameutils_8cpp_source.html#l00024)

</div>

</div>

<div id="aclassNameUtils_html_abe70c1c0d4e910909e7336bb6a11a776"
class="ttc">

<div class="ttname">

[NameUtils::isStringUnsuitableForInitials](classNameUtils.html#abe70c1c0d4e910909e7336bb6a11a776)

</div>

<div class="ttdeci">

Q_INVOKABLE bool isStringUnsuitableForInitials(const QString &name)

</div>

<div class="ttdef">

**Definition** [nameutils.cpp:114](nameutils_8cpp_source.html#l00114)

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
