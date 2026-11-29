<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# PagePool

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=PagePool)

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

PagePool Class Reference

</div>

</div>

</div>

<div class="contents">

`#include <`<a href="pagepool_8h_source.html" class="el"><code>pagepool.h</code></a>`>`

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
<tr id="r_ac6ca7fc100df05746bb64757ebdc3f2a"
class="memitem:ac6ca7fc100df05746bb64757ebdc3f2a">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#ac6ca7fc100df05746bb64757ebdc3f2a"
class="el">cachePages</a></td>
</tr>
<tr id="r_a46acfec37626673dd64f0ba5357a571d"
class="memitem:a46acfec37626673dd64f0ba5357a571d">
<td class="memItemLeft">QList&lt; QQuickItem * &gt; </td>
<td class="memItemRight"><a href="#a46acfec37626673dd64f0ba5357a571d"
class="el">items</a></td>
</tr>
<tr id="r_a25a6b82a5e3751f0d8673fb9f5f788a8"
class="memitem:a25a6b82a5e3751f0d8673fb9f5f788a8">
<td class="memItemLeft">QQuickItem * </td>
<td class="memItemRight"><a href="#a25a6b82a5e3751f0d8673fb9f5f788a8"
class="el">lastLoadedItem</a></td>
</tr>
<tr id="r_ac81b7c4ff23b851a10b58bf3ae5b83a2"
class="memitem:ac81b7c4ff23b851a10b58bf3ae5b83a2">
<td class="memItemLeft">QML_ELEMENTQUrl </td>
<td class="memItemRight"><a href="#ac81b7c4ff23b851a10b58bf3ae5b83a2"
class="el">lastLoadedUrl</a></td>
</tr>
<tr id="r_a738882641fb27ade939bf8b2ace2b2f2"
class="memitem:a738882641fb27ade939bf8b2ace2b2f2">
<td class="memItemLeft">QList&lt; QUrl &gt; </td>
<td class="memItemRight"><a href="#a738882641fb27ade939bf8b2ace2b2f2"
class="el">urls</a></td>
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
<tr id="r_a4c2f9d82be6d566b15877cbcd39d1279"
class="memitem:a4c2f9d82be6d566b15877cbcd39d1279">
<td class="memItemLeft"><span
id="a4c2f9d82be6d566b15877cbcd39d1279"></span> void </td>
<td class="memItemRight"><strong>cachePagesChanged</strong> ()</td>
</tr>
<tr id="r_accd8bf8ac53d2cb4860219e3288cc1ef"
class="memitem:accd8bf8ac53d2cb4860219e3288cc1ef">
<td class="memItemLeft"><span
id="accd8bf8ac53d2cb4860219e3288cc1ef"></span> void </td>
<td class="memItemRight"><strong>itemsChanged</strong> ()</td>
</tr>
<tr id="r_a115d35429ad19518354a1c6987b5c739"
class="memitem:a115d35429ad19518354a1c6987b5c739">
<td class="memItemLeft"><span
id="a115d35429ad19518354a1c6987b5c739"></span> void </td>
<td class="memItemRight"><strong>lastLoadedItemChanged</strong> ()</td>
</tr>
<tr id="r_a8f6461655d381c22835dc1ec3719afef"
class="memitem:a8f6461655d381c22835dc1ec3719afef">
<td class="memItemLeft"><span
id="a8f6461655d381c22835dc1ec3719afef"></span> void </td>
<td class="memItemRight"><strong>lastLoadedUrlChanged</strong> ()</td>
</tr>
<tr id="r_a613bb84f18b711589d243e6aef2d4dd0"
class="memitem:a613bb84f18b711589d243e6aef2d4dd0">
<td class="memItemLeft"><span
id="a613bb84f18b711589d243e6aef2d4dd0"></span> void </td>
<td class="memItemRight"><strong>urlsChanged</strong> ()</td>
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
<tr id="r_aecd7aa47a8a51e998b2aa274a0ffa561"
class="memitem:aecd7aa47a8a51e998b2aa274a0ffa561">
<td class="memItemLeft"> </td>
<td class="memItemRight"><a href="#aecd7aa47a8a51e998b2aa274a0ffa561"
class="el">PagePool</a> (QObject *parent=nullptr)</td>
</tr>
<tr id="r_a3076652931757ddae9d2d8407168c841"
class="memitem:a3076652931757ddae9d2d8407168c841">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a3076652931757ddae9d2d8407168c841"
class="el">cachePages</a> () const</td>
</tr>
<tr id="r_a8043cd9bde3da0eabe0328f5b109d007"
class="memitem:a8043cd9bde3da0eabe0328f5b109d007">
<td class="memItemLeft">Q_INVOKABLE void </td>
<td class="memItemRight"><a href="#a8043cd9bde3da0eabe0328f5b109d007"
class="el">clear</a> ()</td>
</tr>
<tr id="r_a81f87060a2315e1a8702ee6b720dd7c1"
class="memitem:a81f87060a2315e1a8702ee6b720dd7c1">
<td class="memItemLeft">Q_INVOKABLE bool </td>
<td class="memItemRight"><a href="#a81f87060a2315e1a8702ee6b720dd7c1"
class="el">contains</a> (const QVariant &amp;page) const</td>
</tr>
<tr id="r_ac3464d883e9d92d7376d20419a257375"
class="memitem:ac3464d883e9d92d7376d20419a257375">
<td class="memItemLeft">Q_INVOKABLE void </td>
<td class="memItemRight"><a href="#ac3464d883e9d92d7376d20419a257375"
class="el">deletePage</a> (const QVariant &amp;page)</td>
</tr>
<tr id="r_aeaedc310dc7d74ef84aaf50101791716"
class="memitem:aeaedc310dc7d74ef84aaf50101791716">
<td class="memItemLeft">Q_INVOKABLE bool </td>
<td class="memItemRight"><a href="#aeaedc310dc7d74ef84aaf50101791716"
class="el">isLocalUrl</a> (const QUrl &amp;url)</td>
</tr>
<tr id="r_aa01c9952075c1ffd0e3ee77a3c91d33d"
class="memitem:aa01c9952075c1ffd0e3ee77a3c91d33d">
<td class="memItemLeft">QList&lt; QQuickItem * &gt; </td>
<td class="memItemRight"><a href="#aa01c9952075c1ffd0e3ee77a3c91d33d"
class="el">items</a> () const</td>
</tr>
<tr id="r_afb2f5d59dd9ab4489ca8011af3202843"
class="memitem:afb2f5d59dd9ab4489ca8011af3202843">
<td class="memItemLeft">QQuickItem * </td>
<td class="memItemRight"><a href="#afb2f5d59dd9ab4489ca8011af3202843"
class="el">lastLoadedItem</a> () const</td>
</tr>
<tr id="r_acb7dc7768dc5bfd245a9e4c1eb91d0e0"
class="memitem:acb7dc7768dc5bfd245a9e4c1eb91d0e0">
<td class="memItemLeft">QUrl </td>
<td class="memItemRight"><a href="#acb7dc7768dc5bfd245a9e4c1eb91d0e0"
class="el">lastLoadedUrl</a> () const</td>
</tr>
<tr id="r_a98ea854a97ca064c9382a0150f81f233"
class="memitem:a98ea854a97ca064c9382a0150f81f233">
<td class="memItemLeft">Q_INVOKABLE QQuickItem * </td>
<td class="memItemRight"><a href="#a98ea854a97ca064c9382a0150f81f233"
class="el">loadPage</a> (const QString &amp;url, QJSValue
callback=QJSValue())</td>
</tr>
<tr id="r_af9ffcf884bddc830b2a5114b93a937cc"
class="memitem:af9ffcf884bddc830b2a5114b93a937cc">
<td class="memItemLeft">Q_INVOKABLE QQuickItem * </td>
<td class="memItemRight"><a href="#af9ffcf884bddc830b2a5114b93a937cc"
class="el">loadPageWithProperties</a> (const QString &amp;url, const
QVariantMap &amp;properties, QJSValue callback=QJSValue())</td>
</tr>
<tr id="r_a1d731b2460faf56abf5313e24e2802d0"
class="memitem:a1d731b2460faf56abf5313e24e2802d0">
<td class="memItemLeft">Q_INVOKABLE QQuickItem * </td>
<td class="memItemRight"><a href="#a1d731b2460faf56abf5313e24e2802d0"
class="el">pageForUrl</a> (const QUrl &amp;url) const</td>
</tr>
<tr id="r_ad1db98cb23ef7b5070ec461f30a6d971"
class="memitem:ad1db98cb23ef7b5070ec461f30a6d971">
<td class="memItemLeft">Q_INVOKABLE QUrl </td>
<td class="memItemRight"><a href="#ad1db98cb23ef7b5070ec461f30a6d971"
class="el">resolvedUrl</a> (const QString &amp;file) const</td>
</tr>
<tr id="r_a787a5bbe7ef616597df64627563d8681"
class="memitem:a787a5bbe7ef616597df64627563d8681">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a787a5bbe7ef616597df64627563d8681"
class="el">setCachePages</a> (bool cache)</td>
</tr>
<tr id="r_aa0b447759a5ec0ff6681d89aa97f2182"
class="memitem:aa0b447759a5ec0ff6681d89aa97f2182">
<td class="memItemLeft">Q_INVOKABLE QUrl </td>
<td class="memItemRight"><a href="#aa0b447759a5ec0ff6681d89aa97f2182"
class="el">urlForPage</a> (QQuickItem *item) const</td>
</tr>
<tr id="r_abc3d0e3248dfaab1356c45f909644f20"
class="memitem:abc3d0e3248dfaab1356c45f909644f20">
<td class="memItemLeft">QList&lt; QUrl &gt; </td>
<td class="memItemRight"><a href="#abc3d0e3248dfaab1356c45f909644f20"
class="el">urls</a> () const</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

A pool of <a href="classPage.html" class="el"
title="A container for all the app pages.">Page</a> items.

\qmltype <a href="classPagePool.html" class="el"
title="A pool of Page items.">PagePool</a> \inqmlmodule org.kde.kirigami

Pages will be unique per url and the items will be kept around unless
explicitly deleted.

Instances are C++ owned and can be deleted only manually using
<a href="#ac3464d883e9d92d7376d20419a257375" class="el">deletePage()</a>.

Instance are unique per url: if you need 2 different instances for a
page url, you should instantiate them in the traditional way or use a
different <a href="classPagePool.html" class="el"
title="A pool of Page items.">PagePool</a> instance.

See also  
<a href="classPagePoolAction.html" class="el"
title="An action used to load Pages coming from a common PagePool in a PageRow or QtQuickControls2 StackView...">PagePoolAction</a>

Definition at line
<a href="pagepool_8h_source.html#l00029" class="el">29</a> of file
<a href="pagepool_8h_source.html" class="el">pagepool.h</a>.

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="ac6ca7fc100df05746bb64757ebdc3f2a"></span>

## <span class="permalink">[◆ ](#ac6ca7fc100df05746bb64757ebdc3f2a)</span>cachePages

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
<td class="memname">bool PagePool::cachePages</td>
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

\qmlproperty bool <a href="#ac6ca7fc100df05746bb64757ebdc3f2a"
class="el">PagePool::cachePages</a>

If `true` (default) the pages will be kept around, will have C++
ownership and only one instance per page will be created. If `false` the
pages will have Javascript ownership (thus deleted on pop by the page
stacks) and each call to loadPage will create a new page instance. When
cachePages is false, Components get cached nevertheless.

Definition at line
<a href="pagepool_8h_source.html#l00074" class="el">74</a> of file
<a href="pagepool_8h_source.html" class="el">pagepool.h</a>.

</div>

</div>

<span id="a46acfec37626673dd64f0ba5357a571d"></span>

## <span class="permalink">[◆ ](#a46acfec37626673dd64f0ba5357a571d)</span>items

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
<td class="memname">QList&lt;QQuickItem *&gt; PagePool::items</td>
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

\qmlproperty list\<Item\> <a href="#a46acfec37626673dd64f0ba5357a571d"
class="el">PagePool::items</a>

All items loaded/managed by the <a href="classPagePool.html" class="el"
title="A pool of Page items.">PagePool</a>.

Since  
5.84

Definition at line
<a href="pagepool_8h_source.html#l00055" class="el">55</a> of file
<a href="pagepool_8h_source.html" class="el">pagepool.h</a>.

</div>

</div>

<span id="a25a6b82a5e3751f0d8673fb9f5f788a8"></span>

## <span class="permalink">[◆ ](#a25a6b82a5e3751f0d8673fb9f5f788a8)</span>lastLoadedItem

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
<td class="memname">QQuickItem * PagePool::lastLoadedItem</td>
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

\qmlproperty Item <a href="#a25a6b82a5e3751f0d8673fb9f5f788a8"
class="el">PagePool::lastLoadedItem</a>

The last item that was loaded with loadPage.

Definition at line
<a href="pagepool_8h_source.html#l00047" class="el">47</a> of file
<a href="pagepool_8h_source.html" class="el">pagepool.h</a>.

</div>

</div>

<span id="ac81b7c4ff23b851a10b58bf3ae5b83a2"></span>

## <span class="permalink">[◆ ](#ac81b7c4ff23b851a10b58bf3ae5b83a2)</span>lastLoadedUrl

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
<td class="memname">QML_ELEMENTQUrl PagePool::lastLoadedUrl</td>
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

\qmlproperty url <a href="#ac81b7c4ff23b851a10b58bf3ae5b83a2"
class="el">PagePool::lastLoadedUrl</a>

The last url that was loaded with loadPage. Useful if you need to have a
"checked" state to buttons or list items that load the page when
clicked.

Definition at line
<a href="pagepool_8h_source.html#l00040" class="el">40</a> of file
<a href="pagepool_8h_source.html" class="el">pagepool.h</a>.

</div>

</div>

<span id="a738882641fb27ade939bf8b2ace2b2f2"></span>

## <span class="permalink">[◆ ](#a738882641fb27ade939bf8b2ace2b2f2)</span>urls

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
<td class="memname">QList&lt;QUrl&gt; PagePool::urls</td>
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

\qmlproperty list\<url\> <a href="#a738882641fb27ade939bf8b2ace2b2f2"
class="el">PagePool::urls</a>

All page URLs loaded/managed by the
<a href="classPagePool.html" class="el"
title="A pool of Page items.">PagePool</a>.

Since  
5.84

Definition at line
<a href="pagepool_8h_source.html#l00063" class="el">63</a> of file
<a href="pagepool_8h_source.html" class="el">pagepool.h</a>.

</div>

</div>

<span id="doc-constructors"></span>

## Constructor & Destructor Documentation

<span id="aecd7aa47a8a51e998b2aa274a0ffa561"></span>

## <span class="permalink">[◆ ](#aecd7aa47a8a51e998b2aa274a0ffa561)</span>PagePool()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| PagePool::PagePool | ( | QObject \* | <span class="paramname">*parent*</span><span class="paramdefsep"> = </span><span class="paramdefval">nullptr</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="pagepool_8cpp_source.html#l00017" class="el">17</a> of file
<a href="pagepool_8cpp_source.html" class="el">pagepool.cpp</a>.

</div>

</div>

<span id="acd86b22910e71f52c64d9e85d253565b"></span>

## <span class="permalink">[◆ ](#acd86b22910e71f52c64d9e85d253565b)</span>~PagePool()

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
<td class="memname">PagePool::~PagePool</td>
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
<a href="pagepool_8cpp_source.html#l00022" class="el">22</a> of file
<a href="pagepool_8cpp_source.html" class="el">pagepool.cpp</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a3076652931757ddae9d2d8407168c841"></span>

## <span class="permalink">[◆ ](#a3076652931757ddae9d2d8407168c841)</span>cachePages()

<div class="memitem">

<div class="memproto">

|                           |     |                                 |     |       |
|---------------------------|-----|---------------------------------|-----|-------|
| bool PagePool::cachePages | (   | <span class="paramname"></span> | )   | const |

</div>

<div class="memdoc">

Definition at line
<a href="pagepool_8cpp_source.html#l00073" class="el">73</a> of file
<a href="pagepool_8cpp_source.html" class="el">pagepool.cpp</a>.

</div>

</div>

<span id="a8043cd9bde3da0eabe0328f5b109d007"></span>

## <span class="permalink">[◆ ](#a8043cd9bde3da0eabe0328f5b109d007)</span>clear()

<div class="memitem">

<div class="memproto">

|                      |     |                                 |     |     |
|----------------------|-----|---------------------------------|-----|-----|
| void PagePool::clear | (   | <span class="paramname"></span> | )   |     |

</div>

<div class="memdoc">

\qmlmethod void <a href="#a8043cd9bde3da0eabe0328f5b109d007"
class="el">PagePool::clear()</a>

Deletes all pages managed by the pool.

Definition at line
<a href="pagepool_8cpp_source.html#l00280" class="el">280</a> of file
<a href="pagepool_8cpp_source.html" class="el">pagepool.cpp</a>.

</div>

</div>

<span id="a81f87060a2315e1a8702ee6b720dd7c1"></span>

## <span class="permalink">[◆ ](#a81f87060a2315e1a8702ee6b720dd7c1)</span>contains()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| bool PagePool::contains | ( | const QVariant & | <span class="paramname">*page*</span> | ) | const |

</div>

<div class="memdoc">

\qmlmethod bool PagePool::contains(variant page)

Return `true` if *page* is managed by the
<a href="classPagePool.html" class="el"
title="A pool of Page items.">PagePool</a>

Definition at line
<a href="pagepool_8cpp_source.html#l00227" class="el">227</a> of file
<a href="pagepool_8cpp_source.html" class="el">pagepool.cpp</a>.

</div>

</div>

<span id="ac3464d883e9d92d7376d20419a257375"></span>

## <span class="permalink">[◆ ](#ac3464d883e9d92d7376d20419a257375)</span>deletePage()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void PagePool::deletePage | ( | const QVariant & | <span class="paramname">*page*</span> | ) |  |

</div>

<div class="memdoc">

\qmlmethod void PagePool::deletePage(variant page)

Deletes *page* (only if is managed by the pool).

Definition at line
<a href="pagepool_8cpp_source.html#l00241" class="el">241</a> of file
<a href="pagepool_8cpp_source.html" class="el">pagepool.cpp</a>.

</div>

</div>

<span id="aeaedc310dc7d74ef84aaf50101791716"></span>

## <span class="permalink">[◆ ](#aeaedc310dc7d74ef84aaf50101791716)</span>isLocalUrl()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| bool PagePool::isLocalUrl | ( | const QUrl & | <span class="paramname">*url*</span> | ) |  |

</div>

<div class="memdoc">

\qmlmethod bool PagePool::isLocalUrl(url url)

Returns `true` if the url identifies a local resource (local file or a
file inside Qt's resource system).

`false` if the url points to a network location

Definition at line
<a href="pagepool_8cpp_source.html#l00212" class="el">212</a> of file
<a href="pagepool_8cpp_source.html" class="el">pagepool.cpp</a>.

</div>

</div>

<span id="aa01c9952075c1ffd0e3ee77a3c91d33d"></span>

## <span class="permalink">[◆ ](#aa01c9952075c1ffd0e3ee77a3c91d33d)</span>items()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QList\< QQuickItem \* \> PagePool::items | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="pagepool_8cpp_source.html#l00049" class="el">49</a> of file
<a href="pagepool_8cpp_source.html" class="el">pagepool.cpp</a>.

</div>

</div>

<span id="afb2f5d59dd9ab4489ca8011af3202843"></span>

## <span class="permalink">[◆ ](#afb2f5d59dd9ab4489ca8011af3202843)</span>lastLoadedItem()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QQuickItem \* PagePool::lastLoadedItem | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="pagepool_8cpp_source.html#l00044" class="el">44</a> of file
<a href="pagepool_8cpp_source.html" class="el">pagepool.cpp</a>.

</div>

</div>

<span id="acb7dc7768dc5bfd245a9e4c1eb91d0e0"></span>

## <span class="permalink">[◆ ](#acb7dc7768dc5bfd245a9e4c1eb91d0e0)</span>lastLoadedUrl()

<div class="memitem">

<div class="memproto">

|                              |     |                                 |     |       |
|------------------------------|-----|---------------------------------|-----|-------|
| QUrl PagePool::lastLoadedUrl | (   | <span class="paramname"></span> | )   | const |

</div>

<div class="memdoc">

Definition at line
<a href="pagepool_8cpp_source.html#l00039" class="el">39</a> of file
<a href="pagepool_8cpp_source.html" class="el">pagepool.cpp</a>.

</div>

</div>

<span id="a98ea854a97ca064c9382a0150f81f233"></span>

## <span class="permalink">[◆ ](#a98ea854a97ca064c9382a0150f81f233)</span>loadPage()

<div class="memitem">

<div class="memproto">

|  |  |  |  |
|----|----|----|----|
| QQuickItem \* PagePool::loadPage | ( | const QString & | <span class="paramname">*url*</span>, |
|  |  | QJSValue | <span class="paramname">*callback*</span><span class="paramdefsep"> = </span><span class="paramdefval">QJSValue()</span> ) |

</div>

<div class="memdoc">

\qmlmethod Item PagePool::loadPage(string url, var callback)

Returns the instance of the item defined in the QML file identified by
url, only one instance will be made per url if cachePAges is true. If
the url is remote (i.e. http) don't rely on the return value but us the
async callback instead.

*url* full url of the item: it can be a well formed Url, an absolute
path or a relative one to the path of the qml file the
<a href="classPagePool.html" class="el"
title="A pool of Page items.">PagePool</a> is instantiated from

*callback* If we are loading a remote url, we can't have the item
immediately but will be passed as a parameter to the provided callback.
Normally, don't set a callback, use it only in case of remote urls

Return the page instance that will have been created if necessary. If
the url is remote it will return null, as well will return null if the
callback has been provided

Definition at line
<a href="pagepool_8cpp_source.html#l00078" class="el">78</a> of file
<a href="pagepool_8cpp_source.html" class="el">pagepool.cpp</a>.

</div>

</div>

<span id="af9ffcf884bddc830b2a5114b93a937cc"></span>

## <span class="permalink">[◆ ](#af9ffcf884bddc830b2a5114b93a937cc)</span>loadPageWithProperties()

<div class="memitem">

<div class="memproto">

|  |  |  |  |
|----|----|----|----|
| QQuickItem \* PagePool::loadPageWithProperties | ( | const QString & | <span class="paramname">*url*</span>, |
|  |  | const QVariantMap & | <span class="paramname">*properties*</span>, |
|  |  | QJSValue | <span class="paramname">*callback*</span><span class="paramdefsep"> = </span><span class="paramdefval">QJSValue()</span> ) |

</div>

<div class="memdoc">

\qmlmethod Item PagePool::loadPageWithProperties(string url, variantMap
properties, var callback)

Definition at line
<a href="pagepool_8cpp_source.html#l00124" class="el">124</a> of file
<a href="pagepool_8cpp_source.html" class="el">pagepool.cpp</a>.

</div>

</div>

<span id="a1d731b2460faf56abf5313e24e2802d0"></span>

## <span class="permalink">[◆ ](#a1d731b2460faf56abf5313e24e2802d0)</span>pageForUrl()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| QQuickItem \* PagePool::pageForUrl | ( | const QUrl & | <span class="paramname">*url*</span> | ) | const |

</div>

<div class="memdoc">

\qmlmethod Item PagePool::pageForUrl(url url)

Returns the page associated with a given URL, nullptr if there is no
correspondence

Definition at line
<a href="pagepool_8cpp_source.html#l00222" class="el">222</a> of file
<a href="pagepool_8cpp_source.html" class="el">pagepool.cpp</a>.

</div>

</div>

<span id="ad1db98cb23ef7b5070ec461f30a6d971"></span>

## <span class="permalink">[◆ ](#ad1db98cb23ef7b5070ec461f30a6d971)</span>resolvedUrl()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| QUrl PagePool::resolvedUrl | ( | const QString & | <span class="paramname">*file*</span> | ) | const |

</div>

<div class="memdoc">

\qmlmethod url PagePool::resolvedUrl(string file)

Returns the full url from an absolute or relative path

Definition at line
<a href="pagepool_8cpp_source.html#l00200" class="el">200</a> of file
<a href="pagepool_8cpp_source.html" class="el">pagepool.cpp</a>.

</div>

</div>

<span id="a787a5bbe7ef616597df64627563d8681"></span>

## <span class="permalink">[◆ ](#a787a5bbe7ef616597df64627563d8681)</span>setCachePages()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void PagePool::setCachePages | ( | bool | <span class="paramname">*cache*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="pagepool_8cpp_source.html#l00059" class="el">59</a> of file
<a href="pagepool_8cpp_source.html" class="el">pagepool.cpp</a>.

</div>

</div>

<span id="aa0b447759a5ec0ff6681d89aa97f2182"></span>

## <span class="permalink">[◆ ](#aa0b447759a5ec0ff6681d89aa97f2182)</span>urlForPage()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| QUrl PagePool::urlForPage | ( | QQuickItem \* | <span class="paramname">*item*</span> | ) | const |

</div>

<div class="memdoc">

\qmlmethod url PagePool::urlForPage(Item item)

Returns the url of the page for the given instance, empty if there is no
correspondence

Definition at line
<a href="pagepool_8cpp_source.html#l00217" class="el">217</a> of file
<a href="pagepool_8cpp_source.html" class="el">pagepool.cpp</a>.

</div>

</div>

<span id="abc3d0e3248dfaab1356c45f909644f20"></span>

## <span class="permalink">[◆ ](#abc3d0e3248dfaab1356c45f909644f20)</span>urls()

<div class="memitem">

<div class="memproto">

|                                |     |                                 |     |       |
|--------------------------------|-----|---------------------------------|-----|-------|
| QList\< QUrl \> PagePool::urls | (   | <span class="paramname"></span> | )   | const |

</div>

<div class="memdoc">

Definition at line
<a href="pagepool_8cpp_source.html#l00054" class="el">54</a> of file
<a href="pagepool_8cpp_source.html" class="el">pagepool.cpp</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="pagepool_8h_source.html" class="el">pagepool.h</a>
- <a href="pagepool_8cpp_source.html" class="el">pagepool.cpp</a>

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
