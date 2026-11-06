<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# Kirigami::Platform::PlatformPluginFactory

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=PlatformPluginFactory)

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

Kirigami::Platform::PlatformPluginFactory Class
Reference<span class="mlabels"><span class="mlabel abstract">abstract</span></span>

</div>

</div>

</div>

<div class="contents">

`#include <`<a href="platformpluginfactory_8h_source.html"
class="el"><code>platformpluginfactory.h</code></a>`>`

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
<tr id="r_a47dcd4fecde476973dacd0629ac9b40f"
class="memitem:a47dcd4fecde476973dacd0629ac9b40f">
<td class="memItemLeft"> </td>
<td class="memItemRight"><a href="#a47dcd4fecde476973dacd0629ac9b40f"
class="el">PlatformPluginFactory</a> (QObject *parent=nullptr)</td>
</tr>
<tr id="r_a8192766ec40087070bbd7cc980ae406f"
class="memitem:a8192766ec40087070bbd7cc980ae406f">
<td class="memItemLeft">virtual <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html"
class="el">PlatformTheme</a> * </td>
<td class="memItemRight"><a href="#a8192766ec40087070bbd7cc980ae406f"
class="el">createPlatformTheme</a> (QObject *parent)=0</td>
</tr>
<tr id="r_a50a7a6f86e4b0cd9bfc118c1be9863c7"
class="memitem:a50a7a6f86e4b0cd9bfc118c1be9863c7">
<td class="memItemLeft">virtual <a
href="classKirigami_1_1Platform_1_1Units.html" class="el">Units</a>
* </td>
<td class="memItemRight"><a href="#a50a7a6f86e4b0cd9bfc118c1be9863c7"
class="el">createUnits</a> (QObject *parent)=0</td>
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
<tr id="r_aea9297a6f655f9bef1daffbe874dd8b9"
class="memitem:aea9297a6f655f9bef1daffbe874dd8b9">
<td class="memItemLeft">static PlatformPluginFactory * </td>
<td class="memItemRight"><a href="#aea9297a6f655f9bef1daffbe874dd8b9"
class="el">findPlugin</a> (const QString &amp;pluginName={})</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

This class is reimplemented by plugins to provide different
implementations of
<a href="classKirigami_1_1Platform_1_1PlatformTheme.html" class="el"
title="This class is the base for color management in Kirigami, different platforms can reimplement this cla...">PlatformTheme</a>.

\inheaderfile Kirigami/Platform/PlatformPluginFactory \inmodule
KirigamiPlatform

Definition at line
<a href="platformpluginfactory_8h_source.html#l00031" class="el">31</a>
of file <a href="platformpluginfactory_8h_source.html"
class="el">platformpluginfactory.h</a>.

</div>

<span id="doc-constructors"></span>

## Constructor & Destructor Documentation

<span id="a47dcd4fecde476973dacd0629ac9b40f"></span>

## <span class="permalink">[◆ ](#a47dcd4fecde476973dacd0629ac9b40f)</span>PlatformPluginFactory()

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
class="memname">Kirigami::Platform::PlatformPluginFactory::PlatformPluginFactory</td>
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
<a href="platformpluginfactory_8cpp_source.html#l00022"
class="el">22</a> of file
<a href="platformpluginfactory_8cpp_source.html"
class="el">platformpluginfactory.cpp</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a8192766ec40087070bbd7cc980ae406f"></span>

## <span class="permalink">[◆ ](#a8192766ec40087070bbd7cc980ae406f)</span>createPlatformTheme()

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
<td class="memname">virtual <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html"
class="el">PlatformTheme</a> *
Kirigami::Platform::PlatformPluginFactory::createPlatformTheme</td>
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
class="mlabel pure-virtual">pure virtual</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Creates an instance of
<a href="classKirigami_1_1Platform_1_1PlatformTheme.html" class="el"
title="This class is the base for color management in Kirigami, different platforms can reimplement this cla...">PlatformTheme</a>
which can come out from an implementation provided by a plugin.

If this returns nullptr the
<a href="classKirigami_1_1Platform_1_1PlatformTheme.html" class="el"
title="This class is the base for color management in Kirigami, different platforms can reimplement this cla...">PlatformTheme</a>
will use a fallback implementation that loads a theme definition from a
QML file.

*parent* The parent object of the created
<a href="classKirigami_1_1Platform_1_1PlatformTheme.html" class="el"
title="This class is the base for color management in Kirigami, different platforms can reimplement this cla...">PlatformTheme</a>

</div>

</div>

<span id="a50a7a6f86e4b0cd9bfc118c1be9863c7"></span>

## <span class="permalink">[◆ ](#a50a7a6f86e4b0cd9bfc118c1be9863c7)</span>createUnits()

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
<td class="memname">virtual <a
href="classKirigami_1_1Platform_1_1Units.html" class="el">Units</a> *
Kirigami::Platform::PlatformPluginFactory::createUnits</td>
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
class="mlabel pure-virtual">pure virtual</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Creates an instance of
<a href="classKirigami_1_1Platform_1_1Units.html" class="el"
title="A set of values to define semantically sizes and durations.">Units</a>
which can come from an implementation provided by a plugin

*parent* The parent of the units object

</div>

</div>

<span id="aea9297a6f655f9bef1daffbe874dd8b9"></span>

## <span class="permalink">[◆ ](#aea9297a6f655f9bef1daffbe874dd8b9)</span>findPlugin()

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
<td class="memname">PlatformPluginFactory *
Kirigami::Platform::PlatformPluginFactory::findPlugin</td>
<td>(</td>
<td class="paramtype">const QString &amp;</td>
<td class="paramname"><span
class="paramname"><em>pluginName</em></span><span class="paramdefsep"> =
</span><span class="paramdefval">{}</span></td>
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

Finds the plugin providing units and platformtheme for the current style
The plugin pointer is cached, so only the first call is a potentially
heavy operation

*pluginName* The name we want to search for, if empty the name of the
current QtQuickControls style will be searched.

Returns a pointer to the
<a href="classKirigami_1_1Platform_1_1PlatformPluginFactory.html"
class="el"
title="This class is reimplemented by plugins to provide different implementations of PlatformTheme.">PlatformPluginFactory</a>
of the current style.

Definition at line
<a href="platformpluginfactory_8cpp_source.html#l00029"
class="el">29</a> of file
<a href="platformpluginfactory_8cpp_source.html"
class="el">platformpluginfactory.cpp</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="platformpluginfactory_8h_source.html"
  class="el">platformpluginfactory.h</a>
- <a href="platformpluginfactory_8cpp_source.html"
  class="el">platformpluginfactory.cpp</a>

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
