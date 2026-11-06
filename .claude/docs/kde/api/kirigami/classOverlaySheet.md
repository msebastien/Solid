<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# OverlaySheet

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=OverlaySheet)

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

OverlaySheet Class Reference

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
<tr id="r_abc94f80bc5573522771c5553c812d983"
class="memitem:abc94f80bc5573522771c5553c812d983">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#abc94f80bc5573522771c5553c812d983"
class="el">flickableContentData</a></td>
</tr>
<tr id="r_abaef038123236c2b8e981a24a263f7e0"
class="memitem:abaef038123236c2b8e981a24a263f7e0">
<td class="memItemLeft">Item </td>
<td class="memItemRight"><a href="#abaef038123236c2b8e981a24a263f7e0"
class="el">footer</a></td>
</tr>
<tr id="r_aaa6f752fbfbfbfe568cafa82b6dd97ad"
class="memitem:aaa6f752fbfbfbfe568cafa82b6dd97ad">
<td class="memItemLeft">Item </td>
<td class="memItemRight"><a href="#aaa6f752fbfbfbfe568cafa82b6dd97ad"
class="el">header</a></td>
</tr>
<tr id="r_a63e530da5554036e0ea05b74bdce0771"
class="memitem:a63e530da5554036e0ea05b74bdce0771">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a63e530da5554036e0ea05b74bdce0771"
class="el">showCloseButton</a></td>
</tr>
<tr id="r_a0a7e636207282d4992a448b94e3da619"
class="memitem:a0a7e636207282d4992a448b94e3da619">
<td class="memItemLeft">string </td>
<td class="memItemRight"><a href="#a0a7e636207282d4992a448b94e3da619"
class="el">title</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

An overlay sheet that covers the current
<a href="classPage.html" class="el"
title="A container for all the app pages.">Page</a> content.

\qmltype Overlay \inqmlmodule org.kde.kirigami \inherits Popup

<a href="classOverlaySheet.html" class="el"
title="An overlay sheet that covers the current Page content.">OverlaySheet</a>
is used for auxiliary display of narrow, read-only, scrollable content.
For more details, see \l {
<https://develop.kde.org/hig/displaying_content/#page-vs-dialog-vs-overlaysheet>
} {
<https://develop.kde.org/hig/displaying_content/#page-vs-dialog-vs-overlaysheet>
}.

Can be dismissed with a touch swipe when scrolled to the top or bottom.

Note  
<a href="classOverlaySheet.html" class="el"
title="An overlay sheet that covers the current Page content.">OverlaySheet</a>
needs a single child item defined. Do not override its `contentItem`.

Example usage: \qml Kirigami.OverlaySheet { ColumnLayout { ... } }
Kirigami.OverlaySheet { ListView { ... } } \endqml

Definition at line
<a href="controls_2OverlaySheet_8qml_source.html#l00008"
class="el">8</a> of file
<a href="controls_2OverlaySheet_8qml_source.html"
class="el">controls/OverlaySheet.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="abc94f80bc5573522771c5553c812d983"></span>

## <span class="permalink">[◆ ](#abc94f80bc5573522771c5553c812d983)</span>flickableContentData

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
<td class="memname">alias OverlaySheet::flickableContentData</td>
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

Remarks  
This is the default property

Definition at line
<a href="templates_2OverlaySheet_8qml_source.html#l00076"
class="el">76</a> of file
<a href="templates_2OverlaySheet_8qml_source.html"
class="el">templates/OverlaySheet.qml</a>.

</div>

</div>

<span id="abaef038123236c2b8e981a24a263f7e0"></span>

## <span class="permalink">[◆ ](#abaef038123236c2b8e981a24a263f7e0)</span>footer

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
<td class="memname">Item OverlaySheet::footer</td>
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

An optional item which will be used as the sheet's footer, and always
kept on screen.

default: `null`

Definition at line
<a href="templates_2OverlaySheet_8qml_source.html#l00073"
class="el">73</a> of file
<a href="templates_2OverlaySheet_8qml_source.html"
class="el">templates/OverlaySheet.qml</a>.

</div>

</div>

<span id="aaa6f752fbfbfbfe568cafa82b6dd97ad"></span>

## <span class="permalink">[◆ ](#aaa6f752fbfbfbfe568cafa82b6dd97ad)</span>header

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
<td class="memname">Item OverlaySheet::header</td>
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

This property holds an optional item which will be used as the sheet's
header, and will always be displayed.

default: `null`

Definition at line
<a href="templates_2OverlaySheet_8qml_source.html#l00066"
class="el">66</a> of file
<a href="templates_2OverlaySheet_8qml_source.html"
class="el">templates/OverlaySheet.qml</a>.

</div>

</div>

<span id="a63e530da5554036e0ea05b74bdce0771"></span>

## <span class="permalink">[◆ ](#a63e530da5554036e0ea05b74bdce0771)</span>showCloseButton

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
<td class="memname">bool OverlaySheet::showCloseButton</td>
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

This property sets the visibility of the close button in the top-right
corner.

default: Only shown in desktop mode

Definition at line
<a href="templates_2OverlaySheet_8qml_source.html#l00059"
class="el">59</a> of file
<a href="templates_2OverlaySheet_8qml_source.html"
class="el">templates/OverlaySheet.qml</a>.

</div>

</div>

<span id="a0a7e636207282d4992a448b94e3da619"></span>

## <span class="permalink">[◆ ](#a0a7e636207282d4992a448b94e3da619)</span>title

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
<td class="memname">string OverlaySheet::title</td>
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

A title to be displayed in the header of this Sheet.

default: empty string, and no header text will be displayed

Definition at line
<a href="templates_2OverlaySheet_8qml_source.html#l00053"
class="el">53</a> of file
<a href="templates_2OverlaySheet_8qml_source.html"
class="el">templates/OverlaySheet.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="controls_2OverlaySheet_8qml_source.html"
  class="el">controls/OverlaySheet.qml</a>
- <a href="templates_2OverlaySheet_8qml_source.html"
  class="el">templates/OverlaySheet.qml</a>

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
