<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# AbstractApplicationWindow

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=AbstractApplicationWindow)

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

AbstractApplicationWindow Class Reference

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
<tr id="r_a720a272bf30b30aa64e8cf771b5a1807"
class="memitem:a720a272bf30b30aa64e8cf771b5a1807">
<td class="memItemLeft"><a href="classOverlayDrawer.html"
class="el">OverlayDrawer</a> </td>
<td class="memItemRight"><a href="#a720a272bf30b30aa64e8cf771b5a1807"
class="el">contextDrawer</a></td>
</tr>
<tr id="r_a261e7be59c90ff212d59841d68548f80"
class="memitem:a261e7be59c90ff212d59841d68548f80">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a261e7be59c90ff212d59841d68548f80"
class="el">controlsVisible</a></td>
</tr>
<tr id="r_ab21581689214968c3e789583a88d0fb4"
class="memitem:ab21581689214968c3e789583a88d0fb4">
<td class="memItemLeft"><a href="classOverlayDrawer.html"
class="el">OverlayDrawer</a> </td>
<td class="memItemRight"><a href="#ab21581689214968c3e789583a88d0fb4"
class="el">globalDrawer</a></td>
</tr>
<tr id="r_a2c9f2384e4664aea685d9a7af27da764"
class="memitem:a2c9f2384e4664aea685d9a7af27da764">
<td class="memItemLeft">Item </td>
<td class="memItemRight"><a href="#a2c9f2384e4664aea685d9a7af27da764"
class="el">overlay</a></td>
</tr>
<tr id="r_aec3c00b64e8ce80f994af432fe1cbe1c"
class="memitem:aec3c00b64e8ce80f994af432fe1cbe1c">
<td class="memItemLeft">Item </td>
<td class="memItemRight"><a href="#aec3c00b64e8ce80f994af432fe1cbe1c"
class="el">pageStack</a></td>
</tr>
<tr id="r_a907f6b0264576c24fadced3d220faf37"
class="memitem:a907f6b0264576c24fadced3d220faf37">
<td class="memItemLeft">ControlsAction </td>
<td class="memItemRight"><a href="#a907f6b0264576c24fadced3d220faf37"
class="el">quitAction</a></td>
</tr>
<tr id="r_aa9e22abbd8b2565974b38cbb102063c6"
class="memitem:aa9e22abbd8b2565974b38cbb102063c6">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#aa9e22abbd8b2565974b38cbb102063c6"
class="el">wideScreen</a></td>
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
<tr id="r_a6c93046b69c735e003c2cf28fbca7581"
class="memitem:a6c93046b69c735e003c2cf28fbca7581">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a6c93046b69c735e003c2cf28fbca7581"
class="el">applicationWindow</a> ()</td>
</tr>
<tr id="r_a15aff7a1987c8fe044625a0d127ea56e"
class="memitem:a15aff7a1987c8fe044625a0d127ea56e">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a15aff7a1987c8fe044625a0d127ea56e"
class="el">hidePassiveNotification</a> (index=0)</td>
</tr>
<tr id="r_a8ab455ab09378a016c34f467653760e5"
class="memitem:a8ab455ab09378a016c34f467653760e5">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a8ab455ab09378a016c34f467653760e5"
class="el">showPassiveNotification</a> (message, timeout, actionText,
callBack)</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

A window that provides some basic features needed for all apps.

\qmltype <a href="classAbstractApplicationWindow.html" class="el"
title="A window that provides some basic features needed for all apps.">AbstractApplicationWindow</a>
\inqmlmodule org.kde.kirigami \inherits QQC2.ApplicationWindow

Use this class only if you are implementing a custom content item and
don’t need any of the standard semantics and features of
<a href="classApplicationWindow.html" class="el"
title="A window that provides some basic features needed for all apps.">ApplicationWindow</a>.

Otherwise, use <a href="classApplicationWindow.html" class="el"
title="A window that provides some basic features needed for all apps.">ApplicationWindow</a>.

It's usually used as a root QML component for the application. It
provides support for a central page stack, side drawers, and basic
support for the Android back button.

Setting a width and height property on the
<a href="classApplicationWindow.html" class="el"
title="A window that provides some basic features needed for all apps.">ApplicationWindow</a>
will set its initial size, but it won't set it as an automatically
binding. to resize programmatically the
<a href="classApplicationWindow.html" class="el"
title="A window that provides some basic features needed for all apps.">ApplicationWindow</a>
they need to be assigned again in an imperative fashion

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

\[...\]

</div>

<div class="line">

globalDrawer: Kirigami.GlobalDrawer {

</div>

<div class="line">

actions: \[

</div>

<div class="line">

Kirigami.Action {

</div>

<div class="line">

text: "View"

</div>

<div class="line">

icon.name: <span class="stringliteral">"view-list-icons"</span>

</div>

<div class="line">

Kirigami.Action {

</div>

<div class="line">

text: <span class="stringliteral">"action 1"</span>

</div>

<div class="line">

}

</div>

<div class="line">

Kirigami.Action {

</div>

<div class="line">

text: <span class="stringliteral">"action 2"</span>

</div>

<div class="line">

}

</div>

<div class="line">

Kirigami.Action {

</div>

<div class="line">

text: <span class="stringliteral">"action 3"</span>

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

text: <span class="stringliteral">"Sync"</span>

</div>

<div class="line">

icon.name: <span class="stringliteral">"folder-sync"</span>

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

</div>

<div class="line">

<a href="#a720a272bf30b30aa64e8cf771b5a1807"
class="code hl_property">contextDrawer</a>: Kirigami.ContextDrawer {

</div>

<div class="line">

id: <a href="#a720a272bf30b30aa64e8cf771b5a1807"
class="code hl_property">contextDrawer</a>

</div>

<div class="line">

}

</div>

<div class="line">

</div>

<div class="line">

<a href="#aec3c00b64e8ce80f994af432fe1cbe1c"
class="code hl_property">pageStack</a>: PageStack {

</div>

<div class="line">

...

</div>

<div class="line">

}

</div>

<div class="line">

\[...\]

</div>

<div class="line">

}

</div>

<div id="aclassAbstractApplicationWindow_html_a720a272bf30b30aa64e8cf771b5a1807"
class="ttc">

<div class="ttname">

[AbstractApplicationWindow::contextDrawer](#a720a272bf30b30aa64e8cf771b5a1807)

</div>

<div class="ttdeci">

OverlayDrawer contextDrawer

</div>

<div class="ttdoc">

This property holds the drawer for context-dependent actions.

</div>

<div class="ttdef">

**Definition**
[AbstractApplicationWindow.qml:147](AbstractApplicationWindow_8qml_source.html#l00147)

</div>

</div>

<div id="aclassAbstractApplicationWindow_html_aec3c00b64e8ce80f994af432fe1cbe1c"
class="ttc">

<div class="ttname">

[AbstractApplicationWindow::pageStack](#aec3c00b64e8ce80f994af432fe1cbe1c)

</div>

<div class="ttdeci">

Item pageStack

</div>

<div class="ttdoc">

This property holds the stack used to allocate the pages and to manage
the transitions between them.

</div>

<div class="ttdef">

**Definition**
[AbstractApplicationWindow.qml:82](AbstractApplicationWindow_8qml_source.html#l00082)

</div>

</div>

</div>

Definition at line
<a href="AbstractApplicationWindow_8qml_source.html#l00073"
class="el">73</a> of file
<a href="AbstractApplicationWindow_8qml_source.html"
class="el">AbstractApplicationWindow.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a720a272bf30b30aa64e8cf771b5a1807"></span>

## <span class="permalink">[◆ ](#a720a272bf30b30aa64e8cf771b5a1807)</span>contextDrawer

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
<td class="memname"><a href="classOverlayDrawer.html"
class="el">OverlayDrawer</a>
AbstractApplicationWindow::contextDrawer</td>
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

This property holds the drawer for context-dependent actions.

The drawer that will be opened by sliding from the right screen edge or
by dragging the ActionButton to the left.

Note  
It is recommended to use the
<a href="classContextDrawer.html" class="el"
title="A specialized type of drawer that will show a list of actions relevant to the application&#39;s current p...">ContextDrawer</a>
type here.

The contents of the context drawer should depend from what page is
loaded in the main pageStack.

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
<a href="AbstractApplicationWindow_8qml_source.html#l00147"
class="el">147</a> of file
<a href="AbstractApplicationWindow_8qml_source.html"
class="el">AbstractApplicationWindow.qml</a>.

</div>

</div>

<span id="a261e7be59c90ff212d59841d68548f80"></span>

## <span class="permalink">[◆ ](#a261e7be59c90ff212d59841d68548f80)</span>controlsVisible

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
<td class="memname">bool AbstractApplicationWindow::controlsVisible</td>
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

This property sets whether the standard chrome of the app is visible.

These are the action button, the drawer handles, and the application
header.

\default true

Definition at line
<a href="AbstractApplicationWindow_8qml_source.html#l00090"
class="el">90</a> of file
<a href="AbstractApplicationWindow_8qml_source.html"
class="el">AbstractApplicationWindow.qml</a>.

</div>

</div>

<span id="ab21581689214968c3e789583a88d0fb4"></span>

## <span class="permalink">[◆ ](#ab21581689214968c3e789583a88d0fb4)</span>globalDrawer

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
<td class="memname"><a href="classOverlayDrawer.html"
class="el">OverlayDrawer</a>
AbstractApplicationWindow::globalDrawer</td>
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

This property holds the drawer for global actions.

This drawer can be opened by sliding from the left screen edge or by
dragging the ActionButton to the right.

Note  
It is recommended to use the <a href="classGlobalDrawer.html" class="el"
title="A specialized form of the Drawer intended for showing an application&#39;s always-available global action...">GlobalDrawer</a>
here.

Definition at line
<a href="AbstractApplicationWindow_8qml_source.html#l00099"
class="el">99</a> of file
<a href="AbstractApplicationWindow_8qml_source.html"
class="el">AbstractApplicationWindow.qml</a>.

</div>

</div>

<span id="a2c9f2384e4664aea685d9a7af27da764"></span>

## <span class="permalink">[◆ ](#a2c9f2384e4664aea685d9a7af27da764)</span>overlay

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
<td class="memname">Item AbstractApplicationWindow::overlay</td>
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

The same as Overlay.overlay.

Remarks  
This property is read-only

Definition at line
<a href="AbstractApplicationWindow_8qml_source.html#l00152"
class="el">152</a> of file
<a href="AbstractApplicationWindow_8qml_source.html"
class="el">AbstractApplicationWindow.qml</a>.

</div>

</div>

<span id="aec3c00b64e8ce80f994af432fe1cbe1c"></span>

## <span class="permalink">[◆ ](#aec3c00b64e8ce80f994af432fe1cbe1c)</span>pageStack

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
<td class="memname">Item AbstractApplicationWindow::pageStack</td>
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

This property holds the stack used to allocate the pages and to manage
the transitions between them.

Put a container here, such as QtQuick.Controls.StackView.

Definition at line
<a href="AbstractApplicationWindow_8qml_source.html#l00082"
class="el">82</a> of file
<a href="AbstractApplicationWindow_8qml_source.html"
class="el">AbstractApplicationWindow.qml</a>.

</div>

</div>

<span id="a907f6b0264576c24fadced3d220faf37"></span>

## <span class="permalink">[◆ ](#a907f6b0264576c24fadced3d220faf37)</span>quitAction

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
<td class="memname">ControlsAction
AbstractApplicationWindow::quitAction</td>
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

This property holds a standard action that will quit the application
when triggered. Its properties have the following values:

<div class="fragment">

<div class="line">

Action {

</div>

<div class="line">

text: <span class="stringliteral">"Quit"</span>

</div>

<div class="line">

icon.name:
<span class="stringliteral">"application-exit-symbolic"</span>

</div>

<div class="line">

shortcut: StandardKey.Quit

</div>

<div class="line">

<span class="comment">// ...</span>

</div>

<div class="line">

}

</div>

</div>

Since  
5.76

<!-- -->

Remarks  
This property is read-only

Definition at line
<a href="AbstractApplicationWindow_8qml_source.html#l00168"
class="el">168</a> of file
<a href="AbstractApplicationWindow_8qml_source.html"
class="el">AbstractApplicationWindow.qml</a>.

</div>

</div>

<span id="aa9e22abbd8b2565974b38cbb102063c6"></span>

## <span class="permalink">[◆ ](#aa9e22abbd8b2565974b38cbb102063c6)</span>wideScreen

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
<td class="memname">bool AbstractApplicationWindow::wideScreen</td>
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

This property tells whether the application is in "widescreen" mode.

This is enabled on desktops or horizontal tablets.

Note  
Different styles can have their own logic for deciding this.

Definition at line
<a href="AbstractApplicationWindow_8qml_source.html#l00107"
class="el">107</a> of file
<a href="AbstractApplicationWindow_8qml_source.html"
class="el">AbstractApplicationWindow.qml</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a6c93046b69c735e003c2cf28fbca7581"></span>

## <span class="permalink">[◆ ](#a6c93046b69c735e003c2cf28fbca7581)</span>applicationWindow()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| void AbstractApplicationWindow::applicationWindow | ( | <span class="paramname"></span> | ) |  |

</div>

<div class="memdoc">

This function returns application window's object anywhere in the
application. Returns a pointer to this application window can be used
anywhere in the application.

</div>

</div>

<span id="a15aff7a1987c8fe044625a0d127ea56e"></span>

## <span class="permalink">[◆ ](#a15aff7a1987c8fe044625a0d127ea56e)</span>hidePassiveNotification()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void AbstractApplicationWindow::hidePassiveNotification | ( | index | <span class="paramname"></span><span class="paramdefsep"> = </span><span class="paramdefval">0</span> | ) |  |

</div>

<div class="memdoc">

This function hides the passive notification at specified index, if any
is shown.

*index* Index of the notification to hide. Default is 0 (oldest
notification).

</div>

</div>

<span id="a8ab455ab09378a016c34f467653760e5"></span>

## <span class="permalink">[◆ ](#a8ab455ab09378a016c34f467653760e5)</span>showPassiveNotification()

<div class="memitem">

<div class="memproto">

|  |  |  |  |
|----|----|----|----|
| void AbstractApplicationWindow::showPassiveNotification | ( | message | <span class="paramname"></span>, |
|  |  | timeout | <span class="paramname"></span>, |
|  |  | actionText | <span class="paramname"></span>, |
|  |  | callBack | <span class="paramname"></span> ) |

</div>

<div class="memdoc">

This function shows a little passive notification at the bottom of the
app window lasting for few seconds, with an optional action button.

\qmlmethod void showPassiveNotification(string message, int timeout,
string actionText, var callBack)

*message* The text message to be shown to the user.

*timeout* How long to show the message: possible values: "short",
"long", or the number of milliseconds.

*actionText* Text in the action button, if any.

*callBack* A JavaScript function that will be executed when the user
clicks the button.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="AbstractApplicationWindow_8qml_source.html"
  class="el">AbstractApplicationWindow.qml</a>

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
