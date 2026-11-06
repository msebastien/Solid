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

tabletmodewatcher.cpp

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2018 Marco
Martin \<mart@kde.org\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment"> \* SPDX-FileCopyrightText: 2023 Harald
Sitter \<sitter@kde.org\></span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno">
5</span><span class="comment"> \* SPDX-License-Identifier:
LGPL-2.0-or-later</span>

</div>

<div class="line">

<span id="l00006"></span><span class="lineno">
6</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno"> 7</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#include
"tabletmodewatcher.h"</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include \<QCoreApplication\></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#if
defined(KIRIGAMI_ENABLE_DBUS)</span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include
"settings_interface.h"</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="preprocessor">\#include \<QDBusConnection\></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="preprocessor">\#endif</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="keyword">using namespace
</span>Qt::Literals::StringLiterals;

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment">// TODO: All the dbus stuff should be
conditional, optional win32 support</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="keyword">namespace </span>Kirigami

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>{

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="keyword">namespace </span>Platform

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>{

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="keyword">class </span>TabletModeWatcherSingleton

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>{

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>
TabletModeWatcher self;

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>};

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span>Q_GLOBAL_STATIC(TabletModeWatcherSingleton,
privateTabletModeWatcherSelf)

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="keyword">class </span>TabletModeWatcherPrivate

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>{

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>
<span class="keyword">static</span>
<span class="keyword">constexpr</span> <span class="keyword">auto</span>
PORTAL_GROUP =
<span class="stringliteral">"org.kde.TabletMode"</span>\_L1;

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>
<span class="keyword">static</span>
<span class="keyword">constexpr</span> <span class="keyword">auto</span>
KEY_AVAILABLE = <span class="stringliteral">"available"</span>\_L1;

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>
<span class="keyword">static</span>
<span class="keyword">constexpr</span> <span class="keyword">auto</span>
KEY_ENABLED = <span class="stringliteral">"enabled"</span>\_L1;

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>
TabletModeWatcherPrivate(TabletModeWatcher \*watcher)

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span> : q(watcher)

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> {

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>
<span class="comment">// Called here to avoid collisions with
application event types so we should use</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
<span class="comment">// registerEventType for generating the event
types.</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>
TabletModeChangedEvent::type =
QEvent::Type(QEvent::registerEventType());

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="preprocessor">\#if !defined(KIRIGAMI_ENABLE_DBUS)
&& (defined(Q_OS_ANDROID) \|\| defined(Q_OS_IOS))</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
isTabletModeAvailable = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> isTabletMode =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="preprocessor">\#elif
defined(KIRIGAMI_ENABLE_DBUS)</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
<span class="comment">// Mostly for debug purposes and for platforms
which are always mobile,</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
<span class="comment">// such as Plasma Mobile</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
<span class="keywordflow">if</span>
(qEnvironmentVariableIsSet(<span class="stringliteral">"QT_QUICK_CONTROLS_MOBILE"</span>)
\|\|
qEnvironmentVariableIsSet(<span class="stringliteral">"KDE_KIRIGAMI_TABLET_MODE"</span>))
{

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span> isTabletMode =
(QString::fromLatin1(qgetenv(<span class="stringliteral">"QT_QUICK_CONTROLS_MOBILE"</span>))
== QLatin1String(<span class="stringliteral">"1"</span>)

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> \|\|
QString::fromLatin1(qgetenv(<span class="stringliteral">"QT_QUICK_CONTROLS_MOBILE"</span>))
== QLatin1String(<span class="stringliteral">"true"</span>))

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span> \|\|
(QString::fromLatin1(qgetenv(<span class="stringliteral">"KDE_KIRIGAMI_TABLET_MODE"</span>))
== QLatin1String(<span class="stringliteral">"1"</span>)

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> \|\|
QString::fromLatin1(qgetenv(<span class="stringliteral">"KDE_KIRIGAMI_TABLET_MODE"</span>))
== QLatin1String(<span class="stringliteral">"true"</span>));

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
isTabletModeAvailable = isTabletMode;

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span>
(qEnvironmentVariableIsSet(<span class="stringliteral">"QT_NO_XDG_DESKTOP_PORTAL"</span>))
{

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> isTabletMode =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>
qDBusRegisterMetaType\<VariantMapMap\>();

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
<span class="keyword">auto</span> portal =
<span class="keyword">new</span>
OrgFreedesktopPortalSettingsInterface(u<span class="stringliteral">"org.freedesktop.portal.Desktop"</span>\_s,

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>
u<span class="stringliteral">"/org/freedesktop/portal/desktop"</span>\_s,

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>
QDBusConnection::sessionBus(),

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span> q);

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
QObject::connect(portal,

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>
&OrgFreedesktopPortalSettingsInterface::SettingChanged,

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> q,

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>
\[<span class="keyword">this</span>\](<span class="keyword">const</span>
QString &group, <span class="keyword">const</span> QString &key,
<span class="keyword">const</span> QDBusVariant &value) {

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>
<span class="keywordflow">if</span> (group != PORTAL_GROUP) {

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> }

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>
<span class="keywordflow">if</span> (key == KEY_AVAILABLE) {

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> Q_EMIT
q-\>tabletModeAvailableChanged(value.variant().toBool());

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (key == KEY_ENABLED) {

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>
setIsTablet(value.variant().toBool());

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> }

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> });

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>
<span class="keyword">auto</span> readAllProps = \[portal,
<span class="keyword">this</span>\] {

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
reply = portal-\>ReadAll({PORTAL_GROUP});

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>
<span class="keyword">auto</span> watcher =
<span class="keyword">new</span> QDBusPendingCallWatcher(reply, q);

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
QObject::connect(watcher, &QDBusPendingCallWatcher::finished, q,
\[<span class="keyword">this</span>, watcher\]() {

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>
watcher-\>deleteLater();

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>
QDBusPendingReply\<VariantMapMap\> reply = \*watcher;

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
properties = reply.value().value(PORTAL_GROUP);

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span> Q_EMIT
q-\>tabletModeAvailableChanged(properties\[KEY_AVAILABLE\].toBool());

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>
setIsTablet(properties\[KEY_ENABLED\].toBool());

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> });

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span> };

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>
<span class="comment">// If app.exec() has not been called yet, give Qt
the chance to register us with the host portal</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>
<span class="keywordflow">if</span>
(QThread::currentThread()-\>loopLevel() == 0) {

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>
QMetaObject::invokeMethod(q, readAllProps, Qt::QueuedConnection);

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> readAllProps();

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span> }

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span> }

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment">// TODO: case for Windows</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="preprocessor">\#endif</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> }

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>
~TabletModeWatcherPrivate() = <span class="keywordflow">default</span>;

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>
<span class="keywordtype">void</span>
setIsTablet(<span class="keywordtype">bool</span> tablet);

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
TabletModeWatcher \*q;

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span> QList\<QObject
\*\> watchers;

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
<span class="keywordtype">bool</span> isTabletModeAvailable =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
<span class="keywordtype">bool</span> isTabletMode =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>};

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="keywordtype">void</span>
TabletModeWatcherPrivate::setIsTablet(<span class="keywordtype">bool</span>
tablet)

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>{

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
<span class="keywordflow">if</span> (isTabletMode == tablet) {

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span> }

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span> isTabletMode =
tablet;

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>
TabletModeChangedEvent <span class="keyword">event</span>{tablet};

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span> Q_EMIT
q-\>tabletModeChanged(tablet);

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
\*w : watchers) {

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>
QCoreApplication::sendEvent(w, &event);

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span> }

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>}

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span>TabletModeWatcher::TabletModeWatcher(QObject \*parent)

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span> :
QObject(parent)

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span> , d(new
TabletModeWatcherPrivate(this))

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>{

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>}

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span>TabletModeWatcher::~TabletModeWatcher()

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>{

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>
<span class="keyword">delete</span> d;

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>}

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
136</span>TabletModeWatcher \*TabletModeWatcher::self()

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>{

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>
<span class="keywordflow">return</span>
&privateTabletModeWatcherSelf()-\>self;

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>}

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
141</span><span class="keywordtype">bool</span>
TabletModeWatcher::isTabletModeAvailable()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
142</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>
<span class="keywordflow">return</span> d-\>isTabletModeAvailable;

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>}

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="keywordtype">bool</span>
TabletModeWatcher::isTabletMode()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>
<span class="keywordflow">return</span> d-\>isTabletMode;

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span>}

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>

</div>

<div id="foldopen00151" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00151"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1TabletModeWatcher.html#a3698be3816b1cdb8406eb094a163bb1f"
class="line">151</a></span><span class="keywordtype">void</span> <a
href="classKirigami_1_1Platform_1_1TabletModeWatcher.html#a3698be3816b1cdb8406eb094a163bb1f"
class="code hl_function">TabletModeWatcher::addWatcher</a>(QObject
\*watcher)

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>{

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>
d-\>watchers.append(watcher);

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>}

</div>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>

</div>

<div id="foldopen00156" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00156"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1TabletModeWatcher.html#a55be4aa7160cbca22a4851e2060cef11"
class="line">156</a></span><span class="keywordtype">void</span> <a
href="classKirigami_1_1Platform_1_1TabletModeWatcher.html#a55be4aa7160cbca22a4851e2060cef11"
class="code hl_function">TabletModeWatcher::removeWatcher</a>(QObject
\*watcher)

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>{

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>
d-\>watchers.removeAll(watcher);

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>}

</div>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>}

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span>}

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno">
164</span><span class="preprocessor">\#include
"moc_tabletmodewatcher.cpp"</span>

</div>

<div id="aclassKirigami_1_1Platform_1_1TabletModeWatcher_html_a3698be3816b1cdb8406eb094a163bb1f"
class="ttc">

<div class="ttname">

[Kirigami::Platform::TabletModeWatcher::addWatcher](classKirigami_1_1Platform_1_1TabletModeWatcher.html#a3698be3816b1cdb8406eb094a163bb1f)

</div>

<div class="ttdeci">

void addWatcher(QObject \*watcher)

</div>

<div class="ttdef">

**Definition** [tabletmodewatcher.cpp:151](#l00151)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1TabletModeWatcher_html_a55be4aa7160cbca22a4851e2060cef11"
class="ttc">

<div class="ttname">

[Kirigami::Platform::TabletModeWatcher::removeWatcher](classKirigami_1_1Platform_1_1TabletModeWatcher.html#a55be4aa7160cbca22a4851e2060cef11)

</div>

<div class="ttdeci">

void removeWatcher(QObject \*watcher)

</div>

<div class="ttdef">

**Definition** [tabletmodewatcher.cpp:156](#l00156)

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
