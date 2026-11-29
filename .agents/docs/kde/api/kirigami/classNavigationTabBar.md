<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# NavigationTabBar

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=NavigationTabBar)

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

NavigationTabBar Class Reference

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
<tr id="r_a34c3b8823075b33d0707539bcf54fedc"
class="memitem:a34c3b8823075b33d0707539bcf54fedc">
<td class="memItemLeft">listTAction </td>
<td class="memItemRight"><a href="#a34c3b8823075b33d0707539bcf54fedc"
class="el">actions</a></td>
</tr>
<tr id="r_a2c3a4c5a8de7ac82c28849be7a17b9a4"
class="memitem:a2c3a4c5a8de7ac82c28849be7a17b9a4">
<td class="memItemLeft">real </td>
<td class="memItemRight"><a href="#a2c3a4c5a8de7ac82c28849be7a17b9a4"
class="el">buttonWidth</a></td>
</tr>
<tr id="r_aa2b3f408f3e927d261f6e0a84f77d3a6"
class="memitem:aa2b3f408f3e927d261f6e0a84f77d3a6">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#aa2b3f408f3e927d261f6e0a84f77d3a6"
class="el">count</a></td>
</tr>
<tr id="r_a02486b8e5bbe11cad30f71461fdd563a"
class="memitem:a02486b8e5bbe11cad30f71461fdd563a">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#a02486b8e5bbe11cad30f71461fdd563a"
class="el">currentIndex</a></td>
</tr>
<tr id="r_afb37f8561460052c3ce8f0c87362376d"
class="memitem:afb37f8561460052c3ce8f0c87362376d">
<td class="memItemLeft">Component </td>
<td class="memItemRight"><a href="#afb37f8561460052c3ce8f0c87362376d"
class="el">delegate</a></td>
</tr>
<tr id="r_ad9dd99f2ab8a65fd1036593e7ab24d2f"
class="memitem:ad9dd99f2ab8a65fd1036593e7ab24d2f">
<td class="memItemLeft">real </td>
<td class="memItemRight"><a href="#ad9dd99f2ab8a65fd1036593e7ab24d2f"
class="el">maximumContentWidth</a></td>
</tr>
<tr id="r_a3f6d059e7c4eb967ef1b7f5d356e9a2f"
class="memitem:a3f6d059e7c4eb967ef1b7f5d356e9a2f">
<td class="memItemLeft">TButtonGroup </td>
<td class="memItemRight"><a href="#a3f6d059e7c4eb967ef1b7f5d356e9a2f"
class="el">tabGroup</a></td>
</tr>
<tr id="r_a2a1b35432c346e17c72956e2edb66841"
class="memitem:a2a1b35432c346e17c72956e2edb66841">
<td class="memItemLeft">listTAction </td>
<td class="memItemRight"><a href="#a2a1b35432c346e17c72956e2edb66841"
class="el">visibleActions</a></td>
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
<tr id="r_af5fa16272f659aec0e29d0d02194b0c3"
class="memitem:af5fa16272f659aec0e29d0d02194b0c3">
<td class="memItemLeft"><span
id="af5fa16272f659aec0e29d0d02194b0c3"></span> void </td>
<td class="memItemRight"><strong>nextTab</strong> ()</td>
</tr>
<tr id="r_a6ff8c71a9da8cdf543e6642622b92209"
class="memitem:a6ff8c71a9da8cdf543e6642622b92209">
<td class="memItemLeft"><span
id="a6ff8c71a9da8cdf543e6642622b92209"></span> void </td>
<td class="memItemRight"><strong>previousTab</strong> ()</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

<a href="classPage.html" class="el"
title="A container for all the app pages.">Page</a> navigation tab-bar,
used as an alternative to sidebars for 3-5 elements. A
<a href="classNavigationTabBar.html" class="el"
title="Page navigation tab-bar, used as an alternative to sidebars for 3-5 elements. A NavigationTabBar can ...">NavigationTabBar</a>
can be both used as a footer or a header for a page. It can be combined
with secondary toolbars above (if in the footer) to provide page
actions.

\qmltype <a href="classNavigationTabBar.html" class="el"
title="Page navigation tab-bar, used as an alternative to sidebars for 3-5 elements. A NavigationTabBar can ...">NavigationTabBar</a>
\inqmlmodule org.kde.kirigami

Example usage: \qml

import QtQuick import org.kde.kirigami as Kirigami

Kirigami.ApplicationWindow { title: "Clock"

pageStack.initialPage: worldPage

Kirigami.Page { id: worldPage title: "World" visible: false }
Kirigami.Page { id: timersPage title: "Timers" visible: false }
Kirigami.Page { id: stopwatchPage title: "Stopwatch" visible: false }
Kirigami.Page { id: alarmsPage title: "Alarms" visible: false }

footer: Kirigami.NavigationTabBar { actions: \[ Kirigami.Action {
icon.name: "globe" text: "World" checked: worldPage.visible onTriggered:
{ if (!worldPage.visible) { while (pageStack.depth \> 0) {
pageStack.pop(); } pageStack.push(worldPage); } } }, Kirigami.Action {
icon.name: "player-time" text: "Timers" checked: timersPage.visible
onTriggered: { if (!timersPage.visible) { while (pageStack.depth \> 0) {
pageStack.pop(); } pageStack.push(timersPage); } } }, Kirigami.Action {
icon.name: "chronometer" text: "Stopwatch" checked:
stopwatchPage.visible onTriggered: { if (!stopwatchPage.visible) { while
(pageStack.depth \> 0) { pageStack.pop(); }
pageStack.push(stopwatchPage); } } }, Kirigami.Action { icon.name:
"notifications" text: "Alarms" checked: alarmsPage.visible onTriggered:
{ if (!alarmsPage.visible) { while (pageStack.depth \> 0) {
pageStack.pop(); } pageStack.push(alarmsPage); } } } \] } } \endqml

A <a href="classNavigationTabBar.html" class="el"
title="Page navigation tab-bar, used as an alternative to sidebars for 3-5 elements. A NavigationTabBar can ...">NavigationTabBar</a>
can also be combined with a QtQuick SwipeView, through which swiping
between Pages becomes possible.

Example usage with a SwipeView: \qml import QtQuick import
QtQuick.Controls as QQC import QtQuick.Layouts import org.kde.kirigami
as Kirigami

Kirigami.Page { title: "Clock" QQC.SwipeView { id: swipeView
anchors.fill: parent clip: true onCurrentIndexChanged:
footer.currentIndex = currentIndex Kirigami.Page { id: worldPage title:
"World" QQC.Label { anchors.centerIn: parent text: "Current Page: World"
} } Kirigami.Page { \[...\] } ... Kirigami.Page { id: alarmsPage title:
"Alarms" QQC.Label { anchors.centerIn: parent text: "Current Page:
Alarms" } } }

footer: Kirigami.NavigationTabBar { actions: \[ Kirigami.Action {
icon.name: "globe" text: "World" checked: true onTriggered:
swipeView.currentIndex = footer.currentIndex }, Kirigami.Action {
\[...\] }, ... Kirigami.Action { icon.name: "notifications" text:
"Alarms" onTriggered: swipeView.currentIndex = footer.currentIndex } \]
} }

\endqml

See also  
<a href="classNavigationTabButton.html" class="el"
title="Navigation buttons to be used for the NavigationTabBar component.">NavigationTabButton</a>

<!-- -->

Since  
5.87

Definition at line
<a href="controls_2NavigationTabBar_8qml_source.html#l00009"
class="el">9</a> of file
<a href="controls_2NavigationTabBar_8qml_source.html"
class="el">controls/NavigationTabBar.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a34c3b8823075b33d0707539bcf54fedc"></span>

## <span class="permalink">[◆ ](#a34c3b8823075b33d0707539bcf54fedc)</span>actions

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
<td class="memname">listTAction NavigationTabBar::actions</td>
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

This property holds the list of actions to be displayed in the toolbar.

\qmlproperty list\<Action\> actions

If the `checked` attribute in the action is set to `true`, the tab will
be highlighted/selected.

Definition at line
<a href="templates_2NavigationTabBar_8qml_source.html#l00184"
class="el">184</a> of file
<a href="templates_2NavigationTabBar_8qml_source.html"
class="el">templates/NavigationTabBar.qml</a>.

</div>

</div>

<span id="a2c3a4c5a8de7ac82c28849be7a17b9a4"></span>

## <span class="permalink">[◆ ](#a2c3a4c5a8de7ac82c28849be7a17b9a4)</span>buttonWidth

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
<td class="memname">real NavigationTabBar::buttonWidth</td>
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

This property holds the calculated width that buttons on the tab bar
use.

Since  
5.102

Definition at line
<a href="templates_2NavigationTabBar_8qml_source.html#l00222"
class="el">222</a> of file
<a href="templates_2NavigationTabBar_8qml_source.html"
class="el">templates/NavigationTabBar.qml</a>.

</div>

</div>

<span id="aa2b3f408f3e927d261f6e0a84f77d3a6"></span>

## <span class="permalink">[◆ ](#aa2b3f408f3e927d261f6e0a84f77d3a6)</span>count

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
<td class="memname">int NavigationTabBar::count</td>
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

This property holds the number of tab buttons.

Remarks  
This property is read-only

Definition at line
<a href="templates_2NavigationTabBar_8qml_source.html#l00210"
class="el">210</a> of file
<a href="templates_2NavigationTabBar_8qml_source.html"
class="el">templates/NavigationTabBar.qml</a>.

</div>

</div>

<span id="a02486b8e5bbe11cad30f71461fdd563a"></span>

## <span class="permalink">[◆ ](#a02486b8e5bbe11cad30f71461fdd563a)</span>currentIndex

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
<td class="memname">int NavigationTabBar::currentIndex</td>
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

This property holds the index of currently checked tab.

If the index set is out of bounds, or the triggered signal did not
change any checked property of an action, the index will remain the
same.

Definition at line
<a href="templates_2NavigationTabBar_8qml_source.html#l00205"
class="el">205</a> of file
<a href="templates_2NavigationTabBar_8qml_source.html"
class="el">templates/NavigationTabBar.qml</a>.

</div>

</div>

<span id="afb37f8561460052c3ce8f0c87362376d"></span>

## <span class="permalink">[◆ ](#afb37f8561460052c3ce8f0c87362376d)</span>delegate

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
<td class="memname">Component NavigationTabBar::delegate</td>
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

\\ \*brief Property for the delegate component that will be instantiated
inside tab bar.

Since  
6.23

Definition at line
<a href="templates_2NavigationTabBar_8qml_source.html#l00228"
class="el">228</a> of file
<a href="templates_2NavigationTabBar_8qml_source.html"
class="el">templates/NavigationTabBar.qml</a>.

</div>

</div>

<span id="ad9dd99f2ab8a65fd1036593e7ab24d2f"></span>

## <span class="permalink">[◆ ](#ad9dd99f2ab8a65fd1036593e7ab24d2f)</span>maximumContentWidth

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
<td class="memname">real NavigationTabBar::maximumContentWidth</td>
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

The property holds the maximum width of the toolbar actions, before
margins are added.

Definition at line
<a href="templates_2NavigationTabBar_8qml_source.html#l00198"
class="el">198</a> of file
<a href="templates_2NavigationTabBar_8qml_source.html"
class="el">templates/NavigationTabBar.qml</a>.

</div>

</div>

<span id="a3f6d059e7c4eb967ef1b7f5d356e9a2f"></span>

## <span class="permalink">[◆ ](#a3f6d059e7c4eb967ef1b7f5d356e9a2f)</span>tabGroup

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
<td class="memname">TButtonGroup NavigationTabBar::tabGroup</td>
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

This property holds the ButtonGroup used to manage the tabs.

\qmlproperty ButtonGroup tabGroup

Remarks  
This property is read-only

Definition at line
<a href="templates_2NavigationTabBar_8qml_source.html#l00216"
class="el">216</a> of file
<a href="templates_2NavigationTabBar_8qml_source.html"
class="el">templates/NavigationTabBar.qml</a>.

</div>

</div>

<span id="a2a1b35432c346e17c72956e2edb66841"></span>

## <span class="permalink">[◆ ](#a2a1b35432c346e17c72956e2edb66841)</span>visibleActions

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
<td class="memname">listTAction NavigationTabBar::visibleActions</td>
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

This property holds a subset of visible actions of the list of actions.

\qmlproperty list\<Action\> visibleActions

An action is considered visible if it is either a Kirigami.Action with
`visible` property set to true, or it is a plain QQC.Action.

Remarks  
This property is read-only

Definition at line
<a href="templates_2NavigationTabBar_8qml_source.html#l00193"
class="el">193</a> of file
<a href="templates_2NavigationTabBar_8qml_source.html"
class="el">templates/NavigationTabBar.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="controls_2NavigationTabBar_8qml_source.html"
  class="el">controls/NavigationTabBar.qml</a>
- <a href="styles_2Material_2NavigationTabBar_8qml_source.html"
  class="el">styles/Material/NavigationTabBar.qml</a>
- <a href="templates_2NavigationTabBar_8qml_source.html"
  class="el">templates/NavigationTabBar.qml</a>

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
