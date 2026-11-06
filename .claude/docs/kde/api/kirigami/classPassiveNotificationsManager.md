<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# PassiveNotificationsManager

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=PassiveNotificationsManager)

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

PassiveNotificationsManager Class Reference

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
<tr id="r_a564dbdcbe76b2aa7c894b1adc6797694"
class="memitem:a564dbdcbe76b2aa7c894b1adc6797694">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#a564dbdcbe76b2aa7c894b1adc6797694"
class="el">maximumNotificationCount</a></td>
</tr>
<tr id="r_a6c1a038149bdb0a108e429be00f40d53"
class="memitem:a6c1a038149bdb0a108e429be00f40d53">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#a6c1a038149bdb0a108e429be00f40d53"
class="el">maximumNotificationWidth</a></td>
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
<tr id="r_a82afbfccd48953c247054ba00075f4d4"
class="memitem:a82afbfccd48953c247054ba00075f4d4">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a82afbfccd48953c247054ba00075f4d4"
class="el">hideNotification</a> (index=0)</td>
</tr>
<tr id="r_a343d4fb21846f1197b7d748f3a3635c6"
class="memitem:a343d4fb21846f1197b7d748f3a3635c6">
<td class="memItemLeft"><span
id="a343d4fb21846f1197b7d748f3a3635c6"></span> void </td>
<td class="memItemRight"><strong>showNotification</strong> (message,
timeout, actionText, callBack)</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

<a href="classPassiveNotificationsManager.html" class="el"
title="PassiveNotificationsManager is meant to display small, passive and inline notifications in the app.">PassiveNotificationsManager</a>
is meant to display small, passive and inline notifications in the app.

It is used to show messages of limited importance that make sense only
when the user is using the application and wouldn't be suited as a
global system-wide notification.

Definition at line
<a href="PassiveNotificationsManager_8qml_source.html#l00020"
class="el">20</a> of file
<a href="PassiveNotificationsManager_8qml_source.html"
class="el">PassiveNotificationsManager.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a564dbdcbe76b2aa7c894b1adc6797694"></span>

## <span class="permalink">[◆ ](#a564dbdcbe76b2aa7c894b1adc6797694)</span>maximumNotificationCount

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
<td class="memname">int
PassiveNotificationsManager::maximumNotificationCount</td>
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
This property is read-only

Definition at line
<a href="PassiveNotificationsManager_8qml_source.html#l00027"
class="el">27</a> of file
<a href="PassiveNotificationsManager_8qml_source.html"
class="el">PassiveNotificationsManager.qml</a>.

</div>

</div>

<span id="a6c1a038149bdb0a108e429be00f40d53"></span>

## <span class="permalink">[◆ ](#a6c1a038149bdb0a108e429be00f40d53)</span>maximumNotificationWidth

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
<td class="memname">int
PassiveNotificationsManager::maximumNotificationWidth</td>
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
This property is read-only

Definition at line
<a href="PassiveNotificationsManager_8qml_source.html#l00024"
class="el">24</a> of file
<a href="PassiveNotificationsManager_8qml_source.html"
class="el">PassiveNotificationsManager.qml</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a82afbfccd48953c247054ba00075f4d4"></span>

## <span class="permalink">[◆ ](#a82afbfccd48953c247054ba00075f4d4)</span>hideNotification()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void PassiveNotificationsManager::hideNotification | ( | index | <span class="paramname"></span><span class="paramdefsep"> = </span><span class="paramdefval">0</span> | ) |  |

</div>

<div class="memdoc">

Remove a notification at specific index. By default, index is set to 0.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="PassiveNotificationsManager_8qml_source.html"
  class="el">PassiveNotificationsManager.qml</a>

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
