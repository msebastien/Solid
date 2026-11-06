<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# WheelHandler

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=WheelHandler)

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

WheelHandler Class Reference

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
<tr id="r_ade56d87aa85260900ee9fd447578f435"
class="memitem:ade56d87aa85260900ee9fd447578f435">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#ade56d87aa85260900ee9fd447578f435"
class="el">blockTargetWheel</a></td>
</tr>
<tr id="r_a185632eb5b351fb32ee503e77f159dd8"
class="memitem:a185632eb5b351fb32ee503e77f159dd8">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a185632eb5b351fb32ee503e77f159dd8"
class="el">filterMouseEvents</a></td>
</tr>
<tr id="r_a29e5a527cbed2ecc8925576fde973a2c"
class="memitem:a29e5a527cbed2ecc8925576fde973a2c">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#a29e5a527cbed2ecc8925576fde973a2c"
class="el">horizontalStepSize</a></td>
</tr>
<tr id="r_a6f5a072c0bcc17c7dbe3b8e4a81485f8"
class="memitem:a6f5a072c0bcc17c7dbe3b8e4a81485f8">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a6f5a072c0bcc17c7dbe3b8e4a81485f8"
class="el">keyNavigationEnabled</a></td>
</tr>
<tr id="r_a45a86f1a813aab790c4143d716490d67"
class="memitem:a45a86f1a813aab790c4143d716490d67">
<td class="memItemLeft">Qt::KeyboardModifiers </td>
<td class="memItemRight"><a href="#a45a86f1a813aab790c4143d716490d67"
class="el">pageScrollModifiers</a></td>
</tr>
<tr id="r_adb2cded2abba9484cee0380d23c2a063"
class="memitem:adb2cded2abba9484cee0380d23c2a063">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#adb2cded2abba9484cee0380d23c2a063"
class="el">scrollFlickableTarget</a></td>
</tr>
<tr id="r_a870293451c11cb0a93bc2ccb02a63ca3"
class="memitem:a870293451c11cb0a93bc2ccb02a63ca3">
<td class="memItemLeft">QML_ELEMENTQQuickItem * </td>
<td class="memItemRight"><a href="#a870293451c11cb0a93bc2ccb02a63ca3"
class="el">target</a></td>
</tr>
<tr id="r_ab7663ff90a66160591afbf24dad71e82"
class="memitem:ab7663ff90a66160591afbf24dad71e82">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#ab7663ff90a66160591afbf24dad71e82"
class="el">verticalStepSize</a></td>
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
<tr id="r_a5b8f13c64aa6d4218b74969a1c97105b"
class="memitem:a5b8f13c64aa6d4218b74969a1c97105b">
<td class="memItemLeft"><span
id="a5b8f13c64aa6d4218b74969a1c97105b"></span> void </td>
<td class="memItemRight"><strong>blockTargetWheelChanged</strong>
()</td>
</tr>
<tr id="r_a51427c212303865b75a27689245bad87"
class="memitem:a51427c212303865b75a27689245bad87">
<td class="memItemLeft"><span
id="a51427c212303865b75a27689245bad87"></span> void </td>
<td class="memItemRight"><strong>filterMouseEventsChanged</strong>
()</td>
</tr>
<tr id="r_aac6b71a617d007978ea9ae3d20914d4a"
class="memitem:aac6b71a617d007978ea9ae3d20914d4a">
<td class="memItemLeft"><span
id="aac6b71a617d007978ea9ae3d20914d4a"></span> void </td>
<td class="memItemRight"><strong>horizontalStepSizeChanged</strong>
()</td>
</tr>
<tr id="r_af6d4cd7f558101622e7986fcb25e2efc"
class="memitem:af6d4cd7f558101622e7986fcb25e2efc">
<td class="memItemLeft"><span
id="af6d4cd7f558101622e7986fcb25e2efc"></span> void </td>
<td class="memItemRight"><strong>keyNavigationEnabledChanged</strong>
()</td>
</tr>
<tr id="r_a390b6386bfcf2447b9dba96eeae81a5e"
class="memitem:a390b6386bfcf2447b9dba96eeae81a5e">
<td class="memItemLeft"><span
id="a390b6386bfcf2447b9dba96eeae81a5e"></span> void </td>
<td class="memItemRight"><strong>pageScrollModifiersChanged</strong>
()</td>
</tr>
<tr id="r_a24bd6e79ba24e5b66cd0a394426d7d60"
class="memitem:a24bd6e79ba24e5b66cd0a394426d7d60">
<td class="memItemLeft"><span
id="a24bd6e79ba24e5b66cd0a394426d7d60"></span> void </td>
<td class="memItemRight"><strong>scrollFlickableTargetChanged</strong>
()</td>
</tr>
<tr id="r_a2ec381b35bded2c0619fb7293bcca671"
class="memitem:a2ec381b35bded2c0619fb7293bcca671">
<td class="memItemLeft"><span
id="a2ec381b35bded2c0619fb7293bcca671"></span> void </td>
<td class="memItemRight"><strong>targetChanged</strong> ()</td>
</tr>
<tr id="r_a8ee7597d2247e1ea4016d5928d9dff46"
class="memitem:a8ee7597d2247e1ea4016d5928d9dff46">
<td class="memItemLeft"><span
id="a8ee7597d2247e1ea4016d5928d9dff46"></span> void </td>
<td class="memItemRight"><strong>verticalStepSizeChanged</strong>
()</td>
</tr>
<tr id="r_a8ca2b54366cc72d572001cd2ba9c2616"
class="memitem:a8ca2b54366cc72d572001cd2ba9c2616">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a8ca2b54366cc72d572001cd2ba9c2616"
class="el">wheel</a> (<a href="classKirigamiWheelEvent.html"
class="el">KirigamiWheelEvent</a> *wheel)</td>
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
<tr id="r_a534f4ed7297289d486d6f6feb967c2f9"
class="memitem:a534f4ed7297289d486d6f6feb967c2f9">
<td class="memItemLeft"> </td>
<td class="memItemRight"><a href="#a534f4ed7297289d486d6f6feb967c2f9"
class="el">WheelHandler</a> (QObject *parent=nullptr)</td>
</tr>
<tr id="r_af17ac383d01ad6239bdb068353ab0e4c"
class="memitem:af17ac383d01ad6239bdb068353ab0e4c">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#af17ac383d01ad6239bdb068353ab0e4c"
class="el">filterMouseEvents</a> () const</td>
</tr>
<tr id="r_ab9945afb6ba2d52904b4f8a387e37bd1"
class="memitem:ab9945afb6ba2d52904b4f8a387e37bd1">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#ab9945afb6ba2d52904b4f8a387e37bd1"
class="el">horizontalStepSize</a> () const</td>
</tr>
<tr id="r_a5925d609293c4590b97f915e8aeff096"
class="memitem:a5925d609293c4590b97f915e8aeff096">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a5925d609293c4590b97f915e8aeff096"
class="el">keyNavigationEnabled</a> () const</td>
</tr>
<tr id="r_a9410678fa4a882db1bd2dc370f0b7021"
class="memitem:a9410678fa4a882db1bd2dc370f0b7021">
<td class="memItemLeft">Qt::KeyboardModifiers </td>
<td class="memItemRight"><a href="#a9410678fa4a882db1bd2dc370f0b7021"
class="el">pageScrollModifiers</a> () const</td>
</tr>
<tr id="r_ae3dee2db6d207da231ab94eb7fc8a792"
class="memitem:ae3dee2db6d207da231ab94eb7fc8a792">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#ae3dee2db6d207da231ab94eb7fc8a792"
class="el">resetHorizontalStepSize</a> ()</td>
</tr>
<tr id="r_aeab177b61a12f0d0e9a8fa88a739c92d"
class="memitem:aeab177b61a12f0d0e9a8fa88a739c92d">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#aeab177b61a12f0d0e9a8fa88a739c92d"
class="el">resetPageScrollModifiers</a> ()</td>
</tr>
<tr id="r_a1511ac495f1b5d11eef58ac4a01db3ee"
class="memitem:a1511ac495f1b5d11eef58ac4a01db3ee">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a1511ac495f1b5d11eef58ac4a01db3ee"
class="el">resetVerticalStepSize</a> ()</td>
</tr>
<tr id="r_a7b1fd0eb8e508680460c83972e1dcc49"
class="memitem:a7b1fd0eb8e508680460c83972e1dcc49">
<td class="memItemLeft">Q_INVOKABLE bool </td>
<td class="memItemRight"><a href="#a7b1fd0eb8e508680460c83972e1dcc49"
class="el">scrollDown</a> (qreal stepSize=-1)</td>
</tr>
<tr id="r_adafa43c30011576f13d336c69ba3d4ac"
class="memitem:adafa43c30011576f13d336c69ba3d4ac">
<td class="memItemLeft">Q_INVOKABLE bool </td>
<td class="memItemRight"><a href="#adafa43c30011576f13d336c69ba3d4ac"
class="el">scrollLeft</a> (qreal stepSize=-1)</td>
</tr>
<tr id="r_a871e0d043e145ab713782b5f7ed21fd5"
class="memitem:a871e0d043e145ab713782b5f7ed21fd5">
<td class="memItemLeft">Q_INVOKABLE bool </td>
<td class="memItemRight"><a href="#a871e0d043e145ab713782b5f7ed21fd5"
class="el">scrollRight</a> (qreal stepSize=-1)</td>
</tr>
<tr id="r_ab943e43e5785b17a8256699389cac7b3"
class="memitem:ab943e43e5785b17a8256699389cac7b3">
<td class="memItemLeft">Q_INVOKABLE bool </td>
<td class="memItemRight"><a href="#ab943e43e5785b17a8256699389cac7b3"
class="el">scrollUp</a> (qreal stepSize=-1)</td>
</tr>
<tr id="r_a69f3d65534f6019f1d8fd2f689ffaece"
class="memitem:a69f3d65534f6019f1d8fd2f689ffaece">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a69f3d65534f6019f1d8fd2f689ffaece"
class="el">setFilterMouseEvents</a> (bool enabled)</td>
</tr>
<tr id="r_a21ae778316d062cf969994f4a58beafc"
class="memitem:a21ae778316d062cf969994f4a58beafc">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a21ae778316d062cf969994f4a58beafc"
class="el">setHorizontalStepSize</a> (qreal stepSize)</td>
</tr>
<tr id="r_a6c00bbdc91f7009cc7664ee9b4a32a92"
class="memitem:a6c00bbdc91f7009cc7664ee9b4a32a92">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a6c00bbdc91f7009cc7664ee9b4a32a92"
class="el">setKeyNavigationEnabled</a> (bool enabled)</td>
</tr>
<tr id="r_ae34816676117ed50b8755871c8fa67ce"
class="memitem:ae34816676117ed50b8755871c8fa67ce">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#ae34816676117ed50b8755871c8fa67ce"
class="el">setPageScrollModifiers</a> (Qt::KeyboardModifiers
modifiers)</td>
</tr>
<tr id="r_ae300b832806383e0d84aacc8c9d71995"
class="memitem:ae300b832806383e0d84aacc8c9d71995">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#ae300b832806383e0d84aacc8c9d71995"
class="el">setTarget</a> (QQuickItem *target)</td>
</tr>
<tr id="r_a728a0b53e88223d68fad47a6aa96a0f5"
class="memitem:a728a0b53e88223d68fad47a6aa96a0f5">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a728a0b53e88223d68fad47a6aa96a0f5"
class="el">setVerticalStepSize</a> (qreal stepSize)</td>
</tr>
<tr id="r_ab803963ca4b4dd62f9c8af80d20dadc8"
class="memitem:ab803963ca4b4dd62f9c8af80d20dadc8">
<td class="memItemLeft">QQuickItem * </td>
<td class="memItemRight"><a href="#ab803963ca4b4dd62f9c8af80d20dadc8"
class="el">target</a> () const</td>
</tr>
<tr id="r_a39e7c453f1273d5a974249bea8a98cb7"
class="memitem:a39e7c453f1273d5a974249bea8a98cb7">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#a39e7c453f1273d5a974249bea8a98cb7"
class="el">verticalStepSize</a> () const</td>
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
<tr id="r_a2568ba039bc324ae627bdc1e5c72a274"
class="memitem:a2568ba039bc324ae627bdc1e5c72a274">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a2568ba039bc324ae627bdc1e5c72a274"
class="el">eventFilter</a> (QObject *watched, QEvent *event)
override</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

Handles scrolling for a Flickable and 2 attached ScrollBars.

\qmltype <a href="classWheelHandler.html" class="el"
title="Handles scrolling for a Flickable and 2 attached ScrollBars.">WheelHandler</a>
\inqmlmodule org.kde.kirigami

<a href="classWheelHandler.html" class="el"
title="Handles scrolling for a Flickable and 2 attached ScrollBars.">WheelHandler</a>
filters events from a Flickable, a vertical ScrollBar and a horizontal
ScrollBar. Wheel and KeyPress events (when keyNavigationEnabled is true)
are used to scroll the Flickable. When filterMouseEvents is true,
<a href="classWheelHandler.html" class="el"
title="Handles scrolling for a Flickable and 2 attached ScrollBars.">WheelHandler</a>
blocks mouse button input from reaching the Flickable and sets the
interactive property of the scrollbars to false when touch input is
used.

Wheel event handling behavior: \list

- Pixel delta is ignored unless angle delta is not available because
  pixel delta scrolling is too slow. Qt Widgets doesn't use pixel delta
  either, so the default scroll speed should be consistent with Qt
  Widgets.
- When using angle delta, scroll using the step increments defined by
  verticalStepSize and horizontalStepSize.
- When one of the keyboard modifiers in pageScrollModifiers is used,
  scroll by pages.
- When using a device that doesn't use 120 angle delta unit increments
  such as a touchpad, the verticalStepSize, horizontalStepSize and page
  increments (if using page scrolling) will be multiplied by {angle
  delta / 120} to keep scrolling smooth.
- If scrolling has happened in the last 400ms, use an internal
  QQuickItem stacked over the Flickable's contentItem to catch wheel
  events and use those wheel events to scroll, if possible. This
  prevents controls inside the Flickable's contentItem that allow
  scrolling to change the value (e.g., Sliders, SpinBoxes) from
  conflicting with scrolling the page. \endlist

Common usage with a Flickable:

\quotefile wheelhandler/FlickableUsage.qml

Common usage inside of a ScrollView template:

\quotefile wheelhandler/ScrollViewUsage.qml

Definition at line
<a href="wheelhandler_8h_source.html#l00190" class="el">190</a> of file
<a href="wheelhandler_8h_source.html" class="el">wheelhandler.h</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="ade56d87aa85260900ee9fd447578f435"></span>

## <span class="permalink">[◆ ](#ade56d87aa85260900ee9fd447578f435)</span>blockTargetWheel

<div class="memitem">

<div class="memproto">

|                                     |
|-------------------------------------|
| bool WheelHandler::blockTargetWheel |

</div>

<div class="memdoc">

This property holds whether the
<a href="classWheelHandler.html" class="el"
title="Handles scrolling for a Flickable and 2 attached ScrollBars.">WheelHandler</a>
blocks all wheel events from reaching the Flickable.

\qmlproperty bool
<a href="#ade56d87aa85260900ee9fd447578f435" class="el"
title="This property holds whether the WheelHandler blocks all wheel events from reaching the Flickable.">WheelHandler::blockTargetWheel</a>

When this property is false, scrolling the Flickable with
<a href="classWheelHandler.html" class="el"
title="Handles scrolling for a Flickable and 2 attached ScrollBars.">WheelHandler</a>
will only block an event from reaching the Flickable if the Flickable is
actually scrolled by <a href="classWheelHandler.html" class="el"
title="Handles scrolling for a Flickable and 2 attached ScrollBars.">WheelHandler</a>.

Note  
Wheel events created by touchpad gestures with pixel deltas will always
be accepted no matter what. This is because they will cause the
Flickable to jump back to where scrolling started unless the events are
always accepted before they reach the Flickable.

The default value is true.

Definition at line
<a href="wheelhandler_8h_source.html#l00293" class="el">293</a> of file
<a href="wheelhandler_8h_source.html" class="el">wheelhandler.h</a>.

</div>

</div>

<span id="a185632eb5b351fb32ee503e77f159dd8"></span>

## <span class="permalink">[◆ ](#a185632eb5b351fb32ee503e77f159dd8)</span>filterMouseEvents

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
<td class="memname">bool WheelHandler::filterMouseEvents</td>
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

This property holds whether the
<a href="classWheelHandler.html" class="el"
title="Handles scrolling for a Flickable and 2 attached ScrollBars.">WheelHandler</a>
filters mouse events like a Qt Quick Controls ScrollView would.

\qmlproperty bool
<a href="#a185632eb5b351fb32ee503e77f159dd8" class="el"
title="This property holds whether the WheelHandler filters mouse events like a Qt Quick Controls ScrollView...">WheelHandler::filterMouseEvents</a>

Touch events are allowed to flick the view and they make the scrollbars
not interactive.

Mouse events are not allowed to flick the view and they make the
scrollbars interactive.

Hover events on the scrollbars and wheel events on anything also make
the scrollbars interactive when this property is set to true.

The default value is `false`.

Since  
5.89

Definition at line
<a href="wheelhandler_8h_source.html#l00255" class="el">255</a> of file
<a href="wheelhandler_8h_source.html" class="el">wheelhandler.h</a>.

</div>

</div>

<span id="a29e5a527cbed2ecc8925576fde973a2c"></span>

## <span class="permalink">[◆ ](#a29e5a527cbed2ecc8925576fde973a2c)</span>horizontalStepSize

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
<td class="memname">qreal WheelHandler::horizontalStepSize</td>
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

This property holds the horizontal step size.

\qmlproperty double
<a href="#a29e5a527cbed2ecc8925576fde973a2c" class="el"
title="This property holds the horizontal step size.">WheelHandler::horizontalStepSize</a>

The default value is equivalent to {20 \*
Qt.styleHints.wheelScrollLines}. This is consistent with the default
increment for QScrollArea.

See also  
<a href="#ab7663ff90a66160591afbf24dad71e82" class="el"
title="This property holds the vertical step size.">verticalStepSize</a>

<!-- -->

Since  
5.89

Definition at line
<a href="wheelhandler_8h_source.html#l00227" class="el">227</a> of file
<a href="wheelhandler_8h_source.html" class="el">wheelhandler.h</a>.

</div>

</div>

<span id="a6f5a072c0bcc17c7dbe3b8e4a81485f8"></span>

## <span class="permalink">[◆ ](#a6f5a072c0bcc17c7dbe3b8e4a81485f8)</span>keyNavigationEnabled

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
<td class="memname">bool WheelHandler::keyNavigationEnabled</td>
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

This property holds whether the
<a href="classWheelHandler.html" class="el"
title="Handles scrolling for a Flickable and 2 attached ScrollBars.">WheelHandler</a>
handles keyboard scrolling.

\qmlproperty bool
<a href="#a6f5a072c0bcc17c7dbe3b8e4a81485f8" class="el"
title="This property holds whether the WheelHandler handles keyboard scrolling.">WheelHandler::keyNavigationEnabled</a>

\list

- Left arrow scrolls a step to the left.
- Right arrow scrolls a step to the right.
- Up arrow scrolls a step upwards.
- Down arrow scrolls a step downwards.
- PageUp scrolls to the previous page.
- PageDown scrolls to the next page.
- Home scrolls to the beginning.
- End scrolls to the end.
- When Alt is held, scroll horizontally when using PageUp, PageDown,
  Home or End. \endlist

The default value is `false`.

Since  
5.89

Definition at line
<a href="wheelhandler_8h_source.html#l00278" class="el">278</a> of file
<a href="wheelhandler_8h_source.html" class="el">wheelhandler.h</a>.

</div>

</div>

<span id="a45a86f1a813aab790c4143d716490d67"></span>

## <span class="permalink">[◆ ](#a45a86f1a813aab790c4143d716490d67)</span>pageScrollModifiers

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
<td class="memname">Qt::KeyboardModifiers
WheelHandler::pageScrollModifiers</td>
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

This property holds the keyboard modifiers that will be used to start
page scrolling.

\qmlproperty int <a href="#a45a86f1a813aab790c4143d716490d67" class="el"
title="This property holds the keyboard modifiers that will be used to start page scrolling.">WheelHandler::pageScrollModifiers</a>

The default value is equivalent to {Qt.ControlModifier \|
Qt.ShiftModifier}. This matches QScrollBar, which uses QAbstractSlider
behavior.

Since  
5.89

Definition at line
<a href="wheelhandler_8h_source.html#l00238" class="el">238</a> of file
<a href="wheelhandler_8h_source.html" class="el">wheelhandler.h</a>.

</div>

</div>

<span id="adb2cded2abba9484cee0380d23c2a063"></span>

## <span class="permalink">[◆ ](#adb2cded2abba9484cee0380d23c2a063)</span>scrollFlickableTarget

<div class="memitem">

<div class="memproto">

|                                          |
|------------------------------------------|
| bool WheelHandler::scrollFlickableTarget |

</div>

<div class="memdoc">

This property holds whether the
<a href="classWheelHandler.html" class="el"
title="Handles scrolling for a Flickable and 2 attached ScrollBars.">WheelHandler</a>
can use wheel events to scroll the Flickable.

\qmlproperty bool
<a href="#adb2cded2abba9484cee0380d23c2a063" class="el"
title="This property holds whether the WheelHandler can use wheel events to scroll the Flickable.">WheelHandler::scrollFlickableTarget</a>

The default value is true.

Definition at line
<a href="wheelhandler_8h_source.html#l00302" class="el">302</a> of file
<a href="wheelhandler_8h_source.html" class="el">wheelhandler.h</a>.

</div>

</div>

<span id="a870293451c11cb0a93bc2ccb02a63ca3"></span>

## <span class="permalink">[◆ ](#a870293451c11cb0a93bc2ccb02a63ca3)</span>target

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
<td class="memname">QML_ELEMENTQQuickItem * WheelHandler::target</td>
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

This property holds the Qt Quick Flickable that the
<a href="classWheelHandler.html" class="el"
title="Handles scrolling for a Flickable and 2 attached ScrollBars.">WheelHandler</a>
will control.

\qmlproperty Item
<a href="#a870293451c11cb0a93bc2ccb02a63ca3" class="el"
title="This property holds the Qt Quick Flickable that the WheelHandler will control.">WheelHandler::target</a>

Definition at line
<a href="wheelhandler_8h_source.html#l00201" class="el">201</a> of file
<a href="wheelhandler_8h_source.html" class="el">wheelhandler.h</a>.

</div>

</div>

<span id="ab7663ff90a66160591afbf24dad71e82"></span>

## <span class="permalink">[◆ ](#ab7663ff90a66160591afbf24dad71e82)</span>verticalStepSize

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
<td class="memname">qreal WheelHandler::verticalStepSize</td>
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

This property holds the vertical step size.

\qmlproperty double
<a href="#ab7663ff90a66160591afbf24dad71e82" class="el"
title="This property holds the vertical step size.">WheelHandler::verticalStepSize</a>

The default value is equivalent to {20 \*
Qt.styleHints.wheelScrollLines}. This is consistent with the default
increment for QScrollArea.

See also  
<a href="#a29e5a527cbed2ecc8925576fde973a2c" class="el"
title="This property holds the horizontal step size.">horizontalStepSize</a>

<!-- -->

Since  
5.89

Definition at line
<a href="wheelhandler_8h_source.html#l00214" class="el">214</a> of file
<a href="wheelhandler_8h_source.html" class="el">wheelhandler.h</a>.

</div>

</div>

<span id="doc-constructors"></span>

## Constructor & Destructor Documentation

<span id="a534f4ed7297289d486d6f6feb967c2f9"></span>

## <span class="permalink">[◆ ](#a534f4ed7297289d486d6f6feb967c2f9)</span>WheelHandler()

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
<td class="memname">WheelHandler::WheelHandler</td>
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
<a href="wheelhandler_8cpp_source.html#l00090" class="el">90</a> of file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="ad797976c6967f4807cd46cefba3cdf3b"></span>

## <span class="permalink">[◆ ](#ad797976c6967f4807cd46cefba3cdf3b)</span>~WheelHandler()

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
<td class="memname">WheelHandler::~WheelHandler</td>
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
<a href="wheelhandler_8cpp_source.html#l00120" class="el">120</a> of
file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a2568ba039bc324ae627bdc1e5c72a274"></span>

## <span class="permalink">[◆ ](#a2568ba039bc324ae627bdc1e5c72a274)</span>eventFilter()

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
<td class="memname">bool WheelHandler::eventFilter</td>
<td>(</td>
<td class="paramtype">QObject *</td>
<td class="paramname"><span
class="paramname"><em>watched</em></span>,</td>
</tr>
<tr>
<td class="paramkey"></td>
<td></td>
<td class="paramtype">QEvent *</td>
<td class="paramname"><span
class="paramname"><em>event</em></span> )</td>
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
<a href="wheelhandler_8cpp_source.html#l00690" class="el">690</a> of
file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="af17ac383d01ad6239bdb068353ab0e4c"></span>

## <span class="permalink">[◆ ](#af17ac383d01ad6239bdb068353ab0e4c)</span>filterMouseEvents()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool WheelHandler::filterMouseEvents | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="wheelhandler_8cpp_source.html#l00378" class="el">378</a> of
file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="ab9945afb6ba2d52904b4f8a387e37bd1"></span>

## <span class="permalink">[◆ ](#ab9945afb6ba2d52904b4f8a387e37bd1)</span>horizontalStepSize()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| qreal WheelHandler::horizontalStepSize | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="wheelhandler_8cpp_source.html#l00329" class="el">329</a> of
file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="a5925d609293c4590b97f915e8aeff096"></span>

## <span class="permalink">[◆ ](#a5925d609293c4590b97f915e8aeff096)</span>keyNavigationEnabled()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool WheelHandler::keyNavigationEnabled | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="wheelhandler_8cpp_source.html#l00392" class="el">392</a> of
file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="a9410678fa4a882db1bd2dc370f0b7021"></span>

## <span class="permalink">[◆ ](#a9410678fa4a882db1bd2dc370f0b7021)</span>pageScrollModifiers()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| Qt::KeyboardModifiers WheelHandler::pageScrollModifiers | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="wheelhandler_8cpp_source.html#l00359" class="el">359</a> of
file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="ae3dee2db6d207da231ab94eb7fc8a792"></span>

## <span class="permalink">[◆ ](#ae3dee2db6d207da231ab94eb7fc8a792)</span>resetHorizontalStepSize()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| void WheelHandler::resetHorizontalStepSize | ( | <span class="paramname"></span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="wheelhandler_8cpp_source.html#l00349" class="el">349</a> of
file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="aeab177b61a12f0d0e9a8fa88a739c92d"></span>

## <span class="permalink">[◆ ](#aeab177b61a12f0d0e9a8fa88a739c92d)</span>resetPageScrollModifiers()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| void WheelHandler::resetPageScrollModifiers | ( | <span class="paramname"></span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="wheelhandler_8cpp_source.html#l00373" class="el">373</a> of
file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="a1511ac495f1b5d11eef58ac4a01db3ee"></span>

## <span class="permalink">[◆ ](#a1511ac495f1b5d11eef58ac4a01db3ee)</span>resetVerticalStepSize()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| void WheelHandler::resetVerticalStepSize | ( | <span class="paramname"></span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="wheelhandler_8cpp_source.html#l00319" class="el">319</a> of
file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="a7b1fd0eb8e508680460c83972e1dcc49"></span>

## <span class="permalink">[◆ ](#a7b1fd0eb8e508680460c83972e1dcc49)</span>scrollDown()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| bool WheelHandler::scrollDown | ( | qreal | <span class="paramname">*stepSize*</span><span class="paramdefsep"> = </span><span class="paramdefval">-1</span> | ) |  |

</div>

<div class="memdoc">

\qmlmethod bool <a href="#a7b1fd0eb8e508680460c83972e1dcc49"
class="el">WheelHandler::scrollDown</a>(double stepSize = -1)

Scroll down one step. If the stepSize parameter is less than 0, the
verticalStepSize will be used.

returns true if the contentItem was moved.

Since  
5.89

Definition at line
<a href="wheelhandler_8cpp_source.html#l00657" class="el">657</a> of
file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="adafa43c30011576f13d336c69ba3d4ac"></span>

## <span class="permalink">[◆ ](#adafa43c30011576f13d336c69ba3d4ac)</span>scrollLeft()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| bool WheelHandler::scrollLeft | ( | qreal | <span class="paramname">*stepSize*</span><span class="paramdefsep"> = </span><span class="paramdefval">-1</span> | ) |  |

</div>

<div class="memdoc">

\qmlmethod bool <a href="#adafa43c30011576f13d336c69ba3d4ac"
class="el">WheelHandler::scrollLeft</a>(double stepSize = -1)

Scroll left one step. If the *stepSize* is less than 0, the
horizontalStepSize will be used.

returns true if the contentItem was moved.

Since  
5.89

Definition at line
<a href="wheelhandler_8cpp_source.html#l00668" class="el">668</a> of
file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="a871e0d043e145ab713782b5f7ed21fd5"></span>

## <span class="permalink">[◆ ](#a871e0d043e145ab713782b5f7ed21fd5)</span>scrollRight()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| bool WheelHandler::scrollRight | ( | qreal | <span class="paramname">*stepSize*</span><span class="paramdefsep"> = </span><span class="paramdefval">-1</span> | ) |  |

</div>

<div class="memdoc">

\qmlmethod bool <a href="#a871e0d043e145ab713782b5f7ed21fd5"
class="el">WheelHandler::scrollRight</a>(double stepSize = -1)

Scroll right one step. If the stepSize parameter is less than 0, the
horizontalStepSize will be used.

returns true if the contentItem was moved.

Since  
5.89

Definition at line
<a href="wheelhandler_8cpp_source.html#l00679" class="el">679</a> of
file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="ab943e43e5785b17a8256699389cac7b3"></span>

## <span class="permalink">[◆ ](#ab943e43e5785b17a8256699389cac7b3)</span>scrollUp()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| bool WheelHandler::scrollUp | ( | qreal | <span class="paramname">*stepSize*</span><span class="paramdefsep"> = </span><span class="paramdefval">-1</span> | ) |  |

</div>

<div class="memdoc">

\qmlmethod bool <a href="#ab943e43e5785b17a8256699389cac7b3"
class="el">WheelHandler::scrollUp</a>(double stepSize = -1)

Scroll up one step. If the *stepSize* parameter is less than 0, the
verticalStepSize will be used.

returns true if the contentItem was moved.

Since  
5.89

Definition at line
<a href="wheelhandler_8cpp_source.html#l00646" class="el">646</a> of
file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="a69f3d65534f6019f1d8fd2f689ffaece"></span>

## <span class="permalink">[◆ ](#a69f3d65534f6019f1d8fd2f689ffaece)</span>setFilterMouseEvents()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void WheelHandler::setFilterMouseEvents | ( | bool | <span class="paramname">*enabled*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="wheelhandler_8cpp_source.html#l00383" class="el">383</a> of
file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="a21ae778316d062cf969994f4a58beafc"></span>

## <span class="permalink">[◆ ](#a21ae778316d062cf969994f4a58beafc)</span>setHorizontalStepSize()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void WheelHandler::setHorizontalStepSize | ( | qreal | <span class="paramname">*stepSize*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="wheelhandler_8cpp_source.html#l00334" class="el">334</a> of
file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="a6c00bbdc91f7009cc7664ee9b4a32a92"></span>

## <span class="permalink">[◆ ](#a6c00bbdc91f7009cc7664ee9b4a32a92)</span>setKeyNavigationEnabled()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void WheelHandler::setKeyNavigationEnabled | ( | bool | <span class="paramname">*enabled*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="wheelhandler_8cpp_source.html#l00397" class="el">397</a> of
file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="ae34816676117ed50b8755871c8fa67ce"></span>

## <span class="permalink">[◆ ](#ae34816676117ed50b8755871c8fa67ce)</span>setPageScrollModifiers()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void WheelHandler::setPageScrollModifiers | ( | Qt::KeyboardModifiers | <span class="paramname">*modifiers*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="wheelhandler_8cpp_source.html#l00364" class="el">364</a> of
file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="ae300b832806383e0d84aacc8c9d71995"></span>

## <span class="permalink">[◆ ](#ae300b832806383e0d84aacc8c9d71995)</span>setTarget()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void WheelHandler::setTarget | ( | QQuickItem \* | <span class="paramname">*target*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="wheelhandler_8cpp_source.html#l00130" class="el">130</a> of
file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="a728a0b53e88223d68fad47a6aa96a0f5"></span>

## <span class="permalink">[◆ ](#a728a0b53e88223d68fad47a6aa96a0f5)</span>setVerticalStepSize()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void WheelHandler::setVerticalStepSize | ( | qreal | <span class="paramname">*stepSize*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="wheelhandler_8cpp_source.html#l00304" class="el">304</a> of
file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="ab803963ca4b4dd62f9c8af80d20dadc8"></span>

## <span class="permalink">[◆ ](#ab803963ca4b4dd62f9c8af80d20dadc8)</span>target()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QQuickItem \* WheelHandler::target | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="wheelhandler_8cpp_source.html#l00125" class="el">125</a> of
file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="a39e7c453f1273d5a974249bea8a98cb7"></span>

## <span class="permalink">[◆ ](#a39e7c453f1273d5a974249bea8a98cb7)</span>verticalStepSize()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| qreal WheelHandler::verticalStepSize | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="wheelhandler_8cpp_source.html#l00299" class="el">299</a> of
file
<a href="wheelhandler_8cpp_source.html" class="el">wheelhandler.cpp</a>.

</div>

</div>

<span id="a8ca2b54366cc72d572001cd2ba9c2616"></span>

## <span class="permalink">[◆ ](#a8ca2b54366cc72d572001cd2ba9c2616)</span>wheel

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
<td class="memname">void WheelHandler::wheel</td>
<td>(</td>
<td class="paramtype"><a href="classKirigamiWheelEvent.html"
class="el">KirigamiWheelEvent</a> *</td>
<td class="paramname"><span class="paramname"><em>wheel</em></span></td>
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

This signal is emitted when a wheel event reaches the event filter, just
before scrolling is handled.

\qmlsignal WheelHandler::wheel(WheelEvent wheel)

Accepting the *wheel* event in the `onWheel` signal handler prevents
scrolling from happening.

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
