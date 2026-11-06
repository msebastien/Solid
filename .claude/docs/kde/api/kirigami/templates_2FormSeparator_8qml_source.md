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

templates/FormSeparator.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2026 Marco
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
7</span><span class="keyword">import</span> QtQuick

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="comment"> \qmltype FormSeparator</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="comment"> \inqmlmodule
org.kde.kirigami.forms</span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment"> \brief An item used to separate entries
within a FormGroup.</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> This component is used when it's needed
to separe entries within a FormGroup</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> for clarity, for instance if is needed
to have separate subcategories within a FormGroup.</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> Example usage:</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \qml</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> import QtQuick.Controls as QQC</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> Kirigami.Form {</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> Kirigami.FormGroup {</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> title: "Theme Options"</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> Kirigami.FormEntry {</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> title: "Subsection 1"</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> contentItem: QQC.CheckBox {</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> text: "Dark Theme"</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> Kirigami.FormSeparator {}</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> Kirigami.FormEntry {</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> title: "Subsection 2"</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> contentItem: QQC.CheckBox {</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> text: "High Contrast"</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> ...</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> \endqml</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> \sa FormEntry</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> \sa FormGroup</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> \since 6.24</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment">\*/</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>Item {}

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
