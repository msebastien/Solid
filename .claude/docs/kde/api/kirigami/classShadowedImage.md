<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# ShadowedImage

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=ShadowedImage)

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

ShadowedImage Class Reference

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
<tr id="r_abf7468555347708fffe5210dc2cac507"
class="memitem:abf7468555347708fffe5210dc2cac507">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#abf7468555347708fffe5210dc2cac507"
class="el">asynchronous</a></td>
</tr>
<tr id="r_af89edc5301b4ce9eb15505a0c22233bf"
class="memitem:af89edc5301b4ce9eb15505a0c22233bf">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#af89edc5301b4ce9eb15505a0c22233bf"
class="el">border</a></td>
</tr>
<tr id="r_ae8fd5d67d5ab7cc0fa5ca7590598393b"
class="memitem:ae8fd5d67d5ab7cc0fa5ca7590598393b">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#ae8fd5d67d5ab7cc0fa5ca7590598393b"
class="el">color</a></td>
</tr>
<tr id="r_ab3ccdbc6cb8ec1e689567f18b88a93cb"
class="memitem:ab3ccdbc6cb8ec1e689567f18b88a93cb">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#ab3ccdbc6cb8ec1e689567f18b88a93cb"
class="el">corners</a></td>
</tr>
<tr id="r_ab9366c864c7d8b79792d5ca3f9256d18"
class="memitem:ab9366c864c7d8b79792d5ca3f9256d18">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#ab9366c864c7d8b79792d5ca3f9256d18"
class="el">fillMode</a></td>
</tr>
<tr id="r_aab8af42fc68681593ead6bf65236f7e2"
class="memitem:aab8af42fc68681593ead6bf65236f7e2">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#aab8af42fc68681593ead6bf65236f7e2"
class="el">mipmap</a></td>
</tr>
<tr id="r_a03b06a88d6c7bfc599ffabfc10eca7c2"
class="memitem:a03b06a88d6c7bfc599ffabfc10eca7c2">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a03b06a88d6c7bfc599ffabfc10eca7c2"
class="el">radius</a></td>
</tr>
<tr id="r_a0a4f7debefa926e21eed32ac7bce218c"
class="memitem:a0a4f7debefa926e21eed32ac7bce218c">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a0a4f7debefa926e21eed32ac7bce218c"
class="el">shadow</a></td>
</tr>
<tr id="r_a6f03084b92822765437e194c5b8891bc"
class="memitem:a6f03084b92822765437e194c5b8891bc">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a6f03084b92822765437e194c5b8891bc"
class="el">source</a></td>
</tr>
<tr id="r_a7e3eec4378ff7e144074bf00684a37af"
class="memitem:a7e3eec4378ff7e144074bf00684a37af">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#a7e3eec4378ff7e144074bf00684a37af"
class="el">sourceSize</a></td>
</tr>
<tr id="r_ad97e7fb160ef275f3814976f20e9687f"
class="memitem:ad97e7fb160ef275f3814976f20e9687f">
<td class="memItemLeft">alias </td>
<td class="memItemRight"><a href="#ad97e7fb160ef275f3814976f20e9687f"
class="el">status</a></td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

An image with a shadow.

\qmltype <a href="classShadowedImage.html" class="el"
title="An image with a shadow.">ShadowedImage</a> \inqmlmodule
org.kde.kirigami.primitives

This item will render a image, with a shadow below it. The rendering is
done using distance fields, which provide greatly improved performance.
The shadow is rendered outside of the item's bounds, so the item's width
and height are the don't include the shadow.

Example usage: \qml import org.kde.kirigami

<a href="classShadowedImage.html" class="el"
title="An image with a shadow.">ShadowedImage</a> { source:
'qrc:/myKoolGearPicture.png'

radius: 20

shadow.size: 20 shadow.xOffset: 5 shadow.yOffset: 5

border.width: 2 border.color: Kirigami.Theme.textColor

corners.topLeftRadius: 4 corners.topRightRadius: 5
corners.bottomLeftRadius: 2 corners.bottomRightRadius: 10 } \endqml

Since  
5.69

Definition at line
<a href="ShadowedImage_8qml_source.html#l00045" class="el">45</a> of
file <a href="ShadowedImage_8qml_source.html"
class="el">ShadowedImage.qml</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="abf7468555347708fffe5210dc2cac507"></span>

## <span class="permalink">[◆ ](#abf7468555347708fffe5210dc2cac507)</span>asynchronous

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
<td class="memname">alias ShadowedImage::asynchronous</td>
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

This property sets whether this image should be loaded asynchronously.

\qmlproperty bool asynchronous

Set this to false if you want the main thread to load the image, which
blocks it until the image is loaded. Setting this to true loads the
image in a separate thread which is useful when maintaining a responsive
user interface is more desirable than having images immediately visible.

See also  
Image::asynchronous

Definition at line
<a href="ShadowedImage_8qml_source.html#l00107" class="el">107</a> of
file <a href="ShadowedImage_8qml_source.html"
class="el">ShadowedImage.qml</a>.

</div>

</div>

<span id="af89edc5301b4ce9eb15505a0c22233bf"></span>

## <span class="permalink">[◆ ](#af89edc5301b4ce9eb15505a0c22233bf)</span>border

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
<td class="memname">alias ShadowedImage::border</td>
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

This property holds the border's properties of the image.

\qmlproperty real ShadowedImage::border.width \qmlproperty real
ShadowedImage::border.color

See also  
<a href="classShadowedRectangle.html#ada27707c0139391160206ce89a3fc490"
class="el"
title="This property holds the border&#39;s grouped property.">ShadowedRectangle::border</a>

Definition at line
<a href="ShadowedImage_8qml_source.html#l00080" class="el">80</a> of
file <a href="ShadowedImage_8qml_source.html"
class="el">ShadowedImage.qml</a>.

</div>

</div>

<span id="ae8fd5d67d5ab7cc0fa5ca7590598393b"></span>

## <span class="permalink">[◆ ](#ae8fd5d67d5ab7cc0fa5ca7590598393b)</span>color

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
<td class="memname">alias ShadowedImage::color</td>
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

This property holds the color that will be underneath the image.

\qmlproperty color
<a href="#ae8fd5d67d5ab7cc0fa5ca7590598393b" class="el"
title="This property holds the color that will be underneath the image.">ShadowedImage::color</a>

This will be visible if the image has transparency.

See also  
<a href="classShadowedRectangle.html#abde52493bc5335585e6cc91b4e341bf7"
class="el"
title="This property holds the radii of the rectangle&#39;s corners.">ShadowedRectangle::radius</a>

Definition at line
<a href="ShadowedImage_8qml_source.html#l00056" class="el">56</a> of
file <a href="ShadowedImage_8qml_source.html"
class="el">ShadowedImage.qml</a>.

</div>

</div>

<span id="ab3ccdbc6cb8ec1e689567f18b88a93cb"></span>

## <span class="permalink">[◆ ](#ab3ccdbc6cb8ec1e689567f18b88a93cb)</span>corners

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
<td class="memname">alias ShadowedImage::corners</td>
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

This property holds the corner radius properties of the image.

\qmlproperty real ShadowedImage::corners.topLeftRadius \qmlproperty real
ShadowedImage::corners.topRightRadius \qmlproperty real
ShadowedImage::corners.bottomLeftRadius \qmlproperty real
ShadowedImage::corners.bottomRightRadius

See also  
<a href="classShadowedRectangle.html#af30a7e15ab7675d9281b317ae3ec5126"
class="el"
title="This property holds the corners grouped property.">ShadowedRectangle::corners</a>

Definition at line
<a href="ShadowedImage_8qml_source.html#l00089" class="el">89</a> of
file <a href="ShadowedImage_8qml_source.html"
class="el">ShadowedImage.qml</a>.

</div>

</div>

<span id="ab9366c864c7d8b79792d5ca3f9256d18"></span>

## <span class="permalink">[◆ ](#ab9366c864c7d8b79792d5ca3f9256d18)</span>fillMode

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
<td class="memname">alias ShadowedImage::fillMode</td>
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

This property defines what happens when the source image has a different
size than the item.

\qmlproperty int fillMode

See also  
Image::fillMode

Definition at line
<a href="ShadowedImage_8qml_source.html#l00114" class="el">114</a> of
file <a href="ShadowedImage_8qml_source.html"
class="el">ShadowedImage.qml</a>.

</div>

</div>

<span id="aab8af42fc68681593ead6bf65236f7e2"></span>

## <span class="permalink">[◆ ](#aab8af42fc68681593ead6bf65236f7e2)</span>mipmap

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
<td class="memname">alias ShadowedImage::mipmap</td>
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

This property holds whether the image uses mipmap filtering when scaled
or transformed.

\qmlproperty bool mipmap

See also  
Image::mipmap

Definition at line
<a href="ShadowedImage_8qml_source.html#l00121" class="el">121</a> of
file <a href="ShadowedImage_8qml_source.html"
class="el">ShadowedImage.qml</a>.

</div>

</div>

<span id="a03b06a88d6c7bfc599ffabfc10eca7c2"></span>

## <span class="permalink">[◆ ](#a03b06a88d6c7bfc599ffabfc10eca7c2)</span>radius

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
<td class="memname">alias ShadowedImage::radius</td>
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

This property holds the corner radius of the image.

\qmlproperty real
<a href="#a03b06a88d6c7bfc599ffabfc10eca7c2" class="el"
title="This property holds the corner radius of the image.">ShadowedImage::radius</a>

See also  
<a href="classShadowedRectangle.html#abde52493bc5335585e6cc91b4e341bf7"
class="el"
title="This property holds the radii of the rectangle&#39;s corners.">ShadowedRectangle::radius</a>

Definition at line
<a href="ShadowedImage_8qml_source.html#l00063" class="el">63</a> of
file <a href="ShadowedImage_8qml_source.html"
class="el">ShadowedImage.qml</a>.

</div>

</div>

<span id="a0a4f7debefa926e21eed32ac7bce218c"></span>

## <span class="permalink">[◆ ](#a0a4f7debefa926e21eed32ac7bce218c)</span>shadow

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
<td class="memname">alias ShadowedImage::shadow</td>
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

This property holds shadow's properties group.

\qmlproperty real ShadowedImage::shadow.size \qmlproperty real
ShadowedImage::shadow.xOffset \qmlproperty real
ShadowedImage::shadow.yOffset \qmlproperty real
ShadowedImage::shadow.color

See also  
<a href="classShadowedRectangle.html#ae4668c4ff7ccbecef995bea74ace6ce7"
class="el"
title="This property group holds the shadow&#39;s properties.">ShadowedRectangle::shadow</a>

Definition at line
<a href="ShadowedImage_8qml_source.html#l00073" class="el">73</a> of
file <a href="ShadowedImage_8qml_source.html"
class="el">ShadowedImage.qml</a>.

</div>

</div>

<span id="a6f03084b92822765437e194c5b8891bc"></span>

## <span class="permalink">[◆ ](#a6f03084b92822765437e194c5b8891bc)</span>source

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
<td class="memname">alias ShadowedImage::source</td>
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

This property holds the source of the image.

\qmlproperty var <a href="#a6f03084b92822765437e194c5b8891bc" class="el"
title="This property holds the source of the image.">ShadowedImage::source</a>

See also  
Image::source

Definition at line
<a href="ShadowedImage_8qml_source.html#l00095" class="el">95</a> of
file <a href="ShadowedImage_8qml_source.html"
class="el">ShadowedImage.qml</a>.

</div>

</div>

<span id="a7e3eec4378ff7e144074bf00684a37af"></span>

## <span class="permalink">[◆ ](#a7e3eec4378ff7e144074bf00684a37af)</span>sourceSize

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
<td class="memname">alias ShadowedImage::sourceSize</td>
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

This property holds the scaled width and height of the full-frame image.

See also  
Image::sourceSize

Definition at line
<a href="ShadowedImage_8qml_source.html#l00126" class="el">126</a> of
file <a href="ShadowedImage_8qml_source.html"
class="el">ShadowedImage.qml</a>.

</div>

</div>

<span id="ad97e7fb160ef275f3814976f20e9687f"></span>

## <span class="permalink">[◆ ](#ad97e7fb160ef275f3814976f20e9687f)</span>status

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
<td class="memname">alias ShadowedImage::status</td>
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

This property holds the status of image loading.

See also  
Image::status

<!-- -->

Since  
6.5

<!-- -->

Remarks  
This property is read-only

Definition at line
<a href="ShadowedImage_8qml_source.html#l00133" class="el">133</a> of
file <a href="ShadowedImage_8qml_source.html"
class="el">ShadowedImage.qml</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following file:

- <a href="ShadowedImage_8qml_source.html"
  class="el">ShadowedImage.qml</a>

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
