<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# SizeGroup

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=SizeGroup)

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

SizeGroup Class Reference

</div>

</div>

</div>

<div class="contents">

`#include <`<a href="sizegroup_8h_source.html"
class="el"><code>sizegroup.h</code></a>`>`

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
<tr id="r_ada52813c7f2876a7d6b36e4ff162667b"
class="memitem:ada52813c7f2876a7d6b36e4ff162667b">
<td class="memItemLeft">enum  </td>
<td class="memItemRight"><a href="#ada52813c7f2876a7d6b36e4ff162667b"
class="el">Mode</a> { <strong>None</strong> = 0 , <a
href="#ada52813c7f2876a7d6b36e4ff162667baf345fb3a0275a7870d577702927affff"
class="el">Width</a> = 1 , <a
href="#ada52813c7f2876a7d6b36e4ff162667ba2ecfb25380e83bde2a3c8aea9e757c82"
class="el">Height</a> = 2 , <a
href="#ada52813c7f2876a7d6b36e4ff162667baefa06dec7e4643b249fbdb03435f530f"
class="el">Both</a> = 3 }</td>
</tr>
<tr id="r_a2a45efb68f3b98a6707d6a635f241e64"
class="memitem:a2a45efb68f3b98a6707d6a635f241e64">
<td class="memItemLeft">typedef QFlags&lt; <a
href="#ada52813c7f2876a7d6b36e4ff162667b" class="el">Mode</a> &gt; </td>
<td class="memItemRight"><a href="#a2a45efb68f3b98a6707d6a635f241e64"
class="el">Modes</a></td>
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
<tr id="r_a5b7b8ce628ce17d6ca72ad9d6e8b410b"
class="memitem:a5b7b8ce628ce17d6ca72ad9d6e8b410b">
<td class="memItemLeft">QQmlListProperty&lt; QQuickItem &gt; </td>
<td class="memItemRight"><a href="#a5b7b8ce628ce17d6ca72ad9d6e8b410b"
class="el">items</a></td>
</tr>
<tr id="r_afe85feed6ff27721d020de4a0ecfafdc"
class="memitem:afe85feed6ff27721d020de4a0ecfafdc">
<td class="memItemLeft"><a href="#ada52813c7f2876a7d6b36e4ff162667b"
class="el">Mode</a> </td>
<td class="memItemRight"><a href="#afe85feed6ff27721d020de4a0ecfafdc"
class="el">mode</a></td>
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
<tr id="r_aeb23cf15e83c57d72d1eba67aed9cf54"
class="memitem:aeb23cf15e83c57d72d1eba67aed9cf54">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#aeb23cf15e83c57d72d1eba67aed9cf54"
class="el">adjustItems</a> (<a href="#ada52813c7f2876a7d6b36e4ff162667b"
class="el">Mode</a> whatChanged)</td>
</tr>
<tr id="r_a64bbf3d6721353af120279ecce586acc"
class="memitem:a64bbf3d6721353af120279ecce586acc">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a64bbf3d6721353af120279ecce586acc"
class="el">classBegin</a> () override</td>
</tr>
<tr id="r_a78d4351a91c9f8578d070167045e1aac"
class="memitem:a78d4351a91c9f8578d070167045e1aac">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a78d4351a91c9f8578d070167045e1aac"
class="el">componentComplete</a> () override</td>
</tr>
<tr id="r_af2d99319d3d92610f2188e32bd949f4b"
class="memitem:af2d99319d3d92610f2188e32bd949f4b">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#af2d99319d3d92610f2188e32bd949f4b"
class="el">connectItem</a> (QQuickItem *item)</td>
</tr>
<tr id="r_ad8983dbce3d93ff7c44a5271c11da21a"
class="memitem:ad8983dbce3d93ff7c44a5271c11da21a">
<td class="memItemLeft"><span
id="ad8983dbce3d93ff7c44a5271c11da21a"></span> QQmlListProperty&lt;
QQuickItem &gt; </td>
<td class="memItemRight"><strong>items</strong> ()</td>
</tr>
<tr id="r_a25e2ea625878864877b885c6ca2d7032"
class="memitem:a25e2ea625878864877b885c6ca2d7032">
<td class="memItemLeft"><span
id="a25e2ea625878864877b885c6ca2d7032"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>modeChanged</strong> ()</td>
</tr>
<tr id="r_a3e27e313b6d0fccfd6b485d53148d396"
class="memitem:a3e27e313b6d0fccfd6b485d53148d396">
<td class="memItemLeft">Q_INVOKABLE void </td>
<td class="memItemRight"><a href="#a3e27e313b6d0fccfd6b485d53148d396"
class="el">relayout</a> ()</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

<a href="classSizeGroup.html" class="el"
title="SizeGroup is a utility object that makes groups of items request the same size.">SizeGroup</a>
is a utility object that makes groups of items request the same size.

\qmltype <a href="classSizeGroup.html" class="el"
title="SizeGroup is a utility object that makes groups of items request the same size.">SizeGroup</a>
\inqmlmodule org.kde.kirigami.layouts

Definition at line
<a href="sizegroup_8h_source.html#l00023" class="el">23</a> of file
<a href="sizegroup_8h_source.html" class="el">sizegroup.h</a>.

</div>

<span id="doc-typedef-members"></span>

## Member Typedef Documentation

<span id="a2a45efb68f3b98a6707d6a635f241e64"></span>

## <span class="permalink">[◆ ](#a2a45efb68f3b98a6707d6a635f241e64)</span>Modes

<div class="memitem">

<div class="memproto">

|  |
|----|
| typedef QFlags\< <a href="#ada52813c7f2876a7d6b36e4ff162667b" class="el">Mode</a> \> SizeGroup::Modes |

</div>

<div class="memdoc">

Definition at line
<a href="sizegroup_8h_source.html#l00037" class="el">37</a> of file
<a href="sizegroup_8h_source.html" class="el">sizegroup.h</a>.

</div>

</div>

<span id="doc-enum-members"></span>

## Member Enumeration Documentation

<span id="ada52813c7f2876a7d6b36e4ff162667b"></span>

## <span class="permalink">[◆ ](#ada52813c7f2876a7d6b36e4ff162667b)</span>Mode

<div class="memitem">

<div class="memproto">

|                                                   |
|---------------------------------------------------|
| enum <a href="#ada52813c7f2876a7d6b36e4ff162667b" 
 class="el">SizeGroup::Mode</a>                     |

</div>

<div class="memdoc">

<table class="fieldtable">
<thead>
<tr>
<th colspan="2">Enumerator</th>
</tr>
</thead>
<tbody>
<tr>
<td class="fieldname"><span
id="ada52813c7f2876a7d6b36e4ff162667baf345fb3a0275a7870d577702927affff"></span>Width </td>
<td class="fielddoc"><p><a href="classSizeGroup.html" class="el"
title="SizeGroup is a utility object that makes groups of items request the same size.">SizeGroup</a>
does nothing.</p></td>
</tr>
<tr>
<td class="fieldname"><span
id="ada52813c7f2876a7d6b36e4ff162667ba2ecfb25380e83bde2a3c8aea9e757c82"></span>Height </td>
<td class="fielddoc"><p><a href="classSizeGroup.html" class="el"
title="SizeGroup is a utility object that makes groups of items request the same size.">SizeGroup</a>
syncs item widths.</p></td>
</tr>
<tr>
<td class="fieldname"><span
id="ada52813c7f2876a7d6b36e4ff162667baefa06dec7e4643b249fbdb03435f530f"></span>Both </td>
<td class="fielddoc"><p><a href="classSizeGroup.html" class="el"
title="SizeGroup is a utility object that makes groups of items request the same size.">SizeGroup</a>
syncs item heights.</p></td>
</tr>
</tbody>
</table>

Definition at line
<a href="sizegroup_8h_source.html#l00030" class="el">30</a> of file
<a href="sizegroup_8h_source.html" class="el">sizegroup.h</a>.

</div>

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a5b7b8ce628ce17d6ca72ad9d6e8b410b"></span>

## <span class="permalink">[◆ ](#a5b7b8ce628ce17d6ca72ad9d6e8b410b)</span>items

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
<td class="memname">QQmlListProperty&lt; QQuickItem &gt;
SizeGroup::items</td>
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

\qmlproperty list\<Item\> <a href="#a5b7b8ce628ce17d6ca72ad9d6e8b410b"
class="el">SizeGroup::items</a> Which items this
<a href="classSizeGroup.html" class="el"
title="SizeGroup is a utility object that makes groups of items request the same size.">SizeGroup</a>
should adjust

Definition at line
<a href="sizegroup_8h_source.html#l00064" class="el">64</a> of file
<a href="sizegroup_8h_source.html" class="el">sizegroup.h</a>.

</div>

</div>

<span id="afe85feed6ff27721d020de4a0ecfafdc"></span>

## <span class="permalink">[◆ ](#afe85feed6ff27721d020de4a0ecfafdc)</span>mode

<div class="memitem">

<div class="memproto">

|  |
|----|
| <a href="#ada52813c7f2876a7d6b36e4ff162667b" class="el">Mode</a> SizeGroup::mode |

</div>

<div class="memdoc">

\qmlproperty enumeration <a href="#afe85feed6ff27721d020de4a0ecfafdc"
class="el">SizeGroup::mode</a> Which dimensions this
<a href="classSizeGroup.html" class="el"
title="SizeGroup is a utility object that makes groups of items request the same size.">SizeGroup</a>
should adjust.

Possible values are: \list

- None: <a href="classSizeGroup.html" class="el"
  title="SizeGroup is a utility object that makes groups of items request the same size.">SizeGroup</a>
  does nothing
- Width: <a href="classSizeGroup.html" class="el"
  title="SizeGroup is a utility object that makes groups of items request the same size.">SizeGroup</a>
  syncs item widths
- Height: <a href="classSizeGroup.html" class="el"
  title="SizeGroup is a utility object that makes groups of items request the same size.">SizeGroup</a>
  syncs item heights
- Both: <a href="classSizeGroup.html" class="el"
  title="SizeGroup is a utility object that makes groups of items request the same size.">SizeGroup</a>
  syncs both item widths and heights \endlist

Definition at line
<a href="sizegroup_8h_source.html#l00057" class="el">57</a> of file
<a href="sizegroup_8h_source.html" class="el">sizegroup.h</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="aeb23cf15e83c57d72d1eba67aed9cf54"></span>

## <span class="permalink">[◆ ](#aeb23cf15e83c57d72d1eba67aed9cf54)</span>adjustItems()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void SizeGroup::adjustItems | ( | <a href="#ada52813c7f2876a7d6b36e4ff162667b" class="el">Mode</a> | <span class="paramname">*whatChanged*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="sizegroup_8cpp_source.html#l00070" class="el">70</a> of file
<a href="sizegroup_8cpp_source.html" class="el">sizegroup.cpp</a>.

</div>

</div>

<span id="a64bbf3d6721353af120279ecce586acc"></span>

## <span class="permalink">[◆ ](#a64bbf3d6721353af120279ecce586acc)</span>classBegin()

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
<td class="memname">void SizeGroup::classBegin</td>
<td>(</td>
<td class="paramname"><span class="paramname"><em></em></span></td>
<td>)</td>
<td></td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel inline">inline</span><span
class="mlabel override">override</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Definition at line
<a href="sizegroup_8h_source.html#l00079" class="el">79</a> of file
<a href="sizegroup_8h_source.html" class="el">sizegroup.h</a>.

</div>

</div>

<span id="a78d4351a91c9f8578d070167045e1aac"></span>

## <span class="permalink">[◆ ](#a78d4351a91c9f8578d070167045e1aac)</span>componentComplete()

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
<td class="memname">void SizeGroup::componentComplete</td>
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
<a href="sizegroup_8cpp_source.html#l00065" class="el">65</a> of file
<a href="sizegroup_8cpp_source.html" class="el">sizegroup.cpp</a>.

</div>

</div>

<span id="af2d99319d3d92610f2188e32bd949f4b"></span>

## <span class="permalink">[◆ ](#af2d99319d3d92610f2188e32bd949f4b)</span>connectItem()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void SizeGroup::connectItem | ( | QQuickItem \* | <span class="paramname">*item*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="sizegroup_8cpp_source.html#l00038" class="el">38</a> of file
<a href="sizegroup_8cpp_source.html" class="el">sizegroup.cpp</a>.

</div>

</div>

<span id="a3e27e313b6d0fccfd6b485d53148d396"></span>

## <span class="permalink">[◆ ](#a3e27e313b6d0fccfd6b485d53148d396)</span>relayout()

<div class="memitem">

<div class="memproto">

|                          |     |                                 |     |     |
|--------------------------|-----|---------------------------------|-----|-----|
| void SizeGroup::relayout | (   | <span class="paramname"></span> | )   |     |

</div>

<div class="memdoc">

\qmlmethod void <a href="#a3e27e313b6d0fccfd6b485d53148d396"
class="el">SizeGroup::relayout()</a> Forces the
<a href="classSizeGroup.html" class="el"
title="SizeGroup is a utility object that makes groups of items request the same size.">SizeGroup</a>
to relayout items.

Normally this is never needed as the
<a href="classSizeGroup.html" class="el"
title="SizeGroup is a utility object that makes groups of items request the same size.">SizeGroup</a>
automatically relayout items as they're added and their sizes change.

Definition at line
<a href="sizegroup_8cpp_source.html#l00060" class="el">60</a> of file
<a href="sizegroup_8cpp_source.html" class="el">sizegroup.cpp</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="sizegroup_8h_source.html" class="el">sizegroup.h</a>
- <a href="sizegroup_8cpp_source.html" class="el">sizegroup.cpp</a>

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
