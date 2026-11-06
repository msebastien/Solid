<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# KirigamiWheelEvent

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=KirigamiWheelEvent)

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

KirigamiWheelEvent Class Reference

</div>

</div>

</div>

<div class="contents">

`#include <`<a href="wheelhandler_8h_source.html"
class="el"><code>wheelhandler.h</code></a>`>`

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
<tr id="r_ab737a55a9737ae9c0edd49db60b9fca2"
class="memitem:ab737a55a9737ae9c0edd49db60b9fca2">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#ab737a55a9737ae9c0edd49db60b9fca2"
class="el">accepted</a></td>
</tr>
<tr id="r_a29c88b2c8b9f80ae02213501ce826e0e"
class="memitem:a29c88b2c8b9f80ae02213501ce826e0e">
<td class="memItemLeft">QPointF </td>
<td class="memItemRight"><a href="#a29c88b2c8b9f80ae02213501ce826e0e"
class="el">angleDelta</a></td>
</tr>
<tr id="r_a5487e56fc71f67814155cf2acbe3d407"
class="memitem:a5487e56fc71f67814155cf2acbe3d407">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#a5487e56fc71f67814155cf2acbe3d407"
class="el">buttons</a></td>
</tr>
<tr id="r_a5ff388f90a62408bb3f4f30e24468034"
class="memitem:a5ff388f90a62408bb3f4f30e24468034">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a5ff388f90a62408bb3f4f30e24468034"
class="el">inverted</a></td>
</tr>
<tr id="r_aa4f7fd4cec89e55976fa80ef85d290ea"
class="memitem:aa4f7fd4cec89e55976fa80ef85d290ea">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#aa4f7fd4cec89e55976fa80ef85d290ea"
class="el">modifiers</a></td>
</tr>
<tr id="r_a202efcad21a7f4125d6d2010383599e1"
class="memitem:a202efcad21a7f4125d6d2010383599e1">
<td class="memItemLeft">QPointF </td>
<td class="memItemRight"><a href="#a202efcad21a7f4125d6d2010383599e1"
class="el">pixelDelta</a></td>
</tr>
<tr id="r_aa51b836cd2a83a046fec7974a8858cac"
class="memitem:aa51b836cd2a83a046fec7974a8858cac">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#aa51b836cd2a83a046fec7974a8858cac"
class="el">x</a></td>
</tr>
<tr id="r_a99c79c53e723f7a0c31b7b2028894cf8"
class="memitem:a99c79c53e723f7a0c31b7b2028894cf8">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#a99c79c53e723f7a0c31b7b2028894cf8"
class="el">y</a></td>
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
<tr id="r_a386ffdef46dfcd18c40e515a1136737c"
class="memitem:a386ffdef46dfcd18c40e515a1136737c">
<td class="memItemLeft"> </td>
<td class="memItemRight"><a href="#a386ffdef46dfcd18c40e515a1136737c"
class="el">KirigamiWheelEvent</a> (QObject *parent=nullptr)</td>
</tr>
<tr id="r_a772ef3696bab51378e3dab83a441e8d2"
class="memitem:a772ef3696bab51378e3dab83a441e8d2">
<td class="memItemLeft">QPointF </td>
<td class="memItemRight"><a href="#a772ef3696bab51378e3dab83a441e8d2"
class="el">angleDelta</a> () const</td>
</tr>
<tr id="r_a77ece3d85a0dfde08693f6f024160b82"
class="memitem:a77ece3d85a0dfde08693f6f024160b82">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#a77ece3d85a0dfde08693f6f024160b82"
class="el">buttons</a> () const</td>
</tr>
<tr id="r_acd74824bfa55a2acab057ed956c64866"
class="memitem:acd74824bfa55a2acab057ed956c64866">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#acd74824bfa55a2acab057ed956c64866"
class="el">initializeFromEvent</a> (QWheelEvent *event)</td>
</tr>
<tr id="r_a5ed1e7cb2534bd7e867e0d2fb9e8dda3"
class="memitem:a5ed1e7cb2534bd7e867e0d2fb9e8dda3">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a5ed1e7cb2534bd7e867e0d2fb9e8dda3"
class="el">inverted</a> () const</td>
</tr>
<tr id="r_a9b5b239b6d12b72708a0ce7b6368d645"
class="memitem:a9b5b239b6d12b72708a0ce7b6368d645">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a9b5b239b6d12b72708a0ce7b6368d645"
class="el">isAccepted</a> ()</td>
</tr>
<tr id="r_a7603c208c6f76bec7addb8336007114f"
class="memitem:a7603c208c6f76bec7addb8336007114f">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#a7603c208c6f76bec7addb8336007114f"
class="el">modifiers</a> () const</td>
</tr>
<tr id="r_a74566f30a2d86202e02b49849780fa07"
class="memitem:a74566f30a2d86202e02b49849780fa07">
<td class="memItemLeft">QPointF </td>
<td class="memItemRight"><a href="#a74566f30a2d86202e02b49849780fa07"
class="el">pixelDelta</a> () const</td>
</tr>
<tr id="r_ac604e0db4a2d2c8f4122fc8067df53f6"
class="memitem:ac604e0db4a2d2c8f4122fc8067df53f6">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#ac604e0db4a2d2c8f4122fc8067df53f6"
class="el">setAccepted</a> (bool accepted)</td>
</tr>
<tr id="r_a1689d314713863bb85c3dcd3806f837f"
class="memitem:a1689d314713863bb85c3dcd3806f837f">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#a1689d314713863bb85c3dcd3806f837f"
class="el">x</a> () const</td>
</tr>
<tr id="r_aa9e7e7b564db00ff5086a115a29a63d7"
class="memitem:aa9e7e7b564db00ff5086a115a29a63d7">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#aa9e7e7b564db00ff5086a115a29a63d7"
class="el">y</a> () const</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

Describes the mouse wheel event.

\qmltype WheelEvent \inqmlmodule org.kde.kirigami

Definition at line
<a href="wheelhandler_8h_source.html#l00031" class="el">31</a> of file
<a href="wheelhandler_8h_source.html" class="el">wheelhandler.h</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="ab737a55a9737ae9c0edd49db60b9fca2"></span>

## <span class="permalink">[◆ ](#ab737a55a9737ae9c0edd49db60b9fca2)</span>accepted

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
<td class="memname">bool KirigamiWheelEvent::accepted</td>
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

\qmlproperty bool WheelEvent::accepted

If set, the event shouldn't be managed anymore, for instance it can be
used to block the handler to manage the scroll of a view on some
scenarios.

<div class="fragment">

<div class="line">

<span class="comment">// This handler handles automatically the scroll
of</span>

</div>

<div class="line">

<span class="comment">// flickableItem, unless Ctrl is pressed, in this
case the</span>

</div>

<div class="line">

<span class="comment">// app has custom code to handle Ctrl+wheel
zooming</span>

</div>

<div class="line">

Kirigami.WheelHandler {

</div>

<div class="line">

target: flickableItem

</div>

<div class="line">

blockTargetWheel: <span class="keyword">true</span>

</div>

<div class="line">

scrollFlickableTarget: <span class="keyword">true</span>

</div>

<div class="line">

onWheel: {

</div>

<div class="line">

<span class="keywordflow">if</span> (wheel.modifiers &
Qt.ControlModifier) {

</div>

<div class="line">

wheel.accepted = <span class="keyword">true</span>;

</div>

<div class="line">

<span class="comment">// Handle scaling of the view</span>

</div>

<div class="line">

}

</div>

<div class="line">

}

</div>

<div class="line">

}

</div>

</div>

Definition at line
<a href="wheelhandler_8h_source.html#l00122" class="el">122</a> of file
<a href="wheelhandler_8h_source.html" class="el">wheelhandler.h</a>.

</div>

</div>

<span id="a29c88b2c8b9f80ae02213501ce826e0e"></span>

## <span class="permalink">[◆ ](#a29c88b2c8b9f80ae02213501ce826e0e)</span>angleDelta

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
<td class="memname">QPointF KirigamiWheelEvent::angleDelta</td>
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

\qmlproperty point WheelEvent::angleDelta

The distance the wheel is rotated in degrees. The x and y coordinates
indicate the horizontal and vertical wheels respectively. A positive
value indicates it was rotated up/right, negative, bottom/left This
value is more likely to be set in traditional mice.

Definition at line
<a href="wheelhandler_8h_source.html#l00059" class="el">59</a> of file
<a href="wheelhandler_8h_source.html" class="el">wheelhandler.h</a>.

</div>

</div>

<span id="a5487e56fc71f67814155cf2acbe3d407"></span>

## <span class="permalink">[◆ ](#a5487e56fc71f67814155cf2acbe3d407)</span>buttons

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
<td class="memname">int KirigamiWheelEvent::buttons</td>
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

\qmlproperty int WheelEvent::buttons

It contains an OR combination of the buttons that were pressed during
the wheel, they can be: \list

- Qt.LeftButton
- Qt.MiddleButton
- Qt.RightButton \endlist

Definition at line
<a href="wheelhandler_8h_source.html#l00078" class="el">78</a> of file
<a href="wheelhandler_8h_source.html" class="el">wheelhandler.h</a>.

</div>

</div>

<span id="a5ff388f90a62408bb3f4f30e24468034"></span>

## <span class="permalink">[◆ ](#a5ff388f90a62408bb3f4f30e24468034)</span>inverted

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
<td class="memname">bool KirigamiWheelEvent::inverted</td>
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

\qmlproperty bool WheelEvent::inverted

Whether the delta values are inverted On some platformsthe returned
delta are inverted, so positive values would mean bottom/left

Definition at line
<a href="wheelhandler_8h_source.html#l00097" class="el">97</a> of file
<a href="wheelhandler_8h_source.html" class="el">wheelhandler.h</a>.

</div>

</div>

<span id="aa4f7fd4cec89e55976fa80ef85d290ea"></span>

## <span class="permalink">[◆ ](#aa4f7fd4cec89e55976fa80ef85d290ea)</span>modifiers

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
<td class="memname">int KirigamiWheelEvent::modifiers</td>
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

\qmlproperty int WheelEvent::modifiers

Keyboard modifiers that were pressed during the wheel event, such as:
Qt.NoModifier (default, no modifiers) Qt.ControlModifier
Qt.ShiftModifier ...

Definition at line
<a href="wheelhandler_8h_source.html#l00089" class="el">89</a> of file
<a href="wheelhandler_8h_source.html" class="el">wheelhandler.h</a>.

</div>

</div>

<span id="a202efcad21a7f4125d6d2010383599e1"></span>

## <span class="permalink">[◆ ](#a202efcad21a7f4125d6d2010383599e1)</span>pixelDelta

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
<td class="memname">QPointF KirigamiWheelEvent::pixelDelta</td>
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

\qmlproperty point WheelEvent::pixelDelta

Provides the delta in screen pixels available on high resolution
trackpads.

Definition at line
<a href="wheelhandler_8h_source.html#l00066" class="el">66</a> of file
<a href="wheelhandler_8h_source.html" class="el">wheelhandler.h</a>.

</div>

</div>

<span id="aa51b836cd2a83a046fec7974a8858cac"></span>

## <span class="permalink">[◆ ](#aa51b836cd2a83a046fec7974a8858cac)</span>x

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
<td class="memname">qreal KirigamiWheelEvent::x</td>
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

\qmlproperty double WheelEvent::x

X coordinate of the mouse pointer.

Definition at line
<a href="wheelhandler_8h_source.html#l00042" class="el">42</a> of file
<a href="wheelhandler_8h_source.html" class="el">wheelhandler.h</a>.

</div>

</div>

<span id="a99c79c53e723f7a0c31b7b2028894cf8"></span>

## <span class="permalink">[◆ ](#a99c79c53e723f7a0c31b7b2028894cf8)</span>y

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
<td class="memname">qreal KirigamiWheelEvent::y</td>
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

\qmlproperty double WheelEvent::y

Y coordinate of the mouse pointer.

Definition at line
<a href="wheelhandler_8h_source.html#l00049" class="el">49</a> of file
<a href="wheelhandler_8h_source.html" class="el">wheelhandler.h</a>.

</div>

</div>

<span id="doc-constructors"></span>

## Constructor & Destructor Documentation

<span id="a386ffdef46dfcd18c40e515a1136737c"></span>

## <span class="permalink">[◆ ](#a386ffdef46dfcd18c40e515a1136737c)</span>KirigamiWheelEvent()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| KirigamiWheelEvent::KirigamiWheelEvent | ( | QObject \* | <span class="paramname">*parent*</span><span class="paramdefsep"> = </span><span class="paramdefval">nullptr</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="wheelhandler_8cpp_source.html#l00014" class="el">14</a> of file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="a564c2281db09fb5cc22d00e97ed98ade"></span>

## <span class="permalink">[◆ ](#a564c2281db09fb5cc22d00e97ed98ade)</span>~KirigamiWheelEvent()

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
<td class="memname">KirigamiWheelEvent::~KirigamiWheelEvent</td>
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
<a href="wheelhandler_8cpp_source.html#l00019" class="el">19</a> of file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a772ef3696bab51378e3dab83a441e8d2"></span>

## <span class="permalink">[◆ ](#a772ef3696bab51378e3dab83a441e8d2)</span>angleDelta()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QPointF KirigamiWheelEvent::angleDelta | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="wheelhandler_8cpp_source.html#l00045" class="el">45</a> of file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="a77ece3d85a0dfde08693f6f024160b82"></span>

## <span class="permalink">[◆ ](#a77ece3d85a0dfde08693f6f024160b82)</span>buttons()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| int KirigamiWheelEvent::buttons | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="wheelhandler_8cpp_source.html#l00055" class="el">55</a> of file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="acd74824bfa55a2acab057ed956c64866"></span>

## <span class="permalink">[◆ ](#acd74824bfa55a2acab057ed956c64866)</span>initializeFromEvent()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void KirigamiWheelEvent::initializeFromEvent | ( | QWheelEvent \* | <span class="paramname">*event*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="wheelhandler_8cpp_source.html#l00023" class="el">23</a> of file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="a5ed1e7cb2534bd7e867e0d2fb9e8dda3"></span>

## <span class="permalink">[◆ ](#a5ed1e7cb2534bd7e867e0d2fb9e8dda3)</span>inverted()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool KirigamiWheelEvent::inverted | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="wheelhandler_8cpp_source.html#l00065" class="el">65</a> of file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="a9b5b239b6d12b72708a0ce7b6368d645"></span>

## <span class="permalink">[◆ ](#a9b5b239b6d12b72708a0ce7b6368d645)</span>isAccepted()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool KirigamiWheelEvent::isAccepted | ( | <span class="paramname"></span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="wheelhandler_8cpp_source.html#l00070" class="el">70</a> of file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="a7603c208c6f76bec7addb8336007114f"></span>

## <span class="permalink">[◆ ](#a7603c208c6f76bec7addb8336007114f)</span>modifiers()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| int KirigamiWheelEvent::modifiers | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="wheelhandler_8cpp_source.html#l00060" class="el">60</a> of file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="a74566f30a2d86202e02b49849780fa07"></span>

## <span class="permalink">[◆ ](#a74566f30a2d86202e02b49849780fa07)</span>pixelDelta()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QPointF KirigamiWheelEvent::pixelDelta | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="wheelhandler_8cpp_source.html#l00050" class="el">50</a> of file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="ac604e0db4a2d2c8f4122fc8067df53f6"></span>

## <span class="permalink">[◆ ](#ac604e0db4a2d2c8f4122fc8067df53f6)</span>setAccepted()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void KirigamiWheelEvent::setAccepted | ( | bool | <span class="paramname">*accepted*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="wheelhandler_8cpp_source.html#l00075" class="el">75</a> of file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="a1689d314713863bb85c3dcd3806f837f"></span>

## <span class="permalink">[◆ ](#a1689d314713863bb85c3dcd3806f837f)</span>x()

<div class="memitem">

<div class="memproto">

|                             |     |                                 |     |       |
|-----------------------------|-----|---------------------------------|-----|-------|
| qreal KirigamiWheelEvent::x | (   | <span class="paramname"></span> | )   | const |

</div>

<div class="memdoc">

Definition at line
<a href="wheelhandler_8cpp_source.html#l00035" class="el">35</a> of file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="aa9e7e7b564db00ff5086a115a29a63d7"></span>

## <span class="permalink">[◆ ](#aa9e7e7b564db00ff5086a115a29a63d7)</span>y()

<div class="memitem">

<div class="memproto">

|                             |     |                                 |     |       |
|-----------------------------|-----|---------------------------------|-----|-------|
| qreal KirigamiWheelEvent::y | (   | <span class="paramname"></span> | )   | const |

</div>

<div class="memdoc">

Definition at line
<a href="wheelhandler_8cpp_source.html#l00040" class="el">40</a> of file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="wheelhandler_8h_source.html" class="el">wheelhandler.h</a>
- <a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>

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
