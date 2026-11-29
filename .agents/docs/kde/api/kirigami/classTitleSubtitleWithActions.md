<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# TitleSubtitleWithActions

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=TitleSubtitleWithActions)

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

TitleSubtitleWithActions Class Reference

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
<tr id="r_a67da34fab3f15aa1d60a30890d5f0b30"
class="memitem:a67da34fab3f15aa1d60a30890d5f0b30">
<td class="memItemLeft">listTAction </td>
<td class="memItemRight"><a href="#a67da34fab3f15aa1d60a30890d5f0b30"
class="el">actions</a></td>
</tr>
<tr id="r_ade33204f765e07ff5117cbcd7ef60030"
class="memitem:ade33204f765e07ff5117cbcd7ef60030">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#ade33204f765e07ff5117cbcd7ef60030"
class="el">displayHint</a></td>
</tr>
<tr id="r_a5005e9d77c1be4ddec2c8968448ae41a"
class="memitem:a5005e9d77c1be4ddec2c8968448ae41a">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#a5005e9d77c1be4ddec2c8968448ae41a"
class="el">elide</a></td>
</tr>
<tr id="r_ad8a2908a8cc1c0cfdf919cc39c6a829e"
class="memitem:ad8a2908a8cc1c0cfdf919cc39c6a829e">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#ad8a2908a8cc1c0cfdf919cc39c6a829e"
class="el">selected</a></td>
</tr>
<tr id="r_aba45fdfa3f7c120164fd3b12877820d7"
class="memitem:aba45fdfa3f7c120164fd3b12877820d7">
<td class="memItemLeft">string </td>
<td class="memItemRight"><a href="#aba45fdfa3f7c120164fd3b12877820d7"
class="el">subtitle</a></td>
</tr>
<tr id="r_ac45e0984a5f0b761e5f0930861b34178"
class="memitem:ac45e0984a5f0b761e5f0930861b34178">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#ac45e0984a5f0b761e5f0930861b34178"
class="el">textFormat</a></td>
</tr>
<tr id="r_ad62e826134b095b6d99ececb1dcf79cc"
class="memitem:ad62e826134b095b6d99ececb1dcf79cc">
<td class="memItemLeft">string </td>
<td class="memItemRight"><a href="#ad62e826134b095b6d99ececb1dcf79cc"
class="el">title</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

A simple title delegate that has trailing actions.

\qmltype <a href="classTitleSubtitleWithActions.html" class="el"
title="A simple title delegate that has trailing actions.">TitleSubtitleWithActions</a>
\inqmlmodule org.kde.kirigami.delegates

This is meant to be used in lists for items that have actions. For
example lists of usernames, with any related actions after them, such as
rename and delete actions.

Example usage as contentItem of an ItemDelegate:

\qml ItemDelegate { id: itemDelegate icon: "user" text:
i18nc("@title:row", "Konqi") readonly property string subtitle:
i18nc("@label", "The Konqueror") Accessible.description: subtitle
Kirigami.Theme.useAlternateBackgroundColor: true

onClicked: \[...\]

contentItem: Kirigami.TitleSubtitleWithActions { title:
itemDelegate.title subtitle: itemDelegate.subtitle elide:
Text.ElideRight selected: itemDelegate.pressed \|\|
itemDelegate.highlighted actions: \[ Kirigami.Action { icon.name:
"edit-entry-symbolic" text: i18nc("@action:button", "Modify user…")
onTriggered: \[...\] tooltip: text }, Kirigami.Action { icon.name:
"edit-delete-remove-symbolic" text: i18nc("@action:button", "Remove
user…") onTriggered: \[...\] tooltip: text displayHint:
Kirigami.DisplayHint.IconOnly } \] } } \endqml

See also  
<a href="classIconTitleSubtitle.html" class="el"
title="A simple item containing an icon, title and subtitle.">IconTitleSubtitle</a>

<a href="classTitleSubtitle.html" class="el"
title="A simple item containing a title and subtitle label.">TitleSubtitle</a>

<a href="classActionToolBar.html" class="el"
title="A toolbar built from a list of actions.">ActionToolBar</a>

<!-- -->

Since  
6.22

Definition at line
<a href="TitleSubtitleWithActions_8qml_source.html#l00066"
class="el">66</a> of file
<a href="TitleSubtitleWithActions_8qml_source.html"
class="el">TitleSubtitleWithActions.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a67da34fab3f15aa1d60a30890d5f0b30"></span>

## <span class="permalink">[◆ ](#a67da34fab3f15aa1d60a30890d5f0b30)</span>actions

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
<td class="memname">listTAction TitleSubtitleWithActions::actions</td>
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

This property holds a list of visible actions.

\qmlproperty list\<Action\>
<a href="#a67da34fab3f15aa1d60a30890d5f0b30" class="el"
title="This property holds a list of visible actions.">TitleSubtitleWithActions::actions</a>

These actions will be given to
<a href="classActionToolBar.html" class="el"
title="A toolbar built from a list of actions.">ActionToolBar</a>. To
make an action be icons-only, set `displayHint:`
Kirigami.DisplayHint.IconOnly on it.

Empty by default, so no actions will be present.

See also  
<a href="classActionToolBar.html" class="el"
title="A toolbar built from a list of actions.">ActionToolBar</a>

Definition at line
<a href="TitleSubtitleWithActions_8qml_source.html#l00081"
class="el">81</a> of file
<a href="TitleSubtitleWithActions_8qml_source.html"
class="el">TitleSubtitleWithActions.qml</a>.

</div>

</div>

<span id="ade33204f765e07ff5117cbcd7ef60030"></span>

## <span class="permalink">[◆ ](#ade33204f765e07ff5117cbcd7ef60030)</span>displayHint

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
<td class="memname">alias TitleSubtitleWithActions::displayHint</td>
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

This property determines how the icon and text are displayed within the
button. \qmlproperty enumeration
<a href="#ade33204f765e07ff5117cbcd7ef60030"
class="el">TitleSubtitleWithActions::displayHint</a>

Permitted values are: \list

- Button.IconOnly
- Button.TextOnly
- Button.TextBesideIcon
- Button.TextUnderIcon \endlist

default: `Button.TextBesideIcon`

See also  
<a href="classActionToolBar.html" class="el"
title="A toolbar built from a list of actions.">ActionToolBar</a>

AbstractButton

Definition at line
<a href="TitleSubtitleWithActions_8qml_source.html#l00122"
class="el">122</a> of file
<a href="TitleSubtitleWithActions_8qml_source.html"
class="el">TitleSubtitleWithActions.qml</a>.

</div>

</div>

<span id="a5005e9d77c1be4ddec2c8968448ae41a"></span>

## <span class="permalink">[◆ ](#a5005e9d77c1be4ddec2c8968448ae41a)</span>elide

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
<td class="memname">int TitleSubtitleWithActions::elide</td>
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

The text elision mode used for both the title and subtitle. \qmlproperty
enumeration <a href="#a5005e9d77c1be4ddec2c8968448ae41a"
class="el">TitleSubtitleWithActions::elide</a>

default: `Text.ElideRight`

Definition at line
<a href="TitleSubtitleWithActions_8qml_source.html#l00104"
class="el">104</a> of file
<a href="TitleSubtitleWithActions_8qml_source.html"
class="el">TitleSubtitleWithActions.qml</a>.

</div>

</div>

<span id="ad8a2908a8cc1c0cfdf919cc39c6a829e"></span>

## <span class="permalink">[◆ ](#ad8a2908a8cc1c0cfdf919cc39c6a829e)</span>selected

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
<td class="memname">bool TitleSubtitleWithActions::selected</td>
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

Should this item be displayed in a selected style?

default: `false`

Definition at line
<a href="TitleSubtitleWithActions_8qml_source.html#l00097"
class="el">97</a> of file
<a href="TitleSubtitleWithActions_8qml_source.html"
class="el">TitleSubtitleWithActions.qml</a>.

</div>

</div>

<span id="aba45fdfa3f7c120164fd3b12877820d7"></span>

## <span class="permalink">[◆ ](#aba45fdfa3f7c120164fd3b12877820d7)</span>subtitle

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
<td class="memname">string TitleSubtitleWithActions::subtitle</td>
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

The subtitle to display.

default: Empty `string`, so no subtitle is shown

Definition at line
<a href="TitleSubtitleWithActions_8qml_source.html#l00091"
class="el">91</a> of file
<a href="TitleSubtitleWithActions_8qml_source.html"
class="el">TitleSubtitleWithActions.qml</a>.

</div>

</div>

<span id="ac45e0984a5f0b761e5f0930861b34178"></span>

## <span class="permalink">[◆ ](#ac45e0984a5f0b761e5f0930861b34178)</span>textFormat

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
<td class="memname">alias TitleSubtitleWithActions::textFormat</td>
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

\qmlproperty enumeration <a href="#ac45e0984a5f0b761e5f0930861b34178"
class="el">TitleSubtitleWithActions::textFormat</a> The way the text
property for the title and subtitle should be displayed.

Since  
6.31

Definition at line
<a href="TitleSubtitleWithActions_8qml_source.html#l00128"
class="el">128</a> of file
<a href="TitleSubtitleWithActions_8qml_source.html"
class="el">TitleSubtitleWithActions.qml</a>.

</div>

</div>

<span id="ad62e826134b095b6d99ececb1dcf79cc"></span>

## <span class="permalink">[◆ ](#ad62e826134b095b6d99ececb1dcf79cc)</span>title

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
<td class="memname">string TitleSubtitleWithActions::title</td>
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

The title to display.

Definition at line
<a href="TitleSubtitleWithActions_8qml_source.html#l00085"
class="el">85</a> of file
<a href="TitleSubtitleWithActions_8qml_source.html"
class="el">TitleSubtitleWithActions.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="TitleSubtitleWithActions_8qml_source.html"
  class="el">TitleSubtitleWithActions.qml</a>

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
