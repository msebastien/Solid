<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# SpellCheckAttached

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=SpellCheckAttached)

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

SpellCheckAttached Class Reference

</div>

</div>

</div>

<div class="contents">

`#include <`<a href="spellcheckattached_8h_source.html"
class="el"><code>spellcheckattached.h</code></a>`>`

<table class="memberdecls">
<colgroup>
<col style="width: 50%" />
<col style="width: 50%" />
</colgroup>
<tbody>
<tr class="heading">
<td colspan="2"><h2 id="header-properties" class="groupheader"><span
id="properties"></span> Properties</h2></td>
</tr>
<tr id="r_a0ce3a3d1debea70deaf230667f60912b"
class="memitem:a0ce3a3d1debea70deaf230667f60912b">
<td class="memItemLeft">QML_ELEMENTbool </td>
<td class="memItemRight"><a href="#a0ce3a3d1debea70deaf230667f60912b"
class="el">enabled</a></td>
</tr>
</tbody>
</table>

<table class="memberdecls">
<colgroup>
<col style="width: 50%" />
<col style="width: 50%" />
</colgroup>
<tbody>
<tr class="heading">
<td colspan="2"><h2 id="header-signals" class="groupheader"><span
id="signals"></span> Signals</h2></td>
</tr>
<tr id="r_ab296c88bd2e71fae47c23ef414fc1ec7"
class="memitem:ab296c88bd2e71fae47c23ef414fc1ec7">
<td class="memItemLeft"><span
id="ab296c88bd2e71fae47c23ef414fc1ec7"></span> void </td>
<td class="memItemRight"><strong>enabledChanged</strong> ()</td>
</tr>
</tbody>
</table>

<table class="memberdecls">
<colgroup>
<col style="width: 50%" />
<col style="width: 50%" />
</colgroup>
<tbody>
<tr class="heading">
<td colspan="2"><h2 id="header-pub-methods" class="groupheader"><span
id="pub-methods"></span> Public Member Functions</h2></td>
</tr>
<tr id="r_a70c2dfc5d3582292daceaf83c3063572"
class="memitem:a70c2dfc5d3582292daceaf83c3063572">
<td class="memItemLeft"> </td>
<td class="memItemRight"><a href="#a70c2dfc5d3582292daceaf83c3063572"
class="el">SpellCheckAttached</a> (QObject *parent=nullptr)</td>
</tr>
<tr id="r_a623283ecbd9b6dc8cd7bb5d8e74f808a"
class="memitem:a623283ecbd9b6dc8cd7bb5d8e74f808a">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a623283ecbd9b6dc8cd7bb5d8e74f808a"
class="el">enabled</a> () const</td>
</tr>
<tr id="r_a7734eccf6edcf5620a2937267be94fa4"
class="memitem:a7734eccf6edcf5620a2937267be94fa4">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a7734eccf6edcf5620a2937267be94fa4"
class="el">setEnabled</a> (bool enabled)</td>
</tr>
</tbody>
</table>

<table class="memberdecls">
<colgroup>
<col style="width: 50%" />
<col style="width: 50%" />
</colgroup>
<tbody>
<tr class="heading">
<td colspan="2"><h2 id="header-pub-static-methods"
class="groupheader"><span id="pub-static-methods"></span> Static Public
Member Functions</h2></td>
</tr>
<tr id="r_a46fbf9af2562e4bbe3641eface2b2af6"
class="memitem:a46fbf9af2562e4bbe3641eface2b2af6">
<td class="memItemLeft">static <a href="classSpellCheckAttached.html"
class="el">SpellCheckAttached</a> * </td>
<td class="memItemRight"><a href="#a46fbf9af2562e4bbe3641eface2b2af6"
class="el">qmlAttachedProperties</a> (QObject *object)</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

This attached property contains hints for spell checker.

\qmltype SpellCheck \inqmlmodule org.kde.kirigami

Warning  
Kirigami doesn't provide any spell checker per se, this is just a hint
for QQC2 style implementation and other downstream components. If you
want to add spell checking to your custom application theme check out
Sonnet.

<div class="fragment">

<div class="line">

<span class="keyword">import</span> QtQuick.Controls as QQC2

</div>

<div class="line">

import org.kde.kirigami as Kirigami

</div>

<div class="line">

</div>

<div class="line">

QQC2.TextArea {

</div>

<div class="line">

Kirigami.SpellCheck.enabled: true

</div>

<div class="line">

}

</div>

</div>

Since  
2.18

Definition at line
<a href="spellcheckattached_8h_source.html#l00033" class="el">33</a> of
file <a href="spellcheckattached_8h_source.html"
class="el">spellcheckattached.h</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a0ce3a3d1debea70deaf230667f60912b"></span>

## <span class="permalink">[◆ ](#a0ce3a3d1debea70deaf230667f60912b)</span>enabled

<div class="memitem">

<div class="memproto">

<table class="mlabels">
<colgroup>
<col style="width: 50%" />
<col style="width: 50%" />
</colgroup>
<tbody>
<tr>
<td class="mlabels-left"><table class="memname">
<tbody>
<tr>
<td class="memname">QML_ELEMENTbool SpellCheckAttached::enabled</td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel read">read</span><span
class="mlabel write">write</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

\qmlattachedproperty bool SpellCheck::enabled

This property holds whether the spell checking should be enabled on the
TextField/TextArea.

Note  
By default, false. This might change in KF6, so if you don't want
spellcheck in your application, explicitly set it to false.

<!-- -->

Since  
2.18

Definition at line
<a href="spellcheckattached_8h_source.html#l00052" class="el">52</a> of
file <a href="spellcheckattached_8h_source.html"
class="el">spellcheckattached.h</a>.

</div>

</div>

<span id="doc-constructors"></span>

## Constructor & Destructor Documentation

<span id="a70c2dfc5d3582292daceaf83c3063572"></span>

## <span class="permalink">[◆ ](#a70c2dfc5d3582292daceaf83c3063572)</span>SpellCheckAttached()

<div class="memitem">

<div class="memproto">

<table class="mlabels">
<colgroup>
<col style="width: 50%" />
<col style="width: 50%" />
</colgroup>
<tbody>
<tr>
<td class="mlabels-left"><table class="memname">
<tbody>
<tr>
<td class="memname">SpellCheckAttached::SpellCheckAttached</td>
<td>(</td>
<td class="paramtype">QObject *</td>
<td class="paramname"><span
class="paramname"><em>parent</em></span><span class="paramdefsep"> =
</span><span class="paramdefval">nullptr</span></td>
<td>)</td>
<td></td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel explicit">explicit</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Definition at line
<a href="spellcheckattached_8cpp_source.html#l00007" class="el">7</a> of
file <a href="spellcheckattached_8cpp_source.html"
class="el">spellcheckattached.cpp</a>.

</div>

</div>

<span id="a1e0dac99f8332ba16138b0e1e345a221"></span>

## <span class="permalink">[◆ ](#a1e0dac99f8332ba16138b0e1e345a221)</span>~SpellCheckAttached()

<div class="memitem">

<div class="memproto">

<table class="mlabels">
<colgroup>
<col style="width: 50%" />
<col style="width: 50%" />
</colgroup>
<tbody>
<tr>
<td class="mlabels-left"><table class="memname">
<tbody>
<tr>
<td class="memname">SpellCheckAttached::~SpellCheckAttached</td>
<td>(</td>
<td class="paramname"><span class="paramname"><em></em></span></td>
<td>)</td>
<td></td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel override">override</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Definition at line
<a href="spellcheckattached_8cpp_source.html#l00012" class="el">12</a>
of file <a href="spellcheckattached_8cpp_source.html"
class="el">spellcheckattached.cpp</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a623283ecbd9b6dc8cd7bb5d8e74f808a"></span>

## <span class="permalink">[◆ ](#a623283ecbd9b6dc8cd7bb5d8e74f808a)</span>enabled()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool SpellCheckAttached::enabled | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="spellcheckattached_8cpp_source.html#l00026" class="el">26</a>
of file <a href="spellcheckattached_8cpp_source.html"
class="el">spellcheckattached.cpp</a>.

</div>

</div>

<span id="a46fbf9af2562e4bbe3641eface2b2af6"></span>

## <span class="permalink">[◆ ](#a46fbf9af2562e4bbe3641eface2b2af6)</span>qmlAttachedProperties()

<div class="memitem">

<div class="memproto">

<table class="mlabels">
<colgroup>
<col style="width: 50%" />
<col style="width: 50%" />
</colgroup>
<tbody>
<tr>
<td class="mlabels-left"><table class="memname">
<tbody>
<tr>
<td class="memname"><a href="classSpellCheckAttached.html"
class="el">SpellCheckAttached</a> *
SpellCheckAttached::qmlAttachedProperties</td>
<td>(</td>
<td class="paramtype">QObject *</td>
<td class="paramname"><span
class="paramname"><em>object</em></span></td>
<td>)</td>
<td></td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel static">static</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Definition at line
<a href="spellcheckattached_8cpp_source.html#l00031" class="el">31</a>
of file <a href="spellcheckattached_8cpp_source.html"
class="el">spellcheckattached.cpp</a>.

</div>

</div>

<span id="a7734eccf6edcf5620a2937267be94fa4"></span>

## <span class="permalink">[◆ ](#a7734eccf6edcf5620a2937267be94fa4)</span>setEnabled()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void SpellCheckAttached::setEnabled | ( | bool | <span class="paramname">*enabled*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="spellcheckattached_8cpp_source.html#l00016" class="el">16</a>
of file <a href="spellcheckattached_8cpp_source.html"
class="el">spellcheckattached.cpp</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="spellcheckattached_8h_source.html"
  class="el">spellcheckattached.h</a>
- <a href="spellcheckattached_8cpp_source.html"
  class="el">spellcheckattached.cpp</a>

</div>

</div>

<div id="page-nav" class="page-nav-panel">

<div id="page-nav-resize-handle">

</div>

<div id="page-nav-tree">

<div id="page-nav-contents">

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
