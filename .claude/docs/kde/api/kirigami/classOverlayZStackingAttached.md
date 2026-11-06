<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# OverlayZStackingAttached

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=OverlayZStackingAttached)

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

OverlayZStackingAttached Class Reference

</div>

</div>

</div>

<div class="contents">

`#include <`<a href="overlayzstackingattached_8h_source.html"
class="el"><code>overlayzstackingattached.h</code></a>`>`

<table class="memberdecls">
<colgroup>
<col style="width: 50%" />
<col style="width: 50%" />
</colgroup>
<tbody>
<tr class="heading">
<td colspan="2"><h2 id="header-pub-types" class="groupheader"><span
id="pub-types"></span> Public Types</h2></td>
</tr>
<tr id="r_a3ff7d149e472e25d8da8b4cac9fb276d"
class="memitem:a3ff7d149e472e25d8da8b4cac9fb276d">
<td class="memItemLeft">enum  </td>
<td class="memItemRight"><a href="#a3ff7d149e472e25d8da8b4cac9fb276d"
class="el">Layer</a> {<br />
  <strong>DefaultLowest</strong> = 0 , <strong>Drawer</strong> ,
<strong>FullScreen</strong> , <strong>Dialog</strong> ,<br />
  <strong>Menu</strong> , <strong>Notification</strong> ,
<strong>ToolTip</strong><br />
}</td>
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
<td colspan="2"><h2 id="header-properties" class="groupheader"><span
id="properties"></span> Properties</h2></td>
</tr>
<tr id="r_afc11ca1c7d23827a67ca052ffed2045e"
class="memitem:afc11ca1c7d23827a67ca052ffed2045e">
<td class="memItemLeft"><a href="#a3ff7d149e472e25d8da8b4cac9fb276d"
class="el">Layer</a> </td>
<td class="memItemRight"><a href="#afc11ca1c7d23827a67ca052ffed2045e"
class="el">layer</a></td>
</tr>
<tr id="r_a4f399c3e91806d25a636ff64e1678226"
class="memitem:a4f399c3e91806d25a636ff64e1678226">
<td class="memItemLeft">QML_ELEMENTqreal </td>
<td class="memItemRight"><a href="#a4f399c3e91806d25a636ff64e1678226"
class="el">z</a></td>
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
<tr id="r_a4bb1f9d65561befb2b655b960043ac76"
class="memitem:a4bb1f9d65561befb2b655b960043ac76">
<td class="memItemLeft"><span
id="a4bb1f9d65561befb2b655b960043ac76"></span> void </td>
<td class="memItemRight"><strong>layerChanged</strong> ()</td>
</tr>
<tr id="r_af589373dc9866c465bed262530e2fe42"
class="memitem:af589373dc9866c465bed262530e2fe42">
<td class="memItemLeft"><span
id="af589373dc9866c465bed262530e2fe42"></span> void </td>
<td class="memItemRight"><strong>zChanged</strong> ()</td>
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
<tr id="r_aeda5839c46b55ac9c753d3d3654dc12b"
class="memitem:aeda5839c46b55ac9c753d3d3654dc12b">
<td class="memItemLeft"> </td>
<td class="memItemRight"><a href="#aeda5839c46b55ac9c753d3d3654dc12b"
class="el">OverlayZStackingAttached</a> (QObject *parent=nullptr)</td>
</tr>
<tr id="r_ac6952593069be80f85cb5af86098eb36"
class="memitem:ac6952593069be80f85cb5af86098eb36">
<td class="memItemLeft"><a href="#a3ff7d149e472e25d8da8b4cac9fb276d"
class="el">Layer</a> </td>
<td class="memItemRight"><a href="#ac6952593069be80f85cb5af86098eb36"
class="el">layer</a> () const</td>
</tr>
<tr id="r_a912a4e3ea1ccbb0f684f8245662d9769"
class="memitem:a912a4e3ea1ccbb0f684f8245662d9769">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a912a4e3ea1ccbb0f684f8245662d9769"
class="el">setLayer</a> (<a href="#a3ff7d149e472e25d8da8b4cac9fb276d"
class="el">Layer</a> layer)</td>
</tr>
<tr id="r_a71a680cf1e3599154e338b24278d4f98"
class="memitem:a71a680cf1e3599154e338b24278d4f98">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#a71a680cf1e3599154e338b24278d4f98"
class="el">z</a> () const</td>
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
<tr id="r_a7f94452fad0c0c9577fe73a581ad1418"
class="memitem:a7f94452fad0c0c9577fe73a581ad1418">
<td class="memItemLeft">static <a
href="classOverlayZStackingAttached.html"
class="el">OverlayZStackingAttached</a> * </td>
<td class="memItemRight"><a href="#a7f94452fad0c0c9577fe73a581ad1418"
class="el">qmlAttachedProperties</a> (QObject *object)</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

An attached property that manages z-index for stacking overlays relative
to each other.

\qmltype OverlayZStacking \inqmlmodule org.kde.kirigami

When a popup is about to show, OverlayZStacking object kicks in,
searches for the next nearest popup in the QtQuick hierarchy of items,
and sets its z value to the biggest of two: current stacking value for
its layer, or parent's z index + 1.

This way OverlayZStacking algorithm ensures that a popup is always
stacked higher than its logical parent popup, but also no lower than its
siblings on the same logical layer.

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

QQC2.Popup {

</div>

<div class="line">

Kirigami.OverlayZStacking.layer: Kirigami.OverlayZStacking.ToolTip

</div>

<div class="line">

z: Kirigami.OverlayZStacking.z

</div>

<div class="line">

}

</div>

</div>

Since  
6.0

Definition at line
<a href="overlayzstackingattached_8h_source.html#l00043"
class="el">43</a> of file
<a href="overlayzstackingattached_8h_source.html"
class="el">overlayzstackingattached.h</a>.

</div>

<span id="doc-enum-members"></span>

## Member Enumeration Documentation

<span id="a3ff7d149e472e25d8da8b4cac9fb276d"></span>

## <span class="permalink">[◆ ](#a3ff7d149e472e25d8da8b4cac9fb276d)</span>Layer

<div class="memitem">

<div class="memproto">

|                                                   |
|---------------------------------------------------|
| enum <a href="#a3ff7d149e472e25d8da8b4cac9fb276d" 
 class="el">OverlayZStackingAttached::Layer</a>     |

</div>

<div class="memdoc">

\value DefaultLowest \value Drawer \value FullScreen \value
<a href="classDialog.html" class="el"
title="Popup dialog that is used for short tasks and user interaction.">Dialog</a>
\value Menu \value Notification \value ToolTip

Definition at line
<a href="overlayzstackingattached_8h_source.html#l00076"
class="el">76</a> of file
<a href="overlayzstackingattached_8h_source.html"
class="el">overlayzstackingattached.h</a>.

</div>

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="afc11ca1c7d23827a67ca052ffed2045e"></span>

## <span class="permalink">[◆ ](#afc11ca1c7d23827a67ca052ffed2045e)</span>layer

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
<td class="memname"><a href="#a3ff7d149e472e25d8da8b4cac9fb276d"
class="el">Layer</a> OverlayZStackingAttached::layer</td>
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

\qmlattachedproperty enumeration OverlayZStacking::layer

\qmlenumeratorsfrom <a href="#a3ff7d149e472e25d8da8b4cac9fb276d"
class="el">OverlayZStackingAttached::Layer</a>

The logical stacking layer of attachee popup, akin to window manager's
layers.

Definition at line
<a href="overlayzstackingattached_8h_source.html#l00064"
class="el">64</a> of file
<a href="overlayzstackingattached_8h_source.html"
class="el">overlayzstackingattached.h</a>.

</div>

</div>

<span id="a4f399c3e91806d25a636ff64e1678226"></span>

## <span class="permalink">[◆ ](#a4f399c3e91806d25a636ff64e1678226)</span>z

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
<td class="memname">QML_ELEMENTqreal OverlayZStackingAttached::z</td>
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

\qmlattachedproperty real OverlayZStacking::z

An optimal z-index that attachee popup should bind to.

Definition at line
<a href="overlayzstackingattached_8h_source.html#l00055"
class="el">55</a> of file
<a href="overlayzstackingattached_8h_source.html"
class="el">overlayzstackingattached.h</a>.

</div>

</div>

<span id="doc-constructors"></span>

## Constructor & Destructor Documentation

<span id="aeda5839c46b55ac9c753d3d3654dc12b"></span>

## <span class="permalink">[◆ ](#aeda5839c46b55ac9c753d3d3654dc12b)</span>OverlayZStackingAttached()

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
<td
class="memname">OverlayZStackingAttached::OverlayZStackingAttached</td>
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
<a href="overlayzstackingattached_8cpp_source.html#l00013"
class="el">13</a> of file
<a href="overlayzstackingattached_8cpp_source.html"
class="el">overlayzstackingattached.cpp</a>.

</div>

</div>

<span id="a1ae2b44b59d0350c21e7f017539783cb"></span>

## <span class="permalink">[◆ ](#a1ae2b44b59d0350c21e7f017539783cb)</span>~OverlayZStackingAttached()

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
<td
class="memname">OverlayZStackingAttached::~OverlayZStackingAttached</td>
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
<a href="overlayzstackingattached_8cpp_source.html#l00031"
class="el">31</a> of file
<a href="overlayzstackingattached_8cpp_source.html"
class="el">overlayzstackingattached.cpp</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="ac6952593069be80f85cb5af86098eb36"></span>

## <span class="permalink">[◆ ](#ac6952593069be80f85cb5af86098eb36)</span>layer()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| <a href="#a3ff7d149e472e25d8da8b4cac9fb276d"
class="el">OverlayZStackingAttached::Layer</a> OverlayZStackingAttached::layer | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="overlayzstackingattached_8cpp_source.html#l00047"
class="el">47</a> of file
<a href="overlayzstackingattached_8cpp_source.html"
class="el">overlayzstackingattached.cpp</a>.

</div>

</div>

<span id="a7f94452fad0c0c9577fe73a581ad1418"></span>

## <span class="permalink">[◆ ](#a7f94452fad0c0c9577fe73a581ad1418)</span>qmlAttachedProperties()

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
<td class="memname"><a href="classOverlayZStackingAttached.html"
class="el">OverlayZStackingAttached</a> *
OverlayZStackingAttached::qmlAttachedProperties</td>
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
<a href="overlayzstackingattached_8cpp_source.html#l00063"
class="el">63</a> of file
<a href="overlayzstackingattached_8cpp_source.html"
class="el">overlayzstackingattached.cpp</a>.

</div>

</div>

<span id="a912a4e3ea1ccbb0f684f8245662d9769"></span>

## <span class="permalink">[◆ ](#a912a4e3ea1ccbb0f684f8245662d9769)</span>setLayer()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void OverlayZStackingAttached::setLayer | ( | <a href="#a3ff7d149e472e25d8da8b4cac9fb276d" class="el">Layer</a> | <span class="paramname">*layer*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="overlayzstackingattached_8cpp_source.html#l00052"
class="el">52</a> of file
<a href="overlayzstackingattached_8cpp_source.html"
class="el">overlayzstackingattached.cpp</a>.

</div>

</div>

<span id="a71a680cf1e3599154e338b24278d4f98"></span>

## <span class="permalink">[◆ ](#a71a680cf1e3599154e338b24278d4f98)</span>z()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| qreal OverlayZStackingAttached::z | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="overlayzstackingattached_8cpp_source.html#l00035"
class="el">35</a> of file
<a href="overlayzstackingattached_8cpp_source.html"
class="el">overlayzstackingattached.cpp</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="overlayzstackingattached_8h_source.html"
  class="el">overlayzstackingattached.h</a>
- <a href="overlayzstackingattached_8cpp_source.html"
  class="el">overlayzstackingattached.cpp</a>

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
