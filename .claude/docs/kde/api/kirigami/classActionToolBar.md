<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# ActionToolBar

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=ActionToolBar)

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

ActionToolBar Class Reference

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
<tr id="r_a041569018dd77c16c375b2ec80492cf4"
class="memitem:a041569018dd77c16c375b2ec80492cf4">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a041569018dd77c16c375b2ec80492cf4"
class="el">actions</a></td>
</tr>
<tr id="r_a23223477cf053d3a31d1a36bfb687b9d"
class="memitem:a23223477cf053d3a31d1a36bfb687b9d">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a23223477cf053d3a31d1a36bfb687b9d"
class="el">alignment</a></td>
</tr>
<tr id="r_a45a71980ded22aca2681c689577d1a51"
class="memitem:a45a71980ded22aca2681c689577d1a51">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#a45a71980ded22aca2681c689577d1a51"
class="el">display</a></td>
</tr>
<tr id="r_a1a524cb4be525dfb9b4fa0a4c0164513"
class="memitem:a1a524cb4be525dfb9b4fa0a4c0164513">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a1a524cb4be525dfb9b4fa0a4c0164513"
class="el">flat</a></td>
</tr>
<tr id="r_ac31dec99b63fabb23ef0a1a24540ce06"
class="memitem:ac31dec99b63fabb23ef0a1a24540ce06">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#ac31dec99b63fabb23ef0a1a24540ce06"
class="el">heightMode</a></td>
</tr>
<tr id="r_aee4c5fe469d9a48ec9d60a43cfe0f8f3"
class="memitem:aee4c5fe469d9a48ec9d60a43cfe0f8f3">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#aee4c5fe469d9a48ec9d60a43cfe0f8f3"
class="el">maximumContentWidth</a></td>
</tr>
<tr id="r_adacb661cce32c4284235b1d2a62cbdc8"
class="memitem:adacb661cce32c4284235b1d2a62cbdc8">
<td class="memItemLeft">string </td>
<td class="memItemRight"><a href="#adacb661cce32c4284235b1d2a62cbdc8"
class="el">overflowIconName</a></td>
</tr>
<tr id="r_a609fa026f202ac3e0181813c4f67abb3"
class="memitem:a609fa026f202ac3e0181813c4f67abb3">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#a609fa026f202ac3e0181813c4f67abb3"
class="el">position</a></td>
</tr>
<tr id="r_a25dc0c17d5ef2fe93acfe6a0ddb17643"
class="memitem:a25dc0c17d5ef2fe93acfe6a0ddb17643">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a25dc0c17d5ef2fe93acfe6a0ddb17643"
class="el">visibleWidth</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

A toolbar built from a list of actions.

\qmltype <a href="classActionToolBar.html" class="el"
title="A toolbar built from a list of actions.">ActionToolBar</a>
\inqmlmodule org.kde.kirigami

Creates a toolbar out of a list of \l actions. Each item is a
QtQuick.Controls.ToolButton by default, but this can be overridden by
setting the
<a href="classAction.html#aefb1cbd04f785dd1064995705559e7dd" class="el"
title="This property holds the component that should be used for displaying this action.">Action.displayComponent</a>
property on that item's <a href="classAction.html" class="el"
title="An item that represents an abstract Action.">Action</a>.

The default behavior of <a href="classActionToolBar.html" class="el"
title="A toolbar built from a list of actions.">ActionToolBar</a> is to
display as many items as possible, placing the ones that don't fit into
an overflow menu. You can control this behavior by setting the
displayHint property on an item's <a href="classAction.html" class="el"
title="An item that represents an abstract Action.">Action</a>. For
example, when setting the DisplayHint.KeepVisible display hint,
<a href="classActionToolBar.html" class="el"
title="A toolbar built from a list of actions.">ActionToolBar</a> will
try to keep that action's item in view as long as possible, transforming
it into an icon-only button if a button with an icon and text doesn't
fit.

Since  
2.5

Definition at line
<a href="ActionToolBar_8qml_source.html#l00033" class="el">33</a> of
file <a href="ActionToolBar_8qml_source.html"
class="el">ActionToolBar.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a041569018dd77c16c375b2ec80492cf4"></span>

## <span class="permalink">[◆ ](#a041569018dd77c16c375b2ec80492cf4)</span>actions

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
<td class="memname">alias ActionToolBar::actions</td>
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

This property holds a list of visible actions.

\qmlproperty list\<Action\>
<a href="#a041569018dd77c16c375b2ec80492cf4" class="el"
title="This property holds a list of visible actions.">ActionToolBar::actions</a>

The <a href="classActionToolBar.html" class="el"
title="A toolbar built from a list of actions.">ActionToolBar</a> will
try to display as many actions as possible. The ones that don't fit will
go into an overflow menu.

Remarks  
This property is read-only

Definition at line
<a href="ActionToolBar_8qml_source.html#l00045" class="el">45</a> of
file <a href="ActionToolBar_8qml_source.html"
class="el">ActionToolBar.qml</a>.

</div>

</div>

<span id="a23223477cf053d3a31d1a36bfb687b9d"></span>

## <span class="permalink">[◆ ](#a23223477cf053d3a31d1a36bfb687b9d)</span>alignment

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
<td class="memname">alias ActionToolBar::alignment</td>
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

This property holds the alignment of the buttons.

\qmlproperty Qt::Alignment
<a href="#a23223477cf053d3a31d1a36bfb687b9d" class="el"
title="This property holds the alignment of the buttons.">ActionToolBar::alignment</a>

When there is more space available than required by the visible
delegates, we need to determine how to place the delegates.

When there is more space available than required by the visible action
delegates, we need to determine where to position them.

default: `Qt.AlignLeft`

See also  
Qt::AlignmentFlag

Definition at line
<a href="ActionToolBar_8qml_source.html#l00084" class="el">84</a> of
file <a href="ActionToolBar_8qml_source.html"
class="el">ActionToolBar.qml</a>.

</div>

</div>

<span id="a45a71980ded22aca2681c689577d1a51"></span>

## <span class="permalink">[◆ ](#a45a71980ded22aca2681c689577d1a51)</span>display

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
<td class="memname">int ActionToolBar::display</td>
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

This property determines how the icon and text are displayed within the
button.

Permitted values are: \list

- Button.IconOnly
- Button.TextOnly
- Button.TextBesideIcon
- Button.TextUnderIcon \endlist

default: `Controls.Button.TextBesideIcon`

See also  
AbstractButton

Definition at line
<a href="ActionToolBar_8qml_source.html#l00068" class="el">68</a> of
file <a href="ActionToolBar_8qml_source.html"
class="el">ActionToolBar.qml</a>.

</div>

</div>

<span id="a1a524cb4be525dfb9b4fa0a4c0164513"></span>

## <span class="permalink">[◆ ](#a1a524cb4be525dfb9b4fa0a4c0164513)</span>flat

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
<td class="memname">bool ActionToolBar::flat</td>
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

This property holds whether the buttons will have a flat/ToolButton
style appearance.

default: `true`

Definition at line
<a href="ActionToolBar_8qml_source.html#l00052" class="el">52</a> of
file <a href="ActionToolBar_8qml_source.html"
class="el">ActionToolBar.qml</a>.

</div>

</div>

<span id="ac31dec99b63fabb23ef0a1a24540ce06"></span>

## <span class="permalink">[◆ ](#ac31dec99b63fabb23ef0a1a24540ce06)</span>heightMode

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
<td class="memname">alias ActionToolBar::heightMode</td>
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

This property determines how to handle items that do not match the
<a href="classActionToolBar.html" class="el"
title="A toolbar built from a list of actions.">ActionToolBar</a>'s
height.

\qmlproperty enumeration
<a href="#ac31dec99b63fabb23ef0a1a24540ce06" class="el"
title="This property determines how to handle items that do not match the ActionToolBar&#39;s height.">ActionToolBar::heightMode</a>

Permitted values are: \list

- HeightMode.AlwaysCenter
- HeightMode.AlwaysFill
- HeightMode.ConstrainIfLarger \endlist

default: `HeightMode::ConstrainIfLarger`

Definition at line
<a href="ActionToolBar_8qml_source.html#l00142" class="el">142</a> of
file <a href="ActionToolBar_8qml_source.html"
class="el">ActionToolBar.qml</a>.

</div>

</div>

<span id="aee4c5fe469d9a48ec9d60a43cfe0f8f3"></span>

## <span class="permalink">[◆ ](#aee4c5fe469d9a48ec9d60a43cfe0f8f3)</span>maximumContentWidth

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
<td class="memname">alias ActionToolBar::maximumContentWidth</td>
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

This property holds the maximum width of the content.

\qmlproperty int <a href="#aee4c5fe469d9a48ec9d60a43cfe0f8f3" class="el"
title="This property holds the maximum width of the content.">ActionToolBar::maximumContentWidth</a>

If the <a href="classActionToolBar.html" class="el"
title="A toolbar built from a list of actions.">ActionToolBar</a>'s
width is larger than this value, empty space will be added on the sides,
according to the Alignment property.

The value of this property is derived from the
<a href="classActionToolBar.html" class="el"
title="A toolbar built from a list of actions.">ActionToolBar</a>'s
actions and their properties.

Remarks  
This property is read-only

Definition at line
<a href="ActionToolBar_8qml_source.html#l00112" class="el">112</a> of
file <a href="ActionToolBar_8qml_source.html"
class="el">ActionToolBar.qml</a>.

</div>

</div>

<span id="adacb661cce32c4284235b1d2a62cbdc8"></span>

## <span class="permalink">[◆ ](#adacb661cce32c4284235b1d2a62cbdc8)</span>overflowIconName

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
<td class="memname">string ActionToolBar::overflowIconName</td>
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

This property holds the name of the icon to use for the overflow menu
button.

default: `overflow-menu`

Since  
5.65

Definition at line
<a href="ActionToolBar_8qml_source.html#l00120" class="el">120</a> of
file <a href="ActionToolBar_8qml_source.html"
class="el">ActionToolBar.qml</a>.

</div>

</div>

<span id="a609fa026f202ac3e0181813c4f67abb3"></span>

## <span class="permalink">[◆ ](#a609fa026f202ac3e0181813c4f67abb3)</span>position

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
<td class="memname">int ActionToolBar::position</td>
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

This property holds the position of the toolbar.

If this <a href="classActionToolBar.html" class="el"
title="A toolbar built from a list of actions.">ActionToolBar</a> is the
contentItem of a QQC2 ToolBar, the position is automatically bound to
the ToolBar's position.

Permitted values are: \list

- ToolBar.Header: The toolbar is at the top, as a window or page header.
- ToolBar.Footer: The toolbar is at the bottom, as a window or page
  footer. \endlist

default: `QQC2.ToolBar.Header`

Definition at line
<a href="ActionToolBar_8qml_source.html#l00099" class="el">99</a> of
file <a href="ActionToolBar_8qml_source.html"
class="el">ActionToolBar.qml</a>.

</div>

</div>

<span id="a25dc0c17d5ef2fe93acfe6a0ddb17643"></span>

## <span class="permalink">[◆ ](#a25dc0c17d5ef2fe93acfe6a0ddb17643)</span>visibleWidth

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
<td class="memname">alias ActionToolBar::visibleWidth</td>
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

\qmlproperty int ActionToolbar::visibleWidth This property holds the
combined width of all visible delegates.

Remarks  
This property is read-only

Definition at line
<a href="ActionToolBar_8qml_source.html#l00126" class="el">126</a> of
file <a href="ActionToolBar_8qml_source.html"
class="el">ActionToolBar.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="ActionToolBar_8qml_source.html"
  class="el">ActionToolBar.qml</a>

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
