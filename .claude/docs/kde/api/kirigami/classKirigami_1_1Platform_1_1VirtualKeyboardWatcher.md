<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# Kirigami::Platform::VirtualKeyboardWatcher

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=VirtualKeyboardWatcher)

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

Kirigami::Platform::VirtualKeyboardWatcher Class Reference

</div>

</div>

</div>

<div class="contents">

`#include <`<a href="virtualkeyboardwatcher_8h_source.html"
class="el"><code>virtualkeyboardwatcher.h</code></a>`>`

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
<tr id="r_af5e69d368e87a7f26977619aaa4dcdb9"
class="memitem:af5e69d368e87a7f26977619aaa4dcdb9">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#af5e69d368e87a7f26977619aaa4dcdb9"
class="el">active</a></td>
</tr>
<tr id="r_a701b5b8b0eafa2b0af25025bc765507b"
class="memitem:a701b5b8b0eafa2b0af25025bc765507b">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a701b5b8b0eafa2b0af25025bc765507b"
class="el">available</a></td>
</tr>
<tr id="r_aaec2369f8a71bd687cf7e0e633308fb6"
class="memitem:aaec2369f8a71bd687cf7e0e633308fb6">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#aaec2369f8a71bd687cf7e0e633308fb6"
class="el">enabled</a></td>
</tr>
<tr id="r_a9ac1964b758781b8b389e31d3ab02897"
class="memitem:a9ac1964b758781b8b389e31d3ab02897">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a9ac1964b758781b8b389e31d3ab02897"
class="el">visible</a></td>
</tr>
<tr id="r_abdaec570e033de354bf2d169b709e8a6"
class="memitem:abdaec570e033de354bf2d169b709e8a6">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#abdaec570e033de354bf2d169b709e8a6"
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
<tr id="r_aca2af8231ab437fe12414c6a46f99a5f"
class="memitem:aca2af8231ab437fe12414c6a46f99a5f">
<td class="memItemLeft"> </td>
<td class="memItemRight"><a href="#aca2af8231ab437fe12414c6a46f99a5f"
class="el">VirtualKeyboardWatcher</a> (QObject *parent=nullptr)</td>
</tr>
<tr id="r_aa0bbb4f1182271f7f3841fbe442b9444"
class="memitem:aa0bbb4f1182271f7f3841fbe442b9444">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#aa0bbb4f1182271f7f3841fbe442b9444"
class="el">active</a> () const</td>
</tr>
<tr id="r_a32dd52c44799fc327ae762d75113aad9"
class="memitem:a32dd52c44799fc327ae762d75113aad9">
<td class="memItemLeft"><span
id="a32dd52c44799fc327ae762d75113aad9"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>activeChanged</strong> ()</td>
</tr>
<tr id="r_a9ee697f9abe1f06e39378db9507c22b3"
class="memitem:a9ee697f9abe1f06e39378db9507c22b3">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a9ee697f9abe1f06e39378db9507c22b3"
class="el">available</a> () const</td>
</tr>
<tr id="r_adcb9c2dc57164b40718c6e6f07466938"
class="memitem:adcb9c2dc57164b40718c6e6f07466938">
<td class="memItemLeft"><span
id="adcb9c2dc57164b40718c6e6f07466938"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>availableChanged</strong> ()</td>
</tr>
<tr id="r_a89532d026776c8b27b586959da8e8a9e"
class="memitem:a89532d026776c8b27b586959da8e8a9e">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a89532d026776c8b27b586959da8e8a9e"
class="el">enabled</a> () const</td>
</tr>
<tr id="r_a70cc013aa7c50bcb898ac4601aa05f1d"
class="memitem:a70cc013aa7c50bcb898ac4601aa05f1d">
<td class="memItemLeft"><span
id="a70cc013aa7c50bcb898ac4601aa05f1d"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>enabledChanged</strong> ()</td>
</tr>
<tr id="r_acd0b2369673ab005816d00bc007f26d6"
class="memitem:acd0b2369673ab005816d00bc007f26d6">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#acd0b2369673ab005816d00bc007f26d6"
class="el">visible</a> () const</td>
</tr>
<tr id="r_a005f9da894a424819466169adf7b1d17"
class="memitem:a005f9da894a424819466169adf7b1d17">
<td class="memItemLeft"><span
id="a005f9da894a424819466169adf7b1d17"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>visibleChanged</strong> ()</td>
</tr>
<tr id="r_a000d8c11492231eb0215bc668d2384ae"
class="memitem:a000d8c11492231eb0215bc668d2384ae">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a000d8c11492231eb0215bc668d2384ae"
class="el">willShowOnActive</a> () const</td>
</tr>
<tr id="r_a802a20798da5a8d72610e268802e0c02"
class="memitem:a802a20798da5a8d72610e268802e0c02">
<td class="memItemLeft"><span
id="a802a20798da5a8d72610e268802e0c02"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>willShowOnActiveChanged</strong>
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
<tr id="r_ad6288857cb1be94610f54b4bba48eb97"
class="memitem:ad6288857cb1be94610f54b4bba48eb97">
<td class="memItemLeft">static VirtualKeyboardWatcher * </td>
<td class="memItemRight"><a href="#ad6288857cb1be94610f54b4bba48eb97"
class="el">self</a> ()</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

This class reports on the status of KWin's VirtualKeyboard DBus
interface.

\inmodule KirigamiPlatform \inheaderfile
Kirigami/Platform/VirtualKeyboardWatcher

Since  
5.91

Definition at line
<a href="virtualkeyboardwatcher_8h_source.html#l00030" class="el">30</a>
of file <a href="virtualkeyboardwatcher_8h_source.html"
class="el">virtualkeyboardwatcher.h</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="af5e69d368e87a7f26977619aaa4dcdb9"></span>

## <span class="permalink">[◆ ](#af5e69d368e87a7f26977619aaa4dcdb9)</span>active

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
Kirigami::Platform::VirtualKeyboardWatcher::active</td>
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
<a href="virtualkeyboardwatcher_8h_source.html#l00055" class="el">55</a>
of file <a href="virtualkeyboardwatcher_8h_source.html"
class="el">virtualkeyboardwatcher.h</a>.

</div>

</div>

<span id="a701b5b8b0eafa2b0af25025bc765507b"></span>

## <span class="permalink">[◆ ](#a701b5b8b0eafa2b0af25025bc765507b)</span>available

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
Kirigami::Platform::VirtualKeyboardWatcher::available</td>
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
<a href="virtualkeyboardwatcher_8h_source.html#l00041" class="el">41</a>
of file <a href="virtualkeyboardwatcher_8h_source.html"
class="el">virtualkeyboardwatcher.h</a>.

</div>

</div>

<span id="aaec2369f8a71bd687cf7e0e633308fb6"></span>

## <span class="permalink">[◆ ](#aaec2369f8a71bd687cf7e0e633308fb6)</span>enabled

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
Kirigami::Platform::VirtualKeyboardWatcher::enabled</td>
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
<a href="virtualkeyboardwatcher_8h_source.html#l00048" class="el">48</a>
of file <a href="virtualkeyboardwatcher_8h_source.html"
class="el">virtualkeyboardwatcher.h</a>.

</div>

</div>

<span id="a9ac1964b758781b8b389e31d3ab02897"></span>

## <span class="permalink">[◆ ](#a9ac1964b758781b8b389e31d3ab02897)</span>visible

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
Kirigami::Platform::VirtualKeyboardWatcher::visible</td>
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
<a href="virtualkeyboardwatcher_8h_source.html#l00062" class="el">62</a>
of file <a href="virtualkeyboardwatcher_8h_source.html"
class="el">virtualkeyboardwatcher.h</a>.

</div>

</div>

<span id="abdaec570e033de354bf2d169b709e8a6"></span>

## <span class="permalink">[◆ ](#abdaec570e033de354bf2d169b709e8a6)</span>willShowOnActive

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
Kirigami::Platform::VirtualKeyboardWatcher::willShowOnActive</td>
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
<a href="virtualkeyboardwatcher_8h_source.html#l00069" class="el">69</a>
of file <a href="virtualkeyboardwatcher_8h_source.html"
class="el">virtualkeyboardwatcher.h</a>.

</div>

</div>

<span id="doc-constructors"></span>

## Constructor & Destructor Documentation

<span id="aca2af8231ab437fe12414c6a46f99a5f"></span>

## <span class="permalink">[◆ ](#aca2af8231ab437fe12414c6a46f99a5f)</span>VirtualKeyboardWatcher()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| Kirigami::Platform::VirtualKeyboardWatcher::VirtualKeyboardWatcher | ( | QObject \* | <span class="paramname">*parent*</span><span class="paramdefsep"> = </span><span class="paramdefval">nullptr</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="virtualkeyboardwatcher_8cpp_source.html#l00095"
class="el">95</a> of file
<a href="virtualkeyboardwatcher_8cpp_source.html"
class="el">virtualkeyboardwatcher.cpp</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="aa0bbb4f1182271f7f3841fbe442b9444"></span>

## <span class="permalink">[◆ ](#aa0bbb4f1182271f7f3841fbe442b9444)</span>active()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool Kirigami::Platform::VirtualKeyboardWatcher::active | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="virtualkeyboardwatcher_8cpp_source.html#l00113"
class="el">113</a> of file
<a href="virtualkeyboardwatcher_8cpp_source.html"
class="el">virtualkeyboardwatcher.cpp</a>.

</div>

</div>

<span id="a9ee697f9abe1f06e39378db9507c22b3"></span>

## <span class="permalink">[◆ ](#a9ee697f9abe1f06e39378db9507c22b3)</span>available()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool Kirigami::Platform::VirtualKeyboardWatcher::available | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="virtualkeyboardwatcher_8cpp_source.html#l00103"
class="el">103</a> of file
<a href="virtualkeyboardwatcher_8cpp_source.html"
class="el">virtualkeyboardwatcher.cpp</a>.

</div>

</div>

<span id="a89532d026776c8b27b586959da8e8a9e"></span>

## <span class="permalink">[◆ ](#a89532d026776c8b27b586959da8e8a9e)</span>enabled()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool Kirigami::Platform::VirtualKeyboardWatcher::enabled | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="virtualkeyboardwatcher_8cpp_source.html#l00108"
class="el">108</a> of file
<a href="virtualkeyboardwatcher_8cpp_source.html"
class="el">virtualkeyboardwatcher.cpp</a>.

</div>

</div>

<span id="ad6288857cb1be94610f54b4bba48eb97"></span>

## <span class="permalink">[◆ ](#ad6288857cb1be94610f54b4bba48eb97)</span>self()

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
<td class="memname">VirtualKeyboardWatcher *
Kirigami::Platform::VirtualKeyboardWatcher::self</td>
<td>(</td>
<td class="paramname"><span class="paramname"><em></em></span></td>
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
<a href="virtualkeyboardwatcher_8cpp_source.html#l00131"
class="el">131</a> of file
<a href="virtualkeyboardwatcher_8cpp_source.html"
class="el">virtualkeyboardwatcher.cpp</a>.

</div>

</div>

<span id="acd0b2369673ab005816d00bc007f26d6"></span>

## <span class="permalink">[◆ ](#acd0b2369673ab005816d00bc007f26d6)</span>visible()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool Kirigami::Platform::VirtualKeyboardWatcher::visible | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="virtualkeyboardwatcher_8cpp_source.html#l00118"
class="el">118</a> of file
<a href="virtualkeyboardwatcher_8cpp_source.html"
class="el">virtualkeyboardwatcher.cpp</a>.

</div>

</div>

<span id="a000d8c11492231eb0215bc668d2384ae"></span>

## <span class="permalink">[◆ ](#a000d8c11492231eb0215bc668d2384ae)</span>willShowOnActive()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool Kirigami::Platform::VirtualKeyboardWatcher::willShowOnActive | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="virtualkeyboardwatcher_8cpp_source.html#l00123"
class="el">123</a> of file
<a href="virtualkeyboardwatcher_8cpp_source.html"
class="el">virtualkeyboardwatcher.cpp</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="virtualkeyboardwatcher_8h_source.html"
  class="el">virtualkeyboardwatcher.h</a>
- <a href="virtualkeyboardwatcher_8cpp_source.html"
  class="el">virtualkeyboardwatcher.cpp</a>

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
