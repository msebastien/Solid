<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# FormAction

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=FormAction)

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

FormAction Class Reference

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
<tr id="r_aa319bce10e88bf0c8873392af835208f"
class="memitem:aa319bce10e88bf0c8873392af835208f">
<td class="memItemLeft">TAction </td>
<td class="memItemRight"><a href="#aa319bce10e88bf0c8873392af835208f"
class="el">action</a></td>
</tr>
<tr id="r_a43e63db80e85b3aad9861bc92cc75bd3"
class="memitem:a43e63db80e85b3aad9861bc92cc75bd3">
<td class="memItemLeft">PrimitivesIconPropertiesGroup </td>
<td class="memItemRight"><a href="#a43e63db80e85b3aad9861bc92cc75bd3"
class="el">triggerIcon</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

A specialized <a href="classFormEntry.html" class="el"
title="The base type of all Form entries.">FormEntry</a> for a big
clickable action.

\qmltype <a href="classFormAction.html" class="el"
title="A specialized FormEntry for a big clickable action.">FormAction</a>
\inqmlmodule org.kde.kirigami.forms

This component is used when the <a href="classForm.html" class="el"
title="The base class for Form conforming to the Kirigami Human Interface Guidelines.">Form</a>
needs entries that represent a big clickable action: they will act like
a single big button and is controlled by its
<a href="classAction.html" class="el"
title="An item that represents an abstract Action.">Action</a> property.
Never override the contentItem property for a
<a href="classFormAction.html" class="el"
title="A specialized FormEntry for a big clickable action.">FormAction</a>.

Example usage: \qml import QtQuick.Controls as QQC import
org.kde.kirigami as Kirigami

Kirigami.Form { Kirigami.FormGroup { title: "When Offline:"
Kirigami.FormAction { action: Kirigami.Action { icon.name:
"offline-settings" text: "Offline Settings" onTriggered: { Code to open
that settings page here } } } ... } } \endqml

See also  
<a href="classFormEntry.html" class="el"
title="The base type of all Form entries.">FormEntry</a>

<!-- -->

Since  
6.24

Definition at line
<a href="cards_2FormAction_8qml_source.html#l00012" class="el">12</a> of
file <a href="cards_2FormAction_8qml_source.html"
class="el">cards/FormAction.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="aa319bce10e88bf0c8873392af835208f"></span>

## <span class="permalink">[◆ ](#aa319bce10e88bf0c8873392af835208f)</span>action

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
<td class="memname">TAction FormAction::action</td>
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

The main action for this Entry.

<a href="classFormAction.html" class="el"
title="A specialized FormEntry for a big clickable action.">FormAction</a>
acts like a big button that represents and triggers it. The action icon
and text properties will be displayed to the user in this control, and
clicking anywhere on it will trigger the action.

Definition at line
<a href="templates_2FormAction_8qml_source.html#l00053"
class="el">53</a> of file
<a href="templates_2FormAction_8qml_source.html"
class="el">templates/FormAction.qml</a>.

</div>

</div>

<span id="a43e63db80e85b3aad9861bc92cc75bd3"></span>

## <span class="permalink">[◆ ](#a43e63db80e85b3aad9861bc92cc75bd3)</span>triggerIcon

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
<td class="memname">PrimitivesIconPropertiesGroup
FormAction::triggerIcon</td>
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

An icon to be displayed on the rightof this
<a href="classFormEntry.html" class="el"
title="The base type of all Form entries.">FormEntry</a> which
represents what kind of action this is. By default is
"go-next-symbolic", which suggests this action is opening something else
or that is going to replace the PAge it's in.

Remarks  
This property is read-only

Definition at line
<a href="templates_2FormAction_8qml_source.html#l00060"
class="el">60</a> of file
<a href="templates_2FormAction_8qml_source.html"
class="el">templates/FormAction.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="cards_2FormAction_8qml_source.html"
  class="el">cards/FormAction.qml</a>
- <a href="flat_2FormAction_8qml_source.html"
  class="el">flat/FormAction.qml</a>
- <a href="templates_2FormAction_8qml_source.html"
  class="el">templates/FormAction.qml</a>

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
