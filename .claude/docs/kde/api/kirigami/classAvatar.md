<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# Avatar

[Search for usage in LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=Avatar)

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

Avatar Class Reference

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
<tr id="r_a0fa177a3fcb161dc04bb1e825cc39cb0"
class="memitem:a0fa177a3fcb161dc04bb1e825cc39cb0">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a0fa177a3fcb161dc04bb1e825cc39cb0"
class="el">asynchronous</a></td>
</tr>
<tr id="r_a760499a9d6e4480b0a05de838f036fd2"
class="memitem:a760499a9d6e4480b0a05de838f036fd2">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a760499a9d6e4480b0a05de838f036fd2"
class="el">cache</a></td>
</tr>
<tr id="r_ad717d844ddfbce8d8893caa3c2a0e4d8"
class="memitem:ad717d844ddfbce8d8893caa3c2a0e4d8">
<td class="memItemLeft">color </td>
<td class="memItemRight"><a href="#ad717d844ddfbce8d8893caa3c2a0e4d8"
class="el">color</a></td>
</tr>
<tr id="r_a3433052e85a7dd2dae1520406b37d2b5"
class="memitem:a3433052e85a7dd2dae1520406b37d2b5">
<td class="memItemLeft">PrimitivesIconPropertiesGroup </td>
<td class="memItemRight"><a href="#a3433052e85a7dd2dae1520406b37d2b5"
class="el">icon</a></td>
</tr>
<tr id="r_a8b66ef7722f29a46abb8de8c988474c2"
class="memitem:a8b66ef7722f29a46abb8de8c988474c2">
<td class="memItemLeft">string </td>
<td class="memItemRight"><a href="#a8b66ef7722f29a46abb8de8c988474c2"
class="el">name</a></td>
</tr>
<tr id="r_a99342b9a28c373892cda1ded2e0b229b"
class="memitem:a99342b9a28c373892cda1ded2e0b229b">
<td class="memItemLeft">string </td>
<td class="memItemRight"><a href="#a99342b9a28c373892cda1ded2e0b229b"
class="el">source</a></td>
</tr>
<tr id="r_a17f985c69b7e0dfc8fef2806b744c268"
class="memitem:a17f985c69b7e0dfc8fef2806b744c268">
<td class="memItemLeft">size </td>
<td class="memItemRight"><a href="#a17f985c69b7e0dfc8fef2806b744c268"
class="el">sourceSize</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

An element that represents a user, either with initials, an icon, or a
profile image.

\qmltype <a href="classAvatar.html" class="el"
title="An element that represents a user, either with initials, an icon, or a profile image.">Avatar</a>
\inqmlmodule org.kde.kirigami

Definition at line
<a href="controls_2Avatar_8qml_source.html#l00011" class="el">11</a> of
file <a href="controls_2Avatar_8qml_source.html"
class="el">controls/Avatar.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a0fa177a3fcb161dc04bb1e825cc39cb0"></span>

## <span class="permalink">[◆ ](#a0fa177a3fcb161dc04bb1e825cc39cb0)</span>asynchronous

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
<td class="memname">bool Avatar::asynchronous</td>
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

Load the image asynchronously.

\qmlproperty bool asynchronous

See also  
{Image::asynchronous} {Image.asynchronous}

<!-- -->

Since  
1.7.0

Definition at line
<a href="templates_2Avatar_8qml_source.html#l00056" class="el">56</a> of
file <a href="templates_2Avatar_8qml_source.html"
class="el">templates/Avatar.qml</a>.

</div>

</div>

<span id="a760499a9d6e4480b0a05de838f036fd2"></span>

## <span class="permalink">[◆ ](#a760499a9d6e4480b0a05de838f036fd2)</span>cache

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
<td class="memname">bool Avatar::cache</td>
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

This property sets whether the provided image should be cached.

\qmlproperty bool cache

See also  
{Image::cache} {Image.cache}

Definition at line
<a href="templates_2Avatar_8qml_source.html#l00049" class="el">49</a> of
file <a href="templates_2Avatar_8qml_source.html"
class="el">templates/Avatar.qml</a>.

</div>

</div>

<span id="ad717d844ddfbce8d8893caa3c2a0e4d8"></span>

## <span class="permalink">[◆ ](#ad717d844ddfbce8d8893caa3c2a0e4d8)</span>color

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
<td class="memname">color Avatar::color</td>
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

This property holds the color to use for this avatar.

If not explicitly set, this defaults to generating a color from the
name.

Definition at line
<a href="templates_2Avatar_8qml_source.html#l00068" class="el">68</a> of
file <a href="templates_2Avatar_8qml_source.html"
class="el">templates/Avatar.qml</a>.

</div>

</div>

<span id="a3433052e85a7dd2dae1520406b37d2b5"></span>

## <span class="permalink">[◆ ](#a3433052e85a7dd2dae1520406b37d2b5)</span>icon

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
<td class="memname">PrimitivesIconPropertiesGroup Avatar::icon</td>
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

This holds the icon that represents this page.

\qmlproperty string Page::icon.name \qmlproperty string
Page::icon.source \qmlproperty int Page::icon.width \qmlproperty int
Page::icon.height \qmlproperty color Page::icon.color

Definition at line
<a href="templates_2Avatar_8qml_source.html#l00043" class="el">43</a> of
file <a href="templates_2Avatar_8qml_source.html"
class="el">templates/Avatar.qml</a>.

</div>

</div>

<span id="a8b66ef7722f29a46abb8de8c988474c2"></span>

## <span class="permalink">[◆ ](#a8b66ef7722f29a46abb8de8c988474c2)</span>name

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
<td class="memname">string Avatar::name</td>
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

This property holds the given name of a user.

The user's name will be used for generating initials and to provide the
accessible name for assistive technology.

Definition at line
<a href="templates_2Avatar_8qml_source.html#l00027" class="el">27</a> of
file <a href="templates_2Avatar_8qml_source.html"
class="el">templates/Avatar.qml</a>.

</div>

</div>

<span id="a99342b9a28c373892cda1ded2e0b229b"></span>

## <span class="permalink">[◆ ](#a99342b9a28c373892cda1ded2e0b229b)</span>source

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
<td class="memname">string Avatar::source</td>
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

This property holds the source of the user's profile picture; an image.

\qmlproperty url source

See also  
{Image::source} {Image.source}

Definition at line
<a href="templates_2Avatar_8qml_source.html#l00033" class="el">33</a> of
file <a href="templates_2Avatar_8qml_source.html"
class="el">templates/Avatar.qml</a>.

</div>

</div>

<span id="a17f985c69b7e0dfc8fef2806b744c268"></span>

## <span class="permalink">[◆ ](#a17f985c69b7e0dfc8fef2806b744c268)</span>sourceSize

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
<td class="memname">size Avatar::sourceSize</td>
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

This property holds the source size of the user's profile picture.

\qmlproperty int sourceSize

See also  
{Image::sourceSize} {Image.sourceSize}

Definition at line
<a href="templates_2Avatar_8qml_source.html#l00062" class="el">62</a> of
file <a href="templates_2Avatar_8qml_source.html"
class="el">templates/Avatar.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="controls_2Avatar_8qml_source.html"
  class="el">controls/Avatar.qml</a>
- <a href="templates_2Avatar_8qml_source.html"
  class="el">templates/Avatar.qml</a>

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
