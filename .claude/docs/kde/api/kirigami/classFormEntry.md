<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# FormEntry

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=FormEntry)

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

FormEntry Class Reference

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
<tr id="r_a9a3d6fbf3db373f0d38329896dd95283"
class="memitem:a9a3d6fbf3db373f0d38329896dd95283">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a9a3d6fbf3db373f0d38329896dd95283"
class="el">clickEnabled</a></td>
</tr>
<tr id="r_acbb909cf106d5afdacf806c5d2b22ba4"
class="memitem:acbb909cf106d5afdacf806c5d2b22ba4">
<td class="memItemLeft">Item </td>
<td class="memItemRight"><a href="#acbb909cf106d5afdacf806c5d2b22ba4"
class="el">contentItem</a></td>
</tr>
<tr id="r_adc467582664a4f17a1a9644a1f06d201"
class="memitem:adc467582664a4f17a1a9644a1f06d201">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#adc467582664a4f17a1a9644a1f06d201"
class="el">fullWidth</a></td>
</tr>
<tr id="r_aa5369dcbf35056b37c9ddc25c8566136"
class="memitem:aa5369dcbf35056b37c9ddc25c8566136">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#aa5369dcbf35056b37c9ddc25c8566136"
class="el">hovered</a></td>
</tr>
<tr id="r_a40fa40fd65639129493a3ad12d530804"
class="memitem:a40fa40fd65639129493a3ad12d530804">
<td class="memItemLeft">list&lt; Item &gt; </td>
<td class="memItemRight"><a href="#a40fa40fd65639129493a3ad12d530804"
class="el">leadingItems</a></td>
</tr>
<tr id="r_a4a978f8f17c3fee66f6bc5c0865996d3"
class="memitem:a4a978f8f17c3fee66f6bc5c0865996d3">
<td class="memItemLeft">string </td>
<td class="memItemRight"><a href="#a4a978f8f17c3fee66f6bc5c0865996d3"
class="el">subtitle</a></td>
</tr>
<tr id="r_a9b3edf06ab4208c2c503555966494106"
class="memitem:a9b3edf06ab4208c2c503555966494106">
<td class="memItemLeft">string </td>
<td class="memItemRight"><a href="#a9b3edf06ab4208c2c503555966494106"
class="el">title</a></td>
</tr>
<tr id="r_ae77b6cb5778ab0c77bfb5324c46d3cba"
class="memitem:ae77b6cb5778ab0c77bfb5324c46d3cba">
<td class="memItemLeft">list&lt; Item &gt; </td>
<td class="memItemRight"><a href="#ae77b6cb5778ab0c77bfb5324c46d3cba"
class="el">trailingItems</a></td>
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
<td colspan="2"><h2 id="header-signals" class="groupheader"><span
id="signals"></span> Signals</h2></td>
</tr>
<tr id="r_a4cf6a66f892d42a657bba1cca6ecbd95"
class="memitem:a4cf6a66f892d42a657bba1cca6ecbd95">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a4cf6a66f892d42a657bba1cca6ecbd95"
class="el">clicked</a> ()</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

The base type of all <a href="classForm.html" class="el"
title="The base class for Form conforming to the Kirigami Human Interface Guidelines.">Form</a>
entries.

\qmltype <a href="classFormEntry.html" class="el"
title="The base type of all Form entries.">FormEntry</a> \inqmlmodule
org.kde.kirigami.forms

This element should always be positioned in a
<a href="classFormGroup.html" class="el"
title="The container class that identifies a container of related controls in a form.">FormGroup</a>.
It is The base for all the items living in a
<a href="classForm.html" class="el"
title="The base class for Form conforming to the Kirigami Human Interface Guidelines.">Form</a>
and will take care of common styling and behaviors, like positioning of
titles and subtitles, background and what happens when the item is
clicked even outside the contentItem.

Example usage: \qml import QtQuick.Controls as QQC import
org.kde.kirigami as Kirigami

Kirigami.Form { Kirigami.FormGroup { title: "Global Settings"
Kirigami.FormEntry { contentItem: QQC.CheckBox { text: "Show Sidebar" }
} Kirigami.FormEntry { contentItem: QQC.CheckBox { text: "Auto Save" } }
} Kirigami.FormGroup { title: "Theme Options" Kirigami.FormEntry {
title: "Colors" contentItem: QQC.CheckBox { text: "Dark Theme" } }
Kirigami.FormSeparator {} Kirigami.FormEntry { contentItem: QQC.CheckBox
{ text: "High Contrast" } } ... } } \endqml

The form entry will contain a main central contentItem, with optional
title, subtitle, and leading and trailing items, with the following
layout:

See also  
<a href="classForm.html" class="el"
title="The base class for Form conforming to the Kirigami Human Interface Guidelines.">Form</a>

<a href="classFormGroup.html" class="el"
title="The container class that identifies a container of related controls in a form.">FormGroup</a>

<!-- -->

Since  
6.24

Definition at line
<a href="cards_2FormEntry_8qml_source.html#l00014" class="el">14</a> of
file <a href="cards_2FormEntry_8qml_source.html"
class="el">cards/FormEntry.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a9a3d6fbf3db373f0d38329896dd95283"></span>

## <span class="permalink">[◆ ](#a9a3d6fbf3db373f0d38329896dd95283)</span>clickEnabled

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
<td class="memname">bool FormEntry::clickEnabled</td>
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

Make the whole entry behave like a button.

When true, clicking anywhere on this will emit the clicked signal.
Depending on contentITem, if it's a clickable item itself, the click
will be passed to it: for instance if contentItem is a CheckBox,
clicking anywhere, even outside the checkbox will toggle the CheckBox
checked status.

Definition at line
<a href="templates_2FormEntry_8qml_source.html#l00115"
class="el">115</a> of file
<a href="templates_2FormEntry_8qml_source.html"
class="el">templates/FormEntry.qml</a>.

</div>

</div>

<span id="acbb909cf106d5afdacf806c5d2b22ba4"></span>

## <span class="permalink">[◆ ](#acbb909cf106d5afdacf806c5d2b22ba4)</span>contentItem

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
<td class="memname">Item FormEntry::contentItem</td>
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

The main contents of this entry.

The contentItem is what contains the main contents of the entry, which
are usually a simple Control such as a CheckBox, a TextField and so on.
If is needed to have more than one control, set a layout as contentItem,
such as a RowLayout, GridLAyout and so on.

Definition at line
<a href="templates_2FormEntry_8qml_source.html#l00092" class="el">92</a>
of file <a href="templates_2FormEntry_8qml_source.html"
class="el">templates/FormEntry.qml</a>.

</div>

</div>

<span id="adc467582664a4f17a1a9644a1f06d201"></span>

## <span class="permalink">[◆ ](#adc467582664a4f17a1a9644a1f06d201)</span>fullWidth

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
<td class="memname">bool FormEntry::fullWidth</td>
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

Make sure the contentItem will always take the full width.

When true, there will never be a label laid out on the left of the
contentItem. If a title is set, it will always be on top

Definition at line
<a href="templates_2FormEntry_8qml_source.html#l00122"
class="el">122</a> of file
<a href="templates_2FormEntry_8qml_source.html"
class="el">templates/FormEntry.qml</a>.

</div>

</div>

<span id="aa5369dcbf35056b37c9ddc25c8566136"></span>

## <span class="permalink">[◆ ](#aa5369dcbf35056b37c9ddc25c8566136)</span>hovered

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
<td class="memname">bool FormEntry::hovered</td>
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

Definition at line
<a href="templates_2FormEntry_8qml_source.html#l00124"
class="el">124</a> of file
<a href="templates_2FormEntry_8qml_source.html"
class="el">templates/FormEntry.qml</a>.

</div>

</div>

<span id="a40fa40fd65639129493a3ad12d530804"></span>

## <span class="permalink">[◆ ](#a40fa40fd65639129493a3ad12d530804)</span>leadingItems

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
<td class="memname">list&lt;Item&gt; FormEntry::leadingItems</td>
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

Items to be positioned before the contentItem.

a list of items to be laid out before the contentItem (at the left on
LTR locales) for instance a big icon, that will cover the cumulative
height of the title, contentItem and subtitle.

Definition at line
<a href="templates_2FormEntry_8qml_source.html#l00099" class="el">99</a>
of file <a href="templates_2FormEntry_8qml_source.html"
class="el">templates/FormEntry.qml</a>.

</div>

</div>

<span id="a4a978f8f17c3fee66f6bc5c0865996d3"></span>

## <span class="permalink">[◆ ](#a4a978f8f17c3fee66f6bc5c0865996d3)</span>subtitle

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
<td class="memname">string FormEntry::subtitle</td>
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

Extra subtitle.

If set a subtitle (potentially on multiple lines) will be displayed
under the contentItem. Use this for form entries with a more technical
meaning that need more explanation or entries that contain a potentially
dangerous action.

Definition at line
<a href="templates_2FormEntry_8qml_source.html#l00083" class="el">83</a>
of file <a href="templates_2FormEntry_8qml_source.html"
class="el">templates/FormEntry.qml</a>.

</div>

</div>

<span id="a9b3edf06ab4208c2c503555966494106"></span>

## <span class="permalink">[◆ ](#a9b3edf06ab4208c2c503555966494106)</span>title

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
<td class="memname">string FormEntry::title</td>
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

Entry title.

If set, a title will be displayed nearby the contentItem, either on top
or on the left, Depending from the style or form factor. Use this when
the contentItem appearance doesn't provide enough explanation on what it
does.

Definition at line
<a href="templates_2FormEntry_8qml_source.html#l00075" class="el">75</a>
of file <a href="templates_2FormEntry_8qml_source.html"
class="el">templates/FormEntry.qml</a>.

</div>

</div>

<span id="ae77b6cb5778ab0c77bfb5324c46d3cba"></span>

## <span class="permalink">[◆ ](#ae77b6cb5778ab0c77bfb5324c46d3cba)</span>trailingItems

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
<td class="memname">list&lt;Item&gt; FormEntry::trailingItems</td>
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

Items to be positioned after the contentItem.

a list of items to be laid out after the contentItem (at the right on
LTR locales) for instance a
<a href="classContextualHelpButton.html" class="el"
title="An inline help button that shows a tooltip when clicked.">ContextualHelpButton</a>,
that will cover the cumulative height of the title, contentItem and
subtitle.

Definition at line
<a href="templates_2FormEntry_8qml_source.html#l00106"
class="el">106</a> of file
<a href="templates_2FormEntry_8qml_source.html"
class="el">templates/FormEntry.qml</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a4cf6a66f892d42a657bba1cca6ecbd95"></span>

## <span class="permalink">[◆ ](#a4cf6a66f892d42a657bba1cca6ecbd95)</span>clicked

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
<td class="memname">void FormEntry::clicked</td>
<td>(</td>
<td class="paramname"><span class="paramname"><em></em></span></td>
<td>)</td>
<td></td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel signal">signal</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Emitted when the user clicks or taps over this Entry.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="cards_2FormEntry_8qml_source.html"
  class="el">cards/FormEntry.qml</a>
- <a href="flat_2FormEntry_8qml_source.html"
  class="el">flat/FormEntry.qml</a>
- <a href="templates_2FormEntry_8qml_source.html"
  class="el">templates/FormEntry.qml</a>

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
