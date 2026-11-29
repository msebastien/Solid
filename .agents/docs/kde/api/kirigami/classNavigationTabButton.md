<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# NavigationTabButton

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=NavigationTabButton)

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

NavigationTabButton Class Reference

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
<tr id="r_a92c4808f48a26d573a6839b3c9a89d27"
class="memitem:a92c4808f48a26d573a6839b3c9a89d27">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#a92c4808f48a26d573a6839b3c9a89d27"
class="el">tabIndex</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

Navigation buttons to be used for the
<a href="classNavigationTabBar.html" class="el"
title="Page navigation tab-bar, used as an alternative to sidebars for 3-5 elements. A NavigationTabBar can ...">NavigationTabBar</a>
component.

\qmltype <a href="classNavigationTabButton.html" class="el"
title="Navigation buttons to be used for the NavigationTabBar component.">NavigationTabButton</a>
\inqmlmodule org.kde.kirigami \inherits TabButton

It supplies its own padding, and also supports using the
AbstractButton::display property to be used in column lists.

Alternative way to the actions property on
<a href="classNavigationTabBar.html" class="el"
title="Page navigation tab-bar, used as an alternative to sidebars for 3-5 elements. A NavigationTabBar can ...">NavigationTabBar</a>,
as it can be used with Repeater to generate buttons from models.

Example usage:

<div class="fragment">

<div class="line">

Kirigami.NavigationTabBar {

</div>

<div class="line">

id: navTabBar

</div>

<div class="line">

Kirigami.NavigationTabButton {

</div>

<div class="line">

visible: <span class="keyword">true</span>

</div>

<div class="line">

icon.name: <span class="stringliteral">"document-save"</span>

</div>

<div class="line">

text: \`test \${<a href="#a92c4808f48a26d573a6839b3c9a89d27"
class="code hl_property">tabIndex</a> + 1}\`

</div>

<div class="line">

QQC2.ButtonGroup.group: navTabBar.tabGroup

</div>

<div class="line">

}

</div>

<div class="line">

Kirigami.NavigationTabButton {

</div>

<div class="line">

visible: <span class="keyword">false</span>

</div>

<div class="line">

icon.name: <span class="stringliteral">"document-send"</span>

</div>

<div class="line">

text: \`test \${<a href="#a92c4808f48a26d573a6839b3c9a89d27"
class="code hl_property">tabIndex</a> + 1}\`

</div>

<div class="line">

QQC2.ButtonGroup.group: navTabBar.tabGroup

</div>

<div class="line">

}

</div>

<div class="line">

actions: \[

</div>

<div class="line">

Kirigami.Action {

</div>

<div class="line">

visible: <span class="keyword">true</span>

</div>

<div class="line">

icon.name: <span class="stringliteral">"edit-copy"</span>

</div>

<div class="line">

icon.height: 32

</div>

<div class="line">

icon.width: 32

</div>

<div class="line">

text: \`test 3\`

</div>

<div class="line">

checked: <span class="keyword">true</span>

</div>

<div class="line">

},

</div>

<div class="line">

Kirigami.Action {

</div>

<div class="line">

visible: <span class="keyword">true</span>

</div>

<div class="line">

icon.name: <span class="stringliteral">"edit-cut"</span>

</div>

<div class="line">

text: \`test 4\`

</div>

<div class="line">

checkable: <span class="keyword">true</span>

</div>

<div class="line">

},

</div>

<div class="line">

Kirigami.Action {

</div>

<div class="line">

visible: <span class="keyword">false</span>

</div>

<div class="line">

icon.name: <span class="stringliteral">"edit-paste"</span>

</div>

<div class="line">

text: \`test 5\`

</div>

<div class="line">

},

</div>

<div class="line">

Kirigami.Action {

</div>

<div class="line">

visible: <span class="keyword">true</span>

</div>

<div class="line">

icon.source: <span class="stringliteral">"../logo.png"</span>

</div>

<div class="line">

text: \`test 6\`

</div>

<div class="line">

checkable: <span class="keyword">true</span>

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

<div id="aclassNavigationTabButton_html_a92c4808f48a26d573a6839b3c9a89d27"
class="ttc">

<div class="ttname">

[NavigationTabButton::tabIndex](#a92c4808f48a26d573a6839b3c9a89d27)

</div>

<div class="ttdeci">

int tabIndex

</div>

<div class="ttdoc">

This property tells the index of this tab within the tab bar.

</div>

<div class="ttdef">

**Definition**
[templates/NavigationTabButton.qml:78](templates_2NavigationTabButton_8qml_source.html#l00078)

</div>

</div>

</div>

Since  
5.87

Definition at line
<a href="controls_2NavigationTabButton_8qml_source.html#l00012"
class="el">12</a> of file
<a href="controls_2NavigationTabButton_8qml_source.html"
class="el">controls/NavigationTabButton.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a92c4808f48a26d573a6839b3c9a89d27"></span>

## <span class="permalink">[◆ ](#a92c4808f48a26d573a6839b3c9a89d27)</span>tabIndex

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
<td class="memname">int NavigationTabButton::tabIndex</td>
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

This property tells the index of this tab within the tab bar.

Remarks  
This property is read-only

Definition at line
<a href="templates_2NavigationTabButton_8qml_source.html#l00078"
class="el">78</a> of file
<a href="templates_2NavigationTabButton_8qml_source.html"
class="el">templates/NavigationTabButton.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="controls_2NavigationTabButton_8qml_source.html"
  class="el">controls/NavigationTabButton.qml</a>
- <a href="styles_2Material_2NavigationTabButton_8qml_source.html"
  class="el">styles/Material/NavigationTabButton.qml</a>
- <a href="templates_2NavigationTabButton_8qml_source.html"
  class="el">templates/NavigationTabButton.qml</a>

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
