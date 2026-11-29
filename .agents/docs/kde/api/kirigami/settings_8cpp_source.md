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

settings.cpp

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2016 Marco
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
7</span><span class="preprocessor">\#include "settings.h"</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include \<QDebug\></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QFile\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<QGuiApplication\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include \<QIcon\></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="preprocessor">\#include \<QInputDevice\></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="preprocessor">\#include \<QMouseEvent\></span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="preprocessor">\#include \<QSettings\></span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="preprocessor">\#include \<QStandardPaths\></span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="preprocessor">\#include \<QWindow\></span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="preprocessor">\#include
\<QtGui/private/qguiapplication_p.h\></span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="preprocessor">\#include
\<QtGui/qpa/qplatformmenu.h\></span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="preprocessor">\#include
\<QtGui/qpa/qplatformtheme.h\></span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="preprocessor">\#include
"kirigamiplatform_version.h"</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="preprocessor">\#include
"smoothscrollwatcher.h"</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="preprocessor">\#include "styleselector.h"</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="preprocessor">\#include
"tabletmodewatcher.h"</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="keyword">namespace </span>Kirigami

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>{

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="keyword">namespace </span>Platform

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>{

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="keyword">class </span>SettingsSingleton

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>{

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> Settings self;

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>};

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span>Settings::Settings(QObject \*parent)

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span> :
QObject(parent)

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span> ,
m_hasTouchScreen(false)

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> ,
m_hasTransientTouchInput(false)

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>{

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
m_tabletModeAvailable =
TabletModeWatcher::self()-\>isTabletModeAvailable();

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>
connect(TabletModeWatcher::self(),
&TabletModeWatcher::tabletModeAvailableChanged,
<span class="keyword">this</span>,
\[<span class="keyword">this</span>\](<span class="keywordtype">bool</span>
tabletModeAvailable) {

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>
setTabletModeAvailable(tabletModeAvailable);

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span> });

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> m_tabletMode =
TabletModeWatcher::self()-\>isTabletMode();

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
connect(TabletModeWatcher::self(),
&TabletModeWatcher::tabletModeChanged,
<span class="keyword">this</span>,
\[<span class="keyword">this</span>\](<span class="keywordtype">bool</span>
tabletMode) {

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
setTabletMode(tabletMode);

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span> });

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="preprocessor">\#if defined(Q_OS_ANDROID) \|\|
defined(Q_OS_IOS) \|\| defined(UBUNTU_TOUCH)</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span> m_mobile =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>
m_hasTouchScreen = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="preprocessor">\#else</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>
<span class="comment">// Mostly for debug purposes and for platforms
which are always mobile,</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
<span class="comment">// such as Plasma Mobile</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>
<span class="keywordflow">if</span>
(qEnvironmentVariableIsSet(<span class="stringliteral">"QT_QUICK_CONTROLS_MOBILE"</span>))
{

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span> m_mobile =
QByteArrayList{<span class="stringliteral">"1"</span>,
<span class="stringliteral">"true"</span>}.contains(qgetenv(<span class="stringliteral">"QT_QUICK_CONTROLS_MOBILE"</span>));

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span> m_mobile =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span> }

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
touchDevices = QInputDevice::devices();

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
touchDeviceType = QInputDevice::DeviceType::TouchScreen;

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
<span class="keyword">auto</span> &device : touchDevices) {

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>
<span class="keywordflow">if</span> (device-\>type() == touchDeviceType)
{

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>
m_hasTouchScreen = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span> }

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> }

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>
<span class="keywordflow">if</span> (m_hasTouchScreen) {

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> connect(qApp,
&QGuiApplication::focusWindowChanged, <span class="keyword">this</span>,
\[<span class="keyword">this</span>\](QWindow \*win) {

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>
<span class="keywordflow">if</span> (win) {

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>
win-\>installEventFilter(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> }

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> });

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> }

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="preprocessor">\#endif</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>
<span class="keyword">auto</span> bar =
QGuiApplicationPrivate::platformTheme()-\>createPlatformMenuBar();

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
m_hasPlatformMenuBar = bar != <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>
<span class="keywordflow">if</span> (bar !=
<span class="keyword">nullptr</span>) {

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>
bar-\>deleteLater();

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> }

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>
<span class="keyword">const</span> QString configPath =
QStandardPaths::locate(QStandardPaths::ConfigLocation,
QStringLiteral(<span class="stringliteral">"kdeglobals"</span>));

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>
<span class="keywordflow">if</span> (QFile::exists(configPath)) {

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span> QSettings
globals(configPath, QSettings::IniFormat);

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>
globals.beginGroup(QStringLiteral(<span class="stringliteral">"KDE"</span>));

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> m_scrollLines =
qMax(1,
globals.value(QStringLiteral(<span class="stringliteral">"WheelScrollLines"</span>),
3).toInt());

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> m_smoothScroll
=
globals.value(QStringLiteral(<span class="stringliteral">"SmoothScroll"</span>),
<span class="keyword">true</span>).toBool();

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> m_scrollLines =
3;

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span> m_smoothScroll
= <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span> }

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>
connect(SmoothScrollWatcher::self(),
&SmoothScrollWatcher::enabledChanged, <span class="keyword">this</span>,
\[<span class="keyword">this</span>\](<span class="keywordtype">bool</span>
enabled) {

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> m_smoothScroll
= enabled;

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span> Q_EMIT
smoothScrollChanged();

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span> });

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>}

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span>Settings::~Settings()

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>{

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>}

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="keywordtype">bool</span>
Settings::eventFilter(QObject \*watched, QEvent \*event)

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>{

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>
Q_UNUSED(watched)

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
<span class="keywordflow">switch</span> (event-\>type()) {

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
<span class="keywordflow">case</span> QEvent::TouchBegin:

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>
setTransientTouchInput(<span class="keyword">true</span>);

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>
<span class="keywordflow">case</span> QEvent::MouseButtonPress:

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>
<span class="keywordflow">case</span> QEvent::MouseMove: {

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span> QMouseEvent
\*me = <span class="keyword">static_cast\<</span>QMouseEvent
\*<span class="keyword">\></span>(event);

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>
<span class="keywordflow">if</span> (me-\>source() ==
Qt::MouseEventNotSynthesized) {

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>
setTransientTouchInput(<span class="keyword">false</span>);

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span> }

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span> }

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>
<span class="keywordflow">case</span> QEvent::Wheel:

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>
setTransientTouchInput(<span class="keyword">false</span>);

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>
<span class="keywordflow">default</span>:

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span> }

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>}

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
134</span><span class="keywordtype">void</span>
Settings::setTabletModeAvailable(<span class="keywordtype">bool</span>
mobileAvailable)

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>{

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>
<span class="keywordflow">if</span> (mobileAvailable ==
m_tabletModeAvailable) {

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span> }

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>
m_tabletModeAvailable = mobileAvailable;

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span> Q_EMIT
tabletModeAvailableChanged();

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>}

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
144</span><span class="keywordtype">bool</span>
Settings::isTabletModeAvailable()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>
<span class="keywordflow">return</span> m_tabletModeAvailable;

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>}

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
149</span><span class="keywordtype">void</span>
Settings::setIsMobile(<span class="keywordtype">bool</span> mobile)

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>{

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>
<span class="keywordflow">if</span> (mobile == m_mobile) {

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span> }

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span> m_mobile =
mobile;

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span> Q_EMIT
isMobileChanged();

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>}

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno">
159</span><span class="keywordtype">bool</span>
Settings::isMobile()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno">
160</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>
<span class="keywordflow">return</span> m_mobile;

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span>}

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno">
164</span><span class="keywordtype">void</span>
Settings::setTabletMode(<span class="keywordtype">bool</span> tablet)

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span>{

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>
<span class="keywordflow">if</span> (tablet == m_tabletMode) {

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span> }

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span> m_tabletMode =
tablet;

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span> Q_EMIT
tabletModeChanged();

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span>}

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno">
174</span><span class="keywordtype">bool</span>
Settings::tabletMode()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno">
175</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span>
<span class="keywordflow">return</span> m_tabletMode;

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span>}

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span>

</div>

<div class="line">

<span id="l00179"></span><span class="lineno">
179</span><span class="keywordtype">void</span>
Settings::setTransientTouchInput(<span class="keywordtype">bool</span>
touch)

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span>{

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>
<span class="keywordflow">if</span> (touch == m_hasTransientTouchInput)
{

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span> }

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span>

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span>
m_hasTransientTouchInput = touch;

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span>
<span class="keywordflow">if</span> (!m_tabletMode) {

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span> Q_EMIT
hasTransientTouchInputChanged();

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span> }

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span>}

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span>

</div>

<div class="line">

<span id="l00191"></span><span class="lineno">
191</span><span class="keywordtype">bool</span>
Settings::hasTransientTouchInput()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00192"></span><span class="lineno">
192</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span>
<span class="keywordflow">return</span> m_hasTransientTouchInput \|\|
m_tabletMode;

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>}

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span>

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span>QString
Settings::style()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno">
197</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span>
<span class="keywordflow">return</span> m_style.isEmpty() ?
StyleSelector::style() : m_style;

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span>}

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>

</div>

<div class="line">

<span id="l00201"></span><span class="lineno">
201</span><span class="keywordtype">void</span>
Settings::setStyle(<span class="keyword">const</span> QString &style)

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>{

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span> m_style =
style;

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span>}

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span>

</div>

<div class="line">

<span id="l00206"></span><span class="lineno">
206</span><span class="keywordtype">int</span>
Settings::mouseWheelScrollLines()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00207"></span><span class="lineno">
207</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span>
<span class="keywordflow">return</span> m_scrollLines;

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span>}

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span>

</div>

<div class="line">

<span id="l00211"></span><span class="lineno">
211</span><span class="keywordtype">bool</span>
Settings::smoothScroll()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00212"></span><span class="lineno">
212</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span>
<span class="keywordflow">return</span> m_smoothScroll;

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span>}

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span>

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span>QStringList
Settings::information()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00217"></span><span class="lineno">
217</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span>
<span class="keywordflow">return</span> {

</div>

<div class="line">

<span id="l00219"></span><span class="lineno">
219</span><span class="preprocessor">\#ifndef
KIRIGAMI_BUILD_TYPE_STATIC</span>

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span>
tr(<span class="stringliteral">"KDE Frameworks
%1"</span>).arg(QStringLiteral(KIRIGAMIPLATFORM_VERSION_STRING)),

</div>

<div class="line">

<span id="l00221"></span><span class="lineno">
221</span><span class="preprocessor">\#endif</span>

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span>
tr(<span class="stringliteral">"The %1 windowing
system"</span>).arg(QGuiApplication::platformName()),

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span>
tr(<span class="stringliteral">"Qt %2 (built against
%3)"</span>).arg(QString::fromLocal8Bit(qVersion()),
QStringLiteral(QT_VERSION_STR))};

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span>}

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span>

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>QVariant
Settings::applicationWindowIcon()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00227"></span><span class="lineno">
227</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span>
<span class="keyword">const</span> QIcon &windowIcon =
qApp-\>windowIcon();

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span>
<span class="keywordflow">if</span> (windowIcon.isNull()) {

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span>
<span class="keywordflow">return</span> QVariant();

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span> }

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span>
<span class="keywordflow">return</span> windowIcon;

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span>}

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span>

</div>

<div class="line">

<span id="l00235"></span><span class="lineno">
235</span><span class="keywordtype">bool</span>
Settings::hasPlatformMenuBar()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00236"></span><span class="lineno">
236</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span>
<span class="keywordflow">return</span> m_hasPlatformMenuBar;

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span>}

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span>

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span>}

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span>}

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span>

</div>

<div class="line">

<span id="l00243"></span><span class="lineno">
243</span><span class="preprocessor">\#include "moc_settings.cpp"</span>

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
