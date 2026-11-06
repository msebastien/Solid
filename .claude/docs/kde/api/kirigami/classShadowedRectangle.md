<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# ShadowedRectangle

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=ShadowedRectangle)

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

ShadowedRectangle Class Reference

</div>

</div>

</div>

<div class="contents">

`#include <`<a href="shadowedrectangle_8h_source.html"
class="el"><code>shadowedrectangle.h</code></a>`>`

<div class="dynheader">

Inheritance diagram for ShadowedRectangle:

</div>

<div class="dyncontent">

<div class="center">

<img src="classShadowedRectangle__inherit__graph.png" data-border="0"
usemap="#aShadowedRectangle_inherit__map" loading="lazy"
alt="Inheritance graph" />

</div>

<span class="legend">\[<a href="graph_legend.html" target="top">legend</a>\]</span>

</div>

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
<tr id="r_a7f2ae825393449610c8a4def3407cf66"
class="memitem:a7f2ae825393449610c8a4def3407cf66">
<td class="memItemLeft">enum  </td>
<td class="memItemRight"><a href="#a7f2ae825393449610c8a4def3407cf66"
class="el">RenderType</a> { <strong>Auto</strong> ,
<strong>HighQuality</strong> , <strong>LowQuality</strong> ,
<strong>Software</strong> }</td>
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
<tr id="r_ada27707c0139391160206ce89a3fc490"
class="memitem:ada27707c0139391160206ce89a3fc490">
<td class="memItemLeft">BorderGroup * </td>
<td class="memItemRight"><a href="#ada27707c0139391160206ce89a3fc490"
class="el">border</a></td>
</tr>
<tr id="r_a5404a2f8da1a19641bcd2a89956aa694"
class="memitem:a5404a2f8da1a19641bcd2a89956aa694">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a5404a2f8da1a19641bcd2a89956aa694"
class="el">color</a></td>
</tr>
<tr id="r_af30a7e15ab7675d9281b317ae3ec5126"
class="memitem:af30a7e15ab7675d9281b317ae3ec5126">
<td class="memItemLeft">CornersGroup * </td>
<td class="memItemRight"><a href="#af30a7e15ab7675d9281b317ae3ec5126"
class="el">corners</a></td>
</tr>
<tr id="r_abde52493bc5335585e6cc91b4e341bf7"
class="memitem:abde52493bc5335585e6cc91b4e341bf7">
<td class="memItemLeft">QML_ELEMENTqreal </td>
<td class="memItemRight"><a href="#abde52493bc5335585e6cc91b4e341bf7"
class="el">radius</a></td>
</tr>
<tr id="r_a7e2799a0b14dbebf0fdbebbe02294fa3"
class="memitem:a7e2799a0b14dbebf0fdbebbe02294fa3">
<td class="memItemLeft"><a href="#a7f2ae825393449610c8a4def3407cf66"
class="el">RenderType</a> </td>
<td class="memItemRight"><a href="#a7e2799a0b14dbebf0fdbebbe02294fa3"
class="el">renderType</a></td>
</tr>
<tr id="r_ae4668c4ff7ccbecef995bea74ace6ce7"
class="memitem:ae4668c4ff7ccbecef995bea74ace6ce7">
<td class="memItemLeft">ShadowGroup * </td>
<td class="memItemRight"><a href="#ae4668c4ff7ccbecef995bea74ace6ce7"
class="el">shadow</a></td>
</tr>
<tr id="r_a538e50fcea1e1c44a028cee4c1744c0c"
class="memitem:a538e50fcea1e1c44a028cee4c1744c0c">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a538e50fcea1e1c44a028cee4c1744c0c"
class="el">softwareRendering</a></td>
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
<tr id="r_aa68486a7f008581fc8cdc66759cc2e90"
class="memitem:aa68486a7f008581fc8cdc66759cc2e90">
<td class="memItemLeft"><span
id="aa68486a7f008581fc8cdc66759cc2e90"></span> void </td>
<td class="memItemRight"><strong>softwareRenderingChanged</strong>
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
<td colspan="2"><h2 id="header-pub-methods" class="groupheader"><span
id="pub-methods"></span> Public Member Functions</h2></td>
</tr>
<tr id="r_a28c0e244bbd82cb510b18cc31ecb5ff1"
class="memitem:a28c0e244bbd82cb510b18cc31ecb5ff1">
<td class="memItemLeft"> </td>
<td class="memItemRight"><a href="#a28c0e244bbd82cb510b18cc31ecb5ff1"
class="el">ShadowedRectangle</a> (QQuickItem *parent=nullptr)</td>
</tr>
<tr id="r_a80b39aaeb5be90bd9574b2498a85891f"
class="memitem:a80b39aaeb5be90bd9574b2498a85891f">
<td class="memItemLeft">BorderGroup * </td>
<td class="memItemRight"><a href="#a80b39aaeb5be90bd9574b2498a85891f"
class="el">border</a> () const</td>
</tr>
<tr id="r_a48164ec522b037b6c71bb84a9b7a725a"
class="memitem:a48164ec522b037b6c71bb84a9b7a725a">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a48164ec522b037b6c71bb84a9b7a725a"
class="el">color</a> () const</td>
</tr>
<tr id="r_a39a6f3f01a819129297163f852ca6993"
class="memitem:a39a6f3f01a819129297163f852ca6993">
<td class="memItemLeft"><span
id="a39a6f3f01a819129297163f852ca6993"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>colorChanged</strong> ()</td>
</tr>
<tr id="r_a39b7ab5a547e70b6ba9e2c42219a37e7"
class="memitem:a39b7ab5a547e70b6ba9e2c42219a37e7">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a39b7ab5a547e70b6ba9e2c42219a37e7"
class="el">componentComplete</a> () override</td>
</tr>
<tr id="r_a634bbd98f6eb42718ecd9f8aad7ad065"
class="memitem:a634bbd98f6eb42718ecd9f8aad7ad065">
<td class="memItemLeft">CornersGroup * </td>
<td class="memItemRight"><a href="#a634bbd98f6eb42718ecd9f8aad7ad065"
class="el">corners</a> () const</td>
</tr>
<tr id="r_a4291d5ad9df61be1f59ba2ff29d298bf"
class="memitem:a4291d5ad9df61be1f59ba2ff29d298bf">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#a4291d5ad9df61be1f59ba2ff29d298bf"
class="el">radius</a> () const</td>
</tr>
<tr id="r_a5a0f077cb603a09a80579c284ab3bcac"
class="memitem:a5a0f077cb603a09a80579c284ab3bcac">
<td class="memItemLeft"><span
id="a5a0f077cb603a09a80579c284ab3bcac"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>radiusChanged</strong> ()</td>
</tr>
<tr id="r_a0c49a3dd60e94539828692e4b19d9e9c"
class="memitem:a0c49a3dd60e94539828692e4b19d9e9c">
<td class="memItemLeft"><a href="#a7f2ae825393449610c8a4def3407cf66"
class="el">RenderType</a> </td>
<td class="memItemRight"><a href="#a0c49a3dd60e94539828692e4b19d9e9c"
class="el">renderType</a> () const</td>
</tr>
<tr id="r_aa04766439f75ceee6939752ef48571bc"
class="memitem:aa04766439f75ceee6939752ef48571bc">
<td class="memItemLeft"><span
id="aa04766439f75ceee6939752ef48571bc"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>renderTypeChanged</strong> ()</td>
</tr>
<tr id="r_a69026c2c9a7078f71bfde1bb9c696a39"
class="memitem:a69026c2c9a7078f71bfde1bb9c696a39">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a69026c2c9a7078f71bfde1bb9c696a39"
class="el">setColor</a> (const QColor &amp;newColor)</td>
</tr>
<tr id="r_a2cd61b8eb76c166b471a506b3725bb0d"
class="memitem:a2cd61b8eb76c166b471a506b3725bb0d">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a2cd61b8eb76c166b471a506b3725bb0d"
class="el">setRadius</a> (qreal newRadius)</td>
</tr>
<tr id="r_a71140f1b539989d8f45081da0140d9e5"
class="memitem:a71140f1b539989d8f45081da0140d9e5">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a71140f1b539989d8f45081da0140d9e5"
class="el">setRenderType</a> (<a
href="#a7f2ae825393449610c8a4def3407cf66" class="el">RenderType</a>
renderType)</td>
</tr>
<tr id="r_a2737d771e12d61a63a7ff6e39b8b8aef"
class="memitem:a2737d771e12d61a63a7ff6e39b8b8aef">
<td class="memItemLeft">ShadowGroup * </td>
<td class="memItemRight"><a href="#a2737d771e12d61a63a7ff6e39b8b8aef"
class="el">shadow</a> () const</td>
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
<tr id="r_a27199ded76bb36c474ba90f6648febca"
class="memitem:a27199ded76bb36c474ba90f6648febca">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a27199ded76bb36c474ba90f6648febca"
class="el">isLowPowerRendering</a> () const</td>
</tr>
<tr id="r_a2c1b5483791e3b8b77982b1bfe1f0db5"
class="memitem:a2c1b5483791e3b8b77982b1bfe1f0db5">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a2c1b5483791e3b8b77982b1bfe1f0db5"
class="el">isSoftwareRendering</a> () const</td>
</tr>
<tr id="r_a781e67bf37c0ae7063594983fb712f39"
class="memitem:a781e67bf37c0ae7063594983fb712f39">
<td class="memItemLeft">QSGNode * </td>
<td class="memItemRight"><a href="#a781e67bf37c0ae7063594983fb712f39"
class="el">updatePaintNode</a> (QSGNode *node,
QQuickItem::UpdatePaintNodeData *data) override</td>
</tr>
<tr id="r_a9f7b51eeac5a5523d1ed92f2a7a6a7a4"
class="memitem:a9f7b51eeac5a5523d1ed92f2a7a6a7a4">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a9f7b51eeac5a5523d1ed92f2a7a6a7a4"
class="el">updateShaderNode</a> (ShaderNode *shaderNode)</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

A rectangle with a shadow behind it.

\qmltype <a href="classShadowedRectangle.html" class="el"
title="A rectangle with a shadow behind it.">ShadowedRectangle</a>
\inqmlmodule org.kde.kirigami.primitives \inherits Item

This item will render a rectangle, with a shadow below it. The rendering
is done using distance fields, which provide greatly improved
performance. The shadow is rendered outside of the item's bounds, so the
item's width and height are the rectangle's width and height.

Since  
5.69

Definition at line
<a href="shadowedrectangle_8h_source.html#l00139" class="el">139</a> of
file <a href="shadowedrectangle_8h_source.html"
class="el">shadowedrectangle.h</a>.

</div>

<span id="doc-enum-members"></span>

## Member Enumeration Documentation

<span id="a7f2ae825393449610c8a4def3407cf66"></span>

## <span class="permalink">[◆ ](#a7f2ae825393449610c8a4def3407cf66)</span>RenderType

<div class="memitem">

<div class="memproto">

|                                                   |
|---------------------------------------------------|
| enum <a href="#a7f2ae825393449610c8a4def3407cf66" 
 class="el">ShadowedRectangle::RenderType</a>       |

</div>

<div class="memdoc">

Available rendering types for
<a href="classShadowedRectangle.html" class="el"
title="A rectangle with a shadow behind it.">ShadowedRectangle</a>.

\value Auto Automatically determine the optimal rendering type. This
will use the highest rendering quality possible, falling back to lower
quality if the hardware doesn't support it. It will use software
rendering if the QtQuick scene graph is set to use software rendering.
\value HighQuality Use the highest rendering quality possible, even if
the hardware might not be able to handle it normally. \value LowQuality
Use the lowest rendering quality, even if the hardware could handle
higher quality rendering. This might result in certain effects being
omitted, like shadows. \value Software Always use software rendering for
this rectangle. Software rendering is intended as a fallback when the
QtQuick scene graph is configured to use software rendering. It will
result in a number of missing features, like shadows and multiple corner
radii.

Definition at line
<a href="shadowedrectangle_8h_source.html#l00273" class="el">273</a> of
file <a href="shadowedrectangle_8h_source.html"
class="el">shadowedrectangle.h</a>.

</div>

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="ada27707c0139391160206ce89a3fc490"></span>

## <span class="permalink">[◆ ](#ada27707c0139391160206ce89a3fc490)</span>border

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
<td class="memname">BorderGroup * ShadowedRectangle::border</td>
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

This property holds the border's grouped property.

\qmlproperty real ShadowedRectangle::border.width \qmlproperty color
ShadowedRectangle::border.color

width: The border's width in pixels. Default: 0

color: The border's color. Full RGBA colors are supported. Default:
Qt.black

Example usage:

<div class="fragment">

<div class="line">

Kirigami.ShadowedRectangle {

</div>

<div class="line">

<a href="#ada27707c0139391160206ce89a3fc490"
class="code hl_property">border</a>.width: 2

</div>

<div class="line">

<a href="#ada27707c0139391160206ce89a3fc490"
class="code hl_property">border</a>.color: Kirigami.Theme.textColor

</div>

<div class="line">

}

</div>

<div id="aclassShadowedRectangle_html_ada27707c0139391160206ce89a3fc490"
class="ttc">

<div class="ttname">

[ShadowedRectangle::border](#ada27707c0139391160206ce89a3fc490)

</div>

<div class="ttdeci">

BorderGroup \* border

</div>

<div class="ttdoc">

This property holds the border's grouped property.

</div>

<div class="ttdef">

**Definition**
[shadowedrectangle.h:183](shadowedrectangle_8h_source.html#l00183)

</div>

</div>

</div>

Definition at line
<a href="shadowedrectangle_8h_source.html#l00183" class="el">183</a> of
file <a href="shadowedrectangle_8h_source.html"
class="el">shadowedrectangle.h</a>.

</div>

</div>

<span id="a5404a2f8da1a19641bcd2a89956aa694"></span>

## <span class="permalink">[◆ ](#a5404a2f8da1a19641bcd2a89956aa694)</span>color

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
<td class="memname">QColor ShadowedRectangle::color</td>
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

This property holds the rectangle's color.

\qmlproperty color
<a href="#a5404a2f8da1a19641bcd2a89956aa694" class="el"
title="This property holds the rectangle&#39;s color.">ShadowedRectangle::color</a>

Full RGBA colors are supported.

default: Qt.white

Definition at line
<a href="shadowedrectangle_8h_source.html#l00163" class="el">163</a> of
file <a href="shadowedrectangle_8h_source.html"
class="el">shadowedrectangle.h</a>.

</div>

</div>

<span id="af30a7e15ab7675d9281b317ae3ec5126"></span>

## <span class="permalink">[◆ ](#af30a7e15ab7675d9281b317ae3ec5126)</span>corners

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
<td class="memname">CornersGroup * ShadowedRectangle::corners</td>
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

This property holds the corners grouped property.

\qmlproperty real ShadowedRectangle::corners.topLeftRadius \qmlproperty
real ShadowedRectangle::corners.topRightRadius \qmlproperty real
ShadowedRectangle::corners.bottomLeftRadius \qmlproperty real
ShadowedRectangle::corners.bottomRightRadius

Note that the values from this group override the radius property for
the corner they affect.

Setting any value to -1 indicates that the value should be ignored.

The default value is -1

Example usage:

<div class="fragment">

<div class="line">

Kirigami.ShadowedRectangle {

</div>

<div class="line">

<a href="#af30a7e15ab7675d9281b317ae3ec5126"
class="code hl_property">corners</a>.topLeftRadius: 4

</div>

<div class="line">

<a href="#af30a7e15ab7675d9281b317ae3ec5126"
class="code hl_property">corners</a>.topRightRadius: 5

</div>

<div class="line">

<a href="#af30a7e15ab7675d9281b317ae3ec5126"
class="code hl_property">corners</a>.bottomLeftRadius: 2

</div>

<div class="line">

<a href="#af30a7e15ab7675d9281b317ae3ec5126"
class="code hl_property">corners</a>.bottomRightRadius: 10

</div>

<div id="aclassShadowedRectangle_html_af30a7e15ab7675d9281b317ae3ec5126"
class="ttc">

<div class="ttname">

[ShadowedRectangle::corners](#af30a7e15ab7675d9281b317ae3ec5126)

</div>

<div class="ttdeci">

CornersGroup \* corners

</div>

<div class="ttdoc">

This property holds the corners grouped property.

</div>

<div class="ttdef">

**Definition**
[shadowedrectangle.h:236](shadowedrectangle_8h_source.html#l00236)

</div>

</div>

</div>

Definition at line
<a href="shadowedrectangle_8h_source.html#l00236" class="el">236</a> of
file <a href="shadowedrectangle_8h_source.html"
class="el">shadowedrectangle.h</a>.

</div>

</div>

<span id="abde52493bc5335585e6cc91b4e341bf7"></span>

## <span class="permalink">[◆ ](#abde52493bc5335585e6cc91b4e341bf7)</span>radius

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
<td class="memname">QML_ELEMENTqreal ShadowedRectangle::radius</td>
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

This property holds the radii of the rectangle's corners.

\qmlproperty real
<a href="#abde52493bc5335585e6cc91b4e341bf7" class="el"
title="This property holds the radii of the rectangle&#39;s corners.">ShadowedRectangle::radius</a>

This is the amount of rounding to apply to all of the rectangle's
corners, in pixels. Each corner can have a different radius.

default: 0

Definition at line
<a href="shadowedrectangle_8h_source.html#l00153" class="el">153</a> of
file <a href="shadowedrectangle_8h_source.html"
class="el">shadowedrectangle.h</a>.

</div>

</div>

<span id="a7e2799a0b14dbebf0fdbebbe02294fa3"></span>

## <span class="permalink">[◆ ](#a7e2799a0b14dbebf0fdbebbe02294fa3)</span>renderType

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
<td class="memname"><a href="#a7f2ae825393449610c8a4def3407cf66"
class="el">RenderType</a> ShadowedRectangle::renderType</td>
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

This property holds the rectangle's render mode.

\qmlproperty enumeration
<a href="#a7e2799a0b14dbebf0fdbebbe02294fa3" class="el"
title="This property holds the rectangle&#39;s render mode.">ShadowedRectangle::renderType</a>

\qmlenumeratorsfrom
<a href="#a7f2ae825393449610c8a4def3407cf66" class="el"
title="Available rendering types for ShadowedRectangle.">ShadowedRectangle::RenderType</a>

default: RenderType.Auto

Definition at line
<a href="shadowedrectangle_8h_source.html#l00247" class="el">247</a> of
file <a href="shadowedrectangle_8h_source.html"
class="el">shadowedrectangle.h</a>.

</div>

</div>

<span id="ae4668c4ff7ccbecef995bea74ace6ce7"></span>

## <span class="permalink">[◆ ](#ae4668c4ff7ccbecef995bea74ace6ce7)</span>shadow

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
<td class="memname">ShadowGroup * ShadowedRectangle::shadow</td>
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

This property group holds the shadow's properties.

\qmlproperty real ShadowedRectangle::shadow.size \qmlproperty real
ShadowedRectangle::shadow.xOffset \qmlproperty real
ShadowedRectangle::shadow.yOffset \qmlproperty color
ShadowedRectangle::shadow.color

size: The shadow's approximate size in pixels. Note: The actual shadow
size can be less than this value due to falloff. Default: 0px

xOffset: The shadow's offset in pixels on the X axis. Default: 0px

yOffset: The shadow's offset in pixels on the Y axis. Default: 0px

color: The shadow's color. Full RGBA colors are supported. Default:
Qt.black

Example usage:

<div class="fragment">

<div class="line">

Kirigami.ShadowedRectangle {

</div>

<div class="line">

<a href="#ae4668c4ff7ccbecef995bea74ace6ce7"
class="code hl_property">shadow</a>.size: 20

</div>

<div class="line">

<a href="#ae4668c4ff7ccbecef995bea74ace6ce7"
class="code hl_property">shadow</a>.xOffset: 5

</div>

<div class="line">

<a href="#ae4668c4ff7ccbecef995bea74ace6ce7"
class="code hl_property">shadow</a>.yOffset: 5

</div>

<div class="line">

}

</div>

<div id="aclassShadowedRectangle_html_ae4668c4ff7ccbecef995bea74ace6ce7"
class="ttc">

<div class="ttname">

[ShadowedRectangle::shadow](#ae4668c4ff7ccbecef995bea74ace6ce7)

</div>

<div class="ttdeci">

ShadowGroup \* shadow

</div>

<div class="ttdoc">

This property group holds the shadow's properties.

</div>

<div class="ttdef">

**Definition**
[shadowedrectangle.h:210](shadowedrectangle_8h_source.html#l00210)

</div>

</div>

</div>

Definition at line
<a href="shadowedrectangle_8h_source.html#l00210" class="el">210</a> of
file <a href="shadowedrectangle_8h_source.html"
class="el">shadowedrectangle.h</a>.

</div>

</div>

<span id="a538e50fcea1e1c44a028cee4c1744c0c"></span>

## <span class="permalink">[◆ ](#a538e50fcea1e1c44a028cee4c1744c0c)</span>softwareRendering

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
<td class="memname">bool ShadowedRectangle::softwareRendering</td>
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

This property tells whether software rendering is being used.

\qmlproperty bool
<a href="#a538e50fcea1e1c44a028cee4c1744c0c" class="el"
title="This property tells whether software rendering is being used.">ShadowedRectangle::softwareRendering</a>

default: false

Definition at line
<a href="shadowedrectangle_8h_source.html#l00256" class="el">256</a> of
file <a href="shadowedrectangle_8h_source.html"
class="el">shadowedrectangle.h</a>.

</div>

</div>

<span id="doc-constructors"></span>

## Constructor & Destructor Documentation

<span id="a28c0e244bbd82cb510b18cc31ecb5ff1"></span>

## <span class="permalink">[◆ ](#a28c0e244bbd82cb510b18cc31ecb5ff1)</span>ShadowedRectangle()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| ShadowedRectangle::ShadowedRectangle | ( | QQuickItem \* | <span class="paramname">*parent*</span><span class="paramdefsep"> = </span><span class="paramdefval">nullptr</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="shadowedrectangle_8cpp_source.html#l00210" class="el">210</a>
of file <a href="shadowedrectangle_8cpp_source.html"
class="el">shadowedrectangle.cpp</a>.

</div>

</div>

<span id="a5ba5c843c8b6f9f573013947dd2667d5"></span>

## <span class="permalink">[◆ ](#a5ba5c843c8b6f9f573013947dd2667d5)</span>~ShadowedRectangle()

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
<td class="memname">ShadowedRectangle::~ShadowedRectangle</td>
<td>(</td>
<td class="paramname"><span class="paramname"><em></em></span></td>
<td>)</td>
<td></td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel override">override</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Definition at line
<a href="shadowedrectangle_8cpp_source.html#l00223" class="el">223</a>
of file <a href="shadowedrectangle_8cpp_source.html"
class="el">shadowedrectangle.cpp</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a80b39aaeb5be90bd9574b2498a85891f"></span>

## <span class="permalink">[◆ ](#a80b39aaeb5be90bd9574b2498a85891f)</span>border()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| BorderGroup \* ShadowedRectangle::border | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="shadowedrectangle_8cpp_source.html#l00227" class="el">227</a>
of file <a href="shadowedrectangle_8cpp_source.html"
class="el">shadowedrectangle.cpp</a>.

</div>

</div>

<span id="a48164ec522b037b6c71bb84a9b7a725a"></span>

## <span class="permalink">[◆ ](#a48164ec522b037b6c71bb84a9b7a725a)</span>color()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QColor ShadowedRectangle::color | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="shadowedrectangle_8cpp_source.html#l00258" class="el">258</a>
of file <a href="shadowedrectangle_8cpp_source.html"
class="el">shadowedrectangle.cpp</a>.

</div>

</div>

<span id="a39b7ab5a547e70b6ba9e2c42219a37e7"></span>

## <span class="permalink">[◆ ](#a39b7ab5a547e70b6ba9e2c42219a37e7)</span>componentComplete()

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
<td class="memname">void ShadowedRectangle::componentComplete</td>
<td>(</td>
<td class="paramname"><span class="paramname"><em></em></span></td>
<td>)</td>
<td></td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel override">override</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Definition at line
<a href="shadowedrectangle_8cpp_source.html#l00289" class="el">289</a>
of file <a href="shadowedrectangle_8cpp_source.html"
class="el">shadowedrectangle.cpp</a>.

</div>

</div>

<span id="a634bbd98f6eb42718ecd9f8aad7ad065"></span>

## <span class="permalink">[◆ ](#a634bbd98f6eb42718ecd9f8aad7ad065)</span>corners()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| CornersGroup \* ShadowedRectangle::corners | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="shadowedrectangle_8cpp_source.html#l00237" class="el">237</a>
of file <a href="shadowedrectangle_8cpp_source.html"
class="el">shadowedrectangle.cpp</a>.

</div>

</div>

<span id="a27199ded76bb36c474ba90f6648febca"></span>

## <span class="permalink">[◆ ](#a27199ded76bb36c474ba90f6648febca)</span>isLowPowerRendering()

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
<td class="memname">bool ShadowedRectangle::isLowPowerRendering</td>
<td>(</td>
<td class="paramname"><span class="paramname"><em></em></span></td>
<td>)</td>
<td>const</td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel protected">protected</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Definition at line
<a href="shadowedrectangle_8cpp_source.html#l00299" class="el">299</a>
of file <a href="shadowedrectangle_8cpp_source.html"
class="el">shadowedrectangle.cpp</a>.

</div>

</div>

<span id="a2c1b5483791e3b8b77982b1bfe1f0db5"></span>

## <span class="permalink">[◆ ](#a2c1b5483791e3b8b77982b1bfe1f0db5)</span>isSoftwareRendering()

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
<td class="memname">bool ShadowedRectangle::isSoftwareRendering</td>
<td>(</td>
<td class="paramname"><span class="paramname"><em></em></span></td>
<td>)</td>
<td>const</td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel protected">protected</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Definition at line
<a href="shadowedrectangle_8cpp_source.html#l00294" class="el">294</a>
of file <a href="shadowedrectangle_8cpp_source.html"
class="el">shadowedrectangle.cpp</a>.

</div>

</div>

<span id="a4291d5ad9df61be1f59ba2ff29d298bf"></span>

## <span class="permalink">[◆ ](#a4291d5ad9df61be1f59ba2ff29d298bf)</span>radius()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| qreal ShadowedRectangle::radius | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="shadowedrectangle_8cpp_source.html#l00242" class="el">242</a>
of file <a href="shadowedrectangle_8cpp_source.html"
class="el">shadowedrectangle.cpp</a>.

</div>

</div>

<span id="a0c49a3dd60e94539828692e4b19d9e9c"></span>

## <span class="permalink">[◆ ](#a0c49a3dd60e94539828692e4b19d9e9c)</span>renderType()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| <a href="#a7f2ae825393449610c8a4def3407cf66"
class="el">ShadowedRectangle::RenderType</a> ShadowedRectangle::renderType | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="shadowedrectangle_8cpp_source.html#l00274" class="el">274</a>
of file <a href="shadowedrectangle_8cpp_source.html"
class="el">shadowedrectangle.cpp</a>.

</div>

</div>

<span id="a69026c2c9a7078f71bfde1bb9c696a39"></span>

## <span class="permalink">[◆ ](#a69026c2c9a7078f71bfde1bb9c696a39)</span>setColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void ShadowedRectangle::setColor | ( | const QColor & | <span class="paramname">*newColor*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="shadowedrectangle_8cpp_source.html#l00263" class="el">263</a>
of file <a href="shadowedrectangle_8cpp_source.html"
class="el">shadowedrectangle.cpp</a>.

</div>

</div>

<span id="a2cd61b8eb76c166b471a506b3725bb0d"></span>

## <span class="permalink">[◆ ](#a2cd61b8eb76c166b471a506b3725bb0d)</span>setRadius()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void ShadowedRectangle::setRadius | ( | qreal | <span class="paramname">*newRadius*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="shadowedrectangle_8cpp_source.html#l00247" class="el">247</a>
of file <a href="shadowedrectangle_8cpp_source.html"
class="el">shadowedrectangle.cpp</a>.

</div>

</div>

<span id="a71140f1b539989d8f45081da0140d9e5"></span>

## <span class="permalink">[◆ ](#a71140f1b539989d8f45081da0140d9e5)</span>setRenderType()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void ShadowedRectangle::setRenderType | ( | <a href="#a7f2ae825393449610c8a4def3407cf66" class="el">RenderType</a> | <span class="paramname">*renderType*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="shadowedrectangle_8cpp_source.html#l00279" class="el">279</a>
of file <a href="shadowedrectangle_8cpp_source.html"
class="el">shadowedrectangle.cpp</a>.

</div>

</div>

<span id="a2737d771e12d61a63a7ff6e39b8b8aef"></span>

## <span class="permalink">[◆ ](#a2737d771e12d61a63a7ff6e39b8b8aef)</span>shadow()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| ShadowGroup \* ShadowedRectangle::shadow | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="shadowedrectangle_8cpp_source.html#l00232" class="el">232</a>
of file <a href="shadowedrectangle_8cpp_source.html"
class="el">shadowedrectangle.cpp</a>.

</div>

</div>

<span id="a781e67bf37c0ae7063594983fb712f39"></span>

## <span class="permalink">[◆ ](#a781e67bf37c0ae7063594983fb712f39)</span>updatePaintNode()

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
<td class="memname">QSGNode * ShadowedRectangle::updatePaintNode</td>
<td>(</td>
<td class="paramtype">QSGNode *</td>
<td class="paramname"><span class="paramname"><em>node</em></span>,</td>
</tr>
<tr>
<td class="paramkey"></td>
<td></td>
<td class="paramtype">QQuickItem::UpdatePaintNodeData *</td>
<td class="paramname"><span
class="paramname"><em>data</em></span> )</td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel override">override</span><span
class="mlabel protected">protected</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Definition at line
<a href="shadowedrectangle_8cpp_source.html#l00305" class="el">305</a>
of file <a href="shadowedrectangle_8cpp_source.html"
class="el">shadowedrectangle.cpp</a>.

</div>

</div>

<span id="a9f7b51eeac5a5523d1ed92f2a7a6a7a4"></span>

## <span class="permalink">[◆ ](#a9f7b51eeac5a5523d1ed92f2a7a6a7a4)</span>updateShaderNode()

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
<td class="memname">void ShadowedRectangle::updateShaderNode</td>
<td>(</td>
<td class="paramtype">ShaderNode *</td>
<td class="paramname"><span
class="paramname"><em>shaderNode</em></span></td>
<td>)</td>
<td></td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel protected">protected</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Definition at line
<a href="shadowedrectangle_8cpp_source.html#l00355" class="el">355</a>
of file <a href="shadowedrectangle_8cpp_source.html"
class="el">shadowedrectangle.cpp</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="shadowedrectangle_8h_source.html"
  class="el">shadowedrectangle.h</a>
- <a href="shadowedrectangle_8cpp_source.html"
  class="el">shadowedrectangle.cpp</a>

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
