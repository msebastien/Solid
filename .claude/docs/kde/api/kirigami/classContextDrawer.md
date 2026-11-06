<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# ContextDrawer

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=ContextDrawer)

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

ContextDrawer Class Reference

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
<tr id="r_ae6396c493c1ab9c9b094adee9d09563a"
class="memitem:ae6396c493c1ab9c9b094adee9d09563a">
<td class="memItemLeft">listTAction </td>
<td class="memItemRight"><a href="#ae6396c493c1ab9c9b094adee9d09563a"
class="el">actions</a></td>
</tr>
<tr id="r_a25e603c49e5da094320f522938a14904"
class="memitem:a25e603c49e5da094320f522938a14904">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a25e603c49e5da094320f522938a14904"
class="el">footer</a></td>
</tr>
<tr id="r_a787431865e31e2e3412975f67ef8bce7"
class="memitem:a787431865e31e2e3412975f67ef8bce7">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a787431865e31e2e3412975f67ef8bce7"
class="el">header</a></td>
</tr>
<tr id="r_a3216420ed8f9696ae741539edf2d7d6f"
class="memitem:a3216420ed8f9696ae741539edf2d7d6f">
<td class="memItemLeft">string </td>
<td class="memItemRight"><a href="#a3216420ed8f9696ae741539edf2d7d6f"
class="el">title</a></td>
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
<tr id="r_a797a22172abef0497e23f269ceca7bb6"
class="memitem:a797a22172abef0497e23f269ceca7bb6">
<td class="memItemLeft"><span
id="a797a22172abef0497e23f269ceca7bb6"></span> void </td>
<td class="memItemRight"><strong>visibleActions</strong> ()</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

A specialized type of drawer that will show a list of actions relevant
to the application's current page.

\qmltype <a href="classContextDrawer.html" class="el"
title="A specialized type of drawer that will show a list of actions relevant to the application&#39;s current p...">ContextDrawer</a>
\inqmlmodule org.kde.kirigami \inherits
<a href="classOverlayDrawer.html" class="el"
title="A Drawer used to expose additional UI elements needed for small secondary tasks for which the main UI...">OverlayDrawer</a>

Example usage:

<div class="fragment">

<div class="line">

<span class="keyword">import</span> org.kde.kirigami as Kirigami

</div>

<div class="line">

</div>

<div class="line">

Kirigami.ApplicationWindow {

</div>

<div class="line">

contextDrawer: Kirigami.ContextDrawer {

</div>

<div class="line">

enabled: true

</div>

<div class="line">

actions: \[

</div>

<div class="line">

Kirigami.Action {

</div>

<div class="line">

icon.name: "edit"

</div>

<div class="line">

text: <span class="stringliteral">"Action text"</span>

</div>

<div class="line">

onTriggered: {

</div>

<div class="line">

<span class="comment">// do stuff</span>

</div>

<div class="line">

}

</div>

<div class="line">

},

</div>

<div class="line">

Kirigami.Action {

</div>

<div class="line">

icon.name: <span class="stringliteral">"edit"</span>

</div>

<div class="line">

text: <span class="stringliteral">"Action text"</span>

</div>

<div class="line">

onTriggered: {

</div>

<div class="line">

<span class="comment">// do stuff</span>

</div>

<div class="line">

}

</div>

<div class="line">

}

</div>

<div class="line">

\]

</div>

<div class="line">

}

</div>

<div class="line">

}

</div>

</div>

Definition at line
<a href="ContextDrawer_8qml_source.html#l00050" class="el">50</a> of
file <a href="ContextDrawer_8qml_source.html"
class="el">ContextDrawer.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="ae6396c493c1ab9c9b094adee9d09563a"></span>

## <span class="permalink">[◆ ](#ae6396c493c1ab9c9b094adee9d09563a)</span>actions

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
<td class="memname">listTAction ContextDrawer::actions</td>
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

\qmlproperty list\<Action\> actions List of contextual actions to be
displayed in a ListView.

Definition at line
<a href="ContextDrawer_8qml_source.html#l00064" class="el">64</a> of
file <a href="ContextDrawer_8qml_source.html"
class="el">ContextDrawer.qml</a>.

</div>

</div>

<span id="a25e603c49e5da094320f522938a14904"></span>

## <span class="permalink">[◆ ](#a25e603c49e5da094320f522938a14904)</span>footer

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
<td class="memname">alias ContextDrawer::footer</td>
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

Arbitrary content to show below the list view.

\qmlproperty Component
<a href="#a25e603c49e5da094320f522938a14904" class="el"
title="Arbitrary content to show below the list view.">ContextDrawer::footer</a>

Since  
2.7

Definition at line
<a href="ContextDrawer_8qml_source.html#l00081" class="el">81</a> of
file <a href="ContextDrawer_8qml_source.html"
class="el">ContextDrawer.qml</a>.

</div>

</div>

<span id="a787431865e31e2e3412975f67ef8bce7"></span>

## <span class="permalink">[◆ ](#a787431865e31e2e3412975f67ef8bce7)</span>header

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
<td class="memname">alias ContextDrawer::header</td>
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

Arbitrary content to show above the list view.

\qmlproperty Component
<a href="#a787431865e31e2e3412975f67ef8bce7" class="el"
title="Arbitrary content to show above the list view.">ContextDrawer::header</a>

default: an Item containing a Kirigami.Heading that displays a title
whose text is controlled by the title property.

Since  
2.7

Definition at line
<a href="ContextDrawer_8qml_source.html#l00075" class="el">75</a> of
file <a href="ContextDrawer_8qml_source.html"
class="el">ContextDrawer.qml</a>.

</div>

</div>

<span id="a3216420ed8f9696ae741539edf2d7d6f"></span>

## <span class="permalink">[◆ ](#a3216420ed8f9696ae741539edf2d7d6f)</span>title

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
<td class="memname">string ContextDrawer::title</td>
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

A title for the action list that will be shown to the user when opens
the drawer.

default: qsTr("Actions")

Definition at line
<a href="ContextDrawer_8qml_source.html#l00059" class="el">59</a> of
file <a href="ContextDrawer_8qml_source.html"
class="el">ContextDrawer.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="ContextDrawer_8qml_source.html"
  class="el">ContextDrawer.qml</a>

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
