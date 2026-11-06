<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# Kirigami::Platform::StyleHints

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=StyleHints)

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

Kirigami::Platform::StyleHints Class Reference

</div>

</div>

</div>

<div class="contents">

`#include <`<a href="stylehints_8h_source.html"
class="el"><code>stylehints.h</code></a>`>`

<table class="memberdecls">
<colgroup>
<col style="width: 50%" />
<col style="width: 50%" />
</colgroup>
<tbody>
<tr class="heading">
<td colspan="2"><h2 id="header-pub-types" class="groupheader"><span
id="pub-types"></span> Public Types</h2></td>
</tr>
<tr id="r_a0a5a15041fbadaa88fe9e521df793a07"
class="memitem:a0a5a15041fbadaa88fe9e521df793a07">
<td class="memItemLeft">enum class  </td>
<td class="memItemRight"><strong>ChangedProperty</strong> {<br />
  <strong>UseAlternateBackgroundColor</strong> ,
<strong>ShowFramedBackground</strong> ,
<strong>TickMarkStepSize</strong> , <strong>IconName</strong> ,<br />
  <strong>IconSource</strong><br />
}</td>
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
<td colspan="2"><h2 id="header-properties" class="groupheader"><span
id="properties"></span> Properties</h2></td>
</tr>
<tr id="r_af5f7ff64eb28a24830f3e2de3dedfa46"
class="memitem:af5f7ff64eb28a24830f3e2de3dedfa46">
<td class="memItemLeft">QString </td>
<td class="memItemRight"><a href="#af5f7ff64eb28a24830f3e2de3dedfa46"
class="el">iconName</a></td>
</tr>
<tr id="r_a1ff0e16013b7d271ce31898f68b9dca2"
class="memitem:a1ff0e16013b7d271ce31898f68b9dca2">
<td class="memItemLeft">QUrl </td>
<td class="memItemRight"><a href="#a1ff0e16013b7d271ce31898f68b9dca2"
class="el">iconSource</a></td>
</tr>
<tr id="r_ada61bd4b9a45b013353d0e1c39c7a5f8"
class="memitem:ada61bd4b9a45b013353d0e1c39c7a5f8">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#ada61bd4b9a45b013353d0e1c39c7a5f8"
class="el">showFramedBackground</a></td>
</tr>
<tr id="r_a776fd49e2121597c204d2d4c1ec5c9a2"
class="memitem:a776fd49e2121597c204d2d4c1ec5c9a2">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#a776fd49e2121597c204d2d4c1ec5c9a2"
class="el">tickMarkStepSize</a></td>
</tr>
<tr id="r_a888db39c779e7e835334538a0b4bbe39"
class="memitem:a888db39c779e7e835334538a0b4bbe39">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a888db39c779e7e835334538a0b4bbe39"
class="el">useAlternateBackgroundColor</a></td>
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
<tr id="r_ab5d3acab5450cf7deee2f27a5429797c"
class="memitem:ab5d3acab5450cf7deee2f27a5429797c">
<td class="memItemLeft"> </td>
<td class="memItemRight"><a href="#ab5d3acab5450cf7deee2f27a5429797c"
class="el">StyleHints</a> (QObject *parent=nullptr)</td>
</tr>
<tr id="r_a23534bd53ddadf865803d9599e2abfdc"
class="memitem:a23534bd53ddadf865803d9599e2abfdc">
<td class="memItemLeft">QString </td>
<td class="memItemRight"><a href="#a23534bd53ddadf865803d9599e2abfdc"
class="el">iconName</a> () const</td>
</tr>
<tr id="r_ad9e25d0d362258e1201aedaf8328daf3"
class="memitem:ad9e25d0d362258e1201aedaf8328daf3">
<td class="memItemLeft"><span
id="ad9e25d0d362258e1201aedaf8328daf3"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>iconNameChanged</strong> ()</td>
</tr>
<tr id="r_a4720f221f7e566de7ff4c5c82f2909aa"
class="memitem:a4720f221f7e566de7ff4c5c82f2909aa">
<td class="memItemLeft">QUrl </td>
<td class="memItemRight"><a href="#a4720f221f7e566de7ff4c5c82f2909aa"
class="el">iconSource</a> () const</td>
</tr>
<tr id="r_afb885a3c9c1548e2d9a904f98fbd63c1"
class="memitem:afb885a3c9c1548e2d9a904f98fbd63c1">
<td class="memItemLeft"><span
id="afb885a3c9c1548e2d9a904f98fbd63c1"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>iconSourceChanged</strong> ()</td>
</tr>
<tr id="r_aa2821a796a394563f5a8bb4ae361bcea"
class="memitem:aa2821a796a394563f5a8bb4ae361bcea">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#aa2821a796a394563f5a8bb4ae361bcea"
class="el">setIconName</a> (const QString &amp;newIconName)</td>
</tr>
<tr id="r_a4e7a337fd8d99251b61035347db05b98"
class="memitem:a4e7a337fd8d99251b61035347db05b98">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a4e7a337fd8d99251b61035347db05b98"
class="el">setIconSource</a> (const QUrl &amp;newIconSource)</td>
</tr>
<tr id="r_abe77e21bb6b0f6a09939f4956094c8b2"
class="memitem:abe77e21bb6b0f6a09939f4956094c8b2">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#abe77e21bb6b0f6a09939f4956094c8b2"
class="el">setShowFramedBackground</a> (bool
newShowFramedBackground)</td>
</tr>
<tr id="r_a88d70156c1ce4c569ace2e25462a4bbf"
class="memitem:a88d70156c1ce4c569ace2e25462a4bbf">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a88d70156c1ce4c569ace2e25462a4bbf"
class="el">setTickMarkStepSize</a> (int newTickMarkStepSize)</td>
</tr>
<tr id="r_aa1828778eaddfcf41ccbdf7183989f9f"
class="memitem:aa1828778eaddfcf41ccbdf7183989f9f">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#aa1828778eaddfcf41ccbdf7183989f9f"
class="el">setUseAlternateBackgroundColor</a> (bool
newUseAlternateBackgroundColor)</td>
</tr>
<tr id="r_a801e14674c09d966df035e1fcab5a8c0"
class="memitem:a801e14674c09d966df035e1fcab5a8c0">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a801e14674c09d966df035e1fcab5a8c0"
class="el">showFramedBackground</a> () const</td>
</tr>
<tr id="r_a2e6e278eeb0551efcd64c6d426955903"
class="memitem:a2e6e278eeb0551efcd64c6d426955903">
<td class="memItemLeft"><span
id="a2e6e278eeb0551efcd64c6d426955903"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>showFramedBackgroundChanged</strong>
()</td>
</tr>
<tr id="r_addd446f70d2e8656e8c2744c23a22828"
class="memitem:addd446f70d2e8656e8c2744c23a22828">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#addd446f70d2e8656e8c2744c23a22828"
class="el">tickMarkStepSize</a> () const</td>
</tr>
<tr id="r_ab55056cbf14cc60bffb143e3250bcc4d"
class="memitem:ab55056cbf14cc60bffb143e3250bcc4d">
<td class="memItemLeft"><span
id="ab55056cbf14cc60bffb143e3250bcc4d"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>tickMarkStepSizeChanged</strong>
()</td>
</tr>
<tr id="r_a79682ed1d7fcf1e106f412ec37c4808b"
class="memitem:a79682ed1d7fcf1e106f412ec37c4808b">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a79682ed1d7fcf1e106f412ec37c4808b"
class="el">useAlternateBackgroundColor</a> () const</td>
</tr>
<tr id="r_a7ea74f28eacb820025006cbe9cee59f8"
class="memitem:a7ea74f28eacb820025006cbe9cee59f8">
<td class="memItemLeft"><span
id="a7ea74f28eacb820025006cbe9cee59f8"></span> Q_SIGNAL void </td>
<td
class="memItemRight"><strong>useAlternateBackgroundColorChanged</strong>
()</td>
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
<td colspan="2"><h2 id="header-pub-static-methods"
class="groupheader"><span id="pub-static-methods"></span> Static Public
Member Functions</h2></td>
</tr>
<tr id="r_a5de43d753fc0594a195dac093ece5783"
class="memitem:a5de43d753fc0594a195dac093ece5783">
<td class="memItemLeft">static StyleHints * </td>
<td class="memItemRight"><a href="#a5de43d753fc0594a195dac093ece5783"
class="el">qmlAttachedProperties</a> (QObject *object)</td>
</tr>
<tr id="r_a249dfa24635653417e5be5d7af5032a6"
class="memitem:a249dfa24635653417e5be5d7af5032a6">
<td class="memItemLeft">static void </td>
<td class="memItemRight"><a href="#a249dfa24635653417e5be5d7af5032a6"
class="el">setMakeStyleHintsFunction</a> (const std::function&lt;
StyleHints *(QObject *)&gt; &amp;function)</td>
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
<td colspan="2"><h2 id="header-pro-methods" class="groupheader"><span
id="pro-methods"></span> Protected Member Functions</h2></td>
</tr>
<tr id="r_a02b196e3df2451b943e97fa50462e054"
class="memitem:a02b196e3df2451b943e97fa50462e054">
<td class="memItemLeft">virtual void </td>
<td class="memItemRight"><a href="#a02b196e3df2451b943e97fa50462e054"
class="el">propertyChanged</a> (ChangedProperty change)</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

An attached type that contains hints for styles to use.

\qmltype
<a href="classKirigami_1_1Platform_1_1StyleHints.html" class="el"
title="An attached type that contains hints for styles to use.">StyleHints</a>
\inqmlmodule org.kde.kirigami.platform

\nativetype
<a href="classKirigami_1_1Platform_1_1StyleHints.html" class="el"
title="An attached type that contains hints for styles to use.">Kirigami::Platform::StyleHints</a>

The properties of
<a href="classKirigami_1_1Platform_1_1StyleHints.html" class="el"
title="An attached type that contains hints for styles to use.">StyleHints</a>
can be used by QtQuick styles to adjust how certain things look.
Generally these properties are used to supplement the QtQuick Controls
APIs is some way.

\inheaderfile Kirigami/Platform/StyleHints \inmodule KirigamiPlatform

A class providing an attached property to set hints for styles to use.

This is mostly a class for QtQuick API. However, if you need to trigger
specific behaviour in a custom style, you can call
<a href="#a249dfa24635653417e5be5d7af5032a6"
class="el">setMakeStyleHintsFunction()</a> with a custom factory
function to create a custom subclass of this class. The subclass can
then respond to property changes of instances of this class.

Definition at line
<a href="stylehints_8h_source.html#l00046" class="el">46</a> of file
<a href="stylehints_8h_source.html" class="el">stylehints.h</a>.

</div>

<span id="doc-enum-members"></span>

## Member Enumeration Documentation

<span id="a0a5a15041fbadaa88fe9e521df793a07"></span>

## <span class="permalink">[◆ ](#a0a5a15041fbadaa88fe9e521df793a07)</span>ChangedProperty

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
<td class="memname">enum class
Kirigami::Platform::StyleHints::ChangedProperty</td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel strong">strong</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Definition at line
<a href="stylehints_8h_source.html#l00054" class="el">54</a> of file
<a href="stylehints_8h_source.html" class="el">stylehints.h</a>.

</div>

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="af5f7ff64eb28a24830f3e2de3dedfa46"></span>

## <span class="permalink">[◆ ](#af5f7ff64eb28a24830f3e2de3dedfa46)</span>iconName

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
<td class="memname">QString
Kirigami::Platform::StyleHints::iconName</td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel read">read</span><span
class="mlabel write">write</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

\qmlproperty string <a href="#af5f7ff64eb28a24830f3e2de3dedfa46"
class="el">StyleHints::iconName</a>

An icon theme name for an icon.

To be used for controls that lack their own icon property, such as
ComboBox.

Definition at line
<a href="stylehints_8h_source.html#l00109" class="el">109</a> of file
<a href="stylehints_8h_source.html" class="el">stylehints.h</a>.

</div>

</div>

<span id="a1ff0e16013b7d271ce31898f68b9dca2"></span>

## <span class="permalink">[◆ ](#a1ff0e16013b7d271ce31898f68b9dca2)</span>iconSource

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
<td class="memname">QUrl Kirigami::Platform::StyleHints::iconSource</td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel read">read</span><span
class="mlabel write">write</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

\qmlproperty url <a href="#a1ff0e16013b7d271ce31898f68b9dca2"
class="el">StyleHints::iconSource</a>

An icon source URL for an icon.

To be used for controls that lack their own icon property, such as
ComboBox.

Definition at line
<a href="stylehints_8h_source.html#l00122" class="el">122</a> of file
<a href="stylehints_8h_source.html" class="el">stylehints.h</a>.

</div>

</div>

<span id="ada61bd4b9a45b013353d0e1c39c7a5f8"></span>

## <span class="permalink">[◆ ](#ada61bd4b9a45b013353d0e1c39c7a5f8)</span>showFramedBackground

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
<td class="memname">bool
Kirigami::Platform::StyleHints::showFramedBackground</td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel read">read</span><span
class="mlabel write">write</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

\qmlproperty bool <a href="#ada61bd4b9a45b013353d0e1c39c7a5f8"
class="el">StyleHints::showFramedBackground</a>

Should the background use a framed rather than a plain style.

Primarily intended for ScrollViews to indicate that the ScrollView
should draw a frame.

Definition at line
<a href="stylehints_8h_source.html#l00083" class="el">83</a> of file
<a href="stylehints_8h_source.html" class="el">stylehints.h</a>.

</div>

</div>

<span id="a776fd49e2121597c204d2d4c1ec5c9a2"></span>

## <span class="permalink">[◆ ](#a776fd49e2121597c204d2d4c1ec5c9a2)</span>tickMarkStepSize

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
Kirigami::Platform::StyleHints::tickMarkStepSize</td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel read">read</span><span
class="mlabel write">write</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

\qmlproperty int <a href="#a776fd49e2121597c204d2d4c1ec5c9a2"
class="el">StyleHints::tickMarkStepSize</a>

The step size to show tick marks at.

A step size of 0 or less results in no tick marks being shown. This is
mainly intended to be used by sliders.

Definition at line
<a href="stylehints_8h_source.html#l00096" class="el">96</a> of file
<a href="stylehints_8h_source.html" class="el">stylehints.h</a>.

</div>

</div>

<span id="a888db39c779e7e835334538a0b4bbe39"></span>

## <span class="permalink">[◆ ](#a888db39c779e7e835334538a0b4bbe39)</span>useAlternateBackgroundColor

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
<td class="memname">bool
Kirigami::Platform::StyleHints::useAlternateBackgroundColor</td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel read">read</span><span
class="mlabel write">write</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

\qmlproperty bool <a href="#a888db39c779e7e835334538a0b4bbe39"
class="el">StyleHints::useAlternateBackgroundColor</a>

Should the background color use an alternating colors style.

Definition at line
<a href="stylehints_8h_source.html#l00070" class="el">70</a> of file
<a href="stylehints_8h_source.html" class="el">stylehints.h</a>.

</div>

</div>

<span id="doc-constructors"></span>

## Constructor & Destructor Documentation

<span id="ab5d3acab5450cf7deee2f27a5429797c"></span>

## <span class="permalink">[◆ ](#ab5d3acab5450cf7deee2f27a5429797c)</span>StyleHints()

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
<td class="memname">Kirigami::Platform::StyleHints::StyleHints</td>
<td>(</td>
<td class="paramtype">QObject *</td>
<td class="paramname"><span
class="paramname"><em>parent</em></span><span class="paramdefsep"> =
</span><span class="paramdefval">nullptr</span></td>
<td>)</td>
<td></td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel explicit">explicit</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Definition at line
<a href="stylehints_8cpp_source.html#l00029" class="el">29</a> of file
<a href="stylehints_8cpp_source.html" class="el">stylehints.cpp</a>.

</div>

</div>

<span id="ad99f87f5a0fecaa911643b633eb0bc4a"></span>

## <span class="permalink">[◆ ](#ad99f87f5a0fecaa911643b633eb0bc4a)</span>~StyleHints()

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
<td class="memname">Kirigami::Platform::StyleHints::~StyleHints</td>
<td>(</td>
<td class="paramname"><span class="paramname"><em></em></span></td>
<td>)</td>
<td></td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel override">override</span><span
class="mlabel noexcept">noexcept</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Definition at line
<a href="stylehints_8cpp_source.html#l00035" class="el">35</a> of file
<a href="stylehints_8cpp_source.html" class="el">stylehints.cpp</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a23534bd53ddadf865803d9599e2abfdc"></span>

## <span class="permalink">[◆ ](#a23534bd53ddadf865803d9599e2abfdc)</span>iconName()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QString Kirigami::Platform::StyleHints::iconName | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="stylehints_8cpp_source.html#l00087" class="el">87</a> of file
<a href="stylehints_8cpp_source.html" class="el">stylehints.cpp</a>.

</div>

</div>

<span id="a4720f221f7e566de7ff4c5c82f2909aa"></span>

## <span class="permalink">[◆ ](#a4720f221f7e566de7ff4c5c82f2909aa)</span>iconSource()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QUrl Kirigami::Platform::StyleHints::iconSource | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="stylehints_8cpp_source.html#l00103" class="el">103</a> of file
<a href="stylehints_8cpp_source.html" class="el">stylehints.cpp</a>.

</div>

</div>

<span id="a02b196e3df2451b943e97fa50462e054"></span>

## <span class="permalink">[◆ ](#a02b196e3df2451b943e97fa50462e054)</span>propertyChanged()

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
<td class="memname">void
Kirigami::Platform::StyleHints::propertyChanged</td>
<td>(</td>
<td class="paramtype">ChangedProperty</td>
<td class="paramname"><span
class="paramname"><em>change</em></span></td>
<td>)</td>
<td></td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel protected">protected</span><span
class="mlabel virtual">virtual</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Helper function to notify subclasses of a property change.

Reimplement this in a subclass to handle a change to one of the
properties, without the overhead of making separate signal connections
for each property.

Definition at line
<a href="stylehints_8cpp_source.html#l00132" class="el">132</a> of file
<a href="stylehints_8cpp_source.html" class="el">stylehints.cpp</a>.

</div>

</div>

<span id="a5de43d753fc0594a195dac093ece5783"></span>

## <span class="permalink">[◆ ](#a5de43d753fc0594a195dac093ece5783)</span>qmlAttachedProperties()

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
<td class="memname">StyleHints *
Kirigami::Platform::StyleHints::qmlAttachedProperties</td>
<td>(</td>
<td class="paramtype">QObject *</td>
<td class="paramname"><span
class="paramname"><em>object</em></span></td>
<td>)</td>
<td></td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel static">static</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Definition at line
<a href="stylehints_8cpp_source.html#l00118" class="el">118</a> of file
<a href="stylehints_8cpp_source.html" class="el">stylehints.cpp</a>.

</div>

</div>

<span id="aa2821a796a394563f5a8bb4ae361bcea"></span>

## <span class="permalink">[◆ ](#aa2821a796a394563f5a8bb4ae361bcea)</span>setIconName()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::StyleHints::setIconName | ( | const QString & | <span class="paramname">*newIconName*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="stylehints_8cpp_source.html#l00092" class="el">92</a> of file
<a href="stylehints_8cpp_source.html" class="el">stylehints.cpp</a>.

</div>

</div>

<span id="a4e7a337fd8d99251b61035347db05b98"></span>

## <span class="permalink">[◆ ](#a4e7a337fd8d99251b61035347db05b98)</span>setIconSource()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::StyleHints::setIconSource | ( | const QUrl & | <span class="paramname">*newIconSource*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="stylehints_8cpp_source.html#l00108" class="el">108</a> of file
<a href="stylehints_8cpp_source.html" class="el">stylehints.cpp</a>.

</div>

</div>

<span id="a249dfa24635653417e5be5d7af5032a6"></span>

## <span class="permalink">[◆ ](#a249dfa24635653417e5be5d7af5032a6)</span>setMakeStyleHintsFunction()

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
<td class="memname">void
Kirigami::Platform::StyleHints::setMakeStyleHintsFunction</td>
<td>(</td>
<td class="paramtype">const std::function&lt; StyleHints *(QObject
*)&gt; &amp;</td>
<td class="paramname"><span
class="paramname"><em>function</em></span></td>
<td>)</td>
<td></td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel static">static</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Set a different function to be used by qmlAttachedProperties() to create
a <a href="classKirigami_1_1Platform_1_1StyleHints.html" class="el"
title="An attached type that contains hints for styles to use.">StyleHints</a>
instance.

This is provided to allow different platform plugins to provide their
own <a href="classKirigami_1_1Platform_1_1StyleHints.html" class="el"
title="An attached type that contains hints for styles to use.">StyleHints</a>
subclass.

Definition at line
<a href="stylehints_8cpp_source.html#l00127" class="el">127</a> of file
<a href="stylehints_8cpp_source.html" class="el">stylehints.cpp</a>.

</div>

</div>

<span id="abe77e21bb6b0f6a09939f4956094c8b2"></span>

## <span class="permalink">[◆ ](#abe77e21bb6b0f6a09939f4956094c8b2)</span>setShowFramedBackground()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::StyleHints::setShowFramedBackground | ( | bool | <span class="paramname">*newShowFramedBackground*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="stylehints_8cpp_source.html#l00060" class="el">60</a> of file
<a href="stylehints_8cpp_source.html" class="el">stylehints.cpp</a>.

</div>

</div>

<span id="a88d70156c1ce4c569ace2e25462a4bbf"></span>

## <span class="permalink">[◆ ](#a88d70156c1ce4c569ace2e25462a4bbf)</span>setTickMarkStepSize()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::StyleHints::setTickMarkStepSize | ( | int | <span class="paramname">*newTickMarkStepSize*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="stylehints_8cpp_source.html#l00076" class="el">76</a> of file
<a href="stylehints_8cpp_source.html" class="el">stylehints.cpp</a>.

</div>

</div>

<span id="aa1828778eaddfcf41ccbdf7183989f9f"></span>

## <span class="permalink">[◆ ](#aa1828778eaddfcf41ccbdf7183989f9f)</span>setUseAlternateBackgroundColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::StyleHints::setUseAlternateBackgroundColor | ( | bool | <span class="paramname">*newUseAlternateBackgroundColor*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="stylehints_8cpp_source.html#l00044" class="el">44</a> of file
<a href="stylehints_8cpp_source.html" class="el">stylehints.cpp</a>.

</div>

</div>

<span id="a801e14674c09d966df035e1fcab5a8c0"></span>

## <span class="permalink">[◆ ](#a801e14674c09d966df035e1fcab5a8c0)</span>showFramedBackground()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool Kirigami::Platform::StyleHints::showFramedBackground | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="stylehints_8cpp_source.html#l00055" class="el">55</a> of file
<a href="stylehints_8cpp_source.html" class="el">stylehints.cpp</a>.

</div>

</div>

<span id="addd446f70d2e8656e8c2744c23a22828"></span>

## <span class="permalink">[◆ ](#addd446f70d2e8656e8c2744c23a22828)</span>tickMarkStepSize()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| int Kirigami::Platform::StyleHints::tickMarkStepSize | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="stylehints_8cpp_source.html#l00071" class="el">71</a> of file
<a href="stylehints_8cpp_source.html" class="el">stylehints.cpp</a>.

</div>

</div>

<span id="a79682ed1d7fcf1e106f412ec37c4808b"></span>

## <span class="permalink">[◆ ](#a79682ed1d7fcf1e106f412ec37c4808b)</span>useAlternateBackgroundColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool Kirigami::Platform::StyleHints::useAlternateBackgroundColor | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="stylehints_8cpp_source.html#l00039" class="el">39</a> of file
<a href="stylehints_8cpp_source.html" class="el">stylehints.cpp</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="stylehints_8h_source.html" class="el">stylehints.h</a>
- <a href="stylehints_8cpp_source.html" class="el">stylehints.cpp</a>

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
