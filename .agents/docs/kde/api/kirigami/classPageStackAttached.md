<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# PageStackAttached

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=PageStackAttached)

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

PageStackAttached Class Reference

</div>

</div>

</div>

<div class="contents">

`#include <`<a href="pagestackattached_8h_source.html"
class="el"><code>pagestackattached.h</code></a>`>`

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
<tr id="r_ab9e18deab6ced93cabcd72fb0de6381a"
class="memitem:ab9e18deab6ced93cabcd72fb0de6381a">
<td class="memItemLeft">QQuickItem * </td>
<td class="memItemRight"><a href="#ab9e18deab6ced93cabcd72fb0de6381a"
class="el">pageStack</a></td>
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
<tr id="r_ab82973edadc6fcfa78a34c8c1730970c"
class="memitem:ab82973edadc6fcfa78a34c8c1730970c">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#ab82973edadc6fcfa78a34c8c1730970c"
class="el">closeDialog</a> ()</td>
</tr>
<tr id="r_a7200bbdda7a1fc433bf3e23d187f66e9"
class="memitem:a7200bbdda7a1fc433bf3e23d187f66e9">
<td class="memItemLeft"><span
id="a7200bbdda7a1fc433bf3e23d187f66e9"></span> void </td>
<td class="memItemRight"><strong>pageStackChanged</strong> ()</td>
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
<tr id="r_ac82039de3d08aba7311fa7141e5cee9f"
class="memitem:ac82039de3d08aba7311fa7141e5cee9f">
<td class="memItemLeft"> </td>
<td class="memItemRight"><a href="#ac82039de3d08aba7311fa7141e5cee9f"
class="el">PageStackAttached</a> (QObject *parent)</td>
</tr>
<tr id="r_aef230948808e2e3c82d667c7d8cb4ef3"
class="memitem:aef230948808e2e3c82d667c7d8cb4ef3">
<td class="memItemLeft">Q_INVOKABLE void </td>
<td class="memItemRight"><a href="#aef230948808e2e3c82d667c7d8cb4ef3"
class="el">clear</a> ()</td>
</tr>
<tr id="r_a5b72cc2d882eeaf1c85cffdf11ac46d3"
class="memitem:a5b72cc2d882eeaf1c85cffdf11ac46d3">
<td class="memItemLeft">QQuickItem * </td>
<td class="memItemRight"><a href="#a5b72cc2d882eeaf1c85cffdf11ac46d3"
class="el">pageStack</a> () const</td>
</tr>
<tr id="r_a369e109fb872eb7df90c8f103fb22475"
class="memitem:a369e109fb872eb7df90c8f103fb22475">
<td class="memItemLeft">Q_INVOKABLE void </td>
<td class="memItemRight"><a href="#a369e109fb872eb7df90c8f103fb22475"
class="el">pop</a> (const QVariant &amp;page=QVariant())</td>
</tr>
<tr id="r_a0a20757b57b6f005f3cc9ad6f306d19d"
class="memitem:a0a20757b57b6f005f3cc9ad6f306d19d">
<td class="memItemLeft">Q_INVOKABLE void </td>
<td class="memItemRight"><a href="#a0a20757b57b6f005f3cc9ad6f306d19d"
class="el">push</a> (const QVariant &amp;page, const QVariantMap
&amp;properties=QVariantMap())</td>
</tr>
<tr id="r_a36340d774e4a1f94a7c33b7a4a40f158"
class="memitem:a36340d774e4a1f94a7c33b7a4a40f158">
<td class="memItemLeft">Q_INVOKABLE void </td>
<td class="memItemRight"><a href="#a36340d774e4a1f94a7c33b7a4a40f158"
class="el">replace</a> (const QVariant &amp;page, const QVariantMap
&amp;properties=QVariantMap())</td>
</tr>
<tr id="r_aa54b0fd1f3b6aaa5cdbd062a07e92522"
class="memitem:aa54b0fd1f3b6aaa5cdbd062a07e92522">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#aa54b0fd1f3b6aaa5cdbd062a07e92522"
class="el">setPageStack</a> (QQuickItem *pageStack)</td>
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
<tr id="r_aa2bb46169cc80cf2538967e431e1d8c2"
class="memitem:aa2bb46169cc80cf2538967e431e1d8c2">
<td class="memItemLeft">static <a href="classPageStackAttached.html"
class="el">PageStackAttached</a> * </td>
<td class="memItemRight"><a href="#aa2bb46169cc80cf2538967e431e1d8c2"
class="el">qmlAttachedProperties</a> (QObject *object)</td>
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
<td colspan="2"><h2 id="header-pro-methods" class="groupheader"><span
id="pro-methods"></span> Protected Member Functions</h2></td>
</tr>
<tr id="r_acbc7126560fe7a7260108bdb3f956925"
class="memitem:acbc7126560fe7a7260108bdb3f956925">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#acbc7126560fe7a7260108bdb3f956925"
class="el">attachedParentChange</a> (QQuickAttachedPropertyPropagator
*newParent, QQuickAttachedPropertyPropagator *oldParent) override</td>
</tr>
<tr id="r_a36bad74e88aceda0afbcb3702631beff"
class="memitem:a36bad74e88aceda0afbcb3702631beff">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a36bad74e88aceda0afbcb3702631beff"
class="el">hasStackCapabilities</a> (QQuickItem *candidate)</td>
</tr>
<tr id="r_a88c92af7eed5a09a7059227a0ae35604"
class="memitem:a88c92af7eed5a09a7059227a0ae35604">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a88c92af7eed5a09a7059227a0ae35604"
class="el">propagatePageStack</a> (QQuickItem *pageStack)</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

This attached property makes possible to access from anywhere the page
stack this page was pushed into.

\qmltype PageStack \inqmlmodule org.kde.kirigami.layouts

It can be an instance of <a href="classPageRow.html" class="el"
title="A row-based navigation model that can be used with a set of interlinked information pages.">PageRow</a>
or a StackView from QtQuick Controls.

\qml Kirigami.Page { id: root

Button { text: "Push Page" onClicked:
Kirigami.PageStack.push(Qt.resolvedurl("AnotherPage")); } } \endqml

Since  
6.10

Definition at line
<a href="pagestackattached_8h_source.html#l00034" class="el">34</a> of
file <a href="pagestackattached_8h_source.html"
class="el">pagestackattached.h</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="ab9e18deab6ced93cabcd72fb0de6381a"></span>

## <span class="permalink">[◆ ](#ab9e18deab6ced93cabcd72fb0de6381a)</span>pageStack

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
<td class="memname">QQuickItem * PageStackAttached::pageStack</td>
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

\qmlattachedproperty Item PageStack::pageStack

This property holds the pageStack where this page was pushed.

It will point to the proper instance in the parent hierarchy and
normally is not necessary to explicitly write it.

Write on this property only if it's desired this attached property and
those of all the children to point to a different
<a href="classPageRow.html" class="el"
title="A row-based navigation model that can be used with a set of interlinked information pages.">PageRow</a>
or StackView

Definition at line
<a href="pagestackattached_8h_source.html#l00053" class="el">53</a> of
file <a href="pagestackattached_8h_source.html"
class="el">pagestackattached.h</a>.

</div>

</div>

<span id="doc-constructors"></span>

## Constructor & Destructor Documentation

<span id="ac82039de3d08aba7311fa7141e5cee9f"></span>

## <span class="permalink">[◆ ](#ac82039de3d08aba7311fa7141e5cee9f)</span>PageStackAttached()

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
<td class="memname">PageStackAttached::PageStackAttached</td>
<td>(</td>
<td class="paramtype">QObject *</td>
<td class="paramname"><span
class="paramname"><em>parent</em></span></td>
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
<a href="pagestackattached_8cpp_source.html#l00046" class="el">46</a> of
file <a href="pagestackattached_8cpp_source.html"
class="el">pagestackattached.cpp</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="acbc7126560fe7a7260108bdb3f956925"></span>

## <span class="permalink">[◆ ](#acbc7126560fe7a7260108bdb3f956925)</span>attachedParentChange()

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
<td class="memname">void PageStackAttached::attachedParentChange</td>
<td>(</td>
<td class="paramtype">QQuickAttachedPropertyPropagator *</td>
<td class="paramname"><span
class="paramname"><em>newParent</em></span>,</td>
</tr>
<tr>
<td class="paramkey"></td>
<td></td>
<td class="paramtype">QQuickAttachedPropertyPropagator *</td>
<td class="paramname"><span
class="paramname"><em>oldParent</em></span> )</td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel override">override</span><span
class="mlabel protected">protected</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Definition at line
<a href="pagestackattached_8cpp_source.html#l00230" class="el">230</a>
of file <a href="pagestackattached_8cpp_source.html"
class="el">pagestackattached.cpp</a>.

</div>

</div>

<span id="aef230948808e2e3c82d667c7d8cb4ef3"></span>

## <span class="permalink">[◆ ](#aef230948808e2e3c82d667c7d8cb4ef3)</span>clear()

<div class="memitem">

<div class="memproto">

|                               |     |                                 |     |     |
|-------------------------------|-----|---------------------------------|-----|-----|
| void PageStackAttached::clear | (   | <span class="paramname"></span> | )   |     |

</div>

<div class="memdoc">

\qmlattachedmethod void PageStack::clear()

Definition at line
<a href="pagestackattached_8cpp_source.html#l00153" class="el">153</a>
of file <a href="pagestackattached_8cpp_source.html"
class="el">pagestackattached.cpp</a>.

</div>

</div>

<span id="ab82973edadc6fcfa78a34c8c1730970c"></span>

## <span class="permalink">[◆ ](#ab82973edadc6fcfa78a34c8c1730970c)</span>closeDialog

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
<td class="memname">void PageStackAttached::closeDialog</td>
<td>(</td>
<td class="paramname"><span class="paramname"><em></em></span></td>
<td>)</td>
<td></td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel signal">signal</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

\qmlattachedsignal PageStack::closeDialog

Close the currently opened dialog, which was opened with
<a href="classPageRow.html#add00c8509722e424015d4035c69b5d01" class="el"
title="Pushes a page as a new dialog on desktop and as a layer on mobile.">PageRow::pushDialogLayer</a>.

Since  
6.20

</div>

</div>

<span id="a36bad74e88aceda0afbcb3702631beff"></span>

## <span class="permalink">[◆ ](#a36bad74e88aceda0afbcb3702631beff)</span>hasStackCapabilities()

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
<td class="memname">bool PageStackAttached::hasStackCapabilities</td>
<td>(</td>
<td class="paramtype">QQuickItem *</td>
<td class="paramname"><span
class="paramname"><em>candidate</em></span></td>
<td>)</td>
<td></td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel protected">protected</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Definition at line
<a href="pagestackattached_8cpp_source.html#l00165" class="el">165</a>
of file <a href="pagestackattached_8cpp_source.html"
class="el">pagestackattached.cpp</a>.

</div>

</div>

<span id="a5b72cc2d882eeaf1c85cffdf11ac46d3"></span>

## <span class="permalink">[◆ ](#a5b72cc2d882eeaf1c85cffdf11ac46d3)</span>pageStack()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QQuickItem \* PageStackAttached::pageStack | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="pagestackattached_8cpp_source.html#l00072" class="el">72</a> of
file <a href="pagestackattached_8cpp_source.html"
class="el">pagestackattached.cpp</a>.

</div>

</div>

<span id="a369e109fb872eb7df90c8f103fb22475"></span>

## <span class="permalink">[◆ ](#a369e109fb872eb7df90c8f103fb22475)</span>pop()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void PageStackAttached::pop | ( | const QVariant & | <span class="paramname">*page*</span><span class="paramdefsep"> = </span><span class="paramdefval">QVariant()</span> | ) |  |

</div>

<div class="memdoc">

\qmlattachedmethod void PageStack::pop(variant page)

Definition at line
<a href="pagestackattached_8cpp_source.html#l00135" class="el">135</a>
of file <a href="pagestackattached_8cpp_source.html"
class="el">pagestackattached.cpp</a>.

</div>

</div>

<span id="a88c92af7eed5a09a7059227a0ae35604"></span>

## <span class="permalink">[◆ ](#a88c92af7eed5a09a7059227a0ae35604)</span>propagatePageStack()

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
<td class="memname">void PageStackAttached::propagatePageStack</td>
<td>(</td>
<td class="paramtype">QQuickItem *</td>
<td class="paramname"><span
class="paramname"><em>pageStack</em></span></td>
<td>)</td>
<td></td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel protected">protected</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Definition at line
<a href="pagestackattached_8cpp_source.html#l00091" class="el">91</a> of
file <a href="pagestackattached_8cpp_source.html"
class="el">pagestackattached.cpp</a>.

</div>

</div>

<span id="a0a20757b57b6f005f3cc9ad6f306d19d"></span>

## <span class="permalink">[◆ ](#a0a20757b57b6f005f3cc9ad6f306d19d)</span>push()

<div class="memitem">

<div class="memproto">

|  |  |  |  |
|----|----|----|----|
| void PageStackAttached::push | ( | const QVariant & | <span class="paramname">*page*</span>, |
|  |  | const QVariantMap & | <span class="paramname">*properties*</span><span class="paramdefsep"> = </span><span class="paramdefval">QVariantMap()</span> ) |

</div>

<div class="memdoc">

\qmlattachedmethod void PageStack::push(variant page, object properties)

Definition at line
<a href="pagestackattached_8cpp_source.html#l00111" class="el">111</a>
of file <a href="pagestackattached_8cpp_source.html"
class="el">pagestackattached.cpp</a>.

</div>

</div>

<span id="aa2bb46169cc80cf2538967e431e1d8c2"></span>

## <span class="permalink">[◆ ](#aa2bb46169cc80cf2538967e431e1d8c2)</span>qmlAttachedProperties()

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
<td class="memname"><a href="classPageStackAttached.html"
class="el">PageStackAttached</a> *
PageStackAttached::qmlAttachedProperties</td>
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
<a href="pagestackattached_8cpp_source.html#l00225" class="el">225</a>
of file <a href="pagestackattached_8cpp_source.html"
class="el">pagestackattached.cpp</a>.

</div>

</div>

<span id="a36340d774e4a1f94a7c33b7a4a40f158"></span>

## <span class="permalink">[◆ ](#a36340d774e4a1f94a7c33b7a4a40f158)</span>replace()

<div class="memitem">

<div class="memproto">

|  |  |  |  |
|----|----|----|----|
| void PageStackAttached::replace | ( | const QVariant & | <span class="paramname">*page*</span>, |
|  |  | const QVariantMap & | <span class="paramname">*properties*</span><span class="paramdefsep"> = </span><span class="paramdefval">QVariantMap()</span> ) |

</div>

<div class="memdoc">

\qmlattachedmethod void PageStack::replace(variant page, object
properties)

Definition at line
<a href="pagestackattached_8cpp_source.html#l00123" class="el">123</a>
of file <a href="pagestackattached_8cpp_source.html"
class="el">pagestackattached.cpp</a>.

</div>

</div>

<span id="aa54b0fd1f3b6aaa5cdbd062a07e92522"></span>

## <span class="permalink">[◆ ](#aa54b0fd1f3b6aaa5cdbd062a07e92522)</span>setPageStack()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void PageStackAttached::setPageStack | ( | QQuickItem \* | <span class="paramname">*pageStack*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="pagestackattached_8cpp_source.html#l00077" class="el">77</a> of
file <a href="pagestackattached_8cpp_source.html"
class="el">pagestackattached.cpp</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="pagestackattached_8h_source.html"
  class="el">pagestackattached.h</a>
- <a href="pagestackattached_8cpp_source.html"
  class="el">pagestackattached.cpp</a>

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
