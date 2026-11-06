<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# Kirigami::Platform::PlatformTheme

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=PlatformTheme)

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

Kirigami::Platform::PlatformTheme Class Reference

</div>

</div>

</div>

<div class="contents">

`#include <`<a href="platformtheme_8h_source.html"
class="el"><code>platformtheme.h</code></a>`>`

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
<tr id="r_aed8705620e8e86f7f00d211653700837"
class="memitem:aed8705620e8e86f7f00d211653700837">
<td class="memItemLeft">enum  </td>
<td class="memItemRight"><a href="#aed8705620e8e86f7f00d211653700837"
class="el">ColorGroup</a> {<br />
  <strong>Disabled</strong> = QPalette::Disabled ,
<strong>Active</strong> = QPalette::Active , <strong>Inactive</strong> =
QPalette::Inactive , <strong>Normal</strong> = QPalette::Normal ,<br />
  <strong>ColorGroupCount</strong><br />
}</td>
</tr>
<tr id="r_a6a8961179c585d484167de50013f57af"
class="memitem:a6a8961179c585d484167de50013f57af">
<td class="memItemLeft">enum  </td>
<td class="memItemRight"><a href="#a6a8961179c585d484167de50013f57af"
class="el">ColorSet</a> {<br />
  <strong>View</strong> = 0 , <strong>Window</strong> ,
<strong>Button</strong> , <strong>Selection</strong> ,<br />
  <strong>Tooltip</strong> , <strong>Complementary</strong> ,
<strong>Header</strong> , <strong>ColorSetCount</strong><br />
}</td>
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
<tr id="r_a2a30e234b0f80f54c0e1b6ded3e2dde6"
class="memitem:a2a30e234b0f80f54c0e1b6ded3e2dde6">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a2a30e234b0f80f54c0e1b6ded3e2dde6"
class="el">activeBackgroundColor</a></td>
</tr>
<tr id="r_a19ccb5d86c62e8dcaf4e5754113a0e71"
class="memitem:a19ccb5d86c62e8dcaf4e5754113a0e71">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a19ccb5d86c62e8dcaf4e5754113a0e71"
class="el">activeTextColor</a></td>
</tr>
<tr id="r_a819e7cf475a8a5e5c4f96c00cdc2eaa2"
class="memitem:a819e7cf475a8a5e5c4f96c00cdc2eaa2">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a819e7cf475a8a5e5c4f96c00cdc2eaa2"
class="el">alternateBackgroundColor</a></td>
</tr>
<tr id="r_aa7aa039410fe34382ea3d5cb9ea32414"
class="memitem:aa7aa039410fe34382ea3d5cb9ea32414">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#aa7aa039410fe34382ea3d5cb9ea32414"
class="el">backgroundColor</a></td>
</tr>
<tr id="r_a3813b4dd542d390a3c4f222ecec8eb05"
class="memitem:a3813b4dd542d390a3c4f222ecec8eb05">
<td class="memItemLeft"><a href="#aed8705620e8e86f7f00d211653700837"
class="el">ColorGroup</a> </td>
<td class="memItemRight"><a href="#a3813b4dd542d390a3c4f222ecec8eb05"
class="el">colorGroup</a></td>
</tr>
<tr id="r_a70d7e0cea70c8b53040d1979c683c683"
class="memitem:a70d7e0cea70c8b53040d1979c683c683">
<td class="memItemLeft"><a href="#a6a8961179c585d484167de50013f57af"
class="el">ColorSet</a> </td>
<td class="memItemRight"><a href="#a70d7e0cea70c8b53040d1979c683c683"
class="el">colorSet</a></td>
</tr>
<tr id="r_a5b040a721ea6ae507f962631713b5423"
class="memitem:a5b040a721ea6ae507f962631713b5423">
<td class="memItemLeft">QFont </td>
<td class="memItemRight"><a href="#a5b040a721ea6ae507f962631713b5423"
class="el">defaultFont</a></td>
</tr>
<tr id="r_a8bcd42eb003d2f28109a60599eebad8e"
class="memitem:a8bcd42eb003d2f28109a60599eebad8e">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a8bcd42eb003d2f28109a60599eebad8e"
class="el">disabledTextColor</a></td>
</tr>
<tr id="r_a5dba29905b2878904500196a02a59c82"
class="memitem:a5dba29905b2878904500196a02a59c82">
<td class="memItemLeft">QFont </td>
<td class="memItemRight"><a href="#a5dba29905b2878904500196a02a59c82"
class="el">fixedWidthFont</a></td>
</tr>
<tr id="r_a969bf15351143cfdcd27236e763c89fe"
class="memitem:a969bf15351143cfdcd27236e763c89fe">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a969bf15351143cfdcd27236e763c89fe"
class="el">focusColor</a></td>
</tr>
<tr id="r_a49faa69d6897ab218a4aec09b6ca8b5b"
class="memitem:a49faa69d6897ab218a4aec09b6ca8b5b">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#a49faa69d6897ab218a4aec09b6ca8b5b"
class="el">frameContrast</a></td>
</tr>
<tr id="r_a2bd2ec37029686d63963d9a686889469"
class="memitem:a2bd2ec37029686d63963d9a686889469">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a2bd2ec37029686d63963d9a686889469"
class="el">highlightColor</a></td>
</tr>
<tr id="r_aaaa6079586261ff972afaa8d3495c66d"
class="memitem:aaaa6079586261ff972afaa8d3495c66d">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#aaaa6079586261ff972afaa8d3495c66d"
class="el">highlightedTextColor</a></td>
</tr>
<tr id="r_afb17f70a7f6169535cf3b2e42f921c24"
class="memitem:afb17f70a7f6169535cf3b2e42f921c24">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#afb17f70a7f6169535cf3b2e42f921c24"
class="el">hoverColor</a></td>
</tr>
<tr id="r_a1f6d70bbb39e7af60606d4ffb0d8805d"
class="memitem:a1f6d70bbb39e7af60606d4ffb0d8805d">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a1f6d70bbb39e7af60606d4ffb0d8805d"
class="el">inherit</a></td>
</tr>
<tr id="r_ab653b84ebfe345801949157485161b46"
class="memitem:ab653b84ebfe345801949157485161b46">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#ab653b84ebfe345801949157485161b46"
class="el">lightFrameContrast</a></td>
</tr>
<tr id="r_a33bb58cd4f14208b49d98a3818cf5fb1"
class="memitem:a33bb58cd4f14208b49d98a3818cf5fb1">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a33bb58cd4f14208b49d98a3818cf5fb1"
class="el">linkBackgroundColor</a></td>
</tr>
<tr id="r_a4bfd538457ce2f0b78fa18f5ea3eade1"
class="memitem:a4bfd538457ce2f0b78fa18f5ea3eade1">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a4bfd538457ce2f0b78fa18f5ea3eade1"
class="el">linkColor</a></td>
</tr>
<tr id="r_a3dacef3051da2e210d2f65ac5e4b8863"
class="memitem:a3dacef3051da2e210d2f65ac5e4b8863">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a3dacef3051da2e210d2f65ac5e4b8863"
class="el">negativeBackgroundColor</a></td>
</tr>
<tr id="r_a49b47cb9e9ac3cade27e60a7d59fc3b9"
class="memitem:a49b47cb9e9ac3cade27e60a7d59fc3b9">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a49b47cb9e9ac3cade27e60a7d59fc3b9"
class="el">negativeTextColor</a></td>
</tr>
<tr id="r_a6eaafd30163a444f173cd82fc1356847"
class="memitem:a6eaafd30163a444f173cd82fc1356847">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a6eaafd30163a444f173cd82fc1356847"
class="el">neutralBackgroundColor</a></td>
</tr>
<tr id="r_a0fff6168eb9642a245dfbc7cb7964350"
class="memitem:a0fff6168eb9642a245dfbc7cb7964350">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a0fff6168eb9642a245dfbc7cb7964350"
class="el">neutralTextColor</a></td>
</tr>
<tr id="r_a466c56b959f7ac1b43cd237b63f24e4a"
class="memitem:a466c56b959f7ac1b43cd237b63f24e4a">
<td class="memItemLeft">QPalette </td>
<td class="memItemRight"><a href="#a466c56b959f7ac1b43cd237b63f24e4a"
class="el">palette</a></td>
</tr>
<tr id="r_a41239a560f31c0e8ac309f276d016319"
class="memitem:a41239a560f31c0e8ac309f276d016319">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a41239a560f31c0e8ac309f276d016319"
class="el">positiveBackgroundColor</a></td>
</tr>
<tr id="r_aed5e4fa3943d74e2d23b3efb262279b4"
class="memitem:aed5e4fa3943d74e2d23b3efb262279b4">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#aed5e4fa3943d74e2d23b3efb262279b4"
class="el">positiveTextColor</a></td>
</tr>
<tr id="r_a4c18e53bc096a168127244f24a3017bd"
class="memitem:a4c18e53bc096a168127244f24a3017bd">
<td class="memItemLeft">QFont </td>
<td class="memItemRight"><a href="#a4c18e53bc096a168127244f24a3017bd"
class="el">smallFont</a></td>
</tr>
<tr id="r_a1525806d5409a0deedef4c857ef26893"
class="memitem:a1525806d5409a0deedef4c857ef26893">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a1525806d5409a0deedef4c857ef26893"
class="el">textColor</a></td>
</tr>
<tr id="r_afd4bbd60d2d32ff0c788e95b998889f2"
class="memitem:afd4bbd60d2d32ff0c788e95b998889f2">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#afd4bbd60d2d32ff0c788e95b998889f2"
class="el">useAlternateBackgroundColor</a></td>
</tr>
<tr id="r_a363809d50c3470ab89b4e9eec8c2ad25"
class="memitem:a363809d50c3470ab89b4e9eec8c2ad25">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a363809d50c3470ab89b4e9eec8c2ad25"
class="el">visitedLinkBackgroundColor</a></td>
</tr>
<tr id="r_a80602529408360908e381e164320d17e"
class="memitem:a80602529408360908e381e164320d17e">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a80602529408360908e381e164320d17e"
class="el">visitedLinkColor</a></td>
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
<tr id="r_ad3de4601ccac4c857bd210495068cc17"
class="memitem:ad3de4601ccac4c857bd210495068cc17">
<td class="memItemLeft"><span
id="ad3de4601ccac4c857bd210495068cc17"></span> void </td>
<td class="memItemRight"><strong>colorGroupChanged</strong> (<a
href="#aed8705620e8e86f7f00d211653700837"
class="el">Kirigami::Platform::PlatformTheme::ColorGroup</a>
colorGroup)</td>
</tr>
<tr id="r_ac0712c7fc2f50093c44d06996cb4de6e"
class="memitem:ac0712c7fc2f50093c44d06996cb4de6e">
<td class="memItemLeft"><span
id="ac0712c7fc2f50093c44d06996cb4de6e"></span> void </td>
<td class="memItemRight"><strong>colorsChanged</strong> ()</td>
</tr>
<tr id="r_a8e8457c1e77163070eda15c095849620"
class="memitem:a8e8457c1e77163070eda15c095849620">
<td class="memItemLeft"><span
id="a8e8457c1e77163070eda15c095849620"></span> void </td>
<td class="memItemRight"><strong>colorSetChanged</strong> (<a
href="#a6a8961179c585d484167de50013f57af"
class="el">Kirigami::Platform::PlatformTheme::ColorSet</a>
colorSet)</td>
</tr>
<tr id="r_af33553a6ecab12d591aaacf63b3097e0"
class="memitem:af33553a6ecab12d591aaacf63b3097e0">
<td class="memItemLeft"><span
id="af33553a6ecab12d591aaacf63b3097e0"></span> void </td>
<td class="memItemRight"><strong>defaultFontChanged</strong> (const
QFont &amp;font)</td>
</tr>
<tr id="r_ae3001830a62e1f71544badca2803d73d"
class="memitem:ae3001830a62e1f71544badca2803d73d">
<td class="memItemLeft"><span
id="ae3001830a62e1f71544badca2803d73d"></span> void </td>
<td class="memItemRight"><strong>fixedWidthFontChanged</strong> (const
QFont &amp;font)</td>
</tr>
<tr id="r_a673d3931a9e8fdf3613c9fc04f2fdfbb"
class="memitem:a673d3931a9e8fdf3613c9fc04f2fdfbb">
<td class="memItemLeft"><span
id="a673d3931a9e8fdf3613c9fc04f2fdfbb"></span> void </td>
<td class="memItemRight"><strong>frameContrastChanged</strong> (qreal
contrast)</td>
</tr>
<tr id="r_a3f803b2717f0c353f2022ff739372458"
class="memitem:a3f803b2717f0c353f2022ff739372458">
<td class="memItemLeft"><span
id="a3f803b2717f0c353f2022ff739372458"></span> void </td>
<td class="memItemRight"><strong>inheritChanged</strong> (bool
inherit)</td>
</tr>
<tr id="r_aa595cafb6001d3e5b806c7d56b6ee58d"
class="memitem:aa595cafb6001d3e5b806c7d56b6ee58d">
<td class="memItemLeft"><span
id="aa595cafb6001d3e5b806c7d56b6ee58d"></span> void </td>
<td class="memItemRight"><strong>paletteChanged</strong> (const QPalette
&amp;pal)</td>
</tr>
<tr id="r_ab6903afd0dbc94d6069e0d1001790626"
class="memitem:ab6903afd0dbc94d6069e0d1001790626">
<td class="memItemLeft"><span
id="ab6903afd0dbc94d6069e0d1001790626"></span> void </td>
<td class="memItemRight"><strong>smallFontChanged</strong> (const QFont
&amp;font)</td>
</tr>
<tr id="r_a536764c76dc95f9848c2e5ca0be64423"
class="memitem:a536764c76dc95f9848c2e5ca0be64423">
<td class="memItemLeft"><span
id="a536764c76dc95f9848c2e5ca0be64423"></span> void </td>
<td
class="memItemRight"><strong>useAlternateBackgroundColorChanged</strong>
(bool alternate)</td>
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
<tr id="r_a6c9a5d7ffc358d0ef9f342ad907c32c1"
class="memitem:a6c9a5d7ffc358d0ef9f342ad907c32c1">
<td class="memItemLeft"> </td>
<td class="memItemRight"><a href="#a6c9a5d7ffc358d0ef9f342ad907c32c1"
class="el">PlatformTheme</a> (QObject *parent=nullptr)</td>
</tr>
<tr id="r_a3253e70e79b4fa547e36378c4e40b2cc"
class="memitem:a3253e70e79b4fa547e36378c4e40b2cc">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a3253e70e79b4fa547e36378c4e40b2cc"
class="el">activeBackgroundColor</a> () const</td>
</tr>
<tr id="r_a422ba629dd8be3638fbce539195e4388"
class="memitem:a422ba629dd8be3638fbce539195e4388">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a422ba629dd8be3638fbce539195e4388"
class="el">activeTextColor</a> () const</td>
</tr>
<tr id="r_aea4c1de971d48782cd9c3272bc4bfcb0"
class="memitem:aea4c1de971d48782cd9c3272bc4bfcb0">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#aea4c1de971d48782cd9c3272bc4bfcb0"
class="el">alternateBackgroundColor</a> () const</td>
</tr>
<tr id="r_ae5869672bc8b60d0b1c0b517ad480e95"
class="memitem:ae5869672bc8b60d0b1c0b517ad480e95">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#ae5869672bc8b60d0b1c0b517ad480e95"
class="el">backgroundColor</a> () const</td>
</tr>
<tr id="r_aca414c6cccd0a530bf148d532b38a277"
class="memitem:aca414c6cccd0a530bf148d532b38a277">
<td class="memItemLeft"><a href="#aed8705620e8e86f7f00d211653700837"
class="el">PlatformTheme::ColorGroup</a> </td>
<td class="memItemRight"><a href="#aca414c6cccd0a530bf148d532b38a277"
class="el">colorGroup</a> () const</td>
</tr>
<tr id="r_a703fc31d54f5689742d32d08d0f55148"
class="memitem:a703fc31d54f5689742d32d08d0f55148">
<td class="memItemLeft"><a href="#a6a8961179c585d484167de50013f57af"
class="el">PlatformTheme::ColorSet</a> </td>
<td class="memItemRight"><a href="#a703fc31d54f5689742d32d08d0f55148"
class="el">colorSet</a> () const</td>
</tr>
<tr id="r_a18f15c89e8c8dc69eac0eadb66dc05dc"
class="memitem:a18f15c89e8c8dc69eac0eadb66dc05dc">
<td class="memItemLeft">QFont </td>
<td class="memItemRight"><a href="#a18f15c89e8c8dc69eac0eadb66dc05dc"
class="el">defaultFont</a> () const</td>
</tr>
<tr id="r_abc09726e4ba662735d309f211bfd13d9"
class="memitem:abc09726e4ba662735d309f211bfd13d9">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#abc09726e4ba662735d309f211bfd13d9"
class="el">disabledTextColor</a> () const</td>
</tr>
<tr id="r_aa868385f6568522e36abdfb161e65251"
class="memitem:aa868385f6568522e36abdfb161e65251">
<td class="memItemLeft">QFont </td>
<td class="memItemRight"><a href="#aa868385f6568522e36abdfb161e65251"
class="el">fixedWidthFont</a> () const</td>
</tr>
<tr id="r_a623961473a188fc7a8b850511e65e2d4"
class="memitem:a623961473a188fc7a8b850511e65e2d4">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a623961473a188fc7a8b850511e65e2d4"
class="el">focusColor</a> () const</td>
</tr>
<tr id="r_ad8e58ccfaa8cb6c8dd0596a494caaf95"
class="memitem:ad8e58ccfaa8cb6c8dd0596a494caaf95">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#ad8e58ccfaa8cb6c8dd0596a494caaf95"
class="el">frameContrast</a> () const</td>
</tr>
<tr id="r_a235de3c120ff731bfd5bff5545351486"
class="memitem:a235de3c120ff731bfd5bff5545351486">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a235de3c120ff731bfd5bff5545351486"
class="el">highlightColor</a> () const</td>
</tr>
<tr id="r_af9fc78951730a33e7a189d96832cc9bb"
class="memitem:af9fc78951730a33e7a189d96832cc9bb">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#af9fc78951730a33e7a189d96832cc9bb"
class="el">highlightedTextColor</a> () const</td>
</tr>
<tr id="r_af7475ce7498c0286b77ad416fdf45db8"
class="memitem:af7475ce7498c0286b77ad416fdf45db8">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#af7475ce7498c0286b77ad416fdf45db8"
class="el">hoverColor</a> () const</td>
</tr>
<tr id="r_ae3e235712154c8cddbe1166f435b6719"
class="memitem:ae3e235712154c8cddbe1166f435b6719">
<td class="memItemLeft">virtual Q_INVOKABLE QIcon </td>
<td class="memItemRight"><a href="#ae3e235712154c8cddbe1166f435b6719"
class="el">iconFromTheme</a> (const QString &amp;name, const QColor
&amp;customColor=Qt::transparent)</td>
</tr>
<tr id="r_a92914ecf22311e6d631d753c155a791a"
class="memitem:a92914ecf22311e6d631d753c155a791a">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a92914ecf22311e6d631d753c155a791a"
class="el">inherit</a> () const</td>
</tr>
<tr id="r_adc416d522762129425e08e28400d3846"
class="memitem:adc416d522762129425e08e28400d3846">
<td class="memItemLeft">qreal </td>
<td class="memItemRight"><a href="#adc416d522762129425e08e28400d3846"
class="el">lightFrameContrast</a> () const</td>
</tr>
<tr id="r_aa3a694c3dd89bdd04a3554f168210403"
class="memitem:aa3a694c3dd89bdd04a3554f168210403">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#aa3a694c3dd89bdd04a3554f168210403"
class="el">linkBackgroundColor</a> () const</td>
</tr>
<tr id="r_ad12a008d90b38a0e60db584bb03d5d21"
class="memitem:ad12a008d90b38a0e60db584bb03d5d21">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#ad12a008d90b38a0e60db584bb03d5d21"
class="el">linkColor</a> () const</td>
</tr>
<tr id="r_abb6a4fc51a0d404e443972176a3029ad"
class="memitem:abb6a4fc51a0d404e443972176a3029ad">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#abb6a4fc51a0d404e443972176a3029ad"
class="el">negativeBackgroundColor</a> () const</td>
</tr>
<tr id="r_a6ab12ab489618376f153e8a5906f688e"
class="memitem:a6ab12ab489618376f153e8a5906f688e">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a6ab12ab489618376f153e8a5906f688e"
class="el">negativeTextColor</a> () const</td>
</tr>
<tr id="r_a84fc57add2f52a7b9abb5c934ac2c8ec"
class="memitem:a84fc57add2f52a7b9abb5c934ac2c8ec">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a84fc57add2f52a7b9abb5c934ac2c8ec"
class="el">neutralBackgroundColor</a> () const</td>
</tr>
<tr id="r_abd351e5e6ef53796f4d831588f5a849d"
class="memitem:abd351e5e6ef53796f4d831588f5a849d">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#abd351e5e6ef53796f4d831588f5a849d"
class="el">neutralTextColor</a> () const</td>
</tr>
<tr id="r_aa64cdec862680455c6e9db6a3e54822c"
class="memitem:aa64cdec862680455c6e9db6a3e54822c">
<td class="memItemLeft">QPalette </td>
<td class="memItemRight"><a href="#aa64cdec862680455c6e9db6a3e54822c"
class="el">palette</a> () const</td>
</tr>
<tr id="r_adeb1fe100b999c40d67f985e4d30a0ee"
class="memitem:adeb1fe100b999c40d67f985e4d30a0ee">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#adeb1fe100b999c40d67f985e4d30a0ee"
class="el">positiveBackgroundColor</a> () const</td>
</tr>
<tr id="r_a6428740da17174b0c6a95165ff920b5d"
class="memitem:a6428740da17174b0c6a95165ff920b5d">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a6428740da17174b0c6a95165ff920b5d"
class="el">positiveTextColor</a> () const</td>
</tr>
<tr id="r_ac5bed576dd8bda7152b2430a0ef20513"
class="memitem:ac5bed576dd8bda7152b2430a0ef20513">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#ac5bed576dd8bda7152b2430a0ef20513"
class="el">setColorGroup</a> (<a
href="#aed8705620e8e86f7f00d211653700837"
class="el">PlatformTheme::ColorGroup</a>)</td>
</tr>
<tr id="r_a89671321fe81c2eef9a0ec569ca40f3c"
class="memitem:a89671321fe81c2eef9a0ec569ca40f3c">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a89671321fe81c2eef9a0ec569ca40f3c"
class="el">setColorSet</a> (<a href="#a6a8961179c585d484167de50013f57af"
class="el">PlatformTheme::ColorSet</a>)</td>
</tr>
<tr id="r_a1af61f87a1c42d56e553caf81d028719"
class="memitem:a1af61f87a1c42d56e553caf81d028719">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a1af61f87a1c42d56e553caf81d028719"
class="el">setCustomActiveBackgroundColor</a> (const QColor
&amp;color=QColor())</td>
</tr>
<tr id="r_a178d5813e32d2775bf3f71c6e881d073"
class="memitem:a178d5813e32d2775bf3f71c6e881d073">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a178d5813e32d2775bf3f71c6e881d073"
class="el">setCustomActiveTextColor</a> (const QColor
&amp;color=QColor())</td>
</tr>
<tr id="r_aa6770ed11cf831e41025ae3566fde965"
class="memitem:aa6770ed11cf831e41025ae3566fde965">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#aa6770ed11cf831e41025ae3566fde965"
class="el">setCustomAlternateBackgroundColor</a> (const QColor
&amp;color=QColor())</td>
</tr>
<tr id="r_a102b565a2fddc00c1b54eb9b9993e0f7"
class="memitem:a102b565a2fddc00c1b54eb9b9993e0f7">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a102b565a2fddc00c1b54eb9b9993e0f7"
class="el">setCustomBackgroundColor</a> (const QColor
&amp;color=QColor())</td>
</tr>
<tr id="r_a3aafd1338c1353e88596e6fdddc1aab0"
class="memitem:a3aafd1338c1353e88596e6fdddc1aab0">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a3aafd1338c1353e88596e6fdddc1aab0"
class="el">setCustomDisabledTextColor</a> (const QColor
&amp;color=QColor())</td>
</tr>
<tr id="r_ad517c860983669c1096645eb3035cd81"
class="memitem:ad517c860983669c1096645eb3035cd81">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#ad517c860983669c1096645eb3035cd81"
class="el">setCustomFocusColor</a> (const QColor
&amp;color=QColor())</td>
</tr>
<tr id="r_a426c9dc7c228021bdf2209027550a0ec"
class="memitem:a426c9dc7c228021bdf2209027550a0ec">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a426c9dc7c228021bdf2209027550a0ec"
class="el">setCustomHighlightColor</a> (const QColor
&amp;color=QColor())</td>
</tr>
<tr id="r_af306c73f95b959a565668a3c824f529d"
class="memitem:af306c73f95b959a565668a3c824f529d">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#af306c73f95b959a565668a3c824f529d"
class="el">setCustomHighlightedTextColor</a> (const QColor
&amp;color=QColor())</td>
</tr>
<tr id="r_a258b0d2ade516ed0d1644ebb82dac167"
class="memitem:a258b0d2ade516ed0d1644ebb82dac167">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a258b0d2ade516ed0d1644ebb82dac167"
class="el">setCustomHoverColor</a> (const QColor
&amp;color=QColor())</td>
</tr>
<tr id="r_ab4e1ae2ee5d30880771b23a82a62db88"
class="memitem:ab4e1ae2ee5d30880771b23a82a62db88">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#ab4e1ae2ee5d30880771b23a82a62db88"
class="el">setCustomLinkBackgroundColor</a> (const QColor
&amp;color=QColor())</td>
</tr>
<tr id="r_ac59643b7d690cb18c33276e63f4af31b"
class="memitem:ac59643b7d690cb18c33276e63f4af31b">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#ac59643b7d690cb18c33276e63f4af31b"
class="el">setCustomLinkColor</a> (const QColor
&amp;color=QColor())</td>
</tr>
<tr id="r_aadf2cd802fce97f4c07fab7eaa087abd"
class="memitem:aadf2cd802fce97f4c07fab7eaa087abd">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#aadf2cd802fce97f4c07fab7eaa087abd"
class="el">setCustomNegativeBackgroundColor</a> (const QColor
&amp;color=QColor())</td>
</tr>
<tr id="r_a44f05c50be5413390d51f81850df4612"
class="memitem:a44f05c50be5413390d51f81850df4612">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a44f05c50be5413390d51f81850df4612"
class="el">setCustomNegativeTextColor</a> (const QColor
&amp;color=QColor())</td>
</tr>
<tr id="r_a9cf58547c98d5177a0d481c4fc13b6bd"
class="memitem:a9cf58547c98d5177a0d481c4fc13b6bd">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a9cf58547c98d5177a0d481c4fc13b6bd"
class="el">setCustomNeutralBackgroundColor</a> (const QColor
&amp;color=QColor())</td>
</tr>
<tr id="r_af2772d4851cc8aa13440e1fbbfe5b7a3"
class="memitem:af2772d4851cc8aa13440e1fbbfe5b7a3">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#af2772d4851cc8aa13440e1fbbfe5b7a3"
class="el">setCustomNeutralTextColor</a> (const QColor
&amp;color=QColor())</td>
</tr>
<tr id="r_a019c28b463a62cbaf76d8542bf9ce741"
class="memitem:a019c28b463a62cbaf76d8542bf9ce741">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a019c28b463a62cbaf76d8542bf9ce741"
class="el">setCustomPositiveBackgroundColor</a> (const QColor
&amp;color=QColor())</td>
</tr>
<tr id="r_acd10b36b0c5c94afb7f32bbb200003f8"
class="memitem:acd10b36b0c5c94afb7f32bbb200003f8">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#acd10b36b0c5c94afb7f32bbb200003f8"
class="el">setCustomPositiveTextColor</a> (const QColor
&amp;color=QColor())</td>
</tr>
<tr id="r_a4f1408a35c7847afea917c4a10fa0ade"
class="memitem:a4f1408a35c7847afea917c4a10fa0ade">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a4f1408a35c7847afea917c4a10fa0ade"
class="el">setCustomTextColor</a> (const QColor
&amp;color=QColor())</td>
</tr>
<tr id="r_ae16d71207cdf4efd07d8f82b90ba1a66"
class="memitem:ae16d71207cdf4efd07d8f82b90ba1a66">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#ae16d71207cdf4efd07d8f82b90ba1a66"
class="el">setCustomVisitedLinkBackgroundColor</a> (const QColor
&amp;color=QColor())</td>
</tr>
<tr id="r_a1daaafcb78b778b6cea30a2f5c6d7adf"
class="memitem:a1daaafcb78b778b6cea30a2f5c6d7adf">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a1daaafcb78b778b6cea30a2f5c6d7adf"
class="el">setCustomVisitedLinkColor</a> (const QColor
&amp;color=QColor())</td>
</tr>
<tr id="r_a820c4a1033f94c135aada04d9c585c15"
class="memitem:a820c4a1033f94c135aada04d9c585c15">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a820c4a1033f94c135aada04d9c585c15"
class="el">setInherit</a> (bool inherit)</td>
</tr>
<tr id="r_abcea7d42ade80219e3574b2f1daf609c"
class="memitem:abcea7d42ade80219e3574b2f1daf609c">
<td class="memItemLeft">QFont </td>
<td class="memItemRight"><a href="#abcea7d42ade80219e3574b2f1daf609c"
class="el">smallFont</a> () const</td>
</tr>
<tr id="r_a55e540c68acee53e415c0ff7d274bd60"
class="memitem:a55e540c68acee53e415c0ff7d274bd60">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a55e540c68acee53e415c0ff7d274bd60"
class="el">supportsIconColoring</a> () const</td>
</tr>
<tr id="r_a81ae9fb5c8760329a77bf8903e5f2b97"
class="memitem:a81ae9fb5c8760329a77bf8903e5f2b97">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a81ae9fb5c8760329a77bf8903e5f2b97"
class="el">textColor</a> () const</td>
</tr>
<tr id="r_a83e4f6396ec6ac38ef1a4c8424282d9d"
class="memitem:a83e4f6396ec6ac38ef1a4c8424282d9d">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a83e4f6396ec6ac38ef1a4c8424282d9d"
class="el">visitedLinkBackgroundColor</a> () const</td>
</tr>
<tr id="r_a1fc632890625b85a43294e4169d4bb89"
class="memitem:a1fc632890625b85a43294e4169d4bb89">
<td class="memItemLeft">QColor </td>
<td class="memItemRight"><a href="#a1fc632890625b85a43294e4169d4bb89"
class="el">visitedLinkColor</a> () const</td>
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
<tr id="r_a0fd35236f6a75fc46a924170ba6a8c2a"
class="memitem:a0fd35236f6a75fc46a924170ba6a8c2a">
<td class="memItemLeft">static PlatformTheme * </td>
<td class="memItemRight"><a href="#a0fd35236f6a75fc46a924170ba6a8c2a"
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
<tr id="r_a4b0b54052c7fc374cef450c6ab87232f"
class="memitem:a4b0b54052c7fc374cef450c6ab87232f">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a4b0b54052c7fc374cef450c6ab87232f"
class="el">event</a> (QEvent *event) override</td>
</tr>
<tr id="r_a370be7eab1f4fe06cf13855fa4d387a9"
class="memitem:a370be7eab1f4fe06cf13855fa4d387a9">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a370be7eab1f4fe06cf13855fa4d387a9"
class="el">setActiveBackgroundColor</a> (const QColor &amp;color)</td>
</tr>
<tr id="r_aec63700aa2051a84d68e8e4bbc0990b5"
class="memitem:aec63700aa2051a84d68e8e4bbc0990b5">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#aec63700aa2051a84d68e8e4bbc0990b5"
class="el">setActiveTextColor</a> (const QColor &amp;color)</td>
</tr>
<tr id="r_aadb9af96b51453c3c1907a3fe145e788"
class="memitem:aadb9af96b51453c3c1907a3fe145e788">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#aadb9af96b51453c3c1907a3fe145e788"
class="el">setAlternateBackgroundColor</a> (const QColor
&amp;color)</td>
</tr>
<tr id="r_a54dcd91d0778419d55be345f93814418"
class="memitem:a54dcd91d0778419d55be345f93814418">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a54dcd91d0778419d55be345f93814418"
class="el">setBackgroundColor</a> (const QColor &amp;color)</td>
</tr>
<tr id="r_ae89286886bd941a555dba661953aff55"
class="memitem:ae89286886bd941a555dba661953aff55">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#ae89286886bd941a555dba661953aff55"
class="el">setConstructing</a> (bool isConstructing)</td>
</tr>
<tr id="r_a088cc60d1d733626fdab2d545abff55f"
class="memitem:a088cc60d1d733626fdab2d545abff55f">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a088cc60d1d733626fdab2d545abff55f"
class="el">setDefaultFont</a> (const QFont &amp;defaultFont)</td>
</tr>
<tr id="r_a15f5fa4cb9dadf08c78443e4771d7901"
class="memitem:a15f5fa4cb9dadf08c78443e4771d7901">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a15f5fa4cb9dadf08c78443e4771d7901"
class="el">setDisabledTextColor</a> (const QColor &amp;color)</td>
</tr>
<tr id="r_a49b0e748dc33e46425ec487d8eaa60b3"
class="memitem:a49b0e748dc33e46425ec487d8eaa60b3">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a49b0e748dc33e46425ec487d8eaa60b3"
class="el">setFixedWidthFont</a> (const QFont &amp;fixedWidthFont)</td>
</tr>
<tr id="r_a637fdbb8d0ced6157b647f2fe4194959"
class="memitem:a637fdbb8d0ced6157b647f2fe4194959">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a637fdbb8d0ced6157b647f2fe4194959"
class="el">setFocusColor</a> (const QColor &amp;color)</td>
</tr>
<tr id="r_a6426cc18db7f3861c31358930b6dd53f"
class="memitem:a6426cc18db7f3861c31358930b6dd53f">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a6426cc18db7f3861c31358930b6dd53f"
class="el">setFrameContrast</a> (qreal contrast)</td>
</tr>
<tr id="r_ab2649993c1e32c1574ba74dc9c1fad71"
class="memitem:ab2649993c1e32c1574ba74dc9c1fad71">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#ab2649993c1e32c1574ba74dc9c1fad71"
class="el">setHighlightColor</a> (const QColor &amp;color)</td>
</tr>
<tr id="r_ae10fdda444afec098d533e23fd48fd35"
class="memitem:ae10fdda444afec098d533e23fd48fd35">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#ae10fdda444afec098d533e23fd48fd35"
class="el">setHighlightedTextColor</a> (const QColor &amp;color)</td>
</tr>
<tr id="r_aa5b05d81783cbc5e6fcda36cbfca2705"
class="memitem:aa5b05d81783cbc5e6fcda36cbfca2705">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#aa5b05d81783cbc5e6fcda36cbfca2705"
class="el">setHoverColor</a> (const QColor &amp;color)</td>
</tr>
<tr id="r_a96398cb4024850e4dc8cfc0dfa7ff0b5"
class="memitem:a96398cb4024850e4dc8cfc0dfa7ff0b5">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a96398cb4024850e4dc8cfc0dfa7ff0b5"
class="el">setLinkBackgroundColor</a> (const QColor &amp;color)</td>
</tr>
<tr id="r_a91df4fea37ab9c7d549b40560cf56724"
class="memitem:a91df4fea37ab9c7d549b40560cf56724">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a91df4fea37ab9c7d549b40560cf56724"
class="el">setLinkColor</a> (const QColor &amp;color)</td>
</tr>
<tr id="r_ae4dd1c9148b54e51b6bffa61f41ae8e5"
class="memitem:ae4dd1c9148b54e51b6bffa61f41ae8e5">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#ae4dd1c9148b54e51b6bffa61f41ae8e5"
class="el">setNegativeBackgroundColor</a> (const QColor &amp;color)</td>
</tr>
<tr id="r_afa14bf28db7b669e56cce691b3462101"
class="memitem:afa14bf28db7b669e56cce691b3462101">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#afa14bf28db7b669e56cce691b3462101"
class="el">setNegativeTextColor</a> (const QColor &amp;color)</td>
</tr>
<tr id="r_af679b408493e97f839b04094089480df"
class="memitem:af679b408493e97f839b04094089480df">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#af679b408493e97f839b04094089480df"
class="el">setNeutralBackgroundColor</a> (const QColor &amp;color)</td>
</tr>
<tr id="r_abe74c47417f0bf88ab34ef6d45406388"
class="memitem:abe74c47417f0bf88ab34ef6d45406388">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#abe74c47417f0bf88ab34ef6d45406388"
class="el">setNeutralTextColor</a> (const QColor &amp;color)</td>
</tr>
<tr id="r_ab8b8ff8a1324367d2a4aa859499425a3"
class="memitem:ab8b8ff8a1324367d2a4aa859499425a3">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#ab8b8ff8a1324367d2a4aa859499425a3"
class="el">setPositiveBackgroundColor</a> (const QColor &amp;color)</td>
</tr>
<tr id="r_a8505f1b5e33e491f54b6aeb7787cfb24"
class="memitem:a8505f1b5e33e491f54b6aeb7787cfb24">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a8505f1b5e33e491f54b6aeb7787cfb24"
class="el">setPositiveTextColor</a> (const QColor &amp;color)</td>
</tr>
<tr id="r_a0469ade56db1a6ee3e23ac8335f86b12"
class="memitem:a0469ade56db1a6ee3e23ac8335f86b12">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a0469ade56db1a6ee3e23ac8335f86b12"
class="el">setSmallFont</a> (const QFont &amp;smallFont)</td>
</tr>
<tr id="r_a37b4d744817565f7fcc958a84371dd3d"
class="memitem:a37b4d744817565f7fcc958a84371dd3d">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a37b4d744817565f7fcc958a84371dd3d"
class="el">setSupportsIconColoring</a> (bool support)</td>
</tr>
<tr id="r_afa4b8127d3f529084406e013fa8dc9ce"
class="memitem:afa4b8127d3f529084406e013fa8dc9ce">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#afa4b8127d3f529084406e013fa8dc9ce"
class="el">setTextColor</a> (const QColor &amp;color)</td>
</tr>
<tr id="r_a4386d04140fa2c26c4b4fe36979a74ef"
class="memitem:a4386d04140fa2c26c4b4fe36979a74ef">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a4386d04140fa2c26c4b4fe36979a74ef"
class="el">setVisitedLinkBackgroundColor</a> (const QColor
&amp;color)</td>
</tr>
<tr id="r_aff464164176e017bfa968f80f6779809"
class="memitem:aff464164176e017bfa968f80f6779809">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#aff464164176e017bfa968f80f6779809"
class="el">setVisitedLinkColor</a> (const QColor &amp;color)</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

This class is the base for color management in Kirigami, different
platforms can reimplement this class to integrate with system platform
colors of a given platform.

\qmltype Theme \inqmlmodule org.kde.kirigami.platform

\nativetype
<a href="classKirigami_1_1Platform_1_1PlatformTheme.html" class="el"
title="This class is the base for color management in Kirigami, different platforms can reimplement this cla...">Kirigami::Platform::PlatformTheme</a>

\inheaderfile Kirigami/Platform/PlatformTheme \inmodule KirigamiPlatform

This class is the base for color management in Kirigami, different
platforms can reimplement this class to integrate with system platform
colors of a given platform.

Definition at line
<a href="platformtheme_8h_source.html#l00046" class="el">46</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

<span id="doc-enum-members"></span>

## Member Enumeration Documentation

<span id="aed8705620e8e86f7f00d211653700837"></span>

## <span class="permalink">[◆ ](#aed8705620e8e86f7f00d211653700837)</span>ColorGroup

<div class="memitem">

<div class="memproto">

|                                                              |
|--------------------------------------------------------------|
| enum <a href="#aed8705620e8e86f7f00d211653700837"            
 class="el">Kirigami::Platform::PlatformTheme::ColorGroup</a>  |

</div>

<div class="memdoc">

\value Disabled \value Active \value Inactive \value Normal \omitvalue
ColorGroupCount

Definition at line
<a href="platformtheme_8h_source.html#l00484" class="el">484</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="a6a8961179c585d484167de50013f57af"></span>

## <span class="permalink">[◆ ](#a6a8961179c585d484167de50013f57af)</span>ColorSet

<div class="memitem">

<div class="memproto">

|                                                            |
|------------------------------------------------------------|
| enum <a href="#a6a8961179c585d484167de50013f57af"          
 class="el">Kirigami::Platform::PlatformTheme::ColorSet</a>  |

</div>

<div class="memdoc">

\value View Color set for item views, usually the lightest of all \value
Window Default Color set for windows and "chrome" areas \value Button
Color set used by buttons \value Selection Color set used by selected
areas \value Tooltip Color set used by tooltips \value Complementary
Color set meant to be complementary to Window: usually is a dark theme
for light themes \value Header Color set to be used by heading areas of
applications, such as toolbars \omitvalue ColorSetCount

Definition at line
<a href="platformtheme_8h_source.html#l00464" class="el">464</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="a2a30e234b0f80f54c0e1b6ded3e2dde6"></span>

## <span class="permalink">[◆ ](#a2a30e234b0f80f54c0e1b6ded3e2dde6)</span>activeBackgroundColor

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
<td class="memname">QColor
Kirigami::Platform::PlatformTheme::activeBackgroundColor</td>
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

\qmlattachedproperty color Theme::activeBackgroundColor

Background for areas that are active or requesting attention.

Background for areas that are active or requesting attention.

Definition at line
<a href="platformtheme_8h_source.html#l00277" class="el">277</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="a19ccb5d86c62e8dcaf4e5754113a0e71"></span>

## <span class="permalink">[◆ ](#a19ccb5d86c62e8dcaf4e5754113a0e71)</span>activeTextColor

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
<td class="memname">QColor
Kirigami::Platform::PlatformTheme::activeTextColor</td>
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

\qmlattachedproperty color Theme::activeTextColor

Foreground for areas that are active or requesting attention.

Foreground for areas that are active or requesting attention.

Definition at line
<a href="platformtheme_8h_source.html#l00158" class="el">158</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="a819e7cf475a8a5e5c4f96c00cdc2eaa2"></span>

## <span class="permalink">[◆ ](#a819e7cf475a8a5e5c4f96c00cdc2eaa2)</span>alternateBackgroundColor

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
<td class="memname">QColor
Kirigami::Platform::PlatformTheme::alternateBackgroundColor</td>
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

\qmlattachedproperty color Theme::alternateBackgroundColor

The generic background color.

Alternate background; for example, for use in lists.

This color may be the same as BackgroundNormal, especially in sets other
than View and Window.

The generic background color.

Alternate background; for example, for use in lists.

This color may be the same as BackgroundNormal, especially in sets other
than View and Window.

Definition at line
<a href="platformtheme_8h_source.html#l00253" class="el">253</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="aa7aa039410fe34382ea3d5cb9ea32414"></span>

## <span class="permalink">[◆ ](#aa7aa039410fe34382ea3d5cb9ea32414)</span>backgroundColor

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
<td class="memname">QColor
Kirigami::Platform::PlatformTheme::backgroundColor</td>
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

\qmlattachedproperty color Theme::backgroundColor

The generic background color.

The generic background color.

Definition at line
<a href="platformtheme_8h_source.html#l00231" class="el">231</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="a3813b4dd542d390a3c4f222ecec8eb05"></span>

## <span class="permalink">[◆ ](#a3813b4dd542d390a3c4f222ecec8eb05)</span>colorGroup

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
<td class="memname"><a href="#aed8705620e8e86f7f00d211653700837"
class="el">ColorGroup</a>
Kirigami::Platform::PlatformTheme::colorGroup</td>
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

\qmlattachedproperty enumeration Theme::colorGroup

This enumeration describes the color group used to generate the colors.
The enum value is based upon QPalette::ColorGroup and has the same
values. It's redefined here in order to make it work with QML.

Since  
4.43

This enumeration describes the color group used to generate the colors.
The enum value is based upon QPalette::ColorGroup and has the same
values. It's redefined here in order to make it work with QML.

Since  
4.43

Definition at line
<a href="platformtheme_8h_source.html#l00085" class="el">85</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="a70d7e0cea70c8b53040d1979c683c683"></span>

## <span class="permalink">[◆ ](#a70d7e0cea70c8b53040d1979c683c683)</span>colorSet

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
<td class="memname"><a href="#a6a8961179c585d484167de50013f57af"
class="el">ColorSet</a> Kirigami::Platform::PlatformTheme::colorSet</td>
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

\qmlattachedproperty enumeration Theme::colorSet This enumeration
describes the color set for which a color is being selected.

Color sets define a color "environment", suitable for drawing all parts
of a given region. Colors from different sets should not be combined.

This enumeration describes the color set for which a color is being
selected.

Color sets define a color "environment", suitable for drawing all parts
of a given region. Colors from different sets should not be combined.

Definition at line
<a href="platformtheme_8h_source.html#l00067" class="el">67</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="a5b040a721ea6ae507f962631713b5423"></span>

## <span class="permalink">[◆ ](#a5b040a721ea6ae507f962631713b5423)</span>defaultFont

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
<td class="memname">QFont
Kirigami::Platform::PlatformTheme::defaultFont</td>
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

\qmlattachedproperty font Theme::defaultFont

The default font.

The default font.

Definition at line
<a href="platformtheme_8h_source.html#l00386" class="el">386</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="a8bcd42eb003d2f28109a60599eebad8e"></span>

## <span class="permalink">[◆ ](#a8bcd42eb003d2f28109a60599eebad8e)</span>disabledTextColor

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
<td class="memname">QColor
Kirigami::Platform::PlatformTheme::disabledTextColor</td>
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

\qmlattachedproperty color Theme::disabledTextColor

Foreground color for disabled areas, usually a mid-gray.

Note  
Depending on the implementation, the color used for this property may
not be based on the disabled palette. For example, for the Plasma
implementation, "Inactive Text Color" of the active palette is used.

Foreground color for disabled areas, usually a mid-gray.

Note  
Depending on the implementation, the color used for this property may
not be based on the disabled palette. For example, for the Plasma
implementation, "Inactive Text Color" of the active palette is used.

Definition at line
<a href="platformtheme_8h_source.html#l00134" class="el">134</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="a5dba29905b2878904500196a02a59c82"></span>

## <span class="permalink">[◆ ](#a5dba29905b2878904500196a02a59c82)</span>fixedWidthFont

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
<td class="memname">QFont
Kirigami::Platform::PlatformTheme::fixedWidthFont</td>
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

\qmlattachedproperty font Theme::fixedWidthFont

Fixed width font.

Fixed width font.

Definition at line
<a href="platformtheme_8h_source.html#l00410" class="el">410</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="a969bf15351143cfdcd27236e763c89fe"></span>

## <span class="permalink">[◆ ](#a969bf15351143cfdcd27236e763c89fe)</span>focusColor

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
<td class="memname">QColor
Kirigami::Platform::PlatformTheme::focusColor</td>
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

\qmlattachedproperty color Theme::focusColor

A decoration color that indicates active focus.

A decoration color that indicates active focus.

Definition at line
<a href="platformtheme_8h_source.html#l00350" class="el">350</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="a49faa69d6897ab218a4aec09b6ca8b5b"></span>

## <span class="permalink">[◆ ](#a49faa69d6897ab218a4aec09b6ca8b5b)</span>frameContrast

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
<td class="memname">qreal
Kirigami::Platform::PlatformTheme::frameContrast</td>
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

\qmlattachedproperty real Theme::frameContrast

Frame contrast value, usually used for separators and outlines Value is
between 0.0 and 1.0.

Frame contrast value, usually used for separators and outlines Value is
between 0.0 and 1.0.

Definition at line
<a href="platformtheme_8h_source.html#l00437" class="el">437</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="a2bd2ec37029686d63963d9a686889469"></span>

## <span class="permalink">[◆ ](#a2bd2ec37029686d63963d9a686889469)</span>highlightColor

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
<td class="memname">QColor
Kirigami::Platform::PlatformTheme::highlightColor</td>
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

\qmlattachedproperty color Theme::highlightColor

The background color for selected areas.

The background color for selected areas.

Definition at line
<a href="platformtheme_8h_source.html#l00265" class="el">265</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="aaaa6079586261ff972afaa8d3495c66d"></span>

## <span class="permalink">[◆ ](#aaaa6079586261ff972afaa8d3495c66d)</span>highlightedTextColor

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
<td class="memname">QColor
Kirigami::Platform::PlatformTheme::highlightedTextColor</td>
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

\qmlattachedproperty color Theme::highlightedTextColor

Color for text that has been highlighted, often is a light color while
normal text is dark.

Color for text that has been highlighted, often is a light color while
normal text is dark.

Definition at line
<a href="platformtheme_8h_source.html#l00146" class="el">146</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="afb17f70a7f6169535cf3b2e42f921c24"></span>

## <span class="permalink">[◆ ](#afb17f70a7f6169535cf3b2e42f921c24)</span>hoverColor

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
<td class="memname">QColor
Kirigami::Platform::PlatformTheme::hoverColor</td>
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

\qmlattachedproperty color Theme::hoverColor

A decoration color that indicates mouse hovering.

A decoration color that indicates mouse hovering.

Definition at line
<a href="platformtheme_8h_source.html#l00362" class="el">362</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="a1f6d70bbb39e7af60606d4ffb0d8805d"></span>

## <span class="permalink">[◆ ](#a1f6d70bbb39e7af60606d4ffb0d8805d)</span>inherit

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
<td class="memname">bool Kirigami::Platform::PlatformTheme::inherit</td>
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

\qmlattachedproperty bool Theme::inherit

If true, the colorSet will be inherited from the colorset of a theme of
one of the ancestor items.

default: true

If true, the colorSet will be inherited from the colorset of a theme of
one of the ancestor items.

default: true

Definition at line
<a href="platformtheme_8h_source.html#l00103" class="el">103</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="ab653b84ebfe345801949157485161b46"></span>

## <span class="permalink">[◆ ](#ab653b84ebfe345801949157485161b46)</span>lightFrameContrast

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
<td class="memname">qreal
Kirigami::Platform::PlatformTheme::lightFrameContrast</td>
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

\qmlattachedproperty real Theme::lightFrameContrast

Returns half of the frameContrast value; used by Separator.Weight.Light
Value is between 0.0 and 1.0.

Returns half of the frameContrast value; used by Separator.Weight.Light
Value is between 0.0 and 1.0.

Definition at line
<a href="platformtheme_8h_source.html#l00451" class="el">451</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="a33bb58cd4f14208b49d98a3818cf5fb1"></span>

## <span class="permalink">[◆ ](#a33bb58cd4f14208b49d98a3818cf5fb1)</span>linkBackgroundColor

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
<td class="memname">QColor
Kirigami::Platform::PlatformTheme::linkBackgroundColor</td>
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

\qmlattachedproperty color Theme::linkBackgroundColor

Background color for links.

Background color for links.

Definition at line
<a href="platformtheme_8h_source.html#l00289" class="el">289</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="a4bfd538457ce2f0b78fa18f5ea3eade1"></span>

## <span class="permalink">[◆ ](#a4bfd538457ce2f0b78fa18f5ea3eade1)</span>linkColor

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
<td class="memname">QColor
Kirigami::Platform::PlatformTheme::linkColor</td>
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

\qmlattachedproperty color Theme::linkColor

Color for links.

Color for links.

Definition at line
<a href="platformtheme_8h_source.html#l00170" class="el">170</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="a3dacef3051da2e210d2f65ac5e4b8863"></span>

## <span class="permalink">[◆ ](#a3dacef3051da2e210d2f65ac5e4b8863)</span>negativeBackgroundColor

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
<td class="memname">QColor
Kirigami::Platform::PlatformTheme::negativeBackgroundColor</td>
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

\qmlattachedproperty color Theme::negativeBackgroundColor

Background color for negative areas, such as critical errors and
destructive actions.

Background color for negative areas, such as critical errors and
destructive actions.

Definition at line
<a href="platformtheme_8h_source.html#l00313" class="el">313</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="a49b47cb9e9ac3cade27e60a7d59fc3b9"></span>

## <span class="permalink">[◆ ](#a49b47cb9e9ac3cade27e60a7d59fc3b9)</span>negativeTextColor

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
<td class="memname">QColor
Kirigami::Platform::PlatformTheme::negativeTextColor</td>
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

\qmlattachedproperty color Theme::negativeTextColor

Foreground color for negative areas, such as critical error text.

Foreground color for negative areas, such as critical error text.

Definition at line
<a href="platformtheme_8h_source.html#l00194" class="el">194</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="a6eaafd30163a444f173cd82fc1356847"></span>

## <span class="permalink">[◆ ](#a6eaafd30163a444f173cd82fc1356847)</span>neutralBackgroundColor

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
<td class="memname">QColor
Kirigami::Platform::PlatformTheme::neutralBackgroundColor</td>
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

\qmlattachedproperty color Theme::neutralBackgroundColor

Background color for neutral areas, such as warnings (but not critical).

Background color for neutral areas, such as warnings (but not critical).

Definition at line
<a href="platformtheme_8h_source.html#l00325" class="el">325</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="a0fff6168eb9642a245dfbc7cb7964350"></span>

## <span class="permalink">[◆ ](#a0fff6168eb9642a245dfbc7cb7964350)</span>neutralTextColor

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
<td class="memname">QColor
Kirigami::Platform::PlatformTheme::neutralTextColor</td>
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

\qmlattachedproperty color Theme::neutralTextColor

Foreground color for neutral areas, such as warning texts (but not
critical).

Foreground color for neutral areas, such as warning texts (but not
critical).

Definition at line
<a href="platformtheme_8h_source.html#l00206" class="el">206</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="a466c56b959f7ac1b43cd237b63f24e4a"></span>

## <span class="permalink">[◆ ](#a466c56b959f7ac1b43cd237b63f24e4a)</span>palette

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
<td class="memname">QPalette
Kirigami::Platform::PlatformTheme::palette</td>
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

\qmlattachedproperty QPalette Theme::palette

Palette.

Palette.

Definition at line
<a href="platformtheme_8h_source.html#l00423" class="el">423</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="a41239a560f31c0e8ac309f276d016319"></span>

## <span class="permalink">[◆ ](#a41239a560f31c0e8ac309f276d016319)</span>positiveBackgroundColor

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
<td class="memname">QColor
Kirigami::Platform::PlatformTheme::positiveBackgroundColor</td>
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

\qmlattachedproperty color Theme::positiveBackgroundColor

Background color for positive areas, such as success messages and
trusted content.

Background color for positive areas, such as success messages and
trusted content.

Definition at line
<a href="platformtheme_8h_source.html#l00337" class="el">337</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="aed5e4fa3943d74e2d23b3efb262279b4"></span>

## <span class="permalink">[◆ ](#aed5e4fa3943d74e2d23b3efb262279b4)</span>positiveTextColor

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
<td class="memname">QColor
Kirigami::Platform::PlatformTheme::positiveTextColor</td>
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

\qmlattachedproperty color Theme::positiveTextColor

Success messages, trusted content.

Success messages, trusted content.

Definition at line
<a href="platformtheme_8h_source.html#l00218" class="el">218</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="a4c18e53bc096a168127244f24a3017bd"></span>

## <span class="permalink">[◆ ](#a4c18e53bc096a168127244f24a3017bd)</span>smallFont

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
<td class="memname">QFont
Kirigami::Platform::PlatformTheme::smallFont</td>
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

\qmlattachedproperty font Theme::smallFont

Small font.

Small font.

Definition at line
<a href="platformtheme_8h_source.html#l00398" class="el">398</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="a1525806d5409a0deedef4c857ef26893"></span>

## <span class="permalink">[◆ ](#a1525806d5409a0deedef4c857ef26893)</span>textColor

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
<td class="memname">QColor
Kirigami::Platform::PlatformTheme::textColor</td>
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

\qmlattachedproperty color Theme::textColor Color for normal
foregrounds, usually text, but not limited to it, anything that should
be painted with a clear contrast should use this color.

Color for normal foregrounds, usually text, but not limited to it,
anything that should be painted with a clear contrast should use this
color.

Definition at line
<a href="platformtheme_8h_source.html#l00116" class="el">116</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="afd4bbd60d2d32ff0c788e95b998889f2"></span>

## <span class="permalink">[◆ ](#afd4bbd60d2d32ff0c788e95b998889f2)</span>useAlternateBackgroundColor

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
Kirigami::Platform::PlatformTheme::useAlternateBackgroundColor</td>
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

\qmlattachedproperty bool Theme::useAlternateBackgroundColor

Hint for item views to actually make use of the alternate background
color feature.

Hint for item views to actually make use of the alternate background
color feature.

Definition at line
<a href="platformtheme_8h_source.html#l00374" class="el">374</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="a363809d50c3470ab89b4e9eec8c2ad25"></span>

## <span class="permalink">[◆ ](#a363809d50c3470ab89b4e9eec8c2ad25)</span>visitedLinkBackgroundColor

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
<td class="memname">QColor
Kirigami::Platform::PlatformTheme::visitedLinkBackgroundColor</td>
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

\qmlattachedproperty color Theme::visitedLinkBackgroundColor

Background color for visited links, usually a bit darker than
linkBackgroundColor.

Background color for visited links, usually a bit darker than
linkBackgroundColor.

Definition at line
<a href="platformtheme_8h_source.html#l00301" class="el">301</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="a80602529408360908e381e164320d17e"></span>

## <span class="permalink">[◆ ](#a80602529408360908e381e164320d17e)</span>visitedLinkColor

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
<td class="memname">QColor
Kirigami::Platform::PlatformTheme::visitedLinkColor</td>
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

\qmlattachedproperty color Theme::visitedLinkColor

Color for visited links, usually a bit darker than linkColor.

Color for visited links, usually a bit darker than linkColor.

Definition at line
<a href="platformtheme_8h_source.html#l00182" class="el">182</a> of file
<a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>.

</div>

</div>

<span id="doc-constructors"></span>

## Constructor & Destructor Documentation

<span id="a6c9a5d7ffc358d0ef9f342ad907c32c1"></span>

## <span class="permalink">[◆ ](#a6c9a5d7ffc358d0ef9f342ad907c32c1)</span>PlatformTheme()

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
<td
class="memname">Kirigami::Platform::PlatformTheme::PlatformTheme</td>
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
<a href="platformtheme_8cpp_source.html#l00432" class="el">432</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="aac939fb4a25b6b9fad152b409263674e"></span>

## <span class="permalink">[◆ ](#aac939fb4a25b6b9fad152b409263674e)</span>~PlatformTheme()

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
<td
class="memname">Kirigami::Platform::PlatformTheme::~PlatformTheme</td>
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
<a href="platformtheme_8cpp_source.html#l00451" class="el">451</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a3253e70e79b4fa547e36378c4e40b2cc"></span>

## <span class="permalink">[◆ ](#a3253e70e79b4fa547e36378c4e40b2cc)</span>activeBackgroundColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QColor Kirigami::Platform::PlatformTheme::activeBackgroundColor | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00542" class="el">542</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a422ba629dd8be3638fbce539195e4388"></span>

## <span class="permalink">[◆ ](#a422ba629dd8be3638fbce539195e4388)</span>activeTextColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QColor Kirigami::Platform::PlatformTheme::activeTextColor | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00537" class="el">537</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="aea4c1de971d48782cd9c3272bc4bfcb0"></span>

## <span class="permalink">[◆ ](#aea4c1de971d48782cd9c3272bc4bfcb0)</span>alternateBackgroundColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QColor Kirigami::Platform::PlatformTheme::alternateBackgroundColor | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00532" class="el">532</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="ae5869672bc8b60d0b1c0b517ad480e95"></span>

## <span class="permalink">[◆ ](#ae5869672bc8b60d0b1c0b517ad480e95)</span>backgroundColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QColor Kirigami::Platform::PlatformTheme::backgroundColor | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00527" class="el">527</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="aca414c6cccd0a530bf148d532b38a277"></span>

## <span class="permalink">[◆ ](#aca414c6cccd0a530bf148d532b38a277)</span>colorGroup()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| <a href="#aed8705620e8e86f7f00d211653700837"
class="el">PlatformTheme::ColorGroup</a> Kirigami::Platform::PlatformTheme::colorGroup | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00485" class="el">485</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a703fc31d54f5689742d32d08d0f55148"></span>

## <span class="permalink">[◆ ](#a703fc31d54f5689742d32d08d0f55148)</span>colorSet()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| <a href="#a6a8961179c585d484167de50013f57af"
class="el">PlatformTheme::ColorSet</a> Kirigami::Platform::PlatformTheme::colorSet | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00470" class="el">470</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a18f15c89e8c8dc69eac0eadb66dc05dc"></span>

## <span class="permalink">[◆ ](#a18f15c89e8c8dc69eac0eadb66dc05dc)</span>defaultFont()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QFont Kirigami::Platform::PlatformTheme::defaultFont | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00708" class="el">708</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="abc09726e4ba662735d309f211bfd13d9"></span>

## <span class="permalink">[◆ ](#abc09726e4ba662735d309f211bfd13d9)</span>disabledTextColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QColor Kirigami::Platform::PlatformTheme::disabledTextColor | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00512" class="el">512</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a4b0b54052c7fc374cef450c6ab87232f"></span>

## <span class="permalink">[◆ ](#a4b0b54052c7fc374cef450c6ab87232f)</span>event()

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
<td class="memname">bool Kirigami::Platform::PlatformTheme::event</td>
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
<a href="platformtheme_8cpp_source.html#l00997" class="el">997</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="aa868385f6568522e36abdfb161e65251"></span>

## <span class="permalink">[◆ ](#aa868385f6568522e36abdfb161e65251)</span>fixedWidthFont()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QFont Kirigami::Platform::PlatformTheme::fixedWidthFont | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00734" class="el">734</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a623961473a188fc7a8b850511e65e2d4"></span>

## <span class="permalink">[◆ ](#a623961473a188fc7a8b850511e65e2d4)</span>focusColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QColor Kirigami::Platform::PlatformTheme::focusColor | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00597" class="el">597</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="ad8e58ccfaa8cb6c8dd0596a494caaf95"></span>

## <span class="permalink">[◆ ](#ad8e58ccfaa8cb6c8dd0596a494caaf95)</span>frameContrast()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| qreal Kirigami::Platform::PlatformTheme::frameContrast | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00757" class="el">757</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a235de3c120ff731bfd5bff5545351486"></span>

## <span class="permalink">[◆ ](#a235de3c120ff731bfd5bff5545351486)</span>highlightColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QColor Kirigami::Platform::PlatformTheme::highlightColor | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00517" class="el">517</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="af9fc78951730a33e7a189d96832cc9bb"></span>

## <span class="permalink">[◆ ](#af9fc78951730a33e7a189d96832cc9bb)</span>highlightedTextColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QColor Kirigami::Platform::PlatformTheme::highlightedTextColor | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00522" class="el">522</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="af7475ce7498c0286b77ad416fdf45db8"></span>

## <span class="permalink">[◆ ](#af7475ce7498c0286b77ad416fdf45db8)</span>hoverColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QColor Kirigami::Platform::PlatformTheme::hoverColor | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00602" class="el">602</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="ae3e235712154c8cddbe1166f435b6719"></span>

## <span class="permalink">[◆ ](#ae3e235712154c8cddbe1166f435b6719)</span>iconFromTheme()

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
<td class="memname">QIcon
Kirigami::Platform::PlatformTheme::iconFromTheme</td>
<td>(</td>
<td class="paramtype">const QString &amp;</td>
<td class="paramname"><span class="paramname"><em>name</em></span>,</td>
</tr>
<tr>
<td class="paramkey"></td>
<td></td>
<td class="paramtype">const QColor &amp;</td>
<td class="paramname"><span
class="paramname"><em>customColor</em></span><span class="paramdefsep">
= </span><span class="paramdefval">Qt::transparent</span> )</td>
</tr>
</tbody>
</table></td>
<td class="mlabels-right"><span class="mlabels"><span
class="mlabel virtual">virtual</span></span></td>
</tr>
</tbody>
</table>

</div>

<div class="memdoc">

This will be used by desktopicon to fetch icons with KIconLoader.

Definition at line
<a href="platformtheme_8cpp_source.html#l00913" class="el">913</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a92914ecf22311e6d631d753c155a791a"></span>

## <span class="permalink">[◆ ](#a92914ecf22311e6d631d753c155a791a)</span>inherit()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool Kirigami::Platform::PlatformTheme::inherit | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00490" class="el">490</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="adc416d522762129425e08e28400d3846"></span>

## <span class="permalink">[◆ ](#adc416d522762129425e08e28400d3846)</span>lightFrameContrast()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| qreal Kirigami::Platform::PlatformTheme::lightFrameContrast | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00762" class="el">762</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="aa3a694c3dd89bdd04a3554f168210403"></span>

## <span class="permalink">[◆ ](#aa3a694c3dd89bdd04a3554f168210403)</span>linkBackgroundColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QColor Kirigami::Platform::PlatformTheme::linkBackgroundColor | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00552" class="el">552</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="ad12a008d90b38a0e60db584bb03d5d21"></span>

## <span class="permalink">[◆ ](#ad12a008d90b38a0e60db584bb03d5d21)</span>linkColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QColor Kirigami::Platform::PlatformTheme::linkColor | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00547" class="el">547</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="abb6a4fc51a0d404e443972176a3029ad"></span>

## <span class="permalink">[◆ ](#abb6a4fc51a0d404e443972176a3029ad)</span>negativeBackgroundColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QColor Kirigami::Platform::PlatformTheme::negativeBackgroundColor | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00572" class="el">572</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a6ab12ab489618376f153e8a5906f688e"></span>

## <span class="permalink">[◆ ](#a6ab12ab489618376f153e8a5906f688e)</span>negativeTextColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QColor Kirigami::Platform::PlatformTheme::negativeTextColor | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00567" class="el">567</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a84fc57add2f52a7b9abb5c934ac2c8ec"></span>

## <span class="permalink">[◆ ](#a84fc57add2f52a7b9abb5c934ac2c8ec)</span>neutralBackgroundColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QColor Kirigami::Platform::PlatformTheme::neutralBackgroundColor | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00582" class="el">582</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="abd351e5e6ef53796f4d831588f5a849d"></span>

## <span class="permalink">[◆ ](#abd351e5e6ef53796f4d831588f5a849d)</span>neutralTextColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QColor Kirigami::Platform::PlatformTheme::neutralTextColor | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00577" class="el">577</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="aa64cdec862680455c6e9db6a3e54822c"></span>

## <span class="permalink">[◆ ](#aa64cdec862680455c6e9db6a3e54822c)</span>palette()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QPalette Kirigami::Platform::PlatformTheme::palette | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00898" class="el">898</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="adeb1fe100b999c40d67f985e4d30a0ee"></span>

## <span class="permalink">[◆ ](#adeb1fe100b999c40d67f985e4d30a0ee)</span>positiveBackgroundColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QColor Kirigami::Platform::PlatformTheme::positiveBackgroundColor | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00592" class="el">592</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a6428740da17174b0c6a95165ff920b5d"></span>

## <span class="permalink">[◆ ](#a6428740da17174b0c6a95165ff920b5d)</span>positiveTextColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QColor Kirigami::Platform::PlatformTheme::positiveTextColor | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00587" class="el">587</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a0fd35236f6a75fc46a924170ba6a8c2a"></span>

## <span class="permalink">[◆ ](#a0fd35236f6a75fc46a924170ba6a8c2a)</span>qmlAttachedProperties()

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
<td class="memname">PlatformTheme *
Kirigami::Platform::PlatformTheme::qmlAttachedProperties</td>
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
<a href="platformtheme_8cpp_source.html#l00935" class="el">935</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a370be7eab1f4fe06cf13855fa4d387a9"></span>

## <span class="permalink">[◆ ](#a370be7eab1f4fe06cf13855fa4d387a9)</span>setActiveBackgroundColor()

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
<td class="memname">void
Kirigami::Platform::PlatformTheme::setActiveBackgroundColor</td>
<td>(</td>
<td class="paramtype">const QColor &amp;</td>
<td class="paramname"><span class="paramname"><em>color</em></span></td>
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
<a href="platformtheme_8cpp_source.html#l00643" class="el">643</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="aec63700aa2051a84d68e8e4bbc0990b5"></span>

## <span class="permalink">[◆ ](#aec63700aa2051a84d68e8e4bbc0990b5)</span>setActiveTextColor()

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
<td class="memname">void
Kirigami::Platform::PlatformTheme::setActiveTextColor</td>
<td>(</td>
<td class="paramtype">const QColor &amp;</td>
<td class="paramname"><span class="paramname"><em>color</em></span></td>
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
<a href="platformtheme_8cpp_source.html#l00638" class="el">638</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="aadb9af96b51453c3c1907a3fe145e788"></span>

## <span class="permalink">[◆ ](#aadb9af96b51453c3c1907a3fe145e788)</span>setAlternateBackgroundColor()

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
<td class="memname">void
Kirigami::Platform::PlatformTheme::setAlternateBackgroundColor</td>
<td>(</td>
<td class="paramtype">const QColor &amp;</td>
<td class="paramname"><span class="paramname"><em>color</em></span></td>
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
<a href="platformtheme_8cpp_source.html#l00623" class="el">623</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a54dcd91d0778419d55be345f93814418"></span>

## <span class="permalink">[◆ ](#a54dcd91d0778419d55be345f93814418)</span>setBackgroundColor()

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
<td class="memname">void
Kirigami::Platform::PlatformTheme::setBackgroundColor</td>
<td>(</td>
<td class="paramtype">const QColor &amp;</td>
<td class="paramname"><span class="paramname"><em>color</em></span></td>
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
<a href="platformtheme_8cpp_source.html#l00618" class="el">618</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="ac5bed576dd8bda7152b2430a0ef20513"></span>

## <span class="permalink">[◆ ](#ac5bed576dd8bda7152b2430a0ef20513)</span>setColorGroup()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::PlatformTheme::setColorGroup | ( | <a href="#aed8705620e8e86f7f00d211653700837"
class="el">PlatformTheme::ColorGroup</a> | <span class="paramname">*colorGroup*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00475" class="el">475</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a89671321fe81c2eef9a0ec569ca40f3c"></span>

## <span class="permalink">[◆ ](#a89671321fe81c2eef9a0ec569ca40f3c)</span>setColorSet()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::PlatformTheme::setColorSet | ( | <a href="#a6a8961179c585d484167de50013f57af"
class="el">PlatformTheme::ColorSet</a> | <span class="paramname">*colorSet*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00460" class="el">460</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="ae89286886bd941a555dba661953aff55"></span>

## <span class="permalink">[◆ ](#ae89286886bd941a555dba661953aff55)</span>setConstructing()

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
<td class="memname">void
Kirigami::Platform::PlatformTheme::setConstructing</td>
<td>(</td>
<td class="paramtype">bool</td>
<td class="paramname"><span
class="paramname"><em>isConstructing</em></span></td>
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

To set in the constructors so the changes trackers can avoid emitting.

Definition at line
<a href="platformtheme_8cpp_source.html#l00925" class="el">925</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a1af61f87a1c42d56e553caf81d028719"></span>

## <span class="permalink">[◆ ](#a1af61f87a1c42d56e553caf81d028719)</span>setCustomActiveBackgroundColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::PlatformTheme::setCustomActiveBackgroundColor | ( | const QColor & | <span class="paramname">*color*</span><span class="paramdefsep"> = </span><span class="paramdefval">QColor()</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00805" class="el">805</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a178d5813e32d2775bf3f71c6e881d073"></span>

## <span class="permalink">[◆ ](#a178d5813e32d2775bf3f71c6e881d073)</span>setCustomActiveTextColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::PlatformTheme::setCustomActiveTextColor | ( | const QColor & | <span class="paramname">*color*</span><span class="paramdefsep"> = </span><span class="paramdefval">QColor()</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00800" class="el">800</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="aa6770ed11cf831e41025ae3566fde965"></span>

## <span class="permalink">[◆ ](#aa6770ed11cf831e41025ae3566fde965)</span>setCustomAlternateBackgroundColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::PlatformTheme::setCustomAlternateBackgroundColor | ( | const QColor & | <span class="paramname">*color*</span><span class="paramdefsep"> = </span><span class="paramdefval">QColor()</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00785" class="el">785</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a102b565a2fddc00c1b54eb9b9993e0f7"></span>

## <span class="permalink">[◆ ](#a102b565a2fddc00c1b54eb9b9993e0f7)</span>setCustomBackgroundColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::PlatformTheme::setCustomBackgroundColor | ( | const QColor & | <span class="paramname">*color*</span><span class="paramdefsep"> = </span><span class="paramdefval">QColor()</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00780" class="el">780</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a3aafd1338c1353e88596e6fdddc1aab0"></span>

## <span class="permalink">[◆ ](#a3aafd1338c1353e88596e6fdddc1aab0)</span>setCustomDisabledTextColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::PlatformTheme::setCustomDisabledTextColor | ( | const QColor & | <span class="paramname">*color*</span><span class="paramdefsep"> = </span><span class="paramdefval">QColor()</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00775" class="el">775</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="ad517c860983669c1096645eb3035cd81"></span>

## <span class="permalink">[◆ ](#ad517c860983669c1096645eb3035cd81)</span>setCustomFocusColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::PlatformTheme::setCustomFocusColor | ( | const QColor & | <span class="paramname">*color*</span><span class="paramdefsep"> = </span><span class="paramdefval">QColor()</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00865" class="el">865</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a426c9dc7c228021bdf2209027550a0ec"></span>

## <span class="permalink">[◆ ](#a426c9dc7c228021bdf2209027550a0ec)</span>setCustomHighlightColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::PlatformTheme::setCustomHighlightColor | ( | const QColor & | <span class="paramname">*color*</span><span class="paramdefsep"> = </span><span class="paramdefval">QColor()</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00790" class="el">790</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="af306c73f95b959a565668a3c824f529d"></span>

## <span class="permalink">[◆ ](#af306c73f95b959a565668a3c824f529d)</span>setCustomHighlightedTextColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::PlatformTheme::setCustomHighlightedTextColor | ( | const QColor & | <span class="paramname">*color*</span><span class="paramdefsep"> = </span><span class="paramdefval">QColor()</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00795" class="el">795</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a258b0d2ade516ed0d1644ebb82dac167"></span>

## <span class="permalink">[◆ ](#a258b0d2ade516ed0d1644ebb82dac167)</span>setCustomHoverColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::PlatformTheme::setCustomHoverColor | ( | const QColor & | <span class="paramname">*color*</span><span class="paramdefsep"> = </span><span class="paramdefval">QColor()</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00860" class="el">860</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="ab4e1ae2ee5d30880771b23a82a62db88"></span>

## <span class="permalink">[◆ ](#ab4e1ae2ee5d30880771b23a82a62db88)</span>setCustomLinkBackgroundColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::PlatformTheme::setCustomLinkBackgroundColor | ( | const QColor & | <span class="paramname">*color*</span><span class="paramdefsep"> = </span><span class="paramdefval">QColor()</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00815" class="el">815</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="ac59643b7d690cb18c33276e63f4af31b"></span>

## <span class="permalink">[◆ ](#ac59643b7d690cb18c33276e63f4af31b)</span>setCustomLinkColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::PlatformTheme::setCustomLinkColor | ( | const QColor & | <span class="paramname">*color*</span><span class="paramdefsep"> = </span><span class="paramdefval">QColor()</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00810" class="el">810</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="aadf2cd802fce97f4c07fab7eaa087abd"></span>

## <span class="permalink">[◆ ](#aadf2cd802fce97f4c07fab7eaa087abd)</span>setCustomNegativeBackgroundColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::PlatformTheme::setCustomNegativeBackgroundColor | ( | const QColor & | <span class="paramname">*color*</span><span class="paramdefsep"> = </span><span class="paramdefval">QColor()</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00835" class="el">835</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a44f05c50be5413390d51f81850df4612"></span>

## <span class="permalink">[◆ ](#a44f05c50be5413390d51f81850df4612)</span>setCustomNegativeTextColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::PlatformTheme::setCustomNegativeTextColor | ( | const QColor & | <span class="paramname">*color*</span><span class="paramdefsep"> = </span><span class="paramdefval">QColor()</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00830" class="el">830</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a9cf58547c98d5177a0d481c4fc13b6bd"></span>

## <span class="permalink">[◆ ](#a9cf58547c98d5177a0d481c4fc13b6bd)</span>setCustomNeutralBackgroundColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::PlatformTheme::setCustomNeutralBackgroundColor | ( | const QColor & | <span class="paramname">*color*</span><span class="paramdefsep"> = </span><span class="paramdefval">QColor()</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00845" class="el">845</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="af2772d4851cc8aa13440e1fbbfe5b7a3"></span>

## <span class="permalink">[◆ ](#af2772d4851cc8aa13440e1fbbfe5b7a3)</span>setCustomNeutralTextColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::PlatformTheme::setCustomNeutralTextColor | ( | const QColor & | <span class="paramname">*color*</span><span class="paramdefsep"> = </span><span class="paramdefval">QColor()</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00840" class="el">840</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a019c28b463a62cbaf76d8542bf9ce741"></span>

## <span class="permalink">[◆ ](#a019c28b463a62cbaf76d8542bf9ce741)</span>setCustomPositiveBackgroundColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::PlatformTheme::setCustomPositiveBackgroundColor | ( | const QColor & | <span class="paramname">*color*</span><span class="paramdefsep"> = </span><span class="paramdefval">QColor()</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00855" class="el">855</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="acd10b36b0c5c94afb7f32bbb200003f8"></span>

## <span class="permalink">[◆ ](#acd10b36b0c5c94afb7f32bbb200003f8)</span>setCustomPositiveTextColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::PlatformTheme::setCustomPositiveTextColor | ( | const QColor & | <span class="paramname">*color*</span><span class="paramdefsep"> = </span><span class="paramdefval">QColor()</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00850" class="el">850</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a4f1408a35c7847afea917c4a10fa0ade"></span>

## <span class="permalink">[◆ ](#a4f1408a35c7847afea917c4a10fa0ade)</span>setCustomTextColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::PlatformTheme::setCustomTextColor | ( | const QColor & | <span class="paramname">*color*</span><span class="paramdefsep"> = </span><span class="paramdefval">QColor()</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00770" class="el">770</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="ae16d71207cdf4efd07d8f82b90ba1a66"></span>

## <span class="permalink">[◆ ](#ae16d71207cdf4efd07d8f82b90ba1a66)</span>setCustomVisitedLinkBackgroundColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::PlatformTheme::setCustomVisitedLinkBackgroundColor | ( | const QColor & | <span class="paramname">*color*</span><span class="paramdefsep"> = </span><span class="paramdefval">QColor()</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00825" class="el">825</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a1daaafcb78b778b6cea30a2f5c6d7adf"></span>

## <span class="permalink">[◆ ](#a1daaafcb78b778b6cea30a2f5c6d7adf)</span>setCustomVisitedLinkColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::PlatformTheme::setCustomVisitedLinkColor | ( | const QColor & | <span class="paramname">*color*</span><span class="paramdefsep"> = </span><span class="paramdefval">QColor()</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00820" class="el">820</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a088cc60d1d733626fdab2d545abff55f"></span>

## <span class="permalink">[◆ ](#a088cc60d1d733626fdab2d545abff55f)</span>setDefaultFont()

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
<td class="memname">void
Kirigami::Platform::PlatformTheme::setDefaultFont</td>
<td>(</td>
<td class="paramtype">const QFont &amp;</td>
<td class="paramname"><span
class="paramname"><em>defaultFont</em></span></td>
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
<a href="platformtheme_8cpp_source.html#l00713" class="el">713</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a15f5fa4cb9dadf08c78443e4771d7901"></span>

## <span class="permalink">[◆ ](#a15f5fa4cb9dadf08c78443e4771d7901)</span>setDisabledTextColor()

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
<td class="memname">void
Kirigami::Platform::PlatformTheme::setDisabledTextColor</td>
<td>(</td>
<td class="paramtype">const QColor &amp;</td>
<td class="paramname"><span class="paramname"><em>color</em></span></td>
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
<a href="platformtheme_8cpp_source.html#l00613" class="el">613</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a49b0e748dc33e46425ec487d8eaa60b3"></span>

## <span class="permalink">[◆ ](#a49b0e748dc33e46425ec487d8eaa60b3)</span>setFixedWidthFont()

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
<td class="memname">void
Kirigami::Platform::PlatformTheme::setFixedWidthFont</td>
<td>(</td>
<td class="paramtype">const QFont &amp;</td>
<td class="paramname"><span
class="paramname"><em>fixedWidthFont</em></span></td>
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
<a href="platformtheme_8cpp_source.html#l00739" class="el">739</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a637fdbb8d0ced6157b647f2fe4194959"></span>

## <span class="permalink">[◆ ](#a637fdbb8d0ced6157b647f2fe4194959)</span>setFocusColor()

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
<td class="memname">void
Kirigami::Platform::PlatformTheme::setFocusColor</td>
<td>(</td>
<td class="paramtype">const QColor &amp;</td>
<td class="paramname"><span class="paramname"><em>color</em></span></td>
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
<a href="platformtheme_8cpp_source.html#l00703" class="el">703</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a6426cc18db7f3861c31358930b6dd53f"></span>

## <span class="permalink">[◆ ](#a6426cc18db7f3861c31358930b6dd53f)</span>setFrameContrast()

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
<td class="memname">void
Kirigami::Platform::PlatformTheme::setFrameContrast</td>
<td>(</td>
<td class="paramtype">qreal</td>
<td class="paramname"><span
class="paramname"><em>contrast</em></span></td>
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
<a href="platformtheme_8cpp_source.html#l00747" class="el">747</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="ab2649993c1e32c1574ba74dc9c1fad71"></span>

## <span class="permalink">[◆ ](#ab2649993c1e32c1574ba74dc9c1fad71)</span>setHighlightColor()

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
<td class="memname">void
Kirigami::Platform::PlatformTheme::setHighlightColor</td>
<td>(</td>
<td class="paramtype">const QColor &amp;</td>
<td class="paramname"><span class="paramname"><em>color</em></span></td>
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
<a href="platformtheme_8cpp_source.html#l00628" class="el">628</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="ae10fdda444afec098d533e23fd48fd35"></span>

## <span class="permalink">[◆ ](#ae10fdda444afec098d533e23fd48fd35)</span>setHighlightedTextColor()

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
<td class="memname">void
Kirigami::Platform::PlatformTheme::setHighlightedTextColor</td>
<td>(</td>
<td class="paramtype">const QColor &amp;</td>
<td class="paramname"><span class="paramname"><em>color</em></span></td>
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
<a href="platformtheme_8cpp_source.html#l00633" class="el">633</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="aa5b05d81783cbc5e6fcda36cbfca2705"></span>

## <span class="permalink">[◆ ](#aa5b05d81783cbc5e6fcda36cbfca2705)</span>setHoverColor()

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
<td class="memname">void
Kirigami::Platform::PlatformTheme::setHoverColor</td>
<td>(</td>
<td class="paramtype">const QColor &amp;</td>
<td class="paramname"><span class="paramname"><em>color</em></span></td>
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
<a href="platformtheme_8cpp_source.html#l00698" class="el">698</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a820c4a1033f94c135aada04d9c585c15"></span>

## <span class="permalink">[◆ ](#a820c4a1033f94c135aada04d9c585c15)</span>setInherit()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void Kirigami::Platform::PlatformTheme::setInherit | ( | bool | <span class="paramname">*inherit*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00495" class="el">495</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a96398cb4024850e4dc8cfc0dfa7ff0b5"></span>

## <span class="permalink">[◆ ](#a96398cb4024850e4dc8cfc0dfa7ff0b5)</span>setLinkBackgroundColor()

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
<td class="memname">void
Kirigami::Platform::PlatformTheme::setLinkBackgroundColor</td>
<td>(</td>
<td class="paramtype">const QColor &amp;</td>
<td class="paramname"><span class="paramname"><em>color</em></span></td>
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
<a href="platformtheme_8cpp_source.html#l00653" class="el">653</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a91df4fea37ab9c7d549b40560cf56724"></span>

## <span class="permalink">[◆ ](#a91df4fea37ab9c7d549b40560cf56724)</span>setLinkColor()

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
<td class="memname">void
Kirigami::Platform::PlatformTheme::setLinkColor</td>
<td>(</td>
<td class="paramtype">const QColor &amp;</td>
<td class="paramname"><span class="paramname"><em>color</em></span></td>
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
<a href="platformtheme_8cpp_source.html#l00648" class="el">648</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="ae4dd1c9148b54e51b6bffa61f41ae8e5"></span>

## <span class="permalink">[◆ ](#ae4dd1c9148b54e51b6bffa61f41ae8e5)</span>setNegativeBackgroundColor()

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
<td class="memname">void
Kirigami::Platform::PlatformTheme::setNegativeBackgroundColor</td>
<td>(</td>
<td class="paramtype">const QColor &amp;</td>
<td class="paramname"><span class="paramname"><em>color</em></span></td>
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
<a href="platformtheme_8cpp_source.html#l00673" class="el">673</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="afa14bf28db7b669e56cce691b3462101"></span>

## <span class="permalink">[◆ ](#afa14bf28db7b669e56cce691b3462101)</span>setNegativeTextColor()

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
<td class="memname">void
Kirigami::Platform::PlatformTheme::setNegativeTextColor</td>
<td>(</td>
<td class="paramtype">const QColor &amp;</td>
<td class="paramname"><span class="paramname"><em>color</em></span></td>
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
<a href="platformtheme_8cpp_source.html#l00668" class="el">668</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="af679b408493e97f839b04094089480df"></span>

## <span class="permalink">[◆ ](#af679b408493e97f839b04094089480df)</span>setNeutralBackgroundColor()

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
<td class="memname">void
Kirigami::Platform::PlatformTheme::setNeutralBackgroundColor</td>
<td>(</td>
<td class="paramtype">const QColor &amp;</td>
<td class="paramname"><span class="paramname"><em>color</em></span></td>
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
<a href="platformtheme_8cpp_source.html#l00683" class="el">683</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="abe74c47417f0bf88ab34ef6d45406388"></span>

## <span class="permalink">[◆ ](#abe74c47417f0bf88ab34ef6d45406388)</span>setNeutralTextColor()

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
<td class="memname">void
Kirigami::Platform::PlatformTheme::setNeutralTextColor</td>
<td>(</td>
<td class="paramtype">const QColor &amp;</td>
<td class="paramname"><span class="paramname"><em>color</em></span></td>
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
<a href="platformtheme_8cpp_source.html#l00678" class="el">678</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="ab8b8ff8a1324367d2a4aa859499425a3"></span>

## <span class="permalink">[◆ ](#ab8b8ff8a1324367d2a4aa859499425a3)</span>setPositiveBackgroundColor()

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
<td class="memname">void
Kirigami::Platform::PlatformTheme::setPositiveBackgroundColor</td>
<td>(</td>
<td class="paramtype">const QColor &amp;</td>
<td class="paramname"><span class="paramname"><em>color</em></span></td>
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
<a href="platformtheme_8cpp_source.html#l00693" class="el">693</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a8505f1b5e33e491f54b6aeb7787cfb24"></span>

## <span class="permalink">[◆ ](#a8505f1b5e33e491f54b6aeb7787cfb24)</span>setPositiveTextColor()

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
<td class="memname">void
Kirigami::Platform::PlatformTheme::setPositiveTextColor</td>
<td>(</td>
<td class="paramtype">const QColor &amp;</td>
<td class="paramname"><span class="paramname"><em>color</em></span></td>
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
<a href="platformtheme_8cpp_source.html#l00688" class="el">688</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a0469ade56db1a6ee3e23ac8335f86b12"></span>

## <span class="permalink">[◆ ](#a0469ade56db1a6ee3e23ac8335f86b12)</span>setSmallFont()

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
<td class="memname">void
Kirigami::Platform::PlatformTheme::setSmallFont</td>
<td>(</td>
<td class="paramtype">const QFont &amp;</td>
<td class="paramname"><span
class="paramname"><em>smallFont</em></span></td>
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
<a href="platformtheme_8cpp_source.html#l00726" class="el">726</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a37b4d744817565f7fcc958a84371dd3d"></span>

## <span class="permalink">[◆ ](#a37b4d744817565f7fcc958a84371dd3d)</span>setSupportsIconColoring()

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
<td class="memname">void
Kirigami::Platform::PlatformTheme::setSupportsIconColoring</td>
<td>(</td>
<td class="paramtype">bool</td>
<td class="paramname"><span
class="paramname"><em>support</em></span></td>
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
<a href="platformtheme_8cpp_source.html#l00930" class="el">930</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="afa4b8127d3f529084406e013fa8dc9ce"></span>

## <span class="permalink">[◆ ](#afa4b8127d3f529084406e013fa8dc9ce)</span>setTextColor()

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
<td class="memname">void
Kirigami::Platform::PlatformTheme::setTextColor</td>
<td>(</td>
<td class="paramtype">const QColor &amp;</td>
<td class="paramname"><span class="paramname"><em>color</em></span></td>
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
<a href="platformtheme_8cpp_source.html#l00608" class="el">608</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a4386d04140fa2c26c4b4fe36979a74ef"></span>

## <span class="permalink">[◆ ](#a4386d04140fa2c26c4b4fe36979a74ef)</span>setVisitedLinkBackgroundColor()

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
<td class="memname">void
Kirigami::Platform::PlatformTheme::setVisitedLinkBackgroundColor</td>
<td>(</td>
<td class="paramtype">const QColor &amp;</td>
<td class="paramname"><span class="paramname"><em>color</em></span></td>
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
<a href="platformtheme_8cpp_source.html#l00663" class="el">663</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="aff464164176e017bfa968f80f6779809"></span>

## <span class="permalink">[◆ ](#aff464164176e017bfa968f80f6779809)</span>setVisitedLinkColor()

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
<td class="memname">void
Kirigami::Platform::PlatformTheme::setVisitedLinkColor</td>
<td>(</td>
<td class="paramtype">const QColor &amp;</td>
<td class="paramname"><span class="paramname"><em>color</em></span></td>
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
<a href="platformtheme_8cpp_source.html#l00658" class="el">658</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="abcea7d42ade80219e3574b2f1daf609c"></span>

## <span class="permalink">[◆ ](#abcea7d42ade80219e3574b2f1daf609c)</span>smallFont()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QFont Kirigami::Platform::PlatformTheme::smallFont | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00721" class="el">721</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a55e540c68acee53e415c0ff7d274bd60"></span>

## <span class="permalink">[◆ ](#a55e540c68acee53e415c0ff7d274bd60)</span>supportsIconColoring()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| bool Kirigami::Platform::PlatformTheme::supportsIconColoring | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00920" class="el">920</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a81ae9fb5c8760329a77bf8903e5f2b97"></span>

## <span class="permalink">[◆ ](#a81ae9fb5c8760329a77bf8903e5f2b97)</span>textColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QColor Kirigami::Platform::PlatformTheme::textColor | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00507" class="el">507</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a83e4f6396ec6ac38ef1a4c8424282d9d"></span>

## <span class="permalink">[◆ ](#a83e4f6396ec6ac38ef1a4c8424282d9d)</span>visitedLinkBackgroundColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QColor Kirigami::Platform::PlatformTheme::visitedLinkBackgroundColor | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00562" class="el">562</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

<span id="a1fc632890625b85a43294e4169d4bb89"></span>

## <span class="permalink">[◆ ](#a1fc632890625b85a43294e4169d4bb89)</span>visitedLinkColor()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QColor Kirigami::Platform::PlatformTheme::visitedLinkColor | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="platformtheme_8cpp_source.html#l00557" class="el">557</a> of
file <a href="platformtheme_8cpp_source.html"
class="el">platformtheme.cpp</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="platformtheme_8h_source.html" class="el">platformtheme.h</a>
- <a href="platformtheme_8cpp_source.html"
  class="el">platformtheme.cpp</a>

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
