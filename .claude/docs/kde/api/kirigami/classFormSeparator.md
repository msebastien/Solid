<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# FormSeparator

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=FormSeparator)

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

FormSeparator Class Reference

</div>

</div>

</div>

<div class="contents">

<span id="details"></span>

## Detailed Description

<div class="textblock">

An item used to separate entries within a
<a href="classFormGroup.html" class="el"
title="The container class that identifies a container of related controls in a form.">FormGroup</a>.

\qmltype <a href="classFormSeparator.html" class="el"
title="An item used to separate entries within a FormGroup.">FormSeparator</a>
\inqmlmodule org.kde.kirigami.forms

This component is used when it's needed to separe entries within a
<a href="classFormGroup.html" class="el"
title="The container class that identifies a container of related controls in a form.">FormGroup</a>
for clarity, for instance if is needed to have separate subcategories
within a <a href="classFormGroup.html" class="el"
title="The container class that identifies a container of related controls in a form.">FormGroup</a>.

Example usage: \qml import QtQuick.Controls as QQC import
org.kde.kirigami as Kirigami

Kirigami.Form { Kirigami.FormGroup { title: "Theme Options"
Kirigami.FormEntry { title: "Subsection 1" contentItem: QQC.CheckBox {
text: "Dark Theme" } } Kirigami.FormSeparator {} Kirigami.FormEntry {
title: "Subsection 2" contentItem: QQC.CheckBox { text: "High Contrast"
} } ... } } \endqml

See also  
<a href="classFormEntry.html" class="el"
title="The base type of all Form entries.">FormEntry</a>

<a href="classFormGroup.html" class="el"
title="The container class that identifies a container of related controls in a form.">FormGroup</a>

<!-- -->

Since  
6.24

Definition at line
<a href="cards_2FormSeparator_8qml_source.html#l00011" class="el">11</a>
of file <a href="cards_2FormSeparator_8qml_source.html"
class="el">cards/FormSeparator.qml</a>.

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="cards_2FormSeparator_8qml_source.html"
  class="el">cards/FormSeparator.qml</a>
- <a href="flat_2FormSeparator_8qml_source.html"
  class="el">flat/FormSeparator.qml</a>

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
