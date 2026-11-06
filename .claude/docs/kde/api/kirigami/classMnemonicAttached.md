<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# MnemonicAttached

[Search for usage in
LXR](https://lxr.kde.org/ident?v=kf5-qt5&_i=MnemonicAttached)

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

MnemonicAttached Class Reference

</div>

</div>

</div>

<div class="contents">

`#include <`<a href="mnemonicattached_8h_source.html"
class="el"><code>mnemonicattached.h</code></a>`>`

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
<tr id="r_a8b1894946bedd3b1b51b46fbefc59b66"
class="memitem:a8b1894946bedd3b1b51b46fbefc59b66">
<td class="memItemLeft">enum  </td>
<td class="memItemRight"><a href="#a8b1894946bedd3b1b51b46fbefc59b66"
class="el">ControlType</a> {<br />
  <strong>ActionElement</strong> , <strong>DialogButton</strong> ,
<strong>MenuItem</strong> , <strong>FormLabel</strong> ,<br />
  <strong>SecondaryControl</strong><br />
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
<tr id="r_acf6608d84917311e79fc7d9d437afc0d"
class="memitem:acf6608d84917311e79fc7d9d437afc0d">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#acf6608d84917311e79fc7d9d437afc0d"
class="el">active</a></td>
</tr>
<tr id="r_ae2b6e3bf6139a2a26555357958a3aaac"
class="memitem:ae2b6e3bf6139a2a26555357958a3aaac">
<td class="memItemLeft"><a href="#a8b1894946bedd3b1b51b46fbefc59b66"
class="el">MnemonicAttached::ControlType</a> </td>
<td class="memItemRight"><a href="#ae2b6e3bf6139a2a26555357958a3aaac"
class="el">controlType</a></td>
</tr>
<tr id="r_a9926049d4e4d2b2da6321f01b4ec9e55"
class="memitem:a9926049d4e4d2b2da6321f01b4ec9e55">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a9926049d4e4d2b2da6321f01b4ec9e55"
class="el">enabled</a></td>
</tr>
<tr id="r_a7a18d6656a78578cab6f5d5e7b217a52"
class="memitem:a7a18d6656a78578cab6f5d5e7b217a52">
<td class="memItemLeft">QString </td>
<td class="memItemRight"><a href="#a7a18d6656a78578cab6f5d5e7b217a52"
class="el">label</a></td>
</tr>
<tr id="r_ae1120bb751bddc6165773ab1c17c8195"
class="memitem:ae1120bb751bddc6165773ab1c17c8195">
<td class="memItemLeft">QString </td>
<td class="memItemRight"><a href="#ae1120bb751bddc6165773ab1c17c8195"
class="el">mnemonicLabel</a></td>
</tr>
<tr id="r_ae2cb7da63164f56ce94f2afe2dd24406"
class="memitem:ae2cb7da63164f56ce94f2afe2dd24406">
<td class="memItemLeft">QString </td>
<td class="memItemRight"><a href="#ae2cb7da63164f56ce94f2afe2dd24406"
class="el">plainTextLabel</a></td>
</tr>
<tr id="r_a155d6b3af5b93c12eb58b1173c4f6c0f"
class="memitem:a155d6b3af5b93c12eb58b1173c4f6c0f">
<td class="memItemLeft">QString </td>
<td class="memItemRight"><a href="#a155d6b3af5b93c12eb58b1173c4f6c0f"
class="el">richTextLabel</a></td>
</tr>
<tr id="r_af269db885c8e96980af8b92b47ebcedd"
class="memitem:af269db885c8e96980af8b92b47ebcedd">
<td class="memItemLeft">QKeySequence </td>
<td class="memItemRight"><a href="#af269db885c8e96980af8b92b47ebcedd"
class="el">sequence</a></td>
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
<tr id="r_a3d702336e5c3ecbc306d7ed346506c4e"
class="memitem:a3d702336e5c3ecbc306d7ed346506c4e">
<td class="memItemLeft"><span
id="a3d702336e5c3ecbc306d7ed346506c4e"></span> void </td>
<td class="memItemRight"><strong>activeChanged</strong> ()</td>
</tr>
<tr id="r_a0d8e1214f9757143755c4398c4177f7c"
class="memitem:a0d8e1214f9757143755c4398c4177f7c">
<td class="memItemLeft"><span
id="a0d8e1214f9757143755c4398c4177f7c"></span> void </td>
<td class="memItemRight"><strong>controlTypeChanged</strong> ()</td>
</tr>
<tr id="r_aa0974c71158afd6b653616a2c834a7fa"
class="memitem:aa0974c71158afd6b653616a2c834a7fa">
<td class="memItemLeft"><span
id="aa0974c71158afd6b653616a2c834a7fa"></span> void </td>
<td class="memItemRight"><strong>enabledChanged</strong> ()</td>
</tr>
<tr id="r_ababc10115ae4cde1b77197805ee4f71e"
class="memitem:ababc10115ae4cde1b77197805ee4f71e">
<td class="memItemLeft"><span
id="ababc10115ae4cde1b77197805ee4f71e"></span> void </td>
<td class="memItemRight"><strong>labelChanged</strong> ()</td>
</tr>
<tr id="r_ac267bad84ca176da2c4c4ca28c219ba8"
class="memitem:ac267bad84ca176da2c4c4ca28c219ba8">
<td class="memItemLeft"><span
id="ac267bad84ca176da2c4c4ca28c219ba8"></span> void </td>
<td class="memItemRight"><strong>mnemonicLabelChanged</strong> ()</td>
</tr>
<tr id="r_a8fb93211825464b4e692c10d27d96217"
class="memitem:a8fb93211825464b4e692c10d27d96217">
<td class="memItemLeft"><span
id="a8fb93211825464b4e692c10d27d96217"></span> void </td>
<td class="memItemRight"><strong>plainTextLabelChanged</strong> ()</td>
</tr>
<tr id="r_a978d003085ff9f8340f5f93034e4993e"
class="memitem:a978d003085ff9f8340f5f93034e4993e">
<td class="memItemLeft"><span
id="a978d003085ff9f8340f5f93034e4993e"></span> void </td>
<td class="memItemRight"><strong>richTextLabelChanged</strong> ()</td>
</tr>
<tr id="r_aba286d57bbe121eecc2f9f551e43a365"
class="memitem:aba286d57bbe121eecc2f9f551e43a365">
<td class="memItemLeft"><span
id="aba286d57bbe121eecc2f9f551e43a365"></span> void </td>
<td class="memItemRight"><strong>sequenceChanged</strong> ()</td>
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
<tr id="r_a144effe172c352666446c917d26e5119"
class="memitem:a144effe172c352666446c917d26e5119">
<td class="memItemLeft"> </td>
<td class="memItemRight"><a href="#a144effe172c352666446c917d26e5119"
class="el">MnemonicAttached</a> (QObject *parent=nullptr)</td>
</tr>
<tr id="r_a216475b54989ee83f326b578841743d2"
class="memitem:a216475b54989ee83f326b578841743d2">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a216475b54989ee83f326b578841743d2"
class="el">active</a> () const</td>
</tr>
<tr id="r_adc7152b94678b6dbe3de4655c8af4b01"
class="memitem:adc7152b94678b6dbe3de4655c8af4b01">
<td class="memItemLeft"><a href="#a8b1894946bedd3b1b51b46fbefc59b66"
class="el">ControlType</a> </td>
<td class="memItemRight"><a href="#adc7152b94678b6dbe3de4655c8af4b01"
class="el">controlType</a> () const</td>
</tr>
<tr id="r_a6f420ad109cc3a13578bf253fa74aef8"
class="memitem:a6f420ad109cc3a13578bf253fa74aef8">
<td class="memItemLeft">bool </td>
<td class="memItemRight"><a href="#a6f420ad109cc3a13578bf253fa74aef8"
class="el">enabled</a> () const</td>
</tr>
<tr id="r_a6fe1bf7425f33d7d061e13c44c97182e"
class="memitem:a6fe1bf7425f33d7d061e13c44c97182e">
<td class="memItemLeft">QString </td>
<td class="memItemRight"><a href="#a6fe1bf7425f33d7d061e13c44c97182e"
class="el">label</a> () const</td>
</tr>
<tr id="r_ac685143a4945bdfd3f575861ebb4ffab"
class="memitem:ac685143a4945bdfd3f575861ebb4ffab">
<td class="memItemLeft">QString </td>
<td class="memItemRight"><a href="#ac685143a4945bdfd3f575861ebb4ffab"
class="el">mnemonicLabel</a> () const</td>
</tr>
<tr id="r_adfe72fe54eb7b33425b09e84cf77d31f"
class="memitem:adfe72fe54eb7b33425b09e84cf77d31f">
<td class="memItemLeft">QString </td>
<td class="memItemRight"><a href="#adfe72fe54eb7b33425b09e84cf77d31f"
class="el">plainTextLabel</a> () const</td>
</tr>
<tr id="r_af8fb24d6feb1dbb515fb971603f121a5"
class="memitem:af8fb24d6feb1dbb515fb971603f121a5">
<td class="memItemLeft">QString </td>
<td class="memItemRight"><a href="#af8fb24d6feb1dbb515fb971603f121a5"
class="el">richTextLabel</a> () const</td>
</tr>
<tr id="r_add12fdd39334e1589be46b6229e4fb0b"
class="memitem:add12fdd39334e1589be46b6229e4fb0b">
<td class="memItemLeft"><span
id="add12fdd39334e1589be46b6229e4fb0b"></span> QKeySequence </td>
<td class="memItemRight"><strong>sequence</strong> ()</td>
</tr>
<tr id="r_a69ca5a961fa324f3955fa290ba5ad09d"
class="memitem:a69ca5a961fa324f3955fa290ba5ad09d">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a69ca5a961fa324f3955fa290ba5ad09d"
class="el">setActive</a> (bool active)</td>
</tr>
<tr id="r_a9bbe1125509285c657e5e5acc747d096"
class="memitem:a9bbe1125509285c657e5e5acc747d096">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a9bbe1125509285c657e5e5acc747d096"
class="el">setControlType</a> (<a
href="#a8b1894946bedd3b1b51b46fbefc59b66"
class="el">MnemonicAttached::ControlType</a> controlType)</td>
</tr>
<tr id="r_a7c09cd5aaab0091c755d836dbb9ee42c"
class="memitem:a7c09cd5aaab0091c755d836dbb9ee42c">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a7c09cd5aaab0091c755d836dbb9ee42c"
class="el">setEnabled</a> (bool enabled)</td>
</tr>
<tr id="r_a0f0c71eacd8bd317b94c03f4e8d3c4a7"
class="memitem:a0f0c71eacd8bd317b94c03f4e8d3c4a7">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a0f0c71eacd8bd317b94c03f4e8d3c4a7"
class="el">setLabel</a> (const QString &amp;text)</td>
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
<tr id="r_afd9a996606a846523c5cde85b14291e7"
class="memitem:afd9a996606a846523c5cde85b14291e7">
<td class="memItemLeft">static <a href="classMnemonicAttached.html"
class="el">MnemonicAttached</a> * </td>
<td class="memItemRight"><a href="#afd9a996606a846523c5cde85b14291e7"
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
<tr id="r_a23aeafdad480ef756a7c3fb1f1aa9c36"
class="memitem:a23aeafdad480ef756a7c3fb1f1aa9c36">
<td class="memItemLeft">void </td>
<td class="memItemRight"><a href="#a23aeafdad480ef756a7c3fb1f1aa9c36"
class="el">updateSequence</a> ()</td>
</tr>
</tbody>
</table>

<span id="details"></span>

## Detailed Description

<div class="textblock">

An attached property used to calculate automated keyboard sequences to
trigger actions based upon their text.

\qmltype MnemonicData \inqmlmodule org.kde.kirigami.primitives

If an "&" mnemonic is used (such as "&Ok"), the system will attempt to
assign the desired letter giving it priority, otherwise a letter among
the ones in the label will be used if possible and not conflicting.

Different kinds of controls will have different priorities in assigning
the shortcut: for instance the "Ok/Cancel" buttons in a dialog will have
priority over fields of a <a href="classFormLayout.html" class="el"
title="The base class for Form layouts conforming to the Kirigami Human Interface Guidelines.">FormLayout</a>.

Usually the developer shouldn't use this directly as base components
already use this, but only when implementing a custom graphical Control.

Since  
2.3

Definition at line
<a href="mnemonicattached_8h_source.html#l00034" class="el">34</a> of
file <a href="mnemonicattached_8h_source.html"
class="el">mnemonicattached.h</a>.

</div>

<span id="doc-enum-members"></span>

## Member Enumeration Documentation

<span id="a8b1894946bedd3b1b51b46fbefc59b66"></span>

## <span class="permalink">[◆ ](#a8b1894946bedd3b1b51b46fbefc59b66)</span>ControlType

<div class="memitem">

<div class="memproto">

|                                                   |
|---------------------------------------------------|
| enum <a href="#a8b1894946bedd3b1b51b46fbefc59b66" 
 class="el">MnemonicAttached::ControlType</a>       |

</div>

<div class="memdoc">

\value ActionElement pushbuttons, checkboxes etc \value DialogButton
buttons for dialogs \value MenuItem Menu items \value FormLabel Buddy
label in a <a href="classFormLayout.html" class="el"
title="The base class for Form layouts conforming to the Kirigami Human Interface Guidelines.">FormLayout</a>
\value SecondaryControl Other controls that are considered not much
important and low priority for shortcuts

Definition at line
<a href="mnemonicattached_8h_source.html#l00115" class="el">115</a> of
file <a href="mnemonicattached_8h_source.html"
class="el">mnemonicattached.h</a>.

</div>

</div>

<span id="doc-property-members"></span>

## Property Documentation

<span id="acf6608d84917311e79fc7d9d437afc0d"></span>

## <span class="permalink">[◆ ](#acf6608d84917311e79fc7d9d437afc0d)</span>active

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
<td class="memname">bool MnemonicAttached::active</td>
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

\qmlattachedproperty bool MnemonicData::active

True when the user is pressing alt and the accelerators should be shown.

Since  
5.72

2.15

Definition at line
<a href="mnemonicattached_8h_source.html#l00105" class="el">105</a> of
file <a href="mnemonicattached_8h_source.html"
class="el">mnemonicattached.h</a>.

</div>

</div>

<span id="ae2b6e3bf6139a2a26555357958a3aaac"></span>

## <span class="permalink">[◆ ](#ae2b6e3bf6139a2a26555357958a3aaac)</span>controlType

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
<td class="memname"><a href="#a8b1894946bedd3b1b51b46fbefc59b66"
class="el">MnemonicAttached::ControlType</a>
MnemonicAttached::controlType</td>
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

\qmlattachedproperty enumeration MnemonicData::controlType

The type of control this mnemonic is attached: different types of
controls have different importance and priority for shortcut assignment.

\qmlenumeratorsfrom <a href="#a8b1894946bedd3b1b51b46fbefc59b66"
class="el">MnemonicAttached::ControlType</a>

Definition at line
<a href="mnemonicattached_8h_source.html#l00088" class="el">88</a> of
file <a href="mnemonicattached_8h_source.html"
class="el">mnemonicattached.h</a>.

</div>

</div>

<span id="a9926049d4e4d2b2da6321f01b4ec9e55"></span>

## <span class="permalink">[◆ ](#a9926049d4e4d2b2da6321f01b4ec9e55)</span>enabled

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
<td class="memname">bool MnemonicAttached::enabled</td>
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

\qmlattachedproperty bool MnemonicData::enabled

Only if true this mnemonic will be considered for the global assignment.

default: true

Definition at line
<a href="mnemonicattached_8h_source.html#l00079" class="el">79</a> of
file <a href="mnemonicattached_8h_source.html"
class="el">mnemonicattached.h</a>.

</div>

</div>

<span id="a7a18d6656a78578cab6f5d5e7b217a52"></span>

## <span class="permalink">[◆ ](#a7a18d6656a78578cab6f5d5e7b217a52)</span>label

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
<td class="memname">QString MnemonicAttached::label</td>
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

\qmlattachedproperty string MnemonicData::label

The label of the control we want to compute a mnemonic for, instance
"Label:" or "&Ok"

Definition at line
<a href="mnemonicattached_8h_source.html#l00047" class="el">47</a> of
file <a href="mnemonicattached_8h_source.html"
class="el">mnemonicattached.h</a>.

</div>

</div>

<span id="ae1120bb751bddc6165773ab1c17c8195"></span>

## <span class="permalink">[◆ ](#ae1120bb751bddc6165773ab1c17c8195)</span>mnemonicLabel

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
<td class="memname">QString MnemonicAttached::mnemonicLabel</td>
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

\qmlattachedproperty string MnemonicData::mnemonicLabel

The label with an "&" mnemonic in the place which will have the shortcut
assigned, regardless of whether the & was assigned by the user or
automatically generated.

Definition at line
<a href="mnemonicattached_8h_source.html#l00063" class="el">63</a> of
file <a href="mnemonicattached_8h_source.html"
class="el">mnemonicattached.h</a>.

</div>

</div>

<span id="ae2cb7da63164f56ce94f2afe2dd24406"></span>

## <span class="permalink">[◆ ](#ae2cb7da63164f56ce94f2afe2dd24406)</span>plainTextLabel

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
<td class="memname">QString MnemonicAttached::plainTextLabel</td>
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

\qmlattachedproperty string MnemonicData::plainTextLabel

The label in plain text with no markup nor & markers.

Definition at line
<a href="mnemonicattached_8h_source.html#l00070" class="el">70</a> of
file <a href="mnemonicattached_8h_source.html"
class="el">mnemonicattached.h</a>.

</div>

</div>

<span id="a155d6b3af5b93c12eb58b1173c4f6c0f"></span>

## <span class="permalink">[◆ ](#a155d6b3af5b93c12eb58b1173c4f6c0f)</span>richTextLabel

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
<td class="memname">QString MnemonicAttached::richTextLabel</td>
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

\qmlattachedproperty string MnemonicData::richTextLabel

The user-visible final label, which will have the shortcut letter
underlined, such as "\<u\>O\</u\>k".

Definition at line
<a href="mnemonicattached_8h_source.html#l00055" class="el">55</a> of
file <a href="mnemonicattached_8h_source.html"
class="el">mnemonicattached.h</a>.

</div>

</div>

<span id="af269db885c8e96980af8b92b47ebcedd"></span>

## <span class="permalink">[◆ ](#af269db885c8e96980af8b92b47ebcedd)</span>sequence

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
<td class="memname">QKeySequence MnemonicAttached::sequence</td>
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

\qmlattachedproperty keysequence MnemonicData::sequence

The final key sequence assigned, if any: it will be Alt+alphanumeric
char.

Definition at line
<a href="mnemonicattached_8h_source.html#l00095" class="el">95</a> of
file <a href="mnemonicattached_8h_source.html"
class="el">mnemonicattached.h</a>.

</div>

</div>

<span id="doc-constructors"></span>

## Constructor & Destructor Documentation

<span id="a144effe172c352666446c917d26e5119"></span>

## <span class="permalink">[◆ ](#a144effe172c352666446c917d26e5119)</span>MnemonicAttached()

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
<td class="memname">MnemonicAttached::MnemonicAttached</td>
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
<a href="mnemonicattached_8cpp_source.html#l00158" class="el">158</a> of
file <a href="mnemonicattached_8cpp_source.html"
class="el">mnemonicattached.cpp</a>.

</div>

</div>

<span id="a30ef19fe12fe1b8d8692ed608bf1a99f"></span>

## <span class="permalink">[◆ ](#a30ef19fe12fe1b8d8692ed608bf1a99f)</span>~MnemonicAttached()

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
<td class="memname">MnemonicAttached::~MnemonicAttached</td>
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
<a href="mnemonicattached_8cpp_source.html#l00165" class="el">165</a> of
file <a href="mnemonicattached_8cpp_source.html"
class="el">mnemonicattached.cpp</a>.

</div>

</div>

<span id="doc-func-members"></span>

## Member Function Documentation

<span id="a216475b54989ee83f326b578841743d2"></span>

## <span class="permalink">[◆ ](#a216475b54989ee83f326b578841743d2)</span>active()

<div class="memitem">

<div class="memproto">

|                               |     |                                 |     |       |
|-------------------------------|-----|---------------------------------|-----|-------|
| bool MnemonicAttached::active | (   | <span class="paramname"></span> | )   | const |

</div>

<div class="memdoc">

Definition at line
<a href="mnemonicattached_8cpp_source.html#l00466" class="el">466</a> of
file <a href="mnemonicattached_8cpp_source.html"
class="el">mnemonicattached.cpp</a>.

</div>

</div>

<span id="adc7152b94678b6dbe3de4655c8af4b01"></span>

## <span class="permalink">[◆ ](#adc7152b94678b6dbe3de4655c8af4b01)</span>controlType()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| <a href="#a8b1894946bedd3b1b51b46fbefc59b66"
class="el">MnemonicAttached::ControlType</a> MnemonicAttached::controlType | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="mnemonicattached_8cpp_source.html#l00456" class="el">456</a> of
file <a href="mnemonicattached_8cpp_source.html"
class="el">mnemonicattached.cpp</a>.

</div>

</div>

<span id="a6f420ad109cc3a13578bf253fa74aef8"></span>

## <span class="permalink">[◆ ](#a6f420ad109cc3a13578bf253fa74aef8)</span>enabled()

<div class="memitem">

<div class="memproto">

|                                |     |                                 |     |       |
|--------------------------------|-----|---------------------------------|-----|-------|
| bool MnemonicAttached::enabled | (   | <span class="paramname"></span> | )   | const |

</div>

<div class="memdoc">

Definition at line
<a href="mnemonicattached_8cpp_source.html#l00417" class="el">417</a> of
file <a href="mnemonicattached_8cpp_source.html"
class="el">mnemonicattached.cpp</a>.

</div>

</div>

<span id="a6fe1bf7425f33d7d061e13c44c97182e"></span>

## <span class="permalink">[◆ ](#a6fe1bf7425f33d7d061e13c44c97182e)</span>label()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QString MnemonicAttached::label | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="mnemonicattached_8cpp_source.html#l00401" class="el">401</a> of
file <a href="mnemonicattached_8cpp_source.html"
class="el">mnemonicattached.cpp</a>.

</div>

</div>

<span id="ac685143a4945bdfd3f575861ebb4ffab"></span>

## <span class="permalink">[◆ ](#ac685143a4945bdfd3f575861ebb4ffab)</span>mnemonicLabel()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QString MnemonicAttached::mnemonicLabel | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="mnemonicattached_8cpp_source.html#l00391" class="el">391</a> of
file <a href="mnemonicattached_8cpp_source.html"
class="el">mnemonicattached.cpp</a>.

</div>

</div>

<span id="adfe72fe54eb7b33425b09e84cf77d31f"></span>

## <span class="permalink">[◆ ](#adfe72fe54eb7b33425b09e84cf77d31f)</span>plainTextLabel()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QString MnemonicAttached::plainTextLabel | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="mnemonicattached_8cpp_source.html#l00396" class="el">396</a> of
file <a href="mnemonicattached_8cpp_source.html"
class="el">mnemonicattached.cpp</a>.

</div>

</div>

<span id="afd9a996606a846523c5cde85b14291e7"></span>

## <span class="permalink">[◆ ](#afd9a996606a846523c5cde85b14291e7)</span>qmlAttachedProperties()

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
<td class="memname"><a href="classMnemonicAttached.html"
class="el">MnemonicAttached</a> *
MnemonicAttached::qmlAttachedProperties</td>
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
<a href="mnemonicattached_8cpp_source.html#l00471" class="el">471</a> of
file <a href="mnemonicattached_8cpp_source.html"
class="el">mnemonicattached.cpp</a>.

</div>

</div>

<span id="af8fb24d6feb1dbb515fb971603f121a5"></span>

## <span class="permalink">[◆ ](#af8fb24d6feb1dbb515fb971603f121a5)</span>richTextLabel()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |
|----|----|----|----|----|
| QString MnemonicAttached::richTextLabel | ( | <span class="paramname"></span> | ) | const |

</div>

<div class="memdoc">

Definition at line
<a href="mnemonicattached_8cpp_source.html#l00382" class="el">382</a> of
file <a href="mnemonicattached_8cpp_source.html"
class="el">mnemonicattached.cpp</a>.

</div>

</div>

<span id="a69ca5a961fa324f3955fa290ba5ad09d"></span>

## <span class="permalink">[◆ ](#a69ca5a961fa324f3955fa290ba5ad09d)</span>setActive()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void MnemonicAttached::setActive | ( | bool | <span class="paramname">*active*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="mnemonicattached_8cpp_source.html#l00476" class="el">476</a> of
file <a href="mnemonicattached_8cpp_source.html"
class="el">mnemonicattached.cpp</a>.

</div>

</div>

<span id="a9bbe1125509285c657e5e5acc747d096"></span>

## <span class="permalink">[◆ ](#a9bbe1125509285c657e5e5acc747d096)</span>setControlType()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void MnemonicAttached::setControlType | ( | <a href="#a8b1894946bedd3b1b51b46fbefc59b66"
class="el">MnemonicAttached::ControlType</a> | <span class="paramname">*controlType*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="mnemonicattached_8cpp_source.html#l00422" class="el">422</a> of
file <a href="mnemonicattached_8cpp_source.html"
class="el">mnemonicattached.cpp</a>.

</div>

</div>

<span id="a7c09cd5aaab0091c755d836dbb9ee42c"></span>

## <span class="permalink">[◆ ](#a7c09cd5aaab0091c755d836dbb9ee42c)</span>setEnabled()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void MnemonicAttached::setEnabled | ( | bool | <span class="paramname">*enabled*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="mnemonicattached_8cpp_source.html#l00406" class="el">406</a> of
file <a href="mnemonicattached_8cpp_source.html"
class="el">mnemonicattached.cpp</a>.

</div>

</div>

<span id="a0f0c71eacd8bd317b94c03f4e8d3c4a7"></span>

## <span class="permalink">[◆ ](#a0f0c71eacd8bd317b94c03f4e8d3c4a7)</span>setLabel()

<div class="memitem">

<div class="memproto">

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| void MnemonicAttached::setLabel | ( | const QString & | <span class="paramname">*text*</span> | ) |  |

</div>

<div class="memdoc">

Definition at line
<a href="mnemonicattached_8cpp_source.html#l00370" class="el">370</a> of
file <a href="mnemonicattached_8cpp_source.html"
class="el">mnemonicattached.cpp</a>.

</div>

</div>

<span id="a23aeafdad480ef756a7c3fb1f1aa9c36"></span>

## <span class="permalink">[◆ ](#a23aeafdad480ef756a7c3fb1f1aa9c36)</span>updateSequence()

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
<td class="memname">void MnemonicAttached::updateSequence</td>
<td>(</td>
<td class="paramname"><span class="paramname"><em></em></span></td>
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
<a href="mnemonicattached_8cpp_source.html#l00288" class="el">288</a> of
file <a href="mnemonicattached_8cpp_source.html"
class="el">mnemonicattached.cpp</a>.

</div>

</div>

------------------------------------------------------------------------

The documentation for this class was generated from the following files:

- <a href="mnemonicattached_8h_source.html"
  class="el">mnemonicattached.h</a>
- <a href="mnemonicattached_8cpp_source.html"
  class="el">mnemonicattached.cpp</a>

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
