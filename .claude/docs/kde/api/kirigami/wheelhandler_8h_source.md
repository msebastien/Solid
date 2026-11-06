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

wheelhandler.h

</div>

</div>

</div>

<div class="contents">

<div class="fragment">

<div class="line">

<span id="l00001"></span><span class="lineno">
1</span><span class="comment">/\* SPDX-FileCopyrightText: 2019 Marco
Martin \<mart@kde.org\></span>

</div>

<div class="line">

<span id="l00002"></span><span class="lineno">
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2021 Noah
Davis \<noahadvs@gmail.com\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment"> \* SPDX-License-Identifier:
LGPL-2.0-or-later</span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno"> 5</span>

</div>

<div class="line">

<span id="l00006"></span><span class="lineno">
6</span><span class="preprocessor">\#pragma once</span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno"> 7</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#include \<QGuiApplication\></span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include \<QObject\></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QPoint\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include
\<QPropertyAnimation\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include
\<QQmlParserStatus\></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="preprocessor">\#include \<QQueue\></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="preprocessor">\#include \<QQuickItem\></span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="preprocessor">\#include \<QStyleHints\></span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="preprocessor">\#include \<QTimer\></span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="preprocessor">\#include
"platform/settings.h"</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="preprocessor">\#include "platform/units.h"</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="keyword">class </span>QWheelEvent;

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="keyword">class </span>QQmlEngine;

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="keyword">class
</span><a href="classWheelHandler.html" class="code hl_class">WheelHandler</a>;

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> \* \qmltype WheelEvent</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> \* \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> \* \brief Describes the mouse wheel
event.</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00031" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00031"></span><span class="lineno">
<a href="classKirigamiWheelEvent.html" class="line">31</a></span><span class="keyword">class
</span>KirigamiWheelEvent : <span class="keyword">public</span> QObject

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>{

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> Q_OBJECT

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>
QML_NAMED_ELEMENT(WheelEvent)

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>
QML_UNCREATABLE(<span class="stringliteral">""</span>)

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> \* \qmlproperty double
WheelEvent::x</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> \* X coordinate of the mouse
pointer.</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
<a href="classKirigamiWheelEvent.html#aa51b836cd2a83a046fec7974a8858cac"
class="line">42</a></span> Q_PROPERTY(qreal
<a href="classKirigamiWheelEvent.html#aa51b836cd2a83a046fec7974a8858cac"
class="code hl_property">x</a> READ
<a href="classKirigamiWheelEvent.html#aa51b836cd2a83a046fec7974a8858cac"
class="code hl_property">x</a> CONSTANT FINAL)

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> \* \qmlproperty double
WheelEvent::y</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> \* Y coordinate of the mouse
pointer.</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
<a href="classKirigamiWheelEvent.html#a99c79c53e723f7a0c31b7b2028894cf8"
class="line">49</a></span> Q_PROPERTY(qreal
<a href="classKirigamiWheelEvent.html#a99c79c53e723f7a0c31b7b2028894cf8"
class="code hl_property">y</a> READ
<a href="classKirigamiWheelEvent.html#a99c79c53e723f7a0c31b7b2028894cf8"
class="code hl_property">y</a> CONSTANT FINAL)

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> \* \qmlproperty point
WheelEvent::angleDelta</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \* The distance the wheel is rotated in
degrees.</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> \* The x and y coordinates indicate the
horizontal and vertical wheels respectively.</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> \* A positive value indicates it was
rotated up/right, negative, bottom/left</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> \* This value is more likely to be set
in traditional mice.</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
<a href="classKirigamiWheelEvent.html#a29c88b2c8b9f80ae02213501ce826e0e"
class="line">59</a></span> Q_PROPERTY(QPointF
<a href="classKirigamiWheelEvent.html#a29c88b2c8b9f80ae02213501ce826e0e"
class="code hl_property">angleDelta</a> READ
<a href="classKirigamiWheelEvent.html#a29c88b2c8b9f80ae02213501ce826e0e"
class="code hl_property">angleDelta</a> CONSTANT FINAL)

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> \* \qmlproperty point
WheelEvent::pixelDelta</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> \* Provides the delta in screen pixels
available on high resolution trackpads.</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
<a href="classKirigamiWheelEvent.html#a202efcad21a7f4125d6d2010383599e1"
class="line">66</a></span> Q_PROPERTY(QPointF
<a href="classKirigamiWheelEvent.html#a202efcad21a7f4125d6d2010383599e1"
class="code hl_property">pixelDelta</a> READ
<a href="classKirigamiWheelEvent.html#a202efcad21a7f4125d6d2010383599e1"
class="code hl_property">pixelDelta</a> CONSTANT FINAL)

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> \* \qmlproperty int
WheelEvent::buttons</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> \* It contains an OR combination of the
buttons that were pressed during the wheel, they can be:</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> \* \list</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \* \li Qt.LeftButton</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> \* \li Qt.MiddleButton</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> \* \li Qt.RightButton</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> \* \endlist</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
<a href="classKirigamiWheelEvent.html#a5487e56fc71f67814155cf2acbe3d407"
class="line">78</a></span>
Q_PROPERTY(<span class="keywordtype">int</span>
<a href="classKirigamiWheelEvent.html#a5487e56fc71f67814155cf2acbe3d407"
class="code hl_property">buttons</a> READ
<a href="classKirigamiWheelEvent.html#a5487e56fc71f67814155cf2acbe3d407"
class="code hl_property">buttons</a> CONSTANT FINAL)

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> \* \qmlproperty int
WheelEvent::modifiers</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> \* Keyboard modifiers that were pressed
during the wheel event, such as:</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> \* Qt.NoModifier (default, no
modifiers)</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> \* Qt.ControlModifier</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"> \* Qt.ShiftModifier</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> \* ...</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
<a href="classKirigamiWheelEvent.html#aa4f7fd4cec89e55976fa80ef85d290ea"
class="line">89</a></span>
Q_PROPERTY(<span class="keywordtype">int</span>
<a href="classKirigamiWheelEvent.html#aa4f7fd4cec89e55976fa80ef85d290ea"
class="code hl_property">modifiers</a> READ
<a href="classKirigamiWheelEvent.html#aa4f7fd4cec89e55976fa80ef85d290ea"
class="code hl_property">modifiers</a> CONSTANT FINAL)

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> \* \qmlproperty bool
WheelEvent::inverted</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> \* Whether the delta values are
inverted</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"> \* On some platformsthe returned delta
are inverted, so positive values would mean bottom/left</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
<a href="classKirigamiWheelEvent.html#a5ff388f90a62408bb3f4f30e24468034"
class="line">97</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span>
<a href="classKirigamiWheelEvent.html#a5ff388f90a62408bb3f4f30e24468034"
class="code hl_property">inverted</a> READ
<a href="classKirigamiWheelEvent.html#a5ff388f90a62408bb3f4f30e24468034"
class="code hl_property">inverted</a> CONSTANT FINAL)

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> \* \qmlproperty bool
WheelEvent::accepted</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> \* If set, the event shouldn't be
managed anymore,</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"> \* for instance it can be used to block
the handler to manage the scroll of a view on some scenarios.</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"> \* \code</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="comment"> \* // This handler handles
automatically the scroll of</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"> \* // flickableItem, unless Ctrl is
pressed, in this case the</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"> \* // app has custom code to handle
Ctrl+wheel zooming</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> \* Kirigami.WheelHandler {</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"> \* target: flickableItem</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"> \* blockTargetWheel: true</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"> \* scrollFlickableTarget: true</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> \* onWheel: {</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"> \* if (wheel.modifiers &
Qt.ControlModifier) {</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"> \* wheel.accepted = true;</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"> \* // Handle scaling of the view</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"> \* \endcode</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
<a href="classKirigamiWheelEvent.html#ab737a55a9737ae9c0edd49db60b9fca2"
class="line">122</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span>
<a href="classKirigamiWheelEvent.html#ab737a55a9737ae9c0edd49db60b9fca2"
class="code hl_property">accepted</a> READ isAccepted WRITE setAccepted
FINAL)

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>public:

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>
KirigamiWheelEvent(QObject \*parent =
<span class="keywordtype">nullptr</span>);

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>
~KirigamiWheelEvent() override;

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
<span class="keywordtype">void</span> initializeFromEvent(QWheelEvent
\*event);

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span> qreal
<a href="classKirigamiWheelEvent.html#aa51b836cd2a83a046fec7974a8858cac"
class="code hl_property">x</a>() const;

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span> qreal
<a href="classKirigamiWheelEvent.html#a99c79c53e723f7a0c31b7b2028894cf8"
class="code hl_property">y</a>() const;

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span> QPointF
<a href="classKirigamiWheelEvent.html#a29c88b2c8b9f80ae02213501ce826e0e"
class="code hl_property">angleDelta</a>() const;

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span> QPointF
<a href="classKirigamiWheelEvent.html#a202efcad21a7f4125d6d2010383599e1"
class="code hl_property">pixelDelta</a>() const;

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>
<span class="keywordtype">int</span>
<a href="classKirigamiWheelEvent.html#a5487e56fc71f67814155cf2acbe3d407"
class="code hl_property">buttons</a>() const;

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>
<span class="keywordtype">int</span>
<a href="classKirigamiWheelEvent.html#aa4f7fd4cec89e55976fa80ef85d290ea"
class="code hl_property">modifiers</a>() const;

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>
<span class="keywordtype">bool</span>
<a href="classKirigamiWheelEvent.html#a5ff388f90a62408bb3f4f30e24468034"
class="code hl_property">inverted</a>() const;

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>
<span class="keywordtype">bool</span> isAccepted();

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>
<span class="keywordtype">void</span>
setAccepted(<span class="keywordtype">bool</span>
<a href="classKirigamiWheelEvent.html#ab737a55a9737ae9c0edd49db60b9fca2"
class="code hl_property">accepted</a>);

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>private:

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span> qreal m_x = 0;

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span> qreal m_y = 0;

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span> QPointF
m_angleDelta;

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span> QPointF
m_pixelDelta;

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span>
Qt::MouseButtons m_buttons = Qt::NoButton;

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>
Qt::KeyboardModifiers m_modifiers = Qt::NoModifier;

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>
<span class="keywordtype">bool</span> m_inverted = false;

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>
<span class="keywordtype">bool</span> m_accepted = false;

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span>};

</div>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>class
WheelFilterItem : public QQuickItem

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>{

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span> Q_OBJECT

</div>

<div class="line">

<span id="l00154"></span><span class="lineno">
154</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>
WheelFilterItem(QQuickItem \*parent =
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>};

</div>

<div class="line">

<span id="l00157"></span><span class="lineno">
157</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno">
158</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno">
159</span><span class="comment"> \* \qmltype WheelHandler</span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno">
160</span><span class="comment"> \* \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno">
161</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno">
162</span><span class="comment"> \* \brief Handles scrolling for a
Flickable and 2 attached ScrollBars.</span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno">
163</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno">
164</span><span class="comment"> \* WheelHandler filters events from a
Flickable, a vertical ScrollBar and a horizontal ScrollBar.</span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno">
165</span><span class="comment"> \* Wheel and KeyPress events (when
keyNavigationEnabled is true) are used to scroll the Flickable.</span>

</div>

<div class="line">

<span id="l00166"></span><span class="lineno">
166</span><span class="comment"> \* When filterMouseEvents is true,
WheelHandler blocks mouse button input from reaching the
Flickable</span>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno">
167</span><span class="comment"> \* and sets the interactive property of
the scrollbars to false when touch input is used.</span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno">
168</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno">
169</span><span class="comment"> \* Wheel event handling
behavior:</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno">
170</span><span class="comment"> \* \list</span>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno">
171</span><span class="comment"> \* \li Pixel delta is ignored unless
angle delta is not available because pixel delta scrolling is too slow.
Qt Widgets doesn't use pixel delta either, so the</span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno">
172</span><span class="comment"> \* default scroll speed should be
consistent with Qt Widgets.</span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno">
173</span><span class="comment"> \* \li When using angle delta, scroll
using the step increments defined by verticalStepSize and
horizontalStepSize.</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno">
174</span><span class="comment"> \* \li When one of the keyboard
modifiers in pageScrollModifiers is used, scroll by pages.</span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno">
175</span><span class="comment"> \* \li When using a device that doesn't
use 120 angle delta unit increments such as a touchpad, the
verticalStepSize, horizontalStepSize and page increments</span>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno">
176</span><span class="comment"> \* (if using page scrolling) will be
multiplied by \c{angle delta / 120} to keep scrolling smooth.</span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno">
177</span><span class="comment"> \* \li If scrolling has happened in the
last 400ms, use an internal QQuickItem stacked over the Flickable's
contentItem to catch wheel events and use those</span>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno">
178</span><span class="comment"> \* wheel events to scroll, if possible.
This prevents controls inside the Flickable's contentItem that allow
scrolling to change the value (e.g., Sliders,</span>

</div>

<div class="line">

<span id="l00179"></span><span class="lineno">
179</span><span class="comment"> \* SpinBoxes) from conflicting with
scrolling the page. \endlist</span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno">
180</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno">
181</span><span class="comment"> \* Common usage with a
Flickable:</span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno">
182</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno">
183</span><span class="comment"> \* \quotefile
wheelhandler/FlickableUsage.qml</span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno">
184</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00185"></span><span class="lineno">
185</span><span class="comment"> \* Common usage inside of a ScrollView
template:</span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno">
186</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno">
187</span><span class="comment"> \* \quotefile
wheelhandler/ScrollViewUsage.qml</span>

</div>

<div class="line">

<span id="l00188"></span><span class="lineno">
188</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00189"></span><span class="lineno">
189</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00190" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00190"></span><span class="lineno">
<a href="classWheelHandler.html" class="line">190</a></span><span class="keyword">class
</span>WheelHandler : <span class="keyword">public</span> QObject,
<span class="keyword">public</span> QQmlParserStatus

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span>{

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span> Q_OBJECT

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span>
Q_INTERFACES(QQmlParserStatus)

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span> QML_ELEMENT

</div>

<div class="line">

<span id="l00195"></span><span class="lineno">
195</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00196"></span><span class="lineno">
196</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno">
197</span><span class="comment"> \* \qmlproperty Item
WheelHandler::target</span>

</div>

<div class="line">

<span id="l00198"></span><span class="lineno">
198</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00199"></span><span class="lineno">
199</span><span class="comment"> \* \brief This property holds the Qt
Quick Flickable that the WheelHandler will control.</span>

</div>

<div class="line">

<span id="l00200"></span><span class="lineno">
200</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00201"></span><span class="lineno">
<a href="classWheelHandler.html#a870293451c11cb0a93bc2ccb02a63ca3"
class="line">201</a></span> Q_PROPERTY(QQuickItem
\*<a href="classWheelHandler.html#a870293451c11cb0a93bc2ccb02a63ca3"
class="code hl_property">target</a> READ
<a href="classWheelHandler.html#a870293451c11cb0a93bc2ccb02a63ca3"
class="code hl_property">target</a> WRITE setTarget NOTIFY targetChanged
FINAL)

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00204"></span><span class="lineno">
204</span><span class="comment"> \* \qmlproperty double
WheelHandler::verticalStepSize</span>

</div>

<div class="line">

<span id="l00205"></span><span class="lineno">
205</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00206"></span><span class="lineno">
206</span><span class="comment"> \* \brief This property holds the
vertical step size.</span>

</div>

<div class="line">

<span id="l00207"></span><span class="lineno">
207</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00208"></span><span class="lineno">
208</span><span class="comment"> \* The default value is equivalent to
\c{20 \* Qt.styleHints.wheelScrollLines}. This is consistent with the
default increment for QScrollArea.</span>

</div>

<div class="line">

<span id="l00209"></span><span class="lineno">
209</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00210"></span><span class="lineno">
210</span><span class="comment"> \* \sa horizontalStepSize</span>

</div>

<div class="line">

<span id="l00211"></span><span class="lineno">
211</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00212"></span><span class="lineno">
212</span><span class="comment"> \* \since 5.89</span>

</div>

<div class="line">

<span id="l00213"></span><span class="lineno">
213</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00214"></span><span class="lineno">
<a href="classWheelHandler.html#ab7663ff90a66160591afbf24dad71e82"
class="line">214</a></span> Q_PROPERTY(qreal
<a href="classWheelHandler.html#ab7663ff90a66160591afbf24dad71e82"
class="code hl_property">verticalStepSize</a> READ
<a href="classWheelHandler.html#ab7663ff90a66160591afbf24dad71e82"
class="code hl_property">verticalStepSize</a> WRITE setVerticalStepSize
RESET resetVerticalStepSize NOTIFY verticalStepSizeChanged FINAL)

</div>

<div class="line">

<span id="l00215"></span><span class="lineno">
215</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00216"></span><span class="lineno">
216</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00217"></span><span class="lineno">
217</span><span class="comment"> \* \qmlproperty double
WheelHandler::horizontalStepSize</span>

</div>

<div class="line">

<span id="l00218"></span><span class="lineno">
218</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00219"></span><span class="lineno">
219</span><span class="comment"> \* \brief This property holds the
horizontal step size.</span>

</div>

<div class="line">

<span id="l00220"></span><span class="lineno">
220</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00221"></span><span class="lineno">
221</span><span class="comment"> \* The default value is equivalent to
\c{20 \* Qt.styleHints.wheelScrollLines}. This is consistent with the
default increment for QScrollArea.</span>

</div>

<div class="line">

<span id="l00222"></span><span class="lineno">
222</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00223"></span><span class="lineno">
223</span><span class="comment"> \* \sa verticalStepSize</span>

</div>

<div class="line">

<span id="l00224"></span><span class="lineno">
224</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00225"></span><span class="lineno">
225</span><span class="comment"> \* \since 5.89</span>

</div>

<div class="line">

<span id="l00226"></span><span class="lineno">
226</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00227"></span><span class="lineno">
<a href="classWheelHandler.html#a29e5a527cbed2ecc8925576fde973a2c"
class="line">227</a></span> Q_PROPERTY(

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span> qreal
<a href="classWheelHandler.html#a29e5a527cbed2ecc8925576fde973a2c"
class="code hl_property">horizontalStepSize</a> READ
<a href="classWheelHandler.html#a29e5a527cbed2ecc8925576fde973a2c"
class="code hl_property">horizontalStepSize</a> WRITE
setHorizontalStepSize RESET resetHorizontalStepSize NOTIFY
horizontalStepSizeChanged FINAL)

</div>

<div class="line">

<span id="l00229"></span><span class="lineno">
229</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00230"></span><span class="lineno">
230</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00231"></span><span class="lineno">
231</span><span class="comment"> \* \qmlproperty int
WheelHandler::pageScrollModifiers</span>

</div>

<div class="line">

<span id="l00232"></span><span class="lineno">
232</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00233"></span><span class="lineno">
233</span><span class="comment"> \* \brief This property holds the
keyboard modifiers that will be used to start page scrolling.</span>

</div>

<div class="line">

<span id="l00234"></span><span class="lineno">
234</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00235"></span><span class="lineno">
235</span><span class="comment"> \* The default value is equivalent to
\c{Qt.ControlModifier \| Qt.ShiftModifier}. This matches QScrollBar,
which uses QAbstractSlider behavior.</span>

</div>

<div class="line">

<span id="l00236"></span><span class="lineno">
236</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00237"></span><span class="lineno">
237</span><span class="comment"> \* \since 5.89</span>

</div>

<div class="line">

<span id="l00238"></span><span class="lineno">
<a href="classWheelHandler.html#a45a86f1a813aab790c4143d716490d67"
class="line">238</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span>
Q_PROPERTY(Qt::KeyboardModifiers
<a href="classWheelHandler.html#a45a86f1a813aab790c4143d716490d67"
class="code hl_property">pageScrollModifiers</a> READ
<a href="classWheelHandler.html#a45a86f1a813aab790c4143d716490d67"
class="code hl_property">pageScrollModifiers</a> WRITE
setPageScrollModifiers RESET resetPageScrollModifiers NOTIFY

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span>
pageScrollModifiersChanged FINAL)

</div>

<div class="line">

<span id="l00241"></span><span class="lineno">
241</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00242"></span><span class="lineno">
242</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00243"></span><span class="lineno">
243</span><span class="comment"> \* \qmlproperty bool
WheelHandler::filterMouseEvents</span>

</div>

<div class="line">

<span id="l00244"></span><span class="lineno">
244</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00245"></span><span class="lineno">
245</span><span class="comment"> \* \brief This property holds whether
the WheelHandler filters mouse events like a Qt Quick Controls
ScrollView would.</span>

</div>

<div class="line">

<span id="l00246"></span><span class="lineno">
246</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00247"></span><span class="lineno">
247</span><span class="comment"> \* Touch events are allowed to flick
the view and they make the scrollbars not interactive.</span>

</div>

<div class="line">

<span id="l00248"></span><span class="lineno">
248</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00249"></span><span class="lineno">
249</span><span class="comment"> \* Mouse events are not allowed to
flick the view and they make the scrollbars interactive.</span>

</div>

<div class="line">

<span id="l00250"></span><span class="lineno">
250</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00251"></span><span class="lineno">
251</span><span class="comment"> \* Hover events on the scrollbars and
wheel events on anything also make the scrollbars interactive when this
property is set to true.</span>

</div>

<div class="line">

<span id="l00252"></span><span class="lineno">
252</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00253"></span><span class="lineno">
253</span><span class="comment"> \* The default value is \c
false.</span>

</div>

<div class="line">

<span id="l00254"></span><span class="lineno">
254</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00255"></span><span class="lineno">
<a href="classWheelHandler.html#a185632eb5b351fb32ee503e77f159dd8"
class="line">255</a></span><span class="comment"> \* \since 5.89</span>

</div>

<div class="line">

<span id="l00256"></span><span class="lineno">
256</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span>
Q_PROPERTY(<span class="keywordtype">bool</span>
<a href="classWheelHandler.html#a185632eb5b351fb32ee503e77f159dd8"
class="code hl_property">filterMouseEvents</a> READ
<a href="classWheelHandler.html#a185632eb5b351fb32ee503e77f159dd8"
class="code hl_property">filterMouseEvents</a> WRITE
setFilterMouseEvents NOTIFY filterMouseEventsChanged FINAL)

</div>

<div class="line">

<span id="l00258"></span><span class="lineno">
258</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00259"></span><span class="lineno">
259</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00260"></span><span class="lineno">
260</span><span class="comment"> \* \qmlproperty bool
WheelHandler::keyNavigationEnabled</span>

</div>

<div class="line">

<span id="l00261"></span><span class="lineno">
261</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00262"></span><span class="lineno">
262</span><span class="comment"> \* \brief This property holds whether
the WheelHandler handles keyboard scrolling.</span>

</div>

<div class="line">

<span id="l00263"></span><span class="lineno">
263</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00264"></span><span class="lineno">
264</span><span class="comment"> \* \list</span>

</div>

<div class="line">

<span id="l00265"></span><span class="lineno">
265</span><span class="comment"> \* \li Left arrow scrolls a step to the
left.</span>

</div>

<div class="line">

<span id="l00266"></span><span class="lineno">
266</span><span class="comment"> \* \li Right arrow scrolls a step to
the right.</span>

</div>

<div class="line">

<span id="l00267"></span><span class="lineno">
267</span><span class="comment"> \* \li Up arrow scrolls a step
upwards.</span>

</div>

<div class="line">

<span id="l00268"></span><span class="lineno">
268</span><span class="comment"> \* \li Down arrow scrolls a step
downwards.</span>

</div>

<div class="line">

<span id="l00269"></span><span class="lineno">
269</span><span class="comment"> \* \li PageUp scrolls to the previous
page.</span>

</div>

<div class="line">

<span id="l00270"></span><span class="lineno">
270</span><span class="comment"> \* \li PageDown scrolls to the next
page.</span>

</div>

<div class="line">

<span id="l00271"></span><span class="lineno">
271</span><span class="comment"> \* \li Home scrolls to the
beginning.</span>

</div>

<div class="line">

<span id="l00272"></span><span class="lineno">
272</span><span class="comment"> \* \li End scrolls to the end.</span>

</div>

<div class="line">

<span id="l00273"></span><span class="lineno">
273</span><span class="comment"> \* \li When Alt is held, scroll
horizontally when using PageUp, PageDown, Home or End.</span>

</div>

<div class="line">

<span id="l00274"></span><span class="lineno">
274</span><span class="comment"> \* \endlist</span>

</div>

<div class="line">

<span id="l00275"></span><span class="lineno">
275</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00276"></span><span class="lineno">
276</span><span class="comment"> \* The default value is \c
false.</span>

</div>

<div class="line">

<span id="l00277"></span><span class="lineno">
277</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00278"></span><span class="lineno">
<a href="classWheelHandler.html#a6f5a072c0bcc17c7dbe3b8e4a81485f8"
class="line">278</a></span><span class="comment"> \* \since 5.89</span>

</div>

<div class="line">

<span id="l00279"></span><span class="lineno">
279</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span>
Q_PROPERTY(<span class="keywordtype">bool</span>
<a href="classWheelHandler.html#a6f5a072c0bcc17c7dbe3b8e4a81485f8"
class="code hl_property">keyNavigationEnabled</a> READ
<a href="classWheelHandler.html#a6f5a072c0bcc17c7dbe3b8e4a81485f8"
class="code hl_property">keyNavigationEnabled</a> WRITE
setKeyNavigationEnabled NOTIFY keyNavigationEnabledChanged FINAL)

</div>

<div class="line">

<span id="l00281"></span><span class="lineno">
281</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00282"></span><span class="lineno">
282</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00283"></span><span class="lineno">
283</span><span class="comment"> \* \qmlproperty bool
WheelHandler::blockTargetWheel</span>

</div>

<div class="line">

<span id="l00284"></span><span class="lineno">
284</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00285"></span><span class="lineno">
285</span><span class="comment"> \* \brief This property holds whether
the WheelHandler blocks all wheel events from reaching the
Flickable.</span>

</div>

<div class="line">

<span id="l00286"></span><span class="lineno">
286</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00287"></span><span class="lineno">
287</span><span class="comment"> \* When this property is false,
scrolling the Flickable with WheelHandler will only block an event from
reaching the Flickable if the Flickable is actually</span>

</div>

<div class="line">

<span id="l00288"></span><span class="lineno">
288</span><span class="comment"> \* scrolled by WheelHandler.</span>

</div>

<div class="line">

<span id="l00289"></span><span class="lineno">
289</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00290"></span><span class="lineno">
290</span><span class="comment"> \* \note Wheel events created by
touchpad gestures with pixel deltas will always be accepted no matter
what. This is because they will cause the Flickable</span>

</div>

<div class="line">

<span id="l00291"></span><span class="lineno">
291</span><span class="comment"> \* to jump back to where scrolling
started unless the events are always accepted before they reach the
Flickable.</span>

</div>

<div class="line">

<span id="l00292"></span><span class="lineno">
292</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00293"></span><span class="lineno">
<a href="classWheelHandler.html#ade56d87aa85260900ee9fd447578f435"
class="line">293</a></span><span class="comment"> \* The default value
is true.</span>

</div>

<div class="line">

<span id="l00294"></span><span class="lineno">
294</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00295"></span><span class="lineno"> 295</span>
Q_PROPERTY(<span class="keywordtype">bool</span>
<a href="classWheelHandler.html#ade56d87aa85260900ee9fd447578f435"
class="code hl_property">blockTargetWheel</a> MEMBER m_blockTargetWheel
NOTIFY blockTargetWheelChanged FINAL)

</div>

<div class="line">

<span id="l00296"></span><span class="lineno">
296</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00297"></span><span class="lineno">
297</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00298"></span><span class="lineno">
298</span><span class="comment"> \* \qmlproperty bool
WheelHandler::scrollFlickableTarget</span>

</div>

<div class="line">

<span id="l00299"></span><span class="lineno">
299</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00300"></span><span class="lineno">
300</span><span class="comment"> \* \brief This property holds whether
the WheelHandler can use wheel events to scroll the Flickable.</span>

</div>

<div class="line">

<span id="l00301"></span><span class="lineno">
301</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00302"></span><span class="lineno">
<a href="classWheelHandler.html#adb2cded2abba9484cee0380d23c2a063"
class="line">302</a></span><span class="comment"> \* The default value
is true.</span>

</div>

<div class="line">

<span id="l00303"></span><span class="lineno">
303</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00304"></span><span class="lineno"> 304</span>
Q_PROPERTY(<span class="keywordtype">bool</span>
<a href="classWheelHandler.html#adb2cded2abba9484cee0380d23c2a063"
class="code hl_property">scrollFlickableTarget</a> MEMBER
m_scrollFlickableTarget NOTIFY scrollFlickableTargetChanged FINAL)

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span>

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span>public:

</div>

<div class="line">

<span id="l00307"></span><span class="lineno"> 307</span> explicit
WheelHandler(QObject \*parent =
<span class="keywordtype">nullptr</span>);

</div>

<div class="line">

<span id="l00308"></span><span class="lineno"> 308</span>
~WheelHandler() override;

</div>

<div class="line">

<span id="l00309"></span><span class="lineno"> 309</span>

</div>

<div class="line">

<span id="l00310"></span><span class="lineno"> 310</span> QQuickItem
\*<a href="classWheelHandler.html#a870293451c11cb0a93bc2ccb02a63ca3"
class="code hl_property">target</a>() const;

</div>

<div class="line">

<span id="l00311"></span><span class="lineno"> 311</span>
<span class="keywordtype">void</span> setTarget(QQuickItem
\*<a href="classWheelHandler.html#a870293451c11cb0a93bc2ccb02a63ca3"
class="code hl_property">target</a>);

</div>

<div class="line">

<span id="l00312"></span><span class="lineno"> 312</span>

</div>

<div class="line">

<span id="l00313"></span><span class="lineno"> 313</span> qreal
<a href="classWheelHandler.html#ab7663ff90a66160591afbf24dad71e82"
class="code hl_property">verticalStepSize</a>() const;

</div>

<div class="line">

<span id="l00314"></span><span class="lineno"> 314</span>
<span class="keywordtype">void</span> setVerticalStepSize(qreal
stepSize);

</div>

<div class="line">

<span id="l00315"></span><span class="lineno"> 315</span>
<span class="keywordtype">void</span> resetVerticalStepSize();

</div>

<div class="line">

<span id="l00316"></span><span class="lineno"> 316</span>

</div>

<div class="line">

<span id="l00317"></span><span class="lineno"> 317</span> qreal
<a href="classWheelHandler.html#a29e5a527cbed2ecc8925576fde973a2c"
class="code hl_property">horizontalStepSize</a>() const;

</div>

<div class="line">

<span id="l00318"></span><span class="lineno"> 318</span>
<span class="keywordtype">void</span> setHorizontalStepSize(qreal
stepSize);

</div>

<div class="line">

<span id="l00319"></span><span class="lineno"> 319</span>
<span class="keywordtype">void</span> resetHorizontalStepSize();

</div>

<div class="line">

<span id="l00320"></span><span class="lineno"> 320</span>

</div>

<div class="line">

<span id="l00321"></span><span class="lineno"> 321</span>
Qt::KeyboardModifiers
<a href="classWheelHandler.html#a45a86f1a813aab790c4143d716490d67"
class="code hl_property">pageScrollModifiers</a>() const;

</div>

<div class="line">

<span id="l00322"></span><span class="lineno"> 322</span>
<span class="keywordtype">void</span>
setPageScrollModifiers(Qt::KeyboardModifiers modifiers);

</div>

<div class="line">

<span id="l00323"></span><span class="lineno"> 323</span>
<span class="keywordtype">void</span> resetPageScrollModifiers();

</div>

<div class="line">

<span id="l00324"></span><span class="lineno"> 324</span>

</div>

<div class="line">

<span id="l00325"></span><span class="lineno"> 325</span>
<span class="keywordtype">bool</span>
<a href="classWheelHandler.html#a185632eb5b351fb32ee503e77f159dd8"
class="code hl_property">filterMouseEvents</a>() const;

</div>

<div class="line">

<span id="l00326"></span><span class="lineno"> 326</span>
<span class="keywordtype">void</span>
setFilterMouseEvents(<span class="keywordtype">bool</span> enabled);

</div>

<div class="line">

<span id="l00327"></span><span class="lineno"> 327</span>

</div>

<div class="line">

<span id="l00328"></span><span class="lineno"> 328</span>
<span class="keywordtype">bool</span>
<a href="classWheelHandler.html#a6f5a072c0bcc17c7dbe3b8e4a81485f8"
class="code hl_property">keyNavigationEnabled</a>() const;

</div>

<div class="line">

<span id="l00329"></span><span class="lineno"> 329</span>
<span class="keywordtype">void</span>
setKeyNavigationEnabled(<span class="keywordtype">bool</span> enabled);

</div>

<div class="line">

<span id="l00330"></span><span class="lineno">
330</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00331"></span><span class="lineno">
331</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00332"></span><span class="lineno">
332</span><span class="comment"> \* \qmlmethod bool
WheelHandler::scrollUp(double stepSize = -1)</span>

</div>

<div class="line">

<span id="l00333"></span><span class="lineno">
333</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00334"></span><span class="lineno">
334</span><span class="comment"> \* Scroll up one step. If the \a
stepSize parameter is less than 0, the verticalStepSize will be
used.</span>

</div>

<div class="line">

<span id="l00335"></span><span class="lineno">
335</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00336"></span><span class="lineno">
336</span><span class="comment"> \* returns true if the contentItem was
moved.</span>

</div>

<div class="line">

<span id="l00337"></span><span class="lineno">
337</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00338"></span><span class="lineno">
338</span><span class="comment"> \* \since 5.89</span>

</div>

<div class="line">

<span id="l00339"></span><span class="lineno">
339</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00340"></span><span class="lineno"> 340</span> Q_INVOKABLE
<span class="keywordtype">bool</span>
<a href="classWheelHandler.html#ab943e43e5785b17a8256699389cac7b3"
class="code hl_function">scrollUp</a>(qreal stepSize = -1);

</div>

<div class="line">

<span id="l00341"></span><span class="lineno">
341</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00342"></span><span class="lineno">
342</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00343"></span><span class="lineno">
343</span><span class="comment"> \* \qmlmethod bool
WheelHandler::scrollDown(double stepSize = -1)</span>

</div>

<div class="line">

<span id="l00344"></span><span class="lineno">
344</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00345"></span><span class="lineno">
345</span><span class="comment"> \* Scroll down one step. If the
stepSize parameter is less than 0, the verticalStepSize will be
used.</span>

</div>

<div class="line">

<span id="l00346"></span><span class="lineno">
346</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00347"></span><span class="lineno">
347</span><span class="comment"> \* returns true if the contentItem was
moved.</span>

</div>

<div class="line">

<span id="l00348"></span><span class="lineno">
348</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00349"></span><span class="lineno">
349</span><span class="comment"> \* \since 5.89</span>

</div>

<div class="line">

<span id="l00350"></span><span class="lineno">
350</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00351"></span><span class="lineno"> 351</span> Q_INVOKABLE
<span class="keywordtype">bool</span>
<a href="classWheelHandler.html#a7b1fd0eb8e508680460c83972e1dcc49"
class="code hl_function">scrollDown</a>(qreal stepSize = -1);

</div>

<div class="line">

<span id="l00352"></span><span class="lineno">
352</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00353"></span><span class="lineno">
353</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00354"></span><span class="lineno">
354</span><span class="comment"> \* \qmlmethod bool
WheelHandler::scrollLeft(double stepSize = -1)</span>

</div>

<div class="line">

<span id="l00355"></span><span class="lineno">
355</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00356"></span><span class="lineno">
356</span><span class="comment"> \* Scroll left one step. If the \a
stepSize is less than 0, the horizontalStepSize will be used.</span>

</div>

<div class="line">

<span id="l00357"></span><span class="lineno">
357</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00358"></span><span class="lineno">
358</span><span class="comment"> \* returns true if the contentItem was
moved.</span>

</div>

<div class="line">

<span id="l00359"></span><span class="lineno">
359</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00360"></span><span class="lineno">
360</span><span class="comment"> \* \since 5.89</span>

</div>

<div class="line">

<span id="l00361"></span><span class="lineno">
361</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00362"></span><span class="lineno"> 362</span> Q_INVOKABLE
<span class="keywordtype">bool</span>
<a href="classWheelHandler.html#adafa43c30011576f13d336c69ba3d4ac"
class="code hl_function">scrollLeft</a>(qreal stepSize = -1);

</div>

<div class="line">

<span id="l00363"></span><span class="lineno">
363</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00364"></span><span class="lineno">
364</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00365"></span><span class="lineno">
365</span><span class="comment"> \* \qmlmethod bool
WheelHandler::scrollRight(double stepSize = -1)</span>

</div>

<div class="line">

<span id="l00366"></span><span class="lineno">
366</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00367"></span><span class="lineno">
367</span><span class="comment"> \* Scroll right one step. If the
stepSize parameter is less than 0, the horizontalStepSize will be
used.</span>

</div>

<div class="line">

<span id="l00368"></span><span class="lineno">
368</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00369"></span><span class="lineno">
369</span><span class="comment"> \* returns true if the contentItem was
moved.</span>

</div>

<div class="line">

<span id="l00370"></span><span class="lineno">
370</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00371"></span><span class="lineno">
371</span><span class="comment"> \* \since 5.89</span>

</div>

<div class="line">

<span id="l00372"></span><span class="lineno">
372</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00373"></span><span class="lineno"> 373</span> Q_INVOKABLE
<span class="keywordtype">bool</span>
<a href="classWheelHandler.html#a871e0d043e145ab713782b5f7ed21fd5"
class="code hl_function">scrollRight</a>(qreal stepSize = -1);

</div>

<div class="line">

<span id="l00374"></span><span class="lineno"> 374</span>

</div>

<div class="line">

<span id="l00375"></span><span class="lineno"> 375</span>Q_SIGNALS:

</div>

<div class="line">

<span id="l00376"></span><span class="lineno"> 376</span>
<span class="keywordtype">void</span> targetChanged();

</div>

<div class="line">

<span id="l00377"></span><span class="lineno"> 377</span>
<span class="keywordtype">void</span> verticalStepSizeChanged();

</div>

<div class="line">

<span id="l00378"></span><span class="lineno"> 378</span>
<span class="keywordtype">void</span> horizontalStepSizeChanged();

</div>

<div class="line">

<span id="l00379"></span><span class="lineno"> 379</span>
<span class="keywordtype">void</span> pageScrollModifiersChanged();

</div>

<div class="line">

<span id="l00380"></span><span class="lineno"> 380</span>
<span class="keywordtype">void</span> filterMouseEventsChanged();

</div>

<div class="line">

<span id="l00381"></span><span class="lineno"> 381</span>
<span class="keywordtype">void</span> keyNavigationEnabledChanged();

</div>

<div class="line">

<span id="l00382"></span><span class="lineno"> 382</span>
<span class="keywordtype">void</span> blockTargetWheelChanged();

</div>

<div class="line">

<span id="l00383"></span><span class="lineno"> 383</span>
<span class="keywordtype">void</span> scrollFlickableTargetChanged();

</div>

<div class="line">

<span id="l00384"></span><span class="lineno">
384</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00385"></span><span class="lineno">
385</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00386"></span><span class="lineno">
386</span><span class="comment"> \* \qmlsignal
WheelHandler::wheel(WheelEvent wheel)</span>

</div>

<div class="line">

<span id="l00387"></span><span class="lineno">
387</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00388"></span><span class="lineno">
388</span><span class="comment"> \* \brief This signal is emitted when a
wheel event reaches the event filter, just before scrolling is
handled.</span>

</div>

<div class="line">

<span id="l00389"></span><span class="lineno">
389</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00390"></span><span class="lineno">
<a href="classWheelHandler.html#a8ca2b54366cc72d572001cd2ba9c2616"
class="line">390</a></span><span class="comment"> \* Accepting the \a
wheel event in the \c onWheel signal handler prevents scrolling from
happening.</span>

</div>

<div class="line">

<span id="l00391"></span><span class="lineno">
391</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00392"></span><span class="lineno"> 392</span>
<span class="keywordtype">void</span>
<a href="classWheelHandler.html#a8ca2b54366cc72d572001cd2ba9c2616"
class="code hl_signal">wheel</a>(<a href="classKirigamiWheelEvent.html"
class="code hl_class">KirigamiWheelEvent</a>
\*<a href="classWheelHandler.html#a8ca2b54366cc72d572001cd2ba9c2616"
class="code hl_signal">wheel</a>);

</div>

<div class="line">

<span id="l00393"></span><span class="lineno"> 393</span>

</div>

<div class="line">

<span id="l00394"></span><span class="lineno"> 394</span>protected:

</div>

<div class="line">

<span id="l00395"></span><span class="lineno"> 395</span>
<span class="keywordtype">bool</span> eventFilter(QObject \*watched,
QEvent \*event) override;

</div>

<div class="line">

<span id="l00396"></span><span class="lineno"> 396</span>

</div>

<div class="line">

<span id="l00397"></span><span class="lineno"> 397</span>private
Q_SLOTS:

</div>

<div class="line">

<span id="l00398"></span><span class="lineno"> 398</span>
<span class="keywordtype">void</span> \_k_rebindScrollBars();

</div>

<div class="line">

<span id="l00399"></span><span class="lineno"> 399</span>

</div>

<div class="line">

<span id="l00400"></span><span class="lineno"> 400</span>private:

</div>

<div class="line">

<span id="l00401"></span><span class="lineno"> 401</span>
<span class="keywordtype">void</span> classBegin() override;

</div>

<div class="line">

<span id="l00402"></span><span class="lineno"> 402</span>
<span class="keywordtype">void</span> componentComplete() override;

</div>

<div class="line">

<span id="l00403"></span><span class="lineno"> 403</span>

</div>

<div class="line">

<span id="l00404"></span><span class="lineno"> 404</span>
<span class="keywordtype">void</span>
setScrolling(<span class="keywordtype">bool</span> scrolling);

</div>

<div class="line">

<span id="l00405"></span><span class="lineno"> 405</span>
<span class="keywordtype">void</span> startInertiaScrolling();

</div>

<div class="line">

<span id="l00406"></span><span class="lineno"> 406</span>
<span class="keywordtype">bool</span> scrollFlickable(QPointF
pixelDelta, QPointF angleDelta = {}, Qt::KeyboardModifiers modifiers =
Qt::NoModifier);

</div>

<div class="line">

<span id="l00407"></span><span class="lineno"> 407</span>

</div>

<div class="line">

<span id="l00408"></span><span class="lineno"> 408</span>
<a href="classKirigami_1_1Platform_1_1Units.html"
class="code hl_class">Kirigami::Platform::Units</a> \*m_units =
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00409"></span><span class="lineno"> 409</span>
<a href="classKirigami_1_1Platform_1_1Settings.html"
class="code hl_class">Kirigami::Platform::Settings</a> \*m_settings =
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00410"></span><span class="lineno"> 410</span>
QPointer\<QQuickItem\> m_flickable;

</div>

<div class="line">

<span id="l00411"></span><span class="lineno"> 411</span>
QPointer\<QQuickItem\> m_verticalScrollBar;

</div>

<div class="line">

<span id="l00412"></span><span class="lineno"> 412</span>
QPointer\<QQuickItem\> m_horizontalScrollBar;

</div>

<div class="line">

<span id="l00413"></span><span class="lineno"> 413</span>
QPointer\<QQuickItem\> m_scrollView;

</div>

<div class="line">

<span id="l00414"></span><span class="lineno"> 414</span>
QMetaObject::Connection m_verticalChangedConnection;

</div>

<div class="line">

<span id="l00415"></span><span class="lineno"> 415</span>
QMetaObject::Connection m_horizontalChangedConnection;

</div>

<div class="line">

<span id="l00416"></span><span class="lineno"> 416</span>
QPointer\<QQuickItem\> m_filterItem;

</div>

<div class="line">

<span id="l00417"></span><span class="lineno"> 417</span>
<span class="comment">// Matches QScrollArea and QTextEdit</span>

</div>

<div class="line">

<span id="l00418"></span><span class="lineno"> 418</span> qreal
m_defaultPixelStepSize = 20 \*
QGuiApplication::styleHints()-\>wheelScrollLines();

</div>

<div class="line">

<span id="l00419"></span><span class="lineno"> 419</span> qreal
m_verticalStepSize = m_defaultPixelStepSize;

</div>

<div class="line">

<span id="l00420"></span><span class="lineno"> 420</span> qreal
m_horizontalStepSize = m_defaultPixelStepSize;

</div>

<div class="line">

<span id="l00421"></span><span class="lineno"> 421</span>
<span class="keywordtype">bool</span> m_explicitVStepSize =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00422"></span><span class="lineno"> 422</span>
<span class="keywordtype">bool</span> m_explicitHStepSize =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00423"></span><span class="lineno"> 423</span>
<span class="keywordtype">bool</span> m_wheelScrolling =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00424"></span><span class="lineno"> 424</span>
<span class="keyword">constexpr</span>
<span class="keyword">static</span> qreal m_wheelScrollingDuration =
400;

</div>

<div class="line">

<span id="l00425"></span><span class="lineno"> 425</span>
<span class="keywordtype">bool</span> m_filterMouseEvents =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00426"></span><span class="lineno"> 426</span>
<span class="keywordtype">bool</span> m_keyNavigationEnabled =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00427"></span><span class="lineno"> 427</span>
<span class="keywordtype">bool</span> m_blockTargetWheel =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00428"></span><span class="lineno"> 428</span>
<span class="keywordtype">bool</span> m_scrollFlickableTarget =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00429"></span><span class="lineno"> 429</span>
<span class="comment">// Same as QXcbWindow.</span>

</div>

<div class="line">

<span id="l00430"></span><span class="lineno"> 430</span>
<span class="keyword">constexpr</span>
<span class="keyword">static</span> Qt::KeyboardModifiers
m_defaultHorizontalScrollModifiers = Qt::AltModifier;

</div>

<div class="line">

<span id="l00431"></span><span class="lineno"> 431</span>
<span class="comment">// Same as QScrollBar/QAbstractSlider.</span>

</div>

<div class="line">

<span id="l00432"></span><span class="lineno"> 432</span>
<span class="keyword">constexpr</span>
<span class="keyword">static</span> Qt::KeyboardModifiers
m_defaultPageScrollModifiers = Qt::ControlModifier \| Qt::ShiftModifier;

</div>

<div class="line">

<span id="l00433"></span><span class="lineno"> 433</span>
Qt::KeyboardModifiers m_pageScrollModifiers =
m_defaultPageScrollModifiers;

</div>

<div class="line">

<span id="l00434"></span><span class="lineno"> 434</span> QTimer
m_wheelScrollingTimer;

</div>

<div class="line">

<span id="l00435"></span><span class="lineno"> 435</span>
<a href="classKirigamiWheelEvent.html"
class="code hl_class">KirigamiWheelEvent</a> m_kirigamiWheelEvent;

</div>

<div class="line">

<span id="l00436"></span><span class="lineno"> 436</span>
QQueue\<QPoint\> m_wheelEvents;

</div>

<div class="line">

<span id="l00437"></span><span class="lineno"> 437</span>
QQueue\<uint64_t\> m_timestamps;

</div>

<div class="line">

<span id="l00438"></span><span class="lineno"> 438</span>

</div>

<div class="line">

<span id="l00439"></span><span class="lineno"> 439</span>
<span class="comment">// Smooth scrolling</span>

</div>

<div class="line">

<span id="l00440"></span><span class="lineno"> 440</span> QQmlEngine
\*m_engine = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00441"></span><span class="lineno"> 441</span>
QPropertyAnimation
m_xScrollAnimation{<span class="keyword">nullptr</span>,
<span class="stringliteral">"contentX"</span>};

</div>

<div class="line">

<span id="l00442"></span><span class="lineno"> 442</span>
QPropertyAnimation
m_yScrollAnimation{<span class="keyword">nullptr</span>,
<span class="stringliteral">"contentY"</span>};

</div>

<div class="line">

<span id="l00443"></span><span class="lineno"> 443</span>
QPropertyAnimation
m_xInertiaScrollAnimation{<span class="keyword">nullptr</span>,
<span class="stringliteral">"contentX"</span>};

</div>

<div class="line">

<span id="l00444"></span><span class="lineno"> 444</span>
QPropertyAnimation
m_yInertiaScrollAnimation{<span class="keyword">nullptr</span>,
<span class="stringliteral">"contentY"</span>};

</div>

<div class="line">

<span id="l00445"></span><span class="lineno"> 445</span>
<span class="keywordtype">bool</span> m_wasTouched =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00446"></span><span class="lineno"> 446</span>};

</div>

</div>

<div id="aclassKirigamiWheelEvent_html" class="ttc">

<div class="ttname">

[KirigamiWheelEvent](classKirigamiWheelEvent.html)

</div>

<div class="ttdoc">

Describes the mouse wheel event.

</div>

<div class="ttdef">

**Definition** [wheelhandler.h:32](#l00031)

</div>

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

**Definition** [wheelhandler.h:66](#l00066)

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

**Definition** [wheelhandler.h:59](#l00059)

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

**Definition** [wheelhandler.h:78](#l00078)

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

**Definition** [wheelhandler.h:97](#l00097)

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

**Definition** [wheelhandler.h:49](#l00049)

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

**Definition** [wheelhandler.h:89](#l00089)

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

**Definition** [wheelhandler.h:42](#l00042)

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

**Definition** [wheelhandler.h:122](#l00122)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1Settings_html" class="ttc">

<div class="ttname">

[Kirigami::Platform::Settings](classKirigami_1_1Platform_1_1Settings.html)

</div>

<div class="ttdoc">

Provides global kirigami settings about the current device setup under
the singleton "Settings".

</div>

<div class="ttdef">

**Definition** [settings.h:27](settings_8h_source.html#l00026)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1Units_html" class="ttc">

<div class="ttname">

[Kirigami::Platform::Units](classKirigami_1_1Platform_1_1Units.html)

</div>

<div class="ttdoc">

A set of values to define semantically sizes and durations.

</div>

<div class="ttdef">

**Definition** [units.h:83](units_8h_source.html#l00082)

</div>

</div>

<div id="aclassWheelHandler_html" class="ttc">

<div class="ttname">

[WheelHandler](classWheelHandler.html)

</div>

<div class="ttdoc">

Handles scrolling for a Flickable and 2 attached ScrollBars.

</div>

<div class="ttdef">

**Definition** [wheelhandler.h:191](#l00190)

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

**Definition** [wheelhandler.h:255](#l00255)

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

**Definition** [wheelhandler.h:227](#l00227)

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

**Definition** [wheelhandler.h:238](#l00238)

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

**Definition** [wheelhandler.h:278](#l00278)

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

**Definition**
[wheelhandler.cpp:657](wheelhandler_8cpp_source.html#l00657)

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

**Definition** [wheelhandler.h:201](#l00201)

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

**Definition**
[wheelhandler.cpp:679](wheelhandler_8cpp_source.html#l00679)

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

**Definition** [wheelhandler.h:214](#l00214)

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

**Definition**
[wheelhandler.cpp:646](wheelhandler_8cpp_source.html#l00646)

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

**Definition**
[wheelhandler.cpp:668](wheelhandler_8cpp_source.html#l00668)

</div>

</div>

<div id="aclassWheelHandler_html_adb2cded2abba9484cee0380d23c2a063"
class="ttc">

<div class="ttname">

[WheelHandler::scrollFlickableTarget](classWheelHandler.html#adb2cded2abba9484cee0380d23c2a063)

</div>

<div class="ttdeci">

bool scrollFlickableTarget

</div>

<div class="ttdoc">

This property holds whether the WheelHandler can use wheel events to
scroll the Flickable.

</div>

<div class="ttdef">

**Definition** [wheelhandler.h:302](#l00302)

</div>

</div>

<div id="aclassWheelHandler_html_ade56d87aa85260900ee9fd447578f435"
class="ttc">

<div class="ttname">

[WheelHandler::blockTargetWheel](classWheelHandler.html#ade56d87aa85260900ee9fd447578f435)

</div>

<div class="ttdeci">

bool blockTargetWheel

</div>

<div class="ttdoc">

This property holds whether the WheelHandler blocks all wheel events
from reaching the Flickable.

</div>

<div class="ttdef">

**Definition** [wheelhandler.h:293](#l00293)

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
