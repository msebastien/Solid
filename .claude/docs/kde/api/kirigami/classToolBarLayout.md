<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# ToolBarLayout

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=ToolBarLayout)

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

ToolBarLayout Class Reference

</div>

</div>

</div>

<div class="contents">

`#include <`<a href="toolbarlayout_8h_source.html"
class="el"><code>toolbarlayout.h</code></a>`>`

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
<tr id="r_accbfe706b2594e3584c7a035f0e38901"
class="memitem:accbfe706b2594e3584c7a035f0e38901">
<td class="memItemLeft">using </td>
<td class="memItemRight"><a href="#accbfe706b2594e3584c7a035f0e38901"
class="el">ActionsProperty</a> = QQmlListProperty&lt;QObject&gt;</td>
</tr>
<tr id="r_ad4a497f1f31231c68a1e0361a93d70ae"
class="memitem:ad4a497f1f31231c68a1e0361a93d70ae">
<td class="memItemLeft">enum  </td>
<td class="memItemRight"><strong>HeightMode</strong> {
<strong>AlwaysCenter</strong> , <strong>AlwaysFill</strong> ,
<strong>ConstrainIfLarger</strong> }</td>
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
<tr id="r_a93d1f0f34e96019d9ebdad3bf67534bb"
class="memitem:a93d1f0f34e96019d9ebdad3bf67534bb">
<td class="memItemLeft">QML_ELEMENTQQmlListProperty&lt; QObject
&gt; </td>
<td class="memItemRight"><a href="#a93d1f0f34e96019d9ebdad3bf67534bb"
class="el">actions</a></td>
</tr>
<tr id="r_a13a06732c90f5c74c4a922aca39340cb"
class="memitem:a13a06732c90f5c74c4a922aca39340cb">
<td class="memItemLeft">Qt::Alignment </td>
<td class="memItemRight"><a href="#a13a06732c90f5c74c4a922aca39340cb"
class="el">alignment</a></td>
</tr>
<tr id="r_aadd6732b0ab0e816b3d6408649d7e4a5"
class="memitem:aadd6732b0ab0e816b3d6408649d7e4a5">
<td class="memItemLeft">QQmlComponent * </td>
<td class="memItemRight"><a href="#aadd6732b0ab0e816b3d6408649d7e4a5"
class="el">fullDelegate</a></td>
</tr>
<tr id="r_a6c14e09cbaf356aad42e8a320f6d0404"
class="memitem:a6c14e09cbaf356aad42e8a320f6d0404">
<td class="memItemLeft">HeightMode </td>
<td class="memItemRight"><a href="#a6c14e09cbaf356aad42e8a320f6d0404"
class="el">heightMode</a></td>
</tr>
<tr id="r_ad83c0f51f628f701c22ecac53c1fc1ff"
class="memitem:ad83c0f51f628f701c22ecac53c1fc1ff">
<td class="memItemLeft">QList&lt; QObject * &gt; </td>
<td class="memItemRight"><a href="#ad83c0f51f628f701c22ecac53c1fc1ff"
class="el">hiddenActions</a></td>
</tr>
<tr id="r_a017e5f636f2ecf50e89bb78c87976dbb"
class="memitem:a017e5f636f2ecf50e89bb78c87976dbb">
<td class="memItemLeft">QQmlComponent * </td>
<td class="memItemRight"><a href="#a017e5f636f2ecf50e89bb78c87976dbb"
class="el">iconDelegate</a></td>
</tr>
<tr id="r_a64299cf6b2ea6dab0f0d64e25458c3b9"
class="memitem:a64299cf6b2ea6dab0f0d64e25458c3b9">
<td class="memItemLeft">Qt::LayoutDirection </td>
<td class="memItemRight"><a href="#a64299cf6b2ea6dab0f0d64e25458c3b9"
class="el">layoutDirection</a></td>
</tr>
<tr id="r_a8ae66a78e4046673fc51c5e843482fee"
class="memitem:a8ae66a78e4046673fc51c5e843482fee">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#a8ae66a78e4046673fc51c5e843482fee"
class="el">minimumWidth</a></td>
</tr>
<tr id="r_a249a4bd414e1ae174855a215ec7b1841"
class="memitem:a249a4bd414e1ae174855a215ec7b1841">
<td class="memItemLeft">QQmlComponent * </td>
<td class="memItemRight"><a href="#a249a4bd414e1ae174855a215ec7b1841"
class="el">moreButton</a></td>
</tr>
<tr id="r_aca4417dc4c3c5303b803dadba3d6a27d"
class="memitem:aca4417dc4c3c5303b803dadba3d6a27d">
<td class="memItemLeft">QQmlComponent * </td>
<td class="memItemRight"><a href="#aca4417dc4c3c5303b803dadba3d6a27d"
class="el">separatorDelegate</a></td>
</tr>
<tr id="r_a875bf7e584bf2ce7d46d57ce43cc7461"
class="memitem:a875bf7e584bf2ce7d46d57ce43cc7461">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#a875bf7e584bf2ce7d46d57ce43cc7461"
class="el">spacing</a></td>
</tr>
<tr id="r_a84d7ea2b341f2345da79c3768e8308ac"
class="memitem:a84d7ea2b341f2345da79c3768e8308ac">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#a84d7ea2b341f2345da79c3768e8308ac"
class="el">visibleWidth</a></td>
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
<tr id="r_a8f1946ee9ca2da6bdae2ceb9fb813329"
class="memitem:a8f1946ee9ca2da6bdae2ceb9fb813329">
<td class="memItemLeft"> </td>
<td class="memItemRight"><a href="#a8f1946ee9ca2da6bdae2ceb9fb813329"
class="el">ToolBarLayout</a> (QQuickItem *parent=nullptr)</td>
</tr>
<tr id="r_a71a0ec9db574d821821b926105effc53"
class="memitem:a71a0ec9db574d821821b926105effc53">
<td class="memItemLeft"><span
id="a71a0ec9db574d821821b926105effc53"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>actionsChanged</strong> ()</td>
</tr>
<tr id="r_a09718a07b88985be01e6ab8e5697110c"
class="memitem:a09718a07b88985be01e6ab8e5697110c">
<td class="memItemLeft"><a href="#accbfe706b2594e3584c7a035f0e38901"
class="el">ActionsProperty</a> </td>
<td class="memItemRight"><a href="#a09718a07b88985be01e6ab8e5697110c"
class="el">actionsProperty</a> () const</td>
</tr>
<tr id="r_ac5317fcf6be4b4c778250ff838ddd7eb"
class="memitem:ac5317fcf6be4b4c778250ff838ddd7eb">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#ac5317fcf6be4b4c778250ff838ddd7eb"
class="el">addAction</a> (QObject *action)</td>
</tr>
<tr id="r_af492a7d7989137361c912ea2eff38ea9"
class="memitem:af492a7d7989137361c912ea2eff38ea9">
<td class="memItemLeft">Qt::Alignment </td>
<td class="memItemRight"><a href="#af492a7d7989137361c912ea2eff38ea9"
class="el">alignment</a> () const</td>
</tr>
<tr id="r_a703c2b37919899f649cec884f8fad854"
class="memitem:a703c2b37919899f649cec884f8fad854">
<td class="memItemLeft"><span
id="a703c2b37919899f649cec884f8fad854"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>alignmentChanged</strong> ()</td>
</tr>
<tr id="r_a73d61d66d2e165167806b6a224a36eb9"
class="memitem:a73d61d66d2e165167806b6a224a36eb9">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a73d61d66d2e165167806b6a224a36eb9"
class="el">clearActions</a> ()</td>
</tr>
<tr id="r_a75e5315477a0fd64cb63df5b686d2ed1"
class="memitem:a75e5315477a0fd64cb63df5b686d2ed1">
<td class="memItemLeft">QQmlComponent * </td>
<td class="memItemRight"><a href="#a75e5315477a0fd64cb63df5b686d2ed1"
class="el">fullDelegate</a> () const</td>
</tr>
<tr id="r_a885e4b87b32f8ca80954078a21477dbe"
class="memitem:a885e4b87b32f8ca80954078a21477dbe">
<td class="memItemLeft"><span
id="a885e4b87b32f8ca80954078a21477dbe"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>fullDelegateChanged</strong> ()</td>
</tr>
<tr id="r_a5f69c4224eca93bc3143f296f56a19da"
class="memitem:a5f69c4224eca93bc3143f296f56a19da">
<td class="memItemLeft">HeightMode </td>
<td class="memItemRight"><a href="#a5f69c4224eca93bc3143f296f56a19da"
class="el">heightMode</a> () const</td>
</tr>
<tr id="r_aa1a7bdb92c59575865da0de392cb2455"
class="memitem:aa1a7bdb92c59575865da0de392cb2455">
<td class="memItemLeft"><span
id="aa1a7bdb92c59575865da0de392cb2455"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>heightModeChanged</strong> ()</td>
</tr>
<tr id="r_ac0e5a2173d24182c0524be6b496f4a7b"
class="memitem:ac0e5a2173d24182c0524be6b496f4a7b">
<td class="memItemLeft">QList&lt; QObject * &gt; </td>
<td class="memItemRight"><a href="#ac0e5a2173d24182c0524be6b496f4a7b"
class="el">hiddenActions</a> () const</td>
</tr>
<tr id="r_a2b94b7339086a4510897295dc84a7404"
class="memitem:a2b94b7339086a4510897295dc84a7404">
<td class="memItemLeft"><span
id="a2b94b7339086a4510897295dc84a7404"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>hiddenActionsChanged</strong> ()</td>
</tr>
<tr id="r_ab5d8451d407fb3f3ab42e0cf3a8d58c3"
class="memitem:ab5d8451d407fb3f3ab42e0cf3a8d58c3">
<td class="memItemLeft">QQmlComponent * </td>
<td class="memItemRight"><a href="#ab5d8451d407fb3f3ab42e0cf3a8d58c3"
class="el">iconDelegate</a> () const</td>
</tr>
<tr id="r_ad4783beb576f008fc30d8af48321f276"
class="memitem:ad4783beb576f008fc30d8af48321f276">
<td class="memItemLeft"><span
id="ad4783beb576f008fc30d8af48321f276"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>iconDelegateChanged</strong> ()</td>
</tr>
<tr id="r_ab0b51bd122fde998618a11469e0c106a"
class="memitem:ab0b51bd122fde998618a11469e0c106a">
<td class="memItemLeft">Qt::LayoutDirection </td>
<td class="memItemRight"><a href="#ab0b51bd122fde998618a11469e0c106a"
class="el">layoutDirection</a> () const</td>
</tr>
<tr id="r_a176759338991658cc215e760b52f37de"
class="memitem:a176759338991658cc215e760b52f37de">
<td class="memItemLeft"><span
id="a176759338991658cc215e760b52f37de"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>layoutDirectionChanged</strong> ()</td>
</tr>
<tr id="r_aa234cf41bc14ff48a636dd3325e0180b"
class="memitem:aa234cf41bc14ff48a636dd3325e0180b">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#aa234cf41bc14ff48a636dd3325e0180b"
class="el">minimumWidth</a> () const</td>
</tr>
<tr id="r_ab782b49fb2df09b85f350e70b03b4b46"
class="memitem:ab782b49fb2df09b85f350e70b03b4b46">
<td class="memItemLeft"><span
id="ab782b49fb2df09b85f350e70b03b4b46"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>minimumWidthChanged</strong> ()</td>
</tr>
<tr id="r_af89b496e0280bd137721ba841f2838f1"
class="memitem:af89b496e0280bd137721ba841f2838f1">
<td class="memItemLeft">QQmlComponent * </td>
<td class="memItemRight"><a href="#af89b496e0280bd137721ba841f2838f1"
class="el">moreButton</a> () const</td>
</tr>
<tr id="r_ad6dd1ff0196fa322d813d7396b43653f"
class="memitem:ad6dd1ff0196fa322d813d7396b43653f">
<td class="memItemLeft"><span
id="ad6dd1ff0196fa322d813d7396b43653f"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>moreButtonChanged</strong> ()</td>
</tr>
<tr id="r_a0ec57ee016a319c78803205174136bb6"
class="memitem:a0ec57ee016a319c78803205174136bb6">
<td class="memItemLeft">Q_SLOT void </td>
<td class="memItemRight"><a href="#a0ec57ee016a319c78803205174136bb6"
class="el">relayout</a> ()</td>
</tr>
<tr id="r_a63b1502853660ce3d0d8280b5371d849"
class="memitem:a63b1502853660ce3d0d8280b5371d849">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a63b1502853660ce3d0d8280b5371d849"
class="el">removeAction</a> (QObject *action)</td>
</tr>
<tr id="r_a079ff09e5cd0655cc0908901aeefc0d8"
class="memitem:a079ff09e5cd0655cc0908901aeefc0d8">
<td class="memItemLeft">QQmlComponent * </td>
<td class="memItemRight"><a href="#a079ff09e5cd0655cc0908901aeefc0d8"
class="el">separatorDelegate</a> () const</td>
</tr>
<tr id="r_a8b7994847c2a661ece74c794a774aa1c"
class="memitem:a8b7994847c2a661ece74c794a774aa1c">
<td class="memItemLeft"><span
id="a8b7994847c2a661ece74c794a774aa1c"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>separatorDelegateChanged</strong>
()</td>
</tr>
<tr id="r_a5885692ecc6fda9dbd56077105c3530a"
class="memitem:a5885692ecc6fda9dbd56077105c3530a">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a5885692ecc6fda9dbd56077105c3530a"
class="el">setAlignment</a> (Qt::Alignment newAlignment)</td>
</tr>
<tr id="r_ad299a29fc6a54de3d0a2d266a7c830a8"
class="memitem:ad299a29fc6a54de3d0a2d266a7c830a8">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#ad299a29fc6a54de3d0a2d266a7c830a8"
class="el">setFullDelegate</a> (QQmlComponent *newFullDelegate)</td>
</tr>
<tr id="r_a8eb08dfc9159c2a6f1e4ad82cb77192d"
class="memitem:a8eb08dfc9159c2a6f1e4ad82cb77192d">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a8eb08dfc9159c2a6f1e4ad82cb77192d"
class="el">setHeightMode</a> (HeightMode newHeightMode)</td>
</tr>
<tr id="r_a787cb191892cc27ebbda50c5e55b9573"
class="memitem:a787cb191892cc27ebbda50c5e55b9573">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a787cb191892cc27ebbda50c5e55b9573"
class="el">setIconDelegate</a> (QQmlComponent *newIconDelegate)</td>
</tr>
<tr id="r_aab6110dff3ffea847decef1f596a617f"
class="memitem:aab6110dff3ffea847decef1f596a617f">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#aab6110dff3ffea847decef1f596a617f"
class="el">setLayoutDirection</a> (Qt::LayoutDirection
&amp;newLayoutDirection)</td>
</tr>
<tr id="r_a94bf71bdb20dcc9cb91741b3eee44cfe"
class="memitem:a94bf71bdb20dcc9cb91741b3eee44cfe">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a94bf71bdb20dcc9cb91741b3eee44cfe"
class="el">setMoreButton</a> (QQmlComponent *newMoreButton)</td>
</tr>
<tr id="r_acbe21076289ad234ced7415f4882c883"
class="memitem:acbe21076289ad234ced7415f4882c883">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#acbe21076289ad234ced7415f4882c883"
class="el">setSeparatorDelegate</a> (QQmlComponent
*newSeparatorDelegate)</td>
</tr>
<tr id="r_aba7c34c864e50e773d353216ec02d0a5"
class="memitem:aba7c34c864e50e773d353216ec02d0a5">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#aba7c34c864e50e773d353216ec02d0a5"
class="el">setSpacing</a> (qreal newSpacing)</td>
</tr>
<tr id="r_a61fe9606c6bc015b82a619808674f4a4"
class="memitem:a61fe9606c6bc015b82a619808674f4a4">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#a61fe9606c6bc015b82a619808674f4a4"
class="el">spacing</a> () const</td>
</tr>
<tr id="r_a1145e1da890565699d9a14be50ecf920"
class="memitem:a1145e1da890565699d9a14be50ecf920">
<td class="memItemLeft"><span
id="a1145e1da890565699d9a14be50ecf920"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>spacingChanged</strong> ()</td>
</tr>
<tr id="r_ad72db94a771652e16a5b66c0c8730ca6"
class="memitem:ad72db94a771652e16a5b66c0c8730ca6">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#ad72db94a771652e16a5b66c0c8730ca6"
class="el">visibleWidth</a> () const</td>
</tr>
<tr id="r_a8246543551797f0d0eff9316a7f5a157"
class="memitem:a8246543551797f0d0eff9316a7f5a157">
<td class="memItemLeft"><span
id="a8246543551797f0d0eff9316a7f5a157"></span> Q_SIGNAL void </td>
<td class="memItemRight"><strong>visibleWidthChanged</strong> ()</td>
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
<tr id="r_aa8dff1c215e484db8fb1476aa61b3dee"
class="memitem:aa8dff1c215e484db8fb1476aa61b3dee">
<td class="memItemLeft">static ToolBarLayoutAttached * </td>
<td class="memItemRight"><a href="#aa8dff1c215e484db8fb1476aa61b3dee"
class="el">qmlAttachedProperties</a> (QObject *object)</td>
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
<tr id="r_a5692c9e35c021d49431b8e97e5cac56e"
class="memitem:a5692c9e35c021d49431b8e97e5cac56e">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a5692c9e35c021d49431b8e97e5cac56e"
class="el">componentComplete</a> () override</td>
</tr>
<tr id="r_ab2228749f3c9263f5a711d0970a96944"
class="memitem:ab2228749f3c9263f5a711d0970a96944">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#ab2228749f3c9263f5a711d0970a96944"
class="el">geometryChange</a> (const QRectF &amp;newGeometry, const
QRectF &amp;oldGeometry) override</td>
</tr>
<tr id="r_aa0410b42facad111347a25aad7309193"
class="memitem:aa0410b42facad111347a25aad7309193">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#aa0410b42facad111347a25aad7309193"
class="el">itemChange</a> (QQuickItem::ItemChange change, const
QQuickItem::ItemChangeData &amp;data) override</td>
</tr>
<tr id="r_ae0373197eecd12ad248d5064515f6e54"
class="memitem:ae0373197eecd12ad248d5064515f6e54">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#ae0373197eecd12ad248d5064515f6e54"
class="el">updatePolish</a> () override</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

An item that creates delegates for actions and lays them out in a row.

\qmltype <a href="classToolBarLayout.html" class="el"
title="An item that creates delegates for actions and lays them out in a row.">ToolBarLayout</a>
\inqmlmodule org.kde.kirigami.layouts \inherits Item

This effectively combines RowLayout and Repeater in a single item, with
the addition of some extra performance enhancing tweaks. It will create
instances of fullDelegate and itemDelegate for each action in actions.
These are then positioned horizontally. Any action that ends up being
placed outside the width of the item is hidden and will be part of
hiddenActions.

The items created as delegates are always created asynchronously, to
avoid creation lag spikes. Each delegate has access to the action it was
created for through the action attached property.

Definition at line
<a href="toolbarlayout_8h_source.html#l00046" class="el">46</a> of file
<a href="toolbarlayout_8h_source.html" class="el">toolbarlayout.h</a>.

</div>

<span id="doc-typedef-members"></span>

## Member Typedef Documentation

<span id="accbfe706b2594e3584c7a035f0e38901"></span>

## <span class="permalink">[◆ ](#accbfe706b2594e3584c7a035f0e38901)</span>ActionsProperty

<div class="memitem">

<div class="memproto">

|  |
|----|
| using <a href="#accbfe706b2594e3584c7a035f0e38901"
class="el">ToolBarLayout::ActionsProperty</a> = QQmlListProperty\<QObject\> |

</div>

<div class="memdoc">

\qmlattachedproperty QtObject ToolBarLayout::action

The action this delegate was created for.

Definition at line
<a href="toolbarlayout_8h_source.html#l00176" class="el">176</a> of file
<a href="toolbarlayout_8h_source.html" class="el">toolbarlayout.h</a>.

</div>

</div>

<span id="doc-enum-members"></span>

## Member Enumeration Documentation

<span id="ad4a497f1f31231c68a1e0361a93d70ae"></span>

## <span class="permalink">[◆ ](#ad4a497f1f31231c68a1e0361a93d70ae)</span>HeightMode

<div class="memitem">

<div class="memproto">

|                                |
|--------------------------------|
| enum ToolBarLayout::HeightMode |

</div>

<div class="memdoc">

Definition at line
<a href="toolbarlayout_8h_source.html#l00178" class="el">178</a> of file
<a href="toolbarlayout_8h_source.html" class="el">toolbarlayout.h</a>.

</div>

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a93d1f0f34e96019d9ebdad3bf67534bb"></span>

## <span class="permalink">[◆ ](#a93d1f0f34e96019d9ebdad3bf67534bb)</span>actions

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
<td class="memname">QML_ELEMENTQQmlListProperty&lt;QObject&gt;
ToolBarLayout::actions</td>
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

\qmlproperty list\<QtObject\>
<a href="#a93d1f0f34e96019d9ebdad3bf67534bb"
class="el">ToolBarLayout::actions</a>

The actions this layout should create delegates for.

Definition at line
<a href="toolbarlayout_8h_source.html#l00056" class="el">56</a> of file
<a href="toolbarlayout_8h_source.html" class="el">toolbarlayout.h</a>.

</div>

</div>

<span id="a13a06732c90f5c74c4a922aca39340cb"></span>

## <span class="permalink">[◆ ](#a13a06732c90f5c74c4a922aca39340cb)</span>alignment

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
<td class="memname">Qt::Alignment ToolBarLayout::alignment</td>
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

\qmlproperty Qt.Alignment <a href="#a13a06732c90f5c74c4a922aca39340cb"
class="el">ToolBarLayout::alignment</a>

How to align the delegates within this layout.

When there is more space available than required by the visible
delegates, we need to determine how to place the delegates. This
property determines how to do that. Note that the moreButton, if
visible, will always be placed at the end of the layout.

Definition at line
<a href="toolbarlayout_8h_source.html#l00120" class="el">120</a> of file
<a href="toolbarlayout_8h_source.html" class="el">toolbarlayout.h</a>.

</div>

</div>

<span id="aadd6732b0ab0e816b3d6408649d7e4a5"></span>

## <span class="permalink">[◆ ](#aadd6732b0ab0e816b3d6408649d7e4a5)</span>fullDelegate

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
<td class="memname">QQmlComponent * ToolBarLayout::fullDelegate</td>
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

\qmlproperty Component <a href="#aadd6732b0ab0e816b3d6408649d7e4a5"
class="el">ToolBarLayout::fullDelegate</a>

A component that is used to create full-size delegates from.

Each delegate has three states, it can be full-size, icon-only or
hidden. By default, the full-size delegate is used. When the action has
the DisplayHint.IconOnly hint set, it will always use the iconDelegate.
When it has the DisplayHint.KeepVisible hint set, it will use the
full-size delegate when it fits. If not, it will use the iconDelegate,
unless even that does not fit, in which case it will still be hidden.

Definition at line
<a href="toolbarlayout_8h_source.html#l00075" class="el">75</a> of file
<a href="toolbarlayout_8h_source.html" class="el">toolbarlayout.h</a>.

</div>

</div>

<span id="a6c14e09cbaf356aad42e8a320f6d0404"></span>

## <span class="permalink">[◆ ](#a6c14e09cbaf356aad42e8a320f6d0404)</span>heightMode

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
<td class="memname">HeightMode ToolBarLayout::heightMode</td>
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

\qmlproperty enumeration <a href="#a6c14e09cbaf356aad42e8a320f6d0404"
class="el">ToolBarLayout::heightMode</a> How to handle items that do not
match the toolbar's height.

When toolbar items do not match the height of the toolbar, there are
several ways we can deal with this. This property sets the preferred
way.

Available are: \list

- AlwaysCenter Always center items, allowing them to go outside the
  bounds of the layout if they are larger
- AlwaysFill Always match the height of the layout. Larger items will be
  reduced in height, smaller items will be increased
- ConstrainIfLarger If the item is larger than the toolbar, reduce its
  height. Otherwise center it in the toolbar \endlist

The default is HeightMode::ConstrainIfLarger .

Definition at line
<a href="toolbarlayout_8h_source.html#l00167" class="el">167</a> of file
<a href="toolbarlayout_8h_source.html" class="el">toolbarlayout.h</a>.

</div>

</div>

<span id="ad83c0f51f628f701c22ecac53c1fc1ff"></span>

## <span class="permalink">[◆ ](#ad83c0f51f628f701c22ecac53c1fc1ff)</span>hiddenActions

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
<td class="memname">QList&lt;QObject *&gt;
ToolBarLayout::hiddenActions</td>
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

\qmlproperty list\<QtObject\>
<a href="#ad83c0f51f628f701c22ecac53c1fc1ff"
class="el">ToolBarLayout::hiddenActions</a>

A list of actions that do not fit in the current view and are thus
hidden.

Definition at line
<a href="toolbarlayout_8h_source.html#l00062" class="el">62</a> of file
<a href="toolbarlayout_8h_source.html" class="el">toolbarlayout.h</a>.

</div>

</div>

<span id="a017e5f636f2ecf50e89bb78c87976dbb"></span>

## <span class="permalink">[◆ ](#a017e5f636f2ecf50e89bb78c87976dbb)</span>iconDelegate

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
<td class="memname">QQmlComponent * ToolBarLayout::iconDelegate</td>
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

\qmlproperty Component <a href="#a017e5f636f2ecf50e89bb78c87976dbb"
class="el">ToolBarLayout::iconDelegate</a>

A component that is used to create icon-only delegates from.

See also  
<a href="#aadd6732b0ab0e816b3d6408649d7e4a5" class="el">fullDelegate</a>

Definition at line
<a href="toolbarlayout_8h_source.html#l00083" class="el">83</a> of file
<a href="toolbarlayout_8h_source.html" class="el">toolbarlayout.h</a>.

</div>

</div>

<span id="a64299cf6b2ea6dab0f0d64e25458c3b9"></span>

## <span class="permalink">[◆ ](#a64299cf6b2ea6dab0f0d64e25458c3b9)</span>layoutDirection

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
<td class="memname">Qt::LayoutDirection
ToolBarLayout::layoutDirection</td>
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

\qmlproperty Qt.LayoutDirection
<a href="#a64299cf6b2ea6dab0f0d64e25458c3b9"
class="el">ToolBarLayout::layoutDirection</a>

Which direction to layout in.

This is primarily intended to support right-to-left layouts. When set to
LeftToRight, delegates will be layout with the first item on the left
and following items to the right of that. The more button will be placed
at the rightmost position. Alignment flags work normally.

When set to RightToLeft, delegates will be layout with the first item on
the right and following items to the left of that. The more button will
be placed at the leftmost position. Alignment flags are inverted, so
AlignLeft will align items to the right, and vice-versa.

Definition at line
<a href="toolbarlayout_8h_source.html#l00150" class="el">150</a> of file
<a href="toolbarlayout_8h_source.html" class="el">toolbarlayout.h</a>.

</div>

</div>

<span id="a8ae66a78e4046673fc51c5e843482fee"></span>

## <span class="permalink">[◆ ](#a8ae66a78e4046673fc51c5e843482fee)</span>minimumWidth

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
<td class="memname">qreal ToolBarLayout::minimumWidth</td>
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

\qmlproperty real <a href="#a8ae66a78e4046673fc51c5e843482fee"
class="el">ToolBarLayout::minimumWidth</a>

The minimum width this layout can have.

This is equal to the width of the moreButton.

Definition at line
<a href="toolbarlayout_8h_source.html#l00134" class="el">134</a> of file
<a href="toolbarlayout_8h_source.html" class="el">toolbarlayout.h</a>.

</div>

</div>

<span id="a249a4bd414e1ae174855a215ec7b1841"></span>

## <span class="permalink">[◆ ](#a249a4bd414e1ae174855a215ec7b1841)</span>moreButton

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
<td class="memname">QQmlComponent * ToolBarLayout::moreButton</td>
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

\qmlproperty Component <a href="#a249a4bd414e1ae174855a215ec7b1841"
class="el">ToolBarLayout::moreButton</a>

A component that is used to create the "more button" item from.

The more button is shown when there are actions that do not fit the
current view. It is intended to have functionality to show these hidden
actions, like popup a menu with them showing.

Definition at line
<a href="toolbarlayout_8h_source.html#l00103" class="el">103</a> of file
<a href="toolbarlayout_8h_source.html" class="el">toolbarlayout.h</a>.

</div>

</div>

<span id="aca4417dc4c3c5303b803dadba3d6a27d"></span>

## <span class="permalink">[◆ ](#aca4417dc4c3c5303b803dadba3d6a27d)</span>separatorDelegate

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
<td class="memname">QQmlComponent *
ToolBarLayout::separatorDelegate</td>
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

\qmlproperty Component <a href="#aca4417dc4c3c5303b803dadba3d6a27d"
class="el">ToolBarLayout::separatorDelegate</a>

A component that is used to create separator delegates from.

Since  
6.7

<!-- -->

See also  
<a href="#aadd6732b0ab0e816b3d6408649d7e4a5" class="el">fullDelegate</a>

Definition at line
<a href="toolbarlayout_8h_source.html#l00093" class="el">93</a> of file
<a href="toolbarlayout_8h_source.html" class="el">toolbarlayout.h</a>.

</div>

</div>

<span id="a875bf7e584bf2ce7d46d57ce43cc7461"></span>

## <span class="permalink">[◆ ](#a875bf7e584bf2ce7d46d57ce43cc7461)</span>spacing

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
<td class="memname">qreal ToolBarLayout::spacing</td>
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

\qmlproperty real <a href="#a875bf7e584bf2ce7d46d57ce43cc7461"
class="el">ToolBarLayout::spacing</a>

The amount of spacing between individual delegates.

Definition at line
<a href="toolbarlayout_8h_source.html#l00109" class="el">109</a> of file
<a href="toolbarlayout_8h_source.html" class="el">toolbarlayout.h</a>.

</div>

</div>

<span id="a84d7ea2b341f2345da79c3768e8308ac"></span>

## <span class="permalink">[◆ ](#a84d7ea2b341f2345da79c3768e8308ac)</span>visibleWidth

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
<td class="memname">qreal ToolBarLayout::visibleWidth</td>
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

\qmlproperty real <a href="#a84d7ea2b341f2345da79c3768e8308ac"
class="el">ToolBarLayout::visibleWidth</a>

The combined width of visible delegates in this layout.

Definition at line
<a href="toolbarlayout_8h_source.html#l00126" class="el">126</a> of file
<a href="toolbarlayout_8h_source.html" class="el">toolbarlayout.h</a>.

</div>

</div>

<span id="doc-constructors"></span>

## Constructor & Destructor Documentation

<span id="a8f1946ee9ca2da6bdae2ceb9fb813329"></span>

## <span class="permalink">[◆ ](#a8f1946ee9ca2da6bdae2ceb9fb813329)</span>ToolBarLayout()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| ToolBarLayout::ToolBarLayout | ( | QQuickItem \* | <span class="paramname">*parent*</span><span class="paramdefsep"> = </span><span class="paramdefval">nullptr</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="toolbarlayout_8cpp_source.html#l00097" class="el">97</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="a42a4c2e9f2591ef7cb9458e45879c163"></span>

## <span class="permalink">[◆ ](#a42a4c2e9f2591ef7cb9458e45879c163)</span>~ToolBarLayout()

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
<td class="memname">ToolBarLayout::~ToolBarLayout</td>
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
<a href="toolbarlayout_8cpp_source.html#l00124" class="el">124</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a09718a07b88985be01e6ab8e5697110c"></span>

## <span class="permalink">[◆ ](#a09718a07b88985be01e6ab8e5697110c)</span>actionsProperty()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| <a href="#accbfe706b2594e3584c7a035f0e38901"
class="el">ToolBarLayout::ActionsProperty</a> ToolBarLayout::actionsProperty | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="toolbarlayout_8cpp_source.html#l00128" class="el">128</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="ac5317fcf6be4b4c778250ff838ddd7eb"></span>

## <span class="permalink">[◆ ](#ac5317fcf6be4b4c778250ff838ddd7eb)</span>addAction()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void ToolBarLayout::addAction | ( | QObject \* | <span class="paramname">*action*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="toolbarlayout_8cpp_source.html#l00133" class="el">133</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="af492a7d7989137361c912ea2eff38ea9"></span>

## <span class="permalink">[◆ ](#af492a7d7989137361c912ea2eff38ea9)</span>alignment()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| Qt::Alignment ToolBarLayout::alignment | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="toolbarlayout_8cpp_source.html#l00279" class="el">279</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="a73d61d66d2e165167806b6a224a36eb9"></span>

## <span class="permalink">[◆ ](#a73d61d66d2e165167806b6a224a36eb9)</span>clearActions()

<div class="memitem">

<div class="memproto">

|                                  |     |                                 |     |     |
|----------------------------------|-----|---------------------------------|-----|-----|
| void ToolBarLayout::clearActions | (   | <span class="paramname"></span> | )   |     |

</div>

<div class="memdoc">

Definition at line
<a href="toolbarlayout_8cpp_source.html#l00171" class="el">171</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="a5692c9e35c021d49431b8e97e5cac56e"></span>

## <span class="permalink">[◆ ](#a5692c9e35c021d49431b8e97e5cac56e)</span>componentComplete()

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
<td class="memname">void ToolBarLayout::componentComplete</td>
<td>(</td>
<td class="paramname"><span class="paramname"><em></em></span></td>
<td>)</td>
<td></td>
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
<a href="toolbarlayout_8cpp_source.html#l00343" class="el">343</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="a75e5315477a0fd64cb63df5b686d2ed1"></span>

## <span class="permalink">[◆ ](#a75e5315477a0fd64cb63df5b686d2ed1)</span>fullDelegate()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QQmlComponent \* ToolBarLayout::fullDelegate | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="toolbarlayout_8cpp_source.html#l00192" class="el">192</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="ab2228749f3c9263f5a711d0970a96944"></span>

## <span class="permalink">[◆ ](#ab2228749f3c9263f5a711d0970a96944)</span>geometryChange()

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
<td class="memname">void ToolBarLayout::geometryChange</td>
<td>(</td>
<td class="paramtype">const QRectF &amp;</td>
<td class="paramname"><span
class="paramname"><em>newGeometry</em></span>,</td>
</tr>
<tr>
<td class="paramkey"></td>
<td></td>
<td class="paramtype">const QRectF &amp;</td>
<td class="paramname"><span
class="paramname"><em>oldGeometry</em></span> )</td>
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
<a href="toolbarlayout_8cpp_source.html#l00350" class="el">350</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="a5f69c4224eca93bc3143f296f56a19da"></span>

## <span class="permalink">[◆ ](#a5f69c4224eca93bc3143f296f56a19da)</span>heightMode()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| ToolBarLayout::HeightMode ToolBarLayout::heightMode | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="toolbarlayout_8cpp_source.html#l00321" class="el">321</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="ac0e5a2173d24182c0524be6b496f4a7b"></span>

## <span class="permalink">[◆ ](#ac0e5a2173d24182c0524be6b496f4a7b)</span>hiddenActions()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QList\< QObject \* \> ToolBarLayout::hiddenActions | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="toolbarlayout_8cpp_source.html#l00187" class="el">187</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="ab5d8451d407fb3f3ab42e0cf3a8d58c3"></span>

## <span class="permalink">[◆ ](#ab5d8451d407fb3f3ab42e0cf3a8d58c3)</span>iconDelegate()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QQmlComponent \* ToolBarLayout::iconDelegate | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="toolbarlayout_8cpp_source.html#l00209" class="el">209</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="aa0410b42facad111347a25aad7309193"></span>

## <span class="permalink">[◆ ](#aa0410b42facad111347a25aad7309193)</span>itemChange()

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
<td class="memname">void ToolBarLayout::itemChange</td>
<td>(</td>
<td class="paramtype">QQuickItem::ItemChange</td>
<td class="paramname"><span
class="paramname"><em>change</em></span>,</td>
</tr>
<tr>
<td class="paramkey"></td>
<td></td>
<td class="paramtype">const QQuickItem::ItemChangeData &amp;</td>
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
<a href="toolbarlayout_8cpp_source.html#l00358" class="el">358</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="ab0b51bd122fde998618a11469e0c106a"></span>

## <span class="permalink">[◆ ](#ab0b51bd122fde998618a11469e0c106a)</span>layoutDirection()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| Qt::LayoutDirection ToolBarLayout::layoutDirection | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="toolbarlayout_8cpp_source.html#l00305" class="el">305</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="aa234cf41bc14ff48a636dd3325e0180b"></span>

## <span class="permalink">[◆ ](#aa234cf41bc14ff48a636dd3325e0180b)</span>minimumWidth()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| qreal ToolBarLayout::minimumWidth | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="toolbarlayout_8cpp_source.html#l00300" class="el">300</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="af89b496e0280bd137721ba841f2838f1"></span>

## <span class="permalink">[◆ ](#af89b496e0280bd137721ba841f2838f1)</span>moreButton()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QQmlComponent \* ToolBarLayout::moreButton | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="toolbarlayout_8cpp_source.html#l00243" class="el">243</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="aa8dff1c215e484db8fb1476aa61b3dee"></span>

## <span class="permalink">[◆ ](#aa8dff1c215e484db8fb1476aa61b3dee)</span>qmlAttachedProperties()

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
<td class="memname">ToolBarLayoutAttached *
ToolBarLayout::qmlAttachedProperties</td>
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
class="mlabel inline">inline</span><span
class="mlabel static">static</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Definition at line
<a href="toolbarlayout_8h_source.html#l00246" class="el">246</a> of file
<a href="toolbarlayout_8h_source.html" class="el">toolbarlayout.h</a>.

</div>

</div>

<span id="a0ec57ee016a319c78803205174136bb6"></span>

## <span class="permalink">[◆ ](#a0ec57ee016a319c78803205174136bb6)</span>relayout()

<div class="memitem">

<div class="memproto">

|                              |     |                                 |     |     |
|------------------------------|-----|---------------------------------|-----|-----|
| void ToolBarLayout::relayout | (   | <span class="paramname"></span> | )   |     |

</div>

<div class="memdoc">

\qmlmethod void <a href="#a0ec57ee016a319c78803205174136bb6"
class="el">ToolBarLayout::relayout()</a> Queue a relayout of this
layout.

Note  
The layouting happens during the next scene graph polishing phase.

Definition at line
<a href="toolbarlayout_8cpp_source.html#l00337" class="el">337</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="a63b1502853660ce3d0d8280b5371d849"></span>

## <span class="permalink">[◆ ](#a63b1502853660ce3d0d8280b5371d849)</span>removeAction()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void ToolBarLayout::removeAction | ( | QObject \* | <span class="paramname">*action*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="toolbarlayout_8cpp_source.html#l00156" class="el">156</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="a079ff09e5cd0655cc0908901aeefc0d8"></span>

## <span class="permalink">[◆ ](#a079ff09e5cd0655cc0908901aeefc0d8)</span>separatorDelegate()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QQmlComponent \* ToolBarLayout::separatorDelegate | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="toolbarlayout_8cpp_source.html#l00226" class="el">226</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="a5885692ecc6fda9dbd56077105c3530a"></span>

## <span class="permalink">[◆ ](#a5885692ecc6fda9dbd56077105c3530a)</span>setAlignment()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void ToolBarLayout::setAlignment | ( | Qt::Alignment | <span class="paramname">*newAlignment*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="toolbarlayout_8cpp_source.html#l00284" class="el">284</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="ad299a29fc6a54de3d0a2d266a7c830a8"></span>

## <span class="permalink">[◆ ](#ad299a29fc6a54de3d0a2d266a7c830a8)</span>setFullDelegate()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void ToolBarLayout::setFullDelegate | ( | QQmlComponent \* | <span class="paramname">*newFullDelegate*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="toolbarlayout_8cpp_source.html#l00197" class="el">197</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="a8eb08dfc9159c2a6f1e4ad82cb77192d"></span>

## <span class="permalink">[◆ ](#a8eb08dfc9159c2a6f1e4ad82cb77192d)</span>setHeightMode()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void ToolBarLayout::setHeightMode | ( | HeightMode | <span class="paramname">*newHeightMode*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="toolbarlayout_8cpp_source.html#l00326" class="el">326</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="a787cb191892cc27ebbda50c5e55b9573"></span>

## <span class="permalink">[◆ ](#a787cb191892cc27ebbda50c5e55b9573)</span>setIconDelegate()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void ToolBarLayout::setIconDelegate | ( | QQmlComponent \* | <span class="paramname">*newIconDelegate*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="toolbarlayout_8cpp_source.html#l00214" class="el">214</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="aab6110dff3ffea847decef1f596a617f"></span>

## <span class="permalink">[◆ ](#aab6110dff3ffea847decef1f596a617f)</span>setLayoutDirection()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void ToolBarLayout::setLayoutDirection | ( | Qt::LayoutDirection & | <span class="paramname">*newLayoutDirection*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="toolbarlayout_8cpp_source.html#l00310" class="el">310</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="a94bf71bdb20dcc9cb91741b3eee44cfe"></span>

## <span class="permalink">[◆ ](#a94bf71bdb20dcc9cb91741b3eee44cfe)</span>setMoreButton()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void ToolBarLayout::setMoreButton | ( | QQmlComponent \* | <span class="paramname">*newMoreButton*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="toolbarlayout_8cpp_source.html#l00248" class="el">248</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="acbe21076289ad234ced7415f4882c883"></span>

## <span class="permalink">[◆ ](#acbe21076289ad234ced7415f4882c883)</span>setSeparatorDelegate()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void ToolBarLayout::setSeparatorDelegate | ( | QQmlComponent \* | <span class="paramname">*newSeparatorDelegate*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="toolbarlayout_8cpp_source.html#l00231" class="el">231</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="aba7c34c864e50e773d353216ec02d0a5"></span>

## <span class="permalink">[◆ ](#aba7c34c864e50e773d353216ec02d0a5)</span>setSpacing()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void ToolBarLayout::setSpacing | ( | qreal | <span class="paramname">*newSpacing*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="toolbarlayout_8cpp_source.html#l00268" class="el">268</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="a61fe9606c6bc015b82a619808674f4a4"></span>

## <span class="permalink">[◆ ](#a61fe9606c6bc015b82a619808674f4a4)</span>spacing()

<div class="memitem">

<div class="memproto">

|                              |     |                                 |     |       |
|------------------------------|-----|---------------------------------|-----|-------|
| qreal ToolBarLayout::spacing | (   | <span class="paramname"></span> | )   | const |

</div>

<div class="memdoc">

Definition at line
<a href="toolbarlayout_8cpp_source.html#l00263" class="el">263</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="ae0373197eecd12ad248d5064515f6e54"></span>

## <span class="permalink">[◆ ](#ae0373197eecd12ad248d5064515f6e54)</span>updatePolish()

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
<td class="memname">void ToolBarLayout::updatePolish</td>
<td>(</td>
<td class="paramname"><span class="paramname"><em></em></span></td>
<td>)</td>
<td></td>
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
<a href="toolbarlayout_8cpp_source.html#l00374" class="el">374</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

<span id="ad72db94a771652e16a5b66c0c8730ca6"></span>

## <span class="permalink">[◆ ](#ad72db94a771652e16a5b66c0c8730ca6)</span>visibleWidth()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| qreal ToolBarLayout::visibleWidth | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="toolbarlayout_8cpp_source.html#l00295" class="el">295</a> of
file <a href="toolbarlayout_8cpp_source.html"
class="el">toolbarlayout.cpp</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="toolbarlayout_8h_source.html" class="el">toolbarlayout.h</a>
- <a href="toolbarlayout_8cpp_source.html"
  class="el">toolbarlayout.cpp</a>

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
