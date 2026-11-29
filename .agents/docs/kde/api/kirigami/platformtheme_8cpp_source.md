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

platformtheme.cpp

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2017 Marco
Martin \<mart@kde.org\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment"> \* SPDX-FileCopyrightText: 2021 Arjen
Hiemstra \<ahiemstra@heimr.nl\></span>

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
8</span><span class="preprocessor">\#include "platformtheme.h"</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include "basictheme_p.h"</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include
"platformpluginfactory.h"</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include "stylehints.h"</span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="preprocessor">\#include \<QDebug\></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="preprocessor">\#include \<QDir\></span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="preprocessor">\#include \<QFontDatabase\></span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="preprocessor">\#include \<QGuiApplication\></span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="preprocessor">\#include \<QPluginLoader\></span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="preprocessor">\#include \<QPointer\></span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="preprocessor">\#include \<QQmlContext\></span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="preprocessor">\#include \<QQmlEngine\></span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="preprocessor">\#include \<QQuickStyle\></span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="preprocessor">\#include \<QQuickWindow\></span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="preprocessor">\#include \<array\></span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="preprocessor">\#include \<cinttypes\></span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="preprocessor">\#include \<functional\></span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="preprocessor">\#include \<memory\></span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="preprocessor">\#include \<unordered_map\></span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="preprocessor">\#include
"kirigamiplatform_logging.h"</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="keyword">namespace </span>Kirigami

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>{

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="keyword">namespace </span>Platform

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>{

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="keyword">template</span>\<\>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span>KIRIGAMIPLATFORM_EXPORT QEvent::Type
PlatformThemeEvents::DataChangedEvent::type = QEvent::None;

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="keyword">template</span>\<\>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span>KIRIGAMIPLATFORM_EXPORT QEvent::Type
PlatformThemeEvents::ColorSetChangedEvent::type = QEvent::None;

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="keyword">template</span>\<\>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span>KIRIGAMIPLATFORM_EXPORT QEvent::Type
PlatformThemeEvents::ColorGroupChangedEvent::type = QEvent::None;

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="keyword">template</span>\<\>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span>KIRIGAMIPLATFORM_EXPORT QEvent::Type
PlatformThemeEvents::ColorChangedEvent::type = QEvent::None;

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="keyword">template</span>\<\>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span>KIRIGAMIPLATFORM_EXPORT QEvent::Type
PlatformThemeEvents::FontChangedEvent::type = QEvent::None;

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="keyword">template</span>\<\>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span>KIRIGAMIPLATFORM_EXPORT QEvent::Type
PlatformThemeEvents::FrameContrastChangedEvent::type = QEvent::None;

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment">// Initialize event types.</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment">// We want to avoid collisions with
application event types so we should use</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment">// registerEventType for generating the
event types. Unfortunately, that method</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment">// is not constexpr so we need to call it
somewhere during application startup.</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment">// This struct handles that.</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="keyword">struct </span>TypeInitializer {

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
TypeInitializer()

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> {

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
PlatformThemeEvents::DataChangedEvent::type =
QEvent::Type(QEvent::registerEventType());

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>
PlatformThemeEvents::ColorSetChangedEvent::type =
QEvent::Type(QEvent::registerEventType());

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
PlatformThemeEvents::ColorGroupChangedEvent::type =
QEvent::Type(QEvent::registerEventType());

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>
PlatformThemeEvents::ColorChangedEvent::type =
QEvent::Type(QEvent::registerEventType());

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>
PlatformThemeEvents::FontChangedEvent::type =
QEvent::Type(QEvent::registerEventType());

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
PlatformThemeEvents::FrameContrastChangedEvent::type =
QEvent::Type(QEvent::registerEventType());

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span> }

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>};

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="keyword">static</span> TypeInitializer
initializer;

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment">// This value has to be kept in sync with
the value in KColorScheme kcolorscheme.cpp</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="keyword">static</span>
<span class="keyword">constexpr</span> qreal DefaultFrameContrast = 0.2;

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment">// This class encapsulates the actual
data of the Theme object. It may be shared</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment">// among several instances of
PlatformTheme, to ensure that the memory usage of</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment">// PlatformTheme stays low.</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="keyword">class </span>PlatformThemeData :
<span class="keyword">public</span> QObject

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>{

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> Q_OBJECT

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>
<span class="comment">// An enum for all colors in PlatformTheme.</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>
<span class="comment">// This is used so we can have a QHash of local
overrides in the</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>
<span class="comment">// PlatformTheme, which avoids needing to store
all these colors in</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>
<span class="comment">// PlatformTheme even when they're not
used.</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>
<span class="keyword">enum</span> ColorRole {

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span> TextColor,

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
DisabledTextColor,

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>
HighlightedTextColor,

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>
ActiveTextColor,

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> LinkColor,

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
VisitedLinkColor,

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>
NegativeTextColor,

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>
NeutralTextColor,

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>
PositiveTextColor,

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>
BackgroundColor,

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>
AlternateBackgroundColor,

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> HighlightColor,

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>
ActiveBackgroundColor,

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>
LinkBackgroundColor,

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>
VisitedLinkBackgroundColor,

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>
NegativeBackgroundColor,

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>
NeutralBackgroundColor,

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>
PositiveBackgroundColor,

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> FocusColor,

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span> HoverColor,

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
<span class="comment">// This should always be the last item. It
indicates how many items</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
<span class="comment">// there are and is used for the storage array
below.</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>
ColorRoleCount,

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span> };

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
<span class="keyword">using </span>ColorMap =
std::unordered_map\<std::underlying_type\<ColorRole\>::type, QColor\>;

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>
<span class="comment">// Which PlatformTheme instance "owns" this data
object. Only the owner is</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>
<span class="comment">// allowed to make changes to data.</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
QPointer\<PlatformTheme\> owner;

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a6a8961179c585d484167de50013f57af"
class="code hl_enumeration">PlatformTheme::ColorSet</a> colorSet =
PlatformTheme::Window;

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#aed8705620e8e86f7f00d211653700837"
class="code hl_enumeration">PlatformTheme::ColorGroup</a> colorGroup =
PlatformTheme::Active;

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>
std::array\<QColor, ColorRoleCount\> colors;

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span> QFont
defaultFont;

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span> QFont
smallFont =
QFontDatabase::systemFont(QFontDatabase::SmallestReadableFont);

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span> QFont
fixedWidthFont = QFontDatabase::systemFont(QFontDatabase::FixedFont);

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span> QPalette
palette;

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>
<span class="comment">// A list of PlatformTheme instances that want to
be notified when the data</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>
<span class="comment">// changes. This is used instead of signal/slots
as this way we only store</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
<span class="comment">// a little bit of data and that data is shared
among instances, whereas</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>
<span class="comment">// signal/slots turn out to have a pretty large
memory overhead per instance.</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>
<span class="keyword">using </span>Watcher = PlatformTheme \*;

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>
QList\<Watcher\> watchers;

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span> qreal
frameContrast;

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>
<span class="keyword">inline</span>
<span class="keywordtype">void</span> setColorSet(PlatformTheme
\*sender, <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#a6a8961179c585d484167de50013f57af"
class="code hl_enumeration">PlatformTheme::ColorSet</a> set)

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span> {

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>
<span class="keywordflow">if</span> (sender != owner \|\| colorSet ==
set) {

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
<span class="keyword">auto</span> oldValue = colorSet;

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span> colorSet =
set;

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span>
notifyWatchers\<PlatformTheme::ColorSet\>(sender, oldValue, set);

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span> }

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>
<span class="keyword">inline</span>
<span class="keywordtype">void</span> setColorGroup(PlatformTheme
\*sender, <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#aed8705620e8e86f7f00d211653700837"
class="code hl_enumeration">PlatformTheme::ColorGroup</a> group)

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span> {

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>
<span class="keywordflow">if</span> (sender != owner \|\| colorGroup ==
group) {

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span> }

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>
<span class="keyword">auto</span> oldValue = colorGroup;

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span> colorGroup =
group;

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>
palette.setCurrentColorGroup(QPalette::ColorGroup(group));

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>
notifyWatchers\<PlatformTheme::ColorGroup\>(sender, oldValue, group);

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span> }

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span>
<span class="keyword">inline</span>
<span class="keywordtype">void</span> setColor(PlatformTheme \*sender,
ColorRole role, <span class="keyword">const</span> QColor &color)

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span> {

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span>
<span class="keywordflow">if</span> (sender != owner \|\| colors\[role\]
== color) {

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span> }

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>
<span class="keyword">auto</span> oldValue = colors\[role\];

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span> colors\[role\]
= color;

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>
updatePalette(palette, colors);

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>
notifyWatchers\<QColor\>(sender, oldValue, colors\[role\]);

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span> }

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span>
<span class="keyword">inline</span>
<span class="keywordtype">void</span> setDefaultFont(PlatformTheme
\*sender, <span class="keyword">const</span> QFont &font)

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span> {

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span>
<span class="keywordflow">if</span> (sender != owner \|\| font ==
defaultFont) {

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span> }

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>
<span class="keyword">auto</span> oldValue = defaultFont;

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span> defaultFont =
font;

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span>
notifyWatchers\<QFont\>(sender, oldValue, font);

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span> }

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span>

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span>
<span class="keyword">inline</span>
<span class="keywordtype">void</span> setSmallFont(PlatformTheme
\*sender, <span class="keyword">const</span> QFont &font)

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span> {

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span>
<span class="keywordflow">if</span> (sender != owner \|\| font ==
smallFont) {

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span> }

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span>
<span class="keyword">auto</span> oldValue = smallFont;

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span> smallFont =
font;

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span>

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span>
notifyWatchers\<QFont\>(sender, oldValue, smallFont);

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span> }

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span>

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>
<span class="keyword">inline</span>
<span class="keywordtype">void</span> setFixedWidthFont(PlatformTheme
\*sender, <span class="keyword">const</span> QFont &font)

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span> {

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span>
<span class="keywordflow">if</span> (sender != owner \|\| font ==
fixedWidthFont) {

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span> }

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span>

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span>
<span class="keyword">auto</span> oldValue = fixedWidthFont;

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span>

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span> fixedWidthFont
= font;

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span>

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span>
notifyWatchers\<QFont\>(sender, oldValue, fixedWidthFont);

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span> }

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span>

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span>
<span class="keyword">inline</span>
<span class="keywordtype">void</span> addChangeWatcher(PlatformTheme
\*<span class="keywordtype">object</span>)

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span> {

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span>
watchers.append(<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span> }

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span>

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span>
<span class="keyword">inline</span>
<span class="keywordtype">void</span> removeChangeWatcher(PlatformTheme
\*<span class="keywordtype">object</span>)

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span> {

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span>
watchers.removeOne(<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span> }

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span>

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span>
<span class="keyword">template</span>\<<span class="keyword">typename</span>
T\>

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>
<span class="keyword">inline</span>
<span class="keywordtype">void</span> notifyWatchers(PlatformTheme
\*sender, <span class="keyword">const</span> T &oldValue,
<span class="keyword">const</span> T &newValue)

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span> {

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
<span class="keywordtype">object</span> : std::as_const(watchers)) {

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span>
PlatformThemeEvents::PropertyChangedEvent\<T\> event(sender, oldValue,
newValue);

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span>
QCoreApplication::sendEvent(<span class="keywordtype">object</span>,
&event);

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span> }

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span> }

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span>

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span>
<span class="comment">// Update a palette from a list of colors.</span>

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span>
<span class="keyword">inline</span> <span class="keyword">static</span>
<span class="keywordtype">void</span> updatePalette(QPalette &palette,
<span class="keyword">const</span> std::array\<QColor, ColorRoleCount\>
&colors)

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span> {

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span>
<span class="keywordflow">for</span> (std::size_t i = 0; i \<
colors.size(); ++i) {

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span>
setPaletteColor(palette, ColorRole(i), colors.at(i));

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span> }

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span> }

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span>

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span>
<span class="comment">// Update a palette from a hash of colors.</span>

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span>
<span class="keyword">inline</span> <span class="keyword">static</span>
<span class="keywordtype">void</span> updatePalette(QPalette &palette,
<span class="keyword">const</span> ColorMap &colors)

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span> {

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
entry : colors) {

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>
setPaletteColor(palette, ColorRole(entry.first), entry.second);

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span> }

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span> }

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span>

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span>
<span class="keyword">inline</span> <span class="keyword">static</span>
<span class="keywordtype">void</span> setPaletteColor(QPalette &palette,
ColorRole role, <span class="keyword">const</span> QColor &color)

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span> {

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span>
<span class="keywordflow">switch</span> (role) {

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span>
<span class="keywordflow">case</span> TextColor:

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span>
palette.setColor(QPalette::Text, color);

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span>
palette.setColor(QPalette::WindowText, color);

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span>
palette.setColor(QPalette::ButtonText, color);

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span>
<span class="keywordflow">case</span> BackgroundColor:

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span>
palette.setColor(QPalette::Window, color);

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span>
palette.setColor(QPalette::Base, color);

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span>
palette.setColor(QPalette::Button, color);

</div>

<div class="line">

<span id="l00262"></span><span class="lineno"> 262</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00263"></span><span class="lineno"> 263</span>
<span class="keywordflow">case</span> AlternateBackgroundColor:

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span>
palette.setColor(QPalette::AlternateBase, color);

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span>
<span class="keywordflow">case</span> HighlightColor:

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span>
palette.setColor(QPalette::Highlight, color);

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span>
palette.setColor(QPalette::Accent, color);

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span>
<span class="keywordflow">case</span> HighlightedTextColor:

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span>
palette.setColor(QPalette::HighlightedText, color);

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span>
<span class="keywordflow">case</span> LinkColor:

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span>
palette.setColor(QPalette::Link, color);

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span>
<span class="keywordflow">case</span> VisitedLinkColor:

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span>
palette.setColor(QPalette::LinkVisited, color);

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span>

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span>
<span class="keywordflow">default</span>:

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span> }

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span> }

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span>

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span>
<span class="keyword">inline</span>
<span class="keywordtype">void</span> setFrameContrast(PlatformTheme
\*sender, qreal contrast)

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span> {

</div>

<div class="line">

<span id="l00287"></span><span class="lineno"> 287</span>
<span class="keywordflow">if</span> (sender != owner \|\| contrast ==
frameContrast) {

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> 289</span> }

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span>

</div>

<div class="line">

<span id="l00291"></span><span class="lineno"> 291</span>
<span class="keyword">auto</span> oldValue = frameContrast;

</div>

<div class="line">

<span id="l00292"></span><span class="lineno"> 292</span>

</div>

<div class="line">

<span id="l00293"></span><span class="lineno"> 293</span> frameContrast
= contrast;

</div>

<div class="line">

<span id="l00294"></span><span class="lineno"> 294</span>

</div>

<div class="line">

<span id="l00295"></span><span class="lineno"> 295</span>
notifyWatchers\<qreal\>(sender, oldValue, frameContrast);

</div>

<div class="line">

<span id="l00296"></span><span class="lineno"> 296</span> }

</div>

<div class="line">

<span id="l00297"></span><span class="lineno"> 297</span>};

</div>

<div class="line">

<span id="l00298"></span><span class="lineno"> 298</span>

</div>

<div class="line">

<span id="l00299"></span><span class="lineno">
299</span><span class="keyword">class </span>PlatformThemePrivate

</div>

<div class="line">

<span id="l00300"></span><span class="lineno"> 300</span>{

</div>

<div class="line">

<span id="l00301"></span><span class="lineno">
301</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00302"></span><span class="lineno"> 302</span>
PlatformThemePrivate()

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> 303</span> :
inherit(true)

</div>

<div class="line">

<span id="l00304"></span><span class="lineno"> 304</span> ,
supportsIconColoring(false)

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span> ,
pendingColorChange(false)

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span> ,
pendingChildUpdate(false)

</div>

<div class="line">

<span id="l00307"></span><span class="lineno"> 307</span> ,
useAlternateBackgroundColor(false)

</div>

<div class="line">

<span id="l00308"></span><span class="lineno"> 308</span> ,
colorSet(PlatformTheme::Window)

</div>

<div class="line">

<span id="l00309"></span><span class="lineno"> 309</span> ,
colorGroup(PlatformTheme::Active)

</div>

<div class="line">

<span id="l00310"></span><span class="lineno"> 310</span> ,
frameContrast(DefaultFrameContrast)

</div>

<div class="line">

<span id="l00311"></span><span class="lineno"> 311</span> {

</div>

<div class="line">

<span id="l00312"></span><span class="lineno"> 312</span> }

</div>

<div class="line">

<span id="l00313"></span><span class="lineno"> 313</span>

</div>

<div class="line">

<span id="l00314"></span><span class="lineno"> 314</span>
<span class="keyword">inline</span> QColor
color(<span class="keyword">const</span> PlatformTheme \*theme,
PlatformThemeData::ColorRole color)<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00315"></span><span class="lineno">
315</span><span class="keyword"> </span>{

</div>

<div class="line">

<span id="l00316"></span><span class="lineno"> 316</span>
<span class="keywordflow">if</span> (!data) {

</div>

<div class="line">

<span id="l00317"></span><span class="lineno"> 317</span>
<span class="keywordflow">return</span> QColor{};

</div>

<div class="line">

<span id="l00318"></span><span class="lineno"> 318</span> }

</div>

<div class="line">

<span id="l00319"></span><span class="lineno"> 319</span>

</div>

<div class="line">

<span id="l00320"></span><span class="lineno"> 320</span> QColor value =
data-\>colors.at(color);

</div>

<div class="line">

<span id="l00321"></span><span class="lineno"> 321</span>

</div>

<div class="line">

<span id="l00322"></span><span class="lineno"> 322</span>
<span class="keywordflow">if</span> (data-\>owner != theme &&
localOverrides) {

</div>

<div class="line">

<span id="l00323"></span><span class="lineno"> 323</span>
<span class="keyword">auto</span> itr = localOverrides-\>find(color);

</div>

<div class="line">

<span id="l00324"></span><span class="lineno"> 324</span>
<span class="keywordflow">if</span> (itr != localOverrides-\>end()) {

</div>

<div class="line">

<span id="l00325"></span><span class="lineno"> 325</span> value =
itr-\>second;

</div>

<div class="line">

<span id="l00326"></span><span class="lineno"> 326</span> }

</div>

<div class="line">

<span id="l00327"></span><span class="lineno"> 327</span> }

</div>

<div class="line">

<span id="l00328"></span><span class="lineno"> 328</span>

</div>

<div class="line">

<span id="l00329"></span><span class="lineno"> 329</span>
<span class="keywordflow">return</span> value;

</div>

<div class="line">

<span id="l00330"></span><span class="lineno"> 330</span> }

</div>

<div class="line">

<span id="l00331"></span><span class="lineno"> 331</span>

</div>

<div class="line">

<span id="l00332"></span><span class="lineno"> 332</span>
<span class="keyword">inline</span>
<span class="keywordtype">void</span> setColor(PlatformTheme \*theme,
PlatformThemeData::ColorRole color, <span class="keyword">const</span>
QColor &value)

</div>

<div class="line">

<span id="l00333"></span><span class="lineno"> 333</span> {

</div>

<div class="line">

<span id="l00334"></span><span class="lineno"> 334</span>
<span class="keywordflow">if</span> (!localOverrides) {

</div>

<div class="line">

<span id="l00335"></span><span class="lineno"> 335</span> localOverrides
= std::make_unique\<PlatformThemeData::ColorMap\>();

</div>

<div class="line">

<span id="l00336"></span><span class="lineno"> 336</span> }

</div>

<div class="line">

<span id="l00337"></span><span class="lineno"> 337</span>

</div>

<div class="line">

<span id="l00338"></span><span class="lineno"> 338</span>
<span class="keywordflow">if</span> (!value.isValid()) {

</div>

<div class="line">

<span id="l00339"></span><span class="lineno"> 339</span>
<span class="comment">// Invalid color, assume we are resetting the
value.</span>

</div>

<div class="line">

<span id="l00340"></span><span class="lineno"> 340</span>
<span class="keyword">auto</span> itr = localOverrides-\>find(color);

</div>

<div class="line">

<span id="l00341"></span><span class="lineno"> 341</span>
<span class="keywordflow">if</span> (itr != localOverrides-\>end()) {

</div>

<div class="line">

<span id="l00342"></span><span class="lineno"> 342</span>
PlatformThemeChangeTracker tracker(theme,
PlatformThemeChangeTracker::PropertyChange::Color);

</div>

<div class="line">

<span id="l00343"></span><span class="lineno"> 343</span>
localOverrides-\>erase(itr);

</div>

<div class="line">

<span id="l00344"></span><span class="lineno"> 344</span>

</div>

<div class="line">

<span id="l00345"></span><span class="lineno"> 345</span>
<span class="keywordflow">if</span> (data) {

</div>

<div class="line">

<span id="l00346"></span><span class="lineno"> 346</span>
<span class="comment">// TODO: Find a better way to determine "default"
color.</span>

</div>

<div class="line">

<span id="l00347"></span><span class="lineno"> 347</span>
<span class="comment">// Right now this sets the color to transparent to
force a</span>

</div>

<div class="line">

<span id="l00348"></span><span class="lineno"> 348</span>
<span class="comment">// color change and relies on the style-specific
subclass to</span>

</div>

<div class="line">

<span id="l00349"></span><span class="lineno"> 349</span>
<span class="comment">// handle resetting the actual color.</span>

</div>

<div class="line">

<span id="l00350"></span><span class="lineno"> 350</span>
data-\>setColor(theme, color, Qt::transparent);

</div>

<div class="line">

<span id="l00351"></span><span class="lineno"> 351</span> }

</div>

<div class="line">

<span id="l00352"></span><span class="lineno"> 352</span> }

</div>

<div class="line">

<span id="l00353"></span><span class="lineno"> 353</span>

</div>

<div class="line">

<span id="l00354"></span><span class="lineno"> 354</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00355"></span><span class="lineno"> 355</span> }

</div>

<div class="line">

<span id="l00356"></span><span class="lineno"> 356</span>

</div>

<div class="line">

<span id="l00357"></span><span class="lineno"> 357</span>
<span class="keyword">auto</span> itr = localOverrides-\>find(color);

</div>

<div class="line">

<span id="l00358"></span><span class="lineno"> 358</span>
<span class="keywordflow">if</span> (itr != localOverrides-\>end() &&
itr-\>second == value && (data && data-\>owner != theme)) {

</div>

<div class="line">

<span id="l00359"></span><span class="lineno"> 359</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00360"></span><span class="lineno"> 360</span> }

</div>

<div class="line">

<span id="l00361"></span><span class="lineno"> 361</span>

</div>

<div class="line">

<span id="l00362"></span><span class="lineno"> 362</span>
PlatformThemeChangeTracker tracker(theme,
PlatformThemeChangeTracker::PropertyChange::Color);

</div>

<div class="line">

<span id="l00363"></span><span class="lineno"> 363</span>

</div>

<div class="line">

<span id="l00364"></span><span class="lineno"> 364</span>
(\*localOverrides)\[color\] = value;

</div>

<div class="line">

<span id="l00365"></span><span class="lineno"> 365</span>

</div>

<div class="line">

<span id="l00366"></span><span class="lineno"> 366</span>
<span class="keywordflow">if</span> (data) {

</div>

<div class="line">

<span id="l00367"></span><span class="lineno"> 367</span>
data-\>setColor(theme, color, value);

</div>

<div class="line">

<span id="l00368"></span><span class="lineno"> 368</span> }

</div>

<div class="line">

<span id="l00369"></span><span class="lineno"> 369</span> }

</div>

<div class="line">

<span id="l00370"></span><span class="lineno"> 370</span>

</div>

<div class="line">

<span id="l00371"></span><span class="lineno"> 371</span>
<span class="keyword">inline</span>
<span class="keywordtype">void</span> setDataColor(PlatformTheme
\*theme, PlatformThemeData::ColorRole color,
<span class="keyword">const</span> QColor &value)

</div>

<div class="line">

<span id="l00372"></span><span class="lineno"> 372</span> {

</div>

<div class="line">

<span id="l00373"></span><span class="lineno"> 373</span>
<span class="comment">// Only set color if we have no local override of
the color.</span>

</div>

<div class="line">

<span id="l00374"></span><span class="lineno"> 374</span>
<span class="comment">// This is done because colorSet/colorGroup
changes will trigger most</span>

</div>

<div class="line">

<span id="l00375"></span><span class="lineno"> 375</span>
<span class="comment">// subclasses to reevaluate and reset the colors,
breaking any local</span>

</div>

<div class="line">

<span id="l00376"></span><span class="lineno"> 376</span>
<span class="comment">// overrides we have.</span>

</div>

<div class="line">

<span id="l00377"></span><span class="lineno"> 377</span>
<span class="keywordflow">if</span> (localOverrides) {

</div>

<div class="line">

<span id="l00378"></span><span class="lineno"> 378</span>
<span class="keyword">auto</span> itr = localOverrides-\>find(color);

</div>

<div class="line">

<span id="l00379"></span><span class="lineno"> 379</span>
<span class="keywordflow">if</span> (itr != localOverrides-\>end()) {

</div>

<div class="line">

<span id="l00380"></span><span class="lineno"> 380</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00381"></span><span class="lineno"> 381</span> }

</div>

<div class="line">

<span id="l00382"></span><span class="lineno"> 382</span> }

</div>

<div class="line">

<span id="l00383"></span><span class="lineno"> 383</span>

</div>

<div class="line">

<span id="l00384"></span><span class="lineno"> 384</span>
<span class="comment">// Only mark colors as changed if the value will
actually change; the</span>

</div>

<div class="line">

<span id="l00385"></span><span class="lineno"> 385</span>
<span class="comment">// subclasses reset all colors when e.g. the
window's active state</span>

</div>

<div class="line">

<span id="l00386"></span><span class="lineno"> 386</span>
<span class="comment">// changes.</span>

</div>

<div class="line">

<span id="l00387"></span><span class="lineno"> 387</span>
<span class="keywordflow">if</span> (data && data-\>owner == theme &&
data-\>colors\[color\] != value) {

</div>

<div class="line">

<span id="l00388"></span><span class="lineno"> 388</span>
PlatformThemeChangeTracker tracker(theme,
PlatformThemeChangeTracker::PropertyChange::Color);

</div>

<div class="line">

<span id="l00389"></span><span class="lineno"> 389</span>
data-\>setColor(theme, color, value);

</div>

<div class="line">

<span id="l00390"></span><span class="lineno"> 390</span> }

</div>

<div class="line">

<span id="l00391"></span><span class="lineno"> 391</span> }

</div>

<div class="line">

<span id="l00392"></span><span class="lineno"> 392</span>

</div>

<div class="line">

<span id="l00393"></span><span class="lineno"> 393</span>
<span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00394"></span><span class="lineno">
394</span><span class="comment"> \* Please note that there is no q
pointer. This is intentional, as it avoids</span>

</div>

<div class="line">

<span id="l00395"></span><span class="lineno">
395</span><span class="comment"> \* having to store that information for
each instance of PlatformTheme,</span>

</div>

<div class="line">

<span id="l00396"></span><span class="lineno">
396</span><span class="comment"> \* saving us 8 bytes per instance.
Instead, we pass the theme object as</span>

</div>

<div class="line">

<span id="l00397"></span><span class="lineno">
397</span><span class="comment"> \* first parameter of each method. This
is a little uglier but essentially</span>

</div>

<div class="line">

<span id="l00398"></span><span class="lineno">
398</span><span class="comment"> \* works the same without needing
memory.</span>

</div>

<div class="line">

<span id="l00399"></span><span class="lineno">
399</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00400"></span><span class="lineno"> 400</span>

</div>

<div class="line">

<span id="l00401"></span><span class="lineno"> 401</span>
<span class="comment">// An instance of the data object. This is
potentially shared with many</span>

</div>

<div class="line">

<span id="l00402"></span><span class="lineno"> 402</span>
<span class="comment">// instances of PlatformTheme.</span>

</div>

<div class="line">

<span id="l00403"></span><span class="lineno"> 403</span>
std::shared_ptr\<PlatformThemeData\> data;

</div>

<div class="line">

<span id="l00404"></span><span class="lineno"> 404</span>
<span class="comment">// Used to store color overrides of inherited
data. This is created on</span>

</div>

<div class="line">

<span id="l00405"></span><span class="lineno"> 405</span>
<span class="comment">// demand and will only exist if we actually have
local overrides.</span>

</div>

<div class="line">

<span id="l00406"></span><span class="lineno"> 406</span>
std::unique_ptr\<PlatformThemeData::ColorMap\> localOverrides;

</div>

<div class="line">

<span id="l00407"></span><span class="lineno"> 407</span>

</div>

<div class="line">

<span id="l00408"></span><span class="lineno"> 408</span>
<span class="keywordtype">bool</span> inherit : 1;

</div>

<div class="line">

<span id="l00409"></span><span class="lineno"> 409</span>
<span class="keywordtype">bool</span> supportsIconColoring : 1;
<span class="comment">// TODO KF6: Remove in favour of virtual
method</span>

</div>

<div class="line">

<span id="l00410"></span><span class="lineno"> 410</span>
<span class="keywordtype">bool</span> pendingColorChange : 1;

</div>

<div class="line">

<span id="l00411"></span><span class="lineno"> 411</span>
<span class="keywordtype">bool</span> pendingChildUpdate : 1;

</div>

<div class="line">

<span id="l00412"></span><span class="lineno"> 412</span>
<span class="keywordtype">bool</span> useAlternateBackgroundColor : 1;

</div>

<div class="line">

<span id="l00413"></span><span class="lineno"> 413</span>
<span class="keywordtype">bool</span> isConstructing : 1 =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00414"></span><span class="lineno"> 414</span>

</div>

<div class="line">

<span id="l00415"></span><span class="lineno"> 415</span>
<span class="comment">// Note: We use these to store local values of
PlatformTheme::ColorSet and</span>

</div>

<div class="line">

<span id="l00416"></span><span class="lineno"> 416</span>
<span class="comment">// PlatformTheme::ColorGroup. While these are
standard enums and thus 32</span>

</div>

<div class="line">

<span id="l00417"></span><span class="lineno"> 417</span>
<span class="comment">// bits they only contain a few items so we store
the value in only 4 bits</span>

</div>

<div class="line">

<span id="l00418"></span><span class="lineno"> 418</span>
<span class="comment">// to save space.</span>

</div>

<div class="line">

<span id="l00419"></span><span class="lineno"> 419</span> uint8_t
colorSet : 4;

</div>

<div class="line">

<span id="l00420"></span><span class="lineno"> 420</span> uint8_t
colorGroup : 4;

</div>

<div class="line">

<span id="l00421"></span><span class="lineno"> 421</span>

</div>

<div class="line">

<span id="l00422"></span><span class="lineno"> 422</span>
<span class="keywordtype">float</span> frameContrast;

</div>

<div class="line">

<span id="l00423"></span><span class="lineno"> 423</span>

</div>

<div class="line">

<span id="l00424"></span><span class="lineno"> 424</span>
<span class="comment">// Ensure the above assumption holds. Should this
static assert fail, the</span>

</div>

<div class="line">

<span id="l00425"></span><span class="lineno"> 425</span>
<span class="comment">// bit size above needs to be adjusted.</span>

</div>

<div class="line">

<span id="l00426"></span><span class="lineno"> 426</span>
<span class="keyword">static_assert</span>(PlatformTheme::ColorGroupCount
\<= 16, <span class="stringliteral">"PlatformTheme::ColorGroup contains
more elements than can be stored in PlatformThemePrivate"</span>);

</div>

<div class="line">

<span id="l00427"></span><span class="lineno"> 427</span>
<span class="keyword">static_assert</span>(PlatformTheme::ColorSetCount
\<= 16, <span class="stringliteral">"PlatformTheme::ColorSet contains
more elements than can be stored in PlatformThemePrivate"</span>);

</div>

<div class="line">

<span id="l00428"></span><span class="lineno"> 428</span>

</div>

<div class="line">

<span id="l00429"></span><span class="lineno"> 429</span>
<span class="keyword">inline</span> <span class="keyword">static</span>
PlatformPluginFactory \*s_pluginFactory =
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00430"></span><span class="lineno"> 430</span>};

</div>

<div class="line">

<span id="l00431"></span><span class="lineno"> 431</span>

</div>

<div class="line">

<span id="l00432"></span><span class="lineno">
432</span>PlatformTheme::PlatformTheme(QObject \*parent)

</div>

<div class="line">

<span id="l00433"></span><span class="lineno"> 433</span> :
QObject(parent)

</div>

<div class="line">

<span id="l00434"></span><span class="lineno"> 434</span> , d(new
PlatformThemePrivate)

</div>

<div class="line">

<span id="l00435"></span><span class="lineno"> 435</span>{

</div>

<div class="line">

<span id="l00436"></span><span class="lineno"> 436</span>
setConstructing(<span class="keyword">true</span>);

</div>

<div class="line">

<span id="l00437"></span><span class="lineno"> 437</span>
<span class="keywordflow">if</span> (QQuickItem \*item =
qobject_cast\<QQuickItem \*\>(parent)) {

</div>

<div class="line">

<span id="l00438"></span><span class="lineno"> 438</span> connect(item,
&QQuickItem::windowChanged, <span class="keyword">this</span>,
&PlatformTheme::update);

</div>

<div class="line">

<span id="l00439"></span><span class="lineno"> 439</span> connect(item,
&QQuickItem::parentChanged, <span class="keyword">this</span>,
&PlatformTheme::update);

</div>

<div class="line">

<span id="l00440"></span><span class="lineno"> 440</span>
<span class="comment">// Needs to be connected to enabledChanged twice
to correctly fully update when a</span>

</div>

<div class="line">

<span id="l00441"></span><span class="lineno"> 441</span>
<span class="comment">// Theme that does inherit becomes temporarily
non-inherit and back due to</span>

</div>

<div class="line">

<span id="l00442"></span><span class="lineno"> 442</span>
<span class="comment">// the item being enabled or disabled.</span>

</div>

<div class="line">

<span id="l00443"></span><span class="lineno"> 443</span> connect(item,
&QQuickItem::enabledChanged, <span class="keyword">this</span>,
&PlatformTheme::update);

</div>

<div class="line">

<span id="l00444"></span><span class="lineno"> 444</span> connect(item,
&QQuickItem::enabledChanged, <span class="keyword">this</span>,
&PlatformTheme::update, Qt::QueuedConnection);

</div>

<div class="line">

<span id="l00445"></span><span class="lineno"> 445</span> }

</div>

<div class="line">

<span id="l00446"></span><span class="lineno"> 446</span>

</div>

<div class="line">

<span id="l00447"></span><span class="lineno"> 447</span> update();

</div>

<div class="line">

<span id="l00448"></span><span class="lineno"> 448</span>
setConstructing(<span class="keyword">false</span>);

</div>

<div class="line">

<span id="l00449"></span><span class="lineno"> 449</span>}

</div>

<div class="line">

<span id="l00450"></span><span class="lineno"> 450</span>

</div>

<div class="line">

<span id="l00451"></span><span class="lineno">
451</span>PlatformTheme::~PlatformTheme()

</div>

<div class="line">

<span id="l00452"></span><span class="lineno"> 452</span>{

</div>

<div class="line">

<span id="l00453"></span><span class="lineno"> 453</span>
<span class="keywordflow">if</span> (d-\>data) {

</div>

<div class="line">

<span id="l00454"></span><span class="lineno"> 454</span>
d-\>data-\>removeChangeWatcher(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00455"></span><span class="lineno"> 455</span> }

</div>

<div class="line">

<span id="l00456"></span><span class="lineno"> 456</span>

</div>

<div class="line">

<span id="l00457"></span><span class="lineno"> 457</span>
<span class="keyword">delete</span> d;

</div>

<div class="line">

<span id="l00458"></span><span class="lineno"> 458</span>}

</div>

<div class="line">

<span id="l00459"></span><span class="lineno"> 459</span>

</div>

<div class="line">

<span id="l00460"></span><span class="lineno">
460</span><span class="keywordtype">void</span>
PlatformTheme::setColorSet(PlatformTheme::ColorSet colorSet)

</div>

<div class="line">

<span id="l00461"></span><span class="lineno"> 461</span>{

</div>

<div class="line">

<span id="l00462"></span><span class="lineno"> 462</span>
PlatformThemeChangeTracker tracker(<span class="keyword">this</span>,
PlatformThemeChangeTracker::PropertyChange::ColorSet);

</div>

<div class="line">

<span id="l00463"></span><span class="lineno"> 463</span> d-\>colorSet =
colorSet;

</div>

<div class="line">

<span id="l00464"></span><span class="lineno"> 464</span>

</div>

<div class="line">

<span id="l00465"></span><span class="lineno"> 465</span>
<span class="keywordflow">if</span> (d-\>data) {

</div>

<div class="line">

<span id="l00466"></span><span class="lineno"> 466</span>
d-\>data-\>setColorSet(<span class="keyword">this</span>, colorSet);

</div>

<div class="line">

<span id="l00467"></span><span class="lineno"> 467</span> }

</div>

<div class="line">

<span id="l00468"></span><span class="lineno"> 468</span>}

</div>

<div class="line">

<span id="l00469"></span><span class="lineno"> 469</span>

</div>

<div class="line">

<span id="l00470"></span><span class="lineno">
470</span>PlatformTheme::ColorSet
PlatformTheme::colorSet()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00471"></span><span class="lineno">
471</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00472"></span><span class="lineno"> 472</span>
<span class="keywordflow">return</span> d-\>data ? d-\>data-\>colorSet :
Window;

</div>

<div class="line">

<span id="l00473"></span><span class="lineno"> 473</span>}

</div>

<div class="line">

<span id="l00474"></span><span class="lineno"> 474</span>

</div>

<div class="line">

<span id="l00475"></span><span class="lineno">
475</span><span class="keywordtype">void</span>
PlatformTheme::setColorGroup(PlatformTheme::ColorGroup colorGroup)

</div>

<div class="line">

<span id="l00476"></span><span class="lineno"> 476</span>{

</div>

<div class="line">

<span id="l00477"></span><span class="lineno"> 477</span>
PlatformThemeChangeTracker tracker(<span class="keyword">this</span>,
PlatformThemeChangeTracker::PropertyChange::ColorGroup);

</div>

<div class="line">

<span id="l00478"></span><span class="lineno"> 478</span> d-\>colorGroup
= colorGroup;

</div>

<div class="line">

<span id="l00479"></span><span class="lineno"> 479</span>

</div>

<div class="line">

<span id="l00480"></span><span class="lineno"> 480</span>
<span class="keywordflow">if</span> (d-\>data) {

</div>

<div class="line">

<span id="l00481"></span><span class="lineno"> 481</span>
d-\>data-\>setColorGroup(<span class="keyword">this</span>, colorGroup);

</div>

<div class="line">

<span id="l00482"></span><span class="lineno"> 482</span> }

</div>

<div class="line">

<span id="l00483"></span><span class="lineno"> 483</span>}

</div>

<div class="line">

<span id="l00484"></span><span class="lineno"> 484</span>

</div>

<div class="line">

<span id="l00485"></span><span class="lineno">
485</span>PlatformTheme::ColorGroup
PlatformTheme::colorGroup()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00486"></span><span class="lineno">
486</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00487"></span><span class="lineno"> 487</span>
<span class="keywordflow">return</span> d-\>data ? d-\>data-\>colorGroup
: Active;

</div>

<div class="line">

<span id="l00488"></span><span class="lineno"> 488</span>}

</div>

<div class="line">

<span id="l00489"></span><span class="lineno"> 489</span>

</div>

<div class="line">

<span id="l00490"></span><span class="lineno">
490</span><span class="keywordtype">bool</span>
PlatformTheme::inherit()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00491"></span><span class="lineno">
491</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00492"></span><span class="lineno"> 492</span>
<span class="keywordflow">return</span> d-\>inherit;

</div>

<div class="line">

<span id="l00493"></span><span class="lineno"> 493</span>}

</div>

<div class="line">

<span id="l00494"></span><span class="lineno"> 494</span>

</div>

<div class="line">

<span id="l00495"></span><span class="lineno">
495</span><span class="keywordtype">void</span>
PlatformTheme::setInherit(<span class="keywordtype">bool</span> inherit)

</div>

<div class="line">

<span id="l00496"></span><span class="lineno"> 496</span>{

</div>

<div class="line">

<span id="l00497"></span><span class="lineno"> 497</span>
<span class="keywordflow">if</span> (inherit == d-\>inherit) {

</div>

<div class="line">

<span id="l00498"></span><span class="lineno"> 498</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00499"></span><span class="lineno"> 499</span> }

</div>

<div class="line">

<span id="l00500"></span><span class="lineno"> 500</span>

</div>

<div class="line">

<span id="l00501"></span><span class="lineno"> 501</span> d-\>inherit =
inherit;

</div>

<div class="line">

<span id="l00502"></span><span class="lineno"> 502</span> update();

</div>

<div class="line">

<span id="l00503"></span><span class="lineno"> 503</span>

</div>

<div class="line">

<span id="l00504"></span><span class="lineno"> 504</span> Q_EMIT
inheritChanged(inherit);

</div>

<div class="line">

<span id="l00505"></span><span class="lineno"> 505</span>}

</div>

<div class="line">

<span id="l00506"></span><span class="lineno"> 506</span>

</div>

<div class="line">

<span id="l00507"></span><span class="lineno"> 507</span>QColor
PlatformTheme::textColor()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00508"></span><span class="lineno">
508</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00509"></span><span class="lineno"> 509</span>
<span class="keywordflow">return</span>
d-\>color(<span class="keyword">this</span>,
PlatformThemeData::TextColor);

</div>

<div class="line">

<span id="l00510"></span><span class="lineno"> 510</span>}

</div>

<div class="line">

<span id="l00511"></span><span class="lineno"> 511</span>

</div>

<div class="line">

<span id="l00512"></span><span class="lineno"> 512</span>QColor
PlatformTheme::disabledTextColor()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00513"></span><span class="lineno">
513</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00514"></span><span class="lineno"> 514</span>
<span class="keywordflow">return</span>
d-\>color(<span class="keyword">this</span>,
PlatformThemeData::DisabledTextColor);

</div>

<div class="line">

<span id="l00515"></span><span class="lineno"> 515</span>}

</div>

<div class="line">

<span id="l00516"></span><span class="lineno"> 516</span>

</div>

<div class="line">

<span id="l00517"></span><span class="lineno"> 517</span>QColor
PlatformTheme::highlightColor()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00518"></span><span class="lineno">
518</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00519"></span><span class="lineno"> 519</span>
<span class="keywordflow">return</span>
d-\>color(<span class="keyword">this</span>,
PlatformThemeData::HighlightColor);

</div>

<div class="line">

<span id="l00520"></span><span class="lineno"> 520</span>}

</div>

<div class="line">

<span id="l00521"></span><span class="lineno"> 521</span>

</div>

<div class="line">

<span id="l00522"></span><span class="lineno"> 522</span>QColor
PlatformTheme::highlightedTextColor()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00523"></span><span class="lineno">
523</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00524"></span><span class="lineno"> 524</span>
<span class="keywordflow">return</span>
d-\>color(<span class="keyword">this</span>,
PlatformThemeData::HighlightedTextColor);

</div>

<div class="line">

<span id="l00525"></span><span class="lineno"> 525</span>}

</div>

<div class="line">

<span id="l00526"></span><span class="lineno"> 526</span>

</div>

<div class="line">

<span id="l00527"></span><span class="lineno"> 527</span>QColor
PlatformTheme::backgroundColor()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00528"></span><span class="lineno">
528</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00529"></span><span class="lineno"> 529</span>
<span class="keywordflow">return</span>
d-\>color(<span class="keyword">this</span>,
PlatformThemeData::BackgroundColor);

</div>

<div class="line">

<span id="l00530"></span><span class="lineno"> 530</span>}

</div>

<div class="line">

<span id="l00531"></span><span class="lineno"> 531</span>

</div>

<div class="line">

<span id="l00532"></span><span class="lineno"> 532</span>QColor
PlatformTheme::alternateBackgroundColor()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00533"></span><span class="lineno">
533</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00534"></span><span class="lineno"> 534</span>
<span class="keywordflow">return</span>
d-\>color(<span class="keyword">this</span>,
PlatformThemeData::AlternateBackgroundColor);

</div>

<div class="line">

<span id="l00535"></span><span class="lineno"> 535</span>}

</div>

<div class="line">

<span id="l00536"></span><span class="lineno"> 536</span>

</div>

<div class="line">

<span id="l00537"></span><span class="lineno"> 537</span>QColor
PlatformTheme::activeTextColor()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00538"></span><span class="lineno">
538</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00539"></span><span class="lineno"> 539</span>
<span class="keywordflow">return</span>
d-\>color(<span class="keyword">this</span>,
PlatformThemeData::ActiveTextColor);

</div>

<div class="line">

<span id="l00540"></span><span class="lineno"> 540</span>}

</div>

<div class="line">

<span id="l00541"></span><span class="lineno"> 541</span>

</div>

<div class="line">

<span id="l00542"></span><span class="lineno"> 542</span>QColor
PlatformTheme::activeBackgroundColor()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00543"></span><span class="lineno">
543</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00544"></span><span class="lineno"> 544</span>
<span class="keywordflow">return</span>
d-\>color(<span class="keyword">this</span>,
PlatformThemeData::ActiveBackgroundColor);

</div>

<div class="line">

<span id="l00545"></span><span class="lineno"> 545</span>}

</div>

<div class="line">

<span id="l00546"></span><span class="lineno"> 546</span>

</div>

<div class="line">

<span id="l00547"></span><span class="lineno"> 547</span>QColor
PlatformTheme::linkColor()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00548"></span><span class="lineno">
548</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00549"></span><span class="lineno"> 549</span>
<span class="keywordflow">return</span>
d-\>color(<span class="keyword">this</span>,
PlatformThemeData::LinkColor);

</div>

<div class="line">

<span id="l00550"></span><span class="lineno"> 550</span>}

</div>

<div class="line">

<span id="l00551"></span><span class="lineno"> 551</span>

</div>

<div class="line">

<span id="l00552"></span><span class="lineno"> 552</span>QColor
PlatformTheme::linkBackgroundColor()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00553"></span><span class="lineno">
553</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00554"></span><span class="lineno"> 554</span>
<span class="keywordflow">return</span>
d-\>color(<span class="keyword">this</span>,
PlatformThemeData::LinkBackgroundColor);

</div>

<div class="line">

<span id="l00555"></span><span class="lineno"> 555</span>}

</div>

<div class="line">

<span id="l00556"></span><span class="lineno"> 556</span>

</div>

<div class="line">

<span id="l00557"></span><span class="lineno"> 557</span>QColor
PlatformTheme::visitedLinkColor()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00558"></span><span class="lineno">
558</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00559"></span><span class="lineno"> 559</span>
<span class="keywordflow">return</span>
d-\>color(<span class="keyword">this</span>,
PlatformThemeData::VisitedLinkColor);

</div>

<div class="line">

<span id="l00560"></span><span class="lineno"> 560</span>}

</div>

<div class="line">

<span id="l00561"></span><span class="lineno"> 561</span>

</div>

<div class="line">

<span id="l00562"></span><span class="lineno"> 562</span>QColor
PlatformTheme::visitedLinkBackgroundColor()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00563"></span><span class="lineno">
563</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00564"></span><span class="lineno"> 564</span>
<span class="keywordflow">return</span>
d-\>color(<span class="keyword">this</span>,
PlatformThemeData::VisitedLinkBackgroundColor);

</div>

<div class="line">

<span id="l00565"></span><span class="lineno"> 565</span>}

</div>

<div class="line">

<span id="l00566"></span><span class="lineno"> 566</span>

</div>

<div class="line">

<span id="l00567"></span><span class="lineno"> 567</span>QColor
PlatformTheme::negativeTextColor()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00568"></span><span class="lineno">
568</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00569"></span><span class="lineno"> 569</span>
<span class="keywordflow">return</span>
d-\>color(<span class="keyword">this</span>,
PlatformThemeData::NegativeTextColor);

</div>

<div class="line">

<span id="l00570"></span><span class="lineno"> 570</span>}

</div>

<div class="line">

<span id="l00571"></span><span class="lineno"> 571</span>

</div>

<div class="line">

<span id="l00572"></span><span class="lineno"> 572</span>QColor
PlatformTheme::negativeBackgroundColor()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00573"></span><span class="lineno">
573</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00574"></span><span class="lineno"> 574</span>
<span class="keywordflow">return</span>
d-\>color(<span class="keyword">this</span>,
PlatformThemeData::NegativeBackgroundColor);

</div>

<div class="line">

<span id="l00575"></span><span class="lineno"> 575</span>}

</div>

<div class="line">

<span id="l00576"></span><span class="lineno"> 576</span>

</div>

<div class="line">

<span id="l00577"></span><span class="lineno"> 577</span>QColor
PlatformTheme::neutralTextColor()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00578"></span><span class="lineno">
578</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00579"></span><span class="lineno"> 579</span>
<span class="keywordflow">return</span>
d-\>color(<span class="keyword">this</span>,
PlatformThemeData::NeutralTextColor);

</div>

<div class="line">

<span id="l00580"></span><span class="lineno"> 580</span>}

</div>

<div class="line">

<span id="l00581"></span><span class="lineno"> 581</span>

</div>

<div class="line">

<span id="l00582"></span><span class="lineno"> 582</span>QColor
PlatformTheme::neutralBackgroundColor()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00583"></span><span class="lineno">
583</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00584"></span><span class="lineno"> 584</span>
<span class="keywordflow">return</span>
d-\>color(<span class="keyword">this</span>,
PlatformThemeData::NeutralBackgroundColor);

</div>

<div class="line">

<span id="l00585"></span><span class="lineno"> 585</span>}

</div>

<div class="line">

<span id="l00586"></span><span class="lineno"> 586</span>

</div>

<div class="line">

<span id="l00587"></span><span class="lineno"> 587</span>QColor
PlatformTheme::positiveTextColor()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00588"></span><span class="lineno">
588</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00589"></span><span class="lineno"> 589</span>
<span class="keywordflow">return</span>
d-\>color(<span class="keyword">this</span>,
PlatformThemeData::PositiveTextColor);

</div>

<div class="line">

<span id="l00590"></span><span class="lineno"> 590</span>}

</div>

<div class="line">

<span id="l00591"></span><span class="lineno"> 591</span>

</div>

<div class="line">

<span id="l00592"></span><span class="lineno"> 592</span>QColor
PlatformTheme::positiveBackgroundColor()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00593"></span><span class="lineno">
593</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00594"></span><span class="lineno"> 594</span>
<span class="keywordflow">return</span>
d-\>color(<span class="keyword">this</span>,
PlatformThemeData::PositiveBackgroundColor);

</div>

<div class="line">

<span id="l00595"></span><span class="lineno"> 595</span>}

</div>

<div class="line">

<span id="l00596"></span><span class="lineno"> 596</span>

</div>

<div class="line">

<span id="l00597"></span><span class="lineno"> 597</span>QColor
PlatformTheme::focusColor()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00598"></span><span class="lineno">
598</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00599"></span><span class="lineno"> 599</span>
<span class="keywordflow">return</span>
d-\>color(<span class="keyword">this</span>,
PlatformThemeData::FocusColor);

</div>

<div class="line">

<span id="l00600"></span><span class="lineno"> 600</span>}

</div>

<div class="line">

<span id="l00601"></span><span class="lineno"> 601</span>

</div>

<div class="line">

<span id="l00602"></span><span class="lineno"> 602</span>QColor
PlatformTheme::hoverColor()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00603"></span><span class="lineno">
603</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00604"></span><span class="lineno"> 604</span>
<span class="keywordflow">return</span>
d-\>color(<span class="keyword">this</span>,
PlatformThemeData::HoverColor);

</div>

<div class="line">

<span id="l00605"></span><span class="lineno"> 605</span>}

</div>

<div class="line">

<span id="l00606"></span><span class="lineno"> 606</span>

</div>

<div class="line">

<span id="l00607"></span><span class="lineno">
607</span><span class="comment">// setters for theme
implementations</span>

</div>

<div class="line">

<span id="l00608"></span><span class="lineno">
608</span><span class="keywordtype">void</span>
PlatformTheme::setTextColor(<span class="keyword">const</span> QColor
&color)

</div>

<div class="line">

<span id="l00609"></span><span class="lineno"> 609</span>{

</div>

<div class="line">

<span id="l00610"></span><span class="lineno"> 610</span>
d-\>setDataColor(<span class="keyword">this</span>,
PlatformThemeData::TextColor, color);

</div>

<div class="line">

<span id="l00611"></span><span class="lineno"> 611</span>}

</div>

<div class="line">

<span id="l00612"></span><span class="lineno"> 612</span>

</div>

<div class="line">

<span id="l00613"></span><span class="lineno">
613</span><span class="keywordtype">void</span>
PlatformTheme::setDisabledTextColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00614"></span><span class="lineno"> 614</span>{

</div>

<div class="line">

<span id="l00615"></span><span class="lineno"> 615</span>
d-\>setDataColor(<span class="keyword">this</span>,
PlatformThemeData::DisabledTextColor, color);

</div>

<div class="line">

<span id="l00616"></span><span class="lineno"> 616</span>}

</div>

<div class="line">

<span id="l00617"></span><span class="lineno"> 617</span>

</div>

<div class="line">

<span id="l00618"></span><span class="lineno">
618</span><span class="keywordtype">void</span>
PlatformTheme::setBackgroundColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00619"></span><span class="lineno"> 619</span>{

</div>

<div class="line">

<span id="l00620"></span><span class="lineno"> 620</span>
d-\>setDataColor(<span class="keyword">this</span>,
PlatformThemeData::BackgroundColor, color);

</div>

<div class="line">

<span id="l00621"></span><span class="lineno"> 621</span>}

</div>

<div class="line">

<span id="l00622"></span><span class="lineno"> 622</span>

</div>

<div class="line">

<span id="l00623"></span><span class="lineno">
623</span><span class="keywordtype">void</span>
PlatformTheme::setAlternateBackgroundColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00624"></span><span class="lineno"> 624</span>{

</div>

<div class="line">

<span id="l00625"></span><span class="lineno"> 625</span>
d-\>setDataColor(<span class="keyword">this</span>,
PlatformThemeData::AlternateBackgroundColor, color);

</div>

<div class="line">

<span id="l00626"></span><span class="lineno"> 626</span>}

</div>

<div class="line">

<span id="l00627"></span><span class="lineno"> 627</span>

</div>

<div class="line">

<span id="l00628"></span><span class="lineno">
628</span><span class="keywordtype">void</span>
PlatformTheme::setHighlightColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00629"></span><span class="lineno"> 629</span>{

</div>

<div class="line">

<span id="l00630"></span><span class="lineno"> 630</span>
d-\>setDataColor(<span class="keyword">this</span>,
PlatformThemeData::HighlightColor, color);

</div>

<div class="line">

<span id="l00631"></span><span class="lineno"> 631</span>}

</div>

<div class="line">

<span id="l00632"></span><span class="lineno"> 632</span>

</div>

<div class="line">

<span id="l00633"></span><span class="lineno">
633</span><span class="keywordtype">void</span>
PlatformTheme::setHighlightedTextColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00634"></span><span class="lineno"> 634</span>{

</div>

<div class="line">

<span id="l00635"></span><span class="lineno"> 635</span>
d-\>setDataColor(<span class="keyword">this</span>,
PlatformThemeData::HighlightedTextColor, color);

</div>

<div class="line">

<span id="l00636"></span><span class="lineno"> 636</span>}

</div>

<div class="line">

<span id="l00637"></span><span class="lineno"> 637</span>

</div>

<div class="line">

<span id="l00638"></span><span class="lineno">
638</span><span class="keywordtype">void</span>
PlatformTheme::setActiveTextColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00639"></span><span class="lineno"> 639</span>{

</div>

<div class="line">

<span id="l00640"></span><span class="lineno"> 640</span>
d-\>setDataColor(<span class="keyword">this</span>,
PlatformThemeData::ActiveTextColor, color);

</div>

<div class="line">

<span id="l00641"></span><span class="lineno"> 641</span>}

</div>

<div class="line">

<span id="l00642"></span><span class="lineno"> 642</span>

</div>

<div class="line">

<span id="l00643"></span><span class="lineno">
643</span><span class="keywordtype">void</span>
PlatformTheme::setActiveBackgroundColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00644"></span><span class="lineno"> 644</span>{

</div>

<div class="line">

<span id="l00645"></span><span class="lineno"> 645</span>
d-\>setDataColor(<span class="keyword">this</span>,
PlatformThemeData::ActiveBackgroundColor, color);

</div>

<div class="line">

<span id="l00646"></span><span class="lineno"> 646</span>}

</div>

<div class="line">

<span id="l00647"></span><span class="lineno"> 647</span>

</div>

<div class="line">

<span id="l00648"></span><span class="lineno">
648</span><span class="keywordtype">void</span>
PlatformTheme::setLinkColor(<span class="keyword">const</span> QColor
&color)

</div>

<div class="line">

<span id="l00649"></span><span class="lineno"> 649</span>{

</div>

<div class="line">

<span id="l00650"></span><span class="lineno"> 650</span>
d-\>setDataColor(<span class="keyword">this</span>,
PlatformThemeData::LinkColor, color);

</div>

<div class="line">

<span id="l00651"></span><span class="lineno"> 651</span>}

</div>

<div class="line">

<span id="l00652"></span><span class="lineno"> 652</span>

</div>

<div class="line">

<span id="l00653"></span><span class="lineno">
653</span><span class="keywordtype">void</span>
PlatformTheme::setLinkBackgroundColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00654"></span><span class="lineno"> 654</span>{

</div>

<div class="line">

<span id="l00655"></span><span class="lineno"> 655</span>
d-\>setDataColor(<span class="keyword">this</span>,
PlatformThemeData::LinkBackgroundColor, color);

</div>

<div class="line">

<span id="l00656"></span><span class="lineno"> 656</span>}

</div>

<div class="line">

<span id="l00657"></span><span class="lineno"> 657</span>

</div>

<div class="line">

<span id="l00658"></span><span class="lineno">
658</span><span class="keywordtype">void</span>
PlatformTheme::setVisitedLinkColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00659"></span><span class="lineno"> 659</span>{

</div>

<div class="line">

<span id="l00660"></span><span class="lineno"> 660</span>
d-\>setDataColor(<span class="keyword">this</span>,
PlatformThemeData::VisitedLinkColor, color);

</div>

<div class="line">

<span id="l00661"></span><span class="lineno"> 661</span>}

</div>

<div class="line">

<span id="l00662"></span><span class="lineno"> 662</span>

</div>

<div class="line">

<span id="l00663"></span><span class="lineno">
663</span><span class="keywordtype">void</span>
PlatformTheme::setVisitedLinkBackgroundColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00664"></span><span class="lineno"> 664</span>{

</div>

<div class="line">

<span id="l00665"></span><span class="lineno"> 665</span>
d-\>setDataColor(<span class="keyword">this</span>,
PlatformThemeData::VisitedLinkBackgroundColor, color);

</div>

<div class="line">

<span id="l00666"></span><span class="lineno"> 666</span>}

</div>

<div class="line">

<span id="l00667"></span><span class="lineno"> 667</span>

</div>

<div class="line">

<span id="l00668"></span><span class="lineno">
668</span><span class="keywordtype">void</span>
PlatformTheme::setNegativeTextColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00669"></span><span class="lineno"> 669</span>{

</div>

<div class="line">

<span id="l00670"></span><span class="lineno"> 670</span>
d-\>setDataColor(<span class="keyword">this</span>,
PlatformThemeData::NegativeTextColor, color);

</div>

<div class="line">

<span id="l00671"></span><span class="lineno"> 671</span>}

</div>

<div class="line">

<span id="l00672"></span><span class="lineno"> 672</span>

</div>

<div class="line">

<span id="l00673"></span><span class="lineno">
673</span><span class="keywordtype">void</span>
PlatformTheme::setNegativeBackgroundColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00674"></span><span class="lineno"> 674</span>{

</div>

<div class="line">

<span id="l00675"></span><span class="lineno"> 675</span>
d-\>setDataColor(<span class="keyword">this</span>,
PlatformThemeData::NegativeBackgroundColor, color);

</div>

<div class="line">

<span id="l00676"></span><span class="lineno"> 676</span>}

</div>

<div class="line">

<span id="l00677"></span><span class="lineno"> 677</span>

</div>

<div class="line">

<span id="l00678"></span><span class="lineno">
678</span><span class="keywordtype">void</span>
PlatformTheme::setNeutralTextColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00679"></span><span class="lineno"> 679</span>{

</div>

<div class="line">

<span id="l00680"></span><span class="lineno"> 680</span>
d-\>setDataColor(<span class="keyword">this</span>,
PlatformThemeData::NeutralTextColor, color);

</div>

<div class="line">

<span id="l00681"></span><span class="lineno"> 681</span>}

</div>

<div class="line">

<span id="l00682"></span><span class="lineno"> 682</span>

</div>

<div class="line">

<span id="l00683"></span><span class="lineno">
683</span><span class="keywordtype">void</span>
PlatformTheme::setNeutralBackgroundColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00684"></span><span class="lineno"> 684</span>{

</div>

<div class="line">

<span id="l00685"></span><span class="lineno"> 685</span>
d-\>setDataColor(<span class="keyword">this</span>,
PlatformThemeData::NeutralBackgroundColor, color);

</div>

<div class="line">

<span id="l00686"></span><span class="lineno"> 686</span>}

</div>

<div class="line">

<span id="l00687"></span><span class="lineno"> 687</span>

</div>

<div class="line">

<span id="l00688"></span><span class="lineno">
688</span><span class="keywordtype">void</span>
PlatformTheme::setPositiveTextColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00689"></span><span class="lineno"> 689</span>{

</div>

<div class="line">

<span id="l00690"></span><span class="lineno"> 690</span>
d-\>setDataColor(<span class="keyword">this</span>,
PlatformThemeData::PositiveTextColor, color);

</div>

<div class="line">

<span id="l00691"></span><span class="lineno"> 691</span>}

</div>

<div class="line">

<span id="l00692"></span><span class="lineno"> 692</span>

</div>

<div class="line">

<span id="l00693"></span><span class="lineno">
693</span><span class="keywordtype">void</span>
PlatformTheme::setPositiveBackgroundColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00694"></span><span class="lineno"> 694</span>{

</div>

<div class="line">

<span id="l00695"></span><span class="lineno"> 695</span>
d-\>setDataColor(<span class="keyword">this</span>,
PlatformThemeData::PositiveBackgroundColor, color);

</div>

<div class="line">

<span id="l00696"></span><span class="lineno"> 696</span>}

</div>

<div class="line">

<span id="l00697"></span><span class="lineno"> 697</span>

</div>

<div class="line">

<span id="l00698"></span><span class="lineno">
698</span><span class="keywordtype">void</span>
PlatformTheme::setHoverColor(<span class="keyword">const</span> QColor
&color)

</div>

<div class="line">

<span id="l00699"></span><span class="lineno"> 699</span>{

</div>

<div class="line">

<span id="l00700"></span><span class="lineno"> 700</span>
d-\>setDataColor(<span class="keyword">this</span>,
PlatformThemeData::HoverColor, color);

</div>

<div class="line">

<span id="l00701"></span><span class="lineno"> 701</span>}

</div>

<div class="line">

<span id="l00702"></span><span class="lineno"> 702</span>

</div>

<div class="line">

<span id="l00703"></span><span class="lineno">
703</span><span class="keywordtype">void</span>
PlatformTheme::setFocusColor(<span class="keyword">const</span> QColor
&color)

</div>

<div class="line">

<span id="l00704"></span><span class="lineno"> 704</span>{

</div>

<div class="line">

<span id="l00705"></span><span class="lineno"> 705</span>
d-\>setDataColor(<span class="keyword">this</span>,
PlatformThemeData::FocusColor, color);

</div>

<div class="line">

<span id="l00706"></span><span class="lineno"> 706</span>}

</div>

<div class="line">

<span id="l00707"></span><span class="lineno"> 707</span>

</div>

<div class="line">

<span id="l00708"></span><span class="lineno"> 708</span>QFont
PlatformTheme::defaultFont()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00709"></span><span class="lineno">
709</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00710"></span><span class="lineno"> 710</span>
<span class="keywordflow">return</span> d-\>data ?
d-\>data-\>defaultFont : QFont{};

</div>

<div class="line">

<span id="l00711"></span><span class="lineno"> 711</span>}

</div>

<div class="line">

<span id="l00712"></span><span class="lineno"> 712</span>

</div>

<div class="line">

<span id="l00713"></span><span class="lineno">
713</span><span class="keywordtype">void</span>
PlatformTheme::setDefaultFont(<span class="keyword">const</span> QFont
&font)

</div>

<div class="line">

<span id="l00714"></span><span class="lineno"> 714</span>{

</div>

<div class="line">

<span id="l00715"></span><span class="lineno"> 715</span>
PlatformThemeChangeTracker tracker(<span class="keyword">this</span>,
PlatformThemeChangeTracker::PropertyChange::Font);

</div>

<div class="line">

<span id="l00716"></span><span class="lineno"> 716</span>
<span class="keywordflow">if</span> (d-\>data) {

</div>

<div class="line">

<span id="l00717"></span><span class="lineno"> 717</span>
d-\>data-\>setDefaultFont(<span class="keyword">this</span>, font);

</div>

<div class="line">

<span id="l00718"></span><span class="lineno"> 718</span> }

</div>

<div class="line">

<span id="l00719"></span><span class="lineno"> 719</span>}

</div>

<div class="line">

<span id="l00720"></span><span class="lineno"> 720</span>

</div>

<div class="line">

<span id="l00721"></span><span class="lineno"> 721</span>QFont
PlatformTheme::smallFont()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00722"></span><span class="lineno">
722</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00723"></span><span class="lineno"> 723</span>
<span class="keywordflow">return</span> d-\>data ? d-\>data-\>smallFont
: QFont{};

</div>

<div class="line">

<span id="l00724"></span><span class="lineno"> 724</span>}

</div>

<div class="line">

<span id="l00725"></span><span class="lineno"> 725</span>

</div>

<div class="line">

<span id="l00726"></span><span class="lineno">
726</span><span class="keywordtype">void</span>
PlatformTheme::setSmallFont(<span class="keyword">const</span> QFont
&font)

</div>

<div class="line">

<span id="l00727"></span><span class="lineno"> 727</span>{

</div>

<div class="line">

<span id="l00728"></span><span class="lineno"> 728</span>
PlatformThemeChangeTracker tracker(<span class="keyword">this</span>,
PlatformThemeChangeTracker::PropertyChange::Font);

</div>

<div class="line">

<span id="l00729"></span><span class="lineno"> 729</span>
<span class="keywordflow">if</span> (d-\>data) {

</div>

<div class="line">

<span id="l00730"></span><span class="lineno"> 730</span>
d-\>data-\>setSmallFont(<span class="keyword">this</span>, font);

</div>

<div class="line">

<span id="l00731"></span><span class="lineno"> 731</span> }

</div>

<div class="line">

<span id="l00732"></span><span class="lineno"> 732</span>}

</div>

<div class="line">

<span id="l00733"></span><span class="lineno"> 733</span>

</div>

<div class="line">

<span id="l00734"></span><span class="lineno"> 734</span>QFont
PlatformTheme::fixedWidthFont()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00735"></span><span class="lineno">
735</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00736"></span><span class="lineno"> 736</span>
<span class="keywordflow">return</span> d-\>data ?
d-\>data-\>fixedWidthFont : QFont{};

</div>

<div class="line">

<span id="l00737"></span><span class="lineno"> 737</span>}

</div>

<div class="line">

<span id="l00738"></span><span class="lineno"> 738</span>

</div>

<div class="line">

<span id="l00739"></span><span class="lineno">
739</span><span class="keywordtype">void</span>
PlatformTheme::setFixedWidthFont(<span class="keyword">const</span>
QFont &font)

</div>

<div class="line">

<span id="l00740"></span><span class="lineno"> 740</span>{

</div>

<div class="line">

<span id="l00741"></span><span class="lineno"> 741</span>
PlatformThemeChangeTracker tracker(<span class="keyword">this</span>,
PlatformThemeChangeTracker::PropertyChange::Font);

</div>

<div class="line">

<span id="l00742"></span><span class="lineno"> 742</span>
<span class="keywordflow">if</span> (d-\>data) {

</div>

<div class="line">

<span id="l00743"></span><span class="lineno"> 743</span>
d-\>data-\>setFixedWidthFont(<span class="keyword">this</span>, font);

</div>

<div class="line">

<span id="l00744"></span><span class="lineno"> 744</span> }

</div>

<div class="line">

<span id="l00745"></span><span class="lineno"> 745</span>}

</div>

<div class="line">

<span id="l00746"></span><span class="lineno"> 746</span>

</div>

<div class="line">

<span id="l00747"></span><span class="lineno">
747</span><span class="keywordtype">void</span>
PlatformTheme::setFrameContrast(qreal contrast)

</div>

<div class="line">

<span id="l00748"></span><span class="lineno"> 748</span>{

</div>

<div class="line">

<span id="l00749"></span><span class="lineno"> 749</span>
PlatformThemeChangeTracker tracker(<span class="keyword">this</span>,
PlatformThemeChangeTracker::PropertyChange::FrameContrast);

</div>

<div class="line">

<span id="l00750"></span><span class="lineno"> 750</span>
d-\>frameContrast = contrast;

</div>

<div class="line">

<span id="l00751"></span><span class="lineno"> 751</span>

</div>

<div class="line">

<span id="l00752"></span><span class="lineno"> 752</span>
<span class="keywordflow">if</span> (d-\>data) {

</div>

<div class="line">

<span id="l00753"></span><span class="lineno"> 753</span>
d-\>data-\>setFrameContrast(<span class="keyword">this</span>,
contrast);

</div>

<div class="line">

<span id="l00754"></span><span class="lineno"> 754</span> }

</div>

<div class="line">

<span id="l00755"></span><span class="lineno"> 755</span>}

</div>

<div class="line">

<span id="l00756"></span><span class="lineno"> 756</span>

</div>

<div class="line">

<span id="l00757"></span><span class="lineno"> 757</span>qreal
PlatformTheme::frameContrast()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00758"></span><span class="lineno">
758</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00759"></span><span class="lineno"> 759</span>
<span class="keywordflow">return</span> d-\>data ?
d-\>data-\>frameContrast : d-\>frameContrast;

</div>

<div class="line">

<span id="l00760"></span><span class="lineno"> 760</span>}

</div>

<div class="line">

<span id="l00761"></span><span class="lineno"> 761</span>

</div>

<div class="line">

<span id="l00762"></span><span class="lineno"> 762</span>qreal
PlatformTheme::lightFrameContrast()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00763"></span><span class="lineno">
763</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00764"></span><span class="lineno"> 764</span>
<span class="comment">// This can be utilized to return full
contrast</span>

</div>

<div class="line">

<span id="l00765"></span><span class="lineno"> 765</span>
<span class="comment">// if high contrast accessibility setting is
enabled</span>

</div>

<div class="line">

<span id="l00766"></span><span class="lineno"> 766</span>
<span class="keywordflow">return</span> frameContrast() / 2.0;

</div>

<div class="line">

<span id="l00767"></span><span class="lineno"> 767</span>}

</div>

<div class="line">

<span id="l00768"></span><span class="lineno"> 768</span>

</div>

<div class="line">

<span id="l00769"></span><span class="lineno">
769</span><span class="comment">// setters for QML clients</span>

</div>

<div class="line">

<span id="l00770"></span><span class="lineno">
770</span><span class="keywordtype">void</span>
PlatformTheme::setCustomTextColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00771"></span><span class="lineno"> 771</span>{

</div>

<div class="line">

<span id="l00772"></span><span class="lineno"> 772</span>
d-\>setColor(<span class="keyword">this</span>,
PlatformThemeData::TextColor, color);

</div>

<div class="line">

<span id="l00773"></span><span class="lineno"> 773</span>}

</div>

<div class="line">

<span id="l00774"></span><span class="lineno"> 774</span>

</div>

<div class="line">

<span id="l00775"></span><span class="lineno">
775</span><span class="keywordtype">void</span>
PlatformTheme::setCustomDisabledTextColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00776"></span><span class="lineno"> 776</span>{

</div>

<div class="line">

<span id="l00777"></span><span class="lineno"> 777</span>
d-\>setColor(<span class="keyword">this</span>,
PlatformThemeData::DisabledTextColor, color);

</div>

<div class="line">

<span id="l00778"></span><span class="lineno"> 778</span>}

</div>

<div class="line">

<span id="l00779"></span><span class="lineno"> 779</span>

</div>

<div class="line">

<span id="l00780"></span><span class="lineno">
780</span><span class="keywordtype">void</span>
PlatformTheme::setCustomBackgroundColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00781"></span><span class="lineno"> 781</span>{

</div>

<div class="line">

<span id="l00782"></span><span class="lineno"> 782</span>
d-\>setColor(<span class="keyword">this</span>,
PlatformThemeData::BackgroundColor, color);

</div>

<div class="line">

<span id="l00783"></span><span class="lineno"> 783</span>}

</div>

<div class="line">

<span id="l00784"></span><span class="lineno"> 784</span>

</div>

<div class="line">

<span id="l00785"></span><span class="lineno">
785</span><span class="keywordtype">void</span>
PlatformTheme::setCustomAlternateBackgroundColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00786"></span><span class="lineno"> 786</span>{

</div>

<div class="line">

<span id="l00787"></span><span class="lineno"> 787</span>
d-\>setColor(<span class="keyword">this</span>,
PlatformThemeData::AlternateBackgroundColor, color);

</div>

<div class="line">

<span id="l00788"></span><span class="lineno"> 788</span>}

</div>

<div class="line">

<span id="l00789"></span><span class="lineno"> 789</span>

</div>

<div class="line">

<span id="l00790"></span><span class="lineno">
790</span><span class="keywordtype">void</span>
PlatformTheme::setCustomHighlightColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00791"></span><span class="lineno"> 791</span>{

</div>

<div class="line">

<span id="l00792"></span><span class="lineno"> 792</span>
d-\>setColor(<span class="keyword">this</span>,
PlatformThemeData::HighlightColor, color);

</div>

<div class="line">

<span id="l00793"></span><span class="lineno"> 793</span>}

</div>

<div class="line">

<span id="l00794"></span><span class="lineno"> 794</span>

</div>

<div class="line">

<span id="l00795"></span><span class="lineno">
795</span><span class="keywordtype">void</span>
PlatformTheme::setCustomHighlightedTextColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00796"></span><span class="lineno"> 796</span>{

</div>

<div class="line">

<span id="l00797"></span><span class="lineno"> 797</span>
d-\>setColor(<span class="keyword">this</span>,
PlatformThemeData::HighlightedTextColor, color);

</div>

<div class="line">

<span id="l00798"></span><span class="lineno"> 798</span>}

</div>

<div class="line">

<span id="l00799"></span><span class="lineno"> 799</span>

</div>

<div class="line">

<span id="l00800"></span><span class="lineno">
800</span><span class="keywordtype">void</span>
PlatformTheme::setCustomActiveTextColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00801"></span><span class="lineno"> 801</span>{

</div>

<div class="line">

<span id="l00802"></span><span class="lineno"> 802</span>
d-\>setColor(<span class="keyword">this</span>,
PlatformThemeData::ActiveTextColor, color);

</div>

<div class="line">

<span id="l00803"></span><span class="lineno"> 803</span>}

</div>

<div class="line">

<span id="l00804"></span><span class="lineno"> 804</span>

</div>

<div class="line">

<span id="l00805"></span><span class="lineno">
805</span><span class="keywordtype">void</span>
PlatformTheme::setCustomActiveBackgroundColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00806"></span><span class="lineno"> 806</span>{

</div>

<div class="line">

<span id="l00807"></span><span class="lineno"> 807</span>
d-\>setColor(<span class="keyword">this</span>,
PlatformThemeData::ActiveBackgroundColor, color);

</div>

<div class="line">

<span id="l00808"></span><span class="lineno"> 808</span>}

</div>

<div class="line">

<span id="l00809"></span><span class="lineno"> 809</span>

</div>

<div class="line">

<span id="l00810"></span><span class="lineno">
810</span><span class="keywordtype">void</span>
PlatformTheme::setCustomLinkColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00811"></span><span class="lineno"> 811</span>{

</div>

<div class="line">

<span id="l00812"></span><span class="lineno"> 812</span>
d-\>setColor(<span class="keyword">this</span>,
PlatformThemeData::LinkColor, color);

</div>

<div class="line">

<span id="l00813"></span><span class="lineno"> 813</span>}

</div>

<div class="line">

<span id="l00814"></span><span class="lineno"> 814</span>

</div>

<div class="line">

<span id="l00815"></span><span class="lineno">
815</span><span class="keywordtype">void</span>
PlatformTheme::setCustomLinkBackgroundColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00816"></span><span class="lineno"> 816</span>{

</div>

<div class="line">

<span id="l00817"></span><span class="lineno"> 817</span>
d-\>setColor(<span class="keyword">this</span>,
PlatformThemeData::LinkBackgroundColor, color);

</div>

<div class="line">

<span id="l00818"></span><span class="lineno"> 818</span>}

</div>

<div class="line">

<span id="l00819"></span><span class="lineno"> 819</span>

</div>

<div class="line">

<span id="l00820"></span><span class="lineno">
820</span><span class="keywordtype">void</span>
PlatformTheme::setCustomVisitedLinkColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00821"></span><span class="lineno"> 821</span>{

</div>

<div class="line">

<span id="l00822"></span><span class="lineno"> 822</span>
d-\>setColor(<span class="keyword">this</span>,
PlatformThemeData::TextColor, color);

</div>

<div class="line">

<span id="l00823"></span><span class="lineno"> 823</span>}

</div>

<div class="line">

<span id="l00824"></span><span class="lineno"> 824</span>

</div>

<div class="line">

<span id="l00825"></span><span class="lineno">
825</span><span class="keywordtype">void</span>
PlatformTheme::setCustomVisitedLinkBackgroundColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00826"></span><span class="lineno"> 826</span>{

</div>

<div class="line">

<span id="l00827"></span><span class="lineno"> 827</span>
d-\>setColor(<span class="keyword">this</span>,
PlatformThemeData::VisitedLinkBackgroundColor, color);

</div>

<div class="line">

<span id="l00828"></span><span class="lineno"> 828</span>}

</div>

<div class="line">

<span id="l00829"></span><span class="lineno"> 829</span>

</div>

<div class="line">

<span id="l00830"></span><span class="lineno">
830</span><span class="keywordtype">void</span>
PlatformTheme::setCustomNegativeTextColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00831"></span><span class="lineno"> 831</span>{

</div>

<div class="line">

<span id="l00832"></span><span class="lineno"> 832</span>
d-\>setColor(<span class="keyword">this</span>,
PlatformThemeData::NegativeTextColor, color);

</div>

<div class="line">

<span id="l00833"></span><span class="lineno"> 833</span>}

</div>

<div class="line">

<span id="l00834"></span><span class="lineno"> 834</span>

</div>

<div class="line">

<span id="l00835"></span><span class="lineno">
835</span><span class="keywordtype">void</span>
PlatformTheme::setCustomNegativeBackgroundColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00836"></span><span class="lineno"> 836</span>{

</div>

<div class="line">

<span id="l00837"></span><span class="lineno"> 837</span>
d-\>setColor(<span class="keyword">this</span>,
PlatformThemeData::NegativeBackgroundColor, color);

</div>

<div class="line">

<span id="l00838"></span><span class="lineno"> 838</span>}

</div>

<div class="line">

<span id="l00839"></span><span class="lineno"> 839</span>

</div>

<div class="line">

<span id="l00840"></span><span class="lineno">
840</span><span class="keywordtype">void</span>
PlatformTheme::setCustomNeutralTextColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00841"></span><span class="lineno"> 841</span>{

</div>

<div class="line">

<span id="l00842"></span><span class="lineno"> 842</span>
d-\>setColor(<span class="keyword">this</span>,
PlatformThemeData::NeutralTextColor, color);

</div>

<div class="line">

<span id="l00843"></span><span class="lineno"> 843</span>}

</div>

<div class="line">

<span id="l00844"></span><span class="lineno"> 844</span>

</div>

<div class="line">

<span id="l00845"></span><span class="lineno">
845</span><span class="keywordtype">void</span>
PlatformTheme::setCustomNeutralBackgroundColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00846"></span><span class="lineno"> 846</span>{

</div>

<div class="line">

<span id="l00847"></span><span class="lineno"> 847</span>
d-\>setColor(<span class="keyword">this</span>,
PlatformThemeData::NeutralBackgroundColor, color);

</div>

<div class="line">

<span id="l00848"></span><span class="lineno"> 848</span>}

</div>

<div class="line">

<span id="l00849"></span><span class="lineno"> 849</span>

</div>

<div class="line">

<span id="l00850"></span><span class="lineno">
850</span><span class="keywordtype">void</span>
PlatformTheme::setCustomPositiveTextColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00851"></span><span class="lineno"> 851</span>{

</div>

<div class="line">

<span id="l00852"></span><span class="lineno"> 852</span>
d-\>setColor(<span class="keyword">this</span>,
PlatformThemeData::PositiveTextColor, color);

</div>

<div class="line">

<span id="l00853"></span><span class="lineno"> 853</span>}

</div>

<div class="line">

<span id="l00854"></span><span class="lineno"> 854</span>

</div>

<div class="line">

<span id="l00855"></span><span class="lineno">
855</span><span class="keywordtype">void</span>
PlatformTheme::setCustomPositiveBackgroundColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00856"></span><span class="lineno"> 856</span>{

</div>

<div class="line">

<span id="l00857"></span><span class="lineno"> 857</span>
d-\>setColor(<span class="keyword">this</span>,
PlatformThemeData::PositiveBackgroundColor, color);

</div>

<div class="line">

<span id="l00858"></span><span class="lineno"> 858</span>}

</div>

<div class="line">

<span id="l00859"></span><span class="lineno"> 859</span>

</div>

<div class="line">

<span id="l00860"></span><span class="lineno">
860</span><span class="keywordtype">void</span>
PlatformTheme::setCustomHoverColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00861"></span><span class="lineno"> 861</span>{

</div>

<div class="line">

<span id="l00862"></span><span class="lineno"> 862</span>
d-\>setColor(<span class="keyword">this</span>,
PlatformThemeData::HoverColor, color);

</div>

<div class="line">

<span id="l00863"></span><span class="lineno"> 863</span>}

</div>

<div class="line">

<span id="l00864"></span><span class="lineno"> 864</span>

</div>

<div class="line">

<span id="l00865"></span><span class="lineno">
865</span><span class="keywordtype">void</span>
PlatformTheme::setCustomFocusColor(<span class="keyword">const</span>
QColor &color)

</div>

<div class="line">

<span id="l00866"></span><span class="lineno"> 866</span>{

</div>

<div class="line">

<span id="l00867"></span><span class="lineno"> 867</span>
d-\>setColor(<span class="keyword">this</span>,
PlatformThemeData::FocusColor, color);

</div>

<div class="line">

<span id="l00868"></span><span class="lineno"> 868</span>}

</div>

<div class="line">

<span id="l00869"></span><span class="lineno"> 869</span>

</div>

<div class="line">

<span id="l00870"></span><span class="lineno">
870</span><span class="preprocessor">\#if
KIRIGAMIPLATFORM_BUILD_DEPRECATED_SINCE(6, 24)</span>

</div>

<div class="line">

<span id="l00871"></span><span class="lineno">
871</span><span class="keywordtype">bool</span>
PlatformTheme::useAlternateBackgroundColor()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00872"></span><span class="lineno">
872</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00873"></span><span class="lineno"> 873</span>
<span class="keyword">auto</span> styleHints = qobject_cast\<StyleHints
\*\>(qmlAttachedPropertiesObject\<StyleHints\>(parent(),
<span class="keyword">false</span>));

</div>

<div class="line">

<span id="l00874"></span><span class="lineno"> 874</span>
<span class="keywordflow">if</span> (styleHints) {

</div>

<div class="line">

<span id="l00875"></span><span class="lineno"> 875</span>
<span class="keywordflow">return</span>
styleHints-\>useAlternateBackgroundColor();

</div>

<div class="line">

<span id="l00876"></span><span class="lineno"> 876</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00877"></span><span class="lineno"> 877</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00878"></span><span class="lineno"> 878</span> }

</div>

<div class="line">

<span id="l00879"></span><span class="lineno"> 879</span>}

</div>

<div class="line">

<span id="l00880"></span><span class="lineno"> 880</span>

</div>

<div class="line">

<span id="l00881"></span><span class="lineno">
881</span><span class="keywordtype">void</span>
PlatformTheme::setUseAlternateBackgroundColor(<span class="keywordtype">bool</span>
alternate)

</div>

<div class="line">

<span id="l00882"></span><span class="lineno"> 882</span>{

</div>

<div class="line">

<span id="l00883"></span><span class="lineno"> 883</span>
qCDebug(KirigamiPlatform)

</div>

<div class="line">

<span id="l00884"></span><span class="lineno"> 884</span> \<\<
<span class="stringliteral">"PlatformTheme::setUseAlternateBackgroundColor
is deprecated (since 6.24), use
StyleHints::setUseAlternateBackgroundColor() instead"</span>;

</div>

<div class="line">

<span id="l00885"></span><span class="lineno"> 885</span>

</div>

<div class="line">

<span id="l00886"></span><span class="lineno"> 886</span>
<span class="keyword">auto</span> styleHints = qobject_cast\<StyleHints
\*\>(qmlAttachedPropertiesObject\<StyleHints\>(parent()));

</div>

<div class="line">

<span id="l00887"></span><span class="lineno"> 887</span>

</div>

<div class="line">

<span id="l00888"></span><span class="lineno"> 888</span>
<span class="keywordtype">bool</span> oldAlternate =
styleHints-\>useAlternateBackgroundColor();

</div>

<div class="line">

<span id="l00889"></span><span class="lineno"> 889</span>

</div>

<div class="line">

<span id="l00890"></span><span class="lineno"> 890</span>
styleHints-\>setUseAlternateBackgroundColor(alternate);

</div>

<div class="line">

<span id="l00891"></span><span class="lineno"> 891</span>

</div>

<div class="line">

<span id="l00892"></span><span class="lineno"> 892</span>
<span class="keywordflow">if</span> (oldAlternate !=
styleHints-\>useAlternateBackgroundColor()) {

</div>

<div class="line">

<span id="l00893"></span><span class="lineno"> 893</span> Q_EMIT
useAlternateBackgroundColorChanged(alternate);

</div>

<div class="line">

<span id="l00894"></span><span class="lineno"> 894</span> }

</div>

<div class="line">

<span id="l00895"></span><span class="lineno"> 895</span>}

</div>

<div class="line">

<span id="l00896"></span><span class="lineno">
896</span><span class="preprocessor">\#endif</span>

</div>

<div class="line">

<span id="l00897"></span><span class="lineno"> 897</span>

</div>

<div class="line">

<span id="l00898"></span><span class="lineno"> 898</span>QPalette
PlatformTheme::palette()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00899"></span><span class="lineno">
899</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00900"></span><span class="lineno"> 900</span>
<span class="keywordflow">if</span> (!d-\>data) {

</div>

<div class="line">

<span id="l00901"></span><span class="lineno"> 901</span>
<span class="keywordflow">return</span> QPalette{};

</div>

<div class="line">

<span id="l00902"></span><span class="lineno"> 902</span> }

</div>

<div class="line">

<span id="l00903"></span><span class="lineno"> 903</span>

</div>

<div class="line">

<span id="l00904"></span><span class="lineno"> 904</span>
<span class="keyword">auto</span> palette = d-\>data-\>palette;

</div>

<div class="line">

<span id="l00905"></span><span class="lineno"> 905</span>

</div>

<div class="line">

<span id="l00906"></span><span class="lineno"> 906</span>
<span class="keywordflow">if</span> (d-\>localOverrides) {

</div>

<div class="line">

<span id="l00907"></span><span class="lineno"> 907</span>
PlatformThemeData::updatePalette(palette, \*d-\>localOverrides);

</div>

<div class="line">

<span id="l00908"></span><span class="lineno"> 908</span> }

</div>

<div class="line">

<span id="l00909"></span><span class="lineno"> 909</span>

</div>

<div class="line">

<span id="l00910"></span><span class="lineno"> 910</span>
<span class="keywordflow">return</span> palette;

</div>

<div class="line">

<span id="l00911"></span><span class="lineno"> 911</span>}

</div>

<div class="line">

<span id="l00912"></span><span class="lineno"> 912</span>

</div>

<div id="foldopen00913" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00913"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#ae3e235712154c8cddbe1166f435b6719"
class="line">913</a></span>QIcon <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#ae3e235712154c8cddbe1166f435b6719"
class="code hl_function">PlatformTheme::iconFromTheme</a>(<span class="keyword">const</span>
QString &name, <span class="keyword">const</span> QColor &customColor)

</div>

<div class="line">

<span id="l00914"></span><span class="lineno"> 914</span>{

</div>

<div class="line">

<span id="l00915"></span><span class="lineno"> 915</span>
Q_UNUSED(customColor);

</div>

<div class="line">

<span id="l00916"></span><span class="lineno"> 916</span> QIcon icon =
QIcon::fromTheme(name);

</div>

<div class="line">

<span id="l00917"></span><span class="lineno"> 917</span>
<span class="keywordflow">return</span> icon;

</div>

<div class="line">

<span id="l00918"></span><span class="lineno"> 918</span>}

</div>

</div>

<div class="line">

<span id="l00919"></span><span class="lineno"> 919</span>

</div>

<div class="line">

<span id="l00920"></span><span class="lineno">
920</span><span class="keywordtype">bool</span>
PlatformTheme::supportsIconColoring()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00921"></span><span class="lineno">
921</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00922"></span><span class="lineno"> 922</span>
<span class="keywordflow">return</span> d-\>supportsIconColoring;

</div>

<div class="line">

<span id="l00923"></span><span class="lineno"> 923</span>}

</div>

<div class="line">

<span id="l00924"></span><span class="lineno"> 924</span>

</div>

<div id="foldopen00925" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00925"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#ae89286886bd941a555dba661953aff55"
class="line">925</a></span><span class="keywordtype">void</span> <a
href="classKirigami_1_1Platform_1_1PlatformTheme.html#ae89286886bd941a555dba661953aff55"
class="code hl_function">PlatformTheme::setConstructing</a>(<span class="keywordtype">bool</span>
isConstructing)

</div>

<div class="line">

<span id="l00926"></span><span class="lineno"> 926</span>{

</div>

<div class="line">

<span id="l00927"></span><span class="lineno"> 927</span>
d-\>isConstructing = isConstructing;

</div>

<div class="line">

<span id="l00928"></span><span class="lineno"> 928</span>}

</div>

</div>

<div class="line">

<span id="l00929"></span><span class="lineno"> 929</span>

</div>

<div class="line">

<span id="l00930"></span><span class="lineno">
930</span><span class="keywordtype">void</span>
PlatformTheme::setSupportsIconColoring(<span class="keywordtype">bool</span>
support)

</div>

<div class="line">

<span id="l00931"></span><span class="lineno"> 931</span>{

</div>

<div class="line">

<span id="l00932"></span><span class="lineno"> 932</span>
d-\>supportsIconColoring = support;

</div>

<div class="line">

<span id="l00933"></span><span class="lineno"> 933</span>}

</div>

<div class="line">

<span id="l00934"></span><span class="lineno"> 934</span>

</div>

<div class="line">

<span id="l00935"></span><span class="lineno"> 935</span>PlatformTheme
\*PlatformTheme::qmlAttachedProperties(QObject
\*<span class="keywordtype">object</span>)

</div>

<div class="line">

<span id="l00936"></span><span class="lineno"> 936</span>{

</div>

<div class="line">

<span id="l00937"></span><span class="lineno"> 937</span> QQmlEngine
\*engine = qmlEngine(<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00938"></span><span class="lineno"> 938</span> QString
pluginName;

</div>

<div class="line">

<span id="l00939"></span><span class="lineno"> 939</span>

</div>

<div class="line">

<span id="l00940"></span><span class="lineno"> 940</span>
<span class="keywordflow">if</span> (engine) {

</div>

<div class="line">

<span id="l00941"></span><span class="lineno"> 941</span> pluginName =
engine-\>property(<span class="stringliteral">"\_kirigamiTheme"</span>).toString();

</div>

<div class="line">

<span id="l00942"></span><span class="lineno"> 942</span> }

</div>

<div class="line">

<span id="l00943"></span><span class="lineno"> 943</span>

</div>

<div class="line">

<span id="l00944"></span><span class="lineno"> 944</span>
<span class="keyword">auto</span> plugin =
PlatformPluginFactory::findPlugin(pluginName);

</div>

<div class="line">

<span id="l00945"></span><span class="lineno"> 945</span>
<span class="keywordflow">if</span> (!plugin && !pluginName.isEmpty()) {

</div>

<div class="line">

<span id="l00946"></span><span class="lineno"> 946</span> plugin =
PlatformPluginFactory::findPlugin();

</div>

<div class="line">

<span id="l00947"></span><span class="lineno"> 947</span> }

</div>

<div class="line">

<span id="l00948"></span><span class="lineno"> 948</span>

</div>

<div class="line">

<span id="l00949"></span><span class="lineno"> 949</span>
<span class="keywordflow">if</span> (plugin) {

</div>

<div class="line">

<span id="l00950"></span><span class="lineno"> 950</span>
<span class="keywordflow">if</span> (<span class="keyword">auto</span>
theme =
plugin-\>createPlatformTheme(<span class="keywordtype">object</span>)) {

</div>

<div class="line">

<span id="l00951"></span><span class="lineno"> 951</span>
<span class="keywordflow">return</span> theme;

</div>

<div class="line">

<span id="l00952"></span><span class="lineno"> 952</span> }

</div>

<div class="line">

<span id="l00953"></span><span class="lineno"> 953</span> }

</div>

<div class="line">

<span id="l00954"></span><span class="lineno"> 954</span>

</div>

<div class="line">

<span id="l00955"></span><span class="lineno"> 955</span>
<span class="keywordflow">return</span> <span class="keyword">new</span>
BasicTheme(<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00956"></span><span class="lineno"> 956</span>}

</div>

<div class="line">

<span id="l00957"></span><span class="lineno"> 957</span>

</div>

<div class="line">

<span id="l00958"></span><span class="lineno">
958</span><span class="keywordtype">void</span>
PlatformTheme::emitSignalsForChanges(<span class="keywordtype">int</span>
changes)

</div>

<div class="line">

<span id="l00959"></span><span class="lineno"> 959</span>{

</div>

<div class="line">

<span id="l00960"></span><span class="lineno"> 960</span>
<span class="keywordflow">if</span> (!d-\>data) {

</div>

<div class="line">

<span id="l00961"></span><span class="lineno"> 961</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00962"></span><span class="lineno"> 962</span> }

</div>

<div class="line">

<span id="l00963"></span><span class="lineno"> 963</span>

</div>

<div class="line">

<span id="l00964"></span><span class="lineno"> 964</span>
<span class="keyword">auto</span> propertyChanges =
PlatformThemeChangeTracker::PropertyChanges::fromInt(changes);

</div>

<div class="line">

<span id="l00965"></span><span class="lineno"> 965</span>

</div>

<div class="line">

<span id="l00966"></span><span class="lineno"> 966</span>
<span class="keywordflow">if</span> (propertyChanges &
PlatformThemeChangeTracker::PropertyChange::ColorSet) {

</div>

<div class="line">

<span id="l00967"></span><span class="lineno"> 967</span> Q_EMIT
colorSetChanged(ColorSet(d-\>data-\>colorSet));

</div>

<div class="line">

<span id="l00968"></span><span class="lineno"> 968</span> }

</div>

<div class="line">

<span id="l00969"></span><span class="lineno"> 969</span>

</div>

<div class="line">

<span id="l00970"></span><span class="lineno"> 970</span>
<span class="keywordflow">if</span> (propertyChanges &
PlatformThemeChangeTracker::PropertyChange::ColorGroup) {

</div>

<div class="line">

<span id="l00971"></span><span class="lineno"> 971</span> Q_EMIT
colorGroupChanged(ColorGroup(d-\>data-\>colorGroup));

</div>

<div class="line">

<span id="l00972"></span><span class="lineno"> 972</span> }

</div>

<div class="line">

<span id="l00973"></span><span class="lineno"> 973</span>

</div>

<div class="line">

<span id="l00974"></span><span class="lineno"> 974</span>
<span class="keywordflow">if</span> (propertyChanges &
PlatformThemeChangeTracker::PropertyChange::Color) {

</div>

<div class="line">

<span id="l00975"></span><span class="lineno"> 975</span> Q_EMIT
colorsChanged();

</div>

<div class="line">

<span id="l00976"></span><span class="lineno"> 976</span> }

</div>

<div class="line">

<span id="l00977"></span><span class="lineno"> 977</span>

</div>

<div class="line">

<span id="l00978"></span><span class="lineno"> 978</span>
<span class="keywordflow">if</span> (propertyChanges &
PlatformThemeChangeTracker::PropertyChange::Palette) {

</div>

<div class="line">

<span id="l00979"></span><span class="lineno"> 979</span> Q_EMIT
paletteChanged(d-\>data-\>palette);

</div>

<div class="line">

<span id="l00980"></span><span class="lineno"> 980</span> }

</div>

<div class="line">

<span id="l00981"></span><span class="lineno"> 981</span>

</div>

<div class="line">

<span id="l00982"></span><span class="lineno"> 982</span>
<span class="keywordflow">if</span> (propertyChanges &
PlatformThemeChangeTracker::PropertyChange::Font) {

</div>

<div class="line">

<span id="l00983"></span><span class="lineno"> 983</span> Q_EMIT
defaultFontChanged(d-\>data-\>defaultFont);

</div>

<div class="line">

<span id="l00984"></span><span class="lineno"> 984</span> Q_EMIT
smallFontChanged(d-\>data-\>smallFont);

</div>

<div class="line">

<span id="l00985"></span><span class="lineno"> 985</span> Q_EMIT
fixedWidthFontChanged(d-\>data-\>fixedWidthFont);

</div>

<div class="line">

<span id="l00986"></span><span class="lineno"> 986</span> }

</div>

<div class="line">

<span id="l00987"></span><span class="lineno"> 987</span>

</div>

<div class="line">

<span id="l00988"></span><span class="lineno"> 988</span>
<span class="keywordflow">if</span> (propertyChanges &
PlatformThemeChangeTracker::PropertyChange::FrameContrast) {

</div>

<div class="line">

<span id="l00989"></span><span class="lineno"> 989</span> Q_EMIT
frameContrastChanged(d-\>data-\>frameContrast);

</div>

<div class="line">

<span id="l00990"></span><span class="lineno"> 990</span> }

</div>

<div class="line">

<span id="l00991"></span><span class="lineno"> 991</span>

</div>

<div class="line">

<span id="l00992"></span><span class="lineno"> 992</span>
<span class="keywordflow">if</span> (propertyChanges &
PlatformThemeChangeTracker::PropertyChange::Data) {

</div>

<div class="line">

<span id="l00993"></span><span class="lineno"> 993</span>
updateChildren(parent());

</div>

<div class="line">

<span id="l00994"></span><span class="lineno"> 994</span> }

</div>

<div class="line">

<span id="l00995"></span><span class="lineno"> 995</span>}

</div>

<div class="line">

<span id="l00996"></span><span class="lineno"> 996</span>

</div>

<div class="line">

<span id="l00997"></span><span class="lineno">
997</span><span class="keywordtype">bool</span>
PlatformTheme::event(QEvent \*event)

</div>

<div class="line">

<span id="l00998"></span><span class="lineno"> 998</span>{

</div>

<div class="line">

<span id="l00999"></span><span class="lineno"> 999</span>
PlatformThemeChangeTracker tracker(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l01000"></span><span class="lineno"> 1000</span>

</div>

<div class="line">

<span id="l01001"></span><span class="lineno"> 1001</span>
<span class="keywordflow">if</span> (event-\>type() ==
PlatformThemeEvents::DataChangedEvent::type) {

</div>

<div class="line">

<span id="l01002"></span><span class="lineno"> 1002</span>
<span class="keyword">auto</span> changeEvent =
<span class="keyword">static_cast\<</span>PlatformThemeEvents::DataChangedEvent
\*<span class="keyword">\></span>(event);

</div>

<div class="line">

<span id="l01003"></span><span class="lineno"> 1003</span>

</div>

<div class="line">

<span id="l01004"></span><span class="lineno"> 1004</span>
<span class="keywordflow">if</span> (changeEvent-\>sender !=
<span class="keyword">this</span>) {

</div>

<div class="line">

<span id="l01005"></span><span class="lineno"> 1005</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l01006"></span><span class="lineno"> 1006</span> }

</div>

<div class="line">

<span id="l01007"></span><span class="lineno"> 1007</span>

</div>

<div class="line">

<span id="l01008"></span><span class="lineno"> 1008</span>
<span class="keywordflow">if</span> (changeEvent-\>oldValue) {

</div>

<div class="line">

<span id="l01009"></span><span class="lineno"> 1009</span>
changeEvent-\>oldValue-\>removeChangeWatcher(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l01010"></span><span class="lineno"> 1010</span> }

</div>

<div class="line">

<span id="l01011"></span><span class="lineno"> 1011</span>

</div>

<div class="line">

<span id="l01012"></span><span class="lineno"> 1012</span>
<span class="keywordflow">if</span> (changeEvent-\>newValue) {

</div>

<div class="line">

<span id="l01013"></span><span class="lineno"> 1013</span>
<span class="keyword">auto</span> data = changeEvent-\>newValue;

</div>

<div class="line">

<span id="l01014"></span><span class="lineno"> 1014</span>
data-\>addChangeWatcher(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l01015"></span><span class="lineno"> 1015</span> }

</div>

<div class="line">

<span id="l01016"></span><span class="lineno"> 1016</span>

</div>

<div class="line">

<span id="l01017"></span><span class="lineno"> 1017</span>
tracker.markDirty(PlatformThemeChangeTracker::PropertyChange::All);

</div>

<div class="line">

<span id="l01018"></span><span class="lineno"> 1018</span>
<span class="keywordflow">return</span>
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l01019"></span><span class="lineno"> 1019</span> }

</div>

<div class="line">

<span id="l01020"></span><span class="lineno"> 1020</span>

</div>

<div class="line">

<span id="l01021"></span><span class="lineno"> 1021</span>
<span class="keywordflow">if</span> (event-\>type() ==
PlatformThemeEvents::ColorSetChangedEvent::type) {

</div>

<div class="line">

<span id="l01022"></span><span class="lineno"> 1022</span>
tracker.markDirty(PlatformThemeChangeTracker::PropertyChange::ColorSet);

</div>

<div class="line">

<span id="l01023"></span><span class="lineno"> 1023</span>
<span class="keywordflow">return</span>
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l01024"></span><span class="lineno"> 1024</span> }

</div>

<div class="line">

<span id="l01025"></span><span class="lineno"> 1025</span>

</div>

<div class="line">

<span id="l01026"></span><span class="lineno"> 1026</span>
<span class="keywordflow">if</span> (event-\>type() ==
PlatformThemeEvents::ColorGroupChangedEvent::type) {

</div>

<div class="line">

<span id="l01027"></span><span class="lineno"> 1027</span>
tracker.markDirty(PlatformThemeChangeTracker::PropertyChange::ColorGroup);

</div>

<div class="line">

<span id="l01028"></span><span class="lineno"> 1028</span>
<span class="keywordflow">return</span>
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l01029"></span><span class="lineno"> 1029</span> }

</div>

<div class="line">

<span id="l01030"></span><span class="lineno"> 1030</span>

</div>

<div class="line">

<span id="l01031"></span><span class="lineno"> 1031</span>
<span class="keywordflow">if</span> (event-\>type() ==
PlatformThemeEvents::ColorChangedEvent::type) {

</div>

<div class="line">

<span id="l01032"></span><span class="lineno"> 1032</span>
tracker.markDirty(PlatformThemeChangeTracker::PropertyChange::Color \|
PlatformThemeChangeTracker::PropertyChange::Palette);

</div>

<div class="line">

<span id="l01033"></span><span class="lineno"> 1033</span>
<span class="keywordflow">return</span>
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l01034"></span><span class="lineno"> 1034</span> }

</div>

<div class="line">

<span id="l01035"></span><span class="lineno"> 1035</span>

</div>

<div class="line">

<span id="l01036"></span><span class="lineno"> 1036</span>
<span class="keywordflow">if</span> (event-\>type() ==
PlatformThemeEvents::FontChangedEvent::type) {

</div>

<div class="line">

<span id="l01037"></span><span class="lineno"> 1037</span>
tracker.markDirty(PlatformThemeChangeTracker::PropertyChange::Font);

</div>

<div class="line">

<span id="l01038"></span><span class="lineno"> 1038</span>
<span class="keywordflow">return</span>
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l01039"></span><span class="lineno"> 1039</span> }

</div>

<div class="line">

<span id="l01040"></span><span class="lineno"> 1040</span>

</div>

<div class="line">

<span id="l01041"></span><span class="lineno"> 1041</span>
<span class="keywordflow">if</span> (event-\>type() ==
PlatformThemeEvents::FrameContrastChangedEvent::type) {

</div>

<div class="line">

<span id="l01042"></span><span class="lineno"> 1042</span>
tracker.markDirty(PlatformThemeChangeTracker::PropertyChange::FrameContrast);

</div>

<div class="line">

<span id="l01043"></span><span class="lineno"> 1043</span>
<span class="keywordflow">return</span>
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l01044"></span><span class="lineno"> 1044</span> }

</div>

<div class="line">

<span id="l01045"></span><span class="lineno"> 1045</span>

</div>

<div class="line">

<span id="l01046"></span><span class="lineno"> 1046</span>
<span class="keywordflow">return</span> QObject::event(event);

</div>

<div class="line">

<span id="l01047"></span><span class="lineno"> 1047</span>}

</div>

<div class="line">

<span id="l01048"></span><span class="lineno"> 1048</span>

</div>

<div class="line">

<span id="l01049"></span><span class="lineno">
1049</span><span class="keywordtype">void</span> PlatformTheme::update()

</div>

<div class="line">

<span id="l01050"></span><span class="lineno"> 1050</span>{

</div>

<div class="line">

<span id="l01051"></span><span class="lineno"> 1051</span>
<span class="keyword">auto</span> parentItem = qobject_cast\<QQuickItem
\*\>(parent());

</div>

<div class="line">

<span id="l01052"></span><span class="lineno"> 1052</span>
<span class="keywordflow">if</span> (parentItem &&
!parentItem-\>window()) {

</div>

<div class="line">

<span id="l01053"></span><span class="lineno"> 1053</span>
<span class="comment">// Do nothing if we don't have a window, to
prevent spurious update events</span>

</div>

<div class="line">

<span id="l01054"></span><span class="lineno"> 1054</span>
<span class="comment">// on teardown or destruction</span>

</div>

<div class="line">

<span id="l01055"></span><span class="lineno"> 1055</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l01056"></span><span class="lineno"> 1056</span> }

</div>

<div class="line">

<span id="l01057"></span><span class="lineno"> 1057</span>

</div>

<div class="line">

<span id="l01058"></span><span class="lineno"> 1058</span>
<span class="keyword">auto</span> oldData = d-\>data;

</div>

<div class="line">

<span id="l01059"></span><span class="lineno"> 1059</span>

</div>

<div class="line">

<span id="l01060"></span><span class="lineno"> 1060</span>
<span class="keywordtype">bool</span> actualInherit = d-\>inherit;

</div>

<div class="line">

<span id="l01061"></span><span class="lineno"> 1061</span>
<span class="keywordflow">if</span> (parentItem) {

</div>

<div class="line">

<span id="l01062"></span><span class="lineno"> 1062</span>
<span class="comment">// For inactive windows it should work already, as
also the non inherit themes get it</span>

</div>

<div class="line">

<span id="l01063"></span><span class="lineno"> 1063</span>
<span class="keywordflow">if</span> (colorGroup() != Disabled &&
!parentItem-\>isEnabled()) {

</div>

<div class="line">

<span id="l01064"></span><span class="lineno"> 1064</span> actualInherit
= <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l01065"></span><span class="lineno"> 1065</span> }

</div>

<div class="line">

<span id="l01066"></span><span class="lineno"> 1066</span> }

</div>

<div class="line">

<span id="l01067"></span><span class="lineno"> 1067</span>

</div>

<div class="line">

<span id="l01068"></span><span class="lineno"> 1068</span>
<span class="keywordflow">if</span> (actualInherit) {

</div>

<div class="line">

<span id="l01069"></span><span class="lineno"> 1069</span> QObject
\*candidate = parent();

</div>

<div class="line">

<span id="l01070"></span><span class="lineno"> 1070</span>
<span class="keywordflow">while</span>
(<span class="keyword">true</span>) {

</div>

<div class="line">

<span id="l01071"></span><span class="lineno"> 1071</span> candidate =
determineParent(candidate);

</div>

<div class="line">

<span id="l01072"></span><span class="lineno"> 1072</span>
<span class="keywordflow">if</span> (!candidate) {

</div>

<div class="line">

<span id="l01073"></span><span class="lineno"> 1073</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l01074"></span><span class="lineno"> 1074</span> }

</div>

<div class="line">

<span id="l01075"></span><span class="lineno"> 1075</span>

</div>

<div class="line">

<span id="l01076"></span><span class="lineno"> 1076</span>
<span class="keyword">auto</span> t =
<span class="keyword">static_cast\<</span>PlatformTheme
\*<span class="keyword">\></span>(qmlAttachedPropertiesObject\<PlatformTheme\>(candidate,
<span class="keyword">false</span>));

</div>

<div class="line">

<span id="l01077"></span><span class="lineno"> 1077</span>
<span class="keywordflow">if</span> (t && t-\>d-\>data &&
t-\>d-\>data-\>owner == t) {

</div>

<div class="line">

<span id="l01078"></span><span class="lineno"> 1078</span>
<span class="keywordflow">if</span> (d-\>data == t-\>d-\>data) {

</div>

<div class="line">

<span id="l01079"></span><span class="lineno"> 1079</span>
<span class="comment">// Inheritance is already correct, do
nothing.</span>

</div>

<div class="line">

<span id="l01080"></span><span class="lineno"> 1080</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l01081"></span><span class="lineno"> 1081</span> }

</div>

<div class="line">

<span id="l01082"></span><span class="lineno"> 1082</span>

</div>

<div class="line">

<span id="l01083"></span><span class="lineno"> 1083</span> d-\>data =
t-\>d-\>data;

</div>

<div class="line">

<span id="l01084"></span><span class="lineno"> 1084</span>

</div>

<div class="line">

<span id="l01085"></span><span class="lineno"> 1085</span>
PlatformThemeEvents::DataChangedEvent
<span class="keyword">event</span>{<span class="keyword">this</span>,
oldData, t-\>d-\>data};

</div>

<div class="line">

<span id="l01086"></span><span class="lineno"> 1086</span>
QCoreApplication::sendEvent(<span class="keyword">this</span>, &event);

</div>

<div class="line">

<span id="l01087"></span><span class="lineno"> 1087</span>

</div>

<div class="line">

<span id="l01088"></span><span class="lineno"> 1088</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l01089"></span><span class="lineno"> 1089</span> }

</div>

<div class="line">

<span id="l01090"></span><span class="lineno"> 1090</span> }

</div>

<div class="line">

<span id="l01091"></span><span class="lineno"> 1091</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (d-\>data && d-\>data-\>owner !=
<span class="keyword">this</span>) {

</div>

<div class="line">

<span id="l01092"></span><span class="lineno"> 1092</span>
<span class="comment">// Inherit has changed and we no longer want to
inherit, clear the data</span>

</div>

<div class="line">

<span id="l01093"></span><span class="lineno"> 1093</span>
<span class="comment">// so it is recreated below.</span>

</div>

<div class="line">

<span id="l01094"></span><span class="lineno"> 1094</span> d-\>data =
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l01095"></span><span class="lineno"> 1095</span> }

</div>

<div class="line">

<span id="l01096"></span><span class="lineno"> 1096</span>

</div>

<div class="line">

<span id="l01097"></span><span class="lineno"> 1097</span>
<span class="keywordflow">if</span> (!d-\>data) {

</div>

<div class="line">

<span id="l01098"></span><span class="lineno"> 1098</span> d-\>data =
std::make_shared\<PlatformThemeData\>();

</div>

<div class="line">

<span id="l01099"></span><span class="lineno"> 1099</span>
d-\>data-\>owner = <span class="keyword">this</span>;

</div>

<div class="line">

<span id="l01100"></span><span class="lineno"> 1100</span>

</div>

<div class="line">

<span id="l01101"></span><span class="lineno"> 1101</span>
d-\>data-\>setColorSet(<span class="keyword">this</span>,
<span class="keyword">static_cast\<</span>ColorSet<span class="keyword">\></span>(d-\>colorSet));

</div>

<div class="line">

<span id="l01102"></span><span class="lineno"> 1102</span>
d-\>data-\>setColorGroup(<span class="keyword">this</span>,
<span class="keyword">static_cast\<</span>ColorGroup<span class="keyword">\></span>(d-\>colorGroup));

</div>

<div class="line">

<span id="l01103"></span><span class="lineno"> 1103</span>
d-\>data-\>setFrameContrast(<span class="keyword">this</span>,
d-\>frameContrast);

</div>

<div class="line">

<span id="l01104"></span><span class="lineno"> 1104</span>

</div>

<div class="line">

<span id="l01105"></span><span class="lineno"> 1105</span>
<span class="comment">// If we normally inherit but do not do so
currently due to an override,</span>

</div>

<div class="line">

<span id="l01106"></span><span class="lineno"> 1106</span>
<span class="comment">// copy over the old colorSet to ensure we do not
suddenly change to a</span>

</div>

<div class="line">

<span id="l01107"></span><span class="lineno"> 1107</span>
<span class="comment">// different colorSet.</span>

</div>

<div class="line">

<span id="l01108"></span><span class="lineno"> 1108</span>
<span class="keywordflow">if</span> (d-\>inherit && !actualInherit &&
oldData) {

</div>

<div class="line">

<span id="l01109"></span><span class="lineno"> 1109</span>
d-\>data-\>setColorSet(<span class="keyword">this</span>,
oldData-\>colorSet);

</div>

<div class="line">

<span id="l01110"></span><span class="lineno"> 1110</span> }

</div>

<div class="line">

<span id="l01111"></span><span class="lineno"> 1111</span> }

</div>

<div class="line">

<span id="l01112"></span><span class="lineno"> 1112</span>

</div>

<div class="line">

<span id="l01113"></span><span class="lineno"> 1113</span>
<span class="keywordflow">if</span> (d-\>localOverrides) {

</div>

<div class="line">

<span id="l01114"></span><span class="lineno"> 1114</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
entry : \*d-\>localOverrides) {

</div>

<div class="line">

<span id="l01115"></span><span class="lineno"> 1115</span>
d-\>data-\>setColor(<span class="keyword">this</span>,
PlatformThemeData::ColorRole(entry.first), entry.second);

</div>

<div class="line">

<span id="l01116"></span><span class="lineno"> 1116</span> }

</div>

<div class="line">

<span id="l01117"></span><span class="lineno"> 1117</span> }

</div>

<div class="line">

<span id="l01118"></span><span class="lineno"> 1118</span>

</div>

<div class="line">

<span id="l01119"></span><span class="lineno"> 1119</span>
PlatformThemeEvents::DataChangedEvent
<span class="keyword">event</span>{<span class="keyword">this</span>,
oldData, d-\>data};

</div>

<div class="line">

<span id="l01120"></span><span class="lineno"> 1120</span>
QCoreApplication::sendEvent(<span class="keyword">this</span>, &event);

</div>

<div class="line">

<span id="l01121"></span><span class="lineno"> 1121</span>}

</div>

<div class="line">

<span id="l01122"></span><span class="lineno"> 1122</span>

</div>

<div class="line">

<span id="l01123"></span><span class="lineno">
1123</span><span class="keywordtype">void</span>
PlatformTheme::updateChildren(QObject
\*<span class="keywordtype">object</span>)

</div>

<div class="line">

<span id="l01124"></span><span class="lineno"> 1124</span>{

</div>

<div class="line">

<span id="l01125"></span><span class="lineno"> 1125</span>
<span class="keywordflow">if</span>
(\!<span class="keywordtype">object</span>) {

</div>

<div class="line">

<span id="l01126"></span><span class="lineno"> 1126</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l01127"></span><span class="lineno"> 1127</span> }

</div>

<div class="line">

<span id="l01128"></span><span class="lineno"> 1128</span>

</div>

<div class="line">

<span id="l01129"></span><span class="lineno"> 1129</span>
<span class="keyword">auto</span> updateChildrenImpl =
\[<span class="keyword">this</span>\](<span class="keyword">const</span>
<span class="keyword">auto</span> &children, QSet\<QObject \*\>
&updated) {

</div>

<div class="line">

<span id="l01130"></span><span class="lineno"> 1130</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
child : children) {

</div>

<div class="line">

<span id="l01131"></span><span class="lineno"> 1131</span>
<span class="keywordflow">if</span> (updated.contains(child)) {

</div>

<div class="line">

<span id="l01132"></span><span class="lineno"> 1132</span>
<span class="keywordflow">continue</span>;

</div>

<div class="line">

<span id="l01133"></span><span class="lineno"> 1133</span> }

</div>

<div class="line">

<span id="l01134"></span><span class="lineno"> 1134</span>

</div>

<div class="line">

<span id="l01135"></span><span class="lineno"> 1135</span>
<span class="keyword">auto</span> t =
<span class="keyword">static_cast\<</span>PlatformTheme
\*<span class="keyword">\></span>(qmlAttachedPropertiesObject\<PlatformTheme\>(child,
<span class="keyword">false</span>));

</div>

<div class="line">

<span id="l01136"></span><span class="lineno"> 1136</span>
<span class="keywordflow">if</span> (t) {

</div>

<div class="line">

<span id="l01137"></span><span class="lineno"> 1137</span> t-\>update();

</div>

<div class="line">

<span id="l01138"></span><span class="lineno"> 1138</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l01139"></span><span class="lineno"> 1139</span>
updateChildren(child);

</div>

<div class="line">

<span id="l01140"></span><span class="lineno"> 1140</span> }

</div>

<div class="line">

<span id="l01141"></span><span class="lineno"> 1141</span>
updated.insert(child);

</div>

<div class="line">

<span id="l01142"></span><span class="lineno"> 1142</span> }

</div>

<div class="line">

<span id="l01143"></span><span class="lineno"> 1143</span> };

</div>

<div class="line">

<span id="l01144"></span><span class="lineno"> 1144</span>

</div>

<div class="line">

<span id="l01145"></span><span class="lineno"> 1145</span>
<span class="keyword">auto</span> item = qobject_cast\<QQuickItem
\*\>(<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l01146"></span><span class="lineno"> 1146</span> QSet\<QObject
\*\> updated;

</div>

<div class="line">

<span id="l01147"></span><span class="lineno"> 1147</span>
<span class="comment">// The item hierarchy may be different from the
QObject hierarchy. We want</span>

</div>

<div class="line">

<span id="l01148"></span><span class="lineno"> 1148</span>
<span class="comment">// to make sure that we update both child Items as
well as any child objects.</span>

</div>

<div class="line">

<span id="l01149"></span><span class="lineno"> 1149</span>
<span class="comment">// To prevent updating things that were already
updated, keep track of them</span>

</div>

<div class="line">

<span id="l01150"></span><span class="lineno"> 1150</span>
<span class="comment">// in a set that is used to skip an update for a
child if it was already</span>

</div>

<div class="line">

<span id="l01151"></span><span class="lineno"> 1151</span>
<span class="comment">// updated.</span>

</div>

<div class="line">

<span id="l01152"></span><span class="lineno"> 1152</span>
<span class="keywordflow">if</span> (item) {

</div>

<div class="line">

<span id="l01153"></span><span class="lineno"> 1153</span>
updateChildrenImpl(item-\>childItems(), updated);

</div>

<div class="line">

<span id="l01154"></span><span class="lineno"> 1154</span> }

</div>

<div class="line">

<span id="l01155"></span><span class="lineno"> 1155</span>
updateChildrenImpl(object-\>children(), updated);

</div>

<div class="line">

<span id="l01156"></span><span class="lineno"> 1156</span>}

</div>

<div class="line">

<span id="l01157"></span><span class="lineno"> 1157</span>

</div>

<div class="line">

<span id="l01158"></span><span class="lineno">
1158</span><span class="comment">// We sometimes set theme properties on
non-visual objects. However, if an item</span>

</div>

<div class="line">

<span id="l01159"></span><span class="lineno">
1159</span><span class="comment">// has a visual and a non-visual parent
that are different, we should prefer the</span>

</div>

<div class="line">

<span id="l01160"></span><span class="lineno">
1160</span><span class="comment">// visual parent, so we need to apply
some extra logic.</span>

</div>

<div class="line">

<span id="l01161"></span><span class="lineno"> 1161</span>QObject
\*PlatformTheme::determineParent(QObject
\*<span class="keywordtype">object</span>)

</div>

<div class="line">

<span id="l01162"></span><span class="lineno"> 1162</span>{

</div>

<div class="line">

<span id="l01163"></span><span class="lineno"> 1163</span>
<span class="keywordflow">if</span>
(\!<span class="keywordtype">object</span>) {

</div>

<div class="line">

<span id="l01164"></span><span class="lineno"> 1164</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l01165"></span><span class="lineno"> 1165</span> }

</div>

<div class="line">

<span id="l01166"></span><span class="lineno"> 1166</span>

</div>

<div class="line">

<span id="l01167"></span><span class="lineno"> 1167</span>
<span class="keyword">auto</span> item = qobject_cast\<QQuickItem
\*\>(<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l01168"></span><span class="lineno"> 1168</span>
<span class="keywordflow">if</span> (item) {

</div>

<div class="line">

<span id="l01169"></span><span class="lineno"> 1169</span>
<span class="keywordflow">return</span> item-\>parentItem();

</div>

<div class="line">

<span id="l01170"></span><span class="lineno"> 1170</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l01171"></span><span class="lineno"> 1171</span>
<span class="keywordflow">return</span>
<span class="keywordtype">object</span>-\>parent();

</div>

<div class="line">

<span id="l01172"></span><span class="lineno"> 1172</span> }

</div>

<div class="line">

<span id="l01173"></span><span class="lineno"> 1173</span>}

</div>

<div class="line">

<span id="l01174"></span><span class="lineno"> 1174</span>

</div>

<div class="line">

<span id="l01175"></span><span class="lineno">
1175</span>PlatformThemeChangeTracker::PlatformThemeChangeTracker(PlatformTheme
\*theme, PropertyChanges changes)

</div>

<div class="line">

<span id="l01176"></span><span class="lineno"> 1176</span> :
m_theme(theme)

</div>

<div class="line">

<span id="l01177"></span><span class="lineno"> 1177</span>{

</div>

<div class="line">

<span id="l01178"></span><span class="lineno"> 1178</span>
<span class="keyword">auto</span> itr =
s_blockedChanges.constFind(theme);

</div>

<div class="line">

<span id="l01179"></span><span class="lineno"> 1179</span>
<span class="keywordflow">if</span> (itr == s_blockedChanges.constEnd()
\|\| (\*itr).expired()) {

</div>

<div class="line">

<span id="l01180"></span><span class="lineno"> 1180</span> m_data =
std::make_shared\<Data\>();

</div>

<div class="line">

<span id="l01181"></span><span class="lineno"> 1181</span>
s_blockedChanges.insert(theme, m_data);

</div>

<div class="line">

<span id="l01182"></span><span class="lineno"> 1182</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l01183"></span><span class="lineno"> 1183</span> m_data =
(\*itr).lock();

</div>

<div class="line">

<span id="l01184"></span><span class="lineno"> 1184</span> }

</div>

<div class="line">

<span id="l01185"></span><span class="lineno"> 1185</span>

</div>

<div class="line">

<span id="l01186"></span><span class="lineno"> 1186</span>
m_data-\>changes \|= changes;

</div>

<div class="line">

<span id="l01187"></span><span class="lineno"> 1187</span>}

</div>

<div class="line">

<span id="l01188"></span><span class="lineno"> 1188</span>

</div>

<div class="line">

<span id="l01189"></span><span class="lineno">
1189</span>PlatformThemeChangeTracker::~PlatformThemeChangeTracker()
noexcept

</div>

<div class="line">

<span id="l01190"></span><span class="lineno"> 1190</span>{

</div>

<div class="line">

<span id="l01191"></span><span class="lineno"> 1191</span>
std::weak_ptr\<Data\> dataWatcher = m_data;

</div>

<div class="line">

<span id="l01192"></span><span class="lineno"> 1192</span>

</div>

<div class="line">

<span id="l01193"></span><span class="lineno"> 1193</span>
<span class="keyword">auto</span> changes = m_data-\>changes;

</div>

<div class="line">

<span id="l01194"></span><span class="lineno"> 1194</span>
m_data.reset();

</div>

<div class="line">

<span id="l01195"></span><span class="lineno"> 1195</span>

</div>

<div class="line">

<span id="l01196"></span><span class="lineno"> 1196</span>
<span class="keywordflow">if</span> (dataWatcher.use_count() \<= 0) {

</div>

<div class="line">

<span id="l01197"></span><span class="lineno"> 1197</span>
<span class="keywordflow">if</span> (!m_theme-\>d-\>isConstructing) {

</div>

<div class="line">

<span id="l01198"></span><span class="lineno"> 1198</span>
m_theme-\>emitSignalsForChanges(changes);

</div>

<div class="line">

<span id="l01199"></span><span class="lineno"> 1199</span> }

</div>

<div class="line">

<span id="l01200"></span><span class="lineno"> 1200</span>
s_blockedChanges.remove(m_theme);

</div>

<div class="line">

<span id="l01201"></span><span class="lineno"> 1201</span> }

</div>

<div class="line">

<span id="l01202"></span><span class="lineno"> 1202</span>}

</div>

<div class="line">

<span id="l01203"></span><span class="lineno"> 1203</span>

</div>

<div class="line">

<span id="l01204"></span><span class="lineno">
1204</span><span class="keywordtype">void</span>
PlatformThemeChangeTracker::markDirty(PropertyChanges changes)

</div>

<div class="line">

<span id="l01205"></span><span class="lineno"> 1205</span>{

</div>

<div class="line">

<span id="l01206"></span><span class="lineno"> 1206</span>
m_data-\>changes \|= changes;

</div>

<div class="line">

<span id="l01207"></span><span class="lineno"> 1207</span>}

</div>

<div class="line">

<span id="l01208"></span><span class="lineno"> 1208</span>}

</div>

<div class="line">

<span id="l01209"></span><span class="lineno"> 1209</span>}

</div>

<div class="line">

<span id="l01210"></span><span class="lineno"> 1210</span>

</div>

<div class="line">

<span id="l01211"></span><span class="lineno">
1211</span><span class="preprocessor">\#include
"moc_platformtheme.cpp"</span>

</div>

<div class="line">

<span id="l01212"></span><span class="lineno">
1212</span><span class="preprocessor">\#include
"platformtheme.moc"</span>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_a6a8961179c585d484167de50013f57af"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::ColorSet](classKirigami_1_1Platform_1_1PlatformTheme.html#a6a8961179c585d484167de50013f57af)

</div>

<div class="ttdeci">

ColorSet

</div>

<div class="ttdef">

**Definition**
[platformtheme.h:464](platformtheme_8h_source.html#l00464)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_ae3e235712154c8cddbe1166f435b6719"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::iconFromTheme](classKirigami_1_1Platform_1_1PlatformTheme.html#ae3e235712154c8cddbe1166f435b6719)

</div>

<div class="ttdeci">

virtual Q_INVOKABLE QIcon iconFromTheme(const QString &name, const
QColor &customColor=Qt::transparent)

</div>

<div class="ttdef">

**Definition** [platformtheme.cpp:913](#l00913)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_ae89286886bd941a555dba661953aff55"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::setConstructing](classKirigami_1_1Platform_1_1PlatformTheme.html#ae89286886bd941a555dba661953aff55)

</div>

<div class="ttdeci">

void setConstructing(bool isConstructing)

</div>

<div class="ttdoc">

To set in the constructors so the changes trackers can avoid emitting.

</div>

<div class="ttdef">

**Definition** [platformtheme.cpp:925](#l00925)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1PlatformTheme_html_aed8705620e8e86f7f00d211653700837"
class="ttc">

<div class="ttname">

[Kirigami::Platform::PlatformTheme::ColorGroup](classKirigami_1_1Platform_1_1PlatformTheme.html#aed8705620e8e86f7f00d211653700837)

</div>

<div class="ttdeci">

ColorGroup

</div>

<div class="ttdef">

**Definition**
[platformtheme.h:484](platformtheme_8h_source.html#l00484)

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
