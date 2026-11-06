<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# AboutItem

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=AboutItem)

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

AboutItem Class Reference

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
<tr id="r_a2e455ffb7b5719a890afb4ae0e71977f"
class="memitem:a2e455ffb7b5719a890afb4ae0e71977f">
<td class="memItemLeft">var </td>
<td class="memItemRight"><a href="#a2e455ffb7b5719a890afb4ae0e71977f"
class="el">aboutData</a></td>
</tr>
<tr id="r_a260d2005ec82792b2af06da5a3317e9e"
class="memitem:a260d2005ec82792b2af06da5a3317e9e">
<td class="memItemLeft">url </td>
<td class="memItemRight"><a href="#a260d2005ec82792b2af06da5a3317e9e"
class="el">donateUrl</a></td>
</tr>
<tr id="r_a4c39ab79073b11bfe33abc78a8bfae8f"
class="memitem:a4c39ab79073b11bfe33abc78a8bfae8f">
<td class="memItemLeft">url </td>
<td class="memItemRight"><a href="#a4c39ab79073b11bfe33abc78a8bfae8f"
class="el">getInvolvedUrl</a></td>
</tr>
<tr id="r_a5bc2cec7850879eb7114b11692c01b46"
class="memitem:a5bc2cec7850879eb7114b11692c01b46">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a5bc2cec7850879eb7114b11692c01b46"
class="el">loadAvatars</a></td>
</tr>
<tr id="r_a1a8201609fe4650d1262082bce7c70fa"
class="memitem:a1a8201609fe4650d1262082bce7c70fa">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a1a8201609fe4650d1262082bce7c70fa"
class="el">showLibraries</a></td>
</tr>
<tr id="r_ac459e06d4272dc81c1d56f6e364c6fd1"
class="memitem:ac459e06d4272dc81c1d56f6e364c6fd1">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#ac459e06d4272dc81c1d56f6e364c6fd1"
class="el">wideMode</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

An about item that displays the about data.

\qmltype <a href="classAboutItem.html" class="el"
title="An about item that displays the about data.">AboutItem</a>
\inqmlmodule org.kde.kirigami

Allows to show the copyright notice of the application together with the
contributors and some information of which platform it's running on.

Since  
5.87

Definition at line
<a href="AboutItem_8qml_source.html#l00027" class="el">27</a> of file
<a href="AboutItem_8qml_source.html" class="el">AboutItem.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a2e455ffb7b5719a890afb4ae0e71977f"></span>

## <span class="permalink">[◆ ](#a2e455ffb7b5719a890afb4ae0e71977f)</span>aboutData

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
<td class="memname">var AboutItem::aboutData</td>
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

This property holds an object with the same shape as KAboutData.

Example usage: \badcode aboutData: { "displayName" : "KirigamiApp",
"productName" : "kirigami/app", "componentName" : "kirigamiapp",
"shortDescription" : "A Kirigami example", "homepage" : "", "bugAddress"
: "submit@bugs.kde.org", "version" : "5.14.80", "otherText" : "",
"authors" : \[ { "name" : "...", "task" : "", "emailAddress" :
"somebody@kde.org", "webAddress" : "", "ocsUsername" : "" } \],
"credits" : \[\], "translators" : \[\], "licenses" : \[ { "name" : "GPL
v2", "text" : "long, boring, license text", "spdx" : "GPL-2.0" } \],
"copyrightStatement" : "© 2010-2018 Plasma Development Team",
"desktopFileName" : "org.kde.kirigamiapp" }

See also  
KAboutData

Definition at line
<a href="AboutItem_8qml_source.html#l00068" class="el">68</a> of file
<a href="AboutItem_8qml_source.html" class="el">AboutItem.qml</a>.

</div>

</div>

<span id="a260d2005ec82792b2af06da5a3317e9e"></span>

## <span class="permalink">[◆ ](#a260d2005ec82792b2af06da5a3317e9e)</span>donateUrl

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
<td class="memname">url AboutItem::donateUrl</td>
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

This property holds a link to a "Donate" page.

default: "https://kde.org/community/donations" when application id
starts with "org.kde.", otherwise it is empty.

Definition at line
<a href="AboutItem_8qml_source.html#l00080" class="el">80</a> of file
<a href="AboutItem_8qml_source.html" class="el">AboutItem.qml</a>.

</div>

</div>

<span id="a4c39ab79073b11bfe33abc78a8bfae8f"></span>

## <span class="permalink">[◆ ](#a4c39ab79073b11bfe33abc78a8bfae8f)</span>getInvolvedUrl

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
<td class="memname">url AboutItem::getInvolvedUrl</td>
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

This property holds a link to a "Get Involved" page.

default: "https://community.kde.org/Get_Involved" when application id
starts with "org.kde.", otherwise it is empty.

Definition at line
<a href="AboutItem_8qml_source.html#l00074" class="el">74</a> of file
<a href="AboutItem_8qml_source.html" class="el">AboutItem.qml</a>.

</div>

</div>

<span id="a5bc2cec7850879eb7114b11692c01b46"></span>

## <span class="permalink">[◆ ](#a5bc2cec7850879eb7114b11692c01b46)</span>loadAvatars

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
<td class="memname">bool AboutItem::loadAvatars</td>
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

This property controls whether to load avatars by URL.

If set to false, a fallback "user" icon will be displayed.

default: false

Definition at line
<a href="AboutItem_8qml_source.html#l00103" class="el">103</a> of file
<a href="AboutItem_8qml_source.html" class="el">AboutItem.qml</a>.

</div>

</div>

<span id="a1a8201609fe4650d1262082bce7c70fa"></span>

## <span class="permalink">[◆ ](#a1a8201609fe4650d1262082bce7c70fa)</span>showLibraries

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
<td class="memname">bool AboutItem::showLibraries</td>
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

This property defines whether to show "Libraries in use".

Set it to false when the about data describes a plugin rather than the
application itself.

default: `true`

Since  
6.32

Definition at line
<a href="AboutItem_8qml_source.html#l00090" class="el">90</a> of file
<a href="AboutItem_8qml_source.html" class="el">AboutItem.qml</a>.

</div>

</div>

<span id="ac459e06d4272dc81c1d56f6e364c6fd1"></span>

## <span class="permalink">[◆ ](#ac459e06d4272dc81c1d56f6e364c6fd1)</span>wideMode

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
<td class="memname">bool AboutItem::wideMode</td>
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

\qmlproperty bool wideMode Deprecated: this property has no effect

Definition at line
<a href="AboutItem_8qml_source.html#l00095" class="el">95</a> of file
<a href="AboutItem_8qml_source.html" class="el">AboutItem.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="AboutItem_8qml_source.html" class="el">AboutItem.qml</a>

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
