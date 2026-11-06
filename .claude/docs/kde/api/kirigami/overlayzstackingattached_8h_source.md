<div class="col-12 col-md-9 col-xl-8 pl-md-5" role="main">

1.  [KDE API Reference](../../index.html)
2.  [Kirigami2](index.html)

<div class="td-content">

# Kirigami2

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

overlayzstackingattached.h

</div>

</div>

</div>

<div class="contents">

<div class="fragment">

<div class="line">

<span id="l00001"></span><span class="lineno">
1</span><span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00002"></span><span class="lineno">
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2023 ivan
tkachenko \<me@ratijas.tk\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="comment"> \* SPDX-License-Identifier:
LGPL-2.0-or-later</span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno">
5</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00006"></span><span class="lineno"> 6</span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno">
7</span><span class="preprocessor">\#ifndef
OVERLAYZSTACKINGATTACHED_H</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#define
OVERLAYZSTACKINGATTACHED_H</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QObject\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<QQmlEngine\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="preprocessor">\#include
\<qqmlregistration.h\></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="keyword">class </span>QQuickItem;

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \* \qmltype OverlayZStacking</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \* \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> \* \brief An attached property that
manages z-index for stacking overlays relative to each other.</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> \* When a popup is about to show,
OverlayZStacking object kicks in, searches for the</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \* next nearest popup in the QtQuick
hierarchy of items, and sets its z value to the</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> \* biggest of two: current stacking
value for its layer, or parent's z index + 1.</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> \* This way OverlayZStacking algorithm
ensures that a popup is always stacked higher</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> \* than its logical parent popup, but
also no lower than its siblings on the same</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> \* logical layer.</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> \* \code</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> \* import QtQuick.Controls as
QQC2</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> \* import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> \* QQC2.Popup {</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> \* Kirigami.OverlayZStacking.layer:
Kirigami.OverlayZStacking.ToolTip</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> \* z: Kirigami.OverlayZStacking.z</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> \* \endcode</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> \* \since 6.0</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00043" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00043"></span><span class="lineno">
<a href="classOverlayZStackingAttached.html" class="line">43</a></span><span class="keyword">class
</span>OverlayZStackingAttached : <span class="keyword">public</span>
QObject

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>{

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> Q_OBJECT

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span> QML_ELEMENT

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
QML_NAMED_ELEMENT(OverlayZStacking)

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>
QML_UNCREATABLE(<span class="stringliteral">"Cannot create objects of
type OverlayZStacking, use it as an attached property"</span>)

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>
QML_ATTACHED(OverlayZStackingAttached)<span class="comment"></span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> \* \qmlattachedproperty real
OverlayZStacking::z</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> \* An optimal z-index that attachee
popup should bind to.</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> <a
href="classOverlayZStackingAttached.html#a4f399c3e91806d25a636ff64e1678226"
class="line">55</a></span> Q_PROPERTY(qreal <a
href="classOverlayZStackingAttached.html#a4f399c3e91806d25a636ff64e1678226"
class="code hl_property">z</a> READ <a
href="classOverlayZStackingAttached.html#a4f399c3e91806d25a636ff64e1678226"
class="code hl_property">z</a> NOTIFY zChanged FINAL)

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> \* \qmlattachedproperty enumeration
OverlayZStacking::layer</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> \* \qmlenumeratorsfrom
OverlayZStackingAttached::Layer</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> \* The logical stacking layer of
attachee popup, akin to window manager's layers.</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> <a
href="classOverlayZStackingAttached.html#afc11ca1c7d23827a67ca052ffed2045e"
class="line">64</a></span> Q_PROPERTY(<a
href="classOverlayZStackingAttached.html#a3ff7d149e472e25d8da8b4cac9fb276d"
class="code hl_enumeration">Layer</a> <a
href="classOverlayZStackingAttached.html#afc11ca1c7d23827a67ca052ffed2045e"
class="code hl_property">layer</a> READ <a
href="classOverlayZStackingAttached.html#afc11ca1c7d23827a67ca052ffed2045e"
class="code hl_property">layer</a> WRITE setLayer NOTIFY layerChanged
FINAL)

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span>public:<span class="comment"></span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> \* \value DefaultLowest</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> \* \value Drawer</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> \* \value FullScreen</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> \* \value Dialog</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> \* \value Menu</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \* \value Notification</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> \* \value ToolTip</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00076" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00076"></span><span class="lineno"> <a
href="classOverlayZStackingAttached.html#a3ff7d149e472e25d8da8b4cac9fb276d"
class="line">76</a></span> enum <a
href="classOverlayZStackingAttached.html#a3ff7d149e472e25d8da8b4cac9fb276d"
class="code hl_enumeration">Layer</a> {

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> DefaultLowest =
0,

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> Drawer,

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> FullScreen,

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> Dialog,

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> Menu,

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span> Notification,

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span> ToolTip,

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span> };

</div>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span> Q_ENUM(Layer)

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>
<span class="keyword">explicit</span>
<a href="classOverlayZStackingAttached.html"
class="code hl_class">OverlayZStackingAttached</a>(QObject \*parent =
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
<a href="classOverlayZStackingAttached.html"
class="code hl_class">~OverlayZStackingAttached</a>()
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> qreal <a
href="classOverlayZStackingAttached.html#a4f399c3e91806d25a636ff64e1678226"
class="code hl_property">z</a>() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> Layer <a
href="classOverlayZStackingAttached.html#afc11ca1c7d23827a67ca052ffed2045e"
class="code hl_property">layer</a>() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>
<span class="keywordtype">void</span> setLayer(Layer <a
href="classOverlayZStackingAttached.html#afc11ca1c7d23827a67ca052ffed2045e"
class="code hl_property">layer</a>);

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>
<span class="comment">// QML attached property</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>
<span class="keyword">static</span>
<a href="classOverlayZStackingAttached.html"
class="code hl_class">OverlayZStackingAttached</a>
\*qmlAttachedProperties(QObject
\*<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>Q_SIGNALS:

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>
<span class="keywordtype">void</span> zChanged();

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>
<span class="keywordtype">void</span> layerChanged();

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="keyword">private</span> Q_SLOTS:

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>
<span class="comment">// Popup shall not change z index while being
open, so if changes arrive, we defer it until closed.</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
<span class="keywordtype">void</span> enqueueSignal();

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
<span class="keywordtype">void</span> dispatchPendingSignal();

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
<span class="keywordtype">void</span> updateParentPopup();

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="keyword">private</span>:

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>
<span class="keywordtype">void</span> updateParentPopupSilent();

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>
<span class="keywordtype">void</span> setParentPopup(QObject \*popup);

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span> qreal
parentPopupZ() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
<span class="keyword">static</span>
<span class="keywordtype">bool</span>
isVisible(<span class="keyword">const</span> QObject \*popup);

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
<span class="keyword">static</span>
<span class="keywordtype">bool</span>
isPopup(<span class="keyword">const</span> QObject
\*<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>
<span class="keyword">static</span> QObject
\*findParentPopup(<span class="keyword">const</span> QObject \*popup);

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>
<span class="keyword">static</span> QQuickItem
\*findParentPopupItem(<span class="keyword">const</span> QObject
\*popup);

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>
<span class="keyword">static</span> Layer
defaultLayerForPopupType(<span class="keyword">const</span> QObject
\*popup);

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>
<span class="keyword">static</span> qreal defaultZForLayer(Layer <a
href="classOverlayZStackingAttached.html#afc11ca1c7d23827a67ca052ffed2045e"
class="code hl_property">layer</a>);

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span> Layer m_layer
= Layer::DefaultLowest;

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>
QPointer\<QObject\> m_parentPopup;

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>
<span class="keywordtype">bool</span> m_pending;

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>};

</div>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span>QML_DECLARE_TYPEINFO(<a href="classOverlayZStackingAttached.html"
class="code hl_class">OverlayZStackingAttached</a>,
QML_HAS_ATTACHED_PROPERTIES)

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="preprocessor">\#endif
</span><span class="comment">// OVERLAYZSTACKINGATTACHED_H</span>

</div>

<div id="aclassOverlayZStackingAttached_html" class="ttc">

<div class="ttname">

[OverlayZStackingAttached](classOverlayZStackingAttached.html)

</div>

<div class="ttdoc">

An attached property that manages z-index for stacking overlays relative
to each other.

</div>

<div class="ttdef">

**Definition** [overlayzstackingattached.h:44](#l00043)

</div>

</div>

<div id="aclassOverlayZStackingAttached_html_a3ff7d149e472e25d8da8b4cac9fb276d"
class="ttc">

<div class="ttname">

[OverlayZStackingAttached::Layer](classOverlayZStackingAttached.html#a3ff7d149e472e25d8da8b4cac9fb276d)

</div>

<div class="ttdeci">

Layer

</div>

<div class="ttdef">

**Definition** [overlayzstackingattached.h:76](#l00076)

</div>

</div>

<div id="aclassOverlayZStackingAttached_html_a4f399c3e91806d25a636ff64e1678226"
class="ttc">

<div class="ttname">

[OverlayZStackingAttached::z](classOverlayZStackingAttached.html#a4f399c3e91806d25a636ff64e1678226)

</div>

<div class="ttdeci">

QML_ELEMENTqreal z

</div>

<div class="ttdef">

**Definition** [overlayzstackingattached.h:55](#l00055)

</div>

</div>

<div id="aclassOverlayZStackingAttached_html_afc11ca1c7d23827a67ca052ffed2045e"
class="ttc">

<div class="ttname">

[OverlayZStackingAttached::layer](classOverlayZStackingAttached.html#afc11ca1c7d23827a67ca052ffed2045e)

</div>

<div class="ttdeci">

Layer layer

</div>

<div class="ttdef">

**Definition** [overlayzstackingattached.h:64](#l00064)

</div>

</div>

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
