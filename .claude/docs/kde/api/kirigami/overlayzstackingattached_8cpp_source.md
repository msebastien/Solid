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

overlayzstackingattached.cpp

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
7</span><span class="preprocessor">\#include
"overlayzstackingattached.h"</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include "loggingcategory.h"</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<QQuickItem\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span>OverlayZStackingAttached::OverlayZStackingAttached(QObject
\*parent)

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span> :
QObject(parent)

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span> ,
m_layer(defaultLayerForPopupType(parent))

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span> ,
m_parentPopup(nullptr)

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span> ,
m_pending(false)

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>{

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>
Q_ASSERT(parent);

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>
<span class="keywordflow">if</span> (!isPopup(parent)) {

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>
qCWarning(KirigamiLog) \<\<
<span class="stringliteral">"OverlayZStacking must be attached to a
Popup"</span>;

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span> }

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> connect(parent,
SIGNAL(parentChanged()), <span class="keyword">this</span>,
SLOT(updateParentPopup()));

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> connect(parent,
SIGNAL(closed()), <span class="keyword">this</span>,
SLOT(dispatchPendingSignal()));

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>
<span class="comment">// Note: aboutToShow is too late, as QQuickPopup
has already created modal</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>
<span class="comment">// dimmer based off current z index.</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>}

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span>OverlayZStackingAttached::~OverlayZStackingAttached()

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>{

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>}

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>qreal <a
href="classOverlayZStackingAttached.html#a4f399c3e91806d25a636ff64e1678226"
class="code hl_property">OverlayZStackingAttached::z</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>
<span class="keywordflow">if</span> (!m_parentPopup) {

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
<span class="keyword">const_cast\<</span>OverlayZStackingAttached
\*<span class="keyword">\></span>(<span class="keyword">this</span>)-\>updateParentPopupSilent();

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> }

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span> qreal layerZ =
defaultZForLayer(m_layer);

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> qreal parentZ =
parentPopupZ() + 1;

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
<span class="keywordflow">return</span> std::max(layerZ, parentZ);

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>}

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span><a
href="classOverlayZStackingAttached.html#a3ff7d149e472e25d8da8b4cac9fb276d"
class="code hl_enumeration">OverlayZStackingAttached::Layer</a> <a
href="classOverlayZStackingAttached.html#afc11ca1c7d23827a67ca052ffed2045e"
class="code hl_property">OverlayZStackingAttached::layer</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>
<span class="keywordflow">return</span> m_layer;

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>}

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="keywordtype">void</span>
OverlayZStackingAttached::setLayer(Layer layer)

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>{

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>
<span class="keywordflow">if</span> (m_layer == <a
href="classOverlayZStackingAttached.html#afc11ca1c7d23827a67ca052ffed2045e"
class="code hl_property">layer</a>) {

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> }

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> m_layer = <a
href="classOverlayZStackingAttached.html#afc11ca1c7d23827a67ca052ffed2045e"
class="code hl_property">layer</a>;

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> Q_EMIT
layerChanged();

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>
enqueueSignal();

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>}

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><a href="classOverlayZStackingAttached.html"
class="code hl_class">OverlayZStackingAttached</a>
\*OverlayZStackingAttached::qmlAttachedProperties(QObject
\*<span class="keywordtype">object</span>)

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>{

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>
<span class="keywordflow">return</span> <span class="keyword">new</span>
OverlayZStackingAttached(<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>}

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="keywordtype">void</span>
OverlayZStackingAttached::enqueueSignal()

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>{

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>
<span class="keywordflow">if</span> (isVisible(parent())) {

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> m_pending =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> Q_EMIT
zChanged();

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span> }

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>}

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="keywordtype">void</span>
OverlayZStackingAttached::dispatchPendingSignal()

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>{

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>
<span class="keywordflow">if</span> (m_pending) {

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> m_pending =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> Q_EMIT
zChanged();

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span> }

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>}

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="keywordtype">void</span>
OverlayZStackingAttached::updateParentPopup()

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>{

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>
<span class="keyword">const</span> qreal oldZ = parentPopupZ();

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>
updateParentPopupSilent();

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>
<span class="keywordflow">if</span> (oldZ != parentPopupZ()) {

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>
enqueueSignal();

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> }

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>}

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="keywordtype">void</span>
OverlayZStackingAttached::updateParentPopupSilent()

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>{

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>
<span class="keyword">auto</span> popup = findParentPopup(parent());

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>
setParentPopup(popup);

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>}

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="keywordtype">void</span>
OverlayZStackingAttached::setParentPopup(QObject \*parentPopup)

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>{

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
<span class="keywordflow">if</span> (m_parentPopup == parentPopup) {

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span> }

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
<span class="keywordflow">if</span> (m_parentPopup) {

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
disconnect(m_parentPopup.data(), SIGNAL(zChanged()),
<span class="keyword">this</span>, SLOT(enqueueSignal()));

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span> }

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>
<span class="comment">// Ideally, we would also connect to all the
parent items' parentChanged() on the way to parent popup.</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span> m_parentPopup
= parentPopup;

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>
<span class="keywordflow">if</span> (m_parentPopup) {

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>
connect(m_parentPopup.data(), SIGNAL(zChanged()),
<span class="keyword">this</span>, SLOT(enqueueSignal()));

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span> }

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>}

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>qreal
OverlayZStackingAttached::parentPopupZ()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>
<span class="keywordflow">if</span> (m_parentPopup) {

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>
<span class="keywordflow">return</span>
m_parentPopup-\>property(<span class="stringliteral">"z"</span>).toReal();

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span> }

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>
<span class="keywordflow">return</span> -1;

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>}

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><span class="keywordtype">bool</span>
OverlayZStackingAttached::isVisible(<span class="keyword">const</span>
QObject \*popup)

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>{

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>
<span class="keywordflow">if</span> (!isPopup(popup)) {

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span> }

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>
<span class="keywordflow">return</span>
popup-\>property(<span class="stringliteral">"visible"</span>).toBool();

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>}

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="keywordtype">bool</span>
OverlayZStackingAttached::isPopup(<span class="keyword">const</span>
QObject \*<span class="keywordtype">object</span>)

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>{

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>
<span class="keywordflow">return</span>
<span class="keywordtype">object</span> &&
<span class="keywordtype">object</span>-\>inherits(<span class="stringliteral">"QQuickPopup"</span>);

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>}

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>QObject
\*OverlayZStackingAttached::findParentPopup(<span class="keyword">const</span>
QObject \*popup)

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>{

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>
<span class="keyword">auto</span> item = findParentPopupItem(popup);

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span>
<span class="keywordflow">if</span> (!item) {

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span> }

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>
<span class="keyword">auto</span> parentPopup = item-\>parent();

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span>
<span class="keywordflow">if</span> (!isPopup(popup)) {

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span> }

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>
<span class="keywordflow">return</span> parentPopup;

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>}

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>QQuickItem
\*OverlayZStackingAttached::findParentPopupItem(<span class="keyword">const</span>
QObject \*popup)

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>{

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>
<span class="keywordflow">if</span> (!isPopup(popup)) {

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span> }

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span> QQuickItem
\*parentItem =
popup-\>property(<span class="stringliteral">"parent"</span>).value\<QQuickItem
\*\>();

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span>
<span class="keywordflow">if</span> (!parentItem) {

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span> }

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span>

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span> QQuickItem
\*item = parentItem;

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>
<span class="keywordflow">do</span> {

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>
<span class="keywordflow">if</span> (item &&
item-\>inherits(<span class="stringliteral">"QQuickPopupItem"</span>)) {

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>
<span class="keywordflow">return</span> item;

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span> }

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span> item =
item-\>parentItem();

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span> }
<span class="keywordflow">while</span> (item);

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span>}

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span><a
href="classOverlayZStackingAttached.html#a3ff7d149e472e25d8da8b4cac9fb276d"
class="code hl_enumeration">OverlayZStackingAttached::Layer</a>
OverlayZStackingAttached::defaultLayerForPopupType(<span class="keyword">const</span>
QObject \*popup)

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span>{

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span>
<span class="keywordflow">if</span> (popup) {

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span>
<span class="keywordflow">if</span>
(popup-\>inherits(<span class="stringliteral">"QQuickDialog"</span>)) {

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>
<span class="keywordflow">return</span> Layer::Dialog;

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span>
(popup-\>inherits(<span class="stringliteral">"QQuickDrawer"</span>)) {

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>
<span class="keywordflow">return</span> Layer::Drawer;

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span>
(popup-\>inherits(<span class="stringliteral">"QQuickMenu"</span>)) {

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span>
<span class="keywordflow">return</span> Layer::Menu;

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span>
(popup-\>inherits(<span class="stringliteral">"QQuickToolTip"</span>)) {

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span>
<span class="keywordflow">return</span> Layer::ToolTip;

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span> }

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span> }

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span>
<span class="keywordflow">return</span> DefaultLowest;

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span>}

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span>qreal
OverlayZStackingAttached::defaultZForLayer(Layer layer)

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>{

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span>
<span class="keywordflow">switch</span> (<a
href="classOverlayZStackingAttached.html#afc11ca1c7d23827a67ca052ffed2045e"
class="code hl_property">layer</a>) {

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span>
<span class="keywordflow">case</span> DefaultLowest:

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span>
<span class="keywordflow">return</span> 0;

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span>
<span class="keywordflow">case</span> Drawer:

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span>
<span class="keywordflow">return</span> 100;

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>
<span class="keywordflow">case</span> FullScreen:

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span>
<span class="keywordflow">return</span> 200;

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>
<span class="keywordflow">case</span> Dialog:

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span>
<span class="keywordflow">return</span> 300;

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span>
<span class="keywordflow">case</span> Menu:

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span>
<span class="keywordflow">return</span> 400;

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span>
<span class="keywordflow">case</span> Notification:

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span>
<span class="keywordflow">return</span> 500;

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span>
<span class="keywordflow">case</span> ToolTip:

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span>
<span class="keywordflow">return</span> 600;

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span> }

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span>
<span class="keywordflow">return</span> 0;

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span>}

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span>

</div>

<div class="line">

<span id="l00214"></span><span class="lineno">
214</span><span class="preprocessor">\#include
"moc_overlayzstackingattached.cpp"</span>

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

**Definition**
[overlayzstackingattached.h:44](overlayzstackingattached_8h_source.html#l00043)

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

**Definition**
[overlayzstackingattached.h:76](overlayzstackingattached_8h_source.html#l00076)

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

**Definition**
[overlayzstackingattached.h:55](overlayzstackingattached_8h_source.html#l00055)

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

**Definition**
[overlayzstackingattached.h:64](overlayzstackingattached_8h_source.html#l00064)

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
