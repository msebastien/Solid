<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# NameUtils

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=NameUtils)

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

NameUtils Class Reference

</div>

</div>

</div>

<div class="contents">

`#include <`<a href="nameutils_8h_source.html"
class="el"><code>nameutils.h</code></a>`>`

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
<tr id="r_a164cfa03a839f4ff1f2bc4c1c0628ac5"
class="memitem:a164cfa03a839f4ff1f2bc4c1c0628ac5">
<td class="memItemLeft">Q_INVOKABLE QColor </td>
<td class="memItemRight"><a href="#a164cfa03a839f4ff1f2bc4c1c0628ac5"
class="el">colorsFromString</a> (const QString &amp;name)</td>
</tr>
<tr id="r_a25ab8300c651c52c9dc4f495db258be6"
class="memitem:a25ab8300c651c52c9dc4f495db258be6">
<td class="memItemLeft">Q_INVOKABLE QString </td>
<td class="memItemRight"><a href="#a25ab8300c651c52c9dc4f495db258be6"
class="el">initialsFromString</a> (const QString &amp;name)</td>
</tr>
<tr id="r_abe70c1c0d4e910909e7336bb6a11a776"
class="memitem:abe70c1c0d4e910909e7336bb6a11a776">
<td class="memItemLeft">Q_INVOKABLE bool </td>
<td class="memItemRight"><a href="#abe70c1c0d4e910909e7336bb6a11a776"
class="el">isStringUnsuitableForInitials</a> (const QString
&amp;name)</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

Some utilities for processing names.

\qmltype <a href="classPagePool.html" class="el"
title="A pool of Page items.">PagePool</a> \inqmlmodule
org.kde.kirigami.controls

Given a string, typically a person name, this can extract initials or
assign a color for the name, useful for avatars.

See also  
<a href="classAvatar.html" class="el"
title="An element that represents a user, either with initials, an icon, or a profile image.">Avatar</a>

Definition at line
<a href="nameutils_8h_source.html#l00024" class="el">24</a> of file
<a href="nameutils_8h_source.html" class="el">nameutils.h</a>.

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a164cfa03a839f4ff1f2bc4c1c0628ac5"></span>

## <span class="permalink">[◆ ](#a164cfa03a839f4ff1f2bc4c1c0628ac5)</span>colorsFromString()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| auto NameUtils::colorsFromString | ( | const QString & | <span class="paramname">*name*</span> | ) |  |

</div>

<div class="memdoc">

\qmlmethod color NameUtils::colorsFromString(string name)

Give a possible color for the string, use to have avatars of discernable
colors

Definition at line
<a href="nameutils_8cpp_source.html#l00101" class="el">101</a> of file
<a href="nameutils_8cpp_source.html" class="el">nameutils.cpp</a>.

</div>

</div>

<span id="a25ab8300c651c52c9dc4f495db258be6"></span>

## <span class="permalink">[◆ ](#a25ab8300c651c52c9dc4f495db258be6)</span>initialsFromString()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| QString NameUtils::initialsFromString | ( | const QString & | <span class="paramname">*name*</span> | ) |  |

</div>

<div class="memdoc">

\qmlmethod string NameUtils::initialsFromString(string name)

Extract suitable initials from a name, for instance the first letter of
the name plus the first letter of the surname

Definition at line
<a href="nameutils_8cpp_source.html#l00024" class="el">24</a> of file
<a href="nameutils_8cpp_source.html" class="el">nameutils.cpp</a>.

</div>

</div>

<span id="abe70c1c0d4e910909e7336bb6a11a776"></span>

## <span class="permalink">[◆ ](#abe70c1c0d4e910909e7336bb6a11a776)</span>isStringUnsuitableForInitials()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| auto NameUtils::isStringUnsuitableForInitials | ( | const QString & | <span class="paramname">*name*</span> | ) |  |

</div>

<div class="memdoc">

\qmlmethod bool NameUtils::isStringUnsuitableForInitials(string name)

Returns true if the string is not suitablefor initials, such as if is in
parts of Unicode this class doesn't understand

Definition at line
<a href="nameutils_8cpp_source.html#l00114" class="el">114</a> of file
<a href="nameutils_8cpp_source.html" class="el">nameutils.cpp</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="nameutils_8h_source.html" class="el">nameutils.h</a>
- <a href="nameutils_8cpp_source.html" class="el">nameutils.cpp</a>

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
