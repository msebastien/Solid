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

virtualkeyboardwatcher.cpp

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
3</span><span class="comment"> \* SPDX-FileCopyrightText: 2021 Arjen
Hiemstra \<ahiemstra@heimr.nl\></span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="comment"> \* SPDX-FileCopyrightText: 2023 Harald
Sitter \<sitter@kde.org\></span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno">
5</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00006"></span><span class="lineno">
6</span><span class="comment"> \* SPDX-License-Identifier:
LGPL-2.0-or-later</span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno">
7</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include
"virtualkeyboardwatcher.h"</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#ifdef KIRIGAMI_ENABLE_DBUS</span>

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
14</span><span class="preprocessor">\#include
\<QDBusPendingCallWatcher\></span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="preprocessor">\#endif</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="preprocessor">\#include
"kirigamiplatform_logging.h"</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="keyword">using namespace
</span>Qt::Literals::StringLiterals;

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="keyword">namespace </span>Kirigami

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>{

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="keyword">namespace </span>Platform

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>{

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span>Q_GLOBAL_STATIC(<a href="classKirigami_1_1Platform_1_1VirtualKeyboardWatcher.html"
class="code hl_class">VirtualKeyboardWatcher</a>,
virtualKeyboardWatcherSelf)

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="keyword">class </span>KIRIGAMIPLATFORM_NO_EXPORT
<a href="classKirigami_1_1Platform_1_1VirtualKeyboardWatcher.html"
class="code hl_class">VirtualKeyboardWatcher</a>::Private

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>{

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>
<span class="keyword">static</span>
<span class="keyword">constexpr</span> <span class="keyword">auto</span>
serviceName =
<span class="stringliteral">"org.freedesktop.portal.Desktop"</span>\_L1;

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>
<span class="keyword">static</span>
<span class="keyword">constexpr</span> <span class="keyword">auto</span>
objectName =
<span class="stringliteral">"/org/freedesktop/portal/desktop"</span>\_L1;

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>
<span class="keyword">static</span>
<span class="keyword">constexpr</span> <span class="keyword">auto</span>
interfaceName =
<span class="stringliteral">"org.kde.kwin.VirtualKeyboard"</span>\_L1;

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>
<span class="keyword">static</span>
<span class="keyword">constexpr</span> <span class="keyword">auto</span>
GROUP =
<span class="stringliteral">"org.kde.VirtualKeyboard"</span>\_L1;

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>
<span class="keyword">static</span>
<span class="keyword">constexpr</span> <span class="keyword">auto</span>
KEY_AVAILABLE = <span class="stringliteral">"available"</span>\_L1;

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>
<span class="keyword">static</span>
<span class="keyword">constexpr</span> <span class="keyword">auto</span>
KEY_ENABLED = <span class="stringliteral">"enabled"</span>\_L1;

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>
<span class="keyword">static</span>
<span class="keyword">constexpr</span> <span class="keyword">auto</span>
KEY_ACTIVE = <span class="stringliteral">"active"</span>\_L1;

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>
<span class="keyword">static</span>
<span class="keyword">constexpr</span> <span class="keyword">auto</span>
KEY_VISIBLE = <span class="stringliteral">"visible"</span>\_L1;

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
<span class="keyword">static</span>
<span class="keyword">constexpr</span> <span class="keyword">auto</span>
KEY_WILL_SHOW_ON_ACTIVE =
<span class="stringliteral">"willShowOnActive"</span>\_L1;

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
Private(VirtualKeyboardWatcher \*qq)

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> : q(qq)

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> {

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="preprocessor">\#ifdef KIRIGAMI_ENABLE_DBUS</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>
qDBusRegisterMetaType\<VariantMapMap\>();

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>
settingsInterface = <span class="keyword">new</span>
OrgFreedesktopPortalSettingsInterface(serviceName, objectName,
QDBusConnection::sessionBus(), q);

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>
QObject::connect(settingsInterface,

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>
&OrgFreedesktopPortalSettingsInterface::SettingChanged,

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span> q,

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
\[<span class="keyword">this</span>\](<span class="keyword">const</span>
QString &group, <span class="keyword">const</span> QString &key,
<span class="keyword">const</span> QDBusVariant &value) {

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
<span class="keywordflow">if</span> (group != GROUP) {

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> }

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>
<span class="keywordflow">if</span> (key == KEY_AVAILABLE) {

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span> available =
value.variant().toBool();

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> Q_EMIT
q-\>availableChanged();

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (key == KEY_ENABLED) {

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> enabled =
value.variant().toBool();

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span> Q_EMIT
q-\>enabledChanged();

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (key == KEY_ACTIVE) {

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span> active =
value.variant().toBool();

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span> Q_EMIT
q-\>activeChanged();

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (key == KEY_VISIBLE) {

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> visible =
value.variant().toBool();

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> Q_EMIT
q-\>visibleChanged();

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (key == KEY_WILL_SHOW_ON_ACTIVE) {

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>
willShowOnActive = value.variant().toBool();

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> }

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> });

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>
getAllProperties();

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="preprocessor">\#endif</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> }

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>
VirtualKeyboardWatcher \*q;

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="preprocessor">\#ifdef KIRIGAMI_ENABLE_DBUS</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>
<span class="keywordtype">void</span> getAllProperties();

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>
<span class="keywordtype">void</span> updateWillShowOnActive();

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>
OrgFreedesktopPortalSettingsInterface \*settingsInterface =
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>
QDBusPendingCallWatcher \*willShowOnActiveCall =
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="preprocessor">\#endif</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
<span class="keywordtype">bool</span> available =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>
<span class="keywordtype">bool</span> enabled =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>
<span class="keywordtype">bool</span> active =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>
<span class="keywordtype">bool</span> visible =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>
<span class="keywordtype">bool</span> willShowOnActive =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>};

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span>VirtualKeyboardWatcher::VirtualKeyboardWatcher(QObject
\*parent)

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> :
QObject(parent)

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span> ,
d(std::make_unique\<Private\>(this))

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>{

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>}

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span>VirtualKeyboardWatcher::~VirtualKeyboardWatcher() =
<span class="keywordflow">default</span>;

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="keywordtype">bool</span>
VirtualKeyboardWatcher::available()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
<span class="keywordflow">return</span> d-\>available;

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>}

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="keywordtype">bool</span>
VirtualKeyboardWatcher::enabled()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>
<span class="keywordflow">return</span> d-\>enabled;

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>}

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="keywordtype">bool</span>
VirtualKeyboardWatcher::active()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>
<span class="keywordflow">return</span> d-\>active;

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>}

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="keywordtype">bool</span>
VirtualKeyboardWatcher::visible()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>
<span class="keywordflow">return</span> d-\>visible;

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>}

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="keywordtype">bool</span>
VirtualKeyboardWatcher::willShowOnActive()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="preprocessor">\#ifdef KIRIGAMI_ENABLE_DBUS</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>
d-\>updateWillShowOnActive();

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="preprocessor">\#endif</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
<span class="keywordflow">return</span> d-\>willShowOnActive;

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>}

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span>VirtualKeyboardWatcher \*VirtualKeyboardWatcher::self()

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>{

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>
<span class="keywordflow">return</span> virtualKeyboardWatcherSelf();

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>}

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
136</span><span class="preprocessor">\#ifdef KIRIGAMI_ENABLE_DBUS</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="keywordtype">void</span>
VirtualKeyboardWatcher::Private::updateWillShowOnActive()

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>{

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>
<span class="keywordflow">if</span> (willShowOnActiveCall) {

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span> }

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>
willShowOnActiveCall = <span class="keyword">new</span>
QDBusPendingCallWatcher(settingsInterface-\>Read(GROUP,
KEY_WILL_SHOW_ON_ACTIVE), q);

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span>
connect(willShowOnActiveCall, &QDBusPendingCallWatcher::finished, q,
\[<span class="keyword">this</span>\](<span class="keyword">auto</span>
call) {

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>
QDBusPendingReply\<QVariant\> reply = \*call;

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>
<span class="keywordflow">if</span> (reply.isError()) {

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>
qCDebug(KirigamiPlatform) \<\< reply.error().message();

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>
<span class="keywordflow">if</span>
(reply.value().value\<QDBusVariant\>().variant().toBool() !=
willShowOnActive) {

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>
willShowOnActive =
reply.value().value\<QDBusVariant\>().variant().toBool();

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span> Q_EMIT
q-\>willShowOnActiveChanged();

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span> }

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span> }

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>
call-\>deleteLater();

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>
willShowOnActiveCall = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span> });

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>}

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno">
160</span><span class="keywordtype">void</span>
VirtualKeyboardWatcher::Private::getAllProperties()

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>{

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span>
<span class="keyword">auto</span> call =
<span class="keyword">new</span>
QDBusPendingCallWatcher(settingsInterface-\>ReadAll({GROUP}), q);

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span> connect(call,
&QDBusPendingCallWatcher::finished, q,
\[<span class="keyword">this</span>\](<span class="keyword">auto</span>
call) {

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span>
QDBusPendingReply\<VariantMapMap\> reply = \*call;

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span>
<span class="keywordflow">if</span> (reply.isError()) {

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>
qCDebug(KirigamiPlatform) \<\< reply.error().message();

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
groupValues = reply.value().value(GROUP);

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span> available =
groupValues.value(KEY_AVAILABLE).toBool();

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span> enabled =
groupValues.value(KEY_ENABLED).toBool();

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span> active =
groupValues.value(KEY_ACTIVE).toBool();

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span> visible =
groupValues.value(KEY_VISIBLE).toBool();

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>
willShowOnActive = groupValues.value(KEY_WILL_SHOW_ON_ACTIVE).toBool();

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span> }

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span>
call-\>deleteLater();

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span> Q_EMIT
q-\>availableChanged();

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span> Q_EMIT
q-\>enabledChanged();

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span> Q_EMIT
q-\>activeChanged();

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span> Q_EMIT
q-\>visibleChanged();

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span> Q_EMIT
q-\>willShowOnActiveChanged();

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span> });

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>}

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span>

</div>

<div class="line">

<span id="l00185"></span><span class="lineno">
185</span><span class="preprocessor">\#endif</span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span>}

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span>}

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno">
190</span><span class="preprocessor">\#include
"moc_virtualkeyboardwatcher.cpp"</span>

</div>

<div id="aclassKirigami_1_1Platform_1_1VirtualKeyboardWatcher_html"
class="ttc">

<div class="ttname">

[Kirigami::Platform::VirtualKeyboardWatcher](classKirigami_1_1Platform_1_1VirtualKeyboardWatcher.html)

</div>

<div class="ttdoc">

This class reports on the status of KWin's VirtualKeyboard DBus
interface.

</div>

<div class="ttdef">

**Definition**
[virtualkeyboardwatcher.h:31](virtualkeyboardwatcher_8h_source.html#l00030)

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
