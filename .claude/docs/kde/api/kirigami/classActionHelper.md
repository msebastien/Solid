<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# ActionHelper

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=ActionHelper)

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

ActionHelper Class Reference

</div>

</div>

</div>

<div class="contents">

`#include <`<a href="actionhelper_8h_source.html"
class="el"><code>actionhelper.h</code></a>`>`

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
<tr id="r_a2e549f0e24f91f317d64e88367153315"
class="memitem:a2e549f0e24f91f317d64e88367153315">
<td class="memItemLeft"> </td>
<td class="memItemRight"><a href="#a2e549f0e24f91f317d64e88367153315"
class="el">ActionHelper</a> (QObject *parent=nullptr)</td>
</tr>
<tr id="r_a326d2a4935637821db9c4f37ccc5b2af"
class="memitem:a326d2a4935637821db9c4f37ccc5b2af">
<td class="memItemLeft">Q_INVOKABLE QList&lt; QKeySequence &gt; </td>
<td class="memItemRight"><a href="#a326d2a4935637821db9c4f37ccc5b2af"
class="el">alternateShortcuts</a> (QAction *action) const</td>
</tr>
<tr id="r_a6d2d86d4fb3f80eb95133f99386e0a34"
class="memitem:a6d2d86d4fb3f80eb95133f99386e0a34">
<td class="memItemLeft">Q_INVOKABLE QString </td>
<td class="memItemRight"><a href="#a6d2d86d4fb3f80eb95133f99386e0a34"
class="el">iconName</a> (const QIcon &amp;icon) const</td>
</tr>
<tr id="r_a4235df4ec122702417bf81e54651f467"
class="memitem:a4235df4ec122702417bf81e54651f467">
<td class="memItemLeft">Q_INVOKABLE QString </td>
<td class="memItemRight"><a href="#a4235df4ec122702417bf81e54651f467"
class="el">nativeKey</a> (const QKeySequence &amp;keys)</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

This is private API, do not use.

Definition at line
<a href="actionhelper_8h_source.html#l00010" class="el">10</a> of file
<a href="actionhelper_8h_source.html" class="el">actionhelper.h</a>.

</div>

<span id="doc-constructors"></span>

## Constructor & Destructor Documentation

<span id="a2e549f0e24f91f317d64e88367153315"></span>

## <span class="permalink">[◆ ](#a2e549f0e24f91f317d64e88367153315)</span>ActionHelper()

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
<td class="memname">ActionHelper::ActionHelper</td>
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
<a href="actionhelper_8cpp_source.html#l00006" class="el">6</a> of file
<a href="actionhelper_8cpp_source.html" class="el">actionhelper.cpp</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a326d2a4935637821db9c4f37ccc5b2af"></span>

## <span class="permalink">[◆ ](#a326d2a4935637821db9c4f37ccc5b2af)</span>alternateShortcuts()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| QList\< QKeySequence \> ActionHelper::alternateShortcuts | ( | QAction \* | <span class="paramname">*action*</span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="actionhelper_8cpp_source.html#l00021" class="el">21</a> of file
<a href="actionhelper_8cpp_source.html" class="el">actionhelper.cpp</a>.

</div>

</div>

<span id="a6d2d86d4fb3f80eb95133f99386e0a34"></span>

## <span class="permalink">[◆ ](#a6d2d86d4fb3f80eb95133f99386e0a34)</span>iconName()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| QString ActionHelper::iconName | ( | const QIcon & | <span class="paramname">*icon*</span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="actionhelper_8cpp_source.html#l00016" class="el">16</a> of file
<a href="actionhelper_8cpp_source.html" class="el">actionhelper.cpp</a>.

</div>

</div>

<span id="a4235df4ec122702417bf81e54651f467"></span>

## <span class="permalink">[◆ ](#a4235df4ec122702417bf81e54651f467)</span>nativeKey()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| QString ActionHelper::nativeKey | ( | const QKeySequence & | <span class="paramname">*keys*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="actionhelper_8cpp_source.html#l00011" class="el">11</a> of file
<a href="actionhelper_8cpp_source.html" class="el">actionhelper.cpp</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="actionhelper_8h_source.html" class="el">actionhelper.h</a>
- <a href="actionhelper_8cpp_source.html" class="el">actionhelper.cpp</a>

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
