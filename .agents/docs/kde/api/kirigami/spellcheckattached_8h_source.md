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

spellcheckattached.h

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
4</span><span class="preprocessor">\#ifndef SPELLCHECKATTACHED_H</span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno">
5</span><span class="preprocessor">\#define SPELLCHECKATTACHED_H</span>

</div>

<div class="line">

<span id="l00006"></span><span class="lineno"> 6</span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno">
7</span><span class="preprocessor">\#include \<QObject\></span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#include \<QQmlEngine\></span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include
\<qqmlregistration.h\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment"> \* \qmltype SpellCheck</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"> \* \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> \* \brief This attached property
contains hints for spell checker.</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \* \warning Kirigami doesn't provide any
spell checker per se, this is just a</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \* hint for QQC2 style implementation
and other downstream components. If you</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \* want to add spell checking to your
custom application theme check out Sonnet.</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \* \code</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> \* import QtQuick.Controls as
QQC2</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \* import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> \* QQC2.TextArea {</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> \* Kirigami.SpellCheck.enabled:
true</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> \* \endcode</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> \* \since 2.18</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00033" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00033"></span><span class="lineno">
<a href="classSpellCheckAttached.html" class="line">33</a></span><span class="keyword">class
</span>SpellCheckAttached : <span class="keyword">public</span> QObject

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>{

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> Q_OBJECT

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> QML_ELEMENT

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>
QML_NAMED_ELEMENT(SpellCheck)

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
QML_UNCREATABLE(<span class="stringliteral">"Attached property
only"</span>)

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>
QML_ATTACHED(SpellCheckAttached)

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> \* \qmlattachedproperty bool
SpellCheck::enabled</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> \* This property holds whether the spell
checking should be enabled on the</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> \* TextField/TextArea.</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> \* \note By default, false. This might
change in KF6, so if you don't want</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> \* spellcheck in your application,
explicitly set it to false.</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> \* \since 2.18</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
<a href="classSpellCheckAttached.html#a0ce3a3d1debea70deaf230667f60912b"
class="line">52</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span>
<a href="classSpellCheckAttached.html#a0ce3a3d1debea70deaf230667f60912b"
class="code hl_property">enabled</a> READ
<a href="classSpellCheckAttached.html#a0ce3a3d1debea70deaf230667f60912b"
class="code hl_property">enabled</a> WRITE setEnabled NOTIFY
enabledChanged FINAL)

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>public:

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> explicit
SpellCheckAttached(QObject \*parent =
<span class="keywordtype">nullptr</span>);

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
~SpellCheckAttached() override;

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
<span class="keywordtype">void</span>
setEnabled(<span class="keywordtype">bool</span>
<a href="classSpellCheckAttached.html#a0ce3a3d1debea70deaf230667f60912b"
class="code hl_property">enabled</a>);

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>
<span class="keywordtype">bool</span>
<a href="classSpellCheckAttached.html#a0ce3a3d1debea70deaf230667f60912b"
class="code hl_property">enabled</a>() const;

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>
<span class="comment">// QML attached property</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span> static
SpellCheckAttached \*qmlAttachedProperties(QObject
\*<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>Q_SIGNALS:

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>
<span class="keywordtype">void</span> enabledChanged();

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>private:

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
<span class="keywordtype">bool</span> m_enabled = false;

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>};

</div>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span>QML_DECLARE_TYPEINFO(SpellCheckAttached,
QML_HAS_ATTACHED_PROPERTIES)

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="preprocessor">\#endif
</span><span class="comment">// SPELLCHECKATTACHED_H</span>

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

**Definition** [spellcheckattached.h:52](#l00052)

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
