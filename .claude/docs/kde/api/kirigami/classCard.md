<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# Card

[Search for usage in LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=Card)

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

Card Class Reference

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
<tr id="r_ac27eb4465273df5ecd0a739cbbdf3163"
class="memitem:ac27eb4465273df5ecd0a739cbbdf3163">
<td class="memItemLeft">listTAction </td>
<td class="memItemRight"><a href="#ac27eb4465273df5ecd0a739cbbdf3163"
class="el">actions</a></td>
</tr>
<tr id="r_a31683569f18e8b43de48b61d28a91847"
class="memitem:a31683569f18e8b43de48b61d28a91847">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a31683569f18e8b43de48b61d28a91847"
class="el">banner</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

<a href="classCard.html" class="el"
title="Card with a standard layout.">Card</a> with a standard layout.

\qmltype <a href="classCard.html" class="el"
title="Card with a standard layout.">Card</a> \inqmlmodule
org.kde.kirigami \inherits <a href="classAbstractCard.html" class="el"
title="The base item for all kinds of cards.">AbstractCard</a>

<a href="classCard.html" class="el"
title="Card with a standard layout.">Card</a> implements a particular
standardized layout inside an
<a href="classAbstractCard.html" class="el"
title="The base item for all kinds of cards.">AbstractCard</a>, with
pre-defined header and footer items.

The header is an image that can contain an optional title and icon,
accessible via the \l banner grouped property.

The footer will show a series of ToolButtons (and eventually an overflow
menu) representing the `action` property's actions.

Override the `contentItem` with the content you want to be displayed in
the card between the pre-made header and footer.

Overriding the `header` and `footer` properties is discouraged, as this
will result in the `title`, `icon`, and `actions` properties having no
effect.

If you want to make your own completely custom layout, use \l
<a href="classAbstractCard.html" class="el"
title="The base item for all kinds of cards.">AbstractCard</a> instead.

Since  
2.4

Definition at line
<a href="Card_8qml_source.html#l00039" class="el">39</a> of file
<a href="Card_8qml_source.html" class="el">Card.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="ac27eb4465273df5ecd0a739cbbdf3163"></span>

## <span class="permalink">[◆ ](#ac27eb4465273df5ecd0a739cbbdf3163)</span>actions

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
<td class="memname">listTAction Card::actions</td>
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

This property holds the clickable actions that will be available in the
footer.

The actions will be represented by a list of ToolButtons with an
overflow menu when not all of them will fit in the available space.

Definition at line
<a href="Card_8qml_source.html#l00048" class="el">48</a> of file
<a href="Card_8qml_source.html" class="el">Card.qml</a>.

</div>

</div>

<span id="a31683569f18e8b43de48b61d28a91847"></span>

## <span class="permalink">[◆ ](#a31683569f18e8b43de48b61d28a91847)</span>banner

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
<td class="memname">alias Card::banner</td>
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

This grouped property controls the banner image present in the header.

\qmlproperty url Card::banner.source \qmlproperty string
Card::banner.titleIcon \qmlproperty string Card::banner.title
\qmlproperty Qt.Alignment Card::banner.titleAlignment \qmlproperty int
Card::banner.titleLevel \qmlproperty QtQuick.Text.wrapMode
Card::banner.titleWrapMode

It also has the full set of properties that QtQuick.Image has, such as
sourceSize and fillMode.

\list

- source: The source for the image. It understands any URL valid for an
  Image component.
- titleIcon: The optional icon to put in the banner, either a
  freedesktop-compatible icon name (recommended) or any URL supported by
  QtQuick.Image.
- title: The title for the banner, shown as contrasting text over the
  image.
- titleAlignment: The alignment of the title inside the image. Default:
  `{Qt.AlignTop` \| Qt.AlignLeft}.
- titleLevel: The Kirigami.Heading level for the title, ranging from 1
  (big) to 5 (small). Default: `1`.
- titleWrapMode: Whether the header text should be able to wrap.
  Default: `Text.NoWrap`. \endlist
  Remarks  
  This property is read-only

Definition at line
<a href="Card_8qml_source.html#l00073" class="el">73</a> of file
<a href="Card_8qml_source.html" class="el">Card.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="Card_8qml_source.html" class="el">Card.qml</a>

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
