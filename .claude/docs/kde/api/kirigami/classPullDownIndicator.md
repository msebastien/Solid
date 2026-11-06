<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# PullDownIndicator

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=PullDownIndicator)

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

PullDownIndicator Class Reference

</div>

</div>

</div>

<div class="contents">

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
<tr id="r_ac25fb4635d1461a53b03cc75dc50b115"
class="memitem:ac25fb4635d1461a53b03cc75dc50b115">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#ac25fb4635d1461a53b03cc75dc50b115"
class="el">active</a></td>
</tr>
<tr id="r_a6de3191775112089c8eb83a85c2b1c04"
class="memitem:a6de3191775112089c8eb83a85c2b1c04">
<td class="memItemLeft">Flickable </td>
<td class="memItemRight"><a href="#a6de3191775112089c8eb83a85c2b1c04"
class="el">flickable</a></td>
</tr>
<tr id="r_a92ce465e0dc7107322382b3ef8a54158"
class="memitem:a92ce465e0dc7107322382b3ef8a54158">
<td class="memItemLeft">real </td>
<td class="memItemRight"><a href="#a92ce465e0dc7107322382b3ef8a54158"
class="el">progress</a></td>
</tr>
<tr id="r_a8b847e25a6386e8ef161a930072f202a"
class="memitem:a8b847e25a6386e8ef161a930072f202a">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#a8b847e25a6386e8ef161a930072f202a"
class="el">refreshDelay</a></td>
</tr>
<tr id="r_a5dc1128be165333614099a450be1fe22"
class="memitem:a5dc1128be165333614099a450be1fe22">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a5dc1128be165333614099a450be1fe22"
class="el">refreshing</a></td>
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
<tr id="r_a503733f01b21742a1cd3820c56410908"
class="memitem:a503733f01b21742a1cd3820c56410908">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a503733f01b21742a1cd3820c56410908"
class="el">triggered</a> ()</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

A pull-down to refresh indicator that can be added to any Flickable or
<a href="classScrollablePage.html" class="el"
title="ScrollablePage is a Page that holds scrollable content, such as a ListView.">ScrollablePage</a>.

Definition at line
<a href="PullDownIndicator_8qml_source.html#l00015" class="el">15</a> of
file <a href="PullDownIndicator_8qml_source.html"
class="el">PullDownIndicator.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="ac25fb4635d1461a53b03cc75dc50b115"></span>

## <span class="permalink">[◆ ](#ac25fb4635d1461a53b03cc75dc50b115)</span>active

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
<td class="memname">bool PullDownIndicator::active</td>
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

Whether to show the busy indicator at the top of the flickable.

This should be set to true whenever a refresh is in progress. It should
typically be set to true when
<a href="#a503733f01b21742a1cd3820c56410908" class="el"
title="emitted when the flickable is pulled down far enough to trigger a refresh">triggered()</a>
is emitted, and set to false when the refresh is complete. This is not
done automatically because the refresh may be triggered from outside the
indicator.

Definition at line
<a href="PullDownIndicator_8qml_source.html#l00032" class="el">32</a> of
file <a href="PullDownIndicator_8qml_source.html"
class="el">PullDownIndicator.qml</a>.

</div>

</div>

<span id="a6de3191775112089c8eb83a85c2b1c04"></span>

## <span class="permalink">[◆ ](#a6de3191775112089c8eb83a85c2b1c04)</span>flickable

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
<td class="memname">Flickable PullDownIndicator::flickable</td>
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

The flickable that this indicator is attached to.

If this is not set, the indicator will search for a Flickable in its
parent chain.

Definition at line
<a href="PullDownIndicator_8qml_source.html#l00023" class="el">23</a> of
file <a href="PullDownIndicator_8qml_source.html"
class="el">PullDownIndicator.qml</a>.

</div>

</div>

<span id="a92ce465e0dc7107322382b3ef8a54158"></span>

## <span class="permalink">[◆ ](#a92ce465e0dc7107322382b3ef8a54158)</span>progress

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
<td class="memname">real PullDownIndicator::progress</td>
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

How far the flickable has been pulled down, between 0 (not at all) and 1
(where a refresh is triggered).

Remarks  
This property is read-only

Definition at line
<a href="PullDownIndicator_8qml_source.html#l00037" class="el">37</a> of
file <a href="PullDownIndicator_8qml_source.html"
class="el">PullDownIndicator.qml</a>.

</div>

</div>

<span id="a8b847e25a6386e8ef161a930072f202a"></span>

## <span class="permalink">[◆ ](#a8b847e25a6386e8ef161a930072f202a)</span>refreshDelay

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
<td class="memname">int PullDownIndicator::refreshDelay</td>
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

Time to wait after the flickable has been pulled down before triggering
a refresh.

This gives the user a chance to back out of the refresh if they release
the flickable before the refreshDelay has elapsed.

Definition at line
<a href="PullDownIndicator_8qml_source.html#l00050" class="el">50</a> of
file <a href="PullDownIndicator_8qml_source.html"
class="el">PullDownIndicator.qml</a>.

</div>

</div>

<span id="a5dc1128be165333614099a450be1fe22"></span>

## <span class="permalink">[◆ ](#a5dc1128be165333614099a450be1fe22)</span>refreshing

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
<td class="memname">bool PullDownIndicator::refreshing</td>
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

Whether the Flickable or <a href="classScrollablePage.html" class="el"
title="ScrollablePage is a Page that holds scrollable content, such as a ListView.">ScrollablePage</a>
is actively asking for a refresh.

This should be bound to a <a href="classScrollablePage.html" class="el"
title="ScrollablePage is a Page that holds scrollable content, such as a ListView.">ScrollablePage</a>'s
refreshing value.

Definition at line
<a href="PullDownIndicator_8qml_source.html#l00043" class="el">43</a> of
file <a href="PullDownIndicator_8qml_source.html"
class="el">PullDownIndicator.qml</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a503733f01b21742a1cd3820c56410908"></span>

## <span class="permalink">[◆ ](#a503733f01b21742a1cd3820c56410908)</span>triggered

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
<td class="memname">void PullDownIndicator::triggered</td>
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

emitted when the flickable is pulled down far enough to trigger a
refresh

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="PullDownIndicator_8qml_source.html"
  class="el">PullDownIndicator.qml</a>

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
