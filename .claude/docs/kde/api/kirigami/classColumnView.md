<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# ColumnView

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=ColumnView)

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

ColumnView Class Reference

</div>

</div>

</div>

<div class="contents">

`#include <`<a href="columnview_8h_source.html"
class="el"><code>columnview.h</code></a>`>`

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
<tr id="r_aaf94770a1a88d4f6659598409b14299e"
class="memitem:aaf94770a1a88d4f6659598409b14299e">
<td class="memItemLeft">enum  </td>
<td class="memItemRight"><a href="#aaf94770a1a88d4f6659598409b14299e"
class="el">ColumnResizeMode</a> { <strong>FixedColumns</strong> = 0 ,
<strong>DynamicColumns</strong> , <strong>SingleColumn</strong> }</td>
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
<tr id="r_ad5445d93b4a33dd1491cca1287cdb700"
class="memitem:ad5445d93b4a33dd1491cca1287cdb700">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#ad5445d93b4a33dd1491cca1287cdb700"
class="el">acceptsMouse</a></td>
</tr>
<tr id="r_ab46e5b4ef9c5dbc59b808a19331509a0"
class="memitem:ab46e5b4ef9c5dbc59b808a19331509a0">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#ab46e5b4ef9c5dbc59b808a19331509a0"
class="el">bottomPadding</a></td>
</tr>
<tr id="r_ab6f43d383f23d5c2703e380253f6cb5f"
class="memitem:ab6f43d383f23d5c2703e380253f6cb5f">
<td class="memItemLeft">QML_ELEMENTColumnResizeMode </td>
<td class="memItemRight"><a href="#ab6f43d383f23d5c2703e380253f6cb5f"
class="el">columnResizeMode</a></td>
</tr>
<tr id="r_a995d13cfc763b980d86d740e7e07fc4f"
class="memitem:a995d13cfc763b980d86d740e7e07fc4f">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#a995d13cfc763b980d86d740e7e07fc4f"
class="el">columnWidth</a></td>
</tr>
<tr id="r_a1f4edad7a5125d25ce9955a14ab0f1d3"
class="memitem:a1f4edad7a5125d25ce9955a14ab0f1d3">
<td class="memItemLeft">QQmlListProperty&lt; QQuickItem &gt; </td>
<td class="memItemRight"><a href="#a1f4edad7a5125d25ce9955a14ab0f1d3"
class="el">contentChildren</a></td>
</tr>
<tr id="r_a2af033fd7df09ab144e022a8ecafab99"
class="memitem:a2af033fd7df09ab144e022a8ecafab99">
<td class="memItemLeft">QQmlListProperty&lt; QObject &gt; </td>
<td class="memItemRight"><a href="#a2af033fd7df09ab144e022a8ecafab99"
class="el">contentData</a></td>
</tr>
<tr id="r_a48d969346d02b4936ba322248dfbb9df"
class="memitem:a48d969346d02b4936ba322248dfbb9df">
<td class="memItemLeft">QQuickItem * </td>
<td class="memItemRight"><a href="#a48d969346d02b4936ba322248dfbb9df"
class="el">contentItem</a></td>
</tr>
<tr id="r_ac65602c500ccffadbcc249fa00adee1f"
class="memitem:ac65602c500ccffadbcc249fa00adee1f">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#ac65602c500ccffadbcc249fa00adee1f"
class="el">contentWidth</a></td>
</tr>
<tr id="r_a9f76ac086056cb803ff3b3fb6b300138"
class="memitem:a9f76ac086056cb803ff3b3fb6b300138">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#a9f76ac086056cb803ff3b3fb6b300138"
class="el">contentX</a></td>
</tr>
<tr id="r_a7285f0dcaba938b295e88b2fbd3899aa"
class="memitem:a7285f0dcaba938b295e88b2fbd3899aa">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#a7285f0dcaba938b295e88b2fbd3899aa"
class="el">count</a></td>
</tr>
<tr id="r_a4c3b07207020d9a3d8817902556c1082"
class="memitem:a4c3b07207020d9a3d8817902556c1082">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#a4c3b07207020d9a3d8817902556c1082"
class="el">currentIndex</a></td>
</tr>
<tr id="r_a9e65342b72219eed9fa582dcbd8cb199"
class="memitem:a9e65342b72219eed9fa582dcbd8cb199">
<td class="memItemLeft">QQuickItem * </td>
<td class="memItemRight"><a href="#a9e65342b72219eed9fa582dcbd8cb199"
class="el">currentItem</a></td>
</tr>
<tr id="r_abe422a2f9ef3883660bb1cc28371318c"
class="memitem:abe422a2f9ef3883660bb1cc28371318c">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#abe422a2f9ef3883660bb1cc28371318c"
class="el">dragging</a></td>
</tr>
<tr id="r_aef0283f72dee7a0b47b9e2652f19bf54"
class="memitem:aef0283f72dee7a0b47b9e2652f19bf54">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#aef0283f72dee7a0b47b9e2652f19bf54"
class="el">interactive</a></td>
</tr>
<tr id="r_ae6052544b813fc360c9c470a238c8289"
class="memitem:ae6052544b813fc360c9c470a238c8289">
<td class="memItemLeft">QQuickItem * </td>
<td class="memItemRight"><a href="#ae6052544b813fc360c9c470a238c8289"
class="el">leadingVisibleItem</a></td>
</tr>
<tr id="r_a228f3a81dbc8872a6192071b45fe5373"
class="memitem:a228f3a81dbc8872a6192071b45fe5373">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a228f3a81dbc8872a6192071b45fe5373"
class="el">moving</a></td>
</tr>
<tr id="r_a103a70cfc214fe7b1cb09f34608390de"
class="memitem:a103a70cfc214fe7b1cb09f34608390de">
<td class="memItemLeft">QString </td>
<td class="memItemRight"><a href="#a103a70cfc214fe7b1cb09f34608390de"
class="el">savedState</a></td>
</tr>
<tr id="r_aba42d955c58e79b65cacf4e3d75f247d"
class="memitem:aba42d955c58e79b65cacf4e3d75f247d">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#aba42d955c58e79b65cacf4e3d75f247d"
class="el">scrollDuration</a></td>
</tr>
<tr id="r_aeff9803970fe3c9d0b24191fccb8db89"
class="memitem:aeff9803970fe3c9d0b24191fccb8db89">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#aeff9803970fe3c9d0b24191fccb8db89"
class="el">separatorVisible</a></td>
</tr>
<tr id="r_a7143b1064876e9b13917074ab73c18c2"
class="memitem:a7143b1064876e9b13917074ab73c18c2">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#a7143b1064876e9b13917074ab73c18c2"
class="el">topPadding</a></td>
</tr>
<tr id="r_a635e157840722a9e4fae53aaf5f80c57"
class="memitem:a635e157840722a9e4fae53aaf5f80c57">
<td class="memItemLeft">QQuickItem * </td>
<td class="memItemRight"><a href="#a635e157840722a9e4fae53aaf5f80c57"
class="el">trailingVisibleItem</a></td>
</tr>
<tr id="r_a9ac3385823de1e5f350daac2f70b14bb"
class="memitem:a9ac3385823de1e5f350daac2f70b14bb">
<td class="memItemLeft">QList&lt; QQuickItem * &gt; </td>
<td class="memItemRight"><a href="#a9ac3385823de1e5f350daac2f70b14bb"
class="el">visibleItems</a></td>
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
<tr id="r_ab79798e25ae4a144433a24d54ea22510"
class="memitem:ab79798e25ae4a144433a24d54ea22510">
<td class="memItemLeft"><span
id="ab79798e25ae4a144433a24d54ea22510"></span> void </td>
<td class="memItemRight"><strong>acceptsMouseChanged</strong> ()</td>
</tr>
<tr id="r_aa5c1a92cab752303296ed3cc348b7dcb"
class="memitem:aa5c1a92cab752303296ed3cc348b7dcb">
<td class="memItemLeft"><span
id="aa5c1a92cab752303296ed3cc348b7dcb"></span> void </td>
<td class="memItemRight"><strong>bottomPaddingChanged</strong> ()</td>
</tr>
<tr id="r_a8973cfd55f23aa447d0867130563f7e2"
class="memitem:a8973cfd55f23aa447d0867130563f7e2">
<td class="memItemLeft"><span
id="a8973cfd55f23aa447d0867130563f7e2"></span> void </td>
<td class="memItemRight"><strong>columnResizeModeChanged</strong>
()</td>
</tr>
<tr id="r_a253a720e48f9a76f4f923ab394580123"
class="memitem:a253a720e48f9a76f4f923ab394580123">
<td class="memItemLeft"><span
id="a253a720e48f9a76f4f923ab394580123"></span> void </td>
<td class="memItemRight"><strong>columnWidthChanged</strong> ()</td>
</tr>
<tr id="r_a586f9b9b8c1fafbcedd701a2695edc90"
class="memitem:a586f9b9b8c1fafbcedd701a2695edc90">
<td class="memItemLeft"><span
id="a586f9b9b8c1fafbcedd701a2695edc90"></span> void </td>
<td class="memItemRight"><strong>contentChildrenChanged</strong> ()</td>
</tr>
<tr id="r_ac75436a7c348be62252ac25f038cfe7a"
class="memitem:ac75436a7c348be62252ac25f038cfe7a">
<td class="memItemLeft"><span
id="ac75436a7c348be62252ac25f038cfe7a"></span> void </td>
<td class="memItemRight"><strong>contentWidthChanged</strong> ()</td>
</tr>
<tr id="r_a1d48aa9ae3c4c90df6446374a5091319"
class="memitem:a1d48aa9ae3c4c90df6446374a5091319">
<td class="memItemLeft"><span
id="a1d48aa9ae3c4c90df6446374a5091319"></span> void </td>
<td class="memItemRight"><strong>contentXChanged</strong> ()</td>
</tr>
<tr id="r_a92b2a8f09209b1bd0d6009b542050332"
class="memitem:a92b2a8f09209b1bd0d6009b542050332">
<td class="memItemLeft"><span
id="a92b2a8f09209b1bd0d6009b542050332"></span> void </td>
<td class="memItemRight"><strong>countChanged</strong> ()</td>
</tr>
<tr id="r_a8b231cf41fce4fb197694930bcdda622"
class="memitem:a8b231cf41fce4fb197694930bcdda622">
<td class="memItemLeft"><span
id="a8b231cf41fce4fb197694930bcdda622"></span> void </td>
<td class="memItemRight"><strong>currentIndexChanged</strong> ()</td>
</tr>
<tr id="r_a3057f27d99d62f8a2453f4883eb53156"
class="memitem:a3057f27d99d62f8a2453f4883eb53156">
<td class="memItemLeft"><span
id="a3057f27d99d62f8a2453f4883eb53156"></span> void </td>
<td class="memItemRight"><strong>currentItemChanged</strong> ()</td>
</tr>
<tr id="r_aac559e0115ec56d22bd7226aca214890"
class="memitem:aac559e0115ec56d22bd7226aca214890">
<td class="memItemLeft"><span
id="aac559e0115ec56d22bd7226aca214890"></span> void </td>
<td class="memItemRight"><strong>draggingChanged</strong> ()</td>
</tr>
<tr id="r_a9c1cbbfbb45de9906996a076ac3e6b7d"
class="memitem:a9c1cbbfbb45de9906996a076ac3e6b7d">
<td class="memItemLeft"><span
id="a9c1cbbfbb45de9906996a076ac3e6b7d"></span> void </td>
<td class="memItemRight"><strong>interactiveChanged</strong> ()</td>
</tr>
<tr id="r_afd34ef0aad4dce5d721d89dd85ece52e"
class="memitem:afd34ef0aad4dce5d721d89dd85ece52e">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#afd34ef0aad4dce5d721d89dd85ece52e"
class="el">itemInserted</a> (int position, QQuickItem *item)</td>
</tr>
<tr id="r_a32eb264314ea21e8e3f96f24a9d4c2ae"
class="memitem:a32eb264314ea21e8e3f96f24a9d4c2ae">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a32eb264314ea21e8e3f96f24a9d4c2ae"
class="el">itemRemoved</a> (QQuickItem *item)</td>
</tr>
<tr id="r_a247f8a628c4a1f03b41934a0accf5669"
class="memitem:a247f8a628c4a1f03b41934a0accf5669">
<td class="memItemLeft"><span
id="a247f8a628c4a1f03b41934a0accf5669"></span> void </td>
<td class="memItemRight"><strong>leadingVisibleItemChanged</strong>
()</td>
</tr>
<tr id="r_acef8ae52bc4d461a6e0717621b97c9af"
class="memitem:acef8ae52bc4d461a6e0717621b97c9af">
<td class="memItemLeft"><span
id="acef8ae52bc4d461a6e0717621b97c9af"></span> void </td>
<td class="memItemRight"><strong>movingChanged</strong> ()</td>
</tr>
<tr id="r_a1f9b75cf69b77b336a95fd4f6e510070"
class="memitem:a1f9b75cf69b77b336a95fd4f6e510070">
<td class="memItemLeft"><span
id="a1f9b75cf69b77b336a95fd4f6e510070"></span> void </td>
<td class="memItemRight"><strong>savedStateChanged</strong> ()</td>
</tr>
<tr id="r_a20c7392355a5dedd0f2a1a09ed9dc353"
class="memitem:a20c7392355a5dedd0f2a1a09ed9dc353">
<td class="memItemLeft"><span
id="a20c7392355a5dedd0f2a1a09ed9dc353"></span> void </td>
<td class="memItemRight"><strong>scrollDurationChanged</strong> ()</td>
</tr>
<tr id="r_a1491a71a9ab81b5cfe3252d8aa321054"
class="memitem:a1491a71a9ab81b5cfe3252d8aa321054">
<td class="memItemLeft"><span
id="a1491a71a9ab81b5cfe3252d8aa321054"></span> void </td>
<td class="memItemRight"><strong>separatorVisibleChanged</strong>
()</td>
</tr>
<tr id="r_a2406b149947ce8c796a074230e384ad7"
class="memitem:a2406b149947ce8c796a074230e384ad7">
<td class="memItemLeft"><span
id="a2406b149947ce8c796a074230e384ad7"></span> void </td>
<td class="memItemRight"><strong>topPaddingChanged</strong> ()</td>
</tr>
<tr id="r_a6372b606584df7a8e3a9e7ba063e77ce"
class="memitem:a6372b606584df7a8e3a9e7ba063e77ce">
<td class="memItemLeft"><span
id="a6372b606584df7a8e3a9e7ba063e77ce"></span> void </td>
<td class="memItemRight"><strong>trailingVisibleItemChanged</strong>
()</td>
</tr>
<tr id="r_a1c961135fe926c3eb6a5ad54446d7539"
class="memitem:a1c961135fe926c3eb6a5ad54446d7539">
<td class="memItemLeft"><span
id="a1c961135fe926c3eb6a5ad54446d7539"></span> void </td>
<td class="memItemRight"><strong>visibleItemsChanged</strong> ()</td>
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
<td colspan="2"><h2 id="header-pub-slots" class="groupheader"><span
id="pub-slots"></span> Public Slots</h2></td>
</tr>
<tr id="r_a7f2e27c3699eb1903702e182b9141d7b"
class="memitem:a7f2e27c3699eb1903702e182b9141d7b">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a7f2e27c3699eb1903702e182b9141d7b"
class="el">addItem</a> (QQuickItem *item)</td>
</tr>
<tr id="r_a9434ac01a4dc7a1e9b0706f8f9b34b60"
class="memitem:a9434ac01a4dc7a1e9b0706f8f9b34b60">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a9434ac01a4dc7a1e9b0706f8f9b34b60"
class="el">clear</a> ()</td>
</tr>
<tr id="r_a84a27474066e09b34822cb7c5ebb755c"
class="memitem:a84a27474066e09b34822cb7c5ebb755c">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a84a27474066e09b34822cb7c5ebb755c"
class="el">containsItem</a> (QQuickItem *item)</td>
</tr>
<tr id="r_aeaa28a63c5c9d594d8ad1b6c68c113cb"
class="memitem:aeaa28a63c5c9d594d8ad1b6c68c113cb">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#aeaa28a63c5c9d594d8ad1b6c68c113cb"
class="el">insertItem</a> (int pos, QQuickItem *item)</td>
</tr>
<tr id="r_a805e8590dec61d495468773e8921e970"
class="memitem:a805e8590dec61d495468773e8921e970">
<td class="memItemLeft">QQuickItem * </td>
<td class="memItemRight"><a href="#a805e8590dec61d495468773e8921e970"
class="el">itemAt</a> (qreal x, qreal y)</td>
</tr>
<tr id="r_ad0c8bb0b369d08eb54707eff33e4aa46"
class="memitem:ad0c8bb0b369d08eb54707eff33e4aa46">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#ad0c8bb0b369d08eb54707eff33e4aa46"
class="el">moveItem</a> (int from, int to)</td>
</tr>
<tr id="r_a4872c672a8bde1a6fe7f947b1231bcd2"
class="memitem:a4872c672a8bde1a6fe7f947b1231bcd2">
<td class="memItemLeft">Q_INVOKABLE QQuickItem * </td>
<td class="memItemRight"><a href="#a4872c672a8bde1a6fe7f947b1231bcd2"
class="el">removeItem</a> (const QVariant &amp;item)</td>
</tr>
<tr id="r_a5b6b977e5e3ea07d885a969491071276"
class="memitem:a5b6b977e5e3ea07d885a969491071276">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a5b6b977e5e3ea07d885a969491071276"
class="el">replaceItem</a> (int pos, QQuickItem *item)</td>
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
<tr id="r_a31db9c2719582a7b2172fe5a3c5108c8"
class="memitem:a31db9c2719582a7b2172fe5a3c5108c8">
<td class="memItemLeft"> </td>
<td class="memItemRight"><a href="#a31db9c2719582a7b2172fe5a3c5108c8"
class="el">ColumnView</a> (QQuickItem *parent=nullptr)</td>
</tr>
<tr id="r_a6b58e7f1d8ba1238b43c0cc5b225a3c8"
class="memitem:a6b58e7f1d8ba1238b43c0cc5b225a3c8">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a6b58e7f1d8ba1238b43c0cc5b225a3c8"
class="el">acceptsMouse</a> () const</td>
</tr>
<tr id="r_a5423d92281f6703f5f6fb7ae3d5c93ab"
class="memitem:a5423d92281f6703f5f6fb7ae3d5c93ab">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#a5423d92281f6703f5f6fb7ae3d5c93ab"
class="el">bottomPadding</a> () const</td>
</tr>
<tr id="r_a396140d3f274a08e58cad97b93dab596"
class="memitem:a396140d3f274a08e58cad97b93dab596">
<td class="memItemLeft"><a href="#aaf94770a1a88d4f6659598409b14299e"
class="el">ColumnResizeMode</a> </td>
<td class="memItemRight"><a href="#a396140d3f274a08e58cad97b93dab596"
class="el">columnResizeMode</a> () const</td>
</tr>
<tr id="r_ae240938cef4908a5addead9ce009ab66"
class="memitem:ae240938cef4908a5addead9ce009ab66">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#ae240938cef4908a5addead9ce009ab66"
class="el">columnWidth</a> () const</td>
</tr>
<tr id="r_a6dc04b6764214eba742e6a1b6f1f8a00"
class="memitem:a6dc04b6764214eba742e6a1b6f1f8a00">
<td class="memItemLeft"><span
id="a6dc04b6764214eba742e6a1b6f1f8a00"></span> QQmlListProperty&lt;
QQuickItem &gt; </td>
<td class="memItemRight"><strong>contentChildren</strong> ()</td>
</tr>
<tr id="r_a6603e692cab447270269a43cf12d50e4"
class="memitem:a6603e692cab447270269a43cf12d50e4">
<td class="memItemLeft"><span
id="a6603e692cab447270269a43cf12d50e4"></span> QQmlListProperty&lt;
QObject &gt; </td>
<td class="memItemRight"><strong>contentData</strong> ()</td>
</tr>
<tr id="r_adb5dcd2a9b0130a94f792e5e0a112993"
class="memitem:adb5dcd2a9b0130a94f792e5e0a112993">
<td class="memItemLeft">QQuickItem * </td>
<td class="memItemRight"><a href="#adb5dcd2a9b0130a94f792e5e0a112993"
class="el">contentItem</a> () const</td>
</tr>
<tr id="r_a07bcf132e80fd793eb4dd308406ac3a2"
class="memitem:a07bcf132e80fd793eb4dd308406ac3a2">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#a07bcf132e80fd793eb4dd308406ac3a2"
class="el">contentWidth</a> () const</td>
</tr>
<tr id="r_a845e29a2b1f6ed337a7a48b35972f4ad"
class="memitem:a845e29a2b1f6ed337a7a48b35972f4ad">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#a845e29a2b1f6ed337a7a48b35972f4ad"
class="el">contentX</a> () const</td>
</tr>
<tr id="r_a41d8374e5e7affbaa171210de10baa14"
class="memitem:a41d8374e5e7affbaa171210de10baa14">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#a41d8374e5e7affbaa171210de10baa14"
class="el">count</a> () const</td>
</tr>
<tr id="r_a2ba7d5905e34707c08fdc9f877059321"
class="memitem:a2ba7d5905e34707c08fdc9f877059321">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#a2ba7d5905e34707c08fdc9f877059321"
class="el">currentIndex</a> () const</td>
</tr>
<tr id="r_ad434d821a39dfed5b62eef4f29700c5c"
class="memitem:ad434d821a39dfed5b62eef4f29700c5c">
<td class="memItemLeft"><span
id="ad434d821a39dfed5b62eef4f29700c5c"></span> QQuickItem * </td>
<td class="memItemRight"><strong>currentItem</strong> ()</td>
</tr>
<tr id="r_a9473d33c280b2a27ad1616f9aba64d7e"
class="memitem:a9473d33c280b2a27ad1616f9aba64d7e">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a9473d33c280b2a27ad1616f9aba64d7e"
class="el">dragging</a> () const</td>
</tr>
<tr id="r_aa0b64d5fa59a79539581aad99b7c9c3b"
class="memitem:aa0b64d5fa59a79539581aad99b7c9c3b">
<td class="memItemLeft">Q_INVOKABLE QQuickItem * </td>
<td class="memItemRight"><a href="#aa0b64d5fa59a79539581aad99b7c9c3b"
class="el">get</a> (int index)</td>
</tr>
<tr id="r_a3f571a9b2244446bfbb4df41f0f1756f"
class="memitem:a3f571a9b2244446bfbb4df41f0f1756f">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a3f571a9b2244446bfbb4df41f0f1756f"
class="el">interactive</a> () const</td>
</tr>
<tr id="r_adb58a9e10c13063d504ce61fe891da59"
class="memitem:adb58a9e10c13063d504ce61fe891da59">
<td class="memItemLeft">QQuickItem * </td>
<td class="memItemRight"><a href="#adb58a9e10c13063d504ce61fe891da59"
class="el">leadingVisibleItem</a> () const</td>
</tr>
<tr id="r_a030af91670d6eb3c53fbe035103b5f8d"
class="memitem:a030af91670d6eb3c53fbe035103b5f8d">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a030af91670d6eb3c53fbe035103b5f8d"
class="el">moving</a> () const</td>
</tr>
<tr id="r_a9d1ecb5a4a3e7f612048404d0d1ee5f2"
class="memitem:a9d1ecb5a4a3e7f612048404d0d1ee5f2">
<td class="memItemLeft">Q_INVOKABLE QQuickItem * </td>
<td class="memItemRight"><a href="#a9d1ecb5a4a3e7f612048404d0d1ee5f2"
class="el">pop</a> ()</td>
</tr>
<tr id="r_a3cf8321b4e480528cde18dec9d2305d8"
class="memitem:a3cf8321b4e480528cde18dec9d2305d8">
<td class="memItemLeft">Q_INVOKABLE QQuickItem * </td>
<td class="memItemRight"><a href="#a3cf8321b4e480528cde18dec9d2305d8"
class="el">pop</a> (const QVariant &amp;item)</td>
</tr>
<tr id="r_af4e82de5b9a9aa52a33b9cd33c197188"
class="memitem:af4e82de5b9a9aa52a33b9cd33c197188">
<td class="memItemLeft">QQuickItem * </td>
<td class="memItemRight"><a href="#af4e82de5b9a9aa52a33b9cd33c197188"
class="el">pop</a> (int index)</td>
</tr>
<tr id="r_ae0d304f35de4b596d8c0b501f49b77db"
class="memitem:ae0d304f35de4b596d8c0b501f49b77db">
<td class="memItemLeft">QQuickItem * </td>
<td class="memItemRight"><a href="#ae0d304f35de4b596d8c0b501f49b77db"
class="el">pop</a> (QQuickItem *item)</td>
</tr>
<tr id="r_a2a21b27bfed318c9e2865c7bf78e837b"
class="memitem:a2a21b27bfed318c9e2865c7bf78e837b">
<td class="memItemLeft">QQuickItem * </td>
<td class="memItemRight"><a href="#a2a21b27bfed318c9e2865c7bf78e837b"
class="el">removeItem</a> (int index)</td>
</tr>
<tr id="r_a1aab83c4d73cee96e591e8134827b9ca"
class="memitem:a1aab83c4d73cee96e591e8134827b9ca">
<td class="memItemLeft">QQuickItem * </td>
<td class="memItemRight"><a href="#a1aab83c4d73cee96e591e8134827b9ca"
class="el">removeItem</a> (QQuickItem *item)</td>
</tr>
<tr id="r_ae0e19ddd96038f7a5b369b8773f90d7d"
class="memitem:ae0e19ddd96038f7a5b369b8773f90d7d">
<td class="memItemLeft"><span
id="ae0e19ddd96038f7a5b369b8773f90d7d"></span> QString </td>
<td class="memItemRight"><strong>savedState</strong> ()</td>
</tr>
<tr id="r_a4ca4b02115b6c60e0616df58d6958649"
class="memitem:a4ca4b02115b6c60e0616df58d6958649">
<td class="memItemLeft">int </td>
<td class="memItemRight"><a href="#a4ca4b02115b6c60e0616df58d6958649"
class="el">scrollDuration</a> () const</td>
</tr>
<tr id="r_adc1a0b8d7879855d348fec7f23d124d1"
class="memitem:adc1a0b8d7879855d348fec7f23d124d1">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#adc1a0b8d7879855d348fec7f23d124d1"
class="el">separatorVisible</a> () const</td>
</tr>
<tr id="r_a1c0d164d0659e92984f65b4391ea35d1"
class="memitem:a1c0d164d0659e92984f65b4391ea35d1">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a1c0d164d0659e92984f65b4391ea35d1"
class="el">setAcceptsMouse</a> (bool accepts)</td>
</tr>
<tr id="r_ad89f0219ed6848edd59846ee0defb08a"
class="memitem:ad89f0219ed6848edd59846ee0defb08a">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#ad89f0219ed6848edd59846ee0defb08a"
class="el">setBottomPadding</a> (qreal padding)</td>
</tr>
<tr id="r_a5542dd53ecdc30e795db5ada42afc8f2"
class="memitem:a5542dd53ecdc30e795db5ada42afc8f2">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a5542dd53ecdc30e795db5ada42afc8f2"
class="el">setColumnResizeMode</a> (<a
href="#aaf94770a1a88d4f6659598409b14299e"
class="el">ColumnResizeMode</a> mode)</td>
</tr>
<tr id="r_af682668fa128bb66e555367d09005cd8"
class="memitem:af682668fa128bb66e555367d09005cd8">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#af682668fa128bb66e555367d09005cd8"
class="el">setColumnWidth</a> (qreal width)</td>
</tr>
<tr id="r_a052fde170bfd7d602e30f4efabf6667d"
class="memitem:a052fde170bfd7d602e30f4efabf6667d">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a052fde170bfd7d602e30f4efabf6667d"
class="el">setContentX</a> (qreal x) const</td>
</tr>
<tr id="r_a26e1fe8a787107ff94f48f1d389be79f"
class="memitem:a26e1fe8a787107ff94f48f1d389be79f">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a26e1fe8a787107ff94f48f1d389be79f"
class="el">setCurrentIndex</a> (int index)</td>
</tr>
<tr id="r_a9c615c02ac808692e4efc8334d3bc373"
class="memitem:a9c615c02ac808692e4efc8334d3bc373">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a9c615c02ac808692e4efc8334d3bc373"
class="el">setInteractive</a> (bool interactive)</td>
</tr>
<tr id="r_a51b4448fa6c7b25c0cf5f39d0d5a79bd"
class="memitem:a51b4448fa6c7b25c0cf5f39d0d5a79bd">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a51b4448fa6c7b25c0cf5f39d0d5a79bd"
class="el">setSavedState</a> (const QString &amp;state)</td>
</tr>
<tr id="r_a0cd58b1706314606019f074eb34a47a0"
class="memitem:a0cd58b1706314606019f074eb34a47a0">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a0cd58b1706314606019f074eb34a47a0"
class="el">setScrollDuration</a> (int duration)</td>
</tr>
<tr id="r_a84ebb8ad2fbc58bd1f01a1425d50a020"
class="memitem:a84ebb8ad2fbc58bd1f01a1425d50a020">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a84ebb8ad2fbc58bd1f01a1425d50a020"
class="el">setSeparatorVisible</a> (bool visible)</td>
</tr>
<tr id="r_a75c5637c38f2b5c90e19e33a495d429f"
class="memitem:a75c5637c38f2b5c90e19e33a495d429f">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a75c5637c38f2b5c90e19e33a495d429f"
class="el">setTopPadding</a> (qreal padding)</td>
</tr>
<tr id="r_a1834a4e117bd413c44270b3d10afaf06"
class="memitem:a1834a4e117bd413c44270b3d10afaf06">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#a1834a4e117bd413c44270b3d10afaf06"
class="el">topPadding</a> () const</td>
</tr>
<tr id="r_a1286e186bb8788856d965f25e1a01eef"
class="memitem:a1286e186bb8788856d965f25e1a01eef">
<td class="memItemLeft">QQuickItem * </td>
<td class="memItemRight"><a href="#a1286e186bb8788856d965f25e1a01eef"
class="el">trailingVisibleItem</a> () const</td>
</tr>
<tr id="r_a3d30821f60f7b010f994ef78b163f68c"
class="memitem:a3d30821f60f7b010f994ef78b163f68c">
<td class="memItemLeft">QList&lt; QQuickItem * &gt; </td>
<td class="memItemRight"><a href="#a3d30821f60f7b010f994ef78b163f68c"
class="el">visibleItems</a> () const</td>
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
<tr id="r_a06df81720229cb40fabe711d93f036bc"
class="memitem:a06df81720229cb40fabe711d93f036bc">
<td class="memItemLeft">static ColumnViewAttached * </td>
<td class="memItemRight"><a href="#a06df81720229cb40fabe711d93f036bc"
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
<tr id="r_afb7fe2b63b923738549d2011e19fff73"
class="memitem:afb7fe2b63b923738549d2011e19fff73">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#afb7fe2b63b923738549d2011e19fff73"
class="el">childMouseEventFilter</a> (QQuickItem *item, QEvent *event)
override</td>
</tr>
<tr id="r_ad5c01f2491f3e5af278932010a2808a6"
class="memitem:ad5c01f2491f3e5af278932010a2808a6">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#ad5c01f2491f3e5af278932010a2808a6"
class="el">classBegin</a> () override</td>
</tr>
<tr id="r_a09a545d6d4bc1268a8955832de308e35"
class="memitem:a09a545d6d4bc1268a8955832de308e35">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a09a545d6d4bc1268a8955832de308e35"
class="el">componentComplete</a> () override</td>
</tr>
<tr id="r_ad93e6dfd5b3f40bde4a4e094edcb6bf7"
class="memitem:ad93e6dfd5b3f40bde4a4e094edcb6bf7">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#ad93e6dfd5b3f40bde4a4e094edcb6bf7"
class="el">event</a> (QEvent *event) override</td>
</tr>
<tr id="r_a0f36b00ea2069b3ff2b0b84bb20bbd0a"
class="memitem:a0f36b00ea2069b3ff2b0b84bb20bbd0a">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a0f36b00ea2069b3ff2b0b84bb20bbd0a"
class="el">geometryChange</a> (const QRectF &amp;newGeometry, const
QRectF &amp;oldGeometry) override</td>
</tr>
<tr id="r_aeb98d9d909db70f52796b0447ecdb559"
class="memitem:aeb98d9d909db70f52796b0447ecdb559">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#aeb98d9d909db70f52796b0447ecdb559"
class="el">itemChange</a> (QQuickItem::ItemChange change, const
QQuickItem::ItemChangeData &amp;value) override</td>
</tr>
<tr id="r_a412707dcfb37023254c205b6da52d3d2"
class="memitem:a412707dcfb37023254c205b6da52d3d2">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a412707dcfb37023254c205b6da52d3d2"
class="el">mousePressEvent</a> (QMouseEvent *event) override</td>
</tr>
<tr id="r_a149510c8d9041fe6761d5d5bab3637cc"
class="memitem:a149510c8d9041fe6761d5d5bab3637cc">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a149510c8d9041fe6761d5d5bab3637cc"
class="el">mouseReleaseEvent</a> (QMouseEvent *event) override</td>
</tr>
<tr id="r_ac66b316a19286ac0a96722f31c62a21f"
class="memitem:ac66b316a19286ac0a96722f31c62a21f">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#ac66b316a19286ac0a96722f31c62a21f"
class="el">updatePolish</a> () override</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

A container that lays out items horizontally in a row.

\qmltype <a href="classColumnView.html" class="el"
title="A container that lays out items horizontally in a row.">ColumnView</a>
\inqmlmodule org.kde.kirigami.layouts \inherits Item

When not all items fit in the <a href="classColumnView.html" class="el"
title="A container that lays out items horizontally in a row.">ColumnView</a>,
it will behave like a Flickable and will be a scrollable view which
shows only a determined number of columns.

The columns can either all have the same fixed size (recommended), size
themselves with implicitWidth, or automatically expand to take all the
available width: by default the last column will always be the expanding
one.

Items inside the <a href="classColumnView.html" class="el"
title="A container that lays out items horizontally in a row.">ColumnView</a>
can access info of the view and set layouting hints via the
<a href="classColumnView.html" class="el"
title="A container that lays out items horizontally in a row.">ColumnView</a>
attached property.

This is the base for the implementation of
<a href="classPageRow.html" class="el"
title="A row-based navigation model that can be used with a set of interlinked information pages.">PageRow</a>.

Since  
2.7

Definition at line
<a href="columnview_8h_source.html#l00276" class="el">276</a> of file
<a href="columnview_8h_source.html" class="el">columnview.h</a>.

</div>

<span id="doc-enum-members"></span>

## Member Enumeration Documentation

<span id="aaf94770a1a88d4f6659598409b14299e"></span>

## <span class="permalink">[◆ ](#aaf94770a1a88d4f6659598409b14299e)</span>ColumnResizeMode

<div class="memitem">

<div class="memproto">

|                                                   |
|---------------------------------------------------|
| enum <a href="#aaf94770a1a88d4f6659598409b14299e" 
 class="el">ColumnView::ColumnResizeMode</a>        |

</div>

<div class="memdoc">

\value FixedColumns Every column is fixed at the same width of the
columnWidth property \value DynamicColumns Columns take their width from
their implicitWidth \value SingleColumn Only one column at a time is
shown, as wide as the viewport, eventual reservedSpace on the column's
attached property is ignored

Definition at line
<a href="columnview_8h_source.html#l00471" class="el">471</a> of file
<a href="columnview_8h_source.html" class="el">columnview.h</a>.

</div>

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="ad5445d93b4a33dd1491cca1287cdb700"></span>

## <span class="permalink">[◆ ](#ad5445d93b4a33dd1491cca1287cdb700)</span>acceptsMouse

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
<td class="memname">bool ColumnView::acceptsMouse</td>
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

**<a href="deprecated.html#_deprecated000007" class="el">Deprecated</a>**  
\qmlproperty bool <a href="#ad5445d93b4a33dd1491cca1287cdb700"
class="el">ColumnView::acceptsMouse</a>

This property is deprecated and doesn't have any effect

Definition at line
<a href="columnview_8h_source.html#l00427" class="el">427</a> of file
<a href="columnview_8h_source.html" class="el">columnview.h</a>.

</div>

</div>

<span id="ab46e5b4ef9c5dbc59b808a19331509a0"></span>

## <span class="permalink">[◆ ](#ab46e5b4ef9c5dbc59b808a19331509a0)</span>bottomPadding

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
<td class="memname">qreal ColumnView::bottomPadding</td>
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

\qmlproperty real <a href="#ab46e5b4ef9c5dbc59b808a19331509a0"
class="el">ColumnView::bottomPadding</a>

The padding this will have at the bottom

Definition at line
<a href="columnview_8h_source.html#l00358" class="el">358</a> of file
<a href="columnview_8h_source.html" class="el">columnview.h</a>.

</div>

</div>

<span id="ab6f43d383f23d5c2703e380253f6cb5f"></span>

## <span class="permalink">[◆ ](#ab6f43d383f23d5c2703e380253f6cb5f)</span>columnResizeMode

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
<td class="memname">QML_ELEMENTColumnResizeMode
ColumnView::columnResizeMode</td>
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

\qmlproperty enumeration <a href="#ab6f43d383f23d5c2703e380253f6cb5f"
class="el">ColumnView::columnResizeMode</a>

The strategy to follow while automatically resizing the columns

\qmlenumeratorsfrom <a href="#aaf94770a1a88d4f6659598409b14299e"
class="el">ColumnView::ColumnResizeMode</a>

The default is FixedColumns.

Definition at line
<a href="columnview_8h_source.html#l00291" class="el">291</a> of file
<a href="columnview_8h_source.html" class="el">columnview.h</a>.

</div>

</div>

<span id="a995d13cfc763b980d86d740e7e07fc4f"></span>

## <span class="permalink">[◆ ](#a995d13cfc763b980d86d740e7e07fc4f)</span>columnWidth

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
<td class="memname">qreal ColumnView::columnWidth</td>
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

\qmlproperty real <a href="#a995d13cfc763b980d86d740e7e07fc4f"
class="el">ColumnView::columnWidth</a>

The width of all columns when columnResizeMode is FixedColumns

Definition at line
<a href="columnview_8h_source.html#l00298" class="el">298</a> of file
<a href="columnview_8h_source.html" class="el">columnview.h</a>.

</div>

</div>

<span id="a1f4edad7a5125d25ce9955a14ab0f1d3"></span>

## <span class="permalink">[◆ ](#a1f4edad7a5125d25ce9955a14ab0f1d3)</span>contentChildren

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
<td class="memname">QQmlListProperty&lt; QQuickItem &gt;
ColumnView::contentChildren</td>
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

\qmlproperty list\<Item\> <a href="#a1f4edad7a5125d25ce9955a14ab0f1d3"
class="el">ColumnView::contentChildren</a>

Every column item the view contains

Definition at line
<a href="columnview_8h_source.html#l00435" class="el">435</a> of file
<a href="columnview_8h_source.html" class="el">columnview.h</a>.

</div>

</div>

<span id="a2af033fd7df09ab144e022a8ecafab99"></span>

## <span class="permalink">[◆ ](#a2af033fd7df09ab144e022a8ecafab99)</span>contentData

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
<td class="memname">QQmlListProperty&lt; QObject &gt;
ColumnView::contentData</td>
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
<a href="#a2af033fd7df09ab144e022a8ecafab99"
class="el">ColumnView::contentData</a> \qmldefault

every item declared inside the view, both visual and non-visual items

Definition at line
<a href="columnview_8h_source.html#l00442" class="el">442</a> of file
<a href="columnview_8h_source.html" class="el">columnview.h</a>.

</div>

</div>

<span id="a48d969346d02b4936ba322248dfbb9df"></span>

## <span class="permalink">[◆ ](#a48d969346d02b4936ba322248dfbb9df)</span>contentItem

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
<td class="memname">QQuickItem * ColumnView::contentItem</td>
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

\qmlproperty Item <a href="#a48d969346d02b4936ba322248dfbb9df"
class="el">ColumnView::contentItem</a> \readonly

The main content item of this view: it's the parent of the column items

Definition at line
<a href="columnview_8h_source.html#l00329" class="el">329</a> of file
<a href="columnview_8h_source.html" class="el">columnview.h</a>.

</div>

</div>

<span id="ac65602c500ccffadbcc249fa00adee1f"></span>

## <span class="permalink">[◆ ](#ac65602c500ccffadbcc249fa00adee1f)</span>contentWidth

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
<td class="memname">qreal ColumnView::contentWidth</td>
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

\qmlproperty real <a href="#ac65602c500ccffadbcc249fa00adee1f"
class="el">ColumnView::contentWidth</a> \readonly

The compound width of all columns in the view

Definition at line
<a href="columnview_8h_source.html#l00344" class="el">344</a> of file
<a href="columnview_8h_source.html" class="el">columnview.h</a>.

</div>

</div>

<span id="a9f76ac086056cb803ff3b3fb6b300138"></span>

## <span class="permalink">[◆ ](#a9f76ac086056cb803ff3b3fb6b300138)</span>contentX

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
<td class="memname">qreal ColumnView::contentX</td>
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

\qmlproperty real <a href="#a9f76ac086056cb803ff3b3fb6b300138"
class="el">ColumnView::contentX</a>

The value of the horizontal scroll of the view, in pixels

Definition at line
<a href="columnview_8h_source.html#l00336" class="el">336</a> of file
<a href="columnview_8h_source.html" class="el">columnview.h</a>.

</div>

</div>

<span id="a7285f0dcaba938b295e88b2fbd3899aa"></span>

## <span class="permalink">[◆ ](#a7285f0dcaba938b295e88b2fbd3899aa)</span>count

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
<td class="memname">int ColumnView::count</td>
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

\qmlproperty int <a href="#a7285f0dcaba938b295e88b2fbd3899aa"
class="el">ColumnView::count</a> \readonly

How many columns this view contains

Definition at line
<a href="columnview_8h_source.html#l00306" class="el">306</a> of file
<a href="columnview_8h_source.html" class="el">columnview.h</a>.

</div>

</div>

<span id="a4c3b07207020d9a3d8817902556c1082"></span>

## <span class="permalink">[◆ ](#a4c3b07207020d9a3d8817902556c1082)</span>currentIndex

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
<td class="memname">int ColumnView::currentIndex</td>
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

\qmlproperty int <a href="#a4c3b07207020d9a3d8817902556c1082"
class="el">ColumnView::currentIndex</a>

The position of the currently active column. The current column will
also have keyboard focus

Definition at line
<a href="columnview_8h_source.html#l00313" class="el">313</a> of file
<a href="columnview_8h_source.html" class="el">columnview.h</a>.

</div>

</div>

<span id="a9e65342b72219eed9fa582dcbd8cb199"></span>

## <span class="permalink">[◆ ](#a9e65342b72219eed9fa582dcbd8cb199)</span>currentItem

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
<td class="memname">QQuickItem * ColumnView::currentItem</td>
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

\qmlproperty Item <a href="#a9e65342b72219eed9fa582dcbd8cb199"
class="el">ColumnView::currentItem</a> \readonly

The currently active column. The current column will also have keyboard
focus

Definition at line
<a href="columnview_8h_source.html#l00321" class="el">321</a> of file
<a href="columnview_8h_source.html" class="el">columnview.h</a>.

</div>

</div>

<span id="abe422a2f9ef3883660bb1cc28371318c"></span>

## <span class="permalink">[◆ ](#abe422a2f9ef3883660bb1cc28371318c)</span>dragging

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
<td class="memname">bool ColumnView::dragging</td>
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

\qmlproperty bool <a href="#abe422a2f9ef3883660bb1cc28371318c"
class="el">ColumnView::dragging</a> \readonly

True when the user is dragging around with touch gestures the view
contents

Definition at line
<a href="columnview_8h_source.html#l00405" class="el">405</a> of file
<a href="columnview_8h_source.html" class="el">columnview.h</a>.

</div>

</div>

<span id="aef0283f72dee7a0b47b9e2652f19bf54"></span>

## <span class="permalink">[◆ ](#aef0283f72dee7a0b47b9e2652f19bf54)</span>interactive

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
<td class="memname">bool ColumnView::interactive</td>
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

\qmlproperty bool <a href="#aef0283f72dee7a0b47b9e2652f19bf54"
class="el">ColumnView::interactive</a>

True if it supports moving the contents by dragging

Definition at line
<a href="columnview_8h_source.html#l00420" class="el">420</a> of file
<a href="columnview_8h_source.html" class="el">columnview.h</a>.

</div>

</div>

<span id="ae6052544b813fc360c9c470a238c8289"></span>

## <span class="permalink">[◆ ](#ae6052544b813fc360c9c470a238c8289)</span>leadingVisibleItem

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
<td class="memname">QQuickItem * ColumnView::leadingVisibleItem</td>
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

\qmlproperty Item <a href="#ae6052544b813fc360c9c470a238c8289"
class="el">ColumnView::leadingVisibleItem</a> \readonly

The first of visibleItems provided from convenience

Definition at line
<a href="columnview_8h_source.html#l00388" class="el">388</a> of file
<a href="columnview_8h_source.html" class="el">columnview.h</a>.

</div>

</div>

<span id="a228f3a81dbc8872a6192071b45fe5373"></span>

## <span class="permalink">[◆ ](#a228f3a81dbc8872a6192071b45fe5373)</span>moving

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
<td class="memname">bool ColumnView::moving</td>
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

\qmlproperty bool <a href="#a228f3a81dbc8872a6192071b45fe5373"
class="el">ColumnView::moving</a> \readonly

True both when the user is dragging around with touch gestures the view
contents or the view is animating

Definition at line
<a href="columnview_8h_source.html#l00413" class="el">413</a> of file
<a href="columnview_8h_source.html" class="el">columnview.h</a>.

</div>

</div>

<span id="a103a70cfc214fe7b1cb09f34608390de"></span>

## <span class="permalink">[◆ ](#a103a70cfc214fe7b1cb09f34608390de)</span>savedState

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
<td class="memname">QString ColumnView::savedState</td>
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

\qmlproperty string <a href="#a103a70cfc214fe7b1cb09f34608390de"
class="el">ColumnView::savedState</a>

A JSon serialization of the columns widths. When columnResizeMode is
DynamicColumns, columns can be resized via mouse. When this is the case,
the sizes should be saved and restored on application startup.

Example code for saving and restore, assuming that the application
exposes a singleton called App that has a "columnViewState" property
that reads and writes to the config file:

\qml Component.onCompleted: pageStack.columnView.savedState =
App.columnViewState; columnView.onSavedStateChanged: {
App.columnViewState = pageStack.columnView.savedState; } \endqml

Definition at line
<a href="columnview_8h_source.html#l00461" class="el">461</a> of file
<a href="columnview_8h_source.html" class="el">columnview.h</a>.

</div>

</div>

<span id="aba42d955c58e79b65cacf4e3d75f247d"></span>

## <span class="permalink">[◆ ](#aba42d955c58e79b65cacf4e3d75f247d)</span>scrollDuration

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
<td class="memname">int ColumnView::scrollDuration</td>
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

\qmlproperty int <a href="#aba42d955c58e79b65cacf4e3d75f247d"
class="el">ColumnView::scrollDuration</a>

The duration for scrolling animations

Definition at line
<a href="columnview_8h_source.html#l00365" class="el">365</a> of file
<a href="columnview_8h_source.html" class="el">columnview.h</a>.

</div>

</div>

<span id="aeff9803970fe3c9d0b24191fccb8db89"></span>

## <span class="permalink">[◆ ](#aeff9803970fe3c9d0b24191fccb8db89)</span>separatorVisible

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
<td class="memname">bool ColumnView::separatorVisible</td>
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

\qmlproperty bool <a href="#aeff9803970fe3c9d0b24191fccb8db89"
class="el">ColumnView::separatorVisible</a>

True if columns should be visually separated by a separator line

Definition at line
<a href="columnview_8h_source.html#l00372" class="el">372</a> of file
<a href="columnview_8h_source.html" class="el">columnview.h</a>.

</div>

</div>

<span id="a7143b1064876e9b13917074ab73c18c2"></span>

## <span class="permalink">[◆ ](#a7143b1064876e9b13917074ab73c18c2)</span>topPadding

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
<td class="memname">qreal ColumnView::topPadding</td>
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

\qmlproperty real <a href="#a7143b1064876e9b13917074ab73c18c2"
class="el">ColumnView::topPadding</a>

The padding this will have at the top

Definition at line
<a href="columnview_8h_source.html#l00351" class="el">351</a> of file
<a href="columnview_8h_source.html" class="el">columnview.h</a>.

</div>

</div>

<span id="a635e157840722a9e4fae53aaf5f80c57"></span>

## <span class="permalink">[◆ ](#a635e157840722a9e4fae53aaf5f80c57)</span>trailingVisibleItem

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
<td class="memname">QQuickItem * ColumnView::trailingVisibleItem</td>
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

\qmlproperty Item <a href="#a635e157840722a9e4fae53aaf5f80c57"
class="el">ColumnView::trailingVisibleItem</a> \readonly

The last of visibleItems provided from convenience

Definition at line
<a href="columnview_8h_source.html#l00396" class="el">396</a> of file
<a href="columnview_8h_source.html" class="el">columnview.h</a>.

</div>

</div>

<span id="a9ac3385823de1e5f350daac2f70b14bb"></span>

## <span class="permalink">[◆ ](#a9ac3385823de1e5f350daac2f70b14bb)</span>visibleItems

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
<td class="memname">QList&lt;QQuickItem *&gt;
ColumnView::visibleItems</td>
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
<a href="#a9ac3385823de1e5f350daac2f70b14bb"
class="el">ColumnView::visibleItems</a> \readonly

The list of all visible column items that are at least partially in the
viewport at any given moment

Definition at line
<a href="columnview_8h_source.html#l00380" class="el">380</a> of file
<a href="columnview_8h_source.html" class="el">columnview.h</a>.

</div>

</div>

<span id="doc-constructors"></span>

## Constructor & Destructor Documentation

<span id="a31db9c2719582a7b2172fe5a3c5108c8"></span>

## <span class="permalink">[◆ ](#a31db9c2719582a7b2172fe5a3c5108c8)</span>ColumnView()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| ColumnView::ColumnView | ( | QQuickItem \* | <span class="paramname">*parent*</span><span class="paramdefsep"> = </span><span class="paramdefval">nullptr</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01023" class="el">1023</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a1f358fbbdcce8358f7aa26ebbfe78866"></span>

## <span class="permalink">[◆ ](#a1f358fbbdcce8358f7aa26ebbfe78866)</span>~ColumnView()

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
<td class="memname">ColumnView::~ColumnView</td>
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
<a href="columnview_8cpp_source.html#l01062" class="el">1062</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a6b58e7f1d8ba1238b43c0cc5b225a3c8"></span>

## <span class="permalink">[◆ ](#a6b58e7f1d8ba1238b43c0cc5b225a3c8)</span>acceptsMouse()

<div class="memitem">

<div class="memproto">

|                               |     |                                 |     |       |
|-------------------------------|-----|---------------------------------|-----|-------|
| bool ColumnView::acceptsMouse | (   | <span class="paramname"></span> | )   | const |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01315" class="el">1315</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a7f2e27c3699eb1903702e182b9141d7b"></span>

## <span class="permalink">[◆ ](#a7f2e27c3699eb1903702e182b9141d7b)</span>addItem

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
<td class="memname">void ColumnView::addItem</td>
<td>(</td>
<td class="paramtype">QQuickItem *</td>
<td class="paramname"><span class="paramname"><em>item</em></span></td>
<td>)</td>
<td></td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel slot">slot</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Pushes a new item at the end of the view

*item* the new item which will be reparented and managed

Definition at line
<a href="columnview_8cpp_source.html#l01331" class="el">1331</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a5423d92281f6703f5f6fb7ae3d5c93ab"></span>

## <span class="permalink">[◆ ](#a5423d92281f6703f5f6fb7ae3d5c93ab)</span>bottomPadding()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| qreal ColumnView::bottomPadding | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01209" class="el">1209</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="afb7fe2b63b923738549d2011e19fff73"></span>

## <span class="permalink">[◆ ](#afb7fe2b63b923738549d2011e19fff73)</span>childMouseEventFilter()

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
<td class="memname">bool ColumnView::childMouseEventFilter</td>
<td>(</td>
<td class="paramtype">QQuickItem *</td>
<td class="paramname"><span class="paramname"><em>item</em></span>,</td>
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
<a href="columnview_8cpp_source.html#l01745" class="el">1745</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="ad5c01f2491f3e5af278932010a2808a6"></span>

## <span class="permalink">[◆ ](#ad5c01f2491f3e5af278932010a2808a6)</span>classBegin()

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
<td class="memname">void ColumnView::classBegin</td>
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
<a href="columnview_8cpp_source.html#l01982" class="el">1982</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a9434ac01a4dc7a1e9b0706f8f9b34b60"></span>

## <span class="permalink">[◆ ](#a9434ac01a4dc7a1e9b0706f8f9b34b60)</span>clear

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
<td class="memname">void ColumnView::clear</td>
<td>(</td>
<td class="paramname"><span class="paramname"><em></em></span></td>
<td>)</td>
<td></td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel slot">slot</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Removes every item in the view. Items will be reparented to their old
parent. If they have JavaScript ownership and they didn't have an old
parent, they will be destroyed

Definition at line
<a href="columnview_8cpp_source.html#l01707" class="el">1707</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a396140d3f274a08e58cad97b93dab596"></span>

## <span class="permalink">[◆ ](#a396140d3f274a08e58cad97b93dab596)</span>columnResizeMode()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| <a href="#aaf94770a1a88d4f6659598409b14299e"
class="el">ColumnView::ColumnResizeMode</a> ColumnView::columnResizeMode | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01066" class="el">1066</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="ae240938cef4908a5addead9ce009ab66"></span>

## <span class="permalink">[◆ ](#ae240938cef4908a5addead9ce009ab66)</span>columnWidth()

<div class="memitem">

<div class="memproto">

|                               |     |                                 |     |       |
|-------------------------------|-----|---------------------------------|-----|-------|
| qreal ColumnView::columnWidth | (   | <span class="paramname"></span> | )   | const |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01086" class="el">1086</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a09a545d6d4bc1268a8955832de308e35"></span>

## <span class="permalink">[◆ ](#a09a545d6d4bc1268a8955832de308e35)</span>componentComplete()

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
<td class="memname">void ColumnView::componentComplete</td>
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
<a href="columnview_8cpp_source.html#l02003" class="el">2003</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a84a27474066e09b34822cb7c5ebb755c"></span>

## <span class="permalink">[◆ ](#a84a27474066e09b34822cb7c5ebb755c)</span>containsItem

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
<td class="memname">bool ColumnView::containsItem</td>
<td>(</td>
<td class="paramtype">QQuickItem *</td>
<td class="paramname"><span class="paramname"><em>item</em></span></td>
<td>)</td>
<td></td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel slot">slot</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Returnss true if the view contains the given item

Definition at line
<a href="columnview_8cpp_source.html#l01719" class="el">1719</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="adb5dcd2a9b0130a94f792e5e0a112993"></span>

## <span class="permalink">[◆ ](#adb5dcd2a9b0130a94f792e5e0a112993)</span>contentItem()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QQuickItem \* ColumnView::contentItem | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01225" class="el">1225</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a07bcf132e80fd793eb4dd308406ac3a2"></span>

## <span class="permalink">[◆ ](#a07bcf132e80fd793eb4dd308406ac3a2)</span>contentWidth()

<div class="memitem">

<div class="memproto">

|                                |     |                                 |     |       |
|--------------------------------|-----|---------------------------------|-----|-------|
| qreal ColumnView::contentWidth | (   | <span class="paramname"></span> | )   | const |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01273" class="el">1273</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a845e29a2b1f6ed337a7a48b35972f4ad"></span>

## <span class="permalink">[◆ ](#a845e29a2b1f6ed337a7a48b35972f4ad)</span>contentX()

<div class="memitem">

<div class="memproto">

|                            |     |                                 |     |       |
|----------------------------|-----|---------------------------------|-----|-------|
| qreal ColumnView::contentX | (   | <span class="paramname"></span> | )   | const |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01278" class="el">1278</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a41d8374e5e7affbaa171210de10baa14"></span>

## <span class="permalink">[◆ ](#a41d8374e5e7affbaa171210de10baa14)</span>count()

<div class="memitem">

<div class="memproto">

|                       |     |                                 |     |       |
|-----------------------|-----|---------------------------------|-----|-------|
| int ColumnView::count | (   | <span class="paramname"></span> | )   | const |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01188" class="el">1188</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a2ba7d5905e34707c08fdc9f877059321"></span>

## <span class="permalink">[◆ ](#a2ba7d5905e34707c08fdc9f877059321)</span>currentIndex()

<div class="memitem">

<div class="memproto">

|                              |     |                                 |     |       |
|------------------------------|-----|---------------------------------|-----|-------|
| int ColumnView::currentIndex | (   | <span class="paramname"></span> | )   | const |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01106" class="el">1106</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a9473d33c280b2a27ad1616f9aba64d7e"></span>

## <span class="permalink">[◆ ](#a9473d33c280b2a27ad1616f9aba64d7e)</span>dragging()

<div class="memitem">

<div class="memproto">

|                           |     |                                 |     |       |
|---------------------------|-----|---------------------------------|-----|-------|
| bool ColumnView::dragging | (   | <span class="paramname"></span> | )   | const |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01263" class="el">1263</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="ad93e6dfd5b3f40bde4a4e094edcb6bf7"></span>

## <span class="permalink">[◆ ](#ad93e6dfd5b3f40bde4a4e094edcb6bf7)</span>event()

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
<td class="memname">bool ColumnView::event</td>
<td>(</td>
<td class="paramtype">QEvent *</td>
<td class="paramname"><span class="paramname"><em>event</em></span></td>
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
<a href="columnview_8cpp_source.html#l01913" class="el">1913</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a0f36b00ea2069b3ff2b0b84bb20bbd0a"></span>

## <span class="permalink">[◆ ](#a0f36b00ea2069b3ff2b0b84bb20bbd0a)</span>geometryChange()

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
<td class="memname">void ColumnView::geometryChange</td>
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
<a href="columnview_8cpp_source.html#l01734" class="el">1734</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="aa0b64d5fa59a79539581aad99b7c9c3b"></span>

## <span class="permalink">[◆ ](#aa0b64d5fa59a79539581aad99b7c9c3b)</span>get()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| QQuickItem \* ColumnView::get | ( | int | <span class="paramname">*index*</span> | ) |  |

</div>

<div class="memdoc">

This method gets the item at index, if available.

\qmlmethod Item <a href="#aa0b64d5fa59a79539581aad99b7c9c3b" class="el"
title="This method gets the item at index, if available.">ColumnView::get(int
index)</a>

Note that if an invalid index is passed (either negative or greater then
depth - 1) nullptr will be returned

*index* The index of the item to get.

Since  
6.16

Definition at line
<a href="columnview_8cpp_source.html#l01620" class="el">1620</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="aeaa28a63c5c9d594d8ad1b6c68c113cb"></span>

## <span class="permalink">[◆ ](#aeaa28a63c5c9d594d8ad1b6c68c113cb)</span>insertItem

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
<td class="memname">void ColumnView::insertItem</td>
<td>(</td>
<td class="paramtype">int</td>
<td class="paramname"><span class="paramname"><em>pos</em></span>,</td>
</tr>
<tr>
<td class="paramkey"></td>
<td></td>
<td class="paramtype">QQuickItem *</td>
<td class="paramname"><span
class="paramname"><em>item</em></span> )</td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel slot">slot</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Inserts a new item in the view at a given position. The current Item
will not be changed, currentIndex will be adjusted accordingly if needed
to keep the same current item.

*pos* the position we want the new item to be inserted in

*item* the new item which will be reparented and managed

Definition at line
<a href="columnview_8cpp_source.html#l01336" class="el">1336</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a3f571a9b2244446bfbb4df41f0f1756f"></span>

## <span class="permalink">[◆ ](#a3f571a9b2244446bfbb4df41f0f1756f)</span>interactive()

<div class="memitem">

<div class="memproto">

|                              |     |                                 |     |       |
|------------------------------|-----|---------------------------------|-----|-------|
| bool ColumnView::interactive | (   | <span class="paramname"></span> | )   | const |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01288" class="el">1288</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a805e8590dec61d495468773e8921e970"></span>

## <span class="permalink">[◆ ](#a805e8590dec61d495468773e8921e970)</span>itemAt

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
<td class="memname">QQuickItem * ColumnView::itemAt</td>
<td>(</td>
<td class="paramtype">qreal</td>
<td class="paramname"><span class="paramname"><em>x</em></span>,</td>
</tr>
<tr>
<td class="paramkey"></td>
<td></td>
<td class="paramtype">qreal</td>
<td class="paramname"><span class="paramname"><em>y</em></span> )</td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel slot">slot</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Returns the visible item containing the point x, y in content
coordinates. If there is no item at the point specified, or the item is
not visible null is returned.

Definition at line
<a href="columnview_8cpp_source.html#l01724" class="el">1724</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="aeb98d9d909db70f52796b0447ecdb559"></span>

## <span class="permalink">[◆ ](#aeb98d9d909db70f52796b0447ecdb559)</span>itemChange()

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
<td class="memname">void ColumnView::itemChange</td>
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
class="paramname"><em>value</em></span> )</td>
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
<a href="columnview_8cpp_source.html#l02014" class="el">2014</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="afd34ef0aad4dce5d721d89dd85ece52e"></span>

## <span class="permalink">[◆ ](#afd34ef0aad4dce5d721d89dd85ece52e)</span>itemInserted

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
<td class="memname">void ColumnView::itemInserted</td>
<td>(</td>
<td class="paramtype">int</td>
<td class="paramname"><span
class="paramname"><em>position</em></span>,</td>
</tr>
<tr>
<td class="paramkey"></td>
<td></td>
<td class="paramtype">QQuickItem *</td>
<td class="paramname"><span
class="paramname"><em>item</em></span> )</td>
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

\qmlsignal ColumnView::itemInserted(int position, Item item)

A new item has been inserted

*position* where the page has been inserted

*item* a pointer to the new item

</div>

</div>

<span id="a32eb264314ea21e8e3f96f24a9d4c2ae"></span>

## <span class="permalink">[◆ ](#a32eb264314ea21e8e3f96f24a9d4c2ae)</span>itemRemoved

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
<td class="memname">void ColumnView::itemRemoved</td>
<td>(</td>
<td class="paramtype">QQuickItem *</td>
<td class="paramname"><span class="paramname"><em>item</em></span></td>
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

\qmlsignal ColumnView::itemRemoved(Item item)

An item has just been removed from the view

*item* a pointer to the item that has just been removed

</div>

</div>

<span id="adb58a9e10c13063d504ce61fe891da59"></span>

## <span class="permalink">[◆ ](#adb58a9e10c13063d504ce61fe891da59)</span>leadingVisibleItem()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QQuickItem \* ColumnView::leadingVisibleItem | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01170" class="el">1170</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a412707dcfb37023254c205b6da52d3d2"></span>

## <span class="permalink">[◆ ](#a412707dcfb37023254c205b6da52d3d2)</span>mousePressEvent()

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
<td class="memname">void ColumnView::mousePressEvent</td>
<td>(</td>
<td class="paramtype">QMouseEvent *</td>
<td class="paramname"><span class="paramname"><em>event</em></span></td>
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
<a href="columnview_8cpp_source.html#l01957" class="el">1957</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a149510c8d9041fe6761d5d5bab3637cc"></span>

## <span class="permalink">[◆ ](#a149510c8d9041fe6761d5d5bab3637cc)</span>mouseReleaseEvent()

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
<td class="memname">void ColumnView::mouseReleaseEvent</td>
<td>(</td>
<td class="paramtype">QMouseEvent *</td>
<td class="paramname"><span class="paramname"><em>event</em></span></td>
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
<a href="columnview_8cpp_source.html#l01969" class="el">1969</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="ad0c8bb0b369d08eb54707eff33e4aa46"></span>

## <span class="permalink">[◆ ](#ad0c8bb0b369d08eb54707eff33e4aa46)</span>moveItem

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
<td class="memname">void ColumnView::moveItem</td>
<td>(</td>
<td class="paramtype">int</td>
<td class="paramname"><span class="paramname"><em>from</em></span>,</td>
</tr>
<tr>
<td class="paramkey"></td>
<td></td>
<td class="paramtype">int</td>
<td class="paramname"><span class="paramname"><em>to</em></span> )</td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel slot">slot</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Move an item inside the view. The currentIndex property may be changed
in order to keep currentItem the same.

*from* the old position

*to* the new position

Definition at line
<a href="columnview_8cpp_source.html#l01463" class="el">1463</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a030af91670d6eb3c53fbe035103b5f8d"></span>

## <span class="permalink">[◆ ](#a030af91670d6eb3c53fbe035103b5f8d)</span>moving()

<div class="memitem">

<div class="memproto">

|                         |     |                                 |     |       |
|-------------------------|-----|---------------------------------|-----|-------|
| bool ColumnView::moving | (   | <span class="paramname"></span> | )   | const |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01268" class="el">1268</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a9d1ecb5a4a3e7f612048404d0d1ee5f2"></span>

## <span class="permalink">[◆ ](#a9d1ecb5a4a3e7f612048404d0d1ee5f2)</span>pop() <span class="overload">\[1/4\]</span>

<div class="memitem">

<div class="memproto">

|                               |     |                                 |     |     |
|-------------------------------|-----|---------------------------------|-----|-----|
| QQuickItem \* ColumnView::pop | (   | <span class="paramname"></span> | )   |     |

</div>

<div class="memdoc">

This method removes the last item from the view and returns it.

\qmlmethod Item <a href="#a9d1ecb5a4a3e7f612048404d0d1ee5f2" class="el"
title="This method removes the last item from the view and returns it.">ColumnView::pop()</a>

This method calls
<a href="#a1aab83c4d73cee96e591e8134827b9ca" class="el"
title="This method removes the specified item from the view.">removeItem()</a>
on the last item.

See also  
<a href="#a1aab83c4d73cee96e591e8134827b9ca" class="el"
title="This method removes the specified item from the view.">removeItem()</a>

Returns the removed item

Definition at line
<a href="columnview_8cpp_source.html#l01684" class="el">1684</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a3cf8321b4e480528cde18dec9d2305d8"></span>

## <span class="permalink">[◆ ](#a3cf8321b4e480528cde18dec9d2305d8)</span>pop() <span class="overload">\[2/4\]</span>

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| QQuickItem \* ColumnView::pop | ( | const QVariant & | <span class="paramname">*item*</span> | ) |  |

</div>

<div class="memdoc">

This method removes all the items after the specified item or index from
the view and returns the last item that was removed.

\qmlmethod Item ColumnView::pop(var item)

Note that if the passed value is neither of the values said below, it
will return a nullptr.

*item* the item to remove. It can be an item, index or not defined in
which case it will pop the last item.

Definition at line
<a href="columnview_8cpp_source.html#l01629" class="el">1629</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="af4e82de5b9a9aa52a33b9cd33c197188"></span>

## <span class="permalink">[◆ ](#af4e82de5b9a9aa52a33b9cd33c197188)</span>pop() <span class="overload">\[3/4\]</span>

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| QQuickItem \* ColumnView::pop | ( | int | <span class="paramname">*index*</span> | ) |  |

</div>

<div class="memdoc">

This method removes all the items after the specified position from the
view and returns the last item that was removed.

It starts iterating from the last item to the first item calling
<a href="#a1aab83c4d73cee96e591e8134827b9ca" class="el"
title="This method removes the specified item from the view.">removeItem()</a>
for each of them until it reaches the specified position.

See also  
<a href="#a1aab83c4d73cee96e591e8134827b9ca" class="el"
title="This method removes the specified item from the view.">removeItem()</a>

*index* the position where the iteration should stop at

Returnss the last item that has been removed

Definition at line
<a href="columnview_8cpp_source.html#l01674" class="el">1674</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="ae0d304f35de4b596d8c0b501f49b77db"></span>

## <span class="permalink">[◆ ](#ae0d304f35de4b596d8c0b501f49b77db)</span>pop() <span class="overload">\[4/4\]</span>

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| QQuickItem \* ColumnView::pop | ( | QQuickItem \* | <span class="paramname">*item*</span> | ) |  |

</div>

<div class="memdoc">

This method removes all the items after the specified item from the view
and returns the last item that was removed.

See also  
::removeItem()

*the* item where the iteration should stop at

Returns the last item that has been removed

Definition at line
<a href="columnview_8cpp_source.html#l01640" class="el">1640</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a06df81720229cb40fabe711d93f036bc"></span>

## <span class="permalink">[◆ ](#a06df81720229cb40fabe711d93f036bc)</span>qmlAttachedProperties()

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
<td class="memname">ColumnViewAttached *
ColumnView::qmlAttachedProperties</td>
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
<a href="columnview_8cpp_source.html#l01729" class="el">1729</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a4872c672a8bde1a6fe7f947b1231bcd2"></span>

## <span class="permalink">[◆ ](#a4872c672a8bde1a6fe7f947b1231bcd2)</span>removeItem <span class="overload">\[1/3\]</span>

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
<td class="memname">QQuickItem * ColumnView::removeItem</td>
<td>(</td>
<td class="paramtype">const QVariant &amp;</td>
<td class="paramname"><span class="paramname"><em>item</em></span></td>
<td>)</td>
<td></td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel slot">slot</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

This method removes an item from the view.

\qmlmethod Item ColumnView::removeItem(var item)

If the argument is a number, this method dispatches to
<a href="#a2a21b27bfed318c9e2865c7bf78e837b" class="el"
title="This method removes an item at a given index from the view.">removeItem(int
index)</a> to remove an item by its index. Otherwise the argument should
be the item itself to be removed itself, and this method will dispatch
to <a href="#a1aab83c4d73cee96e591e8134827b9ca" class="el"
title="This method removes the specified item from the view.">removeItem(QQuickItem
*item)</a>.

*item* the item which should be removed

Returns the removed item

Definition at line
<a href="columnview_8cpp_source.html#l01609" class="el">1609</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a2a21b27bfed318c9e2865c7bf78e837b"></span>

## <span class="permalink">[◆ ](#a2a21b27bfed318c9e2865c7bf78e837b)</span>removeItem() <span class="overload">\[2/3\]</span>

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| QQuickItem \* ColumnView::removeItem | ( | int | <span class="paramname">*index*</span> | ) |  |

</div>

<div class="memdoc">

This method removes an item at a given index from the view.

This method calls
<a href="#a1aab83c4d73cee96e591e8134827b9ca" class="el"
title="This method removes the specified item from the view.">removeItem(QQuickItem
*item)</a> to remove the item at the specified index.

*index* the index of the item which should be removed

Returns the removed item

Definition at line
<a href="columnview_8cpp_source.html#l01600" class="el">1600</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a1aab83c4d73cee96e591e8134827b9ca"></span>

## <span class="permalink">[◆ ](#a1aab83c4d73cee96e591e8134827b9ca)</span>removeItem() <span class="overload">\[3/3\]</span>

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| QQuickItem \* ColumnView::removeItem | ( | QQuickItem \* | <span class="paramname">*item*</span> | ) |  |

</div>

<div class="memdoc">

This method removes the specified item from the view.

Items will be reparented to their old parent. If they have JavaScript
ownership and they didn't have an old parent, they will be destroyed.
CurrentIndex may be changed in order to keep the same currentItem

*item* pointer to the item to remove

Returns the removed item

Definition at line
<a href="columnview_8cpp_source.html#l01488" class="el">1488</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a5b6b977e5e3ea07d885a969491071276"></span>

## <span class="permalink">[◆ ](#a5b6b977e5e3ea07d885a969491071276)</span>replaceItem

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
<td class="memname">void ColumnView::replaceItem</td>
<td>(</td>
<td class="paramtype">int</td>
<td class="paramname"><span class="paramname"><em>pos</em></span>,</td>
</tr>
<tr>
<td class="paramkey"></td>
<td></td>
<td class="paramtype">QQuickItem *</td>
<td class="paramname"><span
class="paramname"><em>item</em></span> )</td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel slot">slot</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

Replaces an item in the view at a given position with a new item. The
current Item and currentIndex will not be changed.

*pos* the position we want the new item to be placed in

*item* the new item which will be reparented and managed

Definition at line
<a href="columnview_8cpp_source.html#l01396" class="el">1396</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a4ca4b02115b6c60e0616df58d6958649"></span>

## <span class="permalink">[◆ ](#a4ca4b02115b6c60e0616df58d6958649)</span>scrollDuration()

<div class="memitem">

<div class="memproto">

|                                |     |                                 |     |       |
|--------------------------------|-----|---------------------------------|-----|-------|
| int ColumnView::scrollDuration | (   | <span class="paramname"></span> | )   | const |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01230" class="el">1230</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="adc1a0b8d7879855d348fec7f23d124d1"></span>

## <span class="permalink">[◆ ](#adc1a0b8d7879855d348fec7f23d124d1)</span>separatorVisible()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool ColumnView::separatorVisible | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01247" class="el">1247</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a1c0d164d0659e92984f65b4391ea35d1"></span>

## <span class="permalink">[◆ ](#a1c0d164d0659e92984f65b4391ea35d1)</span>setAcceptsMouse()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void ColumnView::setAcceptsMouse | ( | bool | <span class="paramname">*accepts*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01320" class="el">1320</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="ad89f0219ed6848edd59846ee0defb08a"></span>

## <span class="permalink">[◆ ](#ad89f0219ed6848edd59846ee0defb08a)</span>setBottomPadding()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void ColumnView::setBottomPadding | ( | qreal | <span class="paramname">*padding*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01214" class="el">1214</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a5542dd53ecdc30e795db5ada42afc8f2"></span>

## <span class="permalink">[◆ ](#a5542dd53ecdc30e795db5ada42afc8f2)</span>setColumnResizeMode()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void ColumnView::setColumnResizeMode | ( | <a href="#aaf94770a1a88d4f6659598409b14299e"
class="el">ColumnResizeMode</a> | <span class="paramname">*mode*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01071" class="el">1071</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="af682668fa128bb66e555367d09005cd8"></span>

## <span class="permalink">[◆ ](#af682668fa128bb66e555367d09005cd8)</span>setColumnWidth()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void ColumnView::setColumnWidth | ( | qreal | <span class="paramname">*width*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01091" class="el">1091</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a052fde170bfd7d602e30f4efabf6667d"></span>

## <span class="permalink">[◆ ](#a052fde170bfd7d602e30f4efabf6667d)</span>setContentX()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void ColumnView::setContentX | ( | qreal | <span class="paramname">*x*</span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01283" class="el">1283</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a26e1fe8a787107ff94f48f1d389be79f"></span>

## <span class="permalink">[◆ ](#a26e1fe8a787107ff94f48f1d389be79f)</span>setCurrentIndex()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void ColumnView::setCurrentIndex | ( | int | <span class="paramname">*index*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01111" class="el">1111</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a9c615c02ac808692e4efc8334d3bc373"></span>

## <span class="permalink">[◆ ](#a9c615c02ac808692e4efc8334d3bc373)</span>setInteractive()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void ColumnView::setInteractive | ( | bool | <span class="paramname">*interactive*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01293" class="el">1293</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a51b4448fa6c7b25c0cf5f39d0d5a79bd"></span>

## <span class="permalink">[◆ ](#a51b4448fa6c7b25c0cf5f39d0d5a79bd)</span>setSavedState()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void ColumnView::setSavedState | ( | const QString & | <span class="paramname">*state*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01546" class="el">1546</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a0cd58b1706314606019f074eb34a47a0"></span>

## <span class="permalink">[◆ ](#a0cd58b1706314606019f074eb34a47a0)</span>setScrollDuration()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void ColumnView::setScrollDuration | ( | int | <span class="paramname">*duration*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01235" class="el">1235</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a84ebb8ad2fbc58bd1f01a1425d50a020"></span>

## <span class="permalink">[◆ ](#a84ebb8ad2fbc58bd1f01a1425d50a020)</span>setSeparatorVisible()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void ColumnView::setSeparatorVisible | ( | bool | <span class="paramname">*visible*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01252" class="el">1252</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a75c5637c38f2b5c90e19e33a495d429f"></span>

## <span class="permalink">[◆ ](#a75c5637c38f2b5c90e19e33a495d429f)</span>setTopPadding()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void ColumnView::setTopPadding | ( | qreal | <span class="paramname">*padding*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01198" class="el">1198</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a1834a4e117bd413c44270b3d10afaf06"></span>

## <span class="permalink">[◆ ](#a1834a4e117bd413c44270b3d10afaf06)</span>topPadding()

<div class="memitem">

<div class="memproto">

|                              |     |                                 |     |       |
|------------------------------|-----|---------------------------------|-----|-------|
| qreal ColumnView::topPadding | (   | <span class="paramname"></span> | )   | const |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01193" class="el">1193</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a1286e186bb8788856d965f25e1a01eef"></span>

## <span class="permalink">[◆ ](#a1286e186bb8788856d965f25e1a01eef)</span>trailingVisibleItem()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QQuickItem \* ColumnView::trailingVisibleItem | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01179" class="el">1179</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="ac66b316a19286ac0a96722f31c62a21f"></span>

## <span class="permalink">[◆ ](#ac66b316a19286ac0a96722f31c62a21f)</span>updatePolish()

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
<td class="memname">void ColumnView::updatePolish</td>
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
<a href="columnview_8cpp_source.html#l02009" class="el">2009</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

<span id="a3d30821f60f7b010f994ef78b163f68c"></span>

## <span class="permalink">[◆ ](#a3d30821f60f7b010f994ef78b163f68c)</span>visibleItems()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QList\< QQuickItem \* \> ColumnView::visibleItems | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="columnview_8cpp_source.html#l01165" class="el">1165</a> of file
<a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="columnview_8h_source.html" class="el">columnview.h</a>
- <a href="columnview_8cpp_source.html" class="el">columnview.cpp</a>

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
