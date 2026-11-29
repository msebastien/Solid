<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# Kirigami::Platform::PlatformThemeChangeTracker

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=PlatformThemeChangeTracker)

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

Kirigami::Platform::PlatformThemeChangeTracker Class Reference

</div>

</div>

</div>

<div class="contents">

`#include <`<a href="platformtheme_8h_source.html"
class="el"><code>platformtheme.h</code></a>`>`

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
<tr id="r_a888737f94612094367e693f3836aa2ab"
class="memitem:a888737f94612094367e693f3836aa2ab">
<td class="memItemLeft">enum class  </td>
<td class="memItemRight"><strong>PropertyChange</strong> : uint8_t
{<br />
  <strong>None</strong> = 0 , <strong>ColorSet</strong> = 1 &lt;&lt; 0 ,
<strong>ColorGroup</strong> = 1 &lt;&lt; 1 , <strong>Color</strong> = 1
&lt;&lt; 2 ,<br />
  <strong>Palette</strong> = 1 &lt;&lt; 3 , <strong>Font</strong> = 1
&lt;&lt; 4 , <strong>Data</strong> = 1 &lt;&lt; 5 ,
<strong>FrameContrast</strong> = 1 &lt;&lt; 6 ,<br />
  <strong>All</strong> = ColorSet | ColorGroup | Color | Palette | Font
| Data | FrameContrast<br />
}</td>
</tr>
<tr id="r_a17ca835133f818f0ed1d515f4ce050cc"
class="memitem:a17ca835133f818f0ed1d515f4ce050cc">
<td class="memItemLeft">typedef QFlags&lt; PropertyChange &gt; </td>
<td class="memItemRight"><a href="#a17ca835133f818f0ed1d515f4ce050cc"
class="el">PropertyChanges</a></td>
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
<tr id="r_af2bb610848f0d5678487ab74e4f5c954"
class="memitem:af2bb610848f0d5678487ab74e4f5c954">
<td class="memItemLeft"> </td>
<td class="memItemRight"><a href="#af2bb610848f0d5678487ab74e4f5c954"
class="el">PlatformThemeChangeTracker</a> (<a
href="classKirigami_1_1Platform_1_1PlatformTheme.html"
class="el">PlatformTheme</a> *theme, PropertyChanges
changes=PropertyChange::None)</td>
</tr>
<tr id="r_a52687ebc957c3235351e82af4eae2c46"
class="memitem:a52687ebc957c3235351e82af4eae2c46">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a52687ebc957c3235351e82af4eae2c46"
class="el">markDirty</a> (PropertyChanges changes)</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

A class that tracks changes to
<a href="classKirigami_1_1Platform_1_1PlatformTheme.html" class="el"
title="This class is the base for color management in Kirigami, different platforms can reimplement this cla...">PlatformTheme</a>
properties and emits signals at the right moment. \inheaderfile
Kirigami/Platform/PlatformTheme \inmodule KirigamiPlatform.

This should be used by
<a href="classKirigami_1_1Platform_1_1PlatformTheme.html" class="el"
title="This class is the base for color management in Kirigami, different platforms can reimplement this cla...">PlatformTheme</a>
implementations to ensure that multiple changes to a
<a href="classKirigami_1_1Platform_1_1PlatformTheme.html" class="el"
title="This class is the base for color management in Kirigami, different platforms can reimplement this cla...">PlatformTheme</a>'s
properties do not emit multiple change signals, instead batching all of
them into a single signal emission. This then ensures things making use
of <a href="classKirigami_1_1Platform_1_1PlatformTheme.html" class="el"
title="This class is the base for color management in Kirigami, different platforms can reimplement this cla...">PlatformTheme</a>
aren't needlessly redrawn or redrawn in a partially changed state.

Since  
6.7

Definition at line
<a href="platformtheme_8h_source.html#l00670" class="el">670</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

<span id="doc-typedef-members"></span>

## Member Typedef Documentation

<span id="a17ca835133f818f0ed1d515f4ce050cc"></span>

## <span class="permalink">[◆ ](#a17ca835133f818f0ed1d515f4ce050cc)</span>PropertyChanges

<div class="memitem">

<div class="memproto">

|  |
|----|
| typedef QFlags\< PropertyChange \> Kirigami::Platform::PlatformThemeChangeTracker::PropertyChanges |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8h_source.html#l00698" class="el">698</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="doc-enum-members"></span>

## Member Enumeration Documentation

<span id="a888737f94612094367e693f3836aa2ab"></span>

## <span class="permalink">[◆ ](#a888737f94612094367e693f3836aa2ab)</span>PropertyChange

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
<td class="memname">enum class
Kirigami::Platform::PlatformThemeChangeTracker::PropertyChange :
uint8_t</td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel strong">strong</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8h_source.html#l00687" class="el">687</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="doc-constructors"></span>

## Constructor & Destructor Documentation

<span id="af2bb610848f0d5678487ab74e4f5c954"></span>

## <span class="permalink">[◆ ](#af2bb610848f0d5678487ab74e4f5c954)</span>PlatformThemeChangeTracker()

<div class="memitem">

<div class="memproto">

|  |  |  |  |
|----|----|----|----|
| Kirigami::Platform::PlatformThemeChangeTracker::PlatformThemeChangeTracker | ( | <a href="classKirigami_1_1Platform_1_1PlatformTheme.html"
class="el">PlatformTheme</a> \* | <span class="paramname">*theme*</span>, |
|  |  | PropertyChanges | <span class="paramname">*changes*</span><span class="paramdefsep"> = </span><span class="paramdefval">PropertyChange::None</span> ) |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l01175" class="el">1175</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="acaac22e5328fe9e30fdaf45b3371bae4"></span>

## <span class="permalink">[◆ ](#acaac22e5328fe9e30fdaf45b3371bae4)</span>~PlatformThemeChangeTracker()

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
class="memname">Kirigami::Platform::PlatformThemeChangeTracker::~PlatformThemeChangeTracker</td>
<td>(</td>
<td class="paramname"><span class="paramname"><em></em></span></td>
<td>)</td>
<td></td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel noexcept">noexcept</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l01189" class="el">1189</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a52687ebc957c3235351e82af4eae2c46"></span>

## <span class="permalink">[◆ ](#a52687ebc957c3235351e82af4eae2c46)</span>markDirty()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::PlatformThemeChangeTracker::markDirty | ( | PropertyChanges | <span class="paramname">*changes*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l01204" class="el">1204</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>
- <a href="platformtheme_8cpp_source.html"
  class="el">platformtheme.cpp</a>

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
