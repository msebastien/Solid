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

basictheme.cpp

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
8</span><span class="preprocessor">\#include "basictheme_p.h"</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include "styleselector.h"</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<QFile\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include \<QFontDatabase\></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="preprocessor">\#include \<QGuiApplication\></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="preprocessor">\#include
"kirigamiplatform_logging.h"</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="keyword">namespace </span>Kirigami

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>{

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="keyword">namespace </span>Platform

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>{

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span>BasicThemeDefinition::BasicThemeDefinition(QObject \*parent)

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span> :
QObject(parent)

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>{

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> defaultFont =
qGuiApp-\>font();

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span> smallFont =
QFontDatabase::systemFont(QFontDatabase::SmallestReadableFont);

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>}

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="keywordtype">void</span>
BasicThemeDefinition::syncToQml(PlatformTheme
\*<span class="keywordtype">object</span>)

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>{

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>
<span class="keyword">auto</span> item = qobject_cast\<QQuickItem
\*\>(object-\>parent());

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>
<span class="keywordflow">if</span> (item &&
qmlAttachedPropertiesObject\<PlatformTheme\>(item,
<span class="keyword">false</span>) ==
<span class="keywordtype">object</span>) {

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> Q_EMIT
sync(item);

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> }

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>}

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span>BasicThemeInstance::BasicThemeInstance(QObject \*parent)

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> :
QObject(parent)

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>{

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>}

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span>BasicThemeDefinition
&BasicThemeInstance::themeDefinition(QQmlEngine \*engine)

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>{

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>
<span class="keywordflow">if</span> (m_themeDefinition) {

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>
<span class="keywordflow">return</span> \*m_themeDefinition;

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span> }

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>
<span class="keywordflow">if</span> (!engine) {

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
qCWarning(KirigamiPlatform) \<\< <span class="stringliteral">"No QML
engine found, using default Basic theme."</span>;

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
m_themeDefinition = std::make_unique\<BasicThemeDefinition\>();

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>
<span class="keyword">auto</span> themeUrl =
StyleSelector::componentUrlForModule(QStringLiteral(<span class="stringliteral">"controls"</span>),
QStringLiteral(<span class="stringliteral">"Theme.qml"</span>));

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
<span class="keywordflow">if</span> (themeUrl.isValid()) {

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> QQmlComponent
component(engine);

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
component.loadUrl(themeUrl);

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
<span class="keywordflow">if</span> (<span class="keyword">auto</span>
themeDefinition = qobject_cast\<BasicThemeDefinition
\*\>(component.create())) {

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>
m_themeDefinition.reset(themeDefinition);

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
errors = component.errors();

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
error : errors) {

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>
qCWarning(KirigamiPlatform) \<\< error.toString();

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span> }

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
qCWarning(KirigamiPlatform) \<\< <span class="stringliteral">"Invalid
Theme file, using default Basic theme."</span>;

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>
m_themeDefinition = std::make_unique\<BasicThemeDefinition\>();

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> }

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>
qCDebug(KirigamiPlatform) \<\< <span class="stringliteral">"No Theme.qml
found, using default Basic theme"</span>;

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>
m_themeDefinition = std::make_unique\<BasicThemeDefinition\>();

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> }

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span> }

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>
connect(m_themeDefinition.get(), &BasicThemeDefinition::changed,
<span class="keyword">this</span>,
&BasicThemeInstance::onDefinitionChanged);

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>
<span class="keywordflow">return</span> \*m_themeDefinition;

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>}

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="keywordtype">void</span>
BasicThemeInstance::onDefinitionChanged()

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>{

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
watcher : std::as_const(watchers)) {

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
watcher-\>sync();

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span> }

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>}

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span>Q_GLOBAL_STATIC(BasicThemeInstance, basicThemeInstance)

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span>BasicTheme::BasicTheme(QObject \*parent)

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span> :
PlatformTheme(parent)

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>{

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>
basicThemeInstance()-\>watchers.append(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span> sync();

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>}

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span>BasicTheme::~BasicTheme()

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>{

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>
basicThemeInstance()-\>watchers.removeOne(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>}

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="keywordtype">void</span> BasicTheme::sync()

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>{

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
PlatformThemeChangeTracker tracker{<span class="keyword">this</span>};

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
<span class="keyword">auto</span> &definition =
basicThemeInstance()-\>themeDefinition(qmlEngine(parent()));

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
<span class="keywordflow">switch</span> (colorSet()) {

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>
<span class="keywordflow">case</span> BasicTheme::Button:

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>
setTextColor(tint(definition.buttonTextColor));

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>
setBackgroundColor(tint(definition.buttonBackgroundColor));

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
setAlternateBackgroundColor(tint(definition.buttonAlternateBackgroundColor));

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
setHoverColor(tint(definition.buttonHoverColor));

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>
setFocusColor(tint(definition.buttonFocusColor));

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>
<span class="keywordflow">case</span> BasicTheme::View:

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>
setTextColor(tint(definition.viewTextColor));

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>
setBackgroundColor(tint(definition.viewBackgroundColor));

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>
setAlternateBackgroundColor(tint(definition.viewAlternateBackgroundColor));

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>
setHoverColor(tint(definition.viewHoverColor));

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>
setFocusColor(tint(definition.viewFocusColor));

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>
<span class="keywordflow">case</span> BasicTheme::Selection:

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>
setTextColor(tint(definition.selectionTextColor));

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>
setBackgroundColor(tint(definition.selectionBackgroundColor));

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>
setAlternateBackgroundColor(tint(definition.selectionAlternateBackgroundColor));

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
setHoverColor(tint(definition.selectionHoverColor));

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>
setFocusColor(tint(definition.selectionFocusColor));

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>
<span class="keywordflow">case</span> BasicTheme::Tooltip:

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>
setTextColor(tint(definition.tooltipTextColor));

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>
setBackgroundColor(tint(definition.tooltipBackgroundColor));

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>
setAlternateBackgroundColor(tint(definition.tooltipAlternateBackgroundColor));

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>
setHoverColor(tint(definition.tooltipHoverColor));

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>
setFocusColor(tint(definition.tooltipFocusColor));

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>
<span class="keywordflow">case</span> BasicTheme::Complementary:

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>
setTextColor(tint(definition.complementaryTextColor));

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>
setBackgroundColor(tint(definition.complementaryBackgroundColor));

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>
setAlternateBackgroundColor(tint(definition.complementaryAlternateBackgroundColor));

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>
setHoverColor(tint(definition.complementaryHoverColor));

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>
setFocusColor(tint(definition.complementaryFocusColor));

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span>
<span class="keywordflow">case</span> BasicTheme::Window:

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>
<span class="keywordflow">default</span>:

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>
setTextColor(tint(definition.textColor));

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>
setBackgroundColor(tint(definition.backgroundColor));

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span>
setAlternateBackgroundColor(tint(definition.alternateBackgroundColor));

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>
setHoverColor(tint(definition.hoverColor));

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>
setFocusColor(tint(definition.focusColor));

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span> }

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>
setDisabledTextColor(tint(definition.disabledTextColor));

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>
setHighlightColor(tint(definition.highlightColor));

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>
setHighlightedTextColor(tint(definition.highlightedTextColor));

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>
setActiveTextColor(tint(definition.activeTextColor));

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>
setActiveBackgroundColor(tint(definition.activeBackgroundColor));

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>
setLinkColor(tint(definition.linkColor));

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>
setLinkBackgroundColor(tint(definition.linkBackgroundColor));

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span>
setVisitedLinkColor(tint(definition.visitedLinkColor));

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>
setVisitedLinkBackgroundColor(tint(definition.visitedLinkBackgroundColor));

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span>
setNegativeTextColor(tint(definition.negativeTextColor));

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span>
setNegativeBackgroundColor(tint(definition.negativeBackgroundColor));

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>
setNeutralTextColor(tint(definition.neutralTextColor));

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>
setNeutralBackgroundColor(tint(definition.neutralBackgroundColor));

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>
setPositiveTextColor(tint(definition.positiveTextColor));

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>
setPositiveBackgroundColor(tint(definition.positiveBackgroundColor));

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>
setDefaultFont(definition.defaultFont);

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span>
setSmallFont(definition.smallFont);

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>}

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno">
175</span><span class="keywordtype">bool</span> BasicTheme::event(QEvent
\*event)

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span>{

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span>
<span class="keywordflow">if</span> (event-\>type() ==
PlatformThemeEvents::DataChangedEvent::type) {

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span> sync();

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span> }

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>
<span class="keywordflow">if</span> (event-\>type() ==
PlatformThemeEvents::ColorSetChangedEvent::type) {

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span> sync();

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span> }

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span>

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span>
<span class="keywordflow">if</span> (event-\>type() ==
PlatformThemeEvents::ColorGroupChangedEvent::type) {

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span> sync();

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span> }

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span>

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span>
<span class="keywordflow">if</span> (event-\>type() ==
PlatformThemeEvents::ColorChangedEvent::type) {

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span>
basicThemeInstance()-\>themeDefinition(qmlEngine(parent())).syncToQml(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span> }

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span>
<span class="keywordflow">if</span> (event-\>type() ==
PlatformThemeEvents::FontChangedEvent::type) {

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>
basicThemeInstance()-\>themeDefinition(qmlEngine(parent())).syncToQml(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span> }

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span>
<span class="keywordflow">return</span> PlatformTheme::event(event);

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span>}

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span>

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>QColor
BasicTheme::tint(<span class="keyword">const</span> QColor &color)

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span>{

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>
<span class="keywordflow">if</span> (QQuickItem \*item =
qobject_cast\<QQuickItem \*\>(parent()); item && !item-\>isEnabled()) {

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span>
<span class="keywordflow">return</span> QColor::fromHsvF(color.hueF(),
color.saturationF() \* 0.5, color.valueF() \* 0.8, color.alphaF());

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span> }

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span>
<span class="keywordflow">switch</span> (colorGroup()) {

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span>
<span class="keywordflow">case</span> PlatformTheme::Inactive:

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span>
<span class="keywordflow">return</span> QColor::fromHsvF(color.hueF(),
color.saturationF() \* 0.5, color.valueF(), color.alphaF());

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span>
<span class="keywordflow">case</span> PlatformTheme::Disabled:

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span>
<span class="keywordflow">return</span> QColor::fromHsvF(color.hueF(),
color.saturationF() \* 0.5, color.valueF() \* 0.8, color.alphaF());

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span>
<span class="keywordflow">default</span>:

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span>
<span class="keywordflow">return</span> color;

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span> }

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span>}

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span>

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span>}

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span>}

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span>

</div>

<div class="line">

<span id="l00218"></span><span class="lineno">
218</span><span class="preprocessor">\#include
"moc_basictheme_p.cpp"</span>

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
