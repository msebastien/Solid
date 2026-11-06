<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# Kirigami::Platform::Settings

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=Settings)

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

Kirigami::Platform::Settings Class Reference

</div>

</div>

</div>

<div class="contents">

`#include <`<a href="settings_8h_source.html" class="el"><code>settings.h</code></a>`>`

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
<tr id="r_a7b47cb879ff6ae14310adfdca9ebd664"
class="memitem:a7b47cb879ff6ae14310adfdca9ebd664">
<td class="memItemLeft">QVariant </td>
<td class="memItemRight"><a href="#a7b47cb879ff6ae14310adfdca9ebd664"
class="el">applicationWindowIcon</a></td>
</tr>
<tr id="r_a0bc84370a84aa08044dca2cf3ea77750"
class="memitem:a0bc84370a84aa08044dca2cf3ea77750">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a0bc84370a84aa08044dca2cf3ea77750"
class="el">hasPlatformMenuBar</a></td>
</tr>
<tr id="r_a2a909d7c57e97d3062264a4929f9284e"
class="memitem:a2a909d7c57e97d3062264a4929f9284e">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a2a909d7c57e97d3062264a4929f9284e"
class="el">hasTransientTouchInput</a></td>
</tr>
<tr id="r_aa388864b94017c3620701e7bfca2933b"
class="memitem:aa388864b94017c3620701e7bfca2933b">
<td class="memItemLeft">QStringList </td>
<td class="memItemRight"><a href="#aa388864b94017c3620701e7bfca2933b"
class="el">information</a></td>
</tr>
<tr id="r_abae81b4f287d9a96a44e1953f9833596"
class="memitem:abae81b4f287d9a96a44e1953f9833596">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#abae81b4f287d9a96a44e1953f9833596"
class="el">isMobile</a></td>
</tr>
<tr id="r_a1a232b4fd19e7da0d933fccd585514cc"
class="memitem:a1a232b4fd19e7da0d933fccd585514cc">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#a1a232b4fd19e7da0d933fccd585514cc"
class="el">mouseWheelScrollLines</a></td>
</tr>
<tr id="r_a34557cf74c6f8e8272a3eacb9052e4c7"
class="memitem:a34557cf74c6f8e8272a3eacb9052e4c7">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a34557cf74c6f8e8272a3eacb9052e4c7"
class="el">smoothScroll</a></td>
</tr>
<tr id="r_a4e4259415425a181236b120325378a0e"
class="memitem:a4e4259415425a181236b120325378a0e">
<td class="memItemLeft">QString </td>
<td class="memItemRight"><a href="#a4e4259415425a181236b120325378a0e"
class="el">style</a></td>
</tr>
<tr id="r_ad0e5d3914e8a36983e44a3bd35a9528f"
class="memitem:ad0e5d3914e8a36983e44a3bd35a9528f">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#ad0e5d3914e8a36983e44a3bd35a9528f"
class="el">tabletMode</a></td>
</tr>
<tr id="r_a602b0c84ee08c0a4fa93239a86c340a7"
class="memitem:a602b0c84ee08c0a4fa93239a86c340a7">
<td class="memItemLeft">QML_SINGLETONbool </td>
<td class="memItemRight"><a href="#a602b0c84ee08c0a4fa93239a86c340a7"
class="el">tabletModeAvailable</a></td>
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
<tr id="r_accadffcd626787d1afe28eb4e3c9c89c"
class="memitem:accadffcd626787d1afe28eb4e3c9c89c">
<td class="memItemLeft"><span
id="accadffcd626787d1afe28eb4e3c9c89c"></span> void </td>
<td class="memItemRight"><strong>hasTransientTouchInputChanged</strong>
()</td>
</tr>
<tr id="r_a53a764778cecb9db8c4e540d74a7c586"
class="memitem:a53a764778cecb9db8c4e540d74a7c586">
<td class="memItemLeft"><span
id="a53a764778cecb9db8c4e540d74a7c586"></span> void </td>
<td class="memItemRight"><strong>isMobileChanged</strong> ()</td>
</tr>
<tr id="r_a5d0d3d9556f515e37af8e78e2211106b"
class="memitem:a5d0d3d9556f515e37af8e78e2211106b">
<td class="memItemLeft"><span
id="a5d0d3d9556f515e37af8e78e2211106b"></span> void </td>
<td class="memItemRight"><strong>smoothScrollChanged</strong> ()</td>
</tr>
<tr id="r_a192a08c771c61d5c7262b8f56b900ac5"
class="memitem:a192a08c771c61d5c7262b8f56b900ac5">
<td class="memItemLeft"><span
id="a192a08c771c61d5c7262b8f56b900ac5"></span> void </td>
<td class="memItemRight"><strong>tabletModeAvailableChanged</strong>
()</td>
</tr>
<tr id="r_af75d3c3b048ec86b0bb6b85bae325d0a"
class="memitem:af75d3c3b048ec86b0bb6b85bae325d0a">
<td class="memItemLeft"><span
id="af75d3c3b048ec86b0bb6b85bae325d0a"></span> void </td>
<td class="memItemRight"><strong>tabletModeChanged</strong> ()</td>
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
<tr id="r_a3267606cc7c6e3397cb03905764dccde"
class="memitem:a3267606cc7c6e3397cb03905764dccde">
<td class="memItemLeft"> </td>
<td class="memItemRight"><a href="#a3267606cc7c6e3397cb03905764dccde"
class="el">Settings</a> (QObject *parent=nullptr)</td>
</tr>
<tr id="r_a1ffa77440fd5a525657a2b918c6d407d"
class="memitem:a1ffa77440fd5a525657a2b918c6d407d">
<td class="memItemLeft">QVariant </td>
<td class="memItemRight"><a href="#a1ffa77440fd5a525657a2b918c6d407d"
class="el">applicationWindowIcon</a> () const</td>
</tr>
<tr id="r_a04710e25936a6f40c0dc465aaf51e9d6"
class="memitem:a04710e25936a6f40c0dc465aaf51e9d6">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a04710e25936a6f40c0dc465aaf51e9d6"
class="el">hasPlatformMenuBar</a> () const</td>
</tr>
<tr id="r_a89952eccab1b3dceae3826d74dd8a8fa"
class="memitem:a89952eccab1b3dceae3826d74dd8a8fa">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a89952eccab1b3dceae3826d74dd8a8fa"
class="el">hasTransientTouchInput</a> () const</td>
</tr>
<tr id="r_a2b5403a33a2a885eb1d634bc3b27a9c2"
class="memitem:a2b5403a33a2a885eb1d634bc3b27a9c2">
<td class="memItemLeft">QStringList </td>
<td class="memItemRight"><a href="#a2b5403a33a2a885eb1d634bc3b27a9c2"
class="el">information</a> () const</td>
</tr>
<tr id="r_a588c9a27096eaf306f9e43bbc01187c8"
class="memitem:a588c9a27096eaf306f9e43bbc01187c8">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a588c9a27096eaf306f9e43bbc01187c8"
class="el">isMobile</a> () const</td>
</tr>
<tr id="r_a29c885924305c7f95dc83c42c82a03eb"
class="memitem:a29c885924305c7f95dc83c42c82a03eb">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a29c885924305c7f95dc83c42c82a03eb"
class="el">isTabletModeAvailable</a> () const</td>
</tr>
<tr id="r_aae327b5d34b0b8ca4b227d14394dd4d5"
class="memitem:aae327b5d34b0b8ca4b227d14394dd4d5">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#aae327b5d34b0b8ca4b227d14394dd4d5"
class="el">mouseWheelScrollLines</a> () const</td>
</tr>
<tr id="r_a507045346467718759460d5e94416bd5"
class="memitem:a507045346467718759460d5e94416bd5">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a507045346467718759460d5e94416bd5"
class="el">setIsMobile</a> (bool mobile)</td>
</tr>
<tr id="r_a1146880f424b0d105a4dcaa0770d38cc"
class="memitem:a1146880f424b0d105a4dcaa0770d38cc">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a1146880f424b0d105a4dcaa0770d38cc"
class="el">setStyle</a> (const QString &amp;style)</td>
</tr>
<tr id="r_aeec51acec9d67b0e49d518a66fd7e626"
class="memitem:aeec51acec9d67b0e49d518a66fd7e626">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#aeec51acec9d67b0e49d518a66fd7e626"
class="el">setTabletMode</a> (bool tablet)</td>
</tr>
<tr id="r_a85894d6ccf232e02997a605d5fdd9fcb"
class="memitem:a85894d6ccf232e02997a605d5fdd9fcb">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a85894d6ccf232e02997a605d5fdd9fcb"
class="el">setTabletModeAvailable</a> (bool mobile)</td>
</tr>
<tr id="r_a22d3d47e79651f214ed06d1a45fb6585"
class="memitem:a22d3d47e79651f214ed06d1a45fb6585">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a22d3d47e79651f214ed06d1a45fb6585"
class="el">setTransientTouchInput</a> (bool touch)</td>
</tr>
<tr id="r_af69664b3433cf695d778df22326d5758"
class="memitem:af69664b3433cf695d778df22326d5758">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#af69664b3433cf695d778df22326d5758"
class="el">smoothScroll</a> () const</td>
</tr>
<tr id="r_a5958c1d0fbd7ef91b99bd67140456034"
class="memitem:a5958c1d0fbd7ef91b99bd67140456034">
<td class="memItemLeft">QString </td>
<td class="memItemRight"><a href="#a5958c1d0fbd7ef91b99bd67140456034"
class="el">style</a> () const</td>
</tr>
<tr id="r_a45194775832e8fbf4cb8effa35dceed8"
class="memitem:a45194775832e8fbf4cb8effa35dceed8">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a45194775832e8fbf4cb8effa35dceed8"
class="el">tabletMode</a> () const</td>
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
<tr id="r_ab03e039276954afc8ed9139863afdf07"
class="memitem:ab03e039276954afc8ed9139863afdf07">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#ab03e039276954afc8ed9139863afdf07"
class="el">eventFilter</a> (QObject *watched, QEvent *event)
override</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

Provides global kirigami settings about the current device setup under
the singleton "Settings".

\qmlsingletontype
<a href="classKirigami_1_1Platform_1_1Settings.html" class="el"
title="Provides global kirigami settings about the current device setup under the singleton &quot;Settings&quot;.">Settings</a>
\inqmlmodule org.kde.kirigami.platform

Definition at line
<a href="settings_8h_source.html#l00026" class="el">26</a> of file
<a href="settings_8h_source.html" class="el">settings.h</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a7b47cb879ff6ae14310adfdca9ebd664"></span>

## <span class="permalink">[◆ ](#a7b47cb879ff6ae14310adfdca9ebd664)</span>applicationWindowIcon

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
<td class="memname">QVariant
Kirigami::Platform::Settings::applicationWindowIcon</td>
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

\qmlproperty var <a href="#a7b47cb879ff6ae14310adfdca9ebd664"
class="el">Settings::applicationWindowIcon</a> This property holds the
name of the application window icon.

See also  
QGuiApplication::windowIcon()

<!-- -->

Since  
5.62

Definition at line
<a href="settings_8h_source.html#l00121" class="el">121</a> of file
<a href="settings_8h_source.html" class="el">settings.h</a>.

</div>

</div>

<span id="a0bc84370a84aa08044dca2cf3ea77750"></span>

## <span class="permalink">[◆ ](#a0bc84370a84aa08044dca2cf3ea77750)</span>hasPlatformMenuBar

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
Kirigami::Platform::Settings::hasPlatformMenuBar</td>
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

\qmlproperty bool <a href="#a0bc84370a84aa08044dca2cf3ea77750"
class="el">Settings::hasPlatformMenuBar</a>

This property holds whether the system has a platform menu bar; e.g. a
user is on macOS or has a global menu on KDE Plasma.

Warning  
Android has a platform menu bar; which may not be what you expected.

Definition at line
<a href="settings_8h_source.html#l00071" class="el">71</a> of file
<a href="settings_8h_source.html" class="el">settings.h</a>.

</div>

</div>

<span id="a2a909d7c57e97d3062264a4929f9284e"></span>

## <span class="permalink">[◆ ](#a2a909d7c57e97d3062264a4929f9284e)</span>hasTransientTouchInput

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
Kirigami::Platform::Settings::hasTransientTouchInput</td>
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

\qmlproperty bool <a href="#a2a909d7c57e97d3062264a4929f9284e"
class="el">Settings::hasTransientTouchInput</a>

This property holds whether the user in this moment is interacting with
the app with the touch screen.

Definition at line
<a href="settings_8h_source.html#l00079" class="el">79</a> of file
<a href="settings_8h_source.html" class="el">settings.h</a>.

</div>

</div>

<span id="aa388864b94017c3620701e7bfca2933b"></span>

## <span class="permalink">[◆ ](#aa388864b94017c3620701e7bfca2933b)</span>information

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
<td class="memname">QStringList
Kirigami::Platform::Settings::information</td>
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

\qmlproperty list\<string\> <a href="#aa388864b94017c3620701e7bfca2933b"
class="el">Settings::information</a>

This property holds the runtime information about the libraries in use.

Since  
5.52

Definition at line
<a href="settings_8h_source.html#l00112" class="el">112</a> of file
<a href="settings_8h_source.html" class="el">settings.h</a>.

</div>

</div>

<span id="abae81b4f287d9a96a44e1953f9833596"></span>

## <span class="permalink">[◆ ](#abae81b4f287d9a96a44e1953f9833596)</span>isMobile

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
<td class="memname">bool Kirigami::Platform::Settings::isMobile</td>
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

\qmlproperty bool <a href="#abae81b4f287d9a96a44e1953f9833596"
class="el">Settings::isMobile</a>

This property holds whether the application is running on a small mobile
device such as a mobile phone. This is used when we want to do specific
adaptations to the UI for small screen form factors, such as having
bigger touch areas.

Definition at line
<a href="settings_8h_source.html#l00049" class="el">49</a> of file
<a href="settings_8h_source.html" class="el">settings.h</a>.

</div>

</div>

<span id="a1a232b4fd19e7da0d933fccd585514cc"></span>

## <span class="permalink">[◆ ](#a1a232b4fd19e7da0d933fccd585514cc)</span>mouseWheelScrollLines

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
Kirigami::Platform::Settings::mouseWheelScrollLines</td>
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

\qmlproperty int <a href="#a1a232b4fd19e7da0d933fccd585514cc"
class="el">Settings::mouseWheelScrollLines</a>

This property holds the number of lines of text the mouse wheel should
scroll.

Definition at line
<a href="settings_8h_source.html#l00095" class="el">95</a> of file
<a href="settings_8h_source.html" class="el">settings.h</a>.

</div>

</div>

<span id="a34557cf74c6f8e8272a3eacb9052e4c7"></span>

## <span class="permalink">[◆ ](#a34557cf74c6f8e8272a3eacb9052e4c7)</span>smoothScroll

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
<td class="memname">bool Kirigami::Platform::Settings::smoothScroll</td>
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

\qmlproperty bool <a href="#a34557cf74c6f8e8272a3eacb9052e4c7"
class="el">Settings::smoothScroll</a>

This property holds whether to display animated transitions when
scrolling with a mouse wheel or the keyboard.

Definition at line
<a href="settings_8h_source.html#l00103" class="el">103</a> of file
<a href="settings_8h_source.html" class="el">settings.h</a>.

</div>

</div>

<span id="a4e4259415425a181236b120325378a0e"></span>

## <span class="permalink">[◆ ](#a4e4259415425a181236b120325378a0e)</span>style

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
<td class="memname">QString Kirigami::Platform::Settings::style</td>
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

\qmlproperty string <a href="#a4e4259415425a181236b120325378a0e"
class="el">Settings::style</a>

This property holds the name of the QtQuickControls2 style the
application is using, for instance org.kde.desktop, Plasma, Material,
Universal etc

Definition at line
<a href="settings_8h_source.html#l00087" class="el">87</a> of file
<a href="settings_8h_source.html" class="el">settings.h</a>.

</div>

</div>

<span id="ad0e5d3914e8a36983e44a3bd35a9528f"></span>

## <span class="permalink">[◆ ](#ad0e5d3914e8a36983e44a3bd35a9528f)</span>tabletMode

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
<td class="memname">bool Kirigami::Platform::Settings::tabletMode</td>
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

\qmlproperty bool <a href="#ad0e5d3914e8a36983e44a3bd35a9528f"
class="el">Settings::tabletMode</a>

This property holds whether the application is running on a device that
is behaving like a tablet.

Note  
This doesn't mean exactly a tablet form factor, but that the preferred
input mode for the device is the touch screen and that pointer and
keyboard are either secondary or not available.

Definition at line
<a href="settings_8h_source.html#l00061" class="el">61</a> of file
<a href="settings_8h_source.html" class="el">settings.h</a>.

</div>

</div>

<span id="a602b0c84ee08c0a4fa93239a86c340a7"></span>

## <span class="permalink">[◆ ](#a602b0c84ee08c0a4fa93239a86c340a7)</span>tabletModeAvailable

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
<td class="memname">QML_SINGLETONbool
Kirigami::Platform::Settings::tabletModeAvailable</td>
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

\qmlproperty bool <a href="#a602b0c84ee08c0a4fa93239a86c340a7"
class="el">Settings::tabletModeAvailable</a>

This property holds whether the system can dynamically enter and exit
tablet mode (or the device is actually a tablet). This is the case for
foldable convertibles and transformable laptops that support keyboard
detachment.

Definition at line
<a href="settings_8h_source.html#l00040" class="el">40</a> of file
<a href="settings_8h_source.html" class="el">settings.h</a>.

</div>

</div>

<span id="doc-constructors"></span>

## Constructor & Destructor Documentation

<span id="a3267606cc7c6e3397cb03905764dccde"></span>

## <span class="permalink">[◆ ](#a3267606cc7c6e3397cb03905764dccde)</span>Settings()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| Kirigami::Platform::Settings::Settings | ( | QObject \* | <span class="paramname">*parent*</span><span class="paramdefsep"> = </span><span class="paramdefval">nullptr</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="settings_8cpp_source.html#l00039" class="el">39</a> of file
<a href="settings_8cpp_source.html" class="el">settings.cpp</a>.

</div>

</div>

<span id="a9ab74f91de94e56d4e92bbeba49403d0"></span>

## <span class="permalink">[◆ ](#a9ab74f91de94e56d4e92bbeba49403d0)</span>~Settings()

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
<td class="memname">Kirigami::Platform::Settings::~Settings</td>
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
<a href="settings_8cpp_source.html#l00106" class="el">106</a> of file
<a href="settings_8cpp_source.html" class="el">settings.cpp</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a1ffa77440fd5a525657a2b918c6d407d"></span>

## <span class="permalink">[◆ ](#a1ffa77440fd5a525657a2b918c6d407d)</span>applicationWindowIcon()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QVariant Kirigami::Platform::Settings::applicationWindowIcon | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="settings_8cpp_source.html#l00226" class="el">226</a> of file
<a href="settings_8cpp_source.html" class="el">settings.cpp</a>.

</div>

</div>

<span id="ab03e039276954afc8ed9139863afdf07"></span>

## <span class="permalink">[◆ ](#ab03e039276954afc8ed9139863afdf07)</span>eventFilter()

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
<td class="memname">bool Kirigami::Platform::Settings::eventFilter</td>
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
<a href="settings_8cpp_source.html#l00110" class="el">110</a> of file
<a href="settings_8cpp_source.html" class="el">settings.cpp</a>.

</div>

</div>

<span id="a04710e25936a6f40c0dc465aaf51e9d6"></span>

## <span class="permalink">[◆ ](#a04710e25936a6f40c0dc465aaf51e9d6)</span>hasPlatformMenuBar()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool Kirigami::Platform::Settings::hasPlatformMenuBar | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="settings_8cpp_source.html#l00235" class="el">235</a> of file
<a href="settings_8cpp_source.html" class="el">settings.cpp</a>.

</div>

</div>

<span id="a89952eccab1b3dceae3826d74dd8a8fa"></span>

## <span class="permalink">[◆ ](#a89952eccab1b3dceae3826d74dd8a8fa)</span>hasTransientTouchInput()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool Kirigami::Platform::Settings::hasTransientTouchInput | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="settings_8cpp_source.html#l00191" class="el">191</a> of file
<a href="settings_8cpp_source.html" class="el">settings.cpp</a>.

</div>

</div>

<span id="a2b5403a33a2a885eb1d634bc3b27a9c2"></span>

## <span class="permalink">[◆ ](#a2b5403a33a2a885eb1d634bc3b27a9c2)</span>information()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QStringList Kirigami::Platform::Settings::information | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="settings_8cpp_source.html#l00216" class="el">216</a> of file
<a href="settings_8cpp_source.html" class="el">settings.cpp</a>.

</div>

</div>

<span id="a588c9a27096eaf306f9e43bbc01187c8"></span>

## <span class="permalink">[◆ ](#a588c9a27096eaf306f9e43bbc01187c8)</span>isMobile()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool Kirigami::Platform::Settings::isMobile | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="settings_8cpp_source.html#l00159" class="el">159</a> of file
<a href="settings_8cpp_source.html" class="el">settings.cpp</a>.

</div>

</div>

<span id="a29c885924305c7f95dc83c42c82a03eb"></span>

## <span class="permalink">[◆ ](#a29c885924305c7f95dc83c42c82a03eb)</span>isTabletModeAvailable()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool Kirigami::Platform::Settings::isTabletModeAvailable | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="settings_8cpp_source.html#l00144" class="el">144</a> of file
<a href="settings_8cpp_source.html" class="el">settings.cpp</a>.

</div>

</div>

<span id="aae327b5d34b0b8ca4b227d14394dd4d5"></span>

## <span class="permalink">[◆ ](#aae327b5d34b0b8ca4b227d14394dd4d5)</span>mouseWheelScrollLines()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| int Kirigami::Platform::Settings::mouseWheelScrollLines | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="settings_8cpp_source.html#l00206" class="el">206</a> of file
<a href="settings_8cpp_source.html" class="el">settings.cpp</a>.

</div>

</div>

<span id="a507045346467718759460d5e94416bd5"></span>

## <span class="permalink">[◆ ](#a507045346467718759460d5e94416bd5)</span>setIsMobile()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::Settings::setIsMobile | ( | bool | <span class="paramname">*mobile*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="settings_8cpp_source.html#l00149" class="el">149</a> of file
<a href="settings_8cpp_source.html" class="el">settings.cpp</a>.

</div>

</div>

<span id="a1146880f424b0d105a4dcaa0770d38cc"></span>

## <span class="permalink">[◆ ](#a1146880f424b0d105a4dcaa0770d38cc)</span>setStyle()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::Settings::setStyle | ( | const QString & | <span class="paramname">*style*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="settings_8cpp_source.html#l00201" class="el">201</a> of file
<a href="settings_8cpp_source.html" class="el">settings.cpp</a>.

</div>

</div>

<span id="aeec51acec9d67b0e49d518a66fd7e626"></span>

## <span class="permalink">[◆ ](#aeec51acec9d67b0e49d518a66fd7e626)</span>setTabletMode()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::Settings::setTabletMode | ( | bool | <span class="paramname">*tablet*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="settings_8cpp_source.html#l00164" class="el">164</a> of file
<a href="settings_8cpp_source.html" class="el">settings.cpp</a>.

</div>

</div>

<span id="a85894d6ccf232e02997a605d5fdd9fcb"></span>

## <span class="permalink">[◆ ](#a85894d6ccf232e02997a605d5fdd9fcb)</span>setTabletModeAvailable()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::Settings::setTabletModeAvailable | ( | bool | <span class="paramname">*mobile*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="settings_8cpp_source.html#l00134" class="el">134</a> of file
<a href="settings_8cpp_source.html" class="el">settings.cpp</a>.

</div>

</div>

<span id="a22d3d47e79651f214ed06d1a45fb6585"></span>

## <span class="permalink">[◆ ](#a22d3d47e79651f214ed06d1a45fb6585)</span>setTransientTouchInput()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::Settings::setTransientTouchInput | ( | bool | <span class="paramname">*touch*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="settings_8cpp_source.html#l00179" class="el">179</a> of file
<a href="settings_8cpp_source.html" class="el">settings.cpp</a>.

</div>

</div>

<span id="af69664b3433cf695d778df22326d5758"></span>

## <span class="permalink">[◆ ](#af69664b3433cf695d778df22326d5758)</span>smoothScroll()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool Kirigami::Platform::Settings::smoothScroll | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="settings_8cpp_source.html#l00211" class="el">211</a> of file
<a href="settings_8cpp_source.html" class="el">settings.cpp</a>.

</div>

</div>

<span id="a5958c1d0fbd7ef91b99bd67140456034"></span>

## <span class="permalink">[◆ ](#a5958c1d0fbd7ef91b99bd67140456034)</span>style()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QString Kirigami::Platform::Settings::style | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="settings_8cpp_source.html#l00196" class="el">196</a> of file
<a href="settings_8cpp_source.html" class="el">settings.cpp</a>.

</div>

</div>

<span id="a45194775832e8fbf4cb8effa35dceed8"></span>

## <span class="permalink">[◆ ](#a45194775832e8fbf4cb8effa35dceed8)</span>tabletMode()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool Kirigami::Platform::Settings::tabletMode | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="settings_8cpp_source.html#l00174" class="el">174</a> of file
<a href="settings_8cpp_source.html" class="el">settings.cpp</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="settings_8h_source.html" class="el">settings.h</a>
- <a href="settings_8cpp_source.html" class="el">settings.cpp</a>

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
