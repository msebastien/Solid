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

wheelhandler.cpp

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2019 Marco
Martin \<mart@kde.org\></span>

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
7</span><span class="preprocessor">\#include "wheelhandler.h"</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#include "settings.h"</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QQmlEngine\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<QQuickWindow\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include \<QWheelEvent\></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span>KirigamiWheelEvent::KirigamiWheelEvent(QObject \*parent)

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span> :
QObject(parent)

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>{

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>}

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span>KirigamiWheelEvent::~KirigamiWheelEvent()

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>{

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>}

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="keywordtype">void</span>
KirigamiWheelEvent::initializeFromEvent(QWheelEvent \*event)

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>{

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> m_x =
<span class="keyword">event</span>-\>position().x();

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> m_y =
<span class="keyword">event</span>-\>position().y();

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span> m_angleDelta =
<span class="keyword">event</span>-\>angleDelta();

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> m_pixelDelta =
<span class="keyword">event</span>-\>pixelDelta();

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span> m_buttons =
<span class="keyword">event</span>-\>buttons();

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> m_modifiers =
<span class="keyword">event</span>-\>modifiers();

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> m_accepted =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> m_inverted =
<span class="keyword">event</span>-\>inverted();

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>}

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>qreal
<a href="classKirigamiWheelEvent.html#aa51b836cd2a83a046fec7974a8858cac"
class="code hl_property">KirigamiWheelEvent::x</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>
<span class="keywordflow">return</span> m_x;

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>}

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>qreal
<a href="classKirigamiWheelEvent.html#a99c79c53e723f7a0c31b7b2028894cf8"
class="code hl_property">KirigamiWheelEvent::y</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>
<span class="keywordflow">return</span> m_y;

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>}

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>QPointF
<a href="classKirigamiWheelEvent.html#a29c88b2c8b9f80ae02213501ce826e0e"
class="code hl_property">KirigamiWheelEvent::angleDelta</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
<span class="keywordflow">return</span> m_angleDelta;

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>}

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>QPointF
<a href="classKirigamiWheelEvent.html#a202efcad21a7f4125d6d2010383599e1"
class="code hl_property">KirigamiWheelEvent::pixelDelta</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
<span class="keywordflow">return</span> m_pixelDelta;

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>}

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="keywordtype">int</span>
<a href="classKirigamiWheelEvent.html#a5487e56fc71f67814155cf2acbe3d407"
class="code hl_property">KirigamiWheelEvent::buttons</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
<span class="keywordflow">return</span> m_buttons;

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>}

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="keywordtype">int</span>
<a href="classKirigamiWheelEvent.html#aa4f7fd4cec89e55976fa80ef85d290ea"
class="code hl_property">KirigamiWheelEvent::modifiers</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
<span class="keywordflow">return</span> m_modifiers;

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>}

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="keywordtype">bool</span>
<a href="classKirigamiWheelEvent.html#a5ff388f90a62408bb3f4f30e24468034"
class="code hl_property">KirigamiWheelEvent::inverted</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
<span class="keywordflow">return</span> m_inverted;

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>}

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="keywordtype">bool</span>
KirigamiWheelEvent::isAccepted()

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>{

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>
<span class="keywordflow">return</span> m_accepted;

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>}

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="keywordtype">void</span>
KirigamiWheelEvent::setAccepted(<span class="keywordtype">bool</span>
accepted)

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>{

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> m_accepted =
<a href="classKirigamiWheelEvent.html#ab737a55a9737ae9c0edd49db60b9fca2"
class="code hl_property">accepted</a>;

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>}

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment">///////////////////////////////</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span>WheelFilterItem::WheelFilterItem(QQuickItem \*parent)

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span> :
QQuickItem(parent)

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>{

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>
setEnabled(<span class="keyword">false</span>);

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>}

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment">///////////////////////////////</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span>WheelHandler::WheelHandler(QObject \*parent)

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span> :
QObject(parent)

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> ,
m_filterItem(new WheelFilterItem(nullptr))

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>{

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>
m_filterItem-\>installEventFilter(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>
m_wheelScrollingTimer.setSingleShot(<span class="keyword">true</span>);

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>
m_wheelScrollingTimer.setInterval(m_wheelScrollingDuration);

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>
m_wheelScrollingTimer.callOnTimeout(\[<span class="keyword">this</span>\]()
{

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>
setScrolling(<span class="keyword">false</span>);

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span> });

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>
m_xScrollAnimation.setEasingCurve(QEasingCurve::OutCubic);

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>
m_yScrollAnimation.setEasingCurve(QEasingCurve::OutCubic);

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
m_xInertiaScrollAnimation.setEasingCurve(QEasingCurve::OutQuad);

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
m_yInertiaScrollAnimation.setEasingCurve(QEasingCurve::OutQuad);

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
connect(QGuiApplication::styleHints(),
&QStyleHints::wheelScrollLinesChanged,
<span class="keyword">this</span>,
\[<span class="keyword">this</span>\](<span class="keywordtype">int</span>
scrollLines) {

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
m_defaultPixelStepSize = 20 \* scrollLines;

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
<span class="keywordflow">if</span> (!m_explicitVStepSize &&
m_verticalStepSize != m_defaultPixelStepSize) {

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>
m_verticalStepSize = m_defaultPixelStepSize;

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span> Q_EMIT
verticalStepSizeChanged();

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span> }

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
<span class="keywordflow">if</span> (!m_explicitHStepSize &&
m_horizontalStepSize != m_defaultPixelStepSize) {

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
m_horizontalStepSize = m_defaultPixelStepSize;

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span> Q_EMIT
horizontalStepSizeChanged();

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> }

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span> });

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>}

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span>WheelHandler::~WheelHandler()

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>{

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>
<span class="keyword">delete</span> m_filterItem;

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>}

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>QQuickItem
\*<a href="classWheelHandler.html#a870293451c11cb0a93bc2ccb02a63ca3"
class="code hl_property">WheelHandler::target</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>
<span class="keywordflow">return</span> m_flickable;

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>}

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="keywordtype">void</span>
WheelHandler::setTarget(QQuickItem \*target)

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>{

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>
<span class="keywordflow">if</span> (m_flickable ==
<a href="classWheelHandler.html#a870293451c11cb0a93bc2ccb02a63ca3"
class="code hl_property">target</a>) {

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span> }

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>
<span class="keywordflow">if</span>
(<a href="classWheelHandler.html#a870293451c11cb0a93bc2ccb02a63ca3"
class="code hl_property">target</a> &&
\!<a href="classWheelHandler.html#a870293451c11cb0a93bc2ccb02a63ca3"
class="code hl_property">target</a>-\>inherits(<span class="stringliteral">"QQuickFlickable"</span>))
{

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>
qmlWarning(<span class="keyword">this</span>) \<\<
<span class="stringliteral">"target must be a QQuickFlickable"</span>;

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span> }

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>
<span class="keywordflow">if</span> (m_flickable) {

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>
m_flickable-\>removeEventFilter(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>
disconnect(m_flickable, <span class="keyword">nullptr</span>,
m_filterItem, <span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>
disconnect(m_flickable, &QQuickItem::parentChanged,
<span class="keyword">this</span>, &WheelHandler::\_k_rebindScrollBars);

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span> }

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span> m_flickable =
<a href="classWheelHandler.html#a870293451c11cb0a93bc2ccb02a63ca3"
class="code hl_property">target</a>;

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>
m_filterItem-\>setParentItem(<a href="classWheelHandler.html#a870293451c11cb0a93bc2ccb02a63ca3"
class="code hl_property">target</a>);

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span>
<span class="keywordflow">if</span> (m_xScrollAnimation.targetObject())
{

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>
m_xScrollAnimation.stop();

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span> }

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>
m_xScrollAnimation.setTargetObject(<a href="classWheelHandler.html#a870293451c11cb0a93bc2ccb02a63ca3"
class="code hl_property">target</a>);

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>
<span class="keywordflow">if</span> (m_yScrollAnimation.targetObject())
{

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>
m_yScrollAnimation.stop();

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span> }

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>
m_yScrollAnimation.setTargetObject(<a href="classWheelHandler.html#a870293451c11cb0a93bc2ccb02a63ca3"
class="code hl_property">target</a>);

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>
<span class="keywordflow">if</span>
(m_yInertiaScrollAnimation.targetObject()) {

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>
m_yInertiaScrollAnimation.stop();

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span> }

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>
m_yInertiaScrollAnimation.setTargetObject(<a href="classWheelHandler.html#a870293451c11cb0a93bc2ccb02a63ca3"
class="code hl_property">target</a>);

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>
<span class="keywordflow">if</span>
(m_xInertiaScrollAnimation.targetObject()) {

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span>
m_xInertiaScrollAnimation.stop();

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span> }

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span>
m_xInertiaScrollAnimation.setTargetObject(<a href="classWheelHandler.html#a870293451c11cb0a93bc2ccb02a63ca3"
class="code hl_property">target</a>);

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span>

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>
<span class="keywordflow">if</span>
(<a href="classWheelHandler.html#a870293451c11cb0a93bc2ccb02a63ca3"
class="code hl_property">target</a>) {

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>
<a href="classWheelHandler.html#a870293451c11cb0a93bc2ccb02a63ca3"
class="code hl_property">target</a>-\>installEventFilter(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>
<span class="comment">// Stack WheelFilterItem over the Flickable's
scrollable content</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>
m_filterItem-\>stackAfter(<a href="classWheelHandler.html#a870293451c11cb0a93bc2ccb02a63ca3"
class="code hl_property">target</a>-\>property(<span class="stringliteral">"contentItem"</span>).value\<QQuickItem
\*\>());

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>
<span class="comment">// Make it fill the Flickable</span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span>
m_filterItem-\>setWidth(<a href="classWheelHandler.html#a870293451c11cb0a93bc2ccb02a63ca3"
class="code hl_property">target</a>-\>width());

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>
m_filterItem-\>setHeight(<a href="classWheelHandler.html#a870293451c11cb0a93bc2ccb02a63ca3"
class="code hl_property">target</a>-\>height());

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>
connect(<a href="classWheelHandler.html#a870293451c11cb0a93bc2ccb02a63ca3"
class="code hl_property">target</a>, &QQuickItem::widthChanged,
m_filterItem, \[<span class="keyword">this</span>,
<a href="classWheelHandler.html#a870293451c11cb0a93bc2ccb02a63ca3"
class="code hl_property">target</a>\]() {

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span>
m_filterItem-\>setWidth(<a href="classWheelHandler.html#a870293451c11cb0a93bc2ccb02a63ca3"
class="code hl_property">target</a>-\>width());

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span> });

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span>
connect(<a href="classWheelHandler.html#a870293451c11cb0a93bc2ccb02a63ca3"
class="code hl_property">target</a>, &QQuickItem::heightChanged,
m_filterItem, \[<span class="keyword">this</span>,
<a href="classWheelHandler.html#a870293451c11cb0a93bc2ccb02a63ca3"
class="code hl_property">target</a>\]() {

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span>
m_filterItem-\>setHeight(<a href="classWheelHandler.html#a870293451c11cb0a93bc2ccb02a63ca3"
class="code hl_property">target</a>-\>height());

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span> });

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span> }

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>
\_k_rebindScrollBars();

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span> Q_EMIT
targetChanged();

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span>}

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno">
187</span><span class="keywordtype">void</span>
WheelHandler::\_k_rebindScrollBars()

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span>{

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span>
<span class="keyword">struct </span>ScrollBarAttached {

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span> QObject
\*attached = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span> QQuickItem
\*vertical = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span> QQuickItem
\*horizontal = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span> };

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span>
ScrollBarAttached attachedToFlickable;

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span>
ScrollBarAttached attachedToScrollView;

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span>

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span>
<span class="keywordflow">if</span> (m_flickable) {

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span>
<span class="comment">// Get ScrollBars so that we can filter them too,
even if they're not</span>

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>
<span class="comment">// in the bounds of the Flickable</span>

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
flickableChildren = m_flickable-\>children();

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
<span class="keyword">auto</span> child : flickableChildren) {

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span>
<span class="keywordflow">if</span>
(child-\>inherits(<span class="stringliteral">"QQuickScrollBarAttached"</span>))
{

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span>
attachedToFlickable.attached = child;

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span>
attachedToFlickable.vertical =
child-\>property(<span class="stringliteral">"vertical"</span>).value\<QQuickItem
\*\>();

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span>
attachedToFlickable.horizontal =
child-\>property(<span class="stringliteral">"horizontal"</span>).value\<QQuickItem
\*\>();

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span> }

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span> }

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span>

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span>
<span class="comment">// Check ScrollView if there are no scrollbars
attached to the Flickable.</span>

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span>
<span class="comment">// We need to check if the parent inherits
QQuickScrollView in case the</span>

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span>
<span class="comment">// parent is another Flickable that already has a
Kirigami WheelHandler.</span>

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span>
<span class="keyword">auto</span> flickableParent =
m_flickable-\>parentItem();

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span>
<span class="keywordflow">if</span> (m_scrollView && m_scrollView !=
flickableParent) {

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span>
m_scrollView-\>removeEventFilter(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span> }

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span>
<span class="keywordflow">if</span> (flickableParent &&
flickableParent-\>inherits(<span class="stringliteral">"QQuickScrollView"</span>))
{

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span>
<span class="keywordflow">if</span> (m_scrollView != flickableParent) {

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span> m_scrollView =
flickableParent;

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>
m_scrollView-\>installEventFilter(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span> }

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
siblings = m_scrollView-\>children();

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
<span class="keyword">auto</span> child : siblings) {

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span>
<span class="keywordflow">if</span>
(child-\>inherits(<span class="stringliteral">"QQuickScrollBarAttached"</span>))
{

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>
attachedToScrollView.attached = child;

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span>
attachedToScrollView.vertical =
child-\>property(<span class="stringliteral">"vertical"</span>).value\<QQuickItem
\*\>();

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span>
attachedToScrollView.horizontal =
child-\>property(<span class="stringliteral">"horizontal"</span>).value\<QQuickItem
\*\>();

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span> }

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span> }

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span> }

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span> }

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span>

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span>
<span class="comment">// Dilemma: ScrollBars can be attached to both
ScrollView and Flickable,</span>

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span>
<span class="comment">// but only one of them should be shown anyway.
Let's prefer Flickable.</span>

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span>

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span>
<span class="keyword">struct </span>ChosenScrollBar {

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span> QObject
\*attached = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span> QQuickItem
\*scrollBar = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span> };

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span>

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span>
ChosenScrollBar vertical;

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span>
<span class="keywordflow">if</span> (attachedToFlickable.vertical) {

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span>
vertical.attached = attachedToFlickable.attached;

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>
vertical.scrollBar = attachedToFlickable.vertical;

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (attachedToScrollView.vertical) {

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span>
vertical.attached = attachedToScrollView.attached;

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span>
vertical.scrollBar = attachedToScrollView.vertical;

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span> }

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span>

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span>
ChosenScrollBar horizontal;

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span>
<span class="keywordflow">if</span> (attachedToFlickable.horizontal) {

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span>
horizontal.attached = attachedToFlickable.attached;

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span>
horizontal.scrollBar = attachedToFlickable.horizontal;

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (attachedToScrollView.horizontal) {

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span>
horizontal.attached = attachedToScrollView.attached;

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span>
horizontal.scrollBar = attachedToScrollView.horizontal;

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span> }

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span>

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span>
<span class="comment">// Flickable may get re-parented to or out of a
ScrollView, so we need to</span>

</div>

<div class="line">

<span id="l00262"></span><span class="lineno"> 262</span>
<span class="comment">// redo the discovery process. This is especially
important for</span>

</div>

<div class="line">

<span id="l00263"></span><span class="lineno"> 263</span>
<span class="comment">// Kirigami.ScrollablePage component.</span>

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span>
<span class="keywordflow">if</span> (m_flickable) {

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span>
<span class="keywordflow">if</span> (attachedToFlickable.horizontal &&
attachedToFlickable.vertical) {

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span>
<span class="comment">// But if both scrollbars are already those from
the preferred</span>

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span>
<span class="comment">// Flickable, there's no need for
rediscovery.</span>

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span>
disconnect(m_flickable, &QQuickItem::parentChanged,
<span class="keyword">this</span>, &WheelHandler::\_k_rebindScrollBars);

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span>
connect(m_flickable, &QQuickItem::parentChanged,
<span class="keyword">this</span>, &WheelHandler::\_k_rebindScrollBars,
Qt::UniqueConnection);

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span> }

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span> }

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span>

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span>
<span class="keywordflow">if</span> (m_verticalScrollBar !=
vertical.scrollBar) {

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span>
<span class="keywordflow">if</span> (m_verticalScrollBar) {

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span>
m_verticalScrollBar-\>removeEventFilter(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span>
disconnect(m_verticalChangedConnection);

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span> }

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span>
m_verticalScrollBar = vertical.scrollBar;

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span>
<span class="keywordflow">if</span> (vertical.scrollBar) {

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span>
vertical.scrollBar-\>installEventFilter(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span>
m_verticalChangedConnection = connect(vertical.attached,
SIGNAL(verticalChanged()), <span class="keyword">this</span>,
SLOT(\_k_rebindScrollBars()));

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span> }

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span> }

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span>

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span>
<span class="keywordflow">if</span> (m_horizontalScrollBar !=
horizontal.scrollBar) {

</div>

<div class="line">

<span id="l00287"></span><span class="lineno"> 287</span>
<span class="keywordflow">if</span> (m_horizontalScrollBar) {

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span>
m_horizontalScrollBar-\>removeEventFilter(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> 289</span>
disconnect(m_horizontalChangedConnection);

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span> }

</div>

<div class="line">

<span id="l00291"></span><span class="lineno"> 291</span>
m_horizontalScrollBar = horizontal.scrollBar;

</div>

<div class="line">

<span id="l00292"></span><span class="lineno"> 292</span>
<span class="keywordflow">if</span> (horizontal.scrollBar) {

</div>

<div class="line">

<span id="l00293"></span><span class="lineno"> 293</span>
horizontal.scrollBar-\>installEventFilter(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00294"></span><span class="lineno"> 294</span>
m_horizontalChangedConnection = connect(horizontal.attached,
SIGNAL(horizontalChanged()), <span class="keyword">this</span>,
SLOT(\_k_rebindScrollBars()));

</div>

<div class="line">

<span id="l00295"></span><span class="lineno"> 295</span> }

</div>

<div class="line">

<span id="l00296"></span><span class="lineno"> 296</span> }

</div>

<div class="line">

<span id="l00297"></span><span class="lineno"> 297</span>}

</div>

<div class="line">

<span id="l00298"></span><span class="lineno"> 298</span>

</div>

<div class="line">

<span id="l00299"></span><span class="lineno"> 299</span>qreal
<a href="classWheelHandler.html#ab7663ff90a66160591afbf24dad71e82"
class="code hl_property">WheelHandler::verticalStepSize</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00300"></span><span class="lineno">
300</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00301"></span><span class="lineno"> 301</span>
<span class="keywordflow">return</span> m_verticalStepSize;

</div>

<div class="line">

<span id="l00302"></span><span class="lineno"> 302</span>}

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> 303</span>

</div>

<div class="line">

<span id="l00304"></span><span class="lineno">
304</span><span class="keywordtype">void</span>
WheelHandler::setVerticalStepSize(qreal stepSize)

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span>{

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span>
m_explicitVStepSize = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00307"></span><span class="lineno"> 307</span>
<span class="keywordflow">if</span> (qFuzzyCompare(m_verticalStepSize,
stepSize)) {

</div>

<div class="line">

<span id="l00308"></span><span class="lineno"> 308</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00309"></span><span class="lineno"> 309</span> }

</div>

<div class="line">

<span id="l00310"></span><span class="lineno"> 310</span>
<span class="comment">// Mimic the behavior of QQuickScrollBar when
stepSize is 0</span>

</div>

<div class="line">

<span id="l00311"></span><span class="lineno"> 311</span>
<span class="keywordflow">if</span> (qFuzzyIsNull(stepSize)) {

</div>

<div class="line">

<span id="l00312"></span><span class="lineno"> 312</span>
resetVerticalStepSize();

</div>

<div class="line">

<span id="l00313"></span><span class="lineno"> 313</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00314"></span><span class="lineno"> 314</span> }

</div>

<div class="line">

<span id="l00315"></span><span class="lineno"> 315</span>
m_verticalStepSize = stepSize;

</div>

<div class="line">

<span id="l00316"></span><span class="lineno"> 316</span> Q_EMIT
verticalStepSizeChanged();

</div>

<div class="line">

<span id="l00317"></span><span class="lineno"> 317</span>}

</div>

<div class="line">

<span id="l00318"></span><span class="lineno"> 318</span>

</div>

<div class="line">

<span id="l00319"></span><span class="lineno">
319</span><span class="keywordtype">void</span>
WheelHandler::resetVerticalStepSize()

</div>

<div class="line">

<span id="l00320"></span><span class="lineno"> 320</span>{

</div>

<div class="line">

<span id="l00321"></span><span class="lineno"> 321</span>
m_explicitVStepSize = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00322"></span><span class="lineno"> 322</span>
<span class="keywordflow">if</span> (qFuzzyCompare(m_verticalStepSize,
m_defaultPixelStepSize)) {

</div>

<div class="line">

<span id="l00323"></span><span class="lineno"> 323</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00324"></span><span class="lineno"> 324</span> }

</div>

<div class="line">

<span id="l00325"></span><span class="lineno"> 325</span>
m_verticalStepSize = m_defaultPixelStepSize;

</div>

<div class="line">

<span id="l00326"></span><span class="lineno"> 326</span> Q_EMIT
verticalStepSizeChanged();

</div>

<div class="line">

<span id="l00327"></span><span class="lineno"> 327</span>}

</div>

<div class="line">

<span id="l00328"></span><span class="lineno"> 328</span>

</div>

<div class="line">

<span id="l00329"></span><span class="lineno"> 329</span>qreal
<a href="classWheelHandler.html#a29e5a527cbed2ecc8925576fde973a2c"
class="code hl_property">WheelHandler::horizontalStepSize</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00330"></span><span class="lineno">
330</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00331"></span><span class="lineno"> 331</span>
<span class="keywordflow">return</span> m_horizontalStepSize;

</div>

<div class="line">

<span id="l00332"></span><span class="lineno"> 332</span>}

</div>

<div class="line">

<span id="l00333"></span><span class="lineno"> 333</span>

</div>

<div class="line">

<span id="l00334"></span><span class="lineno">
334</span><span class="keywordtype">void</span>
WheelHandler::setHorizontalStepSize(qreal stepSize)

</div>

<div class="line">

<span id="l00335"></span><span class="lineno"> 335</span>{

</div>

<div class="line">

<span id="l00336"></span><span class="lineno"> 336</span>
m_explicitHStepSize = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00337"></span><span class="lineno"> 337</span>
<span class="keywordflow">if</span> (qFuzzyCompare(m_horizontalStepSize,
stepSize)) {

</div>

<div class="line">

<span id="l00338"></span><span class="lineno"> 338</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00339"></span><span class="lineno"> 339</span> }

</div>

<div class="line">

<span id="l00340"></span><span class="lineno"> 340</span>
<span class="comment">// Mimic the behavior of QQuickScrollBar when
stepSize is 0</span>

</div>

<div class="line">

<span id="l00341"></span><span class="lineno"> 341</span>
<span class="keywordflow">if</span> (qFuzzyIsNull(stepSize)) {

</div>

<div class="line">

<span id="l00342"></span><span class="lineno"> 342</span>
resetHorizontalStepSize();

</div>

<div class="line">

<span id="l00343"></span><span class="lineno"> 343</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00344"></span><span class="lineno"> 344</span> }

</div>

<div class="line">

<span id="l00345"></span><span class="lineno"> 345</span>
m_horizontalStepSize = stepSize;

</div>

<div class="line">

<span id="l00346"></span><span class="lineno"> 346</span> Q_EMIT
horizontalStepSizeChanged();

</div>

<div class="line">

<span id="l00347"></span><span class="lineno"> 347</span>}

</div>

<div class="line">

<span id="l00348"></span><span class="lineno"> 348</span>

</div>

<div class="line">

<span id="l00349"></span><span class="lineno">
349</span><span class="keywordtype">void</span>
WheelHandler::resetHorizontalStepSize()

</div>

<div class="line">

<span id="l00350"></span><span class="lineno"> 350</span>{

</div>

<div class="line">

<span id="l00351"></span><span class="lineno"> 351</span>
m_explicitHStepSize = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00352"></span><span class="lineno"> 352</span>
<span class="keywordflow">if</span> (qFuzzyCompare(m_horizontalStepSize,
m_defaultPixelStepSize)) {

</div>

<div class="line">

<span id="l00353"></span><span class="lineno"> 353</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00354"></span><span class="lineno"> 354</span> }

</div>

<div class="line">

<span id="l00355"></span><span class="lineno"> 355</span>
m_horizontalStepSize = m_defaultPixelStepSize;

</div>

<div class="line">

<span id="l00356"></span><span class="lineno"> 356</span> Q_EMIT
horizontalStepSizeChanged();

</div>

<div class="line">

<span id="l00357"></span><span class="lineno"> 357</span>}

</div>

<div class="line">

<span id="l00358"></span><span class="lineno"> 358</span>

</div>

<div class="line">

<span id="l00359"></span><span class="lineno">
359</span>Qt::KeyboardModifiers
<a href="classWheelHandler.html#a45a86f1a813aab790c4143d716490d67"
class="code hl_property">WheelHandler::pageScrollModifiers</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00360"></span><span class="lineno">
360</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00361"></span><span class="lineno"> 361</span>
<span class="keywordflow">return</span> m_pageScrollModifiers;

</div>

<div class="line">

<span id="l00362"></span><span class="lineno"> 362</span>}

</div>

<div class="line">

<span id="l00363"></span><span class="lineno"> 363</span>

</div>

<div class="line">

<span id="l00364"></span><span class="lineno">
364</span><span class="keywordtype">void</span>
WheelHandler::setPageScrollModifiers(Qt::KeyboardModifiers modifiers)

</div>

<div class="line">

<span id="l00365"></span><span class="lineno"> 365</span>{

</div>

<div class="line">

<span id="l00366"></span><span class="lineno"> 366</span>
<span class="keywordflow">if</span> (m_pageScrollModifiers == modifiers)
{

</div>

<div class="line">

<span id="l00367"></span><span class="lineno"> 367</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00368"></span><span class="lineno"> 368</span> }

</div>

<div class="line">

<span id="l00369"></span><span class="lineno"> 369</span>
m_pageScrollModifiers = modifiers;

</div>

<div class="line">

<span id="l00370"></span><span class="lineno"> 370</span> Q_EMIT
pageScrollModifiersChanged();

</div>

<div class="line">

<span id="l00371"></span><span class="lineno"> 371</span>}

</div>

<div class="line">

<span id="l00372"></span><span class="lineno"> 372</span>

</div>

<div class="line">

<span id="l00373"></span><span class="lineno">
373</span><span class="keywordtype">void</span>
WheelHandler::resetPageScrollModifiers()

</div>

<div class="line">

<span id="l00374"></span><span class="lineno"> 374</span>{

</div>

<div class="line">

<span id="l00375"></span><span class="lineno"> 375</span>
setPageScrollModifiers(m_defaultPageScrollModifiers);

</div>

<div class="line">

<span id="l00376"></span><span class="lineno"> 376</span>}

</div>

<div class="line">

<span id="l00377"></span><span class="lineno"> 377</span>

</div>

<div class="line">

<span id="l00378"></span><span class="lineno">
378</span><span class="keywordtype">bool</span>
<a href="classWheelHandler.html#a185632eb5b351fb32ee503e77f159dd8"
class="code hl_property">WheelHandler::filterMouseEvents</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00379"></span><span class="lineno">
379</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00380"></span><span class="lineno"> 380</span>
<span class="keywordflow">return</span> m_filterMouseEvents;

</div>

<div class="line">

<span id="l00381"></span><span class="lineno"> 381</span>}

</div>

<div class="line">

<span id="l00382"></span><span class="lineno"> 382</span>

</div>

<div class="line">

<span id="l00383"></span><span class="lineno">
383</span><span class="keywordtype">void</span>
WheelHandler::setFilterMouseEvents(<span class="keywordtype">bool</span>
enabled)

</div>

<div class="line">

<span id="l00384"></span><span class="lineno"> 384</span>{

</div>

<div class="line">

<span id="l00385"></span><span class="lineno"> 385</span>
<span class="keywordflow">if</span> (m_filterMouseEvents == enabled) {

</div>

<div class="line">

<span id="l00386"></span><span class="lineno"> 386</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00387"></span><span class="lineno"> 387</span> }

</div>

<div class="line">

<span id="l00388"></span><span class="lineno"> 388</span>
m_filterMouseEvents = enabled;

</div>

<div class="line">

<span id="l00389"></span><span class="lineno"> 389</span> Q_EMIT
filterMouseEventsChanged();

</div>

<div class="line">

<span id="l00390"></span><span class="lineno"> 390</span>}

</div>

<div class="line">

<span id="l00391"></span><span class="lineno"> 391</span>

</div>

<div class="line">

<span id="l00392"></span><span class="lineno">
392</span><span class="keywordtype">bool</span>
<a href="classWheelHandler.html#a6f5a072c0bcc17c7dbe3b8e4a81485f8"
class="code hl_property">WheelHandler::keyNavigationEnabled</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00393"></span><span class="lineno">
393</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00394"></span><span class="lineno"> 394</span>
<span class="keywordflow">return</span> m_keyNavigationEnabled;

</div>

<div class="line">

<span id="l00395"></span><span class="lineno"> 395</span>}

</div>

<div class="line">

<span id="l00396"></span><span class="lineno"> 396</span>

</div>

<div class="line">

<span id="l00397"></span><span class="lineno">
397</span><span class="keywordtype">void</span>
WheelHandler::setKeyNavigationEnabled(<span class="keywordtype">bool</span>
enabled)

</div>

<div class="line">

<span id="l00398"></span><span class="lineno"> 398</span>{

</div>

<div class="line">

<span id="l00399"></span><span class="lineno"> 399</span>
<span class="keywordflow">if</span> (m_keyNavigationEnabled == enabled)
{

</div>

<div class="line">

<span id="l00400"></span><span class="lineno"> 400</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00401"></span><span class="lineno"> 401</span> }

</div>

<div class="line">

<span id="l00402"></span><span class="lineno"> 402</span>
m_keyNavigationEnabled = enabled;

</div>

<div class="line">

<span id="l00403"></span><span class="lineno"> 403</span> Q_EMIT
keyNavigationEnabledChanged();

</div>

<div class="line">

<span id="l00404"></span><span class="lineno"> 404</span>}

</div>

<div class="line">

<span id="l00405"></span><span class="lineno"> 405</span>

</div>

<div class="line">

<span id="l00406"></span><span class="lineno">
406</span><span class="keywordtype">void</span>
WheelHandler::classBegin()

</div>

<div class="line">

<span id="l00407"></span><span class="lineno"> 407</span>{

</div>

<div class="line">

<span id="l00408"></span><span class="lineno"> 408</span>
<span class="comment">// Initializes smooth scrolling</span>

</div>

<div class="line">

<span id="l00409"></span><span class="lineno"> 409</span> m_engine =
qmlEngine(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00410"></span><span class="lineno"> 410</span> m_units =
m_engine-\>singletonInstance\<Kirigami::Platform::Units
\*\>(<span class="stringliteral">"org.kde.kirigami.platform"</span>,
<span class="stringliteral">"Units"</span>);

</div>

<div class="line">

<span id="l00411"></span><span class="lineno"> 411</span> m_settings =
m_engine-\>singletonInstance\<Kirigami::Platform::Settings
\*\>(<span class="stringliteral">"org.kde.kirigami.platform"</span>,
<span class="stringliteral">"Settings"</span>);

</div>

<div class="line">

<span id="l00412"></span><span class="lineno"> 412</span>}

</div>

<div class="line">

<span id="l00413"></span><span class="lineno"> 413</span>

</div>

<div class="line">

<span id="l00414"></span><span class="lineno">
414</span><span class="keywordtype">void</span>
WheelHandler::componentComplete()

</div>

<div class="line">

<span id="l00415"></span><span class="lineno"> 415</span>{

</div>

<div class="line">

<span id="l00416"></span><span class="lineno"> 416</span>}

</div>

<div class="line">

<span id="l00417"></span><span class="lineno"> 417</span>

</div>

<div class="line">

<span id="l00418"></span><span class="lineno">
418</span><span class="keywordtype">void</span>
WheelHandler::setScrolling(<span class="keywordtype">bool</span>
scrolling)

</div>

<div class="line">

<span id="l00419"></span><span class="lineno"> 419</span>{

</div>

<div class="line">

<span id="l00420"></span><span class="lineno"> 420</span>
<span class="keywordflow">if</span> (m_wheelScrolling == scrolling) {

</div>

<div class="line">

<span id="l00421"></span><span class="lineno"> 421</span>
<span class="keywordflow">if</span> (m_wheelScrolling) {

</div>

<div class="line">

<span id="l00422"></span><span class="lineno"> 422</span>
m_wheelScrollingTimer.start();

</div>

<div class="line">

<span id="l00423"></span><span class="lineno"> 423</span> }

</div>

<div class="line">

<span id="l00424"></span><span class="lineno"> 424</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00425"></span><span class="lineno"> 425</span> }

</div>

<div class="line">

<span id="l00426"></span><span class="lineno"> 426</span>
m_wheelScrolling = scrolling;

</div>

<div class="line">

<span id="l00427"></span><span class="lineno"> 427</span>
m_filterItem-\>setEnabled(m_wheelScrolling);

</div>

<div class="line">

<span id="l00428"></span><span class="lineno"> 428</span>}

</div>

<div class="line">

<span id="l00429"></span><span class="lineno"> 429</span>

</div>

<div class="line">

<span id="l00430"></span><span class="lineno">
430</span><span class="keywordtype">void</span>
WheelHandler::startInertiaScrolling()

</div>

<div class="line">

<span id="l00431"></span><span class="lineno"> 431</span>{

</div>

<div class="line">

<span id="l00432"></span><span class="lineno"> 432</span>
<span class="keyword">const</span> qreal width = m_flickable-\>width();

</div>

<div class="line">

<span id="l00433"></span><span class="lineno"> 433</span>
<span class="keyword">const</span> qreal height =
m_flickable-\>height();

</div>

<div class="line">

<span id="l00434"></span><span class="lineno"> 434</span>
<span class="keyword">const</span> qreal contentWidth =
m_flickable-\>property(<span class="stringliteral">"contentWidth"</span>).toReal();

</div>

<div class="line">

<span id="l00435"></span><span class="lineno"> 435</span>
<span class="keyword">const</span> qreal contentHeight =
m_flickable-\>property(<span class="stringliteral">"contentHeight"</span>).toReal();

</div>

<div class="line">

<span id="l00436"></span><span class="lineno"> 436</span>
<span class="keyword">const</span> qreal topMargin =
m_flickable-\>property(<span class="stringliteral">"topMargin"</span>).toReal();

</div>

<div class="line">

<span id="l00437"></span><span class="lineno"> 437</span>
<span class="keyword">const</span> qreal bottomMargin =
m_flickable-\>property(<span class="stringliteral">"bottomMargin"</span>).toReal();

</div>

<div class="line">

<span id="l00438"></span><span class="lineno"> 438</span>
<span class="keyword">const</span> qreal leftMargin =
m_flickable-\>property(<span class="stringliteral">"leftMargin"</span>).toReal();

</div>

<div class="line">

<span id="l00439"></span><span class="lineno"> 439</span>
<span class="keyword">const</span> qreal rightMargin =
m_flickable-\>property(<span class="stringliteral">"rightMargin"</span>).toReal();

</div>

<div class="line">

<span id="l00440"></span><span class="lineno"> 440</span>
<span class="keyword">const</span> qreal originX =
m_flickable-\>property(<span class="stringliteral">"originX"</span>).toReal();

</div>

<div class="line">

<span id="l00441"></span><span class="lineno"> 441</span>
<span class="keyword">const</span> qreal originY =
m_flickable-\>property(<span class="stringliteral">"originY"</span>).toReal();

</div>

<div class="line">

<span id="l00442"></span><span class="lineno"> 442</span>
<span class="keyword">const</span> qreal contentX =
m_flickable-\>property(<span class="stringliteral">"contentX"</span>).toReal();

</div>

<div class="line">

<span id="l00443"></span><span class="lineno"> 443</span>
<span class="keyword">const</span> qreal contentY =
m_flickable-\>property(<span class="stringliteral">"contentY"</span>).toReal();

</div>

<div class="line">

<span id="l00444"></span><span class="lineno"> 444</span>

</div>

<div class="line">

<span id="l00445"></span><span class="lineno"> 445</span> QPointF
minExtent = QPointF(leftMargin, topMargin) - QPointF(originX, originY);

</div>

<div class="line">

<span id="l00446"></span><span class="lineno"> 446</span> QPointF
maxExtent = QPointF(width, height) - (QPointF(contentWidth,
contentHeight) + QPointF(rightMargin, bottomMargin) + QPointF(originX,
originY));

</div>

<div class="line">

<span id="l00447"></span><span class="lineno"> 447</span>

</div>

<div class="line">

<span id="l00448"></span><span class="lineno"> 448</span> QPointF
totalDelta(0, 0);

</div>

<div class="line">

<span id="l00449"></span><span class="lineno"> 449</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
QPoint delta : m_wheelEvents) {

</div>

<div class="line">

<span id="l00450"></span><span class="lineno"> 450</span> totalDelta +=
delta;

</div>

<div class="line">

<span id="l00451"></span><span class="lineno"> 451</span> }

</div>

<div class="line">

<span id="l00452"></span><span class="lineno"> 452</span>
<span class="keyword">const</span> uint64_t elapsed =
std::max\<uint64_t\>(m_timestamps.last() - m_timestamps.first(), 1);

</div>

<div class="line">

<span id="l00453"></span><span class="lineno"> 453</span>

</div>

<div class="line">

<span id="l00454"></span><span class="lineno"> 454</span>
<span class="comment">// The inertia is more natural if we
multiply</span>

</div>

<div class="line">

<span id="l00455"></span><span class="lineno"> 455</span>
<span class="comment">// the actual scrolling speed by some
factor,</span>

</div>

<div class="line">

<span id="l00456"></span><span class="lineno"> 456</span>
<span class="comment">// chosen manually here to be 2.5. Otherwise,
the</span>

</div>

<div class="line">

<span id="l00457"></span><span class="lineno"> 457</span>
<span class="comment">// scrolling will appear to be too slow.</span>

</div>

<div class="line">

<span id="l00458"></span><span class="lineno"> 458</span>
<span class="keyword">const</span> qreal speedFactor = 2.5;

</div>

<div class="line">

<span id="l00459"></span><span class="lineno"> 459</span>

</div>

<div class="line">

<span id="l00460"></span><span class="lineno"> 460</span>
<span class="comment">// We get the velocity in px/s by
calculating</span>

</div>

<div class="line">

<span id="l00461"></span><span class="lineno"> 461</span>
<span class="comment">// displacement / elapsed time; we multiply
by</span>

</div>

<div class="line">

<span id="l00462"></span><span class="lineno"> 462</span>
<span class="comment">// 1000 since the elapsed time is in ms.</span>

</div>

<div class="line">

<span id="l00463"></span><span class="lineno"> 463</span> QPointF vel =
-totalDelta \* 1000 / elapsed \* speedFactor;

</div>

<div class="line">

<span id="l00464"></span><span class="lineno"> 464</span> QPointF
startValue = QPointF(contentX, contentY);

</div>

<div class="line">

<span id="l00465"></span><span class="lineno"> 465</span>

</div>

<div class="line">

<span id="l00466"></span><span class="lineno"> 466</span>
<span class="comment">// We decelerate at 4000px/s^2, chosen by manual
test</span>

</div>

<div class="line">

<span id="l00467"></span><span class="lineno"> 467</span>
<span class="comment">// to be natural.</span>

</div>

<div class="line">

<span id="l00468"></span><span class="lineno"> 468</span>
<span class="keyword">const</span> qreal deceleration = 4000 \*
speedFactor;

</div>

<div class="line">

<span id="l00469"></span><span class="lineno"> 469</span>

</div>

<div class="line">

<span id="l00470"></span><span class="lineno"> 470</span>
<span class="comment">// We use constant deceleration formulas to
find:</span>

</div>

<div class="line">

<span id="l00471"></span><span class="lineno"> 471</span>
<span class="comment">// time = \|velocity / deceleration\|</span>

</div>

<div class="line">

<span id="l00472"></span><span class="lineno"> 472</span>
<span class="comment">// distance_traveled = time \* velocity / 2</span>

</div>

<div class="line">

<span id="l00473"></span><span class="lineno"> 473</span> QPointF time =
QPointF(qAbs(vel.x() / deceleration), qAbs(vel.y() / deceleration));

</div>

<div class="line">

<span id="l00474"></span><span class="lineno"> 474</span> QPointF
endValue = QPointF(startValue.x() + time.x() \* vel.x() / 2,
startValue.y() + time.y() \* vel.y() / 2);

</div>

<div class="line">

<span id="l00475"></span><span class="lineno"> 475</span>

</div>

<div class="line">

<span id="l00476"></span><span class="lineno"> 476</span>
<span class="comment">// We bound the end value so that we don't
animate</span>

</div>

<div class="line">

<span id="l00477"></span><span class="lineno"> 477</span>
<span class="comment">// beyond the scrollable amount.</span>

</div>

<div class="line">

<span id="l00478"></span><span class="lineno"> 478</span> QPointF
boundedEndValue =

</div>

<div class="line">

<span id="l00479"></span><span class="lineno"> 479</span>
QPointF(std::max(std::min(endValue.x(), -maxExtent.x()),
-minExtent.x()), std::max(std::min(endValue.y(), -maxExtent.y()),
-minExtent.y()));

</div>

<div class="line">

<span id="l00480"></span><span class="lineno"> 480</span>

</div>

<div class="line">

<span id="l00481"></span><span class="lineno"> 481</span>
<span class="comment">// If we did bound the end value, we check how
much</span>

</div>

<div class="line">

<span id="l00482"></span><span class="lineno"> 482</span>
<span class="comment">// (from 0 to 1) of the animation is actually
played,</span>

</div>

<div class="line">

<span id="l00483"></span><span class="lineno"> 483</span>
<span class="comment">// and we adjust the time required for it
accordingly.</span>

</div>

<div class="line">

<span id="l00484"></span><span class="lineno"> 484</span> QPointF
progressFactor = QPointF((boundedEndValue.x() - startValue.x()) /
(endValue.x() - startValue.x()),

</div>

<div class="line">

<span id="l00485"></span><span class="lineno"> 485</span>
(boundedEndValue.y() - startValue.y()) / (endValue.y() -
startValue.y()));

</div>

<div class="line">

<span id="l00486"></span><span class="lineno"> 486</span>
<span class="comment">// The formula here is:</span>

</div>

<div class="line">

<span id="l00487"></span><span class="lineno"> 487</span>
<span class="comment">// partial_time = complete_time \* (1 - sqrt(1 -
partial_progress_factor)),</span>

</div>

<div class="line">

<span id="l00488"></span><span class="lineno"> 488</span>
<span class="comment">// with partial_progress_factor being between 0
and 1.</span>

</div>

<div class="line">

<span id="l00489"></span><span class="lineno"> 489</span>
<span class="comment">// It can be obtained by inverting the OutQad
easing formula,</span>

</div>

<div class="line">

<span id="l00490"></span><span class="lineno"> 490</span>
<span class="comment">// which is f(t) = t(2 - t).</span>

</div>

<div class="line">

<span id="l00491"></span><span class="lineno"> 491</span>
<span class="comment">// We also convert back from seconds to
milliseconds.</span>

</div>

<div class="line">

<span id="l00492"></span><span class="lineno"> 492</span> QPointF
realTime = QPointF(time.x() \* (1 - std::sqrt(1 - progressFactor.x())),
time.y() \* (1 - std::sqrt(1 - progressFactor.y()))) \* 1000;

</div>

<div class="line">

<span id="l00493"></span><span class="lineno"> 493</span>
m_wheelEvents.clear();

</div>

<div class="line">

<span id="l00494"></span><span class="lineno"> 494</span>
m_timestamps.clear();

</div>

<div class="line">

<span id="l00495"></span><span class="lineno"> 495</span>

</div>

<div class="line">

<span id="l00496"></span><span class="lineno"> 496</span>
m_xScrollAnimation.stop();

</div>

<div class="line">

<span id="l00497"></span><span class="lineno"> 497</span>
m_yScrollAnimation.stop();

</div>

<div class="line">

<span id="l00498"></span><span class="lineno"> 498</span>
<span class="keywordflow">if</span> (realTime.x() \> 0) {

</div>

<div class="line">

<span id="l00499"></span><span class="lineno"> 499</span>
m_xInertiaScrollAnimation.setStartValue(startValue.x());

</div>

<div class="line">

<span id="l00500"></span><span class="lineno"> 500</span>
m_xInertiaScrollAnimation.setEndValue(boundedEndValue.x());

</div>

<div class="line">

<span id="l00501"></span><span class="lineno"> 501</span>
m_xInertiaScrollAnimation.setDuration(realTime.x());

</div>

<div class="line">

<span id="l00502"></span><span class="lineno"> 502</span>
m_xInertiaScrollAnimation.start(QAbstractAnimation::KeepWhenStopped);

</div>

<div class="line">

<span id="l00503"></span><span class="lineno"> 503</span> }

</div>

<div class="line">

<span id="l00504"></span><span class="lineno"> 504</span>
<span class="keywordflow">if</span> (realTime.y() \> 0) {

</div>

<div class="line">

<span id="l00505"></span><span class="lineno"> 505</span>
m_yInertiaScrollAnimation.setStartValue(startValue.y());

</div>

<div class="line">

<span id="l00506"></span><span class="lineno"> 506</span>
m_yInertiaScrollAnimation.setEndValue(boundedEndValue.y());

</div>

<div class="line">

<span id="l00507"></span><span class="lineno"> 507</span>
m_yInertiaScrollAnimation.setDuration(realTime.y());

</div>

<div class="line">

<span id="l00508"></span><span class="lineno"> 508</span>
m_yInertiaScrollAnimation.start(QAbstractAnimation::KeepWhenStopped);

</div>

<div class="line">

<span id="l00509"></span><span class="lineno"> 509</span> }

</div>

<div class="line">

<span id="l00510"></span><span class="lineno"> 510</span>}

</div>

<div class="line">

<span id="l00511"></span><span class="lineno"> 511</span>

</div>

<div class="line">

<span id="l00512"></span><span class="lineno">
512</span><span class="keywordtype">bool</span>
WheelHandler::scrollFlickable(QPointF pixelDelta, QPointF angleDelta,
Qt::KeyboardModifiers modifiers)

</div>

<div class="line">

<span id="l00513"></span><span class="lineno"> 513</span>{

</div>

<div class="line">

<span id="l00514"></span><span class="lineno"> 514</span>
<span class="keywordflow">if</span> (!m_flickable \|\|
(pixelDelta.isNull() && angleDelta.isNull())) {

</div>

<div class="line">

<span id="l00515"></span><span class="lineno"> 515</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00516"></span><span class="lineno"> 516</span> }

</div>

<div class="line">

<span id="l00517"></span><span class="lineno"> 517</span>

</div>

<div class="line">

<span id="l00518"></span><span class="lineno"> 518</span>
<span class="keyword">const</span> qreal width = m_flickable-\>width();

</div>

<div class="line">

<span id="l00519"></span><span class="lineno"> 519</span>
<span class="keyword">const</span> qreal height =
m_flickable-\>height();

</div>

<div class="line">

<span id="l00520"></span><span class="lineno"> 520</span>
<span class="keyword">const</span> qreal contentWidth =
m_flickable-\>property(<span class="stringliteral">"contentWidth"</span>).toReal();

</div>

<div class="line">

<span id="l00521"></span><span class="lineno"> 521</span>
<span class="keyword">const</span> qreal contentHeight =
m_flickable-\>property(<span class="stringliteral">"contentHeight"</span>).toReal();

</div>

<div class="line">

<span id="l00522"></span><span class="lineno"> 522</span>
<span class="keyword">const</span> qreal contentX =
m_flickable-\>property(<span class="stringliteral">"contentX"</span>).toReal();

</div>

<div class="line">

<span id="l00523"></span><span class="lineno"> 523</span>
<span class="keyword">const</span> qreal contentY =
m_flickable-\>property(<span class="stringliteral">"contentY"</span>).toReal();

</div>

<div class="line">

<span id="l00524"></span><span class="lineno"> 524</span>
<span class="keyword">const</span> qreal topMargin =
m_flickable-\>property(<span class="stringliteral">"topMargin"</span>).toReal();

</div>

<div class="line">

<span id="l00525"></span><span class="lineno"> 525</span>
<span class="keyword">const</span> qreal bottomMargin =
m_flickable-\>property(<span class="stringliteral">"bottomMargin"</span>).toReal();

</div>

<div class="line">

<span id="l00526"></span><span class="lineno"> 526</span>
<span class="keyword">const</span> qreal leftMargin =
m_flickable-\>property(<span class="stringliteral">"leftMargin"</span>).toReal();

</div>

<div class="line">

<span id="l00527"></span><span class="lineno"> 527</span>
<span class="keyword">const</span> qreal rightMargin =
m_flickable-\>property(<span class="stringliteral">"rightMargin"</span>).toReal();

</div>

<div class="line">

<span id="l00528"></span><span class="lineno"> 528</span>
<span class="keyword">const</span> qreal originX =
m_flickable-\>property(<span class="stringliteral">"originX"</span>).toReal();

</div>

<div class="line">

<span id="l00529"></span><span class="lineno"> 529</span>
<span class="keyword">const</span> qreal originY =
m_flickable-\>property(<span class="stringliteral">"originY"</span>).toReal();

</div>

<div class="line">

<span id="l00530"></span><span class="lineno"> 530</span>
<span class="keyword">const</span> qreal pageWidth = width -
leftMargin - rightMargin;

</div>

<div class="line">

<span id="l00531"></span><span class="lineno"> 531</span>
<span class="keyword">const</span> qreal pageHeight = height -
topMargin - bottomMargin;

</div>

<div class="line">

<span id="l00532"></span><span class="lineno"> 532</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
window = m_flickable-\>window();

</div>

<div class="line">

<span id="l00533"></span><span class="lineno"> 533</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
screen = window ? window-\>screen() :
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00534"></span><span class="lineno"> 534</span>
<span class="keyword">const</span> qreal devicePixelRatio = window !=
<span class="keyword">nullptr</span> ? window-\>devicePixelRatio() :
qGuiApp-\>devicePixelRatio();

</div>

<div class="line">

<span id="l00535"></span><span class="lineno"> 535</span>
<span class="keyword">const</span> qreal refreshRate = screen ?
screen-\>refreshRate() : 0;

</div>

<div class="line">

<span id="l00536"></span><span class="lineno"> 536</span>

</div>

<div class="line">

<span id="l00537"></span><span class="lineno"> 537</span>
<span class="comment">// HACK: Only transpose deltas when not using xcb
and wayland in order to not conflict with Qt internal transpose
transposing</span>

</div>

<div class="line">

<span id="l00538"></span><span class="lineno"> 538</span>
<span class="keywordflow">if</span> (modifiers &
m_defaultHorizontalScrollModifiers && qGuiApp-\>platformName() !=
QLatin1String(<span class="stringliteral">"xcb"</span>)

</div>

<div class="line">

<span id="l00539"></span><span class="lineno"> 539</span> &&
qGuiApp-\>platformName() !=
QLatin1String(<span class="stringliteral">"wayland"</span>)) {

</div>

<div class="line">

<span id="l00540"></span><span class="lineno"> 540</span> angleDelta =
angleDelta.transposed();

</div>

<div class="line">

<span id="l00541"></span><span class="lineno"> 541</span> pixelDelta =
pixelDelta.transposed();

</div>

<div class="line">

<span id="l00542"></span><span class="lineno"> 542</span> }

</div>

<div class="line">

<span id="l00543"></span><span class="lineno"> 543</span>

</div>

<div class="line">

<span id="l00544"></span><span class="lineno"> 544</span>
<span class="keyword">const</span> qreal xTicks = angleDelta.x() / 120;

</div>

<div class="line">

<span id="l00545"></span><span class="lineno"> 545</span>
<span class="keyword">const</span> qreal yTicks = angleDelta.y() / 120;

</div>

<div class="line">

<span id="l00546"></span><span class="lineno"> 546</span>
<span class="keywordtype">bool</span> scrolled =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00547"></span><span class="lineno"> 547</span>

</div>

<div class="line">

<span id="l00548"></span><span class="lineno"> 548</span>
<span class="keyword">auto</span> getChange =
\[<a href="classWheelHandler.html#a45a86f1a813aab790c4143d716490d67"
class="code hl_property">pageScrollModifiers</a> = modifiers &
m_pageScrollModifiers\](qreal ticks, qreal pixelDelta, qreal stepSize,
qreal pageSize) {

</div>

<div class="line">

<span id="l00549"></span><span class="lineno"> 549</span>
<span class="comment">// Use page size with pageScrollModifiers. Matches
QScrollBar, which uses QAbstractSlider behavior.</span>

</div>

<div class="line">

<span id="l00550"></span><span class="lineno"> 550</span>
<span class="keywordflow">if</span>
(<a href="classWheelHandler.html#a45a86f1a813aab790c4143d716490d67"
class="code hl_property">pageScrollModifiers</a>) {

</div>

<div class="line">

<span id="l00551"></span><span class="lineno"> 551</span>
<span class="keywordflow">return</span> qBound(-pageSize, ticks \*
pageSize, pageSize);

</div>

<div class="line">

<span id="l00552"></span><span class="lineno"> 552</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (pixelDelta != 0) {

</div>

<div class="line">

<span id="l00553"></span><span class="lineno"> 553</span>
<span class="keywordflow">return</span> pixelDelta;

</div>

<div class="line">

<span id="l00554"></span><span class="lineno"> 554</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00555"></span><span class="lineno"> 555</span>
<span class="keywordflow">return</span> ticks \* stepSize;

</div>

<div class="line">

<span id="l00556"></span><span class="lineno"> 556</span> }

</div>

<div class="line">

<span id="l00557"></span><span class="lineno"> 557</span> };

</div>

<div class="line">

<span id="l00558"></span><span class="lineno"> 558</span>

</div>

<div class="line">

<span id="l00559"></span><span class="lineno"> 559</span>
<span class="keyword">auto</span> getPosition =
\[devicePixelRatio\](qreal size,

</div>

<div class="line">

<span id="l00560"></span><span class="lineno"> 560</span> qreal
contentSize,

</div>

<div class="line">

<span id="l00561"></span><span class="lineno"> 561</span> qreal
contentPos,

</div>

<div class="line">

<span id="l00562"></span><span class="lineno"> 562</span> qreal
originPos,

</div>

<div class="line">

<span id="l00563"></span><span class="lineno"> 563</span> qreal
pageSize,

</div>

<div class="line">

<span id="l00564"></span><span class="lineno"> 564</span> qreal
leadingMargin,

</div>

<div class="line">

<span id="l00565"></span><span class="lineno"> 565</span> qreal
trailingMargin,

</div>

<div class="line">

<span id="l00566"></span><span class="lineno"> 566</span> qreal change,

</div>

<div class="line">

<span id="l00567"></span><span class="lineno"> 567</span>
<span class="keyword">const</span> QPropertyAnimation &animation) {

</div>

<div class="line">

<span id="l00568"></span><span class="lineno"> 568</span>
<span class="keywordflow">if</span> (contentSize \<= pageSize) {

</div>

<div class="line">

<span id="l00569"></span><span class="lineno"> 569</span>
<span class="keywordflow">return</span> contentPos;

</div>

<div class="line">

<span id="l00570"></span><span class="lineno"> 570</span> }

</div>

<div class="line">

<span id="l00571"></span><span class="lineno"> 571</span>

</div>

<div class="line">

<span id="l00572"></span><span class="lineno"> 572</span>
<span class="comment">// contentX and contentY use reversed signs from
what x and y would normally use, so flip the signs</span>

</div>

<div class="line">

<span id="l00573"></span><span class="lineno"> 573</span>

</div>

<div class="line">

<span id="l00574"></span><span class="lineno"> 574</span> qreal
minExtent = leadingMargin - originPos;

</div>

<div class="line">

<span id="l00575"></span><span class="lineno"> 575</span> qreal
maxExtent = size - (contentSize + trailingMargin + originPos);

</div>

<div class="line">

<span id="l00576"></span><span class="lineno"> 576</span> qreal
newContentPos = (animation.state() == QPropertyAnimation::Running ?
animation.endValue().toReal() : contentPos) - change;

</div>

<div class="line">

<span id="l00577"></span><span class="lineno"> 577</span>
<span class="comment">// bound the values without asserts</span>

</div>

<div class="line">

<span id="l00578"></span><span class="lineno"> 578</span> newContentPos
= std::max(-minExtent, std::min(newContentPos, -maxExtent));

</div>

<div class="line">

<span id="l00579"></span><span class="lineno"> 579</span>

</div>

<div class="line">

<span id="l00580"></span><span class="lineno"> 580</span>
<span class="comment">// Flickable::pixelAligned rounds the position, so
round to mimic that behavior.</span>

</div>

<div class="line">

<span id="l00581"></span><span class="lineno"> 581</span>
<span class="comment">// Rounding prevents fractional positioning from
causing text to be</span>

</div>

<div class="line">

<span id="l00582"></span><span class="lineno"> 582</span>
<span class="comment">// clipped off on the top and bottom.</span>

</div>

<div class="line">

<span id="l00583"></span><span class="lineno"> 583</span>
<span class="comment">// Multiply by devicePixelRatio before rounding
and divide by devicePixelRatio</span>

</div>

<div class="line">

<span id="l00584"></span><span class="lineno"> 584</span>
<span class="comment">// after to make position match pixels on the
screen more closely.</span>

</div>

<div class="line">

<span id="l00585"></span><span class="lineno"> 585</span>
<span class="keywordflow">return</span> std::round(newContentPos \*
devicePixelRatio) / devicePixelRatio;

</div>

<div class="line">

<span id="l00586"></span><span class="lineno"> 586</span> };

</div>

<div class="line">

<span id="l00587"></span><span class="lineno"> 587</span>

</div>

<div class="line">

<span id="l00588"></span><span class="lineno"> 588</span>
<span class="keyword">auto</span> setPosition =
\[<span class="keyword">this</span>, devicePixelRatio,
refreshRate\](qreal oldPos, qreal newPos, qreal stepSize,
<span class="keyword">const</span> <span class="keywordtype">char</span>
\*property, QPropertyAnimation &animation) {

</div>

<div class="line">

<span id="l00589"></span><span class="lineno"> 589</span>
animation.stop();

</div>

<div class="line">

<span id="l00590"></span><span class="lineno"> 590</span>
<span class="keywordflow">if</span> (oldPos == newPos) {

</div>

<div class="line">

<span id="l00591"></span><span class="lineno"> 591</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00592"></span><span class="lineno"> 592</span> }

</div>

<div class="line">

<span id="l00593"></span><span class="lineno"> 593</span>
<span class="keywordflow">if</span> (!m_settings-\>smoothScroll() \|\|
!m_engine \|\| refreshRate \<= 0) {

</div>

<div class="line">

<span id="l00594"></span><span class="lineno"> 594</span>
animation.setDuration(0);

</div>

<div class="line">

<span id="l00595"></span><span class="lineno"> 595</span>
m_flickable-\>setProperty(property, newPos);

</div>

<div class="line">

<span id="l00596"></span><span class="lineno"> 596</span>
<span class="keywordflow">return</span>
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00597"></span><span class="lineno"> 597</span> }

</div>

<div class="line">

<span id="l00598"></span><span class="lineno"> 598</span>

</div>

<div class="line">

<span id="l00599"></span><span class="lineno"> 599</span>
<span class="comment">// Can't use wheelEvent-\>deviceType() to
determine device type since</span>

</div>

<div class="line">

<span id="l00600"></span><span class="lineno"> 600</span>
<span class="comment">// on Wayland mouse is always regarded as
touchpad:</span>

</div>

<div class="line">

<span id="l00601"></span><span class="lineno"> 601</span>
<span class="comment">//
https://invent.kde.org/qt/qt/qtwayland/-/blob/e695a39519a7629c1549275a148cfb9ab99a07a9/src/client/qwaylandinputdevice.cpp#L445</span>

</div>

<div class="line">

<span id="l00602"></span><span class="lineno"> 602</span>
<span class="comment">// Mouse wheel can generate angle delta like 240,
360 and so on when</span>

</div>

<div class="line">

<span id="l00603"></span><span class="lineno"> 603</span>
<span class="comment">// scrolling very fast on some mice such as the
Logitech M150.</span>

</div>

<div class="line">

<span id="l00604"></span><span class="lineno"> 604</span>
<span class="comment">// Mice with hi-res mouse wheels such as the
Logitech MX Master 3 can</span>

</div>

<div class="line">

<span id="l00605"></span><span class="lineno"> 605</span>
<span class="comment">// generate angle deltas as small as 16.</span>

</div>

<div class="line">

<span id="l00606"></span><span class="lineno"> 606</span>
<span class="comment">// On X11, trackpads can also generate very fine
angle deltas.</span>

</div>

<div class="line">

<span id="l00607"></span><span class="lineno"> 607</span>

</div>

<div class="line">

<span id="l00608"></span><span class="lineno"> 608</span>
<span class="comment">// Duration is based on the duration and movement
for 120 angle delta.</span>

</div>

<div class="line">

<span id="l00609"></span><span class="lineno"> 609</span>
<span class="comment">// Shorten duration for smaller movements, limit
duration for big movements.</span>

</div>

<div class="line">

<span id="l00610"></span><span class="lineno"> 610</span>
<span class="comment">// We don't want fine deltas to feel extra slow
and fast scrolling should still feel fast.</span>

</div>

<div class="line">

<span id="l00611"></span><span class="lineno"> 611</span>
<span class="comment">// Minimum 3 frames for a 60hz display if delta \>
2 physical pixels</span>

</div>

<div class="line">

<span id="l00612"></span><span class="lineno"> 612</span>
<span class="comment">// (start already rendered -\> 1/3 rendered -\>
2/3 rendered -\> end rendered).</span>

</div>

<div class="line">

<span id="l00613"></span><span class="lineno"> 613</span>
<span class="comment">// Skip animation if \<= 2 real frames for low
refresh rate screens.</span>

</div>

<div class="line">

<span id="l00614"></span><span class="lineno"> 614</span>
<span class="comment">// Otherwise, we don't scale the duration based on
refresh rate or</span>

</div>

<div class="line">

<span id="l00615"></span><span class="lineno"> 615</span>
<span class="comment">// device pixel ratio to avoid making the
animation unexpectedly</span>

</div>

<div class="line">

<span id="l00616"></span><span class="lineno"> 616</span>
<span class="comment">// longer or shorter on different screens.</span>

</div>

<div class="line">

<span id="l00617"></span><span class="lineno"> 617</span>

</div>

<div class="line">

<span id="l00618"></span><span class="lineno"> 618</span> qreal
absPixelDelta = std::abs(newPos - oldPos);

</div>

<div class="line">

<span id="l00619"></span><span class="lineno"> 619</span>
<span class="keywordtype">int</span> duration = absPixelDelta \*
devicePixelRatio \> 2 <span class="comment">//</span>

</div>

<div class="line">

<span id="l00620"></span><span class="lineno"> 620</span> ?
std::max(qCeil(1000.0 / 60.0 \* 3), std::min(qRound(absPixelDelta \*
m_units-\>longDuration() / stepSize), m_units-\>longDuration()))

</div>

<div class="line">

<span id="l00621"></span><span class="lineno"> 621</span> : 0;

</div>

<div class="line">

<span id="l00622"></span><span class="lineno"> 622</span>
animation.setDuration(duration \<= qCeil(1000.0 / refreshRate \* 2) ? 0
: duration);

</div>

<div class="line">

<span id="l00623"></span><span class="lineno"> 623</span>
<span class="keywordflow">if</span> (animation.duration() \> 0) {

</div>

<div class="line">

<span id="l00624"></span><span class="lineno"> 624</span>
animation.setStartValue(oldPos);

</div>

<div class="line">

<span id="l00625"></span><span class="lineno"> 625</span>
animation.setEndValue(newPos);

</div>

<div class="line">

<span id="l00626"></span><span class="lineno"> 626</span>
animation.start(QAbstractAnimation::KeepWhenStopped);

</div>

<div class="line">

<span id="l00627"></span><span class="lineno"> 627</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00628"></span><span class="lineno"> 628</span>
m_flickable-\>setProperty(property, newPos);

</div>

<div class="line">

<span id="l00629"></span><span class="lineno"> 629</span> }

</div>

<div class="line">

<span id="l00630"></span><span class="lineno"> 630</span>
<span class="keywordflow">return</span>
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00631"></span><span class="lineno"> 631</span> };

</div>

<div class="line">

<span id="l00632"></span><span class="lineno"> 632</span>

</div>

<div class="line">

<span id="l00633"></span><span class="lineno"> 633</span> qreal xChange
= getChange(xTicks, pixelDelta.x(), m_horizontalStepSize, pageWidth);

</div>

<div class="line">

<span id="l00634"></span><span class="lineno"> 634</span> qreal
newContentX = getPosition(width, contentWidth, contentX, originX,
pageWidth, leftMargin, rightMargin, xChange, m_xScrollAnimation);

</div>

<div class="line">

<span id="l00635"></span><span class="lineno"> 635</span>

</div>

<div class="line">

<span id="l00636"></span><span class="lineno"> 636</span> qreal yChange
= getChange(yTicks, pixelDelta.y(), m_verticalStepSize, pageHeight);

</div>

<div class="line">

<span id="l00637"></span><span class="lineno"> 637</span> qreal
newContentY = getPosition(height, contentHeight, contentY, originY,
pageHeight, topMargin, bottomMargin, yChange, m_yScrollAnimation);

</div>

<div class="line">

<span id="l00638"></span><span class="lineno"> 638</span>

</div>

<div class="line">

<span id="l00639"></span><span class="lineno"> 639</span>
<span class="comment">// Don't use \`\|\|\` because we need the position
to be set for contentX and contentY.</span>

</div>

<div class="line">

<span id="l00640"></span><span class="lineno"> 640</span> scrolled \|=
setPosition(contentX, newContentX, m_horizontalStepSize,
<span class="stringliteral">"contentX"</span>, m_xScrollAnimation);

</div>

<div class="line">

<span id="l00641"></span><span class="lineno"> 641</span> scrolled \|=
setPosition(contentY, newContentY, m_verticalStepSize,
<span class="stringliteral">"contentY"</span>, m_yScrollAnimation);

</div>

<div class="line">

<span id="l00642"></span><span class="lineno"> 642</span>

</div>

<div class="line">

<span id="l00643"></span><span class="lineno"> 643</span>
<span class="keywordflow">return</span> scrolled;

</div>

<div class="line">

<span id="l00644"></span><span class="lineno"> 644</span>}

</div>

<div class="line">

<span id="l00645"></span><span class="lineno"> 645</span>

</div>

<div id="foldopen00646" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00646"></span><span class="lineno">
<a href="classWheelHandler.html#ab943e43e5785b17a8256699389cac7b3"
class="line">646</a></span><span class="keywordtype">bool</span>
<a href="classWheelHandler.html#ab943e43e5785b17a8256699389cac7b3"
class="code hl_function">WheelHandler::scrollUp</a>(qreal stepSize)

</div>

<div class="line">

<span id="l00647"></span><span class="lineno"> 647</span>{

</div>

<div class="line">

<span id="l00648"></span><span class="lineno"> 648</span>
<span class="keywordflow">if</span> (qFuzzyIsNull(stepSize)) {

</div>

<div class="line">

<span id="l00649"></span><span class="lineno"> 649</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00650"></span><span class="lineno"> 650</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (stepSize \< 0) {

</div>

<div class="line">

<span id="l00651"></span><span class="lineno"> 651</span> stepSize =
m_verticalStepSize;

</div>

<div class="line">

<span id="l00652"></span><span class="lineno"> 652</span> }

</div>

<div class="line">

<span id="l00653"></span><span class="lineno"> 653</span>
<span class="comment">// contentY uses reversed sign</span>

</div>

<div class="line">

<span id="l00654"></span><span class="lineno"> 654</span>
<span class="keywordflow">return</span> scrollFlickable(QPointF(0,
stepSize));

</div>

<div class="line">

<span id="l00655"></span><span class="lineno"> 655</span>}

</div>

</div>

<div class="line">

<span id="l00656"></span><span class="lineno"> 656</span>

</div>

<div id="foldopen00657" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00657"></span><span class="lineno">
<a href="classWheelHandler.html#a7b1fd0eb8e508680460c83972e1dcc49"
class="line">657</a></span><span class="keywordtype">bool</span>
<a href="classWheelHandler.html#a7b1fd0eb8e508680460c83972e1dcc49"
class="code hl_function">WheelHandler::scrollDown</a>(qreal stepSize)

</div>

<div class="line">

<span id="l00658"></span><span class="lineno"> 658</span>{

</div>

<div class="line">

<span id="l00659"></span><span class="lineno"> 659</span>
<span class="keywordflow">if</span> (qFuzzyIsNull(stepSize)) {

</div>

<div class="line">

<span id="l00660"></span><span class="lineno"> 660</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00661"></span><span class="lineno"> 661</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (stepSize \< 0) {

</div>

<div class="line">

<span id="l00662"></span><span class="lineno"> 662</span> stepSize =
m_verticalStepSize;

</div>

<div class="line">

<span id="l00663"></span><span class="lineno"> 663</span> }

</div>

<div class="line">

<span id="l00664"></span><span class="lineno"> 664</span>
<span class="comment">// contentY uses reversed sign</span>

</div>

<div class="line">

<span id="l00665"></span><span class="lineno"> 665</span>
<span class="keywordflow">return</span> scrollFlickable(QPointF(0,
-stepSize));

</div>

<div class="line">

<span id="l00666"></span><span class="lineno"> 666</span>}

</div>

</div>

<div class="line">

<span id="l00667"></span><span class="lineno"> 667</span>

</div>

<div id="foldopen00668" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00668"></span><span class="lineno">
<a href="classWheelHandler.html#adafa43c30011576f13d336c69ba3d4ac"
class="line">668</a></span><span class="keywordtype">bool</span>
<a href="classWheelHandler.html#adafa43c30011576f13d336c69ba3d4ac"
class="code hl_function">WheelHandler::scrollLeft</a>(qreal stepSize)

</div>

<div class="line">

<span id="l00669"></span><span class="lineno"> 669</span>{

</div>

<div class="line">

<span id="l00670"></span><span class="lineno"> 670</span>
<span class="keywordflow">if</span> (qFuzzyIsNull(stepSize)) {

</div>

<div class="line">

<span id="l00671"></span><span class="lineno"> 671</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00672"></span><span class="lineno"> 672</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (stepSize \< 0) {

</div>

<div class="line">

<span id="l00673"></span><span class="lineno"> 673</span> stepSize =
m_horizontalStepSize;

</div>

<div class="line">

<span id="l00674"></span><span class="lineno"> 674</span> }

</div>

<div class="line">

<span id="l00675"></span><span class="lineno"> 675</span>
<span class="comment">// contentX uses reversed sign</span>

</div>

<div class="line">

<span id="l00676"></span><span class="lineno"> 676</span>
<span class="keywordflow">return</span> scrollFlickable(QPoint(stepSize,
0));

</div>

<div class="line">

<span id="l00677"></span><span class="lineno"> 677</span>}

</div>

</div>

<div class="line">

<span id="l00678"></span><span class="lineno"> 678</span>

</div>

<div id="foldopen00679" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00679"></span><span class="lineno">
<a href="classWheelHandler.html#a871e0d043e145ab713782b5f7ed21fd5"
class="line">679</a></span><span class="keywordtype">bool</span>
<a href="classWheelHandler.html#a871e0d043e145ab713782b5f7ed21fd5"
class="code hl_function">WheelHandler::scrollRight</a>(qreal stepSize)

</div>

<div class="line">

<span id="l00680"></span><span class="lineno"> 680</span>{

</div>

<div class="line">

<span id="l00681"></span><span class="lineno"> 681</span>
<span class="keywordflow">if</span> (qFuzzyIsNull(stepSize)) {

</div>

<div class="line">

<span id="l00682"></span><span class="lineno"> 682</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00683"></span><span class="lineno"> 683</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (stepSize \< 0) {

</div>

<div class="line">

<span id="l00684"></span><span class="lineno"> 684</span> stepSize =
m_horizontalStepSize;

</div>

<div class="line">

<span id="l00685"></span><span class="lineno"> 685</span> }

</div>

<div class="line">

<span id="l00686"></span><span class="lineno"> 686</span>
<span class="comment">// contentX uses reversed sign</span>

</div>

<div class="line">

<span id="l00687"></span><span class="lineno"> 687</span>
<span class="keywordflow">return</span>
scrollFlickable(QPoint(-stepSize, 0));

</div>

<div class="line">

<span id="l00688"></span><span class="lineno"> 688</span>}

</div>

</div>

<div class="line">

<span id="l00689"></span><span class="lineno"> 689</span>

</div>

<div class="line">

<span id="l00690"></span><span class="lineno">
690</span><span class="keywordtype">bool</span>
WheelHandler::eventFilter(QObject \*watched, QEvent \*event)

</div>

<div class="line">

<span id="l00691"></span><span class="lineno"> 691</span>{

</div>

<div class="line">

<span id="l00692"></span><span class="lineno"> 692</span>
<span class="keyword">auto</span> item = qobject_cast\<QQuickItem
\*\>(watched);

</div>

<div class="line">

<span id="l00693"></span><span class="lineno"> 693</span>
<span class="keywordflow">if</span> (!item \|\| !item-\>isEnabled()) {

</div>

<div class="line">

<span id="l00694"></span><span class="lineno"> 694</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00695"></span><span class="lineno"> 695</span> }

</div>

<div class="line">

<span id="l00696"></span><span class="lineno"> 696</span>

</div>

<div class="line">

<span id="l00697"></span><span class="lineno"> 697</span>
<span class="comment">// We only process keyboard events for
QQuickScrollView.</span>

</div>

<div class="line">

<span id="l00698"></span><span class="lineno"> 698</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
eventType = <span class="keyword">event</span>-\>type();

</div>

<div class="line">

<span id="l00699"></span><span class="lineno"> 699</span>
<span class="keywordflow">if</span> (item == m_scrollView && eventType
!= QEvent::KeyPress && eventType != QEvent::KeyRelease) {

</div>

<div class="line">

<span id="l00700"></span><span class="lineno"> 700</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00701"></span><span class="lineno"> 701</span> }

</div>

<div class="line">

<span id="l00702"></span><span class="lineno"> 702</span>

</div>

<div class="line">

<span id="l00703"></span><span class="lineno"> 703</span> qreal
contentWidth = 0;

</div>

<div class="line">

<span id="l00704"></span><span class="lineno"> 704</span> qreal
contentHeight = 0;

</div>

<div class="line">

<span id="l00705"></span><span class="lineno"> 705</span> qreal
pageWidth = 0;

</div>

<div class="line">

<span id="l00706"></span><span class="lineno"> 706</span> qreal
pageHeight = 0;

</div>

<div class="line">

<span id="l00707"></span><span class="lineno"> 707</span>
<span class="keywordflow">if</span> (m_flickable) {

</div>

<div class="line">

<span id="l00708"></span><span class="lineno"> 708</span> contentWidth =
m_flickable-\>property(<span class="stringliteral">"contentWidth"</span>).toReal();

</div>

<div class="line">

<span id="l00709"></span><span class="lineno"> 709</span> contentHeight
=
m_flickable-\>property(<span class="stringliteral">"contentHeight"</span>).toReal();

</div>

<div class="line">

<span id="l00710"></span><span class="lineno"> 710</span> pageWidth =
m_flickable-\>width() -
m_flickable-\>property(<span class="stringliteral">"leftMargin"</span>).toReal() -
m_flickable-\>property(<span class="stringliteral">"rightMargin"</span>).toReal();

</div>

<div class="line">

<span id="l00711"></span><span class="lineno"> 711</span> pageHeight =
m_flickable-\>height() -
m_flickable-\>property(<span class="stringliteral">"topMargin"</span>).toReal() -
m_flickable-\>property(<span class="stringliteral">"bottomMargin"</span>).toReal();

</div>

<div class="line">

<span id="l00712"></span><span class="lineno"> 712</span> }

</div>

<div class="line">

<span id="l00713"></span><span class="lineno"> 713</span>

</div>

<div class="line">

<span id="l00714"></span><span class="lineno"> 714</span>
<span class="comment">// The code handling touch, mouse and hover events
is mostly copied/adapted from
QQuickScrollView::childMouseEventFilter()</span>

</div>

<div class="line">

<span id="l00715"></span><span class="lineno"> 715</span>
<span class="keywordflow">switch</span> (eventType) {

</div>

<div class="line">

<span id="l00716"></span><span class="lineno"> 716</span>
<span class="keywordflow">case</span> QEvent::Wheel: {

</div>

<div class="line">

<span id="l00717"></span><span class="lineno"> 717</span>
<span class="comment">// QQuickScrollBar::interactive handling Matches
behavior in QQuickScrollView::eventFilter()</span>

</div>

<div class="line">

<span id="l00718"></span><span class="lineno"> 718</span>
<span class="keywordflow">if</span> (m_filterMouseEvents) {

</div>

<div class="line">

<span id="l00719"></span><span class="lineno"> 719</span>
<span class="keywordflow">if</span> (m_verticalScrollBar) {

</div>

<div class="line">

<span id="l00720"></span><span class="lineno"> 720</span>
m_verticalScrollBar-\>setProperty(<span class="stringliteral">"interactive"</span>,
<span class="keyword">true</span>);

</div>

<div class="line">

<span id="l00721"></span><span class="lineno"> 721</span> }

</div>

<div class="line">

<span id="l00722"></span><span class="lineno"> 722</span>
<span class="keywordflow">if</span> (m_horizontalScrollBar) {

</div>

<div class="line">

<span id="l00723"></span><span class="lineno"> 723</span>
m_horizontalScrollBar-\>setProperty(<span class="stringliteral">"interactive"</span>,
<span class="keyword">true</span>);

</div>

<div class="line">

<span id="l00724"></span><span class="lineno"> 724</span> }

</div>

<div class="line">

<span id="l00725"></span><span class="lineno"> 725</span> }

</div>

<div class="line">

<span id="l00726"></span><span class="lineno"> 726</span> QWheelEvent
\*wheelEvent = <span class="keyword">static_cast\<</span>QWheelEvent
\*<span class="keyword">\></span>(event);

</div>

<div class="line">

<span id="l00727"></span><span class="lineno"> 727</span>

</div>

<div class="line">

<span id="l00728"></span><span class="lineno"> 728</span>
<span class="comment">// NOTE: On X11 with libinput, pixelDelta is
identical to angleDelta when using a mouse that shouldn't use
pixelDelta.</span>

</div>

<div class="line">

<span id="l00729"></span><span class="lineno"> 729</span>
<span class="comment">// If faulty pixelDelta, reset pixelDelta to
(0,0).</span>

</div>

<div class="line">

<span id="l00730"></span><span class="lineno"> 730</span>
<span class="keywordflow">if</span> (wheelEvent-\>pixelDelta() ==
wheelEvent-\>angleDelta()) {

</div>

<div class="line">

<span id="l00731"></span><span class="lineno"> 731</span>
<span class="comment">// In order to change any of the data, we have to
create a whole new QWheelEvent from its constructor.</span>

</div>

<div class="line">

<span id="l00732"></span><span class="lineno"> 732</span> QWheelEvent
newWheelEvent(wheelEvent-\>position(),

</div>

<div class="line">

<span id="l00733"></span><span class="lineno"> 733</span>
wheelEvent-\>globalPosition(),

</div>

<div class="line">

<span id="l00734"></span><span class="lineno"> 734</span> QPoint(0, 0),
<span class="comment">// pixelDelta</span>

</div>

<div class="line">

<span id="l00735"></span><span class="lineno"> 735</span>
wheelEvent-\>angleDelta(),

</div>

<div class="line">

<span id="l00736"></span><span class="lineno"> 736</span>
wheelEvent-\>buttons(),

</div>

<div class="line">

<span id="l00737"></span><span class="lineno"> 737</span>
wheelEvent-\>modifiers(),

</div>

<div class="line">

<span id="l00738"></span><span class="lineno"> 738</span>
wheelEvent-\>phase(),

</div>

<div class="line">

<span id="l00739"></span><span class="lineno"> 739</span>
wheelEvent-\>inverted(),

</div>

<div class="line">

<span id="l00740"></span><span class="lineno"> 740</span>
wheelEvent-\>source());

</div>

<div class="line">

<span id="l00741"></span><span class="lineno"> 741</span>
m_kirigamiWheelEvent.initializeFromEvent(&newWheelEvent);

</div>

<div class="line">

<span id="l00742"></span><span class="lineno"> 742</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00743"></span><span class="lineno"> 743</span>
m_kirigamiWheelEvent.initializeFromEvent(wheelEvent);

</div>

<div class="line">

<span id="l00744"></span><span class="lineno"> 744</span> }

</div>

<div class="line">

<span id="l00745"></span><span class="lineno"> 745</span>

</div>

<div class="line">

<span id="l00746"></span><span class="lineno"> 746</span> Q_EMIT
<a href="classWheelHandler.html#a8ca2b54366cc72d572001cd2ba9c2616"
class="code hl_signal">wheel</a>(&m_kirigamiWheelEvent);

</div>

<div class="line">

<span id="l00747"></span><span class="lineno"> 747</span>

</div>

<div class="line">

<span id="l00748"></span><span class="lineno"> 748</span>
<span class="keywordflow">if</span> (m_wheelEvents.count() \> 6) {

</div>

<div class="line">

<span id="l00749"></span><span class="lineno"> 749</span>
m_wheelEvents.dequeue();

</div>

<div class="line">

<span id="l00750"></span><span class="lineno"> 750</span>
m_timestamps.dequeue();

</div>

<div class="line">

<span id="l00751"></span><span class="lineno"> 751</span> }

</div>

<div class="line">

<span id="l00752"></span><span class="lineno"> 752</span>
<span class="keywordflow">if</span> (m_wheelEvents.count() \> 2 &&
wheelEvent-\>isEndEvent()) {

</div>

<div class="line">

<span id="l00753"></span><span class="lineno"> 753</span>
startInertiaScrolling();

</div>

<div class="line">

<span id="l00754"></span><span class="lineno"> 754</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00755"></span><span class="lineno"> 755</span>
m_wheelEvents.enqueue(wheelEvent-\>pixelDelta());

</div>

<div class="line">

<span id="l00756"></span><span class="lineno"> 756</span>
m_timestamps.enqueue(wheelEvent-\>timestamp());

</div>

<div class="line">

<span id="l00757"></span><span class="lineno"> 757</span> }

</div>

<div class="line">

<span id="l00758"></span><span class="lineno"> 758</span>

</div>

<div class="line">

<span id="l00759"></span><span class="lineno"> 759</span>
<span class="keywordflow">if</span> (m_kirigamiWheelEvent.isAccepted())
{

</div>

<div class="line">

<span id="l00760"></span><span class="lineno"> 760</span>
<span class="keywordflow">return</span>
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00761"></span><span class="lineno"> 761</span> }

</div>

<div class="line">

<span id="l00762"></span><span class="lineno"> 762</span>

</div>

<div class="line">

<span id="l00763"></span><span class="lineno"> 763</span>
<span class="keywordtype">bool</span> scrolled =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00764"></span><span class="lineno"> 764</span>
<span class="keywordflow">if</span> (m_scrollFlickableTarget \|\|
(contentHeight \<= pageHeight && contentWidth \<= pageWidth)) {

</div>

<div class="line">

<span id="l00765"></span><span class="lineno"> 765</span>
<span class="comment">// Don't use pixelDelta from the event unless
angleDelta is not available</span>

</div>

<div class="line">

<span id="l00766"></span><span class="lineno"> 766</span>
<span class="comment">// because scrolling by pixelDelta is too slow on
Wayland with libinput.</span>

</div>

<div class="line">

<span id="l00767"></span><span class="lineno"> 767</span> QPointF
pixelDelta = m_kirigamiWheelEvent.angleDelta().isNull() ?
m_kirigamiWheelEvent.pixelDelta() : QPoint(0, 0);

</div>

<div class="line">

<span id="l00768"></span><span class="lineno"> 768</span> scrolled =
scrollFlickable(pixelDelta, m_kirigamiWheelEvent.angleDelta(),
Qt::KeyboardModifiers(m_kirigamiWheelEvent.modifiers()));

</div>

<div class="line">

<span id="l00769"></span><span class="lineno"> 769</span> }

</div>

<div class="line">

<span id="l00770"></span><span class="lineno"> 770</span>
setScrolling(scrolled);

</div>

<div class="line">

<span id="l00771"></span><span class="lineno"> 771</span>

</div>

<div class="line">

<span id="l00772"></span><span class="lineno"> 772</span>
<span class="comment">// NOTE: Wheel events created by touchpad gestures
with pixel deltas will cause scrolling to jump back</span>

</div>

<div class="line">

<span id="l00773"></span><span class="lineno"> 773</span>
<span class="comment">// to where scrolling started unless the event is
always accepted before it reaches the Flickable.</span>

</div>

<div class="line">

<span id="l00774"></span><span class="lineno"> 774</span>
<span class="keywordtype">bool</span> flickableWillUseGestureScrolling =
!(wheelEvent-\>source() == Qt::MouseEventNotSynthesized \|\|
wheelEvent-\>pixelDelta().isNull());

</div>

<div class="line">

<span id="l00775"></span><span class="lineno"> 775</span>
<span class="keywordflow">return</span> scrolled \|\| m_blockTargetWheel
\|\| flickableWillUseGestureScrolling;

</div>

<div class="line">

<span id="l00776"></span><span class="lineno"> 776</span> }

</div>

<div class="line">

<span id="l00777"></span><span class="lineno"> 777</span>

</div>

<div class="line">

<span id="l00778"></span><span class="lineno"> 778</span>
<span class="keywordflow">case</span> QEvent::TouchBegin: {

</div>

<div class="line">

<span id="l00779"></span><span class="lineno"> 779</span> m_wasTouched =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00780"></span><span class="lineno"> 780</span>
<span class="keywordflow">if</span> (!m_filterMouseEvents) {

</div>

<div class="line">

<span id="l00781"></span><span class="lineno"> 781</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00782"></span><span class="lineno"> 782</span> }

</div>

<div class="line">

<span id="l00783"></span><span class="lineno"> 783</span>
<span class="keywordflow">if</span> (m_verticalScrollBar) {

</div>

<div class="line">

<span id="l00784"></span><span class="lineno"> 784</span>
m_verticalScrollBar-\>setProperty(<span class="stringliteral">"interactive"</span>,
<span class="keyword">false</span>);

</div>

<div class="line">

<span id="l00785"></span><span class="lineno"> 785</span> }

</div>

<div class="line">

<span id="l00786"></span><span class="lineno"> 786</span>
<span class="keywordflow">if</span> (m_horizontalScrollBar) {

</div>

<div class="line">

<span id="l00787"></span><span class="lineno"> 787</span>
m_horizontalScrollBar-\>setProperty(<span class="stringliteral">"interactive"</span>,
<span class="keyword">false</span>);

</div>

<div class="line">

<span id="l00788"></span><span class="lineno"> 788</span> }

</div>

<div class="line">

<span id="l00789"></span><span class="lineno"> 789</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00790"></span><span class="lineno"> 790</span> }

</div>

<div class="line">

<span id="l00791"></span><span class="lineno"> 791</span>

</div>

<div class="line">

<span id="l00792"></span><span class="lineno"> 792</span>
<span class="keywordflow">case</span> QEvent::TouchEnd: {

</div>

<div class="line">

<span id="l00793"></span><span class="lineno"> 793</span> m_wasTouched =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00794"></span><span class="lineno"> 794</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00795"></span><span class="lineno"> 795</span> }

</div>

<div class="line">

<span id="l00796"></span><span class="lineno"> 796</span>

</div>

<div class="line">

<span id="l00797"></span><span class="lineno"> 797</span>
<span class="keywordflow">case</span> QEvent::MouseButtonPress: {

</div>

<div class="line">

<span id="l00798"></span><span class="lineno"> 798</span>
<span class="comment">// NOTE: Flickable does not handle touch events,
only synthesized mouse events</span>

</div>

<div class="line">

<span id="l00799"></span><span class="lineno"> 799</span> m_wasTouched =
<span class="keyword">static_cast\<</span>QMouseEvent
\*<span class="keyword">\></span>(event)-\>source() !=
Qt::MouseEventNotSynthesized;

</div>

<div class="line">

<span id="l00800"></span><span class="lineno"> 800</span>
<span class="keywordflow">if</span> (!m_filterMouseEvents) {

</div>

<div class="line">

<span id="l00801"></span><span class="lineno"> 801</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00802"></span><span class="lineno"> 802</span> }

</div>

<div class="line">

<span id="l00803"></span><span class="lineno"> 803</span>
<span class="keywordflow">if</span> (!m_wasTouched) {

</div>

<div class="line">

<span id="l00804"></span><span class="lineno"> 804</span>
<span class="keywordflow">if</span> (m_verticalScrollBar) {

</div>

<div class="line">

<span id="l00805"></span><span class="lineno"> 805</span>
m_verticalScrollBar-\>setProperty(<span class="stringliteral">"interactive"</span>,
<span class="keyword">true</span>);

</div>

<div class="line">

<span id="l00806"></span><span class="lineno"> 806</span> }

</div>

<div class="line">

<span id="l00807"></span><span class="lineno"> 807</span>
<span class="keywordflow">if</span> (m_horizontalScrollBar) {

</div>

<div class="line">

<span id="l00808"></span><span class="lineno"> 808</span>
m_horizontalScrollBar-\>setProperty(<span class="stringliteral">"interactive"</span>,
<span class="keyword">true</span>);

</div>

<div class="line">

<span id="l00809"></span><span class="lineno"> 809</span> }

</div>

<div class="line">

<span id="l00810"></span><span class="lineno"> 810</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00811"></span><span class="lineno"> 811</span> }

</div>

<div class="line">

<span id="l00812"></span><span class="lineno"> 812</span>
<span class="keywordflow">return</span> !m_wasTouched && item ==
m_flickable;

</div>

<div class="line">

<span id="l00813"></span><span class="lineno"> 813</span> }

</div>

<div class="line">

<span id="l00814"></span><span class="lineno"> 814</span>

</div>

<div class="line">

<span id="l00815"></span><span class="lineno"> 815</span>
<span class="keywordflow">case</span> QEvent::MouseMove:

</div>

<div class="line">

<span id="l00816"></span><span class="lineno"> 816</span>
<span class="keywordflow">case</span> QEvent::MouseButtonRelease: {

</div>

<div class="line">

<span id="l00817"></span><span class="lineno"> 817</span>
setScrolling(<span class="keyword">false</span>);

</div>

<div class="line">

<span id="l00818"></span><span class="lineno"> 818</span>
<span class="keywordflow">if</span> (!m_filterMouseEvents) {

</div>

<div class="line">

<span id="l00819"></span><span class="lineno"> 819</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00820"></span><span class="lineno"> 820</span> }

</div>

<div class="line">

<span id="l00821"></span><span class="lineno"> 821</span>
<span class="keywordflow">if</span>
(<span class="keyword">static_cast\<</span>QMouseEvent
\*<span class="keyword">\></span>(event)-\>source() ==
Qt::MouseEventNotSynthesized && item == m_flickable) {

</div>

<div class="line">

<span id="l00822"></span><span class="lineno"> 822</span>
<span class="keywordflow">return</span>
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00823"></span><span class="lineno"> 823</span> }

</div>

<div class="line">

<span id="l00824"></span><span class="lineno"> 824</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00825"></span><span class="lineno"> 825</span> }

</div>

<div class="line">

<span id="l00826"></span><span class="lineno"> 826</span>

</div>

<div class="line">

<span id="l00827"></span><span class="lineno"> 827</span>
<span class="keywordflow">case</span> QEvent::HoverEnter:

</div>

<div class="line">

<span id="l00828"></span><span class="lineno"> 828</span>
<span class="keywordflow">case</span> QEvent::HoverMove: {

</div>

<div class="line">

<span id="l00829"></span><span class="lineno"> 829</span>
<span class="keywordflow">if</span> (!m_filterMouseEvents) {

</div>

<div class="line">

<span id="l00830"></span><span class="lineno"> 830</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00831"></span><span class="lineno"> 831</span> }

</div>

<div class="line">

<span id="l00832"></span><span class="lineno"> 832</span>
<span class="keywordflow">if</span> (m_wasTouched && (item ==
m_verticalScrollBar \|\| item == m_horizontalScrollBar)) {

</div>

<div class="line">

<span id="l00833"></span><span class="lineno"> 833</span>
<span class="keywordflow">if</span> (m_verticalScrollBar) {

</div>

<div class="line">

<span id="l00834"></span><span class="lineno"> 834</span>
m_verticalScrollBar-\>setProperty(<span class="stringliteral">"interactive"</span>,
<span class="keyword">true</span>);

</div>

<div class="line">

<span id="l00835"></span><span class="lineno"> 835</span> }

</div>

<div class="line">

<span id="l00836"></span><span class="lineno"> 836</span>
<span class="keywordflow">if</span> (m_horizontalScrollBar) {

</div>

<div class="line">

<span id="l00837"></span><span class="lineno"> 837</span>
m_horizontalScrollBar-\>setProperty(<span class="stringliteral">"interactive"</span>,
<span class="keyword">true</span>);

</div>

<div class="line">

<span id="l00838"></span><span class="lineno"> 838</span> }

</div>

<div class="line">

<span id="l00839"></span><span class="lineno"> 839</span> }

</div>

<div class="line">

<span id="l00840"></span><span class="lineno"> 840</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00841"></span><span class="lineno"> 841</span> }

</div>

<div class="line">

<span id="l00842"></span><span class="lineno"> 842</span>

</div>

<div class="line">

<span id="l00843"></span><span class="lineno"> 843</span>
<span class="keywordflow">case</span> QEvent::KeyPress: {

</div>

<div class="line">

<span id="l00844"></span><span class="lineno"> 844</span>
<span class="keywordflow">if</span> (!m_keyNavigationEnabled) {

</div>

<div class="line">

<span id="l00845"></span><span class="lineno"> 845</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00846"></span><span class="lineno"> 846</span> }

</div>

<div class="line">

<span id="l00847"></span><span class="lineno"> 847</span> QKeyEvent
\*keyEvent = <span class="keyword">static_cast\<</span>QKeyEvent
\*<span class="keyword">\></span>(event);

</div>

<div class="line">

<span id="l00848"></span><span class="lineno"> 848</span>
<span class="keywordtype">bool</span> horizontalScroll =
keyEvent-\>modifiers() & m_defaultHorizontalScrollModifiers;

</div>

<div class="line">

<span id="l00849"></span><span class="lineno"> 849</span>
<span class="keywordflow">switch</span> (keyEvent-\>key()) {

</div>

<div class="line">

<span id="l00850"></span><span class="lineno"> 850</span>
<span class="keywordflow">case</span> Qt::Key_Up:

</div>

<div class="line">

<span id="l00851"></span><span class="lineno"> 851</span>
<span class="keywordflow">return</span>
<a href="classWheelHandler.html#ab943e43e5785b17a8256699389cac7b3"
class="code hl_function">scrollUp</a>();

</div>

<div class="line">

<span id="l00852"></span><span class="lineno"> 852</span>
<span class="keywordflow">case</span> Qt::Key_Down:

</div>

<div class="line">

<span id="l00853"></span><span class="lineno"> 853</span>
<span class="keywordflow">return</span>
<a href="classWheelHandler.html#a7b1fd0eb8e508680460c83972e1dcc49"
class="code hl_function">scrollDown</a>();

</div>

<div class="line">

<span id="l00854"></span><span class="lineno"> 854</span>
<span class="keywordflow">case</span> Qt::Key_Left:

</div>

<div class="line">

<span id="l00855"></span><span class="lineno"> 855</span>
<span class="keywordflow">return</span>
<a href="classWheelHandler.html#adafa43c30011576f13d336c69ba3d4ac"
class="code hl_function">scrollLeft</a>();

</div>

<div class="line">

<span id="l00856"></span><span class="lineno"> 856</span>
<span class="keywordflow">case</span> Qt::Key_Right:

</div>

<div class="line">

<span id="l00857"></span><span class="lineno"> 857</span>
<span class="keywordflow">return</span>
<a href="classWheelHandler.html#a871e0d043e145ab713782b5f7ed21fd5"
class="code hl_function">scrollRight</a>();

</div>

<div class="line">

<span id="l00858"></span><span class="lineno"> 858</span>
<span class="keywordflow">case</span> Qt::Key_PageUp:

</div>

<div class="line">

<span id="l00859"></span><span class="lineno"> 859</span>
<span class="keywordflow">return</span> horizontalScroll ?
<a href="classWheelHandler.html#adafa43c30011576f13d336c69ba3d4ac"
class="code hl_function">scrollLeft</a>(pageWidth) :
<a href="classWheelHandler.html#ab943e43e5785b17a8256699389cac7b3"
class="code hl_function">scrollUp</a>(pageHeight);

</div>

<div class="line">

<span id="l00860"></span><span class="lineno"> 860</span>
<span class="keywordflow">case</span> Qt::Key_PageDown:

</div>

<div class="line">

<span id="l00861"></span><span class="lineno"> 861</span>
<span class="keywordflow">return</span> horizontalScroll ?
<a href="classWheelHandler.html#a871e0d043e145ab713782b5f7ed21fd5"
class="code hl_function">scrollRight</a>(pageWidth) :
<a href="classWheelHandler.html#a7b1fd0eb8e508680460c83972e1dcc49"
class="code hl_function">scrollDown</a>(pageHeight);

</div>

<div class="line">

<span id="l00862"></span><span class="lineno"> 862</span>
<span class="keywordflow">case</span> Qt::Key_Home:

</div>

<div class="line">

<span id="l00863"></span><span class="lineno"> 863</span>
<span class="keywordflow">return</span> horizontalScroll ?
<a href="classWheelHandler.html#adafa43c30011576f13d336c69ba3d4ac"
class="code hl_function">scrollLeft</a>(contentWidth) :
<a href="classWheelHandler.html#ab943e43e5785b17a8256699389cac7b3"
class="code hl_function">scrollUp</a>(contentHeight);

</div>

<div class="line">

<span id="l00864"></span><span class="lineno"> 864</span>
<span class="keywordflow">case</span> Qt::Key_End:

</div>

<div class="line">

<span id="l00865"></span><span class="lineno"> 865</span>
<span class="keywordflow">return</span> horizontalScroll ?
<a href="classWheelHandler.html#a871e0d043e145ab713782b5f7ed21fd5"
class="code hl_function">scrollRight</a>(contentWidth) :
<a href="classWheelHandler.html#a7b1fd0eb8e508680460c83972e1dcc49"
class="code hl_function">scrollDown</a>(contentHeight);

</div>

<div class="line">

<span id="l00866"></span><span class="lineno"> 866</span>
<span class="keywordflow">default</span>:

</div>

<div class="line">

<span id="l00867"></span><span class="lineno"> 867</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00868"></span><span class="lineno"> 868</span> }

</div>

<div class="line">

<span id="l00869"></span><span class="lineno"> 869</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00870"></span><span class="lineno"> 870</span> }

</div>

<div class="line">

<span id="l00871"></span><span class="lineno"> 871</span>

</div>

<div class="line">

<span id="l00872"></span><span class="lineno"> 872</span>
<span class="keywordflow">default</span>:

</div>

<div class="line">

<span id="l00873"></span><span class="lineno"> 873</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00874"></span><span class="lineno"> 874</span> }

</div>

<div class="line">

<span id="l00875"></span><span class="lineno"> 875</span>

</div>

<div class="line">

<span id="l00876"></span><span class="lineno"> 876</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00877"></span><span class="lineno"> 877</span>}

</div>

<div class="line">

<span id="l00878"></span><span class="lineno"> 878</span>

</div>

<div class="line">

<span id="l00879"></span><span class="lineno">
879</span><span class="preprocessor">\#include
"moc_wheelhandler.cpp"</span>

</div>

<div id="aclassKirigamiWheelEvent_html_a202efcad21a7f4125d6d2010383599e1"
class="ttc">

<div class="ttname">

[KirigamiWheelEvent::pixelDelta](classKirigamiWheelEvent.html#a202efcad21a7f4125d6d2010383599e1)

</div>

<div class="ttdeci">

QPointF pixelDelta

</div>

<div class="ttdef">

**Definition** [wheelhandler.h:66](wheelhandler_8h_source.html#l00066)

</div>

</div>

<div id="aclassKirigamiWheelEvent_html_a29c88b2c8b9f80ae02213501ce826e0e"
class="ttc">

<div class="ttname">

[KirigamiWheelEvent::angleDelta](classKirigamiWheelEvent.html#a29c88b2c8b9f80ae02213501ce826e0e)

</div>

<div class="ttdeci">

QPointF angleDelta

</div>

<div class="ttdef">

**Definition** [wheelhandler.h:59](wheelhandler_8h_source.html#l00059)

</div>

</div>

<div id="aclassKirigamiWheelEvent_html_a5487e56fc71f67814155cf2acbe3d407"
class="ttc">

<div class="ttname">

[KirigamiWheelEvent::buttons](classKirigamiWheelEvent.html#a5487e56fc71f67814155cf2acbe3d407)

</div>

<div class="ttdeci">

int buttons

</div>

<div class="ttdef">

**Definition** [wheelhandler.h:78](wheelhandler_8h_source.html#l00078)

</div>

</div>

<div id="aclassKirigamiWheelEvent_html_a5ff388f90a62408bb3f4f30e24468034"
class="ttc">

<div class="ttname">

[KirigamiWheelEvent::inverted](classKirigamiWheelEvent.html#a5ff388f90a62408bb3f4f30e24468034)

</div>

<div class="ttdeci">

bool inverted

</div>

<div class="ttdef">

**Definition** [wheelhandler.h:97](wheelhandler_8h_source.html#l00097)

</div>

</div>

<div id="aclassKirigamiWheelEvent_html_a99c79c53e723f7a0c31b7b2028894cf8"
class="ttc">

<div class="ttname">

[KirigamiWheelEvent::y](classKirigamiWheelEvent.html#a99c79c53e723f7a0c31b7b2028894cf8)

</div>

<div class="ttdeci">

qreal y

</div>

<div class="ttdef">

**Definition** [wheelhandler.h:49](wheelhandler_8h_source.html#l00049)

</div>

</div>

<div id="aclassKirigamiWheelEvent_html_aa4f7fd4cec89e55976fa80ef85d290ea"
class="ttc">

<div class="ttname">

[KirigamiWheelEvent::modifiers](classKirigamiWheelEvent.html#aa4f7fd4cec89e55976fa80ef85d290ea)

</div>

<div class="ttdeci">

int modifiers

</div>

<div class="ttdef">

**Definition** [wheelhandler.h:89](wheelhandler_8h_source.html#l00089)

</div>

</div>

<div id="aclassKirigamiWheelEvent_html_aa51b836cd2a83a046fec7974a8858cac"
class="ttc">

<div class="ttname">

[KirigamiWheelEvent::x](classKirigamiWheelEvent.html#aa51b836cd2a83a046fec7974a8858cac)

</div>

<div class="ttdeci">

qreal x

</div>

<div class="ttdef">

**Definition** [wheelhandler.h:42](wheelhandler_8h_source.html#l00042)

</div>

</div>

<div id="aclassKirigamiWheelEvent_html_ab737a55a9737ae9c0edd49db60b9fca2"
class="ttc">

<div class="ttname">

[KirigamiWheelEvent::accepted](classKirigamiWheelEvent.html#ab737a55a9737ae9c0edd49db60b9fca2)

</div>

<div class="ttdeci">

bool accepted

</div>

<div class="ttdef">

**Definition** [wheelhandler.h:122](wheelhandler_8h_source.html#l00122)

</div>

</div>

<div id="aclassWheelHandler_html_a185632eb5b351fb32ee503e77f159dd8"
class="ttc">

<div class="ttname">

[WheelHandler::filterMouseEvents](classWheelHandler.html#a185632eb5b351fb32ee503e77f159dd8)

</div>

<div class="ttdeci">

bool filterMouseEvents

</div>

<div class="ttdoc">

This property holds whether the WheelHandler filters mouse events like a
Qt Quick Controls ScrollView...

</div>

<div class="ttdef">

**Definition** [wheelhandler.h:255](wheelhandler_8h_source.html#l00255)

</div>

</div>

<div id="aclassWheelHandler_html_a29e5a527cbed2ecc8925576fde973a2c"
class="ttc">

<div class="ttname">

[WheelHandler::horizontalStepSize](classWheelHandler.html#a29e5a527cbed2ecc8925576fde973a2c)

</div>

<div class="ttdeci">

qreal horizontalStepSize

</div>

<div class="ttdoc">

This property holds the horizontal step size.

</div>

<div class="ttdef">

**Definition** [wheelhandler.h:227](wheelhandler_8h_source.html#l00227)

</div>

</div>

<div id="aclassWheelHandler_html_a45a86f1a813aab790c4143d716490d67"
class="ttc">

<div class="ttname">

[WheelHandler::pageScrollModifiers](classWheelHandler.html#a45a86f1a813aab790c4143d716490d67)

</div>

<div class="ttdeci">

Qt::KeyboardModifiers pageScrollModifiers

</div>

<div class="ttdoc">

This property holds the keyboard modifiers that will be used to start
page scrolling.

</div>

<div class="ttdef">

**Definition** [wheelhandler.h:238](wheelhandler_8h_source.html#l00238)

</div>

</div>

<div id="aclassWheelHandler_html_a6f5a072c0bcc17c7dbe3b8e4a81485f8"
class="ttc">

<div class="ttname">

[WheelHandler::keyNavigationEnabled](classWheelHandler.html#a6f5a072c0bcc17c7dbe3b8e4a81485f8)

</div>

<div class="ttdeci">

bool keyNavigationEnabled

</div>

<div class="ttdoc">

This property holds whether the WheelHandler handles keyboard scrolling.

</div>

<div class="ttdef">

**Definition** [wheelhandler.h:278](wheelhandler_8h_source.html#l00278)

</div>

</div>

<div id="aclassWheelHandler_html_a7b1fd0eb8e508680460c83972e1dcc49"
class="ttc">

<div class="ttname">

[WheelHandler::scrollDown](classWheelHandler.html#a7b1fd0eb8e508680460c83972e1dcc49)

</div>

<div class="ttdeci">

Q_INVOKABLE bool scrollDown(qreal stepSize=-1)

</div>

<div class="ttdef">

**Definition** [wheelhandler.cpp:657](#l00657)

</div>

</div>

<div id="aclassWheelHandler_html_a870293451c11cb0a93bc2ccb02a63ca3"
class="ttc">

<div class="ttname">

[WheelHandler::target](classWheelHandler.html#a870293451c11cb0a93bc2ccb02a63ca3)

</div>

<div class="ttdeci">

QML_ELEMENTQQuickItem \* target

</div>

<div class="ttdoc">

This property holds the Qt Quick Flickable that the WheelHandler will
control.

</div>

<div class="ttdef">

**Definition** [wheelhandler.h:201](wheelhandler_8h_source.html#l00201)

</div>

</div>

<div id="aclassWheelHandler_html_a871e0d043e145ab713782b5f7ed21fd5"
class="ttc">

<div class="ttname">

[WheelHandler::scrollRight](classWheelHandler.html#a871e0d043e145ab713782b5f7ed21fd5)

</div>

<div class="ttdeci">

Q_INVOKABLE bool scrollRight(qreal stepSize=-1)

</div>

<div class="ttdef">

**Definition** [wheelhandler.cpp:679](#l00679)

</div>

</div>

<div id="aclassWheelHandler_html_a8ca2b54366cc72d572001cd2ba9c2616"
class="ttc">

<div class="ttname">

[WheelHandler::wheel](classWheelHandler.html#a8ca2b54366cc72d572001cd2ba9c2616)

</div>

<div class="ttdeci">

void wheel(KirigamiWheelEvent \*wheel)

</div>

<div class="ttdoc">

This signal is emitted when a wheel event reaches the event filter, just
before scrolling is handled.

</div>

</div>

<div id="aclassWheelHandler_html_ab7663ff90a66160591afbf24dad71e82"
class="ttc">

<div class="ttname">

[WheelHandler::verticalStepSize](classWheelHandler.html#ab7663ff90a66160591afbf24dad71e82)

</div>

<div class="ttdeci">

qreal verticalStepSize

</div>

<div class="ttdoc">

This property holds the vertical step size.

</div>

<div class="ttdef">

**Definition** [wheelhandler.h:214](wheelhandler_8h_source.html#l00214)

</div>

</div>

<div id="aclassWheelHandler_html_ab943e43e5785b17a8256699389cac7b3"
class="ttc">

<div class="ttname">

[WheelHandler::scrollUp](classWheelHandler.html#ab943e43e5785b17a8256699389cac7b3)

</div>

<div class="ttdeci">

Q_INVOKABLE bool scrollUp(qreal stepSize=-1)

</div>

<div class="ttdef">

**Definition** [wheelhandler.cpp:646](#l00646)

</div>

</div>

<div id="aclassWheelHandler_html_adafa43c30011576f13d336c69ba3d4ac"
class="ttc">

<div class="ttname">

[WheelHandler::scrollLeft](classWheelHandler.html#adafa43c30011576f13d336c69ba3d4ac)

</div>

<div class="ttdeci">

Q_INVOKABLE bool scrollLeft(qreal stepSize=-1)

</div>

<div class="ttdef">

**Definition** [wheelhandler.cpp:668](#l00668)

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
