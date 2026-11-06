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

toolbarlayoutdelegate.cpp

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2020 Arjen
Hiemstra \<ahiemstra@heimr.nl\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="comment"> \* SPDX-License-Identifier: LGPL-2.1-only
OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL</span>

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
"toolbarlayoutdelegate.h"</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include "loggingcategory.h"</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include "toolbarlayout.h"</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="keyword">using namespace
</span>Qt::StringLiterals;

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span>ToolBarDelegateIncubator::ToolBarDelegateIncubator(QQmlComponent
\*component, QQmlContext \*context)

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span> :
QQmlIncubator(QQmlIncubator::Asynchronous)

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span> ,
m_component(component)

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span> ,
m_context(context)

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>{

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>
<span class="comment">// Start with the delegate invisible in order to
avoid flickering it in the wrong place when created</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>
setInitialProperties({{u<span class="stringliteral">"visible"</span>\_s,
<span class="keyword">false</span>}});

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
ToolBarDelegateIncubator::setStateCallback(std::function\<<span class="keywordtype">void</span>(QQuickItem
\*)\> callback)

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>{

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> m_stateCallback
= callback;

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>}

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="keywordtype">void</span>
ToolBarDelegateIncubator::setCompletedCallback(std::function\<<span class="keywordtype">void</span>(ToolBarDelegateIncubator
\*)\> callback)

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>{

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>
m_completedCallback = callback;

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>}

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="keywordtype">void</span>
ToolBarDelegateIncubator::create()

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>{

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>
m_component-\>create(\*<span class="keyword">this</span>, m_context);

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>}

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="keywordtype">bool</span>
ToolBarDelegateIncubator::isFinished()

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>{

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>
<span class="keywordflow">return</span> m_finished;

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>}

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="keywordtype">void</span>
ToolBarDelegateIncubator::setInitialState(QObject
\*<span class="keywordtype">object</span>)

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>{

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>
<span class="keyword">auto</span> item = qobject_cast\<QQuickItem
\*\>(<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>
<span class="keywordflow">if</span> (item) {

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
m_stateCallback(item);

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> }

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>}

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="keywordtype">void</span>
ToolBarDelegateIncubator::statusChanged(QQmlIncubator::Status status)

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>{

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>
<span class="keywordflow">if</span> (status == QQmlIncubator::Error) {

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>
qCWarning(KirigamiLayoutsLog) \<\< <span class="stringliteral">"Could
not create delegate for ToolBarLayout"</span>;

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
<span class="keyword">const</span> <span class="keyword">auto</span> e =
errors();

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
<span class="keyword">auto</span> &error : e) {

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
qCWarning(KirigamiLayoutsLog) \<\< error;

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> }

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> m_finished =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> }

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
<span class="keywordflow">if</span> (status == QQmlIncubator::Ready) {

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>
m_completedCallback(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span> m_finished =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span> }

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>}

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span>ToolBarLayoutDelegate::ToolBarLayoutDelegate(<a href="classToolBarLayout.html"
class="code hl_class">ToolBarLayout</a> \*parent)

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> : QObject()
<span class="comment">// Note: delegates are managed by unique_ptr, so
don't parent</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> ,
m_parent(parent)

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>{

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>}

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span>ToolBarLayoutDelegate::~ToolBarLayoutDelegate()

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>{

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>
<span class="keywordflow">if</span> (m_fullIncubator) {

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>
m_fullIncubator-\>clear();

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>
<span class="keyword">delete</span> m_fullIncubator;

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> }

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>
<span class="keywordflow">if</span> (m_iconIncubator) {

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>
m_iconIncubator-\>clear();

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>
<span class="keyword">delete</span> m_iconIncubator;

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span> }

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
<span class="keywordflow">if</span> (m_full) {

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>
m_full-\>disconnect(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>
<span class="keyword">delete</span> m_full;

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> }

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
<span class="keywordflow">if</span> (m_icon) {

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>
m_icon-\>disconnect(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>
<span class="keyword">delete</span> m_icon;

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span> }

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>}

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>QObject
\*ToolBarLayoutDelegate::action()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>
<span class="keywordflow">return</span> m_action;

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>}

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="keywordtype">void</span>
ToolBarLayoutDelegate::setAction(QObject \*action)

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>{

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>
<span class="keywordflow">if</span> (action == m_action) {

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span> }

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
<span class="keywordflow">if</span> (m_action) {

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>
QObject::disconnect(m_action, SIGNAL(visibleChanged()),
<span class="keyword">this</span>, SLOT(actionVisibleChanged()));

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
QObject::disconnect(m_action, SIGNAL(displayHintChanged()),
<span class="keyword">this</span>, SLOT(displayHintChanged()));

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span> }

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span> m_action =
action;

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>
<span class="keywordflow">if</span> (m_action) {

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>
<span class="keywordflow">if</span>
(m_action-\>property(<span class="stringliteral">"visible"</span>).isValid())
{

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
QObject::connect(m_action, SIGNAL(visibleChanged()),
<span class="keyword">this</span>, SLOT(actionVisibleChanged()));

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
m_actionVisible =
m_action-\>property(<span class="stringliteral">"visible"</span>).toBool();

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span> }

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>
<span class="keywordflow">if</span>
(m_action-\>property(<span class="stringliteral">"displayHint"</span>).isValid())
{

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>
QObject::connect(m_action, SIGNAL(displayHintChanged()),
<span class="keyword">this</span>, SLOT(displayHintChanged()));

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span> m_displayHint
=
DisplayHint::DisplayHints{m_action-\>property(<span class="stringliteral">"displayHint"</span>).toInt()};

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span> }

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span> }

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>}

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="keywordtype">void</span>
ToolBarLayoutDelegate::createItems(QQmlComponent \*fullComponent,
QQmlComponent \*iconComponent,
std::function\<<span class="keywordtype">void</span>(QQuickItem \*)\>
callback)

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>{

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>
m_fullIncubator = <span class="keyword">new</span>
ToolBarDelegateIncubator(fullComponent, qmlContext(fullComponent));

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>
m_fullIncubator-\>setStateCallback(callback);

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
m_fullIncubator-\>setCompletedCallback(\[<span class="keyword">this</span>\](ToolBarDelegateIncubator
\*incubator) {

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>
<span class="keywordflow">if</span> (incubator-\>isError()) {

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>
qCWarning(KirigamiLayoutsLog) \<\< <span class="stringliteral">"Could
not create delegate for ToolBarLayout"</span>;

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
errors = incubator-\>errors();

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
<span class="keyword">auto</span> &error : errors) {

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>
qCWarning(KirigamiLayoutsLog) \<\< error;

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span> }

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span> }

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span> m_full =
qobject_cast\<QQuickItem \*\>(incubator-\>object());

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>
m_full-\>setVisible(<span class="keyword">false</span>);

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>
connect(m_full, &QQuickItem::implicitWidthChanged,
<span class="keyword">this</span>,
&ToolBarLayoutDelegate::triggerRelayout);

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>
connect(m_full, &QQuickItem::implicitHeightChanged,
<span class="keyword">this</span>,
&ToolBarLayoutDelegate::triggerRelayout);

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>
connect(m_full, &QQuickItem::visibleChanged,
<span class="keyword">this</span>,
&ToolBarLayoutDelegate::ensureItemVisibility);

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>
<span class="keywordflow">if</span> (m_icon) {

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span> m_ready =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span> }

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>
m_parent-\>relayout();

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>
QMetaObject::invokeMethod(<span class="keyword">this</span>,
&ToolBarLayoutDelegate::cleanupIncubators, Qt::QueuedConnection);

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span> });

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>
m_iconIncubator = <span class="keyword">new</span>
ToolBarDelegateIncubator(iconComponent, qmlContext(iconComponent));

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>
m_iconIncubator-\>setStateCallback(callback);

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>
m_iconIncubator-\>setCompletedCallback(\[<span class="keyword">this</span>\](ToolBarDelegateIncubator
\*incubator) {

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>
<span class="keywordflow">if</span> (incubator-\>isError()) {

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>
qCWarning(KirigamiLayoutsLog) \<\< <span class="stringliteral">"Could
not create delegate for ToolBarLayout"</span>;

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
errors = incubator-\>errors();

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>
<span class="keywordflow">for</span> (<span class="keyword">const</span>
<span class="keyword">auto</span> &error : errors) {

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>
qCWarning(KirigamiLayoutsLog) \<\< error;

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span> }

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span> }

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span> m_icon =
qobject_cast\<QQuickItem \*\>(incubator-\>object());

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span>
m_icon-\>setVisible(<span class="keyword">false</span>);

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>
connect(m_icon, &QQuickItem::implicitWidthChanged,
<span class="keyword">this</span>,
&ToolBarLayoutDelegate::triggerRelayout);

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>
connect(m_icon, &QQuickItem::implicitHeightChanged,
<span class="keyword">this</span>,
&ToolBarLayoutDelegate::triggerRelayout);

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>
connect(m_icon, &QQuickItem::visibleChanged,
<span class="keyword">this</span>,
&ToolBarLayoutDelegate::ensureItemVisibility);

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>
<span class="keywordflow">if</span> (m_full) {

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span> m_ready =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span> }

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>
m_parent-\>relayout();

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span>
QMetaObject::invokeMethod(<span class="keyword">this</span>,
&ToolBarLayoutDelegate::cleanupIncubators, Qt::QueuedConnection);

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span> });

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span>

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span>
m_fullIncubator-\>create();

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span>
m_iconIncubator-\>create();

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>
<span class="comment">// If we are in a visible parent and the action
doesn't want to always be hidden, create it immadiately,</span>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>
<span class="comment">// in order to not have a frame be drawn with an
empty toolbar</span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span>
<span class="keywordflow">if</span> (m_parent-\>isVisible() &&
isActionVisible() && !isHidden()) {

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span>
forceCompletion();

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span> }

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span>}

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span>

</div>

<div class="line">

<span id="l00189"></span><span class="lineno">
189</span><span class="keywordtype">bool</span>
ToolBarLayoutDelegate::isReady()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno">
190</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span>
<span class="keywordflow">return</span> m_ready;

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span>}

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span>

</div>

<div class="line">

<span id="l00194"></span><span class="lineno">
194</span><span class="keywordtype">bool</span>
ToolBarLayoutDelegate::isActionVisible()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00195"></span><span class="lineno">
195</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span>
<span class="keywordflow">return</span> m_actionVisible;

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span>}

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span>

</div>

<div class="line">

<span id="l00199"></span><span class="lineno">
199</span><span class="keywordtype">bool</span>
ToolBarLayoutDelegate::isHidden()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00200"></span><span class="lineno">
200</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span>
<span class="keywordflow">return</span>
<a href="classDisplayHint.html#a4666e851b1e12b9a15ca16cb5ec8e6e4"
class="code hl_function">DisplayHint::isDisplayHintSet</a>(m_displayHint,
DisplayHint::AlwaysHide);

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>}

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span>

</div>

<div class="line">

<span id="l00204"></span><span class="lineno">
204</span><span class="keywordtype">bool</span>
ToolBarLayoutDelegate::isIconOnly()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00205"></span><span class="lineno">
205</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span>
<span class="keywordflow">return</span>
<a href="classDisplayHint.html#a4666e851b1e12b9a15ca16cb5ec8e6e4"
class="code hl_function">DisplayHint::isDisplayHintSet</a>(m_displayHint,
DisplayHint::IconOnly);

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span>}

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span>

</div>

<div class="line">

<span id="l00209"></span><span class="lineno">
209</span><span class="keywordtype">bool</span>
ToolBarLayoutDelegate::isKeepVisible()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00210"></span><span class="lineno">
210</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span>
<span class="keywordflow">return</span>
<a href="classDisplayHint.html#a4666e851b1e12b9a15ca16cb5ec8e6e4"
class="code hl_function">DisplayHint::isDisplayHintSet</a>(m_displayHint,
DisplayHint::KeepVisible);

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span>}

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span>

</div>

<div class="line">

<span id="l00214"></span><span class="lineno">
214</span><span class="keywordtype">bool</span>
ToolBarLayoutDelegate::isVisible()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00215"></span><span class="lineno">
215</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span>
<span class="keywordflow">return</span> m_iconVisible \|\|
m_fullVisible;

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span>}

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span>

</div>

<div class="line">

<span id="l00219"></span><span class="lineno">
219</span><span class="keywordtype">void</span>
ToolBarLayoutDelegate::hide()

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span>{

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span> m_iconVisible
= <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span> m_fullVisible
= <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span>
ensureItemVisibility();

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span>}

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span>

</div>

<div class="line">

<span id="l00226"></span><span class="lineno">
226</span><span class="keywordtype">void</span>
ToolBarLayoutDelegate::showFull()

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span>{

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span> m_iconVisible
= <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span> m_fullVisible
= <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span>}

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span>

</div>

<div class="line">

<span id="l00232"></span><span class="lineno">
232</span><span class="keywordtype">void</span>
ToolBarLayoutDelegate::showIcon()

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span>{

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span> m_iconVisible
= <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span> m_fullVisible
= <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span>}

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span>

</div>

<div class="line">

<span id="l00238"></span><span class="lineno">
238</span><span class="keywordtype">void</span>
ToolBarLayoutDelegate::show()

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span>{

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span>
ensureItemVisibility();

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span>}

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span>

</div>

<div class="line">

<span id="l00243"></span><span class="lineno">
243</span><span class="keywordtype">void</span>
ToolBarLayoutDelegate::forceCompletion()

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span>{

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span>
<span class="keywordflow">if</span> (m_iconIncubator) {

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>
m_iconIncubator-\>forceCompletion();

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span> }

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span>
<span class="keywordflow">if</span> (m_fullIncubator) {

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span>
m_fullIncubator-\>forceCompletion();

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span> }

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span> m_ready =
m_icon && m_full;

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span>}

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span>

</div>

<div class="line">

<span id="l00254"></span><span class="lineno">
254</span><span class="keywordtype">void</span>
ToolBarLayoutDelegate::setPosition(qreal x, qreal y)

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span>{

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span>
m_full-\>setX(x);

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span>
m_icon-\>setX(x);

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span>
m_full-\>setY(y);

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span>
m_icon-\>setY(y);

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span>}

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span>

</div>

<div class="line">

<span id="l00262"></span><span class="lineno">
262</span><span class="keywordtype">void</span>
ToolBarLayoutDelegate::setHeight(qreal height)

</div>

<div class="line">

<span id="l00263"></span><span class="lineno"> 263</span>{

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span>
m_full-\>setHeight(height);

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span>
m_icon-\>setHeight(height);

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span>}

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span>

</div>

<div class="line">

<span id="l00268"></span><span class="lineno">
268</span><span class="keywordtype">void</span>
ToolBarLayoutDelegate::resetHeight()

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span>{

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span>
m_full-\>resetHeight();

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span>
m_icon-\>resetHeight();

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span>}

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span>

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span>qreal
ToolBarLayoutDelegate::width()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00275"></span><span class="lineno">
275</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span>
<span class="keywordflow">if</span> (m_iconVisible) {

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span>
<span class="keywordflow">return</span> m_icon-\>width();

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span> }

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span>
<span class="keywordflow">return</span> m_full-\>width();

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span>}

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span>

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span>qreal
ToolBarLayoutDelegate::height()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00283"></span><span class="lineno">
283</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span>
<span class="keywordflow">if</span> (m_iconVisible) {

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span>
<span class="keywordflow">return</span> m_icon-\>height();

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span> }

</div>

<div class="line">

<span id="l00287"></span><span class="lineno"> 287</span>
<span class="keywordflow">return</span> m_full-\>height();

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span>}

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> 289</span>

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span>qreal
ToolBarLayoutDelegate::implicitWidth()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00291"></span><span class="lineno">
291</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00292"></span><span class="lineno"> 292</span>
<span class="keywordflow">if</span> (m_iconVisible) {

</div>

<div class="line">

<span id="l00293"></span><span class="lineno"> 293</span>
<span class="keywordflow">return</span> m_icon-\>implicitWidth();

</div>

<div class="line">

<span id="l00294"></span><span class="lineno"> 294</span> }

</div>

<div class="line">

<span id="l00295"></span><span class="lineno"> 295</span>
<span class="keywordflow">return</span> m_full-\>implicitWidth();

</div>

<div class="line">

<span id="l00296"></span><span class="lineno"> 296</span>}

</div>

<div class="line">

<span id="l00297"></span><span class="lineno"> 297</span>

</div>

<div class="line">

<span id="l00298"></span><span class="lineno"> 298</span>qreal
ToolBarLayoutDelegate::implicitHeight()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00299"></span><span class="lineno">
299</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00300"></span><span class="lineno"> 300</span>
<span class="keywordflow">if</span> (m_iconVisible) {

</div>

<div class="line">

<span id="l00301"></span><span class="lineno"> 301</span>
<span class="keywordflow">return</span> m_icon-\>implicitHeight();

</div>

<div class="line">

<span id="l00302"></span><span class="lineno"> 302</span> }

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> 303</span>
<span class="keywordflow">return</span> m_full-\>implicitHeight();

</div>

<div class="line">

<span id="l00304"></span><span class="lineno"> 304</span>}

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span>

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span>qreal
ToolBarLayoutDelegate::maxHeight()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00307"></span><span class="lineno">
307</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00308"></span><span class="lineno"> 308</span>
<span class="keywordflow">return</span>
std::max(m_full-\>implicitHeight(), m_icon-\>implicitHeight());

</div>

<div class="line">

<span id="l00309"></span><span class="lineno"> 309</span>}

</div>

<div class="line">

<span id="l00310"></span><span class="lineno"> 310</span>

</div>

<div class="line">

<span id="l00311"></span><span class="lineno"> 311</span>qreal
ToolBarLayoutDelegate::iconWidth()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00312"></span><span class="lineno">
312</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00313"></span><span class="lineno"> 313</span>
<span class="keywordflow">return</span> m_icon-\>width();

</div>

<div class="line">

<span id="l00314"></span><span class="lineno"> 314</span>}

</div>

<div class="line">

<span id="l00315"></span><span class="lineno"> 315</span>

</div>

<div class="line">

<span id="l00316"></span><span class="lineno"> 316</span>qreal
ToolBarLayoutDelegate::fullWidth()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00317"></span><span class="lineno">
317</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00318"></span><span class="lineno"> 318</span>
<span class="keywordflow">return</span> m_full-\>width();

</div>

<div class="line">

<span id="l00319"></span><span class="lineno"> 319</span>}

</div>

<div class="line">

<span id="l00320"></span><span class="lineno"> 320</span>

</div>

<div class="line">

<span id="l00321"></span><span class="lineno">
321</span><span class="keywordtype">void</span>
ToolBarLayoutDelegate::actionVisibleChanged()

</div>

<div class="line">

<span id="l00322"></span><span class="lineno"> 322</span>{

</div>

<div class="line">

<span id="l00323"></span><span class="lineno"> 323</span>
m_actionVisible =
m_action-\>property(<span class="stringliteral">"visible"</span>).toBool();

</div>

<div class="line">

<span id="l00324"></span><span class="lineno"> 324</span>
m_parent-\>relayout();

</div>

<div class="line">

<span id="l00325"></span><span class="lineno"> 325</span>}

</div>

<div class="line">

<span id="l00326"></span><span class="lineno"> 326</span>

</div>

<div class="line">

<span id="l00327"></span><span class="lineno">
327</span><span class="keywordtype">void</span>
ToolBarLayoutDelegate::displayHintChanged()

</div>

<div class="line">

<span id="l00328"></span><span class="lineno"> 328</span>{

</div>

<div class="line">

<span id="l00329"></span><span class="lineno"> 329</span> m_displayHint
=
DisplayHint::DisplayHints{m_action-\>property(<span class="stringliteral">"displayHint"</span>).toInt()};

</div>

<div class="line">

<span id="l00330"></span><span class="lineno"> 330</span>
m_parent-\>relayout();

</div>

<div class="line">

<span id="l00331"></span><span class="lineno"> 331</span>}

</div>

<div class="line">

<span id="l00332"></span><span class="lineno"> 332</span>

</div>

<div class="line">

<span id="l00333"></span><span class="lineno">
333</span><span class="keywordtype">void</span>
ToolBarLayoutDelegate::cleanupIncubators()

</div>

<div class="line">

<span id="l00334"></span><span class="lineno"> 334</span>{

</div>

<div class="line">

<span id="l00335"></span><span class="lineno"> 335</span>
<span class="keywordflow">if</span> (m_fullIncubator &&
m_fullIncubator-\>isFinished()) {

</div>

<div class="line">

<span id="l00336"></span><span class="lineno"> 336</span>
<span class="keyword">delete</span> m_fullIncubator;

</div>

<div class="line">

<span id="l00337"></span><span class="lineno"> 337</span>
m_fullIncubator = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00338"></span><span class="lineno"> 338</span> }

</div>

<div class="line">

<span id="l00339"></span><span class="lineno"> 339</span>

</div>

<div class="line">

<span id="l00340"></span><span class="lineno"> 340</span>
<span class="keywordflow">if</span> (m_iconIncubator &&
m_iconIncubator-\>isFinished()) {

</div>

<div class="line">

<span id="l00341"></span><span class="lineno"> 341</span>
<span class="keyword">delete</span> m_iconIncubator;

</div>

<div class="line">

<span id="l00342"></span><span class="lineno"> 342</span>
m_iconIncubator = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00343"></span><span class="lineno"> 343</span> }

</div>

<div class="line">

<span id="l00344"></span><span class="lineno"> 344</span>}

</div>

<div class="line">

<span id="l00345"></span><span class="lineno"> 345</span>

</div>

<div class="line">

<span id="l00346"></span><span class="lineno">
346</span><span class="keywordtype">void</span>
ToolBarLayoutDelegate::triggerRelayout()

</div>

<div class="line">

<span id="l00347"></span><span class="lineno"> 347</span>{

</div>

<div class="line">

<span id="l00348"></span><span class="lineno"> 348</span>
m_parent-\>relayout();

</div>

<div class="line">

<span id="l00349"></span><span class="lineno"> 349</span>}

</div>

<div class="line">

<span id="l00350"></span><span class="lineno"> 350</span>

</div>

<div class="line">

<span id="l00351"></span><span class="lineno">
351</span><span class="preprocessor">\#include
"moc_toolbarlayoutdelegate.cpp"</span>

</div>

<div id="aclassDisplayHint_html_a4666e851b1e12b9a15ca16cb5ec8e6e4"
class="ttc">

<div class="ttname">

[DisplayHint::isDisplayHintSet](classDisplayHint.html#a4666e851b1e12b9a15ca16cb5ec8e6e4)

</div>

<div class="ttdeci">

static bool isDisplayHintSet(DisplayHints values, Hint hint)

</div>

<div class="ttdef">

**Definition** [displayhint.cpp:32](displayhint_8cpp_source.html#l00032)

</div>

</div>

<div id="aclassToolBarLayout_html" class="ttc">

<div class="ttname">

[ToolBarLayout](classToolBarLayout.html)

</div>

<div class="ttdoc">

An item that creates delegates for actions and lays them out in a row.

</div>

<div class="ttdef">

**Definition** [toolbarlayout.h:47](toolbarlayout_8h_source.html#l00046)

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
