<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# AlignedSizeAttached

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=AlignedSizeAttached)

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

AlignedSizeAttached Class Reference

</div>

</div>

</div>

<div class="contents">

`#include <`<a href="alignedsizeattached_8h_source.html"
class="el"><code>alignedsizeattached.h</code></a>`>`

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
<tr id="r_af472347844dea8816d203e19a6e3798d"
class="memitem:af472347844dea8816d203e19a6e3798d">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#af472347844dea8816d203e19a6e3798d"
class="el">height</a></td>
</tr>
<tr id="r_ae8db6e9e628568a9ac8c7d54ccb8aca5"
class="memitem:ae8db6e9e628568a9ac8c7d54ccb8aca5">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#ae8db6e9e628568a9ac8c7d54ccb8aca5"
class="el">width</a></td>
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
<tr id="r_a0b82574b13fc0f420930bb5ab5e810c4"
class="memitem:a0b82574b13fc0f420930bb5ab5e810c4">
<td class="memItemLeft"><span
id="a0b82574b13fc0f420930bb5ab5e810c4"></span> void </td>
<td class="memItemRight"><strong>heightChanged</strong> ()</td>
</tr>
<tr id="r_a7f4e07678621435120f8da4095278c0c"
class="memitem:a7f4e07678621435120f8da4095278c0c">
<td class="memItemLeft"><span
id="a7f4e07678621435120f8da4095278c0c"></span> void </td>
<td class="memItemRight"><strong>widthChanged</strong> ()</td>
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
<tr id="r_a70ddc4fb9238bda254e625c2841fdd46"
class="memitem:a70ddc4fb9238bda254e625c2841fdd46">
<td class="memItemLeft"> </td>
<td class="memItemRight"><a href="#a70ddc4fb9238bda254e625c2841fdd46"
class="el">AlignedSizeAttached</a> (QObject *parent=nullptr)</td>
</tr>
<tr id="r_add8487db5469305eac67e6394fdfcf6b"
class="memitem:add8487db5469305eac67e6394fdfcf6b">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#add8487db5469305eac67e6394fdfcf6b"
class="el">eventFilter</a> (QObject *watched, QEvent *event)
override</td>
</tr>
<tr id="r_acd6a5aeb68604f05f36b14ede01c0eeb"
class="memitem:acd6a5aeb68604f05f36b14ede01c0eeb">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#acd6a5aeb68604f05f36b14ede01c0eeb"
class="el">height</a> () const</td>
</tr>
<tr id="r_a1ad1f59e9f638b79b680c61460c09319"
class="memitem:a1ad1f59e9f638b79b680c61460c09319">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a1ad1f59e9f638b79b680c61460c09319"
class="el">resetHeight</a> ()</td>
</tr>
<tr id="r_a269f45d76ada31de91e09ef6fa57fedd"
class="memitem:a269f45d76ada31de91e09ef6fa57fedd">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a269f45d76ada31de91e09ef6fa57fedd"
class="el">resetWidth</a> ()</td>
</tr>
<tr id="r_a517c29882eeb8dbf2d6a49d9e9fa79e3"
class="memitem:a517c29882eeb8dbf2d6a49d9e9fa79e3">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a517c29882eeb8dbf2d6a49d9e9fa79e3"
class="el">setHeight</a> (qreal height)</td>
</tr>
<tr id="r_afceadb1279b85ce931bf07433584cdeb"
class="memitem:afceadb1279b85ce931bf07433584cdeb">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#afceadb1279b85ce931bf07433584cdeb"
class="el">setWidth</a> (qreal width)</td>
</tr>
<tr id="r_a09a23f090e6e38cd96f648769cbaf992"
class="memitem:a09a23f090e6e38cd96f648769cbaf992">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#a09a23f090e6e38cd96f648769cbaf992"
class="el">width</a> () const</td>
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
<tr id="r_a7ac2c88378e786a2eee85f74bf649819"
class="memitem:a7ac2c88378e786a2eee85f74bf649819">
<td class="memItemLeft">static <a href="classAlignedSizeAttached.html"
class="el">AlignedSizeAttached</a> * </td>
<td class="memItemRight"><a href="#a7ac2c88378e786a2eee85f74bf649819"
class="el">qmlAttachedProperties</a> (QObject *object)</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

An attached property that aligns a size on the physical pixel grid.

\qmltype AlignedSize \inqmlmodule org.kde.kirigami.primitives

Adjusts a size to the nearest one perfectly aligned to the pixel grid in
case fractional scaling in used. \qml import org.kde.kirigami as
Kirigami

Rectangle { AlignedSize.width: Units.gridUnit AlignedSize.height: 1 }
\endqml

Since  
6.20

Definition at line
<a href="alignedsizeattached_8h_source.html#l00035" class="el">35</a> of
file <a href="alignedsizeattached_8h_source.html"
class="el">alignedsizeattached.h</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="af472347844dea8816d203e19a6e3798d"></span>

## <span class="permalink">[◆ ](#af472347844dea8816d203e19a6e3798d)</span>height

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
<td class="memname">qreal AlignedSizeAttached::height</td>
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

\qmlattachedproperty real AlignedSize::height

The height of the item in logical pixels

Definition at line
<a href="alignedsizeattached_8h_source.html#l00056" class="el">56</a> of
file <a href="alignedsizeattached_8h_source.html"
class="el">alignedsizeattached.h</a>.

</div>

</div>

<span id="ae8db6e9e628568a9ac8c7d54ccb8aca5"></span>

## <span class="permalink">[◆ ](#ae8db6e9e628568a9ac8c7d54ccb8aca5)</span>width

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
<td class="memname">qreal AlignedSizeAttached::width</td>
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

\qmlattachedproperty real AlignedSize::width

The width of the item in logical pixels

Definition at line
<a href="alignedsizeattached_8h_source.html#l00048" class="el">48</a> of
file <a href="alignedsizeattached_8h_source.html"
class="el">alignedsizeattached.h</a>.

</div>

</div>

<span id="doc-constructors"></span>

## Constructor & Destructor Documentation

<span id="a70ddc4fb9238bda254e625c2841fdd46"></span>

## <span class="permalink">[◆ ](#a70ddc4fb9238bda254e625c2841fdd46)</span>AlignedSizeAttached()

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
<td class="memname">AlignedSizeAttached::AlignedSizeAttached</td>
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
<a href="alignedsizeattached_8cpp_source.html#l00012" class="el">12</a>
of file <a href="alignedsizeattached_8cpp_source.html"
class="el">alignedsizeattached.cpp</a>.

</div>

</div>

<span id="ab7a1141973a2056ca43fbeb181e46b12"></span>

## <span class="permalink">[◆ ](#ab7a1141973a2056ca43fbeb181e46b12)</span>~AlignedSizeAttached()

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
<td class="memname">AlignedSizeAttached::~AlignedSizeAttached</td>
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
<a href="alignedsizeattached_8cpp_source.html#l00041" class="el">41</a>
of file <a href="alignedsizeattached_8cpp_source.html"
class="el">alignedsizeattached.cpp</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="add8487db5469305eac67e6394fdfcf6b"></span>

## <span class="permalink">[◆ ](#add8487db5469305eac67e6394fdfcf6b)</span>eventFilter()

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
<td class="memname">bool AlignedSizeAttached::eventFilter</td>
<td>(</td>
<td class="paramtype">QObject *</td>
<td class="paramname"><span
class="paramname"><em>watched</em></span>,</td>
</tr>
<tr>
<td class="paramkey"></td>
<td></td>
<td class="paramtype">QEvent *</td>
<td class="paramname"><span
class="paramname"><em>event</em></span> )</td>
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
<a href="alignedsizeattached_8cpp_source.html#l00118" class="el">118</a>
of file <a href="alignedsizeattached_8cpp_source.html"
class="el">alignedsizeattached.cpp</a>.

</div>

</div>

<span id="acd6a5aeb68604f05f36b14ede01c0eeb"></span>

## <span class="permalink">[◆ ](#acd6a5aeb68604f05f36b14ede01c0eeb)</span>height()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| qreal AlignedSizeAttached::height | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="alignedsizeattached_8cpp_source.html#l00071" class="el">71</a>
of file <a href="alignedsizeattached_8cpp_source.html"
class="el">alignedsizeattached.cpp</a>.

</div>

</div>

<span id="a7ac2c88378e786a2eee85f74bf649819"></span>

## <span class="permalink">[◆ ](#a7ac2c88378e786a2eee85f74bf649819)</span>qmlAttachedProperties()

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
<td class="memname"><a href="classAlignedSizeAttached.html"
class="el">AlignedSizeAttached</a> *
AlignedSizeAttached::qmlAttachedProperties</td>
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
<a href="alignedsizeattached_8cpp_source.html#l00126" class="el">126</a>
of file <a href="alignedsizeattached_8cpp_source.html"
class="el">alignedsizeattached.cpp</a>.

</div>

</div>

<span id="a1ad1f59e9f638b79b680c61460c09319"></span>

## <span class="permalink">[◆ ](#a1ad1f59e9f638b79b680c61460c09319)</span>resetHeight()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| void AlignedSizeAttached::resetHeight | ( | <span class="paramname"></span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="alignedsizeattached_8cpp_source.html#l00091" class="el">91</a>
of file <a href="alignedsizeattached_8cpp_source.html"
class="el">alignedsizeattached.cpp</a>.

</div>

</div>

<span id="a269f45d76ada31de91e09ef6fa57fedd"></span>

## <span class="permalink">[◆ ](#a269f45d76ada31de91e09ef6fa57fedd)</span>resetWidth()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| void AlignedSizeAttached::resetWidth | ( | <span class="paramname"></span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="alignedsizeattached_8cpp_source.html#l00065" class="el">65</a>
of file <a href="alignedsizeattached_8cpp_source.html"
class="el">alignedsizeattached.cpp</a>.

</div>

</div>

<span id="a517c29882eeb8dbf2d6a49d9e9fa79e3"></span>

## <span class="permalink">[◆ ](#a517c29882eeb8dbf2d6a49d9e9fa79e3)</span>setHeight()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void AlignedSizeAttached::setHeight | ( | qreal | <span class="paramname">*height*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="alignedsizeattached_8cpp_source.html#l00076" class="el">76</a>
of file <a href="alignedsizeattached_8cpp_source.html"
class="el">alignedsizeattached.cpp</a>.

</div>

</div>

<span id="afceadb1279b85ce931bf07433584cdeb"></span>

## <span class="permalink">[◆ ](#afceadb1279b85ce931bf07433584cdeb)</span>setWidth()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void AlignedSizeAttached::setWidth | ( | qreal | <span class="paramname">*width*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="alignedsizeattached_8cpp_source.html#l00050" class="el">50</a>
of file <a href="alignedsizeattached_8cpp_source.html"
class="el">alignedsizeattached.cpp</a>.

</div>

</div>

<span id="a09a23f090e6e38cd96f648769cbaf992"></span>

## <span class="permalink">[◆ ](#a09a23f090e6e38cd96f648769cbaf992)</span>width()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| qreal AlignedSizeAttached::width | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="alignedsizeattached_8cpp_source.html#l00045" class="el">45</a>
of file <a href="alignedsizeattached_8cpp_source.html"
class="el">alignedsizeattached.cpp</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="alignedsizeattached_8h_source.html"
  class="el">alignedsizeattached.h</a>
- <a href="alignedsizeattached_8cpp_source.html"
  class="el">alignedsizeattached.cpp</a>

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
