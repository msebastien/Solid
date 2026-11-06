<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# ColorUtils

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=ColorUtils)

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

ColorUtils Class Reference

</div>

</div>

</div>

<div class="contents">

`#include <`<a href="colorutils_8h_source.html"
class="el"><code>colorutils.h</code></a>`>`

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
<tr id="r_ae9d5014bf066a20541fa2c962a65c4a6"
class="memitem:ae9d5014bf066a20541fa2c962a65c4a6">
<td class="memItemLeft">enum  </td>
<td class="memItemRight"><strong>Brightness</strong> {
<strong>Dark</strong> , <strong>Light</strong> }</td>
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
<tr id="r_ad12697a65ba3c099541d568aa18058af"
class="memitem:ad12697a65ba3c099541d568aa18058af">
<td class="memItemLeft"> </td>
<td class="memItemRight"><a href="#ad12697a65ba3c099541d568aa18058af"
class="el">ColorUtils</a> (QObject *parent=nullptr)</td>
</tr>
<tr id="r_a313b3a1fd29c5bbded8c2b424aa4ab4c"
class="memitem:a313b3a1fd29c5bbded8c2b424aa4ab4c">
<td class="memItemLeft">Q_INVOKABLE QColor </td>
<td class="memItemRight"><a href="#a313b3a1fd29c5bbded8c2b424aa4ab4c"
class="el">adjustColor</a> (const QColor &amp;color, const QJSValue
&amp;adjustments)</td>
</tr>
<tr id="r_a31445933d984982533b1669a2e8e150e"
class="memitem:a31445933d984982533b1669a2e8e150e">
<td class="memItemLeft">Q_INVOKABLE QColor </td>
<td class="memItemRight"><a href="#a31445933d984982533b1669a2e8e150e"
class="el">alphaBlend</a> (const QColor &amp;foreground, const QColor
&amp;background)</td>
</tr>
<tr id="r_a81d7e5668dc0ffe091550f266ee883a1"
class="memitem:a81d7e5668dc0ffe091550f266ee883a1">
<td class="memItemLeft">Q_INVOKABLE ColorUtils::Brightness </td>
<td class="memItemRight"><a href="#a81d7e5668dc0ffe091550f266ee883a1"
class="el">brightnessForColor</a> (const QColor &amp;color)</td>
</tr>
<tr id="r_a18f6c01656a83caf6be5300e5d7cf8db"
class="memitem:a18f6c01656a83caf6be5300e5d7cf8db">
<td class="memItemLeft">Q_INVOKABLE qreal </td>
<td class="memItemRight"><a href="#a18f6c01656a83caf6be5300e5d7cf8db"
class="el">grayForColor</a> (const QColor &amp;color)</td>
</tr>
<tr id="r_a7bce52f358f8b1ff63d9a00b8dfbfdea"
class="memitem:a7bce52f358f8b1ff63d9a00b8dfbfdea">
<td class="memItemLeft">Q_INVOKABLE QColor </td>
<td class="memItemRight"><a href="#a7bce52f358f8b1ff63d9a00b8dfbfdea"
class="el">linearInterpolation</a> (const QColor &amp;one, const QColor
&amp;two, double balance)</td>
</tr>
<tr id="r_a5a8816f200c8139090e4842603fdb596"
class="memitem:a5a8816f200c8139090e4842603fdb596">
<td class="memItemLeft">Q_INVOKABLE QColor </td>
<td class="memItemRight"><a href="#a5a8816f200c8139090e4842603fdb596"
class="el">scaleColor</a> (const QColor &amp;color, const QJSValue
&amp;adjustments)</td>
</tr>
<tr id="r_a79557e1fecee8997ffe75af668a1faeb"
class="memitem:a79557e1fecee8997ffe75af668a1faeb">
<td class="memItemLeft">Q_INVOKABLE QColor </td>
<td class="memItemRight"><a href="#a79557e1fecee8997ffe75af668a1faeb"
class="el">tintWithAlpha</a> (const QColor &amp;targetColor, const
QColor &amp;tintColor, double alpha)</td>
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
<tr id="r_a6a583b25fdd30f8f71dbbed7f11305bb"
class="memitem:a6a583b25fdd30f8f71dbbed7f11305bb">
<td class="memItemLeft">static Q_INVOKABLE qreal </td>
<td class="memItemRight"><a href="#a6a583b25fdd30f8f71dbbed7f11305bb"
class="el">chroma</a> (const QColor &amp;color)</td>
</tr>
<tr id="r_aafc389e71c7bc3c0ce85717548ca4a11"
class="memitem:aafc389e71c7bc3c0ce85717548ca4a11">
<td class="memItemLeft">static ColorUtils::LabColor </td>
<td class="memItemRight"><a href="#aafc389e71c7bc3c0ce85717548ca4a11"
class="el">colorToLab</a> (const QColor &amp;color)</td>
</tr>
<tr id="r_a6d44541b073c240e4bf4d8aa6959dd08"
class="memitem:a6d44541b073c240e4bf4d8aa6959dd08">
<td class="memItemLeft">static ColorUtils::XYZColor </td>
<td class="memItemRight"><a href="#a6d44541b073c240e4bf4d8aa6959dd08"
class="el">colorToXYZ</a> (const QColor &amp;color)</td>
</tr>
<tr id="r_a4ca0ba60c55051d1bb9e5eb14b34072d"
class="memitem:a4ca0ba60c55051d1bb9e5eb14b34072d">
<td class="memItemLeft">static qreal </td>
<td class="memItemRight"><a href="#a4ca0ba60c55051d1bb9e5eb14b34072d"
class="el">luminance</a> (const QColor &amp;color)</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

Utilities for processing items to obtain colors and information useful
for UIs that need to adjust to variable elements.

\qmlsingletontype <a href="classColorUtils.html" class="el"
title="Utilities for processing items to obtain colors and information useful for UIs that need to adjust to...">ColorUtils</a>
\inqmlmodule org.kde.kirigami.platform

Definition at line
<a href="colorutils_8h_source.html#l00023" class="el">23</a> of file
<a href="colorutils_8h_source.html" class="el">colorutils.h</a>.

</div>

<span id="doc-enum-members"></span>

## Member Enumeration Documentation

<span id="ae9d5014bf066a20541fa2c962a65c4a6"></span>

## <span class="permalink">[◆ ](#ae9d5014bf066a20541fa2c962a65c4a6)</span>Brightness

<div class="memitem">

<div class="memproto">

|                             |
|-----------------------------|
| enum ColorUtils::Brightness |

</div>

<div class="memdoc">

Definition at line
<a href="colorutils_8h_source.html#l00038" class="el">38</a> of file
<a href="colorutils_8h_source.html" class="el">colorutils.h</a>.

</div>

</div>

<span id="doc-constructors"></span>

## Constructor & Destructor Documentation

<span id="ad12697a65ba3c099541d568aa18058af"></span>

## <span class="permalink">[◆ ](#ad12697a65ba3c099541d568aa18058af)</span>ColorUtils()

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
<td class="memname">ColorUtils::ColorUtils</td>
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
<a href="colorutils_8cpp_source.html#l00016" class="el">16</a> of file
<a href="colorutils_8cpp_source.html" class="el">colorutils.cpp</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a313b3a1fd29c5bbded8c2b424aa4ab4c"></span>

## <span class="permalink">[◆ ](#a313b3a1fd29c5bbded8c2b424aa4ab4c)</span>adjustColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |
|----|----|----|----|
| QColor ColorUtils::adjustColor | ( | const QColor & | <span class="paramname">*color*</span>, |
|  |  | const QJSValue & | <span class="paramname">*adjustments*</span> ) |

</div>

<div class="memdoc">

\qmlmethod color ColorUtils::adjustColor(color color, var adjustments)

Increases or decreases the properties of color by fixed amounts.

*color* The color to adjust.

*adjustments* The adjustments to apply to the color.

\qml { red: null, // Range: -255 to 255 green: null, // Range: -255 to
255 blue: null, // Range: -255 to 255 hue: null, // Range: -360 to 360
saturation: null, // Range: -255 to 255 value: null // Range: -255 to
255 alpha: null, // Range: -255 to 255 } \endqml

Warning  
It is an error to adjust both RGB and HSV properties.

<!-- -->

Since  
5.69

Definition at line
<a href="colorutils_8cpp_source.html#l00133" class="el">133</a> of file
<a href="colorutils_8cpp_source.html" class="el">colorutils.cpp</a>.

</div>

</div>

<span id="a31445933d984982533b1669a2e8e150e"></span>

## <span class="permalink">[◆ ](#a31445933d984982533b1669a2e8e150e)</span>alphaBlend()

<div class="memitem">

<div class="memproto">

|  |  |  |  |
|----|----|----|----|
| QColor ColorUtils::alphaBlend | ( | const QColor & | <span class="paramname">*foreground*</span>, |
|  |  | const QColor & | <span class="paramname">*background*</span> ) |

</div>

<div class="memdoc">

\qmlmethod color ColorUtils::alphaBlend(color foreground, color
background)

Returns the result of overlaying the foreground color on the background
color.

*foreground* The color to overlay on the background.

*background* The color to overlay the foreground on.

\qml import QtQuick import org.kde.kirigami as Kirigami

Rectangle { color: Kirigami.ColorUtils.alphaBlend(Qt.rgba(0, 0, 0, 0.5),
Qt.rgba(1, 1, 1, 1)) } \endqml

Since  
5.69

Definition at line
<a href="colorutils_8cpp_source.html#l00035" class="el">35</a> of file
<a href="colorutils_8cpp_source.html" class="el">colorutils.cpp</a>.

</div>

</div>

<span id="a81d7e5668dc0ffe091550f266ee883a1"></span>

## <span class="permalink">[◆ ](#a81d7e5668dc0ffe091550f266ee883a1)</span>brightnessForColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| ColorUtils::Brightness ColorUtils::brightnessForColor | ( | const QColor & | <span class="paramname">*color*</span> | ) |  |

</div>

<div class="memdoc">

\qmlmethod enumeration ColorUtils::brightnessForColor(color color)

Returns whether *color* is bright or dark.

\qml import QtQuick import org.kde.kirigami as Kirigami

Kirigami.Heading { text: { if
(Kirigami.ColorUtils.brightnessForColor("pink") ==
Kirigami.ColorUtils.Light) { return "The color is light" } else { return
"The color is dark" } } } \endqml

Since  
5.69

Definition at line
<a href="colorutils_8cpp_source.html#l00021" class="el">21</a> of file
<a href="colorutils_8cpp_source.html" class="el">colorutils.cpp</a>.

</div>

</div>

<span id="a6a583b25fdd30f8f71dbbed7f11305bb"></span>

## <span class="permalink">[◆ ](#a6a583b25fdd30f8f71dbbed7f11305bb)</span>chroma()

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
<td class="memname">qreal ColorUtils::chroma</td>
<td>(</td>
<td class="paramtype">const QColor &amp;</td>
<td class="paramname"><span class="paramname"><em>color</em></span></td>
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

\qmlmethod real ColorUtils::chroma(color color)

Returns the CIELAB chroma of the given color.

CIELAB chroma may give a better quantification of how vibrant a color is
compared to HSV saturation.

See also  
{<https://en.wikipedia.org/wiki/Colorfulness>} {Colorfulness
(Wikipedia)}

{<https://en.wikipedia.org/wiki/CIELAB_color_space>} {CIELAB Color Space
(Wikipedia)}

Definition at line
<a href="colorutils_8cpp_source.html#l00304" class="el">304</a> of file
<a href="colorutils_8cpp_source.html" class="el">colorutils.cpp</a>.

</div>

</div>

<span id="aafc389e71c7bc3c0ce85717548ca4a11"></span>

## <span class="permalink">[◆ ](#aafc389e71c7bc3c0ce85717548ca4a11)</span>colorToLab()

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
<td class="memname">ColorUtils::LabColor ColorUtils::colorToLab</td>
<td>(</td>
<td class="paramtype">const QColor &amp;</td>
<td class="paramname"><span class="paramname"><em>color</em></span></td>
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
<a href="colorutils_8cpp_source.html#l00274" class="el">274</a> of file
<a href="colorutils_8cpp_source.html" class="el">colorutils.cpp</a>.

</div>

</div>

<span id="a6d44541b073c240e4bf4d8aa6959dd08"></span>

## <span class="permalink">[◆ ](#a6d44541b073c240e4bf4d8aa6959dd08)</span>colorToXYZ()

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
<td class="memname">ColorUtils::XYZColor ColorUtils::colorToXYZ</td>
<td>(</td>
<td class="paramtype">const QColor &amp;</td>
<td class="paramname"><span class="paramname"><em>color</em></span></td>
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
<a href="colorutils_8cpp_source.html#l00247" class="el">247</a> of file
<a href="colorutils_8cpp_source.html" class="el">colorutils.cpp</a>.

</div>

</div>

<span id="a18f6c01656a83caf6be5300e5d7cf8db"></span>

## <span class="permalink">[◆ ](#a18f6c01656a83caf6be5300e5d7cf8db)</span>grayForColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| qreal ColorUtils::grayForColor | ( | const QColor & | <span class="paramname">*color*</span> | ) |  |

</div>

<div class="memdoc">

\qmlmethod real ColorUtils::grayForColor(color color)

Same Algorithm as brightnessForColor but returns a 0 to 1 value for an
estimate of the equivalent gray light value (luma). 0 as full black, 1
as full white and 0.5 equivalent to a 50% gray.

Since  
5.81

Definition at line
<a href="colorutils_8cpp_source.html#l00030" class="el">30</a> of file
<a href="colorutils_8cpp_source.html" class="el">colorutils.cpp</a>.

</div>

</div>

<span id="a7bce52f358f8b1ff63d9a00b8dfbfdea"></span>

## <span class="permalink">[◆ ](#a7bce52f358f8b1ff63d9a00b8dfbfdea)</span>linearInterpolation()

<div class="memitem">

<div class="memproto">

|  |  |  |  |
|----|----|----|----|
| QColor ColorUtils::linearInterpolation | ( | const QColor & | <span class="paramname">*one*</span>, |
|  |  | const QColor & | <span class="paramname">*two*</span>, |
|  |  | double | <span class="paramname">*balance*</span> ) |

</div>

<div class="memdoc">

\qmlmethod color ColorUtils::linearInterpolation(color one, color two,
real balance)

Returns a linearly interpolated color between color one and color two.

*one* The color to linearly interpolate from.

*two* The color to linearly interpolate to.

*balance* The balance between the two colors. 0.0 will return the first
color, 1.0 will return the second color. Values beyond these bounds are
valid, and will result in extrapolation.

\qml import QtQuick import org.kde.kirigami as Kirigami

Rectangle { color: Kirigami.ColorUtils.linearInterpolation("black",
"white", 0.5) } \endqml

Since  
5.69

Definition at line
<a href="colorutils_8cpp_source.html#l00061" class="el">61</a> of file
<a href="colorutils_8cpp_source.html" class="el">colorutils.cpp</a>.

</div>

</div>

<span id="a4ca0ba60c55051d1bb9e5eb14b34072d"></span>

## <span class="permalink">[◆ ](#a4ca0ba60c55051d1bb9e5eb14b34072d)</span>luminance()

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
<td class="memname">qreal ColorUtils::luminance</td>
<td>(</td>
<td class="paramtype">const QColor &amp;</td>
<td class="paramname"><span class="paramname"><em>color</em></span></td>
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
<a href="colorutils_8cpp_source.html#l00312" class="el">312</a> of file
<a href="colorutils_8cpp_source.html" class="el">colorutils.cpp</a>.

</div>

</div>

<span id="a5a8816f200c8139090e4842603fdb596"></span>

## <span class="permalink">[◆ ](#a5a8816f200c8139090e4842603fdb596)</span>scaleColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |
|----|----|----|----|
| QColor ColorUtils::scaleColor | ( | const QColor & | <span class="paramname">*color*</span>, |
|  |  | const QJSValue & | <span class="paramname">*adjustments*</span> ) |

</div>

<div class="memdoc">

\qmlmethod color ColorUtils::scaleColor(color color, var adjustments)

Smoothly scales colors.

*color* The color to adjust.

*adjustments* The adjustments to apply to the color. Each value must be
between <span class="tt">-100.0</span> and
<span class="tt">100.0</span>. This indicates how far the property
should be scaled from its original to the maximum if positive or to the
minimum if negative.

\qml { red: null green: null blue: null saturation: null value: null
alpha: null } \endqml

Warning  
It is an error to scale both RGB and HSV properties.

<!-- -->

Since  
5.69

Definition at line
<a href="colorutils_8cpp_source.html#l00179" class="el">179</a> of file
<a href="colorutils_8cpp_source.html" class="el">colorutils.cpp</a>.

</div>

</div>

<span id="a79557e1fecee8997ffe75af668a1faeb"></span>

## <span class="permalink">[◆ ](#a79557e1fecee8997ffe75af668a1faeb)</span>tintWithAlpha()

<div class="memitem">

<div class="memproto">

|  |  |  |  |
|----|----|----|----|
| QColor ColorUtils::tintWithAlpha | ( | const QColor & | <span class="paramname">*targetColor*</span>, |
|  |  | const QColor & | <span class="paramname">*tintColor*</span>, |
|  |  | double | <span class="paramname">*alpha*</span> ) |

</div>

<div class="memdoc">

\qmlmethod color ColorUtils::tintWithAlpha(color targetColor, color
tintColor, real alpha)

Tint a color using a separate alpha value.

This does the same as Qt.tint() except that rather than using the tint
color's alpha value, it uses a separate value that gets multiplied with
the tint color's alpha. This avoids needing to create a new color just
to adjust an alpha value.

*targetColor* The color to tint.

*tintColor* The color to tint with.

*alpha* The amount of tinting to apply.

See also  
Qt.tint()

Definition at line
<a href="colorutils_8cpp_source.html#l00230" class="el">230</a> of file
<a href="colorutils_8cpp_source.html" class="el">colorutils.cpp</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="colorutils_8h_source.html" class="el">colorutils.h</a>
- <a href="colorutils_8cpp_source.html" class="el">colorutils.cpp</a>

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
