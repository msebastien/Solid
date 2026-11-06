<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# DisplayHint

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=DisplayHint)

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

DisplayHint Class Reference

</div>

</div>

</div>

<div class="contents">

`#include <`<a href="displayhint_8h_source.html"
class="el"><code>displayhint.h</code></a>`>`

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
<tr id="r_a12a97ab2aa226d34bdd3fea1a88f540b"
class="memitem:a12a97ab2aa226d34bdd3fea1a88f540b">
<td class="memItemLeft">typedef QFlags&lt; Hint &gt; </td>
<td class="memItemRight"><a href="#a12a97ab2aa226d34bdd3fea1a88f540b"
class="el">DisplayHints</a></td>
</tr>
<tr id="r_a550ce3f9fdfe6d3a00084731fe9f7a0a"
class="memitem:a550ce3f9fdfe6d3a00084731fe9f7a0a">
<td class="memItemLeft">enum  </td>
<td class="memItemRight"><strong>Hint</strong> : uint {<br />
  <strong>NoPreference</strong> = 0 , <strong>IconOnly</strong> = 1 ,
<strong>KeepVisible</strong> = 2 , <strong>AlwaysHide</strong> = 4
,<br />
  <strong>HideChildIndicator</strong> = 8<br />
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
<td colspan="2"><h2 id="header-pub-methods" class="groupheader"><span
id="pub-methods"></span> Public Member Functions</h2></td>
</tr>
<tr id="r_a67ad4f5c71514b2558a36a86a0786751"
class="memitem:a67ad4f5c71514b2558a36a86a0786751">
<td class="memItemLeft">Q_INVOKABLE bool </td>
<td class="memItemRight"><a href="#a67ad4f5c71514b2558a36a86a0786751"
class="el">displayHintSet</a> (DisplayHints values, Hint hint)</td>
</tr>
<tr id="r_a7a07d08ee27dbcec71ffd9b93b961d0d"
class="memitem:a7a07d08ee27dbcec71ffd9b93b961d0d">
<td class="memItemLeft">Q_INVOKABLE bool </td>
<td class="memItemRight"><a href="#a7a07d08ee27dbcec71ffd9b93b961d0d"
class="el">displayHintSet</a> (QObject *object, Hint hint)</td>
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
<tr id="r_a4666e851b1e12b9a15ca16cb5ec8e6e4"
class="memitem:a4666e851b1e12b9a15ca16cb5ec8e6e4">
<td class="memItemLeft">static bool </td>
<td class="memItemRight"><a href="#a4666e851b1e12b9a15ca16cb5ec8e6e4"
class="el">isDisplayHintSet</a> (DisplayHints values, Hint hint)</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

Hints for implementations using Actions indicating preferences about how
to display the action.

\qmlsingletontype <a href="classDisplayHint.html" class="el"
title="Hints for implementations using Actions indicating preferences about how to display the action.">DisplayHint</a>
\inqmlmodule org.kde.kirigami.layouts

This is a singleton type.

Possible hint values are: \list

- NoPreference: Indicates there is no specific preference.
- IconOnly: Only display an icon for this
  <a href="classAction.html" class="el"
  title="An item that represents an abstract Action.">Action</a>
- KeepVisible: Try to keep the action visible even when space
  constrained. Mutually exclusive with AlwaysHide, KeepVisible has
  priority.
- AlwaysHide: If possible, hide the action in an overflow menu or
  similar location. Mutually exclusive with KeepVisible, KeepVisible has
  priority.
- HideChildIndicator: When this action has children, do not display any
  indicator (like a menu arrow) for this action. \endlist

Definition at line
<a href="displayhint_8h_source.html#l00030" class="el">30</a> of file
<a href="displayhint_8h_source.html" class="el">displayhint.h</a>.

</div>

<span id="doc-typedef-members"></span>

## Member Typedef Documentation

<span id="a12a97ab2aa226d34bdd3fea1a88f540b"></span>

## <span class="permalink">[◆ ](#a12a97ab2aa226d34bdd3fea1a88f540b)</span>DisplayHints

<div class="memitem">

<div class="memproto">

|                                                    |
|----------------------------------------------------|
| typedef QFlags\< Hint \> DisplayHint::DisplayHints |

</div>

<div class="memdoc">

Definition at line
<a href="displayhint_8h_source.html#l00044" class="el">44</a> of file
<a href="displayhint_8h_source.html" class="el">displayhint.h</a>.

</div>

</div>

<span id="doc-enum-members"></span>

## Member Enumeration Documentation

<span id="a550ce3f9fdfe6d3a00084731fe9f7a0a"></span>

## <span class="permalink">[◆ ](#a550ce3f9fdfe6d3a00084731fe9f7a0a)</span>Hint

<div class="memitem">

<div class="memproto">

|                               |
|-------------------------------|
| enum DisplayHint::Hint : uint |

</div>

<div class="memdoc">

Definition at line
<a href="displayhint_8h_source.html#l00037" class="el">37</a> of file
<a href="displayhint_8h_source.html" class="el">displayhint.h</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a67ad4f5c71514b2558a36a86a0786751"></span>

## <span class="permalink">[◆ ](#a67ad4f5c71514b2558a36a86a0786751)</span>displayHintSet() <span class="overload">\[1/2\]</span>

<div class="memitem">

<div class="memproto">

|  |  |  |  |
|----|----|----|----|
| bool DisplayHint::displayHintSet | ( | DisplayHints | <span class="paramname">*values*</span>, |
|  |  | Hint | <span class="paramname">*hint*</span> ) |

</div>

<div class="memdoc">

\qmlmethod bool <a href="#a67ad4f5c71514b2558a36a86a0786751"
class="el">DisplayHint::displayHintSet(DisplayHints values, Hint
hint)</a>

Helper function to check if a certain display hint has been set.

This function is mostly convenience to enforce certain behaviour of the
various display hints, primarily the mutual exclusivity of KeepVisible
and AlwaysHide.

*values* The display hints to check.

*hint* The display hint to check if it is set.

Return `true` if the hint was set for this action, false if not.

Since  
2.14

Definition at line
<a href="displayhint_8cpp_source.html#l00013" class="el">13</a> of file
<a href="displayhint_8cpp_source.html" class="el">displayhint.cpp</a>.

</div>

</div>

<span id="a7a07d08ee27dbcec71ffd9b93b961d0d"></span>

## <span class="permalink">[◆ ](#a7a07d08ee27dbcec71ffd9b93b961d0d)</span>displayHintSet() <span class="overload">\[2/2\]</span>

<div class="memitem">

<div class="memproto">

|  |  |  |  |
|----|----|----|----|
| bool DisplayHint::displayHintSet | ( | QObject \* | <span class="paramname">*object*</span>, |
|  |  | DisplayHint::Hint | <span class="paramname">*hint*</span> ) |

</div>

<div class="memdoc">

\qmlmethod bool DisplayHint::displayHintSet(QtObject object, Hint hint)

Check if a certain display hint has been set on an object.

This overloads <a href="#a67ad4f5c71514b2558a36a86a0786751"
class="el">displayHintSet(DisplayHints, Hint)</a> to accept a QObject
instance. This object is checked to see if it has a displayHint property
and if so, if that property has *hint* set.

*object* The object to check.

*hint* The hint to check for.

Returns `false` if object is null, object has no displayHint property or
the hint was not set. `true` if it has the property and the hint is set.

Definition at line
<a href="displayhint_8cpp_source.html#l00018" class="el">18</a> of file
<a href="displayhint_8cpp_source.html" class="el">displayhint.cpp</a>.

</div>

</div>

<span id="a4666e851b1e12b9a15ca16cb5ec8e6e4"></span>

## <span class="permalink">[◆ ](#a4666e851b1e12b9a15ca16cb5ec8e6e4)</span>isDisplayHintSet()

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
<td class="memname">bool DisplayHint::isDisplayHintSet</td>
<td>(</td>
<td class="paramtype">DisplayHint::DisplayHints</td>
<td class="paramname"><span
class="paramname"><em>values</em></span>,</td>
</tr>
<tr>
<td class="paramkey"></td>
<td></td>
<td class="paramtype">DisplayHint::Hint</td>
<td class="paramname"><span
class="paramname"><em>hint</em></span> )</td>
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

Static version of <a href="#a67ad4f5c71514b2558a36a86a0786751"
class="el">displayHintSet(DisplayHints, Hint)</a> that can be called
from C++ code.

Definition at line
<a href="displayhint_8cpp_source.html#l00032" class="el">32</a> of file
<a href="displayhint_8cpp_source.html" class="el">displayhint.cpp</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="displayhint_8h_source.html" class="el">displayhint.h</a>
- <a href="displayhint_8cpp_source.html" class="el">displayhint.cpp</a>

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
