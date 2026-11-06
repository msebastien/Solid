<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# Kirigami::Platform::InputMethod

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=InputMethod)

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

Kirigami::Platform::InputMethod Class Reference

</div>

</div>

</div>

<div class="contents">

`#include <`<a href="inputmethod_8h_source.html"
class="el"><code>inputmethod.h</code></a>`>`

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
<tr id="r_ac9ad91a34cda7ef3073c273e6f41f911"
class="memitem:ac9ad91a34cda7ef3073c273e6f41f911">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#ac9ad91a34cda7ef3073c273e6f41f911"
class="el">active</a></td>
</tr>
<tr id="r_a27318b6f6fcc0cb6305e1c409ceb5e67"
class="memitem:a27318b6f6fcc0cb6305e1c409ceb5e67">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a27318b6f6fcc0cb6305e1c409ceb5e67"
class="el">available</a></td>
</tr>
<tr id="r_a22de81eea8b264c1e6d02a8aa8dbeaf8"
class="memitem:a22de81eea8b264c1e6d02a8aa8dbeaf8">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a22de81eea8b264c1e6d02a8aa8dbeaf8"
class="el">enabled</a></td>
</tr>
<tr id="r_aad9c0ce3c7e1bae2077fa1f8c709ab9b"
class="memitem:aad9c0ce3c7e1bae2077fa1f8c709ab9b">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#aad9c0ce3c7e1bae2077fa1f8c709ab9b"
class="el">visible</a></td>
</tr>
<tr id="r_aeeeb32f2cdcf57cd94b1a6d891aa0536"
class="memitem:aeeeb32f2cdcf57cd94b1a6d891aa0536">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#aeeeb32f2cdcf57cd94b1a6d891aa0536"
class="el">willShowOnActive</a></td>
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
<tr id="r_afdd3b922751129ea9c423944adf50a62"
class="memitem:afdd3b922751129ea9c423944adf50a62">
<td class="memItemLeft"> </td>
<td class="memItemRight"><a href="#afdd3b922751129ea9c423944adf50a62"
class="el">InputMethod</a> (QObject *parent=nullptr)</td>
</tr>
<tr id="r_aa8c7cc33ab0d77733ae465b490e36ed2"
class="memitem:aa8c7cc33ab0d77733ae465b490e36ed2">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#aa8c7cc33ab0d77733ae465b490e36ed2"
class="el">active</a> () const</td>
</tr>
<tr id="r_ad564d418f94eb6af93b7dee92c974d3e"
class="memitem:ad564d418f94eb6af93b7dee92c974d3e">
<td class="memItemLeft"><span
id="ad564d418f94eb6af93b7dee92c974d3e"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>activeChanged</strong> ()</td>
</tr>
<tr id="r_a7c9aac6d909fbf49ee6a72ea1630d00a"
class="memitem:a7c9aac6d909fbf49ee6a72ea1630d00a">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a7c9aac6d909fbf49ee6a72ea1630d00a"
class="el">available</a> () const</td>
</tr>
<tr id="r_a5a589e1f168be03c23a139579e961b8d"
class="memitem:a5a589e1f168be03c23a139579e961b8d">
<td class="memItemLeft"><span
id="a5a589e1f168be03c23a139579e961b8d"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>availableChanged</strong> ()</td>
</tr>
<tr id="r_a17197aefd2e951c1a63c3c2e669e9f14"
class="memitem:a17197aefd2e951c1a63c3c2e669e9f14">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a17197aefd2e951c1a63c3c2e669e9f14"
class="el">enabled</a> () const</td>
</tr>
<tr id="r_afbb33ac6e334b87c29b94fbae38d3311"
class="memitem:afbb33ac6e334b87c29b94fbae38d3311">
<td class="memItemLeft"><span
id="afbb33ac6e334b87c29b94fbae38d3311"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>enabledChanged</strong> ()</td>
</tr>
<tr id="r_a30f94d16628a4ac1b7e1e599c07a9780"
class="memitem:a30f94d16628a4ac1b7e1e599c07a9780">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a30f94d16628a4ac1b7e1e599c07a9780"
class="el">visible</a> () const</td>
</tr>
<tr id="r_a950e92d515b064fe7f22aad52abcfa46"
class="memitem:a950e92d515b064fe7f22aad52abcfa46">
<td class="memItemLeft"><span
id="a950e92d515b064fe7f22aad52abcfa46"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>visibleChanged</strong> ()</td>
</tr>
<tr id="r_ad1ea3b6172129078d482dc713731fe68"
class="memitem:ad1ea3b6172129078d482dc713731fe68">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#ad1ea3b6172129078d482dc713731fe68"
class="el">willShowOnActive</a> () const</td>
</tr>
<tr id="r_a532fd41ff0e951779d4408cfc1a6e661"
class="memitem:a532fd41ff0e951779d4408cfc1a6e661">
<td class="memItemLeft"><span
id="a532fd41ff0e951779d4408cfc1a6e661"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>willShowOnActiveChanged</strong>
()</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

This exposes information about the current used input method.

\qmlsingletontype
<a href="classKirigami_1_1Platform_1_1InputMethod.html" class="el"
title="This exposes information about the current used input method.">InputMethod</a>
\inqmlmodule org.kde.kirigami.platform

Definition at line
<a href="inputmethod_8h_source.html#l00028" class="el">28</a> of file
<a href="inputmethod_8h_source.html" class="el">inputmethod.h</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="ac9ad91a34cda7ef3073c273e6f41f911"></span>

## <span class="permalink">[◆ ](#ac9ad91a34cda7ef3073c273e6f41f911)</span>active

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
<td class="memname">bool Kirigami::Platform::InputMethod::active</td>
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

\qmlproperty bool <a href="#ac9ad91a34cda7ef3073c273e6f41f911"
class="el">InputMethod::active</a>

\readonly

Is the current input method active?

What active means depends on the type of input method. In case of a
virtual keyboard for example, it would mean the virtual keyboard is
visible.

Definition at line
<a href="inputmethod_8h_source.html#l00077" class="el">77</a> of file
<a href="inputmethod_8h_source.html" class="el">inputmethod.h</a>.

</div>

</div>

<span id="a27318b6f6fcc0cb6305e1c409ceb5e67"></span>

## <span class="permalink">[◆ ](#a27318b6f6fcc0cb6305e1c409ceb5e67)</span>available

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
<td class="memname">bool Kirigami::Platform::InputMethod::available</td>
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

\qmlproperty bool <a href="#a27318b6f6fcc0cb6305e1c409ceb5e67"
class="el">InputMethod::available</a>

\readonly

Is an input method available?

This will be true if there is an input method available. When it is
false it means there's no special input method configured and input
happens directly through keyboard events.

Definition at line
<a href="inputmethod_8h_source.html#l00049" class="el">49</a> of file
<a href="inputmethod_8h_source.html" class="el">inputmethod.h</a>.

</div>

</div>

<span id="a22de81eea8b264c1e6d02a8aa8dbeaf8"></span>

## <span class="permalink">[◆ ](#a22de81eea8b264c1e6d02a8aa8dbeaf8)</span>enabled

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
<td class="memname">bool Kirigami::Platform::InputMethod::enabled</td>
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

\qmlproperty bool <a href="#a22de81eea8b264c1e6d02a8aa8dbeaf8"
class="el">InputMethod::enabled</a>

\readonly

Is the current input method enabled?

If this is false, that means the input method is available but not in
use.

Definition at line
<a href="inputmethod_8h_source.html#l00062" class="el">62</a> of file
<a href="inputmethod_8h_source.html" class="el">inputmethod.h</a>.

</div>

</div>

<span id="aad9c0ce3c7e1bae2077fa1f8c709ab9b"></span>

## <span class="permalink">[◆ ](#aad9c0ce3c7e1bae2077fa1f8c709ab9b)</span>visible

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
<td class="memname">bool Kirigami::Platform::InputMethod::visible</td>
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

\qmlproperty bool <a href="#aad9c0ce3c7e1bae2077fa1f8c709ab9b"
class="el">InputMethod::visible</a>

\readonly

Is the current input method visible?

For some input methods this will match active however for others this
may differ.

Definition at line
<a href="inputmethod_8h_source.html#l00091" class="el">91</a> of file
<a href="inputmethod_8h_source.html" class="el">inputmethod.h</a>.

</div>

</div>

<span id="aeeeb32f2cdcf57cd94b1a6d891aa0536"></span>

## <span class="permalink">[◆ ](#aeeeb32f2cdcf57cd94b1a6d891aa0536)</span>willShowOnActive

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
Kirigami::Platform::InputMethod::willShowOnActive</td>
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

\qmlproperty bool <a href="#aeeeb32f2cdcf57cd94b1a6d891aa0536"
class="el">InputMethod::willShowOnActive</a>

\readonly

Will the input method be shown when a text input field gains focus?

This is intended to be used to decide whether to give an input field
default focus. For certain input methods, like virtual keyboards, it may
not be desirable to show it by default. For example, having a search
field focused on application startup may cause the virtual keyboard to
show, greatly reducing the available application space.

Definition at line
<a href="inputmethod_8h_source.html#l00108" class="el">108</a> of file
<a href="inputmethod_8h_source.html" class="el">inputmethod.h</a>.

</div>

</div>

<span id="doc-constructors"></span>

## Constructor & Destructor Documentation

<span id="afdd3b922751129ea9c423944adf50a62"></span>

## <span class="permalink">[◆ ](#afdd3b922751129ea9c423944adf50a62)</span>InputMethod()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| Kirigami::Platform::InputMethod::InputMethod | ( | QObject \* | <span class="paramname">*parent*</span><span class="paramdefsep"> = </span><span class="paramdefval">nullptr</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="inputmethod_8cpp_source.html#l00025" class="el">25</a> of file
<a href="inputmethod_8cpp_source.html" class="el">inputmethod.cpp</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="aa8c7cc33ab0d77733ae465b490e36ed2"></span>

## <span class="permalink">[◆ ](#aa8c7cc33ab0d77733ae465b490e36ed2)</span>active()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool Kirigami::Platform::InputMethod::active | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="inputmethod_8cpp_source.html#l00073" class="el">73</a> of file
<a href="inputmethod_8cpp_source.html" class="el">inputmethod.cpp</a>.

</div>

</div>

<span id="a7c9aac6d909fbf49ee6a72ea1630d00a"></span>

## <span class="permalink">[◆ ](#a7c9aac6d909fbf49ee6a72ea1630d00a)</span>available()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool Kirigami::Platform::InputMethod::available | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="inputmethod_8cpp_source.html#l00063" class="el">63</a> of file
<a href="inputmethod_8cpp_source.html" class="el">inputmethod.cpp</a>.

</div>

</div>

<span id="a17197aefd2e951c1a63c3c2e669e9f14"></span>

## <span class="permalink">[◆ ](#a17197aefd2e951c1a63c3c2e669e9f14)</span>enabled()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool Kirigami::Platform::InputMethod::enabled | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="inputmethod_8cpp_source.html#l00068" class="el">68</a> of file
<a href="inputmethod_8cpp_source.html" class="el">inputmethod.cpp</a>.

</div>

</div>

<span id="a30f94d16628a4ac1b7e1e599c07a9780"></span>

## <span class="permalink">[◆ ](#a30f94d16628a4ac1b7e1e599c07a9780)</span>visible()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool Kirigami::Platform::InputMethod::visible | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="inputmethod_8cpp_source.html#l00078" class="el">78</a> of file
<a href="inputmethod_8cpp_source.html" class="el">inputmethod.cpp</a>.

</div>

</div>

<span id="ad1ea3b6172129078d482dc713731fe68"></span>

## <span class="permalink">[◆ ](#ad1ea3b6172129078d482dc713731fe68)</span>willShowOnActive()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool Kirigami::Platform::InputMethod::willShowOnActive | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="inputmethod_8cpp_source.html#l00083" class="el">83</a> of file
<a href="inputmethod_8cpp_source.html" class="el">inputmethod.cpp</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="inputmethod_8h_source.html" class="el">inputmethod.h</a>
- <a href="inputmethod_8cpp_source.html" class="el">inputmethod.cpp</a>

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
