<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# ScenePositionAttached

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=ScenePositionAttached)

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

ScenePositionAttached Class Reference

</div>

</div>

</div>

<div class="contents">

`#include <`<a href="scenepositionattached_8h_source.html"
class="el"><code>scenepositionattached.h</code></a>`>`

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
<tr id="r_a153f256ccadace93f0c9b439975788ed"
class="memitem:a153f256ccadace93f0c9b439975788ed">
<td class="memItemLeft">QML_ELEMENTqreal </td>
<td class="memItemRight"><a href="#a153f256ccadace93f0c9b439975788ed"
class="el">x</a></td>
</tr>
<tr id="r_a00de606f3034dc3158fcfef3af0f2196"
class="memitem:a00de606f3034dc3158fcfef3af0f2196">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#a00de606f3034dc3158fcfef3af0f2196"
class="el">y</a></td>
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
<tr id="r_a7e838b7781d2de2d6892268016688100"
class="memitem:a7e838b7781d2de2d6892268016688100">
<td class="memItemLeft"><span
id="a7e838b7781d2de2d6892268016688100"></span> void </td>
<td class="memItemRight"><strong>xChanged</strong> ()</td>
</tr>
<tr id="r_a8b1d3b945d128c1234576319256cc00c"
class="memitem:a8b1d3b945d128c1234576319256cc00c">
<td class="memItemLeft"><span
id="a8b1d3b945d128c1234576319256cc00c"></span> void </td>
<td class="memItemRight"><strong>yChanged</strong> ()</td>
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
<tr id="r_ad8f850d2e344c3b504792e7cfc483a7d"
class="memitem:ad8f850d2e344c3b504792e7cfc483a7d">
<td class="memItemLeft"> </td>
<td class="memItemRight"><a href="#ad8f850d2e344c3b504792e7cfc483a7d"
class="el">ScenePositionAttached</a> (QObject *parent=nullptr)</td>
</tr>
<tr id="r_a336de901c99ac18692af86d38f057347"
class="memitem:a336de901c99ac18692af86d38f057347">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#a336de901c99ac18692af86d38f057347"
class="el">x</a> () const</td>
</tr>
<tr id="r_acab98c313fc0cf15350779b1c79d3c5d"
class="memitem:acab98c313fc0cf15350779b1c79d3c5d">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#acab98c313fc0cf15350779b1c79d3c5d"
class="el">y</a> () const</td>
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
<tr id="r_ab13947c286642b33cca3aba0dc204213"
class="memitem:ab13947c286642b33cca3aba0dc204213">
<td class="memItemLeft">static <a href="classScenePositionAttached.html"
class="el">ScenePositionAttached</a> * </td>
<td class="memItemRight"><a href="#ab13947c286642b33cca3aba0dc204213"
class="el">qmlAttachedProperties</a> (QObject *object)</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

An attached property that contains the information about the scene
position of the item.

\qmltype ScenePosition \inqmlmodule org.kde.kirigami.primitives

Its global x and y coordinates will update automatically and can be
binded.

<div class="fragment">

<div class="line">

<span class="keyword">import</span> org.kde.kirigami as Kirigami

</div>

<div class="line">

Text {

</div>

<div class="line">

text: ScenePosition.x

</div>

<div class="line">

}

</div>

</div>

Definition at line
<a href="scenepositionattached_8h_source.html#l00029" class="el">29</a>
of file <a href="scenepositionattached_8h_source.html"
class="el">scenepositionattached.h</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a153f256ccadace93f0c9b439975788ed"></span>

## <span class="permalink">[◆ ](#a153f256ccadace93f0c9b439975788ed)</span>x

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
<td class="memname">QML_ELEMENTqreal ScenePositionAttached::x</td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel read">read</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

\qmlattachedproperty double ScenePosition::x

The global scene X position

Definition at line
<a href="scenepositionattached_8h_source.html#l00042" class="el">42</a>
of file <a href="scenepositionattached_8h_source.html"
class="el">scenepositionattached.h</a>.

</div>

</div>

<span id="a00de606f3034dc3158fcfef3af0f2196"></span>

## <span class="permalink">[◆ ](#a00de606f3034dc3158fcfef3af0f2196)</span>y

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
<td class="memname">qreal ScenePositionAttached::y</td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel read">read</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

\qmlattachedproperty double ScenePosition::y

The global scene Y position

Definition at line
<a href="scenepositionattached_8h_source.html#l00049" class="el">49</a>
of file <a href="scenepositionattached_8h_source.html"
class="el">scenepositionattached.h</a>.

</div>

</div>

<span id="doc-constructors"></span>

## Constructor & Destructor Documentation

<span id="ad8f850d2e344c3b504792e7cfc483a7d"></span>

## <span class="permalink">[◆ ](#ad8f850d2e344c3b504792e7cfc483a7d)</span>ScenePositionAttached()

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
<td class="memname">ScenePositionAttached::ScenePositionAttached</td>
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
<a href="scenepositionattached_8cpp_source.html#l00012"
class="el">12</a> of file
<a href="scenepositionattached_8cpp_source.html"
class="el">scenepositionattached.cpp</a>.

</div>

</div>

<span id="ad5ac6ca0e8d421e40d91452214896b25"></span>

## <span class="permalink">[◆ ](#ad5ac6ca0e8d421e40d91452214896b25)</span>~ScenePositionAttached()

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
<td class="memname">ScenePositionAttached::~ScenePositionAttached</td>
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
<a href="scenepositionattached_8cpp_source.html#l00019"
class="el">19</a> of file
<a href="scenepositionattached_8cpp_source.html"
class="el">scenepositionattached.cpp</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="ab13947c286642b33cca3aba0dc204213"></span>

## <span class="permalink">[◆ ](#ab13947c286642b33cca3aba0dc204213)</span>qmlAttachedProperties()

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
<td class="memname"><a href="classScenePositionAttached.html"
class="el">ScenePositionAttached</a> *
ScenePositionAttached::qmlAttachedProperties</td>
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
<a href="scenepositionattached_8cpp_source.html#l00082"
class="el">82</a> of file
<a href="scenepositionattached_8cpp_source.html"
class="el">scenepositionattached.cpp</a>.

</div>

</div>

<span id="a336de901c99ac18692af86d38f057347"></span>

## <span class="permalink">[◆ ](#a336de901c99ac18692af86d38f057347)</span>x()

<div class="memitem">

<div class="memproto">

|                                |     |                                 |     |       |
|--------------------------------|-----|---------------------------------|-----|-------|
| qreal ScenePositionAttached::x | (   | <span class="paramname"></span> | )   | const |

</div>

<div class="memdoc">

Definition at line
<a href="scenepositionattached_8cpp_source.html#l00023"
class="el">23</a> of file
<a href="scenepositionattached_8cpp_source.html"
class="el">scenepositionattached.cpp</a>.

</div>

</div>

<span id="acab98c313fc0cf15350779b1c79d3c5d"></span>

## <span class="permalink">[◆ ](#acab98c313fc0cf15350779b1c79d3c5d)</span>y()

<div class="memitem">

<div class="memproto">

|                                |     |                                 |     |       |
|--------------------------------|-----|---------------------------------|-----|-------|
| qreal ScenePositionAttached::y | (   | <span class="paramname"></span> | )   | const |

</div>

<div class="memdoc">

Definition at line
<a href="scenepositionattached_8cpp_source.html#l00036"
class="el">36</a> of file
<a href="scenepositionattached_8cpp_source.html"
class="el">scenepositionattached.cpp</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="scenepositionattached_8h_source.html"
  class="el">scenepositionattached.h</a>
- <a href="scenepositionattached_8cpp_source.html"
  class="el">scenepositionattached.cpp</a>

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
