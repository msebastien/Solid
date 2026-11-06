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

columnview.cpp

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
7</span><span class="preprocessor">\#include "columnview.h"</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#include "columnview_p.h"</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include "loggingcategory.h"</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include
\<QAbstractItemModel\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include \<QGuiApplication\></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="preprocessor">\#include \<QJsonDocument\></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="preprocessor">\#include \<QJsonObject\></span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="preprocessor">\#include \<QJsonParseError\></span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="preprocessor">\#include
\<QPropertyAnimation\></span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="preprocessor">\#include \<QQmlComponent\></span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="preprocessor">\#include \<QQmlContext\></span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="preprocessor">\#include \<QQmlEngine\></span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="preprocessor">\#include \<QStyleHints\></span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="preprocessor">\#include \<algorithm\></span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="preprocessor">\#include \<qnamespace.h\></span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="preprocessor">\#include
\<qpropertyanimation.h\></span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="preprocessor">\#include "platform/units.h"</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="keyword">class </span>QmlComponentsPoolSingleton

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>{

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>
QmlComponentsPoolSingleton()

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> {

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> }

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>
<span class="keyword">static</span> QmlComponentsPool
\*instance(QQmlEngine \*engine);

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="keyword">private</span>:

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>
QHash\<QQmlEngine \*, QmlComponentsPool \*\> m_instances;

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>};

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span>Q_GLOBAL_STATIC(QmlComponentsPoolSingleton,
privateQmlComponentsPoolSelf)

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span>QmlComponentsPool
\*QmlComponentsPoolSingleton::instance(QQmlEngine \*engine)

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>{

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>
Q_ASSERT(engine);

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
<span class="keyword">auto</span> componentPool =
privateQmlComponentsPoolSelf-\>m_instances.value(engine);

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>
<span class="keywordflow">if</span> (componentPool) {

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
<span class="keywordflow">return</span> componentPool;

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> }

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span> componentPool =
<span class="keyword">new</span> QmlComponentsPool(engine);

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
<span class="keyword">const</span> <span class="keyword">auto</span>
removePool = \[engine\]() {

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>
<span class="comment">// NB: do not dereference engine. it may be
dangling already!</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>
<span class="keywordflow">if</span> (privateQmlComponentsPoolSelf) {

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
privateQmlComponentsPoolSelf-\>m_instances.remove(engine);

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> }

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span> };

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>
QObject::connect(engine, &QObject::destroyed, engine, removePool);

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
QObject::connect(componentPool, &QObject::destroyed, componentPool,
removePool);

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>
privateQmlComponentsPoolSelf-\>m_instances\[engine\] = componentPool;

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
<span class="keywordflow">return</span> componentPool;

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>}

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span>QmlComponentsPool::QmlComponentsPool(QQmlEngine \*engine)

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> :
QObject(engine)

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> ,
m_separatorComponent(engine)

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>{

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>
m_separatorComponent.loadFromModule(<span class="stringliteral">"org.kde.kirigami.layouts.private"</span>,
<span class="stringliteral">"ColumnViewSeparator"</span>);

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>
<span class="keywordflow">if</span> (m_separatorComponent.isError()) {

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>
qCFatal(KirigamiLayoutsLog) \<\< m_separatorComponent.errors();

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> }

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> m_units =
engine-\>singletonInstance\<<a href="classKirigami_1_1Platform_1_1Units.html"
class="code hl_class">Kirigami::Platform::Units</a>
\*\>(<span class="stringliteral">"org.kde.kirigami.platform"</span>,
<span class="stringliteral">"Units"</span>);

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>
Q_ASSERT(m_units);

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>
connect(m_units, &Kirigami::Platform::Units::gridUnitChanged,
<span class="keyword">this</span>, &QmlComponentsPool::gridUnitChanged);

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>
connect(m_units, &Kirigami::Platform::Units::longDurationChanged,
<span class="keyword">this</span>,
&QmlComponentsPool::longDurationChanged);

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>}

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span>QmlComponentsPool::~QmlComponentsPool()

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>{

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>}

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment">/////////</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span>ColumnViewAttached::ColumnViewAttached(QObject \*parent)

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span> :
QObject(parent)

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>{

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>}

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span>ColumnViewAttached::~ColumnViewAttached()

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>{

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>}

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="keywordtype">void</span>
ColumnViewAttached::setIndex(<span class="keywordtype">int</span> index)

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>{

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>
<span class="keywordflow">if</span> (!m_customFillWidth && m_view) {

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>
<span class="keyword">const</span> <span class="keywordtype">bool</span>
oldFillWidth = m_fillWidth;

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> m_fillWidth =
index == m_view-\>count() - 1;

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>
<span class="keywordflow">if</span> (oldFillWidth != m_fillWidth) {

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span> Q_EMIT
fillWidthChanged();

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span> }

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span> }

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
<span class="keywordflow">if</span> (index == m_index) {

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span> }

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span> m_index =
index;

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span> Q_EMIT
indexChanged();

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>}

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="keywordtype">int</span>
ColumnViewAttached::index()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>
<span class="keywordflow">return</span> m_index;

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>}

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="keywordtype">void</span>
ColumnViewAttached::setFillWidth(<span class="keywordtype">bool</span>
fill)

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>{

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>
<span class="keywordflow">if</span> (m_view) {

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>
disconnect(m_view.data(), &ColumnView::countChanged,
<span class="keyword">this</span>,
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span> }

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>
m_customFillWidth = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>
<span class="keywordflow">if</span> (fill == m_fillWidth) {

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span> }

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span> m_fillWidth =
fill;

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span> Q_EMIT
fillWidthChanged();

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>
<span class="keywordflow">if</span> (m_view) {

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>
m_view-\>polish();

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span> }

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>}

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
139</span><span class="keywordtype">bool</span>
ColumnViewAttached::fillWidth()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
140</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>
<span class="keywordflow">return</span> m_fillWidth;

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>}

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>qreal
ColumnViewAttached::reservedSpace()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>
<span class="keywordflow">if</span> (m_customReservedSpace) {

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>
<span class="keywordflow">return</span> m_reservedSpace;

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (!m_view) {

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span>
<span class="keywordflow">return</span> 0.0;

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (m_view-\>columnResizeMode() ==
ColumnView::FixedColumns) {

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>
<span class="keywordflow">return</span> m_view-\>columnWidth();

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span> QQuickItem
\*prevItem = m_view-\>get(m_index - 1);

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span> QQuickItem
\*nextItem = m_view-\>get(m_index + 1);

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>
<span class="keywordflow">if</span> (prevItem) {

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>
ColumnViewAttached \*prevAttached = qobject_cast\<ColumnViewAttached
\*\>(qmlAttachedPropertiesObject\<ColumnView\>(prevItem,
<span class="keyword">true</span>));

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>
<span class="keywordflow">if</span> (!prevAttached-\>fillWidth()) {

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>
<span class="keywordflow">return</span> prevItem-\>width();

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span> }

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span> }

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>
<span class="keywordflow">if</span> (nextItem) {

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span>
ColumnViewAttached \*prevAttached = qobject_cast\<ColumnViewAttached
\*\>(qmlAttachedPropertiesObject\<ColumnView\>(nextItem,
<span class="keyword">true</span>));

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span>

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>
<span class="keywordflow">if</span> (!prevAttached-\>fillWidth()) {

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>
<span class="keywordflow">return</span> nextItem-\>width();

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span> }

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span> }

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span> }

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>
<span class="keywordflow">return</span> m_view-\>columnWidth();

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span>}

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno">
174</span><span class="keywordtype">void</span>
ColumnViewAttached::setReservedSpace(qreal space)

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span>{

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span>
<span class="keywordflow">if</span> (m_view) {

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span>
disconnect(m_view.data(), &ColumnView::columnWidthChanged,
<span class="keyword">this</span>,
&ColumnViewAttached::reservedSpaceChanged);

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span> }

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span>
m_customReservedSpace = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>
<span class="keywordflow">if</span> (qFuzzyCompare(space,
m_reservedSpace)) {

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
m_reservedSpace = space;

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span> Q_EMIT
reservedSpaceChanged();

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span>

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span>
<span class="keywordflow">if</span> (m_view) {

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span>
m_view-\>polish();

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span> }

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span>}

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span>qreal
ColumnViewAttached::minimumWidth()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00194"></span><span class="lineno">
194</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span>
<span class="keywordflow">return</span> m_minimumWidth;

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span>}

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span>

</div>

<div class="line">

<span id="l00198"></span><span class="lineno">
198</span><span class="keywordtype">void</span>
ColumnViewAttached::setMinimumWidth(qreal width)

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span>{

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>
<span class="keywordflow">if</span> (qFuzzyCompare(width,
m_minimumWidth)) {

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span> }

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span>

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span> m_minimumWidth
= width;

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span>

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span> Q_EMIT
minimumWidthChanged();

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span>

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span>
<span class="keywordflow">if</span> (m_view) {

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span>
m_view-\>polish();

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span> }

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span>}

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span>

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span>qreal
ColumnViewAttached::preferredWidth()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00214"></span><span class="lineno">
214</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span> qreal
preferred = m_preferredWidth;

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span>
<span class="comment">// Fallback to the item implicitWidth</span>

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span>
<span class="keywordflow">if</span> (preferred \< 0) {

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span> preferred =
<span class="keyword">static_cast\<</span>QQuickItem
\*<span class="keyword">\></span>(parent())-\>implicitWidth();

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span> }

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span>
<span class="keywordflow">return</span> std::max(m_minimumWidth,
std::min(m_maximumWidth, preferred));

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>}

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span>

</div>

<div class="line">

<span id="l00223"></span><span class="lineno">
223</span><span class="keywordtype">void</span>
ColumnViewAttached::setPreferredWidth(qreal width)

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span>{

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span>
<span class="keywordflow">if</span> (qFuzzyCompare(width,
m_preferredWidth)) {

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span> }

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span>

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span>
m_preferredWidth = width;

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span>

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span> Q_EMIT
preferredWidthChanged();

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span>

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span>
<span class="keywordflow">if</span> (m_view) {

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span>
m_view-\>polish();

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span> }

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span>}

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span>

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span>qreal
ColumnViewAttached::maximumWidth()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00239"></span><span class="lineno">
239</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span>
<span class="keywordflow">return</span> m_maximumWidth;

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
ColumnViewAttached::setMaximumWidth(qreal width)

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span>{

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span>
<span class="keywordflow">if</span> (qFuzzyCompare(width,
m_maximumWidth)) {

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span> }

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span>

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span> m_maximumWidth
= width;

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span>

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span> Q_EMIT
maximumWidthChanged();

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span>

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span>
<span class="keywordflow">if</span> (m_view) {

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span>
m_view-\>polish();

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span> }

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span>}

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span>

</div>

<div class="line">

<span id="l00258"></span><span class="lineno">
258</span><a href="classColumnView.html" class="code hl_class">ColumnView</a>
\*ColumnViewAttached::view()

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span>{

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span>
<span class="keywordflow">return</span> m_view;

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span>}

</div>

<div class="line">

<span id="l00262"></span><span class="lineno"> 262</span>

</div>

<div class="line">

<span id="l00263"></span><span class="lineno">
263</span><span class="keywordtype">void</span>
ColumnViewAttached::setView(<a href="classColumnView.html" class="code hl_class">ColumnView</a>
\*view)

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span>{

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span>
<span class="keywordflow">if</span> (view == m_view) {

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span> }

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span>

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span>
<span class="keywordflow">if</span> (m_view) {

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span>
disconnect(m_view.data(), <span class="keyword">nullptr</span>,
<span class="keyword">this</span>,
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span> }

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span> m_view = view;

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span>

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span>
<span class="keywordflow">if</span> (!m_customFillWidth && m_view) {

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span> m_fillWidth =
m_index == m_view-\>count() - 1;

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span>
connect(m_view.data(), &ColumnView::countChanged,
<span class="keyword">this</span>,
\[<span class="keyword">this</span>\]() {

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span> m_fillWidth =
m_index == m_view-\>count() - 1;

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span> Q_EMIT
fillWidthChanged();

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span> });

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span> }

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span>
<span class="keywordflow">if</span> (!m_customReservedSpace && m_view) {

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span>
connect(m_view.data(), &ColumnView::columnWidthChanged,
<span class="keyword">this</span>,
&ColumnViewAttached::reservedSpaceChanged);

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span> }

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span>

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span> Q_EMIT
viewChanged();

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span>}

</div>

<div class="line">

<span id="l00287"></span><span class="lineno"> 287</span>

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span>QQuickItem
\*ColumnViewAttached::originalParent()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00289"></span><span class="lineno">
289</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span>
<span class="keywordflow">return</span> m_originalParent;

</div>

<div class="line">

<span id="l00291"></span><span class="lineno"> 291</span>}

</div>

<div class="line">

<span id="l00292"></span><span class="lineno"> 292</span>

</div>

<div class="line">

<span id="l00293"></span><span class="lineno">
293</span><span class="keywordtype">void</span>
ColumnViewAttached::setOriginalParent(QQuickItem \*parent)

</div>

<div class="line">

<span id="l00294"></span><span class="lineno"> 294</span>{

</div>

<div class="line">

<span id="l00295"></span><span class="lineno"> 295</span>
m_originalParent = parent;

</div>

<div class="line">

<span id="l00296"></span><span class="lineno"> 296</span>}

</div>

<div class="line">

<span id="l00297"></span><span class="lineno"> 297</span>

</div>

<div class="line">

<span id="l00298"></span><span class="lineno">
298</span><span class="keywordtype">bool</span>
ColumnViewAttached::shouldDeleteOnRemove()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00299"></span><span class="lineno">
299</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00300"></span><span class="lineno"> 300</span>
<span class="keywordflow">return</span> m_shouldDeleteOnRemove;

</div>

<div class="line">

<span id="l00301"></span><span class="lineno"> 301</span>}

</div>

<div class="line">

<span id="l00302"></span><span class="lineno"> 302</span>

</div>

<div class="line">

<span id="l00303"></span><span class="lineno">
303</span><span class="keywordtype">void</span>
ColumnViewAttached::setShouldDeleteOnRemove(<span class="keywordtype">bool</span>
del)

</div>

<div class="line">

<span id="l00304"></span><span class="lineno"> 304</span>{

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span>
m_shouldDeleteOnRemove = del;

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span>}

</div>

<div class="line">

<span id="l00307"></span><span class="lineno"> 307</span>

</div>

<div class="line">

<span id="l00308"></span><span class="lineno">
308</span><span class="keywordtype">bool</span>
ColumnViewAttached::preventStealing()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00309"></span><span class="lineno">
309</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00310"></span><span class="lineno"> 310</span>
<span class="keywordflow">return</span> m_preventStealing;

</div>

<div class="line">

<span id="l00311"></span><span class="lineno"> 311</span>}

</div>

<div class="line">

<span id="l00312"></span><span class="lineno"> 312</span>

</div>

<div class="line">

<span id="l00313"></span><span class="lineno">
313</span><span class="keywordtype">void</span>
ColumnViewAttached::setPreventStealing(<span class="keywordtype">bool</span>
prevent)

</div>

<div class="line">

<span id="l00314"></span><span class="lineno"> 314</span>{

</div>

<div class="line">

<span id="l00315"></span><span class="lineno"> 315</span>
<span class="keywordflow">if</span> (prevent == m_preventStealing) {

</div>

<div class="line">

<span id="l00316"></span><span class="lineno"> 316</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00317"></span><span class="lineno"> 317</span> }

</div>

<div class="line">

<span id="l00318"></span><span class="lineno"> 318</span>

</div>

<div class="line">

<span id="l00319"></span><span class="lineno"> 319</span>
m_preventStealing = prevent;

</div>

<div class="line">

<span id="l00320"></span><span class="lineno"> 320</span> Q_EMIT
preventStealingChanged();

</div>

<div class="line">

<span id="l00321"></span><span class="lineno"> 321</span>}

</div>

<div class="line">

<span id="l00322"></span><span class="lineno"> 322</span>

</div>

<div class="line">

<span id="l00323"></span><span class="lineno">
323</span><span class="keywordtype">bool</span>
ColumnViewAttached::isPinned()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00324"></span><span class="lineno">
324</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00325"></span><span class="lineno"> 325</span>
<span class="keywordflow">return</span> m_pinned;

</div>

<div class="line">

<span id="l00326"></span><span class="lineno"> 326</span>}

</div>

<div class="line">

<span id="l00327"></span><span class="lineno"> 327</span>

</div>

<div class="line">

<span id="l00328"></span><span class="lineno">
328</span><span class="keywordtype">void</span>
ColumnViewAttached::setPinned(<span class="keywordtype">bool</span>
pinned)

</div>

<div class="line">

<span id="l00329"></span><span class="lineno"> 329</span>{

</div>

<div class="line">

<span id="l00330"></span><span class="lineno"> 330</span>
<span class="keywordflow">if</span> (pinned == m_pinned) {

</div>

<div class="line">

<span id="l00331"></span><span class="lineno"> 331</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00332"></span><span class="lineno"> 332</span> }

</div>

<div class="line">

<span id="l00333"></span><span class="lineno"> 333</span>

</div>

<div class="line">

<span id="l00334"></span><span class="lineno"> 334</span> m_pinned =
pinned;

</div>

<div class="line">

<span id="l00335"></span><span class="lineno"> 335</span>

</div>

<div class="line">

<span id="l00336"></span><span class="lineno"> 336</span> Q_EMIT
pinnedChanged();

</div>

<div class="line">

<span id="l00337"></span><span class="lineno"> 337</span>

</div>

<div class="line">

<span id="l00338"></span><span class="lineno"> 338</span>
<span class="keywordflow">if</span> (m_view) {

</div>

<div class="line">

<span id="l00339"></span><span class="lineno"> 339</span>
m_view-\>polish();

</div>

<div class="line">

<span id="l00340"></span><span class="lineno"> 340</span> }

</div>

<div class="line">

<span id="l00341"></span><span class="lineno"> 341</span>}

</div>

<div class="line">

<span id="l00342"></span><span class="lineno"> 342</span>

</div>

<div class="line">

<span id="l00343"></span><span class="lineno">
343</span><span class="keywordtype">bool</span>
ColumnViewAttached::inViewport()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00344"></span><span class="lineno">
344</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00345"></span><span class="lineno"> 345</span>
<span class="keywordflow">return</span> m_inViewport;

</div>

<div class="line">

<span id="l00346"></span><span class="lineno"> 346</span>}

</div>

<div class="line">

<span id="l00347"></span><span class="lineno"> 347</span>

</div>

<div class="line">

<span id="l00348"></span><span class="lineno">
348</span><span class="keywordtype">void</span>
ColumnViewAttached::setInViewport(<span class="keywordtype">bool</span>
inViewport)

</div>

<div class="line">

<span id="l00349"></span><span class="lineno"> 349</span>{

</div>

<div class="line">

<span id="l00350"></span><span class="lineno"> 350</span>
<span class="keywordflow">if</span> (m_inViewport == inViewport) {

</div>

<div class="line">

<span id="l00351"></span><span class="lineno"> 351</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00352"></span><span class="lineno"> 352</span> }

</div>

<div class="line">

<span id="l00353"></span><span class="lineno"> 353</span>

</div>

<div class="line">

<span id="l00354"></span><span class="lineno"> 354</span> m_inViewport =
inViewport;

</div>

<div class="line">

<span id="l00355"></span><span class="lineno"> 355</span>

</div>

<div class="line">

<span id="l00356"></span><span class="lineno"> 356</span> Q_EMIT
inViewportChanged();

</div>

<div class="line">

<span id="l00357"></span><span class="lineno"> 357</span>}

</div>

<div class="line">

<span id="l00358"></span><span class="lineno"> 358</span>

</div>

<div class="line">

<span id="l00359"></span><span class="lineno">
359</span><span class="keywordtype">bool</span>
ColumnViewAttached::interactiveResizeEnabled()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00360"></span><span class="lineno">
360</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00361"></span><span class="lineno"> 361</span>
<span class="keywordflow">return</span> m_interactiveResizeEnabled;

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
ColumnViewAttached::setInteractiveResizeEnabled(<span class="keywordtype">bool</span>
interactive)

</div>

<div class="line">

<span id="l00365"></span><span class="lineno"> 365</span>{

</div>

<div class="line">

<span id="l00366"></span><span class="lineno"> 366</span>
<span class="keywordflow">if</span> (interactive ==
m_interactiveResizeEnabled) {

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

</div>

<div class="line">

<span id="l00370"></span><span class="lineno"> 370</span>
m_interactiveResizeEnabled = interactive;

</div>

<div class="line">

<span id="l00371"></span><span class="lineno"> 371</span>

</div>

<div class="line">

<span id="l00372"></span><span class="lineno"> 372</span> Q_EMIT
interactiveResizeEnabledChanged();

</div>

<div class="line">

<span id="l00373"></span><span class="lineno"> 373</span>}

</div>

<div class="line">

<span id="l00374"></span><span class="lineno"> 374</span>

</div>

<div class="line">

<span id="l00375"></span><span class="lineno">
375</span><span class="keywordtype">bool</span>
ColumnViewAttached::interactiveResizing()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00376"></span><span class="lineno">
376</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00377"></span><span class="lineno"> 377</span>
<span class="keywordflow">return</span> m_interactiveResizing;

</div>

<div class="line">

<span id="l00378"></span><span class="lineno"> 378</span>}

</div>

<div class="line">

<span id="l00379"></span><span class="lineno"> 379</span>

</div>

<div class="line">

<span id="l00380"></span><span class="lineno">
380</span><span class="keywordtype">void</span>
ColumnViewAttached::setInteractiveResizing(<span class="keywordtype">bool</span>
interactive)

</div>

<div class="line">

<span id="l00381"></span><span class="lineno"> 381</span>{

</div>

<div class="line">

<span id="l00382"></span><span class="lineno"> 382</span>
<span class="keywordflow">if</span> (interactive ==
m_interactiveResizing) {

</div>

<div class="line">

<span id="l00383"></span><span class="lineno"> 383</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00384"></span><span class="lineno"> 384</span> }

</div>

<div class="line">

<span id="l00385"></span><span class="lineno"> 385</span>

</div>

<div class="line">

<span id="l00386"></span><span class="lineno"> 386</span>
m_interactiveResizing = interactive;

</div>

<div class="line">

<span id="l00387"></span><span class="lineno"> 387</span>

</div>

<div class="line">

<span id="l00388"></span><span class="lineno"> 388</span> Q_EMIT
interactiveResizingChanged();

</div>

<div class="line">

<span id="l00389"></span><span class="lineno"> 389</span>
<span class="keywordflow">if</span> (!m_interactiveResizing && m_view) {

</div>

<div class="line">

<span id="l00390"></span><span class="lineno"> 390</span> Q_EMIT
m_view-\>savedStateChanged();

</div>

<div class="line">

<span id="l00391"></span><span class="lineno"> 391</span> }

</div>

<div class="line">

<span id="l00392"></span><span class="lineno"> 392</span>}

</div>

<div class="line">

<span id="l00393"></span><span class="lineno"> 393</span>

</div>

<div class="line">

<span id="l00394"></span><span class="lineno"> 394</span>QQuickItem
\*ColumnViewAttached::globalHeader()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00395"></span><span class="lineno">
395</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00396"></span><span class="lineno"> 396</span>
<span class="keywordflow">return</span> m_globalHeader;

</div>

<div class="line">

<span id="l00397"></span><span class="lineno"> 397</span>}

</div>

<div class="line">

<span id="l00398"></span><span class="lineno"> 398</span>

</div>

<div class="line">

<span id="l00399"></span><span class="lineno">
399</span><span class="keywordtype">void</span>
ColumnViewAttached::setGlobalHeader(QQuickItem \*header)

</div>

<div class="line">

<span id="l00400"></span><span class="lineno"> 400</span>{

</div>

<div class="line">

<span id="l00401"></span><span class="lineno"> 401</span>
<span class="keywordflow">if</span> (header == m_globalHeader) {

</div>

<div class="line">

<span id="l00402"></span><span class="lineno"> 402</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00403"></span><span class="lineno"> 403</span> }

</div>

<div class="line">

<span id="l00404"></span><span class="lineno"> 404</span>

</div>

<div class="line">

<span id="l00405"></span><span class="lineno"> 405</span> QQuickItem
\*oldHeader = m_globalHeader;

</div>

<div class="line">

<span id="l00406"></span><span class="lineno"> 406</span>
<span class="keywordflow">if</span> (m_globalHeader) {

</div>

<div class="line">

<span id="l00407"></span><span class="lineno"> 407</span>
disconnect(m_globalHeader, <span class="keyword">nullptr</span>,
<span class="keyword">this</span>,
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00408"></span><span class="lineno"> 408</span> }

</div>

<div class="line">

<span id="l00409"></span><span class="lineno"> 409</span>

</div>

<div class="line">

<span id="l00410"></span><span class="lineno"> 410</span> m_globalHeader
= header;

</div>

<div class="line">

<span id="l00411"></span><span class="lineno"> 411</span>

</div>

<div class="line">

<span id="l00412"></span><span class="lineno"> 412</span>
connect(header, &QObject::destroyed, <span class="keyword">this</span>,
\[<span class="keyword">this</span>, header\]() {

</div>

<div class="line">

<span id="l00413"></span><span class="lineno"> 413</span>
globalHeaderChanged(header, <span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00414"></span><span class="lineno"> 414</span> });

</div>

<div class="line">

<span id="l00415"></span><span class="lineno"> 415</span>

</div>

<div class="line">

<span id="l00416"></span><span class="lineno"> 416</span> Q_EMIT
globalHeaderChanged(oldHeader, header);

</div>

<div class="line">

<span id="l00417"></span><span class="lineno"> 417</span>}

</div>

<div class="line">

<span id="l00418"></span><span class="lineno"> 418</span>

</div>

<div class="line">

<span id="l00419"></span><span class="lineno"> 419</span>QQuickItem
\*ColumnViewAttached::globalFooter()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00420"></span><span class="lineno">
420</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00421"></span><span class="lineno"> 421</span>
<span class="keywordflow">return</span> m_globalFooter;

</div>

<div class="line">

<span id="l00422"></span><span class="lineno"> 422</span>}

</div>

<div class="line">

<span id="l00423"></span><span class="lineno"> 423</span>

</div>

<div class="line">

<span id="l00424"></span><span class="lineno">
424</span><span class="keywordtype">void</span>
ColumnViewAttached::setGlobalFooter(QQuickItem \*footer)

</div>

<div class="line">

<span id="l00425"></span><span class="lineno"> 425</span>{

</div>

<div class="line">

<span id="l00426"></span><span class="lineno"> 426</span>
<span class="keywordflow">if</span> (footer == m_globalFooter) {

</div>

<div class="line">

<span id="l00427"></span><span class="lineno"> 427</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00428"></span><span class="lineno"> 428</span> }

</div>

<div class="line">

<span id="l00429"></span><span class="lineno"> 429</span>

</div>

<div class="line">

<span id="l00430"></span><span class="lineno"> 430</span> QQuickItem
\*oldFooter = m_globalFooter;

</div>

<div class="line">

<span id="l00431"></span><span class="lineno"> 431</span>
<span class="keywordflow">if</span> (m_globalFooter) {

</div>

<div class="line">

<span id="l00432"></span><span class="lineno"> 432</span>
disconnect(m_globalFooter, <span class="keyword">nullptr</span>,
<span class="keyword">this</span>,
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00433"></span><span class="lineno"> 433</span> }

</div>

<div class="line">

<span id="l00434"></span><span class="lineno"> 434</span>

</div>

<div class="line">

<span id="l00435"></span><span class="lineno"> 435</span> m_globalFooter
= footer;

</div>

<div class="line">

<span id="l00436"></span><span class="lineno"> 436</span>

</div>

<div class="line">

<span id="l00437"></span><span class="lineno"> 437</span>
connect(footer, &QObject::destroyed, <span class="keyword">this</span>,
\[<span class="keyword">this</span>, footer\]() {

</div>

<div class="line">

<span id="l00438"></span><span class="lineno"> 438</span>
globalFooterChanged(footer, <span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00439"></span><span class="lineno"> 439</span> });

</div>

<div class="line">

<span id="l00440"></span><span class="lineno"> 440</span>

</div>

<div class="line">

<span id="l00441"></span><span class="lineno"> 441</span> Q_EMIT
globalFooterChanged(oldFooter, footer);

</div>

<div class="line">

<span id="l00442"></span><span class="lineno"> 442</span>}

</div>

<div class="line">

<span id="l00443"></span><span class="lineno">
443</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00444"></span><span class="lineno">
444</span><span class="comment">/////////</span>

</div>

<div class="line">

<span id="l00445"></span><span class="lineno"> 445</span>

</div>

<div class="line">

<span id="l00446"></span><span class="lineno">
446</span>ContentItem::ContentItem(<a href="classColumnView.html" class="code hl_class">ColumnView</a>
\*parent)

</div>

<div class="line">

<span id="l00447"></span><span class="lineno"> 447</span> :
QQuickItem(parent)

</div>

<div class="line">

<span id="l00448"></span><span class="lineno"> 448</span> ,
m_view(parent)

</div>

<div class="line">

<span id="l00449"></span><span class="lineno"> 449</span>{

</div>

<div class="line">

<span id="l00450"></span><span class="lineno"> 450</span>
m_globalHeaderParent = <span class="keyword">new</span>
QQuickItem(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00451"></span><span class="lineno"> 451</span>
<span class="comment">// Move above the pages</span>

</div>

<div class="line">

<span id="l00452"></span><span class="lineno"> 452</span>
m_globalHeaderParent-\>setZ(1);

</div>

<div class="line">

<span id="l00453"></span><span class="lineno"> 453</span>
m_globalFooterParent = <span class="keyword">new</span>
QQuickItem(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00454"></span><span class="lineno"> 454</span>
m_globalFooterParent-\>setZ(1);

</div>

<div class="line">

<span id="l00455"></span><span class="lineno"> 455</span>

</div>

<div class="line">

<span id="l00456"></span><span class="lineno"> 456</span>
setFlags(flags() \| ItemIsFocusScope);

</div>

<div class="line">

<span id="l00457"></span><span class="lineno"> 457</span> m_slideAnim =
<span class="keyword">new</span>
QPropertyAnimation(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00458"></span><span class="lineno"> 458</span>
m_slideAnim-\>setTargetObject(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00459"></span><span class="lineno"> 459</span>
m_slideAnim-\>setPropertyName(<span class="stringliteral">"x"</span>);

</div>

<div class="line">

<span id="l00460"></span><span class="lineno"> 460</span>
<span class="comment">// NOTE: the duration will be taken from kirigami
units upon classBegin</span>

</div>

<div class="line">

<span id="l00461"></span><span class="lineno"> 461</span>
m_slideAnim-\>setDuration(0);

</div>

<div class="line">

<span id="l00462"></span><span class="lineno"> 462</span>
m_slideAnim-\>setEasingCurve(QEasingCurve(QEasingCurve::OutExpo));

</div>

<div class="line">

<span id="l00463"></span><span class="lineno"> 463</span>
connect(m_slideAnim, &QPropertyAnimation::finished,
<span class="keyword">this</span>, &ContentItem::finishAnimation);

</div>

<div class="line">

<span id="l00464"></span><span class="lineno"> 464</span>

</div>

<div class="line">

<span id="l00465"></span><span class="lineno"> 465</span>
m_creationInProgress = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00466"></span><span class="lineno"> 466</span>}

</div>

<div class="line">

<span id="l00467"></span><span class="lineno"> 467</span>

</div>

<div class="line">

<span id="l00468"></span><span class="lineno">
468</span>ContentItem::~ContentItem()

</div>

<div class="line">

<span id="l00469"></span><span class="lineno"> 469</span>{

</div>

<div class="line">

<span id="l00470"></span><span class="lineno"> 470</span>}

</div>

<div class="line">

<span id="l00471"></span><span class="lineno"> 471</span>

</div>

<div class="line">

<span id="l00472"></span><span class="lineno">
472</span><span class="keywordtype">void</span>
ContentItem::finishAnimation()

</div>

<div class="line">

<span id="l00473"></span><span class="lineno"> 473</span>{

</div>

<div class="line">

<span id="l00474"></span><span class="lineno"> 474</span>
<span class="keywordflow">while</span> (!m_disappearingItems.isEmpty())
{

</div>

<div class="line">

<span id="l00475"></span><span class="lineno"> 475</span>
m_view-\>removeItem(m_disappearingItems.first());

</div>

<div class="line">

<span id="l00476"></span><span class="lineno"> 476</span> }

</div>

<div class="line">

<span id="l00477"></span><span class="lineno"> 477</span>
<span class="keywordflow">if</span> (!m_view-\>currentItem()) {

</div>

<div class="line">

<span id="l00478"></span><span class="lineno"> 478</span>
m_view-\>setCurrentIndex(m_items.indexOf(m_viewAnchorItem));

</div>

<div class="line">

<span id="l00479"></span><span class="lineno"> 479</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00480"></span><span class="lineno"> 480</span> QRectF mapped
= m_view-\>currentItem()-\>mapRectToItem(m_view, QRectF(QPointF(0, 0),
m_view-\>currentItem()-\>size()));

</div>

<div class="line">

<span id="l00481"></span><span class="lineno"> 481</span>
<span class="keywordflow">if</span> (!QRectF(QPointF(0, 0),
m_view-\>size()).intersects(mapped)) {

</div>

<div class="line">

<span id="l00482"></span><span class="lineno"> 482</span>
m_view-\>setCurrentIndex(m_items.indexOf(m_viewAnchorItem));

</div>

<div class="line">

<span id="l00483"></span><span class="lineno"> 483</span> }

</div>

<div class="line">

<span id="l00484"></span><span class="lineno"> 484</span> }

</div>

<div class="line">

<span id="l00485"></span><span class="lineno"> 485</span>}

</div>

<div class="line">

<span id="l00486"></span><span class="lineno"> 486</span>

</div>

<div class="line">

<span id="l00487"></span><span class="lineno">
487</span><span class="keywordtype">void</span>
ContentItem::setBoundedX(qreal x)

</div>

<div class="line">

<span id="l00488"></span><span class="lineno"> 488</span>{

</div>

<div class="line">

<span id="l00489"></span><span class="lineno"> 489</span>
<span class="keywordflow">if</span> (!parentItem()) {

</div>

<div class="line">

<span id="l00490"></span><span class="lineno"> 490</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00491"></span><span class="lineno"> 491</span> }

</div>

<div class="line">

<span id="l00492"></span><span class="lineno"> 492</span>
m_slideAnim-\>stop();

</div>

<div class="line">

<span id="l00493"></span><span class="lineno"> 493</span>
setX(qRound(qBound(qMin(0.0, -width() + parentItem()-\>width()), x,
0.0)));

</div>

<div class="line">

<span id="l00494"></span><span class="lineno"> 494</span>}

</div>

<div class="line">

<span id="l00495"></span><span class="lineno"> 495</span>

</div>

<div class="line">

<span id="l00496"></span><span class="lineno">
496</span><span class="keywordtype">void</span>
ContentItem::animateX(qreal newX)

</div>

<div class="line">

<span id="l00497"></span><span class="lineno"> 497</span>{

</div>

<div class="line">

<span id="l00498"></span><span class="lineno"> 498</span>
<span class="keywordflow">if</span> (!parentItem()) {

</div>

<div class="line">

<span id="l00499"></span><span class="lineno"> 499</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00500"></span><span class="lineno"> 500</span> }

</div>

<div class="line">

<span id="l00501"></span><span class="lineno"> 501</span>

</div>

<div class="line">

<span id="l00502"></span><span class="lineno"> 502</span>
<span class="keyword">const</span> qreal to = qRound(qBound(qMin(0.0,
-width() + parentItem()-\>width()), newX, 0.0));

</div>

<div class="line">

<span id="l00503"></span><span class="lineno"> 503</span>

</div>

<div class="line">

<span id="l00504"></span><span class="lineno"> 504</span>
m_slideAnim-\>stop();

</div>

<div class="line">

<span id="l00505"></span><span class="lineno"> 505</span>
<span class="keywordflow">if</span> (qFuzzyCompare(x(), to)) {

</div>

<div class="line">

<span id="l00506"></span><span class="lineno"> 506</span>
finishAnimation();

</div>

<div class="line">

<span id="l00507"></span><span class="lineno"> 507</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00508"></span><span class="lineno"> 508</span> }

</div>

<div class="line">

<span id="l00509"></span><span class="lineno"> 509</span>
m_slideAnim-\>setStartValue(x());

</div>

<div class="line">

<span id="l00510"></span><span class="lineno"> 510</span>
m_slideAnim-\>setEndValue(to);

</div>

<div class="line">

<span id="l00511"></span><span class="lineno"> 511</span>
m_slideAnim-\>start();

</div>

<div class="line">

<span id="l00512"></span><span class="lineno"> 512</span>}

</div>

<div class="line">

<span id="l00513"></span><span class="lineno"> 513</span>

</div>

<div class="line">

<span id="l00514"></span><span class="lineno">
514</span><span class="keywordtype">void</span>
ContentItem::snapToItem()

</div>

<div class="line">

<span id="l00515"></span><span class="lineno"> 515</span>{

</div>

<div class="line">

<span id="l00516"></span><span class="lineno"> 516</span> QQuickItem
\*firstItem = childAt(viewportLeft(), height() / 2);

</div>

<div class="line">

<span id="l00517"></span><span class="lineno"> 517</span>
<span class="keywordflow">if</span> (!firstItem) {

</div>

<div class="line">

<span id="l00518"></span><span class="lineno"> 518</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00519"></span><span class="lineno"> 519</span> }

</div>

<div class="line">

<span id="l00520"></span><span class="lineno"> 520</span> QQuickItem
\*nextItem = childAt(firstItem-\>x() + firstItem-\>width() + 1, height()
/ 2);

</div>

<div class="line">

<span id="l00521"></span><span class="lineno"> 521</span>

</div>

<div class="line">

<span id="l00522"></span><span class="lineno"> 522</span>
<span class="comment">// need to make the last item visible?</span>

</div>

<div class="line">

<span id="l00523"></span><span class="lineno"> 523</span>
<span class="keywordflow">if</span> (nextItem &&
<span class="comment">//</span>

</div>

<div class="line">

<span id="l00524"></span><span class="lineno"> 524</span>
((m_view-\>dragging() && m_lastDragDelta \< 0)
<span class="comment">//</span>

</div>

<div class="line">

<span id="l00525"></span><span class="lineno"> 525</span> \|\|
(!m_view-\>dragging() <span class="comment">//</span>

</div>

<div class="line">

<span id="l00526"></span><span class="lineno"> 526</span> && (width() -
viewportRight()) \< (viewportLeft() - firstItem-\>x())))) {

</div>

<div class="line">

<span id="l00527"></span><span class="lineno"> 527</span>
m_viewAnchorItem = nextItem;

</div>

<div class="line">

<span id="l00528"></span><span class="lineno"> 528</span>
animateX(-nextItem-\>x() + m_leftPinnedSpace);

</div>

<div class="line">

<span id="l00529"></span><span class="lineno"> 529</span>

</div>

<div class="line">

<span id="l00530"></span><span class="lineno"> 530</span>
<span class="comment">// The first one found?</span>

</div>

<div class="line">

<span id="l00531"></span><span class="lineno"> 531</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> ((m_view-\>dragging() &&
m_lastDragDelta \>= 0) <span class="comment">//</span>

</div>

<div class="line">

<span id="l00532"></span><span class="lineno"> 532</span> \|\|
(!m_view-\>dragging() && (viewportLeft() \<= (firstItem-\>x() +
(firstItem-\>width() / 2)))) <span class="comment">//</span>

</div>

<div class="line">

<span id="l00533"></span><span class="lineno"> 533</span> \|\|
!nextItem) {

</div>

<div class="line">

<span id="l00534"></span><span class="lineno"> 534</span>
m_viewAnchorItem = firstItem;

</div>

<div class="line">

<span id="l00535"></span><span class="lineno"> 535</span>
animateX(-firstItem-\>x() + m_leftPinnedSpace);

</div>

<div class="line">

<span id="l00536"></span><span class="lineno"> 536</span>

</div>

<div class="line">

<span id="l00537"></span><span class="lineno"> 537</span>
<span class="comment">// the second?</span>

</div>

<div class="line">

<span id="l00538"></span><span class="lineno"> 538</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00539"></span><span class="lineno"> 539</span>
m_viewAnchorItem = nextItem;

</div>

<div class="line">

<span id="l00540"></span><span class="lineno"> 540</span>
animateX(-nextItem-\>x() + m_leftPinnedSpace);

</div>

<div class="line">

<span id="l00541"></span><span class="lineno"> 541</span> }

</div>

<div class="line">

<span id="l00542"></span><span class="lineno"> 542</span>}

</div>

<div class="line">

<span id="l00543"></span><span class="lineno"> 543</span>

</div>

<div class="line">

<span id="l00544"></span><span class="lineno"> 544</span>qreal
ContentItem::viewportLeft()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00545"></span><span class="lineno">
545</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00546"></span><span class="lineno"> 546</span>
<span class="keywordflow">return</span> -x() + m_leftPinnedSpace;

</div>

<div class="line">

<span id="l00547"></span><span class="lineno"> 547</span>}

</div>

<div class="line">

<span id="l00548"></span><span class="lineno"> 548</span>

</div>

<div class="line">

<span id="l00549"></span><span class="lineno"> 549</span>qreal
ContentItem::viewportRight()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00550"></span><span class="lineno">
550</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00551"></span><span class="lineno"> 551</span>
<span class="keywordflow">return</span> -x() + m_view-\>width() -
m_rightPinnedSpace;

</div>

<div class="line">

<span id="l00552"></span><span class="lineno"> 552</span>}

</div>

<div class="line">

<span id="l00553"></span><span class="lineno"> 553</span>

</div>

<div class="line">

<span id="l00554"></span><span class="lineno"> 554</span>qreal
ContentItem::itemXinLayout(QQuickItem \*item)<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00555"></span><span class="lineno">
555</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00556"></span><span class="lineno"> 556</span>
<span class="keywordflow">return</span> m_pinnedItems.value(item, item ?
item-\>x() : 0.0);

</div>

<div class="line">

<span id="l00557"></span><span class="lineno"> 557</span>}

</div>

<div class="line">

<span id="l00558"></span><span class="lineno"> 558</span>

</div>

<div class="line">

<span id="l00559"></span><span class="lineno"> 559</span>qreal
ContentItem::childWidth(QQuickItem \*child)

</div>

<div class="line">

<span id="l00560"></span><span class="lineno"> 560</span>{

</div>

<div class="line">

<span id="l00561"></span><span class="lineno"> 561</span>
<span class="keywordflow">if</span> (!parentItem()) {

</div>

<div class="line">

<span id="l00562"></span><span class="lineno"> 562</span>
<span class="keywordflow">return</span> 0.0;

</div>

<div class="line">

<span id="l00563"></span><span class="lineno"> 563</span> }

</div>

<div class="line">

<span id="l00564"></span><span class="lineno"> 564</span>

</div>

<div class="line">

<span id="l00565"></span><span class="lineno"> 565</span>
ColumnViewAttached \*attached = qobject_cast\<ColumnViewAttached
\*\>(qmlAttachedPropertiesObject\<ColumnView\>(child,
<span class="keyword">true</span>));

</div>

<div class="line">

<span id="l00566"></span><span class="lineno"> 566</span>

</div>

<div class="line">

<span id="l00567"></span><span class="lineno"> 567</span>
<span class="keywordflow">if</span> (m_columnResizeMode ==
ColumnView::SingleColumn) {

</div>

<div class="line">

<span id="l00568"></span><span class="lineno"> 568</span>
<span class="keywordflow">return</span> qRound(parentItem()-\>width());

</div>

<div class="line">

<span id="l00569"></span><span class="lineno"> 569</span>

</div>

<div class="line">

<span id="l00570"></span><span class="lineno"> 570</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (attached-\>fillWidth()) {

</div>

<div class="line">

<span id="l00571"></span><span class="lineno"> 571</span>
<span class="keywordflow">if</span> (m_view-\>count() == 1) {

</div>

<div class="line">

<span id="l00572"></span><span class="lineno"> 572</span>
<span class="comment">// single column</span>

</div>

<div class="line">

<span id="l00573"></span><span class="lineno"> 573</span>
<span class="keywordflow">return</span> qRound(parentItem()-\>width());

</div>

<div class="line">

<span id="l00574"></span><span class="lineno"> 574</span> }

</div>

<div class="line">

<span id="l00575"></span><span class="lineno"> 575</span>

</div>

<div class="line">

<span id="l00576"></span><span class="lineno"> 576</span>
<span class="keywordflow">return</span> qRound(qBound(m_columnWidth,
(parentItem()-\>width() - attached-\>reservedSpace()),
std::max(m_columnWidth, parentItem()-\>width())));

</div>

<div class="line">

<span id="l00577"></span><span class="lineno"> 577</span>

</div>

<div class="line">

<span id="l00578"></span><span class="lineno"> 578</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (m_columnResizeMode ==
ColumnView::FixedColumns) {

</div>

<div class="line">

<span id="l00579"></span><span class="lineno"> 579</span>
<span class="keywordflow">return</span>
qRound(qMin(parentItem()-\>width(), m_columnWidth));

</div>

<div class="line">

<span id="l00580"></span><span class="lineno"> 580</span>

</div>

<div class="line">

<span id="l00581"></span><span class="lineno"> 581</span>
<span class="comment">// DynamicColumns</span>

</div>

<div class="line">

<span id="l00582"></span><span class="lineno"> 582</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00583"></span><span class="lineno"> 583</span>
<span class="comment">// TODO:look for Layout size hints</span>

</div>

<div class="line">

<span id="l00584"></span><span class="lineno"> 584</span> qreal width =
attached-\>preferredWidth();

</div>

<div class="line">

<span id="l00585"></span><span class="lineno"> 585</span>

</div>

<div class="line">

<span id="l00586"></span><span class="lineno"> 586</span>
<span class="keywordflow">if</span> (width \< 1.0) {

</div>

<div class="line">

<span id="l00587"></span><span class="lineno"> 587</span> width =
m_columnWidth;

</div>

<div class="line">

<span id="l00588"></span><span class="lineno"> 588</span> }

</div>

<div class="line">

<span id="l00589"></span><span class="lineno"> 589</span>

</div>

<div class="line">

<span id="l00590"></span><span class="lineno"> 590</span>
<span class="keywordflow">if</span> (attached-\>minimumWidth() \>= 0 &&
attached-\>maximumWidth() \>= 0) {

</div>

<div class="line">

<span id="l00591"></span><span class="lineno"> 591</span>
<span class="comment">// Use this instead of std::clamp because it
asserts for a situation that can be caused from qml code</span>

</div>

<div class="line">

<span id="l00592"></span><span class="lineno"> 592</span> width =
std::min(std::max(width, attached-\>minimumWidth()),
attached-\>maximumWidth());

</div>

<div class="line">

<span id="l00593"></span><span class="lineno"> 593</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (attached-\>minimumWidth() \>= 0) {

</div>

<div class="line">

<span id="l00594"></span><span class="lineno"> 594</span> width =
std::max(width, attached-\>minimumWidth());

</div>

<div class="line">

<span id="l00595"></span><span class="lineno"> 595</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (attached-\>maximumWidth() \>= 0) {

</div>

<div class="line">

<span id="l00596"></span><span class="lineno"> 596</span> width =
std::min(width, attached-\>maximumWidth());

</div>

<div class="line">

<span id="l00597"></span><span class="lineno"> 597</span> }

</div>

<div class="line">

<span id="l00598"></span><span class="lineno"> 598</span>

</div>

<div class="line">

<span id="l00599"></span><span class="lineno"> 599</span>
<span class="keywordflow">return</span> qRound(qMin(m_view-\>width(),
width));

</div>

<div class="line">

<span id="l00600"></span><span class="lineno"> 600</span> }

</div>

<div class="line">

<span id="l00601"></span><span class="lineno"> 601</span>}

</div>

<div class="line">

<span id="l00602"></span><span class="lineno"> 602</span>

</div>

<div class="line">

<span id="l00603"></span><span class="lineno">
603</span><span class="keywordtype">void</span>
ContentItem::layoutItems()

</div>

<div class="line">

<span id="l00604"></span><span class="lineno"> 604</span>{

</div>

<div class="line">

<span id="l00605"></span><span class="lineno"> 605</span>
setY(m_view-\>topPadding());

</div>

<div class="line">

<span id="l00606"></span><span class="lineno"> 606</span>
setHeight(m_view-\>height() - m_view-\>topPadding() -
m_view-\>bottomPadding());

</div>

<div class="line">

<span id="l00607"></span><span class="lineno"> 607</span>

</div>

<div class="line">

<span id="l00608"></span><span class="lineno"> 608</span> qreal
implicitWidth = 0;

</div>

<div class="line">

<span id="l00609"></span><span class="lineno"> 609</span> qreal
implicitHeight = 0;

</div>

<div class="line">

<span id="l00610"></span><span class="lineno"> 610</span> qreal
partialWidth = 0;

</div>

<div class="line">

<span id="l00611"></span><span class="lineno"> 611</span>
<span class="keywordtype">int</span> i = 0;

</div>

<div class="line">

<span id="l00612"></span><span class="lineno"> 612</span>
m_pinnedItems.clear();

</div>

<div class="line">

<span id="l00613"></span><span class="lineno"> 613</span>
m_leftPinnedSpace = 0;

</div>

<div class="line">

<span id="l00614"></span><span class="lineno"> 614</span>
m_rightPinnedSpace = 0;

</div>

<div class="line">

<span id="l00615"></span><span class="lineno"> 615</span>

</div>

<div class="line">

<span id="l00616"></span><span class="lineno"> 616</span>
<span class="keywordtype">bool</span> reverse = qApp-\>layoutDirection()
== Qt::RightToLeft;

</div>

<div class="line">

<span id="l00617"></span><span class="lineno"> 617</span>
<span class="keyword">auto</span> it = !reverse ? m_items.begin() :
m_items.end() - 1;

</div>

<div class="line">

<span id="l00618"></span><span class="lineno"> 618</span>
<span class="keywordtype">int</span> increment = reverse ? -1 : +1;

</div>

<div class="line">

<span id="l00619"></span><span class="lineno"> 619</span>
<span class="keyword">auto</span> lastPos = reverse ? m_items.begin() -
1 : m_items.end();

</div>

<div class="line">

<span id="l00620"></span><span class="lineno"> 620</span>

</div>

<div class="line">

<span id="l00621"></span><span class="lineno"> 621</span> QQuickItem
\*previousChild = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00622"></span><span class="lineno"> 622</span>

</div>

<div class="line">

<span id="l00623"></span><span class="lineno"> 623</span>
<span class="keywordflow">for</span> (; it != lastPos; it += increment)
{

</div>

<div class="line">

<span id="l00624"></span><span class="lineno"> 624</span>
<span class="comment">// for (QQuickItem \*child :
std::as_const(m_items)) {</span>

</div>

<div class="line">

<span id="l00625"></span><span class="lineno"> 625</span> QQuickItem
\*child = \*it;

</div>

<div class="line">

<span id="l00626"></span><span class="lineno"> 626</span> QQuickItem
\*nextChild = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00627"></span><span class="lineno"> 627</span>
<span class="keywordflow">if</span> (reverse) {

</div>

<div class="line">

<span id="l00628"></span><span class="lineno"> 628</span>
<span class="keywordflow">if</span> (it != m_items.begin()) {

</div>

<div class="line">

<span id="l00629"></span><span class="lineno"> 629</span> nextChild =
\*(it - 1);

</div>

<div class="line">

<span id="l00630"></span><span class="lineno"> 630</span> }

</div>

<div class="line">

<span id="l00631"></span><span class="lineno"> 631</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00632"></span><span class="lineno"> 632</span>
<span class="keywordflow">if</span> ((it + 1) != m_items.end()) {

</div>

<div class="line">

<span id="l00633"></span><span class="lineno"> 633</span> nextChild =
\*(it + 1);

</div>

<div class="line">

<span id="l00634"></span><span class="lineno"> 634</span> }

</div>

<div class="line">

<span id="l00635"></span><span class="lineno"> 635</span> }

</div>

<div class="line">

<span id="l00636"></span><span class="lineno"> 636</span>

</div>

<div class="line">

<span id="l00637"></span><span class="lineno"> 637</span>
ColumnViewAttached \*attached = qobject_cast\<ColumnViewAttached
\*\>(qmlAttachedPropertiesObject\<ColumnView\>(child,
<span class="keyword">true</span>));

</div>

<div class="line">

<span id="l00638"></span><span class="lineno"> 638</span>
<span class="keywordflow">if</span> (child == m_globalHeaderParent \|\|
child == m_globalFooterParent) {

</div>

<div class="line">

<span id="l00639"></span><span class="lineno"> 639</span>
<span class="keywordflow">continue</span>;

</div>

<div class="line">

<span id="l00640"></span><span class="lineno"> 640</span> }

</div>

<div class="line">

<span id="l00641"></span><span class="lineno"> 641</span>

</div>

<div class="line">

<span id="l00642"></span><span class="lineno"> 642</span>
<span class="keywordflow">if</span> (child-\>isVisible()) {

</div>

<div class="line">

<span id="l00643"></span><span class="lineno"> 643</span>
<span class="keyword">const</span> <span class="keywordtype">bool</span>
pinned = attached-\>isPinned() && m_view-\>columnResizeMode() !=
ColumnView::SingleColumn;

</div>

<div class="line">

<span id="l00644"></span><span class="lineno"> 644</span>
<span class="keyword">const</span> qreal width = childWidth(child);

</div>

<div class="line">

<span id="l00645"></span><span class="lineno"> 645</span> qreal
headerHeight = .0;

</div>

<div class="line">

<span id="l00646"></span><span class="lineno"> 646</span> qreal
footerHeight = .0;

</div>

<div class="line">

<span id="l00647"></span><span class="lineno"> 647</span>

</div>

<div class="line">

<span id="l00648"></span><span class="lineno"> 648</span>
<span class="keywordflow">if</span> (pinned) {

</div>

<div class="line">

<span id="l00649"></span><span class="lineno"> 649</span>
m_pinnedItems.insert(child, partialWidth);

</div>

<div class="line">

<span id="l00650"></span><span class="lineno"> 650</span> }

</div>

<div class="line">

<span id="l00651"></span><span class="lineno"> 651</span>

</div>

<div class="line">

<span id="l00652"></span><span class="lineno"> 652</span>
<span class="keywordflow">if</span> (!pinned &&
m_view-\>separatorVisible()) {

</div>

<div class="line">

<span id="l00653"></span><span class="lineno"> 653</span>
ensureSeparator(previousChild, child, nextChild);

</div>

<div class="line">

<span id="l00654"></span><span class="lineno"> 654</span> }

</div>

<div class="line">

<span id="l00655"></span><span class="lineno"> 655</span>
<span class="keywordflow">if</span> (QQuickItem \*header =
attached-\>globalHeader(); header && (pinned \|\| qmlEngine(header))) {

</div>

<div class="line">

<span id="l00656"></span><span class="lineno"> 656</span> headerHeight =
header-\>isVisible() ? header-\>height() : .0;

</div>

<div class="line">

<span id="l00657"></span><span class="lineno"> 657</span>
header-\>setWidth(width);

</div>

<div class="line">

<span id="l00658"></span><span class="lineno"> 658</span>
header-\>setPosition(QPointF(partialWidth, .0));

</div>

<div class="line">

<span id="l00659"></span><span class="lineno"> 659</span>
header-\>setZ(pinned ? 2 : 1);

</div>

<div class="line">

<span id="l00660"></span><span class="lineno"> 660</span>
<span class="keyword">auto</span> it = m_separators.find(header);

</div>

<div class="line">

<span id="l00661"></span><span class="lineno"> 661</span>
<span class="keywordflow">if</span> (it != m_separators.end()) {

</div>

<div class="line">

<span id="l00662"></span><span class="lineno"> 662</span>
it.value()-\>deleteLater();

</div>

<div class="line">

<span id="l00663"></span><span class="lineno"> 663</span>
m_separators.erase(it);

</div>

<div class="line">

<span id="l00664"></span><span class="lineno"> 664</span> }

</div>

<div class="line">

<span id="l00665"></span><span class="lineno"> 665</span> }

</div>

<div class="line">

<span id="l00666"></span><span class="lineno"> 666</span>
<span class="keywordflow">if</span> (QQuickItem \*footer =
attached-\>globalFooter(); footer && (pinned \|\| qmlEngine(footer))) {

</div>

<div class="line">

<span id="l00667"></span><span class="lineno"> 667</span> footerHeight =
footer-\>isVisible() ? footer-\>height() : .0;

</div>

<div class="line">

<span id="l00668"></span><span class="lineno"> 668</span>
footer-\>setWidth(width);

</div>

<div class="line">

<span id="l00669"></span><span class="lineno"> 669</span>
footer-\>setPosition(QPointF(partialWidth, height() - footerHeight));

</div>

<div class="line">

<span id="l00670"></span><span class="lineno"> 670</span>
footer-\>setZ(pinned ? 2 : 1);

</div>

<div class="line">

<span id="l00671"></span><span class="lineno"> 671</span>
<span class="comment">// TODO: remove</span>

</div>

<div class="line">

<span id="l00672"></span><span class="lineno"> 672</span>
<span class="keyword">auto</span> it = m_separators.find(footer);

</div>

<div class="line">

<span id="l00673"></span><span class="lineno"> 673</span>
<span class="keywordflow">if</span> (it != m_separators.end()) {

</div>

<div class="line">

<span id="l00674"></span><span class="lineno"> 674</span>
it.value()-\>deleteLater();

</div>

<div class="line">

<span id="l00675"></span><span class="lineno"> 675</span>
m_separators.erase(it);

</div>

<div class="line">

<span id="l00676"></span><span class="lineno"> 676</span> }

</div>

<div class="line">

<span id="l00677"></span><span class="lineno"> 677</span> }

</div>

<div class="line">

<span id="l00678"></span><span class="lineno"> 678</span>

</div>

<div class="line">

<span id="l00679"></span><span class="lineno"> 679</span>
child-\>setSize(QSizeF(width, height() - headerHeight - footerHeight));

</div>

<div class="line">

<span id="l00680"></span><span class="lineno"> 680</span>
child-\>setPosition(QPointF(partialWidth, headerHeight));

</div>

<div class="line">

<span id="l00681"></span><span class="lineno"> 681</span>
child-\>setZ(pinned ? 1 : 0);

</div>

<div class="line">

<span id="l00682"></span><span class="lineno"> 682</span>

</div>

<div class="line">

<span id="l00683"></span><span class="lineno"> 683</span> partialWidth
+= child-\>width();

</div>

<div class="line">

<span id="l00684"></span><span class="lineno"> 684</span> }

</div>

<div class="line">

<span id="l00685"></span><span class="lineno"> 685</span>

</div>

<div class="line">

<span id="l00686"></span><span class="lineno"> 686</span>
<span class="keywordflow">if</span> (reverse) {

</div>

<div class="line">

<span id="l00687"></span><span class="lineno"> 687</span>
attached-\>setIndex(m_items.count() - (++i));

</div>

<div class="line">

<span id="l00688"></span><span class="lineno"> 688</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00689"></span><span class="lineno"> 689</span>
attached-\>setIndex(i++);

</div>

<div class="line">

<span id="l00690"></span><span class="lineno"> 690</span> }

</div>

<div class="line">

<span id="l00691"></span><span class="lineno"> 691</span>

</div>

<div class="line">

<span id="l00692"></span><span class="lineno"> 692</span> implicitWidth
+= attached-\>preferredWidth();

</div>

<div class="line">

<span id="l00693"></span><span class="lineno"> 693</span>

</div>

<div class="line">

<span id="l00694"></span><span class="lineno"> 694</span> implicitHeight
= qMax(implicitHeight, child-\>implicitHeight());

</div>

<div class="line">

<span id="l00695"></span><span class="lineno"> 695</span>

</div>

<div class="line">

<span id="l00696"></span><span class="lineno"> 696</span> previousChild
= child;

</div>

<div class="line">

<span id="l00697"></span><span class="lineno"> 697</span> }

</div>

<div class="line">

<span id="l00698"></span><span class="lineno"> 698</span>

</div>

<div class="line">

<span id="l00699"></span><span class="lineno"> 699</span>
setWidth(partialWidth);

</div>

<div class="line">

<span id="l00700"></span><span class="lineno"> 700</span>

</div>

<div class="line">

<span id="l00701"></span><span class="lineno"> 701</span>
setImplicitWidth(implicitWidth);

</div>

<div class="line">

<span id="l00702"></span><span class="lineno"> 702</span>
setImplicitHeight(implicitHeight);

</div>

<div class="line">

<span id="l00703"></span><span class="lineno"> 703</span>

</div>

<div class="line">

<span id="l00704"></span><span class="lineno"> 704</span>
m_view-\>setImplicitWidth(implicitWidth);

</div>

<div class="line">

<span id="l00705"></span><span class="lineno"> 705</span>
m_view-\>setImplicitHeight(implicitHeight + m_view-\>topPadding() +
m_view-\>bottomPadding());

</div>

<div class="line">

<span id="l00706"></span><span class="lineno"> 706</span>

</div>

<div class="line">

<span id="l00707"></span><span class="lineno"> 707</span>
layoutPinnedItems();

</div>

<div class="line">

<span id="l00708"></span><span class="lineno"> 708</span>

</div>

<div class="line">

<span id="l00709"></span><span class="lineno"> 709</span>
<span class="keyword">const</span> qreal newContentX =
-itemXinLayout(m_viewAnchorItem) + m_leftPinnedSpace;

</div>

<div class="line">

<span id="l00710"></span><span class="lineno"> 710</span>
<span class="keywordflow">if</span> (m_shouldAnimate) {

</div>

<div class="line">

<span id="l00711"></span><span class="lineno"> 711</span>
animateX(newContentX);

</div>

<div class="line">

<span id="l00712"></span><span class="lineno"> 712</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00713"></span><span class="lineno"> 713</span>
setBoundedX(newContentX);

</div>

<div class="line">

<span id="l00714"></span><span class="lineno"> 714</span> }

</div>

<div class="line">

<span id="l00715"></span><span class="lineno"> 715</span>

</div>

<div class="line">

<span id="l00716"></span><span class="lineno"> 716</span>
updateVisibleItems();

</div>

<div class="line">

<span id="l00717"></span><span class="lineno"> 717</span>}

</div>

<div class="line">

<span id="l00718"></span><span class="lineno"> 718</span>

</div>

<div class="line">

<span id="l00719"></span><span class="lineno">
719</span><span class="keywordtype">void</span>
ContentItem::layoutPinnedItems()

</div>

<div class="line">

<span id="l00720"></span><span class="lineno"> 720</span>{

</div>

<div class="line">

<span id="l00721"></span><span class="lineno"> 721</span>
<span class="keywordflow">if</span> (m_view-\>columnResizeMode() ==
ColumnView::SingleColumn) {

</div>

<div class="line">

<span id="l00722"></span><span class="lineno"> 722</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00723"></span><span class="lineno"> 723</span> }

</div>

<div class="line">

<span id="l00724"></span><span class="lineno"> 724</span>

</div>

<div class="line">

<span id="l00725"></span><span class="lineno"> 725</span>
m_leftPinnedSpace = 0;

</div>

<div class="line">

<span id="l00726"></span><span class="lineno"> 726</span>
m_rightPinnedSpace = 0;

</div>

<div class="line">

<span id="l00727"></span><span class="lineno"> 727</span>

</div>

<div class="line">

<span id="l00728"></span><span class="lineno"> 728</span>
<span class="comment">// for (QQuickItem \*child :
std::as_const(m_items)) {</span>

</div>

<div class="line">

<span id="l00729"></span><span class="lineno"> 729</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
it = m_pinnedItems.constBegin(); it != m_pinnedItems.constEnd(); ++it) {

</div>

<div class="line">

<span id="l00730"></span><span class="lineno"> 730</span> QQuickItem
\*child = it.key();

</div>

<div class="line">

<span id="l00731"></span><span class="lineno"> 731</span>
<span class="keyword">const</span> qreal unpinnedX = it.value();

</div>

<div class="line">

<span id="l00732"></span><span class="lineno"> 732</span>
ColumnViewAttached \*attached = qobject_cast\<ColumnViewAttached
\*\>(qmlAttachedPropertiesObject\<ColumnView\>(child,
<span class="keyword">true</span>));

</div>

<div class="line">

<span id="l00733"></span><span class="lineno"> 733</span>

</div>

<div class="line">

<span id="l00734"></span><span class="lineno"> 734</span>
<span class="keywordflow">if</span> (!child-\>isVisible() \|\|
!attached-\>isPinned()) {

</div>

<div class="line">

<span id="l00735"></span><span class="lineno"> 735</span>
<span class="keywordflow">continue</span>;

</div>

<div class="line">

<span id="l00736"></span><span class="lineno"> 736</span> }

</div>

<div class="line">

<span id="l00737"></span><span class="lineno"> 737</span>

</div>

<div class="line">

<span id="l00738"></span><span class="lineno"> 738</span>
<span class="keyword">const</span> qreal widthDiff = qMax(0.0,
m_view-\>width() - child-\>width());

</div>

<div class="line">

<span id="l00739"></span><span class="lineno"> 739</span>
<span class="keyword">const</span> qreal pageX = qMin(qMax(-x(),
unpinnedX), -x() + widthDiff);

</div>

<div class="line">

<span id="l00740"></span><span class="lineno"> 740</span> qreal
headerHeight = .0;

</div>

<div class="line">

<span id="l00741"></span><span class="lineno"> 741</span> qreal
footerHeight = .0;

</div>

<div class="line">

<span id="l00742"></span><span class="lineno"> 742</span>
<span class="keywordflow">if</span> (QQuickItem \*header =
attached-\>globalHeader()) {

</div>

<div class="line">

<span id="l00743"></span><span class="lineno"> 743</span> headerHeight =
header-\>isVisible() ? header-\>height() : .0;

</div>

<div class="line">

<span id="l00744"></span><span class="lineno"> 744</span>
header-\>setPosition(QPointF(pageX, .0));

</div>

<div class="line">

<span id="l00745"></span><span class="lineno"> 745</span> }

</div>

<div class="line">

<span id="l00746"></span><span class="lineno"> 746</span>
<span class="keywordflow">if</span> (QQuickItem \*footer =
attached-\>globalFooter()) {

</div>

<div class="line">

<span id="l00747"></span><span class="lineno"> 747</span> footerHeight =
footer-\>isVisible() ? footer-\>height() : .0;

</div>

<div class="line">

<span id="l00748"></span><span class="lineno"> 748</span>
footer-\>setPosition(QPointF(pageX, height() - footerHeight));

</div>

<div class="line">

<span id="l00749"></span><span class="lineno"> 749</span> }

</div>

<div class="line">

<span id="l00750"></span><span class="lineno"> 750</span>
child-\>setPosition(QPointF(pageX, headerHeight));

</div>

<div class="line">

<span id="l00751"></span><span class="lineno"> 751</span>

</div>

<div class="line">

<span id="l00752"></span><span class="lineno"> 752</span>
<span class="keywordflow">if</span> (unpinnedX \<= -x()) {

</div>

<div class="line">

<span id="l00753"></span><span class="lineno"> 753</span>
m_leftPinnedSpace = qMax(m_leftPinnedSpace, child-\>width());

</div>

<div class="line">

<span id="l00754"></span><span class="lineno"> 754</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (unpinnedX \> -x() +
m_view-\>width() - child-\>width()) {

</div>

<div class="line">

<span id="l00755"></span><span class="lineno"> 755</span>
m_rightPinnedSpace = qMax(m_rightPinnedSpace, child-\>width());

</div>

<div class="line">

<span id="l00756"></span><span class="lineno"> 756</span> }

</div>

<div class="line">

<span id="l00757"></span><span class="lineno"> 757</span> }

</div>

<div class="line">

<span id="l00758"></span><span class="lineno"> 758</span>}

</div>

<div class="line">

<span id="l00759"></span><span class="lineno"> 759</span>

</div>

<div class="line">

<span id="l00760"></span><span class="lineno">
760</span><span class="keywordtype">void</span>
ContentItem::updateVisibleItems()

</div>

<div class="line">

<span id="l00761"></span><span class="lineno"> 761</span>{

</div>

<div class="line">

<span id="l00762"></span><span class="lineno"> 762</span>
QList\<QQuickItem \*\> newItems;

</div>

<div class="line">

<span id="l00763"></span><span class="lineno"> 763</span>

</div>

<div class="line">

<span id="l00764"></span><span class="lineno"> 764</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
\*item : std::as_const(m_items)) {

</div>

<div class="line">

<span id="l00765"></span><span class="lineno"> 765</span>
ColumnViewAttached \*attached = qobject_cast\<ColumnViewAttached
\*\>(qmlAttachedPropertiesObject\<ColumnView\>(item,
<span class="keyword">true</span>));

</div>

<div class="line">

<span id="l00766"></span><span class="lineno"> 766</span>

</div>

<div class="line">

<span id="l00767"></span><span class="lineno"> 767</span>
<span class="keywordflow">if</span> (item-\>isVisible() && item-\>x() +
x() \< m_view-\>width() && item-\>x() + item-\>width() + x() \> 0) {

</div>

<div class="line">

<span id="l00768"></span><span class="lineno"> 768</span> newItems \<\<
item;

</div>

<div class="line">

<span id="l00769"></span><span class="lineno"> 769</span> connect(item,
&QObject::destroyed, <span class="keyword">this</span>,
\[<span class="keyword">this</span>, item\] {

</div>

<div class="line">

<span id="l00770"></span><span class="lineno"> 770</span>
m_visibleItems.removeAll(item);

</div>

<div class="line">

<span id="l00771"></span><span class="lineno"> 771</span> });

</div>

<div class="line">

<span id="l00772"></span><span class="lineno"> 772</span>
attached-\>setInViewport(<span class="keyword">true</span>);

</div>

<div class="line">

<span id="l00773"></span><span class="lineno"> 773</span>
item-\>setEnabled(<span class="keyword">true</span>);

</div>

<div class="line">

<span id="l00774"></span><span class="lineno"> 774</span>
<span class="keywordflow">if</span> (attached-\>globalHeader()) {

</div>

<div class="line">

<span id="l00775"></span><span class="lineno"> 775</span>
attached-\>globalHeader()-\>setEnabled(<span class="keyword">true</span>);

</div>

<div class="line">

<span id="l00776"></span><span class="lineno"> 776</span> }

</div>

<div class="line">

<span id="l00777"></span><span class="lineno"> 777</span>
<span class="keywordflow">if</span> (attached-\>globalFooter()) {

</div>

<div class="line">

<span id="l00778"></span><span class="lineno"> 778</span>
attached-\>globalFooter()-\>setEnabled(<span class="keyword">true</span>);

</div>

<div class="line">

<span id="l00779"></span><span class="lineno"> 779</span> }

</div>

<div class="line">

<span id="l00780"></span><span class="lineno"> 780</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00781"></span><span class="lineno"> 781</span>
attached-\>setInViewport(<span class="keyword">false</span>);

</div>

<div class="line">

<span id="l00782"></span><span class="lineno"> 782</span>
item-\>setEnabled(<span class="keyword">false</span>);

</div>

<div class="line">

<span id="l00783"></span><span class="lineno"> 783</span>
<span class="keywordflow">if</span> (attached-\>globalHeader()) {

</div>

<div class="line">

<span id="l00784"></span><span class="lineno"> 784</span>
attached-\>globalHeader()-\>setEnabled(<span class="keyword">false</span>);

</div>

<div class="line">

<span id="l00785"></span><span class="lineno"> 785</span> }

</div>

<div class="line">

<span id="l00786"></span><span class="lineno"> 786</span>
<span class="keywordflow">if</span> (attached-\>globalFooter()) {

</div>

<div class="line">

<span id="l00787"></span><span class="lineno"> 787</span>
attached-\>globalFooter()-\>setEnabled(<span class="keyword">false</span>);

</div>

<div class="line">

<span id="l00788"></span><span class="lineno"> 788</span> }

</div>

<div class="line">

<span id="l00789"></span><span class="lineno"> 789</span> }

</div>

<div class="line">

<span id="l00790"></span><span class="lineno"> 790</span> }

</div>

<div class="line">

<span id="l00791"></span><span class="lineno"> 791</span>

</div>

<div class="line">

<span id="l00792"></span><span class="lineno"> 792</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
\*item : std::as_const(m_visibleItems)) {

</div>

<div class="line">

<span id="l00793"></span><span class="lineno"> 793</span>
disconnect(item, &QObject::destroyed, <span class="keyword">this</span>,
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00794"></span><span class="lineno"> 794</span> }

</div>

<div class="line">

<span id="l00795"></span><span class="lineno"> 795</span>

</div>

<div class="line">

<span id="l00796"></span><span class="lineno"> 796</span>
<span class="keyword">const</span> QQuickItem \*oldLeadingVisibleItem =
m_view-\>leadingVisibleItem();

</div>

<div class="line">

<span id="l00797"></span><span class="lineno"> 797</span>
<span class="keyword">const</span> QQuickItem \*oldTrailingVisibleItem =
m_view-\>trailingVisibleItem();

</div>

<div class="line">

<span id="l00798"></span><span class="lineno"> 798</span>

</div>

<div class="line">

<span id="l00799"></span><span class="lineno"> 799</span>
<span class="keywordflow">if</span> (newItems != m_visibleItems) {

</div>

<div class="line">

<span id="l00800"></span><span class="lineno"> 800</span> m_visibleItems
= newItems;

</div>

<div class="line">

<span id="l00801"></span><span class="lineno"> 801</span> Q_EMIT
m_view-\>visibleItemsChanged();

</div>

<div class="line">

<span id="l00802"></span><span class="lineno"> 802</span>
<span class="keywordflow">if</span> (!m_visibleItems.isEmpty() &&
m_visibleItems.first() != oldLeadingVisibleItem) {

</div>

<div class="line">

<span id="l00803"></span><span class="lineno"> 803</span> Q_EMIT
m_view-\>leadingVisibleItemChanged();

</div>

<div class="line">

<span id="l00804"></span><span class="lineno"> 804</span> }

</div>

<div class="line">

<span id="l00805"></span><span class="lineno"> 805</span>
<span class="keywordflow">if</span> (!m_visibleItems.isEmpty() &&
m_visibleItems.last() != oldTrailingVisibleItem) {

</div>

<div class="line">

<span id="l00806"></span><span class="lineno"> 806</span> Q_EMIT
m_view-\>trailingVisibleItemChanged();

</div>

<div class="line">

<span id="l00807"></span><span class="lineno"> 807</span> }

</div>

<div class="line">

<span id="l00808"></span><span class="lineno"> 808</span> }

</div>

<div class="line">

<span id="l00809"></span><span class="lineno"> 809</span>}

</div>

<div class="line">

<span id="l00810"></span><span class="lineno"> 810</span>

</div>

<div class="line">

<span id="l00811"></span><span class="lineno">
811</span><span class="keywordtype">void</span>
ContentItem::forgetItem(QQuickItem \*item)

</div>

<div class="line">

<span id="l00812"></span><span class="lineno"> 812</span>{

</div>

<div class="line">

<span id="l00813"></span><span class="lineno"> 813</span>
<span class="keywordflow">if</span> (!m_items.contains(item) &&
!m_disappearingItems.contains(item)) {

</div>

<div class="line">

<span id="l00814"></span><span class="lineno"> 814</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00815"></span><span class="lineno"> 815</span> }

</div>

<div class="line">

<span id="l00816"></span><span class="lineno"> 816</span>

</div>

<div class="line">

<span id="l00817"></span><span class="lineno"> 817</span>
ColumnViewAttached \*attached = qobject_cast\<ColumnViewAttached
\*\>(qmlAttachedPropertiesObject\<ColumnView\>(item,
<span class="keyword">true</span>));

</div>

<div class="line">

<span id="l00818"></span><span class="lineno"> 818</span>
attached-\>setView(<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00819"></span><span class="lineno"> 819</span>
attached-\>setIndex(-1);

</div>

<div class="line">

<span id="l00820"></span><span class="lineno"> 820</span>

</div>

<div class="line">

<span id="l00821"></span><span class="lineno"> 821</span>
disconnect(attached, <span class="keyword">nullptr</span>,
<span class="keyword">this</span>,
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00822"></span><span class="lineno"> 822</span>
disconnect(item, <span class="keyword">nullptr</span>,
<span class="keyword">this</span>,
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00823"></span><span class="lineno"> 823</span>
disconnect(item, <span class="keyword">nullptr</span>, m_view,
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00824"></span><span class="lineno"> 824</span>

</div>

<div class="line">

<span id="l00825"></span><span class="lineno"> 825</span> QQuickItem
\*separatorItem = m_separators.take(item);

</div>

<div class="line">

<span id="l00826"></span><span class="lineno"> 826</span>
<span class="keywordflow">if</span> (separatorItem) {

</div>

<div class="line">

<span id="l00827"></span><span class="lineno"> 827</span>
separatorItem-\>deleteLater();

</div>

<div class="line">

<span id="l00828"></span><span class="lineno"> 828</span> }

</div>

<div class="line">

<span id="l00829"></span><span class="lineno"> 829</span>

</div>

<div class="line">

<span id="l00830"></span><span class="lineno"> 830</span>
<span class="keywordflow">if</span> (QQuickItem \*header =
attached-\>globalHeader()) {

</div>

<div class="line">

<span id="l00831"></span><span class="lineno"> 831</span>
<span class="comment">// disconnecting before hiding avoids one extra
layoutItems,</span>

</div>

<div class="line">

<span id="l00832"></span><span class="lineno"> 832</span>
<span class="comment">// which would try to recreate
separatorItem.</span>

</div>

<div class="line">

<span id="l00833"></span><span class="lineno"> 833</span>
<span class="comment">// Which might crash if we are doing this during
item destruction</span>

</div>

<div class="line">

<span id="l00834"></span><span class="lineno"> 834</span>
disconnect(header, <span class="keyword">nullptr</span>,
<span class="keyword">this</span>,
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00835"></span><span class="lineno"> 835</span>
header-\>setVisible(<span class="keyword">false</span>);

</div>

<div class="line">

<span id="l00836"></span><span class="lineno"> 836</span>
header-\>setParentItem(item);

</div>

<div class="line">

<span id="l00837"></span><span class="lineno"> 837</span> separatorItem
= m_separators.take(header);

</div>

<div class="line">

<span id="l00838"></span><span class="lineno"> 838</span>
<span class="keywordflow">if</span> (separatorItem) {

</div>

<div class="line">

<span id="l00839"></span><span class="lineno"> 839</span>
separatorItem-\>deleteLater();

</div>

<div class="line">

<span id="l00840"></span><span class="lineno"> 840</span> }

</div>

<div class="line">

<span id="l00841"></span><span class="lineno"> 841</span> }

</div>

<div class="line">

<span id="l00842"></span><span class="lineno"> 842</span>
<span class="keywordflow">if</span> (QQuickItem \*footer =
attached-\>globalFooter()) {

</div>

<div class="line">

<span id="l00843"></span><span class="lineno"> 843</span>
disconnect(footer, <span class="keyword">nullptr</span>,
<span class="keyword">this</span>,
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00844"></span><span class="lineno"> 844</span>
footer-\>setVisible(<span class="keyword">false</span>);

</div>

<div class="line">

<span id="l00845"></span><span class="lineno"> 845</span>
footer-\>setParentItem(item);

</div>

<div class="line">

<span id="l00846"></span><span class="lineno"> 846</span> separatorItem
= m_separators.take(footer);

</div>

<div class="line">

<span id="l00847"></span><span class="lineno"> 847</span>
<span class="keywordflow">if</span> (separatorItem) {

</div>

<div class="line">

<span id="l00848"></span><span class="lineno"> 848</span>
separatorItem-\>deleteLater();

</div>

<div class="line">

<span id="l00849"></span><span class="lineno"> 849</span> }

</div>

<div class="line">

<span id="l00850"></span><span class="lineno"> 850</span> }

</div>

<div class="line">

<span id="l00851"></span><span class="lineno"> 851</span>

</div>

<div class="line">

<span id="l00852"></span><span class="lineno"> 852</span>
<span class="keyword">const</span> <span class="keywordtype">int</span>
index = m_items.indexOf(item);

</div>

<div class="line">

<span id="l00853"></span><span class="lineno"> 853</span>
m_items.removeAll(item);

</div>

<div class="line">

<span id="l00854"></span><span class="lineno"> 854</span>
m_disappearingItems.removeAll(item);

</div>

<div class="line">

<span id="l00855"></span><span class="lineno"> 855</span>
m_pinnedItems.remove(item);

</div>

<div class="line">

<span id="l00856"></span><span class="lineno"> 856</span>
<span class="comment">// We are connected not only to destroyed but also
to lambdas</span>

</div>

<div class="line">

<span id="l00857"></span><span class="lineno"> 857</span>
disconnect(item, <span class="keyword">nullptr</span>,
<span class="keyword">this</span>,
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00858"></span><span class="lineno"> 858</span>
updateVisibleItems();

</div>

<div class="line">

<span id="l00859"></span><span class="lineno"> 859</span>
m_shouldAnimate = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00860"></span><span class="lineno"> 860</span>
m_view-\>polish();

</div>

<div class="line">

<span id="l00861"></span><span class="lineno"> 861</span>

</div>

<div class="line">

<span id="l00862"></span><span class="lineno"> 862</span>
<span class="keywordflow">if</span> (index \>= 0) {

</div>

<div class="line">

<span id="l00863"></span><span class="lineno"> 863</span>
<span class="keywordflow">if</span> (index \<= m_view-\>currentIndex())
{

</div>

<div class="line">

<span id="l00864"></span><span class="lineno"> 864</span>
m_view-\>setCurrentIndex(m_items.isEmpty() ? 0 : qBound(0, index - 1,
m_items.count() - 1));

</div>

<div class="line">

<span id="l00865"></span><span class="lineno"> 865</span> }

</div>

<div class="line">

<span id="l00866"></span><span class="lineno"> 866</span>

</div>

<div class="line">

<span id="l00867"></span><span class="lineno"> 867</span> Q_EMIT
m_view-\>countChanged();

</div>

<div class="line">

<span id="l00868"></span><span class="lineno"> 868</span> }

</div>

<div class="line">

<span id="l00869"></span><span class="lineno"> 869</span>}

</div>

<div class="line">

<span id="l00870"></span><span class="lineno"> 870</span>

</div>

<div class="line">

<span id="l00871"></span><span class="lineno"> 871</span>QQuickItem
\*ContentItem::ensureSeparator(QQuickItem \*previousColumn, QQuickItem
\*column, QQuickItem \*nextColumn)

</div>

<div class="line">

<span id="l00872"></span><span class="lineno"> 872</span>{

</div>

<div class="line">

<span id="l00873"></span><span class="lineno"> 873</span> QQuickItem
\*separatorItem = m_separators.value(column);

</div>

<div class="line">

<span id="l00874"></span><span class="lineno"> 874</span>

</div>

<div class="line">

<span id="l00875"></span><span class="lineno"> 875</span>
<span class="keywordflow">if</span> (!separatorItem) {

</div>

<div class="line">

<span id="l00876"></span><span class="lineno"> 876</span> separatorItem
= qobject_cast\<QQuickItem \*\>(

</div>

<div class="line">

<span id="l00877"></span><span class="lineno"> 877</span>
QmlComponentsPoolSingleton::instance(qmlEngine(column))-\>m_separatorComponent.beginCreate(QQmlEngine::contextForObject(column)));

</div>

<div class="line">

<span id="l00878"></span><span class="lineno"> 878</span>
<span class="keywordflow">if</span> (separatorItem) {

</div>

<div class="line">

<span id="l00879"></span><span class="lineno"> 879</span>
<span class="comment">// Do NOT parent the separator to the
column</span>

</div>

<div class="line">

<span id="l00880"></span><span class="lineno"> 880</span>
<span class="comment">// we are managing the lifetime of the separator
on this side,</span>

</div>

<div class="line">

<span id="l00881"></span><span class="lineno"> 881</span>
<span class="comment">// therefore if is column itself deleting it, we
will have a double dellete</span>

</div>

<div class="line">

<span id="l00882"></span><span class="lineno"> 882</span>
separatorItem-\>setParent(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l00883"></span><span class="lineno"> 883</span>
separatorItem-\>setParentItem(column);

</div>

<div class="line">

<span id="l00884"></span><span class="lineno"> 884</span>
separatorItem-\>setZ(9999);

</div>

<div class="line">

<span id="l00885"></span><span class="lineno"> 885</span>
separatorItem-\>setProperty(<span class="stringliteral">"column"</span>,
QVariant::fromValue(column));

</div>

<div class="line">

<span id="l00886"></span><span class="lineno"> 886</span>
QmlComponentsPoolSingleton::instance(qmlEngine(column))-\>m_separatorComponent.completeCreate();

</div>

<div class="line">

<span id="l00887"></span><span class="lineno"> 887</span>
m_separators\[column\] = separatorItem;

</div>

<div class="line">

<span id="l00888"></span><span class="lineno"> 888</span> }

</div>

<div class="line">

<span id="l00889"></span><span class="lineno"> 889</span> }

</div>

<div class="line">

<span id="l00890"></span><span class="lineno"> 890</span>

</div>

<div class="line">

<span id="l00891"></span><span class="lineno"> 891</span>
<span class="keywordflow">if</span> (separatorItem) {

</div>

<div class="line">

<span id="l00892"></span><span class="lineno"> 892</span>
separatorItem-\>setProperty(<span class="stringliteral">"previousColumn"</span>,
QVariant::fromValue(previousColumn));

</div>

<div class="line">

<span id="l00893"></span><span class="lineno"> 893</span>
separatorItem-\>setProperty(<span class="stringliteral">"nextColumn"</span>,
QVariant::fromValue(nextColumn));

</div>

<div class="line">

<span id="l00894"></span><span class="lineno"> 894</span> }

</div>

<div class="line">

<span id="l00895"></span><span class="lineno"> 895</span>

</div>

<div class="line">

<span id="l00896"></span><span class="lineno"> 896</span>
<span class="keywordflow">return</span> separatorItem;

</div>

<div class="line">

<span id="l00897"></span><span class="lineno"> 897</span>}

</div>

<div class="line">

<span id="l00898"></span><span class="lineno"> 898</span>

</div>

<div class="line">

<span id="l00899"></span><span class="lineno">
899</span><span class="keywordtype">void</span>
ContentItem::itemChange(QQuickItem::ItemChange change,
<span class="keyword">const</span> QQuickItem::ItemChangeData &value)

</div>

<div class="line">

<span id="l00900"></span><span class="lineno"> 900</span>{

</div>

<div class="line">

<span id="l00901"></span><span class="lineno"> 901</span>
<span class="keywordflow">if</span> (m_creationInProgress) {

</div>

<div class="line">

<span id="l00902"></span><span class="lineno"> 902</span>
QQuickItem::itemChange(change, value);

</div>

<div class="line">

<span id="l00903"></span><span class="lineno"> 903</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00904"></span><span class="lineno"> 904</span> }

</div>

<div class="line">

<span id="l00905"></span><span class="lineno"> 905</span>
<span class="keywordflow">switch</span> (change) {

</div>

<div class="line">

<span id="l00906"></span><span class="lineno"> 906</span>
<span class="keywordflow">case</span> QQuickItem::ItemChildAddedChange:
{

</div>

<div class="line">

<span id="l00907"></span><span class="lineno"> 907</span>
ColumnViewAttached \*attached = qobject_cast\<ColumnViewAttached
\*\>(qmlAttachedPropertiesObject\<ColumnView\>(value.item,
<span class="keyword">true</span>));

</div>

<div class="line">

<span id="l00908"></span><span class="lineno"> 908</span>
attached-\>setView(m_view);

</div>

<div class="line">

<span id="l00909"></span><span class="lineno"> 909</span>

</div>

<div class="line">

<span id="l00910"></span><span class="lineno"> 910</span>
<span class="comment">// connect(attached,
&ColumnViewAttached::fillWidthChanged, m_view,
&ColumnView::polish);</span>

</div>

<div class="line">

<span id="l00911"></span><span class="lineno"> 911</span>
connect(attached, &ColumnViewAttached::fillWidthChanged,
<span class="keyword">this</span>, \[<span class="keyword">this</span>\]
{

</div>

<div class="line">

<span id="l00912"></span><span class="lineno"> 912</span>
m_view-\>polish();

</div>

<div class="line">

<span id="l00913"></span><span class="lineno"> 913</span> });

</div>

<div class="line">

<span id="l00914"></span><span class="lineno"> 914</span>
connect(attached, &ColumnViewAttached::reservedSpaceChanged, m_view,
&ColumnView::polish);

</div>

<div class="line">

<span id="l00915"></span><span class="lineno"> 915</span>

</div>

<div class="line">

<span id="l00916"></span><span class="lineno"> 916</span>
value.item-\>setVisible(<span class="keyword">true</span>);

</div>

<div class="line">

<span id="l00917"></span><span class="lineno"> 917</span>

</div>

<div class="line">

<span id="l00918"></span><span class="lineno"> 918</span>
<span class="keywordflow">if</span> (!m_items.contains(value.item)) {

</div>

<div class="line">

<span id="l00919"></span><span class="lineno"> 919</span>
connect(value.item, &QQuickItem::widthChanged, m_view,
&ColumnView::polish);

</div>

<div class="line">

<span id="l00920"></span><span class="lineno"> 920</span> QQuickItem
\*item = value.item;

</div>

<div class="line">

<span id="l00921"></span><span class="lineno"> 921</span> m_items \<\<
item;

</div>

<div class="line">

<span id="l00922"></span><span class="lineno"> 922</span> connect(item,
&QObject::destroyed, <span class="keyword">this</span>,
\[<span class="keyword">this</span>, item\]() {

</div>

<div class="line">

<span id="l00923"></span><span class="lineno"> 923</span>
m_view-\>removeItem(item);

</div>

<div class="line">

<span id="l00924"></span><span class="lineno"> 924</span> });

</div>

<div class="line">

<span id="l00925"></span><span class="lineno"> 925</span> }

</div>

<div class="line">

<span id="l00926"></span><span class="lineno"> 926</span>

</div>

<div class="line">

<span id="l00927"></span><span class="lineno"> 927</span>
m_shouldAnimate = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00928"></span><span class="lineno"> 928</span>
m_view-\>polish();

</div>

<div class="line">

<span id="l00929"></span><span class="lineno"> 929</span> Q_EMIT
m_view-\>countChanged();

</div>

<div class="line">

<span id="l00930"></span><span class="lineno"> 930</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00931"></span><span class="lineno"> 931</span> }

</div>

<div class="line">

<span id="l00932"></span><span class="lineno"> 932</span>
<span class="keywordflow">case</span>
QQuickItem::ItemChildRemovedChange: {

</div>

<div class="line">

<span id="l00933"></span><span class="lineno"> 933</span>
forgetItem(value.item);

</div>

<div class="line">

<span id="l00934"></span><span class="lineno"> 934</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00935"></span><span class="lineno"> 935</span> }

</div>

<div class="line">

<span id="l00936"></span><span class="lineno"> 936</span>
<span class="keywordflow">case</span> QQuickItem::ItemVisibleHasChanged:

</div>

<div class="line">

<span id="l00937"></span><span class="lineno"> 937</span>
updateVisibleItems();

</div>

<div class="line">

<span id="l00938"></span><span class="lineno"> 938</span>
<span class="keywordflow">if</span> (value.boolValue) {

</div>

<div class="line">

<span id="l00939"></span><span class="lineno"> 939</span>
m_view-\>polish();

</div>

<div class="line">

<span id="l00940"></span><span class="lineno"> 940</span> }

</div>

<div class="line">

<span id="l00941"></span><span class="lineno"> 941</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00942"></span><span class="lineno"> 942</span>
<span class="keywordflow">default</span>:

</div>

<div class="line">

<span id="l00943"></span><span class="lineno"> 943</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00944"></span><span class="lineno"> 944</span> }

</div>

<div class="line">

<span id="l00945"></span><span class="lineno"> 945</span>
QQuickItem::itemChange(change, value);

</div>

<div class="line">

<span id="l00946"></span><span class="lineno"> 946</span>}

</div>

<div class="line">

<span id="l00947"></span><span class="lineno"> 947</span>

</div>

<div class="line">

<span id="l00948"></span><span class="lineno">
948</span><span class="keywordtype">void</span>
ContentItem::geometryChange(<span class="keyword">const</span> QRectF
&newGeometry, <span class="keyword">const</span> QRectF &oldGeometry)

</div>

<div class="line">

<span id="l00949"></span><span class="lineno"> 949</span>{

</div>

<div class="line">

<span id="l00950"></span><span class="lineno"> 950</span>
updateVisibleItems();

</div>

<div class="line">

<span id="l00951"></span><span class="lineno"> 951</span>
<span class="keywordflow">if</span> (newGeometry.x() != oldGeometry.x())
{

</div>

<div class="line">

<span id="l00952"></span><span class="lineno"> 952</span>
layoutPinnedItems();

</div>

<div class="line">

<span id="l00953"></span><span class="lineno"> 953</span> }

</div>

<div class="line">

<span id="l00954"></span><span class="lineno"> 954</span>
QQuickItem::geometryChange(newGeometry, oldGeometry);

</div>

<div class="line">

<span id="l00955"></span><span class="lineno"> 955</span>}

</div>

<div class="line">

<span id="l00956"></span><span class="lineno"> 956</span>

</div>

<div class="line">

<span id="l00957"></span><span class="lineno">
957</span><span class="keywordtype">void</span>
ContentItem::syncItemsOrder()

</div>

<div class="line">

<span id="l00958"></span><span class="lineno"> 958</span>{

</div>

<div class="line">

<span id="l00959"></span><span class="lineno"> 959</span>
<span class="keywordflow">if</span> (m_items == childItems()) {

</div>

<div class="line">

<span id="l00960"></span><span class="lineno"> 960</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00961"></span><span class="lineno"> 961</span> }

</div>

<div class="line">

<span id="l00962"></span><span class="lineno"> 962</span>

</div>

<div class="line">

<span id="l00963"></span><span class="lineno"> 963</span> m_items =
childItems();

</div>

<div class="line">

<span id="l00964"></span><span class="lineno"> 964</span>
<span class="comment">// NOTE: polish() here sometimes gets indefinitely
delayed and items changing order isn't seen</span>

</div>

<div class="line">

<span id="l00965"></span><span class="lineno"> 965</span> layoutItems();

</div>

<div class="line">

<span id="l00966"></span><span class="lineno"> 966</span>}

</div>

<div class="line">

<span id="l00967"></span><span class="lineno"> 967</span>

</div>

<div class="line">

<span id="l00968"></span><span class="lineno">
968</span><span class="keywordtype">void</span>
ContentItem::updateRepeaterModel()

</div>

<div class="line">

<span id="l00969"></span><span class="lineno"> 969</span>{

</div>

<div class="line">

<span id="l00970"></span><span class="lineno"> 970</span>
<span class="keywordflow">if</span> (!sender()) {

</div>

<div class="line">

<span id="l00971"></span><span class="lineno"> 971</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00972"></span><span class="lineno"> 972</span> }

</div>

<div class="line">

<span id="l00973"></span><span class="lineno"> 973</span>

</div>

<div class="line">

<span id="l00974"></span><span class="lineno"> 974</span> QObject
\*modelObj =
sender()-\>property(<span class="stringliteral">"model"</span>).value\<QObject
\*\>();

</div>

<div class="line">

<span id="l00975"></span><span class="lineno"> 975</span>

</div>

<div class="line">

<span id="l00976"></span><span class="lineno"> 976</span>
<span class="keywordflow">if</span> (!modelObj) {

</div>

<div class="line">

<span id="l00977"></span><span class="lineno"> 977</span>
m_models.remove(sender());

</div>

<div class="line">

<span id="l00978"></span><span class="lineno"> 978</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00979"></span><span class="lineno"> 979</span> }

</div>

<div class="line">

<span id="l00980"></span><span class="lineno"> 980</span>

</div>

<div class="line">

<span id="l00981"></span><span class="lineno"> 981</span>
<span class="keywordflow">if</span> (m_models\[sender()\]) {

</div>

<div class="line">

<span id="l00982"></span><span class="lineno"> 982</span>
disconnect(m_models\[sender()\], <span class="keyword">nullptr</span>,
<span class="keyword">this</span>,
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00983"></span><span class="lineno"> 983</span> }

</div>

<div class="line">

<span id="l00984"></span><span class="lineno"> 984</span>

</div>

<div class="line">

<span id="l00985"></span><span class="lineno"> 985</span>
m_models\[sender()\] = modelObj;

</div>

<div class="line">

<span id="l00986"></span><span class="lineno"> 986</span>

</div>

<div class="line">

<span id="l00987"></span><span class="lineno"> 987</span>
QAbstractItemModel \*qaim = qobject_cast\<QAbstractItemModel
\*\>(modelObj);

</div>

<div class="line">

<span id="l00988"></span><span class="lineno"> 988</span>

</div>

<div class="line">

<span id="l00989"></span><span class="lineno"> 989</span>
<span class="keywordflow">if</span> (qaim) {

</div>

<div class="line">

<span id="l00990"></span><span class="lineno"> 990</span> connect(qaim,
&QAbstractItemModel::rowsMoved, <span class="keyword">this</span>,
&ContentItem::syncItemsOrder);

</div>

<div class="line">

<span id="l00991"></span><span class="lineno"> 991</span>

</div>

<div class="line">

<span id="l00992"></span><span class="lineno"> 992</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00993"></span><span class="lineno"> 993</span>
connect(modelObj, SIGNAL(childrenChanged()),
<span class="keyword">this</span>, SLOT(syncItemsOrder()));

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
997</span><span class="keywordtype">void</span>
ContentItem::connectHeader(QQuickItem \*oldHeader, QQuickItem
\*newHeader)

</div>

<div class="line">

<span id="l00998"></span><span class="lineno"> 998</span>{

</div>

<div class="line">

<span id="l00999"></span><span class="lineno"> 999</span>
<span class="keywordflow">if</span> (oldHeader) {

</div>

<div class="line">

<span id="l01000"></span><span class="lineno"> 1000</span>
disconnect(oldHeader, <span class="keyword">nullptr</span>,
<span class="keyword">this</span>,
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l01001"></span><span class="lineno"> 1001</span>
oldHeader-\>setParentItem(<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l01002"></span><span class="lineno"> 1002</span> }

</div>

<div class="line">

<span id="l01003"></span><span class="lineno"> 1003</span>
<span class="keywordflow">if</span> (newHeader) {

</div>

<div class="line">

<span id="l01004"></span><span class="lineno"> 1004</span>
connect(newHeader, &QQuickItem::heightChanged,
<span class="keyword">this</span>, &ContentItem::layoutItems);

</div>

<div class="line">

<span id="l01005"></span><span class="lineno"> 1005</span>
connect(newHeader, &QQuickItem::visibleChanged,
<span class="keyword">this</span>, &ContentItem::layoutItems);

</div>

<div class="line">

<span id="l01006"></span><span class="lineno"> 1006</span>
newHeader-\>setParentItem(m_globalHeaderParent);

</div>

<div class="line">

<span id="l01007"></span><span class="lineno"> 1007</span> }

</div>

<div class="line">

<span id="l01008"></span><span class="lineno"> 1008</span>}

</div>

<div class="line">

<span id="l01009"></span><span class="lineno"> 1009</span>

</div>

<div class="line">

<span id="l01010"></span><span class="lineno">
1010</span><span class="keywordtype">void</span>
ContentItem::connectFooter(QQuickItem \*oldFooter, QQuickItem
\*newFooter)

</div>

<div class="line">

<span id="l01011"></span><span class="lineno"> 1011</span>{

</div>

<div class="line">

<span id="l01012"></span><span class="lineno"> 1012</span>
<span class="keywordflow">if</span> (oldFooter) {

</div>

<div class="line">

<span id="l01013"></span><span class="lineno"> 1013</span>
disconnect(oldFooter, <span class="keyword">nullptr</span>,
<span class="keyword">this</span>,
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l01014"></span><span class="lineno"> 1014</span>
oldFooter-\>setParentItem(<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l01015"></span><span class="lineno"> 1015</span> }

</div>

<div class="line">

<span id="l01016"></span><span class="lineno"> 1016</span>
<span class="keywordflow">if</span> (newFooter) {

</div>

<div class="line">

<span id="l01017"></span><span class="lineno"> 1017</span>
connect(newFooter, &QQuickItem::heightChanged,
<span class="keyword">this</span>, &ContentItem::layoutItems);

</div>

<div class="line">

<span id="l01018"></span><span class="lineno"> 1018</span>
connect(newFooter, &QQuickItem::visibleChanged,
<span class="keyword">this</span>, &ContentItem::layoutItems);

</div>

<div class="line">

<span id="l01019"></span><span class="lineno"> 1019</span>
newFooter-\>setParentItem(m_globalFooterParent);

</div>

<div class="line">

<span id="l01020"></span><span class="lineno"> 1020</span> }

</div>

<div class="line">

<span id="l01021"></span><span class="lineno"> 1021</span>}

</div>

<div class="line">

<span id="l01022"></span><span class="lineno"> 1022</span>

</div>

<div class="line">

<span id="l01023"></span><span class="lineno">
1023</span>ColumnView::ColumnView(QQuickItem \*parent)

</div>

<div class="line">

<span id="l01024"></span><span class="lineno"> 1024</span> :
QQuickItem(parent)

</div>

<div class="line">

<span id="l01025"></span><span class="lineno"> 1025</span> ,
m_contentItem(nullptr)

</div>

<div class="line">

<span id="l01026"></span><span class="lineno"> 1026</span>{

</div>

<div class="line">

<span id="l01027"></span><span class="lineno"> 1027</span>
<span class="comment">// NOTE: this is to \*not\* trigger
itemChange</span>

</div>

<div class="line">

<span id="l01028"></span><span class="lineno"> 1028</span> m_contentItem
= <span class="keyword">new</span>
ContentItem(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l01029"></span><span class="lineno"> 1029</span>
<span class="comment">// Prevent interactions outside of ColumnView
bounds, and let it act as a viewport.</span>

</div>

<div class="line">

<span id="l01030"></span><span class="lineno"> 1030</span>
setClip(<span class="keyword">true</span>);

</div>

<div class="line">

<span id="l01031"></span><span class="lineno"> 1031</span>
setAcceptedMouseButtons(Qt::BackButton \| Qt::ForwardButton);

</div>

<div class="line">

<span id="l01032"></span><span class="lineno"> 1032</span>
setAcceptHoverEvents(<span class="keyword">false</span>);

</div>

<div class="line">

<span id="l01033"></span><span class="lineno"> 1033</span>
setAcceptTouchEvents(<span class="keyword">true</span>);

</div>

<div class="line">

<span id="l01034"></span><span class="lineno"> 1034</span>
setFiltersChildMouseEvents(<span class="keyword">true</span>);

</div>

<div class="line">

<span id="l01035"></span><span class="lineno"> 1035</span>

</div>

<div class="line">

<span id="l01036"></span><span class="lineno"> 1036</span>
connect(m_contentItem-\>m_slideAnim,

</div>

<div class="line">

<span id="l01037"></span><span class="lineno"> 1037</span>
&QPropertyAnimation::stateChanged,

</div>

<div class="line">

<span id="l01038"></span><span class="lineno"> 1038</span>
<span class="keyword">this</span>,

</div>

<div class="line">

<span id="l01039"></span><span class="lineno"> 1039</span>
\[<span class="keyword">this</span>\](QAbstractAnimation::State
newState, QAbstractAnimation::State oldState) {

</div>

<div class="line">

<span id="l01040"></span><span class="lineno"> 1040</span> if ((newState
== QAbstractAnimation::Running) == (oldState ==
QAbstractAnimation::Running)) {

</div>

<div class="line">

<span id="l01041"></span><span class="lineno"> 1041</span> return;

</div>

<div class="line">

<span id="l01042"></span><span class="lineno"> 1042</span> }

</div>

<div class="line">

<span id="l01043"></span><span class="lineno"> 1043</span>
<span class="comment">// If the user is still dragging, then it's still
moving as well,</span>

</div>

<div class="line">

<span id="l01044"></span><span class="lineno"> 1044</span>
<span class="comment">// even if the animation stopped</span>

</div>

<div class="line">

<span id="l01045"></span><span class="lineno"> 1045</span> m_moving =
newState == QAbstractAnimation::Running \|\| m_dragging;

</div>

<div class="line">

<span id="l01046"></span><span class="lineno"> 1046</span> Q_EMIT
movingChanged();

</div>

<div class="line">

<span id="l01047"></span><span class="lineno"> 1047</span> });

</div>

<div class="line">

<span id="l01048"></span><span class="lineno"> 1048</span>
connect(m_contentItem, &ContentItem::widthChanged,
<span class="keyword">this</span>, &ColumnView::contentWidthChanged);

</div>

<div class="line">

<span id="l01049"></span><span class="lineno"> 1049</span>
connect(m_contentItem, &ContentItem::xChanged,
<span class="keyword">this</span>, &ColumnView::contentXChanged);

</div>

<div class="line">

<span id="l01050"></span><span class="lineno"> 1050</span>

</div>

<div class="line">

<span id="l01051"></span><span class="lineno"> 1051</span>
connect(<span class="keyword">this</span>,
&ColumnView::activeFocusChanged, <span class="keyword">this</span>,
\[<span class="keyword">this</span>\]() {

</div>

<div class="line">

<span id="l01052"></span><span class="lineno"> 1052</span>
<span class="keywordflow">if</span> (hasActiveFocus() && m_currentItem)
{

</div>

<div class="line">

<span id="l01053"></span><span class="lineno"> 1053</span>
m_currentItem-\>forceActiveFocus();

</div>

<div class="line">

<span id="l01054"></span><span class="lineno"> 1054</span> }

</div>

<div class="line">

<span id="l01055"></span><span class="lineno"> 1055</span> });

</div>

<div class="line">

<span id="l01056"></span><span class="lineno"> 1056</span>
ColumnViewAttached \*attached = qobject_cast\<ColumnViewAttached
\*\>(qmlAttachedPropertiesObject\<ColumnView\>(<span class="keyword">this</span>,
<span class="keyword">true</span>));

</div>

<div class="line">

<span id="l01057"></span><span class="lineno"> 1057</span>
attached-\>setView(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l01058"></span><span class="lineno"> 1058</span> attached =
qobject_cast\<ColumnViewAttached
\*\>(qmlAttachedPropertiesObject\<ColumnView\>(m_contentItem,
<span class="keyword">true</span>));

</div>

<div class="line">

<span id="l01059"></span><span class="lineno"> 1059</span>
attached-\>setView(<span class="keyword">this</span>);

</div>

<div class="line">

<span id="l01060"></span><span class="lineno"> 1060</span>}

</div>

<div class="line">

<span id="l01061"></span><span class="lineno"> 1061</span>

</div>

<div class="line">

<span id="l01062"></span><span class="lineno">
1062</span>ColumnView::~ColumnView()

</div>

<div class="line">

<span id="l01063"></span><span class="lineno"> 1063</span>{

</div>

<div class="line">

<span id="l01064"></span><span class="lineno"> 1064</span>}

</div>

<div class="line">

<span id="l01065"></span><span class="lineno"> 1065</span>

</div>

<div class="line">

<span id="l01066"></span><span class="lineno">
1066</span><a href="classColumnView.html#aaf94770a1a88d4f6659598409b14299e"
class="code hl_enumeration">ColumnView::ColumnResizeMode</a>
<a href="classColumnView.html#ab6f43d383f23d5c2703e380253f6cb5f"
class="code hl_property">ColumnView::columnResizeMode</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l01067"></span><span class="lineno">
1067</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l01068"></span><span class="lineno"> 1068</span>
<span class="keywordflow">return</span>
m_contentItem-\>m_columnResizeMode;

</div>

<div class="line">

<span id="l01069"></span><span class="lineno"> 1069</span>}

</div>

<div class="line">

<span id="l01070"></span><span class="lineno"> 1070</span>

</div>

<div class="line">

<span id="l01071"></span><span class="lineno">
1071</span><span class="keywordtype">void</span>
ColumnView::setColumnResizeMode(ColumnResizeMode mode)

</div>

<div class="line">

<span id="l01072"></span><span class="lineno"> 1072</span>{

</div>

<div class="line">

<span id="l01073"></span><span class="lineno"> 1073</span>
<span class="keywordflow">if</span> (m_contentItem-\>m_columnResizeMode
== mode) {

</div>

<div class="line">

<span id="l01074"></span><span class="lineno"> 1074</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l01075"></span><span class="lineno"> 1075</span> }

</div>

<div class="line">

<span id="l01076"></span><span class="lineno"> 1076</span>

</div>

<div class="line">

<span id="l01077"></span><span class="lineno"> 1077</span>
m_contentItem-\>m_columnResizeMode = mode;

</div>

<div class="line">

<span id="l01078"></span><span class="lineno"> 1078</span>
<span class="keywordflow">if</span> (mode == SingleColumn &&
m_currentItem) {

</div>

<div class="line">

<span id="l01079"></span><span class="lineno"> 1079</span>
m_contentItem-\>m_viewAnchorItem = m_currentItem;

</div>

<div class="line">

<span id="l01080"></span><span class="lineno"> 1080</span> }

</div>

<div class="line">

<span id="l01081"></span><span class="lineno"> 1081</span>
m_contentItem-\>m_shouldAnimate = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l01082"></span><span class="lineno"> 1082</span> polish();

</div>

<div class="line">

<span id="l01083"></span><span class="lineno"> 1083</span> Q_EMIT
columnResizeModeChanged();

</div>

<div class="line">

<span id="l01084"></span><span class="lineno"> 1084</span>}

</div>

<div class="line">

<span id="l01085"></span><span class="lineno"> 1085</span>

</div>

<div class="line">

<span id="l01086"></span><span class="lineno"> 1086</span>qreal
<a href="classColumnView.html#a995d13cfc763b980d86d740e7e07fc4f"
class="code hl_property">ColumnView::columnWidth</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l01087"></span><span class="lineno">
1087</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l01088"></span><span class="lineno"> 1088</span>
<span class="keywordflow">return</span> m_contentItem-\>m_columnWidth;

</div>

<div class="line">

<span id="l01089"></span><span class="lineno"> 1089</span>}

</div>

<div class="line">

<span id="l01090"></span><span class="lineno"> 1090</span>

</div>

<div class="line">

<span id="l01091"></span><span class="lineno">
1091</span><span class="keywordtype">void</span>
ColumnView::setColumnWidth(qreal width)

</div>

<div class="line">

<span id="l01092"></span><span class="lineno"> 1092</span>{

</div>

<div class="line">

<span id="l01093"></span><span class="lineno"> 1093</span>
<span class="comment">// Always forget the internal binding when the
user sets anything, even the same value</span>

</div>

<div class="line">

<span id="l01094"></span><span class="lineno"> 1094</span>
disconnect(QmlComponentsPoolSingleton::instance(qmlEngine(<span class="keyword">this</span>)),
&QmlComponentsPool::gridUnitChanged, <span class="keyword">this</span>,
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l01095"></span><span class="lineno"> 1095</span>

</div>

<div class="line">

<span id="l01096"></span><span class="lineno"> 1096</span>
<span class="keywordflow">if</span> (m_contentItem-\>m_columnWidth ==
width) {

</div>

<div class="line">

<span id="l01097"></span><span class="lineno"> 1097</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l01098"></span><span class="lineno"> 1098</span> }

</div>

<div class="line">

<span id="l01099"></span><span class="lineno"> 1099</span>

</div>

<div class="line">

<span id="l01100"></span><span class="lineno"> 1100</span>
m_contentItem-\>m_columnWidth = width;

</div>

<div class="line">

<span id="l01101"></span><span class="lineno"> 1101</span>
m_contentItem-\>m_shouldAnimate = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l01102"></span><span class="lineno"> 1102</span> polish();

</div>

<div class="line">

<span id="l01103"></span><span class="lineno"> 1103</span> Q_EMIT
columnWidthChanged();

</div>

<div class="line">

<span id="l01104"></span><span class="lineno"> 1104</span>}

</div>

<div class="line">

<span id="l01105"></span><span class="lineno"> 1105</span>

</div>

<div class="line">

<span id="l01106"></span><span class="lineno">
1106</span><span class="keywordtype">int</span>
<a href="classColumnView.html#a4c3b07207020d9a3d8817902556c1082"
class="code hl_property">ColumnView::currentIndex</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l01107"></span><span class="lineno">
1107</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l01108"></span><span class="lineno"> 1108</span>
<span class="keywordflow">return</span> m_currentIndex;

</div>

<div class="line">

<span id="l01109"></span><span class="lineno"> 1109</span>}

</div>

<div class="line">

<span id="l01110"></span><span class="lineno"> 1110</span>

</div>

<div class="line">

<span id="l01111"></span><span class="lineno">
1111</span><span class="keywordtype">void</span>
ColumnView::setCurrentIndex(<span class="keywordtype">int</span> index)

</div>

<div class="line">

<span id="l01112"></span><span class="lineno"> 1112</span>{

</div>

<div class="line">

<span id="l01113"></span><span class="lineno"> 1113</span>
<span class="keywordflow">if</span> (m_currentIndex == index \|\| index
\< -1 \|\| index \>= m_contentItem-\>m_items.count()) {

</div>

<div class="line">

<span id="l01114"></span><span class="lineno"> 1114</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l01115"></span><span class="lineno"> 1115</span> }

</div>

<div class="line">

<span id="l01116"></span><span class="lineno"> 1116</span>

</div>

<div class="line">

<span id="l01117"></span><span class="lineno"> 1117</span>
m_currentIndex = index;

</div>

<div class="line">

<span id="l01118"></span><span class="lineno"> 1118</span>

</div>

<div class="line">

<span id="l01119"></span><span class="lineno"> 1119</span>
<span class="keywordflow">if</span> (index == -1) {

</div>

<div class="line">

<span id="l01120"></span><span class="lineno"> 1120</span>
m_currentItem.clear();

</div>

<div class="line">

<span id="l01121"></span><span class="lineno"> 1121</span>

</div>

<div class="line">

<span id="l01122"></span><span class="lineno"> 1122</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l01123"></span><span class="lineno"> 1123</span> m_currentItem
= m_contentItem-\>m_items\[index\];

</div>

<div class="line">

<span id="l01124"></span><span class="lineno"> 1124</span>
Q_ASSERT(m_currentItem);

</div>

<div class="line">

<span id="l01125"></span><span class="lineno"> 1125</span>
m_currentItem-\>forceActiveFocus();

</div>

<div class="line">

<span id="l01126"></span><span class="lineno"> 1126</span>

</div>

<div class="line">

<span id="l01127"></span><span class="lineno"> 1127</span>
<span class="comment">// If the current item is not on view,
scroll</span>

</div>

<div class="line">

<span id="l01128"></span><span class="lineno"> 1128</span> QRectF
mappedCurrent =
m_currentItem-\>mapRectToItem(<span class="keyword">this</span>,
QRectF(QPointF(0, 0), m_currentItem-\>size()));

</div>

<div class="line">

<span id="l01129"></span><span class="lineno"> 1129</span>

</div>

<div class="line">

<span id="l01130"></span><span class="lineno"> 1130</span>
<span class="keywordflow">if</span>
(m_contentItem-\>m_slideAnim-\>state() == QAbstractAnimation::Running) {

</div>

<div class="line">

<span id="l01131"></span><span class="lineno"> 1131</span>
mappedCurrent.moveLeft(mappedCurrent.left() + m_contentItem-\>x() +
m_contentItem-\>m_slideAnim-\>endValue().toInt());

</div>

<div class="line">

<span id="l01132"></span><span class="lineno"> 1132</span> }

</div>

<div class="line">

<span id="l01133"></span><span class="lineno"> 1133</span>

</div>

<div class="line">

<span id="l01134"></span><span class="lineno"> 1134</span>
ColumnViewAttached \*attached = qobject_cast\<ColumnViewAttached
\*\>(qmlAttachedPropertiesObject\<ColumnView\>(m_currentItem,
<span class="keyword">true</span>));

</div>

<div class="line">

<span id="l01135"></span><span class="lineno"> 1135</span>

</div>

<div class="line">

<span id="l01136"></span><span class="lineno"> 1136</span> QRectF
contentsRect(attached-\>isPinned() ? 0 :
m_contentItem-\>m_leftPinnedSpace,

</div>

<div class="line">

<span id="l01137"></span><span class="lineno"> 1137</span> 0,

</div>

<div class="line">

<span id="l01138"></span><span class="lineno"> 1138</span> width() -
m_contentItem-\>m_rightPinnedSpace - m_contentItem-\>m_leftPinnedSpace,

</div>

<div class="line">

<span id="l01139"></span><span class="lineno"> 1139</span> height());

</div>

<div class="line">

<span id="l01140"></span><span class="lineno"> 1140</span>

</div>

<div class="line">

<span id="l01141"></span><span class="lineno"> 1141</span>
<span class="keywordflow">if</span> (!m_dragging) {

</div>

<div class="line">

<span id="l01142"></span><span class="lineno"> 1142</span>
<span class="keywordflow">if</span>
(!contentsRect.contains(mappedCurrent)) {

</div>

<div class="line">

<span id="l01143"></span><span class="lineno"> 1143</span>
m_contentItem-\>m_viewAnchorItem = m_currentItem;

</div>

<div class="line">

<span id="l01144"></span><span class="lineno"> 1144</span>
<span class="keywordflow">if</span> (qApp-\>layoutDirection() ==
Qt::RightToLeft) {

</div>

<div class="line">

<span id="l01145"></span><span class="lineno"> 1145</span>
m_contentItem-\>animateX(-m_contentItem-\>itemXinLayout(m_currentItem) -
m_currentItem-\>width() + width());

</div>

<div class="line">

<span id="l01146"></span><span class="lineno"> 1146</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l01147"></span><span class="lineno"> 1147</span>
m_contentItem-\>animateX(-m_contentItem-\>itemXinLayout(m_currentItem) +
m_contentItem-\>m_leftPinnedSpace);

</div>

<div class="line">

<span id="l01148"></span><span class="lineno"> 1148</span> }

</div>

<div class="line">

<span id="l01149"></span><span class="lineno"> 1149</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l01150"></span><span class="lineno"> 1150</span>
m_contentItem-\>snapToItem();

</div>

<div class="line">

<span id="l01151"></span><span class="lineno"> 1151</span> m_dragging =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l01152"></span><span class="lineno"> 1152</span> }

</div>

<div class="line">

<span id="l01153"></span><span class="lineno"> 1153</span> }

</div>

<div class="line">

<span id="l01154"></span><span class="lineno"> 1154</span> }

</div>

<div class="line">

<span id="l01155"></span><span class="lineno"> 1155</span>

</div>

<div class="line">

<span id="l01156"></span><span class="lineno"> 1156</span> Q_EMIT
currentIndexChanged();

</div>

<div class="line">

<span id="l01157"></span><span class="lineno"> 1157</span> Q_EMIT
currentItemChanged();

</div>

<div class="line">

<span id="l01158"></span><span class="lineno"> 1158</span>}

</div>

<div class="line">

<span id="l01159"></span><span class="lineno"> 1159</span>

</div>

<div class="line">

<span id="l01160"></span><span class="lineno"> 1160</span>QQuickItem
\*<a href="classColumnView.html#a9e65342b72219eed9fa582dcbd8cb199"
class="code hl_property">ColumnView::currentItem</a>()

</div>

<div class="line">

<span id="l01161"></span><span class="lineno"> 1161</span>{

</div>

<div class="line">

<span id="l01162"></span><span class="lineno"> 1162</span>
<span class="keywordflow">return</span> m_currentItem;

</div>

<div class="line">

<span id="l01163"></span><span class="lineno"> 1163</span>}

</div>

<div class="line">

<span id="l01164"></span><span class="lineno"> 1164</span>

</div>

<div class="line">

<span id="l01165"></span><span class="lineno">
1165</span>QList\<QQuickItem \*\>
<a href="classColumnView.html#a9ac3385823de1e5f350daac2f70b14bb"
class="code hl_property">ColumnView::visibleItems</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l01166"></span><span class="lineno">
1166</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l01167"></span><span class="lineno"> 1167</span>
<span class="keywordflow">return</span> m_contentItem-\>m_visibleItems;

</div>

<div class="line">

<span id="l01168"></span><span class="lineno"> 1168</span>}

</div>

<div class="line">

<span id="l01169"></span><span class="lineno"> 1169</span>

</div>

<div class="line">

<span id="l01170"></span><span class="lineno"> 1170</span>QQuickItem
\*<a href="classColumnView.html#ae6052544b813fc360c9c470a238c8289"
class="code hl_property">ColumnView::leadingVisibleItem</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l01171"></span><span class="lineno">
1171</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l01172"></span><span class="lineno"> 1172</span>
<span class="keywordflow">if</span>
(m_contentItem-\>m_visibleItems.isEmpty()) {

</div>

<div class="line">

<span id="l01173"></span><span class="lineno"> 1173</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l01174"></span><span class="lineno"> 1174</span> }

</div>

<div class="line">

<span id="l01175"></span><span class="lineno"> 1175</span>

</div>

<div class="line">

<span id="l01176"></span><span class="lineno"> 1176</span>
<span class="keywordflow">return</span>
m_contentItem-\>m_visibleItems.first();

</div>

<div class="line">

<span id="l01177"></span><span class="lineno"> 1177</span>}

</div>

<div class="line">

<span id="l01178"></span><span class="lineno"> 1178</span>

</div>

<div class="line">

<span id="l01179"></span><span class="lineno"> 1179</span>QQuickItem
\*<a href="classColumnView.html#a635e157840722a9e4fae53aaf5f80c57"
class="code hl_property">ColumnView::trailingVisibleItem</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l01180"></span><span class="lineno">
1180</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l01181"></span><span class="lineno"> 1181</span>
<span class="keywordflow">if</span>
(m_contentItem-\>m_visibleItems.isEmpty()) {

</div>

<div class="line">

<span id="l01182"></span><span class="lineno"> 1182</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l01183"></span><span class="lineno"> 1183</span> }

</div>

<div class="line">

<span id="l01184"></span><span class="lineno"> 1184</span>

</div>

<div class="line">

<span id="l01185"></span><span class="lineno"> 1185</span>
<span class="keywordflow">return</span> qobject_cast\<QQuickItem
\*\>(m_contentItem-\>m_visibleItems.last());

</div>

<div class="line">

<span id="l01186"></span><span class="lineno"> 1186</span>}

</div>

<div class="line">

<span id="l01187"></span><span class="lineno"> 1187</span>

</div>

<div class="line">

<span id="l01188"></span><span class="lineno">
1188</span><span class="keywordtype">int</span>
<a href="classColumnView.html#a7285f0dcaba938b295e88b2fbd3899aa"
class="code hl_property">ColumnView::count</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l01189"></span><span class="lineno">
1189</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l01190"></span><span class="lineno"> 1190</span>
<span class="keywordflow">return</span> m_contentItem-\>m_items.count();

</div>

<div class="line">

<span id="l01191"></span><span class="lineno"> 1191</span>}

</div>

<div class="line">

<span id="l01192"></span><span class="lineno"> 1192</span>

</div>

<div class="line">

<span id="l01193"></span><span class="lineno"> 1193</span>qreal
<a href="classColumnView.html#a7143b1064876e9b13917074ab73c18c2"
class="code hl_property">ColumnView::topPadding</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l01194"></span><span class="lineno">
1194</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l01195"></span><span class="lineno"> 1195</span>
<span class="keywordflow">return</span> m_topPadding;

</div>

<div class="line">

<span id="l01196"></span><span class="lineno"> 1196</span>}

</div>

<div class="line">

<span id="l01197"></span><span class="lineno"> 1197</span>

</div>

<div class="line">

<span id="l01198"></span><span class="lineno">
1198</span><span class="keywordtype">void</span>
ColumnView::setTopPadding(qreal padding)

</div>

<div class="line">

<span id="l01199"></span><span class="lineno"> 1199</span>{

</div>

<div class="line">

<span id="l01200"></span><span class="lineno"> 1200</span>
<span class="keywordflow">if</span> (padding == m_topPadding) {

</div>

<div class="line">

<span id="l01201"></span><span class="lineno"> 1201</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l01202"></span><span class="lineno"> 1202</span> }

</div>

<div class="line">

<span id="l01203"></span><span class="lineno"> 1203</span>

</div>

<div class="line">

<span id="l01204"></span><span class="lineno"> 1204</span> m_topPadding
= padding;

</div>

<div class="line">

<span id="l01205"></span><span class="lineno"> 1205</span> polish();

</div>

<div class="line">

<span id="l01206"></span><span class="lineno"> 1206</span> Q_EMIT
topPaddingChanged();

</div>

<div class="line">

<span id="l01207"></span><span class="lineno"> 1207</span>}

</div>

<div class="line">

<span id="l01208"></span><span class="lineno"> 1208</span>

</div>

<div class="line">

<span id="l01209"></span><span class="lineno"> 1209</span>qreal
<a href="classColumnView.html#ab46e5b4ef9c5dbc59b808a19331509a0"
class="code hl_property">ColumnView::bottomPadding</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l01210"></span><span class="lineno">
1210</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l01211"></span><span class="lineno"> 1211</span>
<span class="keywordflow">return</span> m_bottomPadding;

</div>

<div class="line">

<span id="l01212"></span><span class="lineno"> 1212</span>}

</div>

<div class="line">

<span id="l01213"></span><span class="lineno"> 1213</span>

</div>

<div class="line">

<span id="l01214"></span><span class="lineno">
1214</span><span class="keywordtype">void</span>
ColumnView::setBottomPadding(qreal padding)

</div>

<div class="line">

<span id="l01215"></span><span class="lineno"> 1215</span>{

</div>

<div class="line">

<span id="l01216"></span><span class="lineno"> 1216</span>
<span class="keywordflow">if</span> (padding == m_bottomPadding) {

</div>

<div class="line">

<span id="l01217"></span><span class="lineno"> 1217</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l01218"></span><span class="lineno"> 1218</span> }

</div>

<div class="line">

<span id="l01219"></span><span class="lineno"> 1219</span>

</div>

<div class="line">

<span id="l01220"></span><span class="lineno"> 1220</span>
m_bottomPadding = padding;

</div>

<div class="line">

<span id="l01221"></span><span class="lineno"> 1221</span> polish();

</div>

<div class="line">

<span id="l01222"></span><span class="lineno"> 1222</span> Q_EMIT
bottomPaddingChanged();

</div>

<div class="line">

<span id="l01223"></span><span class="lineno"> 1223</span>}

</div>

<div class="line">

<span id="l01224"></span><span class="lineno"> 1224</span>

</div>

<div class="line">

<span id="l01225"></span><span class="lineno"> 1225</span>QQuickItem
\*<a href="classColumnView.html#a48d969346d02b4936ba322248dfbb9df"
class="code hl_property">ColumnView::contentItem</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l01226"></span><span class="lineno">
1226</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l01227"></span><span class="lineno"> 1227</span>
<span class="keywordflow">return</span> m_contentItem;

</div>

<div class="line">

<span id="l01228"></span><span class="lineno"> 1228</span>}

</div>

<div class="line">

<span id="l01229"></span><span class="lineno"> 1229</span>

</div>

<div class="line">

<span id="l01230"></span><span class="lineno">
1230</span><span class="keywordtype">int</span>
<a href="classColumnView.html#aba42d955c58e79b65cacf4e3d75f247d"
class="code hl_property">ColumnView::scrollDuration</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l01231"></span><span class="lineno">
1231</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l01232"></span><span class="lineno"> 1232</span>
<span class="keywordflow">return</span>
m_contentItem-\>m_slideAnim-\>duration();

</div>

<div class="line">

<span id="l01233"></span><span class="lineno"> 1233</span>}

</div>

<div class="line">

<span id="l01234"></span><span class="lineno"> 1234</span>

</div>

<div class="line">

<span id="l01235"></span><span class="lineno">
1235</span><span class="keywordtype">void</span>
ColumnView::setScrollDuration(<span class="keywordtype">int</span>
duration)

</div>

<div class="line">

<span id="l01236"></span><span class="lineno"> 1236</span>{

</div>

<div class="line">

<span id="l01237"></span><span class="lineno"> 1237</span>
disconnect(QmlComponentsPoolSingleton::instance(qmlEngine(<span class="keyword">this</span>)),
&QmlComponentsPool::longDurationChanged,
<span class="keyword">this</span>,
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l01238"></span><span class="lineno"> 1238</span>

</div>

<div class="line">

<span id="l01239"></span><span class="lineno"> 1239</span>
<span class="keywordflow">if</span>
(m_contentItem-\>m_slideAnim-\>duration() == duration) {

</div>

<div class="line">

<span id="l01240"></span><span class="lineno"> 1240</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l01241"></span><span class="lineno"> 1241</span> }

</div>

<div class="line">

<span id="l01242"></span><span class="lineno"> 1242</span>

</div>

<div class="line">

<span id="l01243"></span><span class="lineno"> 1243</span>
m_contentItem-\>m_slideAnim-\>setDuration(duration);

</div>

<div class="line">

<span id="l01244"></span><span class="lineno"> 1244</span> Q_EMIT
scrollDurationChanged();

</div>

<div class="line">

<span id="l01245"></span><span class="lineno"> 1245</span>}

</div>

<div class="line">

<span id="l01246"></span><span class="lineno"> 1246</span>

</div>

<div class="line">

<span id="l01247"></span><span class="lineno">
1247</span><span class="keywordtype">bool</span>
<a href="classColumnView.html#aeff9803970fe3c9d0b24191fccb8db89"
class="code hl_property">ColumnView::separatorVisible</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l01248"></span><span class="lineno">
1248</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l01249"></span><span class="lineno"> 1249</span>
<span class="keywordflow">return</span> m_separatorVisible;

</div>

<div class="line">

<span id="l01250"></span><span class="lineno"> 1250</span>}

</div>

<div class="line">

<span id="l01251"></span><span class="lineno"> 1251</span>

</div>

<div class="line">

<span id="l01252"></span><span class="lineno">
1252</span><span class="keywordtype">void</span>
ColumnView::setSeparatorVisible(<span class="keywordtype">bool</span>
visible)

</div>

<div class="line">

<span id="l01253"></span><span class="lineno"> 1253</span>{

</div>

<div class="line">

<span id="l01254"></span><span class="lineno"> 1254</span>
<span class="keywordflow">if</span> (visible == m_separatorVisible) {

</div>

<div class="line">

<span id="l01255"></span><span class="lineno"> 1255</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l01256"></span><span class="lineno"> 1256</span> }

</div>

<div class="line">

<span id="l01257"></span><span class="lineno"> 1257</span>

</div>

<div class="line">

<span id="l01258"></span><span class="lineno"> 1258</span>
m_separatorVisible = visible;

</div>

<div class="line">

<span id="l01259"></span><span class="lineno"> 1259</span>

</div>

<div class="line">

<span id="l01260"></span><span class="lineno"> 1260</span> Q_EMIT
separatorVisibleChanged();

</div>

<div class="line">

<span id="l01261"></span><span class="lineno"> 1261</span>}

</div>

<div class="line">

<span id="l01262"></span><span class="lineno"> 1262</span>

</div>

<div class="line">

<span id="l01263"></span><span class="lineno">
1263</span><span class="keywordtype">bool</span>
<a href="classColumnView.html#abe422a2f9ef3883660bb1cc28371318c"
class="code hl_property">ColumnView::dragging</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l01264"></span><span class="lineno">
1264</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l01265"></span><span class="lineno"> 1265</span>
<span class="keywordflow">return</span> m_dragging;

</div>

<div class="line">

<span id="l01266"></span><span class="lineno"> 1266</span>}

</div>

<div class="line">

<span id="l01267"></span><span class="lineno"> 1267</span>

</div>

<div class="line">

<span id="l01268"></span><span class="lineno">
1268</span><span class="keywordtype">bool</span>
<a href="classColumnView.html#a228f3a81dbc8872a6192071b45fe5373"
class="code hl_property">ColumnView::moving</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l01269"></span><span class="lineno">
1269</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l01270"></span><span class="lineno"> 1270</span>
<span class="keywordflow">return</span> m_moving;

</div>

<div class="line">

<span id="l01271"></span><span class="lineno"> 1271</span>}

</div>

<div class="line">

<span id="l01272"></span><span class="lineno"> 1272</span>

</div>

<div class="line">

<span id="l01273"></span><span class="lineno"> 1273</span>qreal
<a href="classColumnView.html#ac65602c500ccffadbcc249fa00adee1f"
class="code hl_property">ColumnView::contentWidth</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l01274"></span><span class="lineno">
1274</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l01275"></span><span class="lineno"> 1275</span>
<span class="keywordflow">return</span> m_contentItem-\>width();

</div>

<div class="line">

<span id="l01276"></span><span class="lineno"> 1276</span>}

</div>

<div class="line">

<span id="l01277"></span><span class="lineno"> 1277</span>

</div>

<div class="line">

<span id="l01278"></span><span class="lineno"> 1278</span>qreal
<a href="classColumnView.html#a9f76ac086056cb803ff3b3fb6b300138"
class="code hl_property">ColumnView::contentX</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l01279"></span><span class="lineno">
1279</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l01280"></span><span class="lineno"> 1280</span>
<span class="keywordflow">return</span> -m_contentItem-\>x();

</div>

<div class="line">

<span id="l01281"></span><span class="lineno"> 1281</span>}

</div>

<div class="line">

<span id="l01282"></span><span class="lineno"> 1282</span>

</div>

<div class="line">

<span id="l01283"></span><span class="lineno">
1283</span><span class="keywordtype">void</span>
ColumnView::setContentX(qreal x)<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l01284"></span><span class="lineno">
1284</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l01285"></span><span class="lineno"> 1285</span>
m_contentItem-\>setX(qRound(-x));

</div>

<div class="line">

<span id="l01286"></span><span class="lineno"> 1286</span>}

</div>

<div class="line">

<span id="l01287"></span><span class="lineno"> 1287</span>

</div>

<div class="line">

<span id="l01288"></span><span class="lineno">
1288</span><span class="keywordtype">bool</span>
<a href="classColumnView.html#aef0283f72dee7a0b47b9e2652f19bf54"
class="code hl_property">ColumnView::interactive</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l01289"></span><span class="lineno">
1289</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l01290"></span><span class="lineno"> 1290</span>
<span class="keywordflow">return</span> m_interactive;

</div>

<div class="line">

<span id="l01291"></span><span class="lineno"> 1291</span>}

</div>

<div class="line">

<span id="l01292"></span><span class="lineno"> 1292</span>

</div>

<div class="line">

<span id="l01293"></span><span class="lineno">
1293</span><span class="keywordtype">void</span>
ColumnView::setInteractive(<span class="keywordtype">bool</span>
interactive)

</div>

<div class="line">

<span id="l01294"></span><span class="lineno"> 1294</span>{

</div>

<div class="line">

<span id="l01295"></span><span class="lineno"> 1295</span>
<span class="keywordflow">if</span> (m_interactive ==
<a href="classColumnView.html#aef0283f72dee7a0b47b9e2652f19bf54"
class="code hl_property">interactive</a>) {

</div>

<div class="line">

<span id="l01296"></span><span class="lineno"> 1296</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l01297"></span><span class="lineno"> 1297</span> }

</div>

<div class="line">

<span id="l01298"></span><span class="lineno"> 1298</span>

</div>

<div class="line">

<span id="l01299"></span><span class="lineno"> 1299</span> m_interactive
= <a href="classColumnView.html#aef0283f72dee7a0b47b9e2652f19bf54"
class="code hl_property">interactive</a>;

</div>

<div class="line">

<span id="l01300"></span><span class="lineno"> 1300</span>

</div>

<div class="line">

<span id="l01301"></span><span class="lineno"> 1301</span>
<span class="keywordflow">if</span> (!m_interactive) {

</div>

<div class="line">

<span id="l01302"></span><span class="lineno"> 1302</span>
m_contentItem-\>snapToItem();

</div>

<div class="line">

<span id="l01303"></span><span class="lineno"> 1303</span>

</div>

<div class="line">

<span id="l01304"></span><span class="lineno"> 1304</span>
<span class="keywordflow">if</span> (m_dragging) {

</div>

<div class="line">

<span id="l01305"></span><span class="lineno"> 1305</span> m_dragging =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l01306"></span><span class="lineno"> 1306</span> Q_EMIT
draggingChanged();

</div>

<div class="line">

<span id="l01307"></span><span class="lineno"> 1307</span> }

</div>

<div class="line">

<span id="l01308"></span><span class="lineno"> 1308</span>

</div>

<div class="line">

<span id="l01309"></span><span class="lineno"> 1309</span>
setKeepMouseGrab(<span class="keyword">false</span>);

</div>

<div class="line">

<span id="l01310"></span><span class="lineno"> 1310</span> }

</div>

<div class="line">

<span id="l01311"></span><span class="lineno"> 1311</span>

</div>

<div class="line">

<span id="l01312"></span><span class="lineno"> 1312</span> Q_EMIT
interactiveChanged();

</div>

<div class="line">

<span id="l01313"></span><span class="lineno"> 1313</span>}

</div>

<div class="line">

<span id="l01314"></span><span class="lineno"> 1314</span>

</div>

<div class="line">

<span id="l01315"></span><span class="lineno">
1315</span><span class="keywordtype">bool</span>
<a href="classColumnView.html#ad5445d93b4a33dd1491cca1287cdb700"
class="code hl_property">ColumnView::acceptsMouse</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l01316"></span><span class="lineno">
1316</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l01317"></span><span class="lineno"> 1317</span>
<span class="keywordflow">return</span> m_acceptsMouse;

</div>

<div class="line">

<span id="l01318"></span><span class="lineno"> 1318</span>}

</div>

<div class="line">

<span id="l01319"></span><span class="lineno"> 1319</span>

</div>

<div class="line">

<span id="l01320"></span><span class="lineno">
1320</span><span class="keywordtype">void</span>
ColumnView::setAcceptsMouse(<span class="keywordtype">bool</span>
accepts)

</div>

<div class="line">

<span id="l01321"></span><span class="lineno"> 1321</span>{

</div>

<div class="line">

<span id="l01322"></span><span class="lineno"> 1322</span>
<span class="keywordflow">if</span> (m_acceptsMouse == accepts) {

</div>

<div class="line">

<span id="l01323"></span><span class="lineno"> 1323</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l01324"></span><span class="lineno"> 1324</span> }

</div>

<div class="line">

<span id="l01325"></span><span class="lineno"> 1325</span>

</div>

<div class="line">

<span id="l01326"></span><span class="lineno"> 1326</span>
m_acceptsMouse = accepts;

</div>

<div class="line">

<span id="l01327"></span><span class="lineno"> 1327</span>

</div>

<div class="line">

<span id="l01328"></span><span class="lineno"> 1328</span> Q_EMIT
acceptsMouseChanged();

</div>

<div class="line">

<span id="l01329"></span><span class="lineno"> 1329</span>}

</div>

<div class="line">

<span id="l01330"></span><span class="lineno"> 1330</span>

</div>

<div id="foldopen01331" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l01331"></span><span class="lineno">
<a href="classColumnView.html#a7f2e27c3699eb1903702e182b9141d7b"
class="line">1331</a></span><span class="keywordtype">void</span>
<a href="classColumnView.html#a7f2e27c3699eb1903702e182b9141d7b"
class="code hl_slot">ColumnView::addItem</a>(QQuickItem \*item)

</div>

<div class="line">

<span id="l01332"></span><span class="lineno"> 1332</span>{

</div>

<div class="line">

<span id="l01333"></span><span class="lineno"> 1333</span>
<a href="classColumnView.html#aeaa28a63c5c9d594d8ad1b6c68c113cb"
class="code hl_slot">insertItem</a>(m_contentItem-\>m_items.length(),
item);

</div>

<div class="line">

<span id="l01334"></span><span class="lineno"> 1334</span>}

</div>

</div>

<div class="line">

<span id="l01335"></span><span class="lineno"> 1335</span>

</div>

<div id="foldopen01336" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l01336"></span><span class="lineno">
<a href="classColumnView.html#aeaa28a63c5c9d594d8ad1b6c68c113cb"
class="line">1336</a></span><span class="keywordtype">void</span>
<a href="classColumnView.html#aeaa28a63c5c9d594d8ad1b6c68c113cb"
class="code hl_slot">ColumnView::insertItem</a>(<span class="keywordtype">int</span>
pos, QQuickItem \*item)

</div>

<div class="line">

<span id="l01337"></span><span class="lineno"> 1337</span>{

</div>

<div class="line">

<span id="l01338"></span><span class="lineno"> 1338</span>
<span class="keywordflow">if</span> (!item \|\|
m_contentItem-\>m_items.contains(item)) {

</div>

<div class="line">

<span id="l01339"></span><span class="lineno"> 1339</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l01340"></span><span class="lineno"> 1340</span> }

</div>

<div class="line">

<span id="l01341"></span><span class="lineno"> 1341</span>

</div>

<div class="line">

<span id="l01342"></span><span class="lineno"> 1342</span>
<span class="comment">// If there was a pop animation in progress of
this item</span>

</div>

<div class="line">

<span id="l01343"></span><span class="lineno"> 1343</span>
<span class="comment">// and the item is back in, remove it from
m_disappearingItems</span>

</div>

<div class="line">

<span id="l01344"></span><span class="lineno"> 1344</span>
<span class="keywordflow">if</span>
(m_contentItem-\>m_disappearingItems.contains(item)) {

</div>

<div class="line">

<span id="l01345"></span><span class="lineno"> 1345</span>
m_contentItem-\>m_disappearingItems.removeAll(item);

</div>

<div class="line">

<span id="l01346"></span><span class="lineno"> 1346</span> }

</div>

<div class="line">

<span id="l01347"></span><span class="lineno"> 1347</span>

</div>

<div class="line">

<span id="l01348"></span><span class="lineno"> 1348</span>
item-\>setVisible(<span class="keyword">true</span>);

</div>

<div class="line">

<span id="l01349"></span><span class="lineno"> 1349</span>
m_contentItem-\>m_items.insert(qBound(0, pos,
m_contentItem-\>m_items.length()), item);

</div>

<div class="line">

<span id="l01350"></span><span class="lineno"> 1350</span>
<span class="keywordflow">if</span> (!m_contentData.contains(item)) {

</div>

<div class="line">

<span id="l01351"></span><span class="lineno"> 1351</span>
m_contentData.append(item);

</div>

<div class="line">

<span id="l01352"></span><span class="lineno"> 1352</span> }

</div>

<div class="line">

<span id="l01353"></span><span class="lineno"> 1353</span>

</div>

<div class="line">

<span id="l01354"></span><span class="lineno"> 1354</span> connect(item,
&QObject::destroyed, m_contentItem, \[<span class="keyword">this</span>,
item\]() {

</div>

<div class="line">

<span id="l01355"></span><span class="lineno"> 1355</span>
<a href="classColumnView.html#a1aab83c4d73cee96e591e8134827b9ca"
class="code hl_function">removeItem</a>(item);

</div>

<div class="line">

<span id="l01356"></span><span class="lineno"> 1356</span> });

</div>

<div class="line">

<span id="l01357"></span><span class="lineno"> 1357</span>
ColumnViewAttached \*attached = qobject_cast\<ColumnViewAttached
\*\>(qmlAttachedPropertiesObject\<ColumnView\>(item,
<span class="keyword">true</span>));

</div>

<div class="line">

<span id="l01358"></span><span class="lineno"> 1358</span>
attached-\>setOriginalParent(item-\>parentItem());

</div>

<div class="line">

<span id="l01359"></span><span class="lineno"> 1359</span>
attached-\>setShouldDeleteOnRemove(item-\>parentItem() ==
<span class="keyword">nullptr</span> &&
QQmlEngine::objectOwnership(item) == QQmlEngine::JavaScriptOwnership);

</div>

<div class="line">

<span id="l01360"></span><span class="lineno"> 1360</span>
item-\>setParentItem(m_contentItem);

</div>

<div class="line">

<span id="l01361"></span><span class="lineno"> 1361</span> connect(item,
&QQuickItem::implicitWidthChanged, <span class="keyword">this</span>,
&ColumnView::polish);

</div>

<div class="line">

<span id="l01362"></span><span class="lineno"> 1362</span>

</div>

<div class="line">

<span id="l01363"></span><span class="lineno"> 1363</span>
item-\>forceActiveFocus();

</div>

<div class="line">

<span id="l01364"></span><span class="lineno"> 1364</span>

</div>

<div class="line">

<span id="l01365"></span><span class="lineno"> 1365</span>
<span class="keywordflow">if</span> (attached-\>globalHeader()) {

</div>

<div class="line">

<span id="l01366"></span><span class="lineno"> 1366</span>
m_contentItem-\>connectHeader(<span class="keyword">nullptr</span>,
attached-\>globalHeader());

</div>

<div class="line">

<span id="l01367"></span><span class="lineno"> 1367</span> }

</div>

<div class="line">

<span id="l01368"></span><span class="lineno"> 1368</span>
<span class="keywordflow">if</span> (attached-\>globalFooter()) {

</div>

<div class="line">

<span id="l01369"></span><span class="lineno"> 1369</span>
m_contentItem-\>connectFooter(<span class="keyword">nullptr</span>,
attached-\>globalFooter());

</div>

<div class="line">

<span id="l01370"></span><span class="lineno"> 1370</span> }

</div>

<div class="line">

<span id="l01371"></span><span class="lineno"> 1371</span>
connect(attached, &ColumnViewAttached::globalHeaderChanged,
m_contentItem, &ContentItem::connectHeader);

</div>

<div class="line">

<span id="l01372"></span><span class="lineno"> 1372</span>
connect(attached, &ColumnViewAttached::globalFooterChanged,
m_contentItem, &ContentItem::connectFooter);

</div>

<div class="line">

<span id="l01373"></span><span class="lineno"> 1373</span>

</div>

<div class="line">

<span id="l01374"></span><span class="lineno"> 1374</span>
<span class="keywordflow">if</span>
(attached-\>interactiveResizeEnabled()) {

</div>

<div class="line">

<span id="l01375"></span><span class="lineno"> 1375</span>
<span class="keyword">const</span> qreal preferredWidth =
m_state.value(pos);

</div>

<div class="line">

<span id="l01376"></span><span class="lineno"> 1376</span>
<span class="keywordflow">if</span> (preferredWidth \> 0) {

</div>

<div class="line">

<span id="l01377"></span><span class="lineno"> 1377</span>
attached-\>setPreferredWidth(preferredWidth);

</div>

<div class="line">

<span id="l01378"></span><span class="lineno"> 1378</span> }

</div>

<div class="line">

<span id="l01379"></span><span class="lineno"> 1379</span> }

</div>

<div class="line">

<span id="l01380"></span><span class="lineno"> 1380</span>
<span class="comment">// Animate shift to new item.</span>

</div>

<div class="line">

<span id="l01381"></span><span class="lineno"> 1381</span>
m_contentItem-\>m_shouldAnimate = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l01382"></span><span class="lineno"> 1382</span> Q_EMIT
countChanged();

</div>

<div class="line">

<span id="l01383"></span><span class="lineno"> 1383</span>
m_contentItem-\>layoutItems();

</div>

<div class="line">

<span id="l01384"></span><span class="lineno"> 1384</span> Q_EMIT
contentChildrenChanged();

</div>

<div class="line">

<span id="l01385"></span><span class="lineno"> 1385</span>

</div>

<div class="line">

<span id="l01386"></span><span class="lineno"> 1386</span>
<span class="comment">// In order to keep the same current item we need
to increase the current index if displaced</span>

</div>

<div class="line">

<span id="l01387"></span><span class="lineno"> 1387</span>
<span class="comment">// NOTE: just updating m_currentIndex does \*not\*
update currentItem (which is what we need atm) while setCurrentIndex
will update also currentItem</span>

</div>

<div class="line">

<span id="l01388"></span><span class="lineno"> 1388</span>
<span class="keywordflow">if</span> (m_currentIndex \>= pos) {

</div>

<div class="line">

<span id="l01389"></span><span class="lineno"> 1389</span>
++m_currentIndex;

</div>

<div class="line">

<span id="l01390"></span><span class="lineno"> 1390</span> Q_EMIT
currentIndexChanged();

</div>

<div class="line">

<span id="l01391"></span><span class="lineno"> 1391</span> }

</div>

<div class="line">

<span id="l01392"></span><span class="lineno"> 1392</span>

</div>

<div class="line">

<span id="l01393"></span><span class="lineno"> 1393</span> Q_EMIT
<a href="classColumnView.html#afd34ef0aad4dce5d721d89dd85ece52e"
class="code hl_signal">itemInserted</a>(pos, item);

</div>

<div class="line">

<span id="l01394"></span><span class="lineno"> 1394</span>}

</div>

</div>

<div class="line">

<span id="l01395"></span><span class="lineno"> 1395</span>

</div>

<div id="foldopen01396" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l01396"></span><span class="lineno">
<a href="classColumnView.html#a5b6b977e5e3ea07d885a969491071276"
class="line">1396</a></span><span class="keywordtype">void</span>
<a href="classColumnView.html#a5b6b977e5e3ea07d885a969491071276"
class="code hl_slot">ColumnView::replaceItem</a>(<span class="keywordtype">int</span>
pos, QQuickItem \*item)

</div>

<div class="line">

<span id="l01397"></span><span class="lineno"> 1397</span>{

</div>

<div class="line">

<span id="l01398"></span><span class="lineno"> 1398</span>
<span class="keywordflow">if</span> (pos \< 0 \|\| pos \>=
m_contentItem-\>m_items.length()) {

</div>

<div class="line">

<span id="l01399"></span><span class="lineno"> 1399</span>
qCWarning(KirigamiLayoutsLog) \<\<
<span class="stringliteral">"Position"</span> \<\< pos \<\<
<span class="stringliteral">"passed to ColumnView::replaceItem is out of
range."</span>;

</div>

<div class="line">

<span id="l01400"></span><span class="lineno"> 1400</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l01401"></span><span class="lineno"> 1401</span> }

</div>

<div class="line">

<span id="l01402"></span><span class="lineno"> 1402</span>

</div>

<div class="line">

<span id="l01403"></span><span class="lineno"> 1403</span>
<span class="keywordflow">if</span> (!item) {

</div>

<div class="line">

<span id="l01404"></span><span class="lineno"> 1404</span>
qCWarning(KirigamiLayoutsLog) \<\< <span class="stringliteral">"Null
item passed to ColumnView::replaceItem."</span>;

</div>

<div class="line">

<span id="l01405"></span><span class="lineno"> 1405</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l01406"></span><span class="lineno"> 1406</span> }

</div>

<div class="line">

<span id="l01407"></span><span class="lineno"> 1407</span>

</div>

<div class="line">

<span id="l01408"></span><span class="lineno"> 1408</span> QQuickItem
\*oldItem = m_contentItem-\>m_items\[pos\];

</div>

<div class="line">

<span id="l01409"></span><span class="lineno"> 1409</span>

</div>

<div class="line">

<span id="l01410"></span><span class="lineno"> 1410</span>
<span class="comment">// In order to keep the same current item we need
to increase the current index if displaced</span>

</div>

<div class="line">

<span id="l01411"></span><span class="lineno"> 1411</span>
<span class="keywordflow">if</span> (m_currentIndex \>= pos) {

</div>

<div class="line">

<span id="l01412"></span><span class="lineno"> 1412</span>
setCurrentIndex(m_currentIndex - 1);

</div>

<div class="line">

<span id="l01413"></span><span class="lineno"> 1413</span> }

</div>

<div class="line">

<span id="l01414"></span><span class="lineno"> 1414</span>

</div>

<div class="line">

<span id="l01415"></span><span class="lineno"> 1415</span>
m_contentItem-\>forgetItem(oldItem);

</div>

<div class="line">

<span id="l01416"></span><span class="lineno"> 1416</span>
oldItem-\>setVisible(<span class="keyword">false</span>);

</div>

<div class="line">

<span id="l01417"></span><span class="lineno"> 1417</span>

</div>

<div class="line">

<span id="l01418"></span><span class="lineno"> 1418</span>
ColumnViewAttached \*attached = qobject_cast\<ColumnViewAttached
\*\>(qmlAttachedPropertiesObject\<ColumnView\>(oldItem,
<span class="keyword">false</span>));

</div>

<div class="line">

<span id="l01419"></span><span class="lineno"> 1419</span>

</div>

<div class="line">

<span id="l01420"></span><span class="lineno"> 1420</span>
<span class="keywordflow">if</span> (attached &&
attached-\>shouldDeleteOnRemove()) {

</div>

<div class="line">

<span id="l01421"></span><span class="lineno"> 1421</span>
oldItem-\>deleteLater();

</div>

<div class="line">

<span id="l01422"></span><span class="lineno"> 1422</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l01423"></span><span class="lineno"> 1423</span>
oldItem-\>setParentItem(attached ? attached-\>originalParent() :
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l01424"></span><span class="lineno"> 1424</span> }

</div>

<div class="line">

<span id="l01425"></span><span class="lineno"> 1425</span>

</div>

<div class="line">

<span id="l01426"></span><span class="lineno"> 1426</span> Q_EMIT
<a href="classColumnView.html#a32eb264314ea21e8e3f96f24a9d4c2ae"
class="code hl_signal">itemRemoved</a>(oldItem);

</div>

<div class="line">

<span id="l01427"></span><span class="lineno"> 1427</span>

</div>

<div class="line">

<span id="l01428"></span><span class="lineno"> 1428</span>
<span class="keywordflow">if</span>
(!m_contentItem-\>m_items.contains(item)) {

</div>

<div class="line">

<span id="l01429"></span><span class="lineno"> 1429</span>
m_contentItem-\>m_items.insert(qBound(0, pos,
m_contentItem-\>m_items.length()), item);

</div>

<div class="line">

<span id="l01430"></span><span class="lineno"> 1430</span>

</div>

<div class="line">

<span id="l01431"></span><span class="lineno"> 1431</span> connect(item,
&QObject::destroyed, m_contentItem, \[<span class="keyword">this</span>,
item\]() {

</div>

<div class="line">

<span id="l01432"></span><span class="lineno"> 1432</span>
<a href="classColumnView.html#a1aab83c4d73cee96e591e8134827b9ca"
class="code hl_function">removeItem</a>(item);

</div>

<div class="line">

<span id="l01433"></span><span class="lineno"> 1433</span> });

</div>

<div class="line">

<span id="l01434"></span><span class="lineno"> 1434</span>
ColumnViewAttached \*attached = qobject_cast\<ColumnViewAttached
\*\>(qmlAttachedPropertiesObject\<ColumnView\>(item,
<span class="keyword">true</span>));

</div>

<div class="line">

<span id="l01435"></span><span class="lineno"> 1435</span>
attached-\>setOriginalParent(item-\>parentItem());

</div>

<div class="line">

<span id="l01436"></span><span class="lineno"> 1436</span>
attached-\>setShouldDeleteOnRemove(item-\>parentItem() ==
<span class="keyword">nullptr</span> &&
QQmlEngine::objectOwnership(item) == QQmlEngine::JavaScriptOwnership);

</div>

<div class="line">

<span id="l01437"></span><span class="lineno"> 1437</span>
item-\>setParentItem(m_contentItem);

</div>

<div class="line">

<span id="l01438"></span><span class="lineno"> 1438</span> connect(item,
&QQuickItem::implicitWidthChanged, <span class="keyword">this</span>,
&ColumnView::polish);

</div>

<div class="line">

<span id="l01439"></span><span class="lineno"> 1439</span>

</div>

<div class="line">

<span id="l01440"></span><span class="lineno"> 1440</span>
<span class="keywordflow">if</span> (attached-\>globalHeader()) {

</div>

<div class="line">

<span id="l01441"></span><span class="lineno"> 1441</span>
m_contentItem-\>connectHeader(<span class="keyword">nullptr</span>,
attached-\>globalHeader());

</div>

<div class="line">

<span id="l01442"></span><span class="lineno"> 1442</span> }

</div>

<div class="line">

<span id="l01443"></span><span class="lineno"> 1443</span>
<span class="keywordflow">if</span> (attached-\>globalFooter()) {

</div>

<div class="line">

<span id="l01444"></span><span class="lineno"> 1444</span>
m_contentItem-\>connectFooter(<span class="keyword">nullptr</span>,
attached-\>globalFooter());

</div>

<div class="line">

<span id="l01445"></span><span class="lineno"> 1445</span> }

</div>

<div class="line">

<span id="l01446"></span><span class="lineno"> 1446</span>
connect(attached, &ColumnViewAttached::globalHeaderChanged,
m_contentItem, &ContentItem::connectHeader);

</div>

<div class="line">

<span id="l01447"></span><span class="lineno"> 1447</span>
connect(attached, &ColumnViewAttached::globalFooterChanged,
m_contentItem, &ContentItem::connectFooter);

</div>

<div class="line">

<span id="l01448"></span><span class="lineno"> 1448</span>

</div>

<div class="line">

<span id="l01449"></span><span class="lineno"> 1449</span>
<span class="keywordflow">if</span> (m_currentIndex \>= pos) {

</div>

<div class="line">

<span id="l01450"></span><span class="lineno"> 1450</span>
++m_currentIndex;

</div>

<div class="line">

<span id="l01451"></span><span class="lineno"> 1451</span> Q_EMIT
currentIndexChanged();

</div>

<div class="line">

<span id="l01452"></span><span class="lineno"> 1452</span> }

</div>

<div class="line">

<span id="l01453"></span><span class="lineno"> 1453</span>

</div>

<div class="line">

<span id="l01454"></span><span class="lineno"> 1454</span> Q_EMIT
<a href="classColumnView.html#afd34ef0aad4dce5d721d89dd85ece52e"
class="code hl_signal">itemInserted</a>(pos, item);

</div>

<div class="line">

<span id="l01455"></span><span class="lineno"> 1455</span> }

</div>

<div class="line">

<span id="l01456"></span><span class="lineno"> 1456</span>

</div>

<div class="line">

<span id="l01457"></span><span class="lineno"> 1457</span>
<span class="comment">// Disable animation so replacement happens
immediately.</span>

</div>

<div class="line">

<span id="l01458"></span><span class="lineno"> 1458</span>
m_contentItem-\>m_shouldAnimate = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l01459"></span><span class="lineno"> 1459</span>
m_contentItem-\>layoutItems();

</div>

<div class="line">

<span id="l01460"></span><span class="lineno"> 1460</span> Q_EMIT
contentChildrenChanged();

</div>

<div class="line">

<span id="l01461"></span><span class="lineno"> 1461</span>}

</div>

</div>

<div class="line">

<span id="l01462"></span><span class="lineno"> 1462</span>

</div>

<div id="foldopen01463" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l01463"></span><span class="lineno">
<a href="classColumnView.html#ad0c8bb0b369d08eb54707eff33e4aa46"
class="line">1463</a></span><span class="keywordtype">void</span>
<a href="classColumnView.html#ad0c8bb0b369d08eb54707eff33e4aa46"
class="code hl_slot">ColumnView::moveItem</a>(<span class="keywordtype">int</span>
from, <span class="keywordtype">int</span> to)

</div>

<div class="line">

<span id="l01464"></span><span class="lineno"> 1464</span>{

</div>

<div class="line">

<span id="l01465"></span><span class="lineno"> 1465</span>
<span class="keywordflow">if</span> (m_contentItem-\>m_items.isEmpty()
<span class="comment">//</span>

</div>

<div class="line">

<span id="l01466"></span><span class="lineno"> 1466</span> \|\| from \<
0 \|\| from \>= m_contentItem-\>m_items.length()
<span class="comment">//</span>

</div>

<div class="line">

<span id="l01467"></span><span class="lineno"> 1467</span> \|\| to \< 0
\|\| to \>= m_contentItem-\>m_items.length()) {

</div>

<div class="line">

<span id="l01468"></span><span class="lineno"> 1468</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l01469"></span><span class="lineno"> 1469</span> }

</div>

<div class="line">

<span id="l01470"></span><span class="lineno"> 1470</span>

</div>

<div class="line">

<span id="l01471"></span><span class="lineno"> 1471</span>
m_contentItem-\>m_items.move(from, to);

</div>

<div class="line">

<span id="l01472"></span><span class="lineno"> 1472</span>
m_contentItem-\>m_shouldAnimate = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l01473"></span><span class="lineno"> 1473</span>

</div>

<div class="line">

<span id="l01474"></span><span class="lineno"> 1474</span>
<span class="keywordflow">if</span> (from == m_currentIndex) {

</div>

<div class="line">

<span id="l01475"></span><span class="lineno"> 1475</span>
m_currentIndex = to;

</div>

<div class="line">

<span id="l01476"></span><span class="lineno"> 1476</span> Q_EMIT
currentIndexChanged();

</div>

<div class="line">

<span id="l01477"></span><span class="lineno"> 1477</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (from \< m_currentIndex && to \>
m_currentIndex) {

</div>

<div class="line">

<span id="l01478"></span><span class="lineno"> 1478</span>
--m_currentIndex;

</div>

<div class="line">

<span id="l01479"></span><span class="lineno"> 1479</span> Q_EMIT
currentIndexChanged();

</div>

<div class="line">

<span id="l01480"></span><span class="lineno"> 1480</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (from \> m_currentIndex && to \<=
m_currentIndex) {

</div>

<div class="line">

<span id="l01481"></span><span class="lineno"> 1481</span>
++m_currentIndex;

</div>

<div class="line">

<span id="l01482"></span><span class="lineno"> 1482</span> Q_EMIT
currentIndexChanged();

</div>

<div class="line">

<span id="l01483"></span><span class="lineno"> 1483</span> }

</div>

<div class="line">

<span id="l01484"></span><span class="lineno"> 1484</span>

</div>

<div class="line">

<span id="l01485"></span><span class="lineno"> 1485</span> polish();

</div>

<div class="line">

<span id="l01486"></span><span class="lineno"> 1486</span>}

</div>

</div>

<div class="line">

<span id="l01487"></span><span class="lineno"> 1487</span>

</div>

<div id="foldopen01488" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l01488"></span><span class="lineno">
<a href="classColumnView.html#a1aab83c4d73cee96e591e8134827b9ca"
class="line">1488</a></span>QQuickItem
\*<a href="classColumnView.html#a1aab83c4d73cee96e591e8134827b9ca"
class="code hl_function">ColumnView::removeItem</a>(QQuickItem \*item)

</div>

<div class="line">

<span id="l01489"></span><span class="lineno"> 1489</span>{

</div>

<div class="line">

<span id="l01490"></span><span class="lineno"> 1490</span>
<span class="keywordflow">if</span>
(!m_contentItem-\>m_items.contains(item) &&
!m_contentItem-\>m_disappearingItems.contains(item)) {

</div>

<div class="line">

<span id="l01491"></span><span class="lineno"> 1491</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l01492"></span><span class="lineno"> 1492</span> }

</div>

<div class="line">

<span id="l01493"></span><span class="lineno"> 1493</span>

</div>

<div class="line">

<span id="l01494"></span><span class="lineno"> 1494</span>
<span class="keyword">const</span> <span class="keywordtype">int</span>
index = m_contentItem-\>m_items.indexOf(item);

</div>

<div class="line">

<span id="l01495"></span><span class="lineno"> 1495</span>
m_contentData.removeAll(item);

</div>

<div class="line">

<span id="l01496"></span><span class="lineno"> 1496</span>

</div>

<div class="line">

<span id="l01497"></span><span class="lineno"> 1497</span>
<span class="comment">// In order to keep the same current item we need
to increase the current index if displaced</span>

</div>

<div class="line">

<span id="l01498"></span><span class="lineno"> 1498</span>
<span class="keywordflow">if</span> (index \>= 0 && m_currentIndex \>=
index) {

</div>

<div class="line">

<span id="l01499"></span><span class="lineno"> 1499</span>
setCurrentIndex(m_currentIndex - 1);

</div>

<div class="line">

<span id="l01500"></span><span class="lineno"> 1500</span> }

</div>

<div class="line">

<span id="l01501"></span><span class="lineno"> 1501</span>

</div>

<div class="line">

<span id="l01502"></span><span class="lineno"> 1502</span>
m_contentItem-\>forgetItem(item);

</div>

<div class="line">

<span id="l01503"></span><span class="lineno"> 1503</span>
item-\>setVisible(<span class="keyword">false</span>);

</div>

<div class="line">

<span id="l01504"></span><span class="lineno"> 1504</span>

</div>

<div class="line">

<span id="l01505"></span><span class="lineno"> 1505</span>
ColumnViewAttached \*attached = qobject_cast\<ColumnViewAttached
\*\>(qmlAttachedPropertiesObject\<ColumnView\>(item,
<span class="keyword">false</span>));

</div>

<div class="line">

<span id="l01506"></span><span class="lineno"> 1506</span>

</div>

<div class="line">

<span id="l01507"></span><span class="lineno"> 1507</span>
<span class="keywordflow">if</span> (attached &&
attached-\>shouldDeleteOnRemove()) {

</div>

<div class="line">

<span id="l01508"></span><span class="lineno"> 1508</span>
item-\>deleteLater();

</div>

<div class="line">

<span id="l01509"></span><span class="lineno"> 1509</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l01510"></span><span class="lineno"> 1510</span>
item-\>setParentItem(attached ? attached-\>originalParent() :
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l01511"></span><span class="lineno"> 1511</span> }

</div>

<div class="line">

<span id="l01512"></span><span class="lineno"> 1512</span>

</div>

<div class="line">

<span id="l01513"></span><span class="lineno"> 1513</span>
<span class="comment">// Don't notify if we removed from
m_disappearingItems</span>

</div>

<div class="line">

<span id="l01514"></span><span class="lineno"> 1514</span>
<span class="keywordflow">if</span> (index \>= 0) {

</div>

<div class="line">

<span id="l01515"></span><span class="lineno"> 1515</span> Q_EMIT
contentChildrenChanged();

</div>

<div class="line">

<span id="l01516"></span><span class="lineno"> 1516</span> Q_EMIT
<a href="classColumnView.html#a32eb264314ea21e8e3f96f24a9d4c2ae"
class="code hl_signal">itemRemoved</a>(item);

</div>

<div class="line">

<span id="l01517"></span><span class="lineno"> 1517</span> }

</div>

<div class="line">

<span id="l01518"></span><span class="lineno"> 1518</span>

</div>

<div class="line">

<span id="l01519"></span><span class="lineno"> 1519</span>
<span class="keywordflow">return</span> item;

</div>

<div class="line">

<span id="l01520"></span><span class="lineno"> 1520</span>}

</div>

</div>

<div class="line">

<span id="l01521"></span><span class="lineno"> 1521</span>

</div>

<div class="line">

<span id="l01522"></span><span class="lineno"> 1522</span>QString
<a href="classColumnView.html#a103a70cfc214fe7b1cb09f34608390de"
class="code hl_property">ColumnView::savedState</a>()

</div>

<div class="line">

<span id="l01523"></span><span class="lineno"> 1523</span>{

</div>

<div class="line">

<span id="l01524"></span><span class="lineno"> 1524</span>
<span class="keywordtype">int</span> i = 0;

</div>

<div class="line">

<span id="l01525"></span><span class="lineno"> 1525</span> QJsonObject
obj;

</div>

<div class="line">

<span id="l01526"></span><span class="lineno"> 1526</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
it = m_state.constBegin(); it != m_state.constEnd(); it++) {

</div>

<div class="line">

<span id="l01527"></span><span class="lineno"> 1527</span>
obj.insert(QString::number(it.key()), it.value());

</div>

<div class="line">

<span id="l01528"></span><span class="lineno"> 1528</span> }

</div>

<div class="line">

<span id="l01529"></span><span class="lineno"> 1529</span>
<span class="keywordflow">for</span> (QQuickItem \*item :
std::as_const(m_contentItem-\>m_items)) {

</div>

<div class="line">

<span id="l01530"></span><span class="lineno"> 1530</span>
ColumnViewAttached \*attached = qobject_cast\<ColumnViewAttached
\*\>(qmlAttachedPropertiesObject\<ColumnView\>(item,
<span class="keyword">true</span>));

</div>

<div class="line">

<span id="l01531"></span><span class="lineno"> 1531</span>
<span class="keywordflow">if</span>
(!attached-\>interactiveResizeEnabled()) {

</div>

<div class="line">

<span id="l01532"></span><span class="lineno"> 1532</span> ++i;

</div>

<div class="line">

<span id="l01533"></span><span class="lineno"> 1533</span>
<span class="keywordflow">continue</span>;

</div>

<div class="line">

<span id="l01534"></span><span class="lineno"> 1534</span> }

</div>

<div class="line">

<span id="l01535"></span><span class="lineno"> 1535</span>

</div>

<div class="line">

<span id="l01536"></span><span class="lineno"> 1536</span>
obj.insert(QString::number(i), attached-\>preferredWidth());

</div>

<div class="line">

<span id="l01537"></span><span class="lineno"> 1537</span> m_state\[i\]
= attached-\>preferredWidth();

</div>

<div class="line">

<span id="l01538"></span><span class="lineno"> 1538</span> ++i;

</div>

<div class="line">

<span id="l01539"></span><span class="lineno"> 1539</span> }

</div>

<div class="line">

<span id="l01540"></span><span class="lineno"> 1540</span>

</div>

<div class="line">

<span id="l01541"></span><span class="lineno"> 1541</span> QJsonDocument
doc(obj);

</div>

<div class="line">

<span id="l01542"></span><span class="lineno"> 1542</span>

</div>

<div class="line">

<span id="l01543"></span><span class="lineno"> 1543</span>
<span class="keywordflow">return</span>
QString::fromUtf8(doc.toJson(QJsonDocument::Compact));

</div>

<div class="line">

<span id="l01544"></span><span class="lineno"> 1544</span>}

</div>

<div class="line">

<span id="l01545"></span><span class="lineno"> 1545</span>

</div>

<div class="line">

<span id="l01546"></span><span class="lineno">
1546</span><span class="keywordtype">void</span>
ColumnView::setSavedState(<span class="keyword">const</span> QString
&state)

</div>

<div class="line">

<span id="l01547"></span><span class="lineno"> 1547</span>{

</div>

<div class="line">

<span id="l01548"></span><span class="lineno"> 1548</span>
QJsonParseError parseError;

</div>

<div class="line">

<span id="l01549"></span><span class="lineno"> 1549</span> QJsonDocument
doc = QJsonDocument::fromJson(state.toUtf8(), &parseError);

</div>

<div class="line">

<span id="l01550"></span><span class="lineno"> 1550</span>
<span class="keywordflow">if</span> (parseError.error !=
QJsonParseError::NoError) {

</div>

<div class="line">

<span id="l01551"></span><span class="lineno"> 1551</span>
qCWarning(KirigamiLayoutsLog) \<\< <span class="stringliteral">"Error
reading state:"</span> \<\< parseError.errorString();

</div>

<div class="line">

<span id="l01552"></span><span class="lineno"> 1552</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l01553"></span><span class="lineno"> 1553</span> }

</div>

<div class="line">

<span id="l01554"></span><span class="lineno"> 1554</span>

</div>

<div class="line">

<span id="l01555"></span><span class="lineno"> 1555</span>
<span class="keywordflow">if</span> (!doc.isObject()) {

</div>

<div class="line">

<span id="l01556"></span><span class="lineno"> 1556</span>
qCWarning(KirigamiLayoutsLog) \<\< <span class="stringliteral">"Error
reading state: Not a JSon Object"</span>;

</div>

<div class="line">

<span id="l01557"></span><span class="lineno"> 1557</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l01558"></span><span class="lineno"> 1558</span> }

</div>

<div class="line">

<span id="l01559"></span><span class="lineno"> 1559</span>

</div>

<div class="line">

<span id="l01560"></span><span class="lineno"> 1560</span> QJsonObject
obj = doc.object();

</div>

<div class="line">

<span id="l01561"></span><span class="lineno"> 1561</span>

</div>

<div class="line">

<span id="l01562"></span><span class="lineno"> 1562</span>
<span class="keywordflow">if</span> (obj.size() == 0) {

</div>

<div class="line">

<span id="l01563"></span><span class="lineno"> 1563</span>
qCWarning(KirigamiLayoutsLog) \<\< <span class="stringliteral">"Error
reading state: Empty JSon Object"</span>;

</div>

<div class="line">

<span id="l01564"></span><span class="lineno"> 1564</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l01565"></span><span class="lineno"> 1565</span> }

</div>

<div class="line">

<span id="l01566"></span><span class="lineno"> 1566</span>

</div>

<div class="line">

<span id="l01567"></span><span class="lineno"> 1567</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
it = obj.constBegin(); it != obj.constEnd(); it++) {

</div>

<div class="line">

<span id="l01568"></span><span class="lineno"> 1568</span>
<span class="keywordtype">bool</span> ok;

</div>

<div class="line">

<span id="l01569"></span><span class="lineno"> 1569</span>
<span class="keywordtype">int</span> index = it.key().toInt(&ok);

</div>

<div class="line">

<span id="l01570"></span><span class="lineno"> 1570</span>
<span class="keywordflow">if</span> (!ok \|\| index \< 0) {

</div>

<div class="line">

<span id="l01571"></span><span class="lineno"> 1571</span>
qCWarning(KirigamiLayoutsLog) \<\<
<span class="stringliteral">"Key"</span> \<\< it.key() \<\<
<span class="stringliteral">"is not a positive integer"</span>;

</div>

<div class="line">

<span id="l01572"></span><span class="lineno"> 1572</span>
<span class="keywordflow">continue</span>;

</div>

<div class="line">

<span id="l01573"></span><span class="lineno"> 1573</span> }

</div>

<div class="line">

<span id="l01574"></span><span class="lineno"> 1574</span> qreal value =
it.value().toDouble();

</div>

<div class="line">

<span id="l01575"></span><span class="lineno"> 1575</span>
<span class="keywordflow">if</span> (!it.value().isDouble() \|\| value
\<= 0) {

</div>

<div class="line">

<span id="l01576"></span><span class="lineno"> 1576</span>
qCWarning(KirigamiLayoutsLog) \<\< <span class="stringliteral">"Value
for key"</span> \<\< it.key() \<\< <span class="stringliteral">"is not a
positive number:"</span> \<\< it.value();

</div>

<div class="line">

<span id="l01577"></span><span class="lineno"> 1577</span>
<span class="keywordflow">continue</span>;

</div>

<div class="line">

<span id="l01578"></span><span class="lineno"> 1578</span> }

</div>

<div class="line">

<span id="l01579"></span><span class="lineno"> 1579</span>

</div>

<div class="line">

<span id="l01580"></span><span class="lineno"> 1580</span>
m_state\[index\] = value;

</div>

<div class="line">

<span id="l01581"></span><span class="lineno"> 1581</span>

</div>

<div class="line">

<span id="l01582"></span><span class="lineno"> 1582</span>
<span class="keywordflow">if</span> (index \>=
m_contentItem-\>m_items.count()) {

</div>

<div class="line">

<span id="l01583"></span><span class="lineno"> 1583</span>
<span class="keywordflow">continue</span>;

</div>

<div class="line">

<span id="l01584"></span><span class="lineno"> 1584</span> }

</div>

<div class="line">

<span id="l01585"></span><span class="lineno"> 1585</span>

</div>

<div class="line">

<span id="l01586"></span><span class="lineno"> 1586</span> QQuickItem
\*item = m_contentItem-\>m_items\[index\];

</div>

<div class="line">

<span id="l01587"></span><span class="lineno"> 1587</span>
ColumnViewAttached \*attached = qobject_cast\<ColumnViewAttached
\*\>(qmlAttachedPropertiesObject\<ColumnView\>(item,
<span class="keyword">true</span>));

</div>

<div class="line">

<span id="l01588"></span><span class="lineno"> 1588</span>
<span class="keywordflow">if</span>
(!attached-\>interactiveResizeEnabled()) {

</div>

<div class="line">

<span id="l01589"></span><span class="lineno"> 1589</span>
<span class="keywordflow">continue</span>;

</div>

<div class="line">

<span id="l01590"></span><span class="lineno"> 1590</span> }

</div>

<div class="line">

<span id="l01591"></span><span class="lineno"> 1591</span>

</div>

<div class="line">

<span id="l01592"></span><span class="lineno"> 1592</span>
attached-\>setPreferredWidth(value);

</div>

<div class="line">

<span id="l01593"></span><span class="lineno"> 1593</span> }

</div>

<div class="line">

<span id="l01594"></span><span class="lineno"> 1594</span>

</div>

<div class="line">

<span id="l01595"></span><span class="lineno"> 1595</span> polish();

</div>

<div class="line">

<span id="l01596"></span><span class="lineno"> 1596</span>

</div>

<div class="line">

<span id="l01597"></span><span class="lineno"> 1597</span> Q_EMIT
savedStateChanged();

</div>

<div class="line">

<span id="l01598"></span><span class="lineno"> 1598</span>}

</div>

<div class="line">

<span id="l01599"></span><span class="lineno"> 1599</span>

</div>

<div id="foldopen01600" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l01600"></span><span class="lineno">
<a href="classColumnView.html#a2a21b27bfed318c9e2865c7bf78e837b"
class="line">1600</a></span>QQuickItem
\*<a href="classColumnView.html#a1aab83c4d73cee96e591e8134827b9ca"
class="code hl_function">ColumnView::removeItem</a>(<span class="keyword">const</span>
<span class="keywordtype">int</span> index)

</div>

<div class="line">

<span id="l01601"></span><span class="lineno"> 1601</span>{

</div>

<div class="line">

<span id="l01602"></span><span class="lineno"> 1602</span>
<span class="keywordflow">if</span> (m_contentItem-\>m_items.isEmpty()
\|\| index \< 0 \|\| index \>=
<a href="classColumnView.html#a7285f0dcaba938b295e88b2fbd3899aa"
class="code hl_property">count</a>()) {

</div>

<div class="line">

<span id="l01603"></span><span class="lineno"> 1603</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l01604"></span><span class="lineno"> 1604</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l01605"></span><span class="lineno"> 1605</span>
<span class="keywordflow">return</span>
<a href="classColumnView.html#a1aab83c4d73cee96e591e8134827b9ca"
class="code hl_function">removeItem</a>(m_contentItem-\>m_items\[index\]);

</div>

<div class="line">

<span id="l01606"></span><span class="lineno"> 1606</span> }

</div>

<div class="line">

<span id="l01607"></span><span class="lineno"> 1607</span>}

</div>

</div>

<div class="line">

<span id="l01608"></span><span class="lineno"> 1608</span>

</div>

<div id="foldopen01609" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l01609"></span><span class="lineno">
<a href="classColumnView.html#a4872c672a8bde1a6fe7f947b1231bcd2"
class="line">1609</a></span>QQuickItem
\*<a href="classColumnView.html#a1aab83c4d73cee96e591e8134827b9ca"
class="code hl_function">ColumnView::removeItem</a>(<span class="keyword">const</span>
QVariant &item)

</div>

<div class="line">

<span id="l01610"></span><span class="lineno"> 1610</span>{

</div>

<div class="line">

<span id="l01611"></span><span class="lineno"> 1611</span>
<span class="keywordflow">if</span> (item.canConvert\<QQuickItem \*\>())
{

</div>

<div class="line">

<span id="l01612"></span><span class="lineno"> 1612</span>
<span class="keywordflow">return</span>
<a href="classColumnView.html#a1aab83c4d73cee96e591e8134827b9ca"
class="code hl_function">removeItem</a>(item.value\<QQuickItem \*\>());

</div>

<div class="line">

<span id="l01613"></span><span class="lineno"> 1613</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span>
(item.canConvert\<<span class="keywordtype">int</span>\>()) {

</div>

<div class="line">

<span id="l01614"></span><span class="lineno"> 1614</span>
<span class="keywordflow">return</span>
<a href="classColumnView.html#a1aab83c4d73cee96e591e8134827b9ca"
class="code hl_function">removeItem</a>(item.toInt());

</div>

<div class="line">

<span id="l01615"></span><span class="lineno"> 1615</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l01616"></span><span class="lineno"> 1616</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l01617"></span><span class="lineno"> 1617</span> }

</div>

<div class="line">

<span id="l01618"></span><span class="lineno"> 1618</span>}

</div>

</div>

<div class="line">

<span id="l01619"></span><span class="lineno"> 1619</span>

</div>

<div id="foldopen01620" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l01620"></span><span class="lineno">
<a href="classColumnView.html#aa0b64d5fa59a79539581aad99b7c9c3b"
class="line">1620</a></span>QQuickItem
\*<a href="classColumnView.html#aa0b64d5fa59a79539581aad99b7c9c3b"
class="code hl_function">ColumnView::get</a>(<span class="keywordtype">int</span>
index)

</div>

<div class="line">

<span id="l01621"></span><span class="lineno"> 1621</span>{

</div>

<div class="line">

<span id="l01622"></span><span class="lineno"> 1622</span>
<span class="keywordflow">if</span> (index \< 0 \|\| index \>
m_contentItem-\>m_items.count() - 1) {

</div>

<div class="line">

<span id="l01623"></span><span class="lineno"> 1623</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l01624"></span><span class="lineno"> 1624</span> }

</div>

<div class="line">

<span id="l01625"></span><span class="lineno"> 1625</span>

</div>

<div class="line">

<span id="l01626"></span><span class="lineno"> 1626</span>
<span class="keywordflow">return</span>
m_contentItem-\>m_items.value(index);

</div>

<div class="line">

<span id="l01627"></span><span class="lineno"> 1627</span>}

</div>

</div>

<div class="line">

<span id="l01628"></span><span class="lineno"> 1628</span>

</div>

<div id="foldopen01629" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l01629"></span><span class="lineno">
<a href="classColumnView.html#a3cf8321b4e480528cde18dec9d2305d8"
class="line">1629</a></span>QQuickItem
\*<a href="classColumnView.html#a9d1ecb5a4a3e7f612048404d0d1ee5f2"
class="code hl_function">ColumnView::pop</a>(<span class="keyword">const</span>
QVariant &item)

</div>

<div class="line">

<span id="l01630"></span><span class="lineno"> 1630</span>{

</div>

<div class="line">

<span id="l01631"></span><span class="lineno"> 1631</span>
<span class="keywordflow">if</span> (item.canConvert\<QQuickItem \*\>())
{

</div>

<div class="line">

<span id="l01632"></span><span class="lineno"> 1632</span>
<span class="keywordflow">return</span>
<a href="classColumnView.html#a3cf8321b4e480528cde18dec9d2305d8"
class="code hl_function">pop</a>(item.value\<QQuickItem \*\>());

</div>

<div class="line">

<span id="l01633"></span><span class="lineno"> 1633</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span>
(item.canConvert\<<span class="keywordtype">int</span>\>()) {

</div>

<div class="line">

<span id="l01634"></span><span class="lineno"> 1634</span>
<span class="keywordflow">return</span>
<a href="classColumnView.html#a3cf8321b4e480528cde18dec9d2305d8"
class="code hl_function">pop</a>(item.toInt());

</div>

<div class="line">

<span id="l01635"></span><span class="lineno"> 1635</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (item.isNull()) {

</div>

<div class="line">

<span id="l01636"></span><span class="lineno"> 1636</span>
<span class="keywordflow">return</span>
<a href="classColumnView.html#a3cf8321b4e480528cde18dec9d2305d8"
class="code hl_function">pop</a>();

</div>

<div class="line">

<span id="l01637"></span><span class="lineno"> 1637</span> }

</div>

<div class="line">

<span id="l01638"></span><span class="lineno"> 1638</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l01639"></span><span class="lineno"> 1639</span>}

</div>

</div>

<div id="foldopen01640" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l01640"></span><span class="lineno">
<a href="classColumnView.html#ae0d304f35de4b596d8c0b501f49b77db"
class="line">1640</a></span>QQuickItem
\*<a href="classColumnView.html#a9d1ecb5a4a3e7f612048404d0d1ee5f2"
class="code hl_function">ColumnView::pop</a>(QQuickItem \*item)

</div>

<div class="line">

<span id="l01641"></span><span class="lineno"> 1641</span>{

</div>

<div class="line">

<span id="l01642"></span><span class="lineno"> 1642</span> QQuickItem
\*removed = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l01643"></span><span class="lineno"> 1643</span>
<span class="keywordflow">if</span>
(<a href="classColumnView.html#a7285f0dcaba938b295e88b2fbd3899aa"
class="code hl_property">count</a>() == 0) {

</div>

<div class="line">

<span id="l01644"></span><span class="lineno"> 1644</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l01645"></span><span class="lineno"> 1645</span> }

</div>

<div class="line">

<span id="l01646"></span><span class="lineno"> 1646</span>

</div>

<div class="line">

<span id="l01647"></span><span class="lineno"> 1647</span>
QList\<QQuickItem \*\> items;

</div>

<div class="line">

<span id="l01648"></span><span class="lineno"> 1648</span>
<span class="comment">// Take all the items that are in the list after
the item parameter</span>

</div>

<div class="line">

<span id="l01649"></span><span class="lineno"> 1649</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
it = m_contentItem-\>m_items.crbegin(); it !=
m_contentItem-\>m_items.crend(); ++it) {

</div>

<div class="line">

<span id="l01650"></span><span class="lineno"> 1650</span>
<span class="keywordflow">if</span> ((\*it) == item) {

</div>

<div class="line">

<span id="l01651"></span><span class="lineno"> 1651</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l01652"></span><span class="lineno"> 1652</span> }

</div>

<div class="line">

<span id="l01653"></span><span class="lineno"> 1653</span> items \<\<
\*it;

</div>

<div class="line">

<span id="l01654"></span><span class="lineno"> 1654</span> }

</div>

<div class="line">

<span id="l01655"></span><span class="lineno"> 1655</span>
<span class="comment">// Remove immediately all but one</span>

</div>

<div class="line">

<span id="l01656"></span><span class="lineno"> 1656</span>
<span class="keywordflow">while</span> (items.count() \> 1) {

</div>

<div class="line">

<span id="l01657"></span><span class="lineno"> 1657</span> removed =
<a href="classColumnView.html#a1aab83c4d73cee96e591e8134827b9ca"
class="code hl_function">removeItem</a>(items.last());

</div>

<div class="line">

<span id="l01658"></span><span class="lineno"> 1658</span>
items.pop_back();

</div>

<div class="line">

<span id="l01659"></span><span class="lineno"> 1659</span> }

</div>

<div class="line">

<span id="l01660"></span><span class="lineno"> 1660</span>

</div>

<div class="line">

<span id="l01661"></span><span class="lineno"> 1661</span>
<span class="comment">// The last one will do a pop animation</span>

</div>

<div class="line">

<span id="l01662"></span><span class="lineno"> 1662</span>
<span class="keywordflow">if</span> (!removed) {

</div>

<div class="line">

<span id="l01663"></span><span class="lineno"> 1663</span> removed =
m_contentItem-\>m_items.last();

</div>

<div class="line">

<span id="l01664"></span><span class="lineno"> 1664</span> }

</div>

<div class="line">

<span id="l01665"></span><span class="lineno"> 1665</span>

</div>

<div class="line">

<span id="l01666"></span><span class="lineno"> 1666</span>
Q_ASSERT(items.count() \<= 1);

</div>

<div class="line">

<span id="l01667"></span><span class="lineno"> 1667</span>
<span class="keywordflow">if</span> (items.count() == 1) {

</div>

<div class="line">

<span id="l01668"></span><span class="lineno"> 1668</span>
<span class="comment">// call pop() which will do the transition if
needed</span>

</div>

<div class="line">

<span id="l01669"></span><span class="lineno"> 1669</span>
<a href="classColumnView.html#a3cf8321b4e480528cde18dec9d2305d8"
class="code hl_function">pop</a>();

</div>

<div class="line">

<span id="l01670"></span><span class="lineno"> 1670</span> }

</div>

<div class="line">

<span id="l01671"></span><span class="lineno"> 1671</span>
<span class="keywordflow">return</span> removed;

</div>

<div class="line">

<span id="l01672"></span><span class="lineno"> 1672</span>}

</div>

</div>

<div class="line">

<span id="l01673"></span><span class="lineno"> 1673</span>

</div>

<div id="foldopen01674" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l01674"></span><span class="lineno">
<a href="classColumnView.html#af4e82de5b9a9aa52a33b9cd33c197188"
class="line">1674</a></span>QQuickItem
\*<a href="classColumnView.html#a9d1ecb5a4a3e7f612048404d0d1ee5f2"
class="code hl_function">ColumnView::pop</a>(<span class="keyword">const</span>
<span class="keywordtype">int</span> index)

</div>

<div class="line">

<span id="l01675"></span><span class="lineno"> 1675</span>{

</div>

<div class="line">

<span id="l01676"></span><span class="lineno"> 1676</span>
<span class="keywordflow">if</span> (index \>= 0 && index \<
<a href="classColumnView.html#a7285f0dcaba938b295e88b2fbd3899aa"
class="code hl_property">count</a>() - 1) {

</div>

<div class="line">

<span id="l01677"></span><span class="lineno"> 1677</span>
<span class="keywordflow">return</span>
<a href="classColumnView.html#a3cf8321b4e480528cde18dec9d2305d8"
class="code hl_function">pop</a>(m_contentItem-\>m_items.at(index));

</div>

<div class="line">

<span id="l01678"></span><span class="lineno"> 1678</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (index == -1) {

</div>

<div class="line">

<span id="l01679"></span><span class="lineno"> 1679</span>
<span class="keywordflow">return</span>
<a href="classColumnView.html#a3cf8321b4e480528cde18dec9d2305d8"
class="code hl_function">pop</a>(<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l01680"></span><span class="lineno"> 1680</span> }

</div>

<div class="line">

<span id="l01681"></span><span class="lineno"> 1681</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l01682"></span><span class="lineno"> 1682</span>}

</div>

</div>

<div class="line">

<span id="l01683"></span><span class="lineno"> 1683</span>

</div>

<div id="foldopen01684" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l01684"></span><span class="lineno">
<a href="classColumnView.html#a9d1ecb5a4a3e7f612048404d0d1ee5f2"
class="line">1684</a></span>QQuickItem
\*<a href="classColumnView.html#a9d1ecb5a4a3e7f612048404d0d1ee5f2"
class="code hl_function">ColumnView::pop</a>()

</div>

<div class="line">

<span id="l01685"></span><span class="lineno"> 1685</span>{

</div>

<div class="line">

<span id="l01686"></span><span class="lineno"> 1686</span>
<span class="keywordflow">if</span>
(<a href="classColumnView.html#a7285f0dcaba938b295e88b2fbd3899aa"
class="code hl_property">count</a>() == 0) {

</div>

<div class="line">

<span id="l01687"></span><span class="lineno"> 1687</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l01688"></span><span class="lineno"> 1688</span> }

</div>

<div class="line">

<span id="l01689"></span><span class="lineno"> 1689</span>

</div>

<div class="line">

<span id="l01690"></span><span class="lineno"> 1690</span>
<span class="keywordflow">if</span> (m_contentItem-\>m_columnResizeMode
!= ColumnView::SingleColumn \|\|
<a href="classColumnView.html#a4c3b07207020d9a3d8817902556c1082"
class="code hl_property">currentIndex</a>() \<
<a href="classColumnView.html#a7285f0dcaba938b295e88b2fbd3899aa"
class="code hl_property">count</a>() - 1) {

</div>

<div class="line">

<span id="l01691"></span><span class="lineno"> 1691</span>
<span class="keywordflow">return</span>
<a href="classColumnView.html#a1aab83c4d73cee96e591e8134827b9ca"
class="code hl_function">removeItem</a>(<a href="classColumnView.html#a7285f0dcaba938b295e88b2fbd3899aa"
class="code hl_property">count</a>() - 1);

</div>

<div class="line">

<span id="l01692"></span><span class="lineno"> 1692</span> }

</div>

<div class="line">

<span id="l01693"></span><span class="lineno"> 1693</span>

</div>

<div class="line">

<span id="l01694"></span><span class="lineno"> 1694</span> QQuickItem
\*item =
<a href="classColumnView.html#aa0b64d5fa59a79539581aad99b7c9c3b"
class="code hl_function">get</a>(<a href="classColumnView.html#a7285f0dcaba938b295e88b2fbd3899aa"
class="code hl_property">count</a>() - 1);

</div>

<div class="line">

<span id="l01695"></span><span class="lineno"> 1695</span>
m_contentItem-\>m_disappearingItems.append(item);

</div>

<div class="line">

<span id="l01696"></span><span class="lineno"> 1696</span>
m_contentItem-\>m_items.removeAll(item);

</div>

<div class="line">

<span id="l01697"></span><span class="lineno"> 1697</span>
m_contentData.removeAll(item);

</div>

<div class="line">

<span id="l01698"></span><span class="lineno"> 1698</span>
<span class="comment">// Count - 1 now is the previous item as we
already removed this from m_items</span>

</div>

<div class="line">

<span id="l01699"></span><span class="lineno"> 1699</span>
<span class="comment">// The item in m_disappearingItems will be
definitely removed/deleted as soon the animation stops</span>

</div>

<div class="line">

<span id="l01700"></span><span class="lineno"> 1700</span>
setCurrentIndex(<a href="classColumnView.html#a7285f0dcaba938b295e88b2fbd3899aa"
class="code hl_property">count</a>() - 1);

</div>

<div class="line">

<span id="l01701"></span><span class="lineno"> 1701</span> Q_EMIT
countChanged();

</div>

<div class="line">

<span id="l01702"></span><span class="lineno"> 1702</span> Q_EMIT
contentChildrenChanged();

</div>

<div class="line">

<span id="l01703"></span><span class="lineno"> 1703</span> Q_EMIT
<a href="classColumnView.html#a32eb264314ea21e8e3f96f24a9d4c2ae"
class="code hl_signal">itemRemoved</a>(item);

</div>

<div class="line">

<span id="l01704"></span><span class="lineno"> 1704</span>
<span class="keywordflow">return</span> item;

</div>

<div class="line">

<span id="l01705"></span><span class="lineno"> 1705</span>}

</div>

</div>

<div class="line">

<span id="l01706"></span><span class="lineno"> 1706</span>

</div>

<div id="foldopen01707" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l01707"></span><span class="lineno">
<a href="classColumnView.html#a9434ac01a4dc7a1e9b0706f8f9b34b60"
class="line">1707</a></span><span class="keywordtype">void</span>
<a href="classColumnView.html#a9434ac01a4dc7a1e9b0706f8f9b34b60"
class="code hl_slot">ColumnView::clear</a>()

</div>

<div class="line">

<span id="l01708"></span><span class="lineno"> 1708</span>{

</div>

<div class="line">

<span id="l01709"></span><span class="lineno"> 1709</span>
<span class="comment">// Don't do an iterator on a list that gets
progressively destroyed, treat it as a stack</span>

</div>

<div class="line">

<span id="l01710"></span><span class="lineno"> 1710</span>
<span class="keywordflow">while</span>
(!m_contentItem-\>m_items.isEmpty()) {

</div>

<div class="line">

<span id="l01711"></span><span class="lineno"> 1711</span> QQuickItem
\*item = m_contentItem-\>m_items.first();

</div>

<div class="line">

<span id="l01712"></span><span class="lineno"> 1712</span>
<a href="classColumnView.html#a1aab83c4d73cee96e591e8134827b9ca"
class="code hl_function">removeItem</a>(item);

</div>

<div class="line">

<span id="l01713"></span><span class="lineno"> 1713</span> }

</div>

<div class="line">

<span id="l01714"></span><span class="lineno"> 1714</span>

</div>

<div class="line">

<span id="l01715"></span><span class="lineno"> 1715</span>
m_contentItem-\>m_items.clear();

</div>

<div class="line">

<span id="l01716"></span><span class="lineno"> 1716</span> Q_EMIT
contentChildrenChanged();

</div>

<div class="line">

<span id="l01717"></span><span class="lineno"> 1717</span>}

</div>

</div>

<div class="line">

<span id="l01718"></span><span class="lineno"> 1718</span>

</div>

<div id="foldopen01719" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l01719"></span><span class="lineno">
<a href="classColumnView.html#a84a27474066e09b34822cb7c5ebb755c"
class="line">1719</a></span><span class="keywordtype">bool</span>
<a href="classColumnView.html#a84a27474066e09b34822cb7c5ebb755c"
class="code hl_slot">ColumnView::containsItem</a>(QQuickItem \*item)

</div>

<div class="line">

<span id="l01720"></span><span class="lineno"> 1720</span>{

</div>

<div class="line">

<span id="l01721"></span><span class="lineno"> 1721</span>
<span class="keywordflow">return</span>
m_contentItem-\>m_items.contains(item);

</div>

<div class="line">

<span id="l01722"></span><span class="lineno"> 1722</span>}

</div>

</div>

<div class="line">

<span id="l01723"></span><span class="lineno"> 1723</span>

</div>

<div id="foldopen01724" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l01724"></span><span class="lineno">
<a href="classColumnView.html#a805e8590dec61d495468773e8921e970"
class="line">1724</a></span>QQuickItem
\*<a href="classColumnView.html#a805e8590dec61d495468773e8921e970"
class="code hl_slot">ColumnView::itemAt</a>(qreal x, qreal y)

</div>

<div class="line">

<span id="l01725"></span><span class="lineno"> 1725</span>{

</div>

<div class="line">

<span id="l01726"></span><span class="lineno"> 1726</span>
<span class="keywordflow">return</span> m_contentItem-\>childAt(x, y);

</div>

<div class="line">

<span id="l01727"></span><span class="lineno"> 1727</span>}

</div>

</div>

<div class="line">

<span id="l01728"></span><span class="lineno"> 1728</span>

</div>

<div class="line">

<span id="l01729"></span><span class="lineno">
1729</span>ColumnViewAttached
\*ColumnView::qmlAttachedProperties(QObject
\*<span class="keywordtype">object</span>)

</div>

<div class="line">

<span id="l01730"></span><span class="lineno"> 1730</span>{

</div>

<div class="line">

<span id="l01731"></span><span class="lineno"> 1731</span>
<span class="keywordflow">return</span> <span class="keyword">new</span>
ColumnViewAttached(<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l01732"></span><span class="lineno"> 1732</span>}

</div>

<div class="line">

<span id="l01733"></span><span class="lineno"> 1733</span>

</div>

<div class="line">

<span id="l01734"></span><span class="lineno">
1734</span><span class="keywordtype">void</span>
ColumnView::geometryChange(<span class="keyword">const</span> QRectF
&newGeometry, <span class="keyword">const</span> QRectF &oldGeometry)

</div>

<div class="line">

<span id="l01735"></span><span class="lineno"> 1735</span>{

</div>

<div class="line">

<span id="l01736"></span><span class="lineno"> 1736</span>
m_contentItem-\>setY(m_topPadding);

</div>

<div class="line">

<span id="l01737"></span><span class="lineno"> 1737</span>
m_contentItem-\>setHeight(newGeometry.height() - m_topPadding -
m_bottomPadding);

</div>

<div class="line">

<span id="l01738"></span><span class="lineno"> 1738</span>
m_contentItem-\>m_shouldAnimate = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l01739"></span><span class="lineno"> 1739</span> polish();

</div>

<div class="line">

<span id="l01740"></span><span class="lineno"> 1740</span>

</div>

<div class="line">

<span id="l01741"></span><span class="lineno"> 1741</span>
m_contentItem-\>updateVisibleItems();

</div>

<div class="line">

<span id="l01742"></span><span class="lineno"> 1742</span>
QQuickItem::geometryChange(newGeometry, oldGeometry);

</div>

<div class="line">

<span id="l01743"></span><span class="lineno"> 1743</span>}

</div>

<div class="line">

<span id="l01744"></span><span class="lineno"> 1744</span>

</div>

<div class="line">

<span id="l01745"></span><span class="lineno">
1745</span><span class="keywordtype">bool</span>
ColumnView::childMouseEventFilter(QQuickItem \*item, QEvent \*event)

</div>

<div class="line">

<span id="l01746"></span><span class="lineno"> 1746</span>{

</div>

<div class="line">

<span id="l01747"></span><span class="lineno"> 1747</span>
<span class="keywordflow">if</span> (!m_interactive \|\| item ==
m_contentItem) {

</div>

<div class="line">

<span id="l01748"></span><span class="lineno"> 1748</span>
<span class="keywordflow">return</span>
QQuickItem::childMouseEventFilter(item, event);

</div>

<div class="line">

<span id="l01749"></span><span class="lineno"> 1749</span> }

</div>

<div class="line">

<span id="l01750"></span><span class="lineno"> 1750</span>

</div>

<div class="line">

<span id="l01751"></span><span class="lineno"> 1751</span>
<span class="keywordflow">switch</span> (event-\>type()) {

</div>

<div class="line">

<span id="l01752"></span><span class="lineno"> 1752</span>
<span class="keywordflow">case</span> QEvent::MouseButtonPress: {

</div>

<div class="line">

<span id="l01753"></span><span class="lineno"> 1753</span>
<span class="comment">// On press, we set the current index of the view
to the root item,</span>

</div>

<div class="line">

<span id="l01754"></span><span class="lineno"> 1754</span>
<span class="comment">// this needs to be done on both mouse and touch
input</span>

</div>

<div class="line">

<span id="l01755"></span><span class="lineno"> 1755</span> QQuickItem
\*candidateItem = item;

</div>

<div class="line">

<span id="l01756"></span><span class="lineno"> 1756</span>
<span class="keywordflow">while</span> (candidateItem-\>parentItem() &&
candidateItem-\>parentItem() != m_contentItem) {

</div>

<div class="line">

<span id="l01757"></span><span class="lineno"> 1757</span> candidateItem
= candidateItem-\>parentItem();

</div>

<div class="line">

<span id="l01758"></span><span class="lineno"> 1758</span> }

</div>

<div class="line">

<span id="l01759"></span><span class="lineno"> 1759</span>
<span class="keywordflow">if</span>
(<span class="keywordtype">int</span> idx =
m_contentItem-\>m_items.indexOf(candidateItem); idx \>= 0 &&
candidateItem-\>parentItem() == m_contentItem) {

</div>

<div class="line">

<span id="l01760"></span><span class="lineno"> 1760</span>
setCurrentIndex(idx);

</div>

<div class="line">

<span id="l01761"></span><span class="lineno"> 1761</span> }

</div>

<div class="line">

<span id="l01762"></span><span class="lineno"> 1762</span>
<span class="keyword">event</span>-\>setAccepted(<span class="keyword">false</span>);

</div>

<div class="line">

<span id="l01763"></span><span class="lineno"> 1763</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l01764"></span><span class="lineno"> 1764</span> }

</div>

<div class="line">

<span id="l01765"></span><span class="lineno"> 1765</span>
<span class="keywordflow">case</span> QEvent::TouchBegin: {

</div>

<div class="line">

<span id="l01766"></span><span class="lineno"> 1766</span> QTouchEvent
\*te = <span class="keyword">static_cast\<</span>QTouchEvent
\*<span class="keyword">\></span>(event);

</div>

<div class="line">

<span id="l01767"></span><span class="lineno"> 1767</span>

</div>

<div class="line">

<span id="l01768"></span><span class="lineno"> 1768</span>
<span class="keywordflow">if</span> (te-\>pointCount() != 1) {

</div>

<div class="line">

<span id="l01769"></span><span class="lineno"> 1769</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l01770"></span><span class="lineno"> 1770</span> }

</div>

<div class="line">

<span id="l01771"></span><span class="lineno"> 1771</span>

</div>

<div class="line">

<span id="l01772"></span><span class="lineno"> 1772</span>
m_verticalScrollIntercepted = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l01773"></span><span class="lineno"> 1773</span>
<span class="comment">// On press, we set the current index of the view
to the root item</span>

</div>

<div class="line">

<span id="l01774"></span><span class="lineno"> 1774</span> QQuickItem
\*candidateItem = item;

</div>

<div class="line">

<span id="l01775"></span><span class="lineno"> 1775</span>
<span class="keywordflow">while</span> (candidateItem-\>parentItem() &&
candidateItem-\>parentItem() != m_contentItem) {

</div>

<div class="line">

<span id="l01776"></span><span class="lineno"> 1776</span> candidateItem
= candidateItem-\>parentItem();

</div>

<div class="line">

<span id="l01777"></span><span class="lineno"> 1777</span> }

</div>

<div class="line">

<span id="l01778"></span><span class="lineno"> 1778</span>
<span class="keywordflow">if</span>
(<span class="keywordtype">int</span> idx =
m_contentItem-\>m_items.indexOf(candidateItem); idx \>= 0 &&
candidateItem-\>parentItem() == m_contentItem) {

</div>

<div class="line">

<span id="l01779"></span><span class="lineno"> 1779</span>
setCurrentIndex(idx);

</div>

<div class="line">

<span id="l01780"></span><span class="lineno"> 1780</span> }

</div>

<div class="line">

<span id="l01781"></span><span class="lineno"> 1781</span>

</div>

<div class="line">

<span id="l01782"></span><span class="lineno"> 1782</span>
<span class="comment">// m_acceptsMouse is a noop now</span>

</div>

<div class="line">

<span id="l01783"></span><span class="lineno"> 1783</span>

</div>

<div class="line">

<span id="l01784"></span><span class="lineno"> 1784</span>
<span class="comment">// If it was still moving due to the animation,
drag immediately</span>

</div>

<div class="line">

<span id="l01785"></span><span class="lineno"> 1785</span>
<span class="keywordflow">if</span> (m_moving) {

</div>

<div class="line">

<span id="l01786"></span><span class="lineno"> 1786</span> m_dragging =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l01787"></span><span class="lineno"> 1787</span> }

</div>

<div class="line">

<span id="l01788"></span><span class="lineno"> 1788</span>
m_contentItem-\>m_slideAnim-\>stop();

</div>

<div class="line">

<span id="l01789"></span><span class="lineno"> 1789</span>
<span class="keywordflow">if</span>
(item-\>property(<span class="stringliteral">"preventStealing"</span>).toBool())
{

</div>

<div class="line">

<span id="l01790"></span><span class="lineno"> 1790</span>
m_contentItem-\>snapToItem();

</div>

<div class="line">

<span id="l01791"></span><span class="lineno"> 1791</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l01792"></span><span class="lineno"> 1792</span> }

</div>

<div class="line">

<span id="l01793"></span><span class="lineno"> 1793</span>

</div>

<div class="line">

<span id="l01794"></span><span class="lineno"> 1794</span>
m_contentItem-\>m_touchDownX = m_contentItem-\>x();

</div>

<div class="line">

<span id="l01795"></span><span class="lineno"> 1795</span>
te-\>setAccepted(<span class="keyword">false</span>);

</div>

<div class="line">

<span id="l01796"></span><span class="lineno"> 1796</span>

</div>

<div class="line">

<span id="l01797"></span><span class="lineno"> 1797</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l01798"></span><span class="lineno"> 1798</span> }

</div>

<div class="line">

<span id="l01799"></span><span class="lineno"> 1799</span>
<span class="keywordflow">case</span> QEvent::TouchUpdate: {

</div>

<div class="line">

<span id="l01800"></span><span class="lineno"> 1800</span> QTouchEvent
\*te = <span class="keyword">static_cast\<</span>QTouchEvent
\*<span class="keyword">\></span>(event);

</div>

<div class="line">

<span id="l01801"></span><span class="lineno"> 1801</span>

</div>

<div class="line">

<span id="l01802"></span><span class="lineno"> 1802</span>
<span class="keywordflow">if</span> (te-\>pointCount() != 1) {

</div>

<div class="line">

<span id="l01803"></span><span class="lineno"> 1803</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l01804"></span><span class="lineno"> 1804</span> }

</div>

<div class="line">

<span id="l01805"></span><span class="lineno"> 1805</span>

</div>

<div class="line">

<span id="l01806"></span><span class="lineno"> 1806</span>
<span class="keyword">const</span> QPointF pressPos =
te-\>points().first().scenePressPosition();

</div>

<div class="line">

<span id="l01807"></span><span class="lineno"> 1807</span>
<span class="keyword">const</span> QPointF lastPos =
te-\>points().first().sceneLastPosition();

</div>

<div class="line">

<span id="l01808"></span><span class="lineno"> 1808</span>
<span class="keyword">const</span> QPointF pos =
te-\>points().first().scenePosition();

</div>

<div class="line">

<span id="l01809"></span><span class="lineno"> 1809</span>

</div>

<div class="line">

<span id="l01810"></span><span class="lineno"> 1810</span>
m_verticalScrollIntercepted = m_verticalScrollIntercepted \|\|
std::abs(pos.y() - pressPos.y()) \>
qApp-\>styleHints()-\>startDragDistance() \* 3;

</div>

<div class="line">

<span id="l01811"></span><span class="lineno"> 1811</span>

</div>

<div class="line">

<span id="l01812"></span><span class="lineno"> 1812</span>
<span class="keywordflow">if</span> (m_verticalScrollIntercepted) {

</div>

<div class="line">

<span id="l01813"></span><span class="lineno"> 1813</span>
m_contentItem-\>snapToItem();

</div>

<div class="line">

<span id="l01814"></span><span class="lineno"> 1814</span> m_dragging =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l01815"></span><span class="lineno"> 1815</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l01816"></span><span class="lineno"> 1816</span> }

</div>

<div class="line">

<span id="l01817"></span><span class="lineno"> 1817</span>

</div>

<div class="line">

<span id="l01818"></span><span class="lineno"> 1818</span> QQuickItem
\*candidateItem = item;

</div>

<div class="line">

<span id="l01819"></span><span class="lineno"> 1819</span>
<span class="keywordflow">while</span> (candidateItem-\>parentItem() &&
candidateItem-\>parentItem() != m_contentItem) {

</div>

<div class="line">

<span id="l01820"></span><span class="lineno"> 1820</span> candidateItem
= candidateItem-\>parentItem();

</div>

<div class="line">

<span id="l01821"></span><span class="lineno"> 1821</span> }

</div>

<div class="line">

<span id="l01822"></span><span class="lineno"> 1822</span>
<span class="keywordflow">if</span> (candidateItem-\>parentItem() ==
m_contentItem) {

</div>

<div class="line">

<span id="l01823"></span><span class="lineno"> 1823</span>
ColumnViewAttached \*attached = qobject_cast\<ColumnViewAttached
\*\>(qmlAttachedPropertiesObject\<ColumnView\>(candidateItem,
<span class="keyword">true</span>));

</div>

<div class="line">

<span id="l01824"></span><span class="lineno"> 1824</span>
<span class="keywordflow">if</span> (attached-\>preventStealing()) {

</div>

<div class="line">

<span id="l01825"></span><span class="lineno"> 1825</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l01826"></span><span class="lineno"> 1826</span> }

</div>

<div class="line">

<span id="l01827"></span><span class="lineno"> 1827</span> }

</div>

<div class="line">

<span id="l01828"></span><span class="lineno"> 1828</span>

</div>

<div class="line">

<span id="l01829"></span><span class="lineno"> 1829</span> {

</div>

<div class="line">

<span id="l01830"></span><span class="lineno"> 1830</span>
ColumnViewAttached \*attached = qobject_cast\<ColumnViewAttached
\*\>(qmlAttachedPropertiesObject\<ColumnView\>(candidateItem,
<span class="keyword">true</span>));

</div>

<div class="line">

<span id="l01831"></span><span class="lineno"> 1831</span>

</div>

<div class="line">

<span id="l01832"></span><span class="lineno"> 1832</span>
ScrollIntentionEvent scrollIntentionEvent;

</div>

<div class="line">

<span id="l01833"></span><span class="lineno"> 1833</span>
scrollIntentionEvent.delta = pos - lastPos;

</div>

<div class="line">

<span id="l01834"></span><span class="lineno"> 1834</span>

</div>

<div class="line">

<span id="l01835"></span><span class="lineno"> 1835</span> Q_EMIT
attached-\>scrollIntention(&scrollIntentionEvent);

</div>

<div class="line">

<span id="l01836"></span><span class="lineno"> 1836</span>

</div>

<div class="line">

<span id="l01837"></span><span class="lineno"> 1837</span>
<span class="keywordflow">if</span> (scrollIntentionEvent.accepted) {

</div>

<div class="line">

<span id="l01838"></span><span class="lineno"> 1838</span>
m_verticalScrollIntercepted = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l01839"></span><span class="lineno"> 1839</span>
<span class="keyword">event</span>-\>setAccepted(<span class="keyword">true</span>);

</div>

<div class="line">

<span id="l01840"></span><span class="lineno"> 1840</span> }

</div>

<div class="line">

<span id="l01841"></span><span class="lineno"> 1841</span> }

</div>

<div class="line">

<span id="l01842"></span><span class="lineno"> 1842</span>

</div>

<div class="line">

<span id="l01843"></span><span class="lineno"> 1843</span>
<span class="keywordflow">if</span> (item-\>keepTouchGrab() \|\|
item-\>property(<span class="stringliteral">"preventStealing"</span>).toBool())
{

</div>

<div class="line">

<span id="l01844"></span><span class="lineno"> 1844</span>
m_contentItem-\>snapToItem();

</div>

<div class="line">

<span id="l01845"></span><span class="lineno"> 1845</span> m_dragging =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l01846"></span><span class="lineno"> 1846</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l01847"></span><span class="lineno"> 1847</span> }

</div>

<div class="line">

<span id="l01848"></span><span class="lineno"> 1848</span>

</div>

<div class="line">

<span id="l01849"></span><span class="lineno"> 1849</span>
<span class="keyword">const</span> <span class="keywordtype">bool</span>
wasDragging = m_dragging;

</div>

<div class="line">

<span id="l01850"></span><span class="lineno"> 1850</span>
<span class="comment">// If a drag happened, start to steal all events,
use startDragDistance \* 2 to give time to widgets to take the mouse
grab by themselves</span>

</div>

<div class="line">

<span id="l01851"></span><span class="lineno"> 1851</span> m_dragging =
!m_verticalScrollIntercepted && std::abs(pos.x() - pressPos.x()) \>
qApp-\>styleHints()-\>startDragDistance() \* 3;

</div>

<div class="line">

<span id="l01852"></span><span class="lineno"> 1852</span>

</div>

<div class="line">

<span id="l01853"></span><span class="lineno"> 1853</span>
<span class="keywordflow">if</span> (m_dragging != wasDragging) {

</div>

<div class="line">

<span id="l01854"></span><span class="lineno"> 1854</span> m_moving =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l01855"></span><span class="lineno"> 1855</span> Q_EMIT
movingChanged();

</div>

<div class="line">

<span id="l01856"></span><span class="lineno"> 1856</span> Q_EMIT
draggingChanged();

</div>

<div class="line">

<span id="l01857"></span><span class="lineno"> 1857</span> }

</div>

<div class="line">

<span id="l01858"></span><span class="lineno"> 1858</span>

</div>

<div class="line">

<span id="l01859"></span><span class="lineno"> 1859</span>
m_contentItem-\>m_lastDragDelta = pos.x() - lastPos.x();

</div>

<div class="line">

<span id="l01860"></span><span class="lineno"> 1860</span>

</div>

<div class="line">

<span id="l01861"></span><span class="lineno"> 1861</span>
<span class="keywordflow">if</span> (m_dragging) {

</div>

<div class="line">

<span id="l01862"></span><span class="lineno"> 1862</span>
m_contentItem-\>setBoundedX(m_contentItem-\>m_touchDownX -
pressPos.x() + pos.x());

</div>

<div class="line">

<span id="l01863"></span><span class="lineno"> 1863</span> }

</div>

<div class="line">

<span id="l01864"></span><span class="lineno"> 1864</span>

</div>

<div class="line">

<span id="l01865"></span><span class="lineno"> 1865</span>
te-\>setAccepted(m_dragging);

</div>

<div class="line">

<span id="l01866"></span><span class="lineno"> 1866</span>

</div>

<div class="line">

<span id="l01867"></span><span class="lineno"> 1867</span>
<span class="keywordflow">return</span> m_dragging;

</div>

<div class="line">

<span id="l01868"></span><span class="lineno"> 1868</span> }

</div>

<div class="line">

<span id="l01869"></span><span class="lineno"> 1869</span>
<span class="keywordflow">case</span> QEvent::TouchEnd:

</div>

<div class="line">

<span id="l01870"></span><span class="lineno"> 1870</span>
<span class="keywordflow">case</span> QEvent::TouchCancel: {

</div>

<div class="line">

<span id="l01871"></span><span class="lineno"> 1871</span> QTouchEvent
\*te = <span class="keyword">static_cast\<</span>QTouchEvent
\*<span class="keyword">\></span>(event);

</div>

<div class="line">

<span id="l01872"></span><span class="lineno"> 1872</span>
<span class="keywordflow">if</span>
(item-\>property(<span class="stringliteral">"preventStealing"</span>).toBool())
{

</div>

<div class="line">

<span id="l01873"></span><span class="lineno"> 1873</span>
<span class="keywordflow">return</span>
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l01874"></span><span class="lineno"> 1874</span> }

</div>

<div class="line">

<span id="l01875"></span><span class="lineno"> 1875</span>

</div>

<div class="line">

<span id="l01876"></span><span class="lineno"> 1876</span>
m_verticalScrollIntercepted = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l01877"></span><span class="lineno"> 1877</span>
<span class="comment">// if a drag happened, don't pass the event</span>

</div>

<div class="line">

<span id="l01878"></span><span class="lineno"> 1878</span>
<span class="keyword">const</span> <span class="keywordtype">bool</span>
block = m_dragging;

</div>

<div class="line">

<span id="l01879"></span><span class="lineno"> 1879</span>

</div>

<div class="line">

<span id="l01880"></span><span class="lineno"> 1880</span>
m_contentItem-\>snapToItem();

</div>

<div class="line">

<span id="l01881"></span><span class="lineno"> 1881</span>

</div>

<div class="line">

<span id="l01882"></span><span class="lineno"> 1882</span>
<span class="keywordflow">if</span> (m_dragging) {

</div>

<div class="line">

<span id="l01883"></span><span class="lineno"> 1883</span>
m_contentItem-\>m_lastDragDelta = 0;

</div>

<div class="line">

<span id="l01884"></span><span class="lineno"> 1884</span> m_dragging =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l01885"></span><span class="lineno"> 1885</span> Q_EMIT
draggingChanged();

</div>

<div class="line">

<span id="l01886"></span><span class="lineno"> 1886</span> }

</div>

<div class="line">

<span id="l01887"></span><span class="lineno"> 1887</span>

</div>

<div class="line">

<span id="l01888"></span><span class="lineno"> 1888</span>
<span class="keyword">event</span>-\>accept();

</div>

<div class="line">

<span id="l01889"></span><span class="lineno"> 1889</span>

</div>

<div class="line">

<span id="l01890"></span><span class="lineno"> 1890</span>
te-\>setAccepted(block);

</div>

<div class="line">

<span id="l01891"></span><span class="lineno"> 1891</span>
<span class="keywordflow">return</span> block;

</div>

<div class="line">

<span id="l01892"></span><span class="lineno"> 1892</span> }

</div>

<div class="line">

<span id="l01893"></span><span class="lineno"> 1893</span>
<span class="keywordflow">case</span> QEvent::MouseButtonRelease: {

</div>

<div class="line">

<span id="l01894"></span><span class="lineno"> 1894</span> QMouseEvent
\*me = <span class="keyword">static_cast\<</span>QMouseEvent
\*<span class="keyword">\></span>(event);

</div>

<div class="line">

<span id="l01895"></span><span class="lineno"> 1895</span>
<span class="keywordflow">if</span> (me-\>button() == Qt::BackButton &&
m_currentIndex \> 0) {

</div>

<div class="line">

<span id="l01896"></span><span class="lineno"> 1896</span>
setCurrentIndex(m_currentIndex - 1);

</div>

<div class="line">

<span id="l01897"></span><span class="lineno"> 1897</span>
me-\>accept();

</div>

<div class="line">

<span id="l01898"></span><span class="lineno"> 1898</span>
<span class="keywordflow">return</span>
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l01899"></span><span class="lineno"> 1899</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (me-\>button() == Qt::ForwardButton
&& m_currentIndex \<
<a href="classColumnView.html#a7285f0dcaba938b295e88b2fbd3899aa"
class="code hl_property">count</a>() - 1) {

</div>

<div class="line">

<span id="l01900"></span><span class="lineno"> 1900</span>
setCurrentIndex(m_currentIndex + 1);

</div>

<div class="line">

<span id="l01901"></span><span class="lineno"> 1901</span>
me-\>accept();

</div>

<div class="line">

<span id="l01902"></span><span class="lineno"> 1902</span>
<span class="keywordflow">return</span>
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l01903"></span><span class="lineno"> 1903</span> }

</div>

<div class="line">

<span id="l01904"></span><span class="lineno"> 1904</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l01905"></span><span class="lineno"> 1905</span> }

</div>

<div class="line">

<span id="l01906"></span><span class="lineno"> 1906</span>
<span class="keywordflow">default</span>:

</div>

<div class="line">

<span id="l01907"></span><span class="lineno"> 1907</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l01908"></span><span class="lineno"> 1908</span> }

</div>

<div class="line">

<span id="l01909"></span><span class="lineno"> 1909</span>

</div>

<div class="line">

<span id="l01910"></span><span class="lineno"> 1910</span>
<span class="keywordflow">return</span>
QQuickItem::childMouseEventFilter(item, event);

</div>

<div class="line">

<span id="l01911"></span><span class="lineno"> 1911</span>}

</div>

<div class="line">

<span id="l01912"></span><span class="lineno"> 1912</span>

</div>

<div class="line">

<span id="l01913"></span><span class="lineno">
1913</span><span class="keywordtype">bool</span>
ColumnView::event(QEvent \*event)

</div>

<div class="line">

<span id="l01914"></span><span class="lineno"> 1914</span>{

</div>

<div class="line">

<span id="l01915"></span><span class="lineno"> 1915</span>
<span class="keywordflow">if</span> (!m_interactive) {

</div>

<div class="line">

<span id="l01916"></span><span class="lineno"> 1916</span>
<span class="keywordflow">return</span> QQuickItem::event(event);

</div>

<div class="line">

<span id="l01917"></span><span class="lineno"> 1917</span> }

</div>

<div class="line">

<span id="l01918"></span><span class="lineno"> 1918</span>
<span class="keywordflow">switch</span> (event-\>type()) {

</div>

<div class="line">

<span id="l01919"></span><span class="lineno"> 1919</span>
<span class="keywordflow">case</span> QEvent::TouchBegin: {

</div>

<div class="line">

<span id="l01920"></span><span class="lineno"> 1920</span> QTouchEvent
\*te = <span class="keyword">static_cast\<</span>QTouchEvent
\*<span class="keyword">\></span>(event);

</div>

<div class="line">

<span id="l01921"></span><span class="lineno"> 1921</span>

</div>

<div class="line">

<span id="l01922"></span><span class="lineno"> 1922</span>
<span class="keywordflow">if</span> (te-\>pointCount() != 1) {

</div>

<div class="line">

<span id="l01923"></span><span class="lineno"> 1923</span>
m_contentItem-\>snapToItem();

</div>

<div class="line">

<span id="l01924"></span><span class="lineno"> 1924</span> m_dragging =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l01925"></span><span class="lineno"> 1925</span> }

</div>

<div class="line">

<span id="l01926"></span><span class="lineno"> 1926</span>
m_contentItem-\>m_touchDownX = m_contentItem-\>x();

</div>

<div class="line">

<span id="l01927"></span><span class="lineno"> 1927</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l01928"></span><span class="lineno"> 1928</span> }

</div>

<div class="line">

<span id="l01929"></span><span class="lineno"> 1929</span>
<span class="keywordflow">case</span> QEvent::TouchUpdate: {

</div>

<div class="line">

<span id="l01930"></span><span class="lineno"> 1930</span> QTouchEvent
\*te = <span class="keyword">static_cast\<</span>QTouchEvent
\*<span class="keyword">\></span>(event);

</div>

<div class="line">

<span id="l01931"></span><span class="lineno"> 1931</span>

</div>

<div class="line">

<span id="l01932"></span><span class="lineno"> 1932</span>
<span class="keywordflow">if</span> (te-\>pointCount() != 1) {

</div>

<div class="line">

<span id="l01933"></span><span class="lineno"> 1933</span>
m_contentItem-\>snapToItem();

</div>

<div class="line">

<span id="l01934"></span><span class="lineno"> 1934</span> m_dragging =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l01935"></span><span class="lineno"> 1935</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l01936"></span><span class="lineno"> 1936</span> }

</div>

<div class="line">

<span id="l01937"></span><span class="lineno"> 1937</span>

</div>

<div class="line">

<span id="l01938"></span><span class="lineno"> 1938</span> m_dragging =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l01939"></span><span class="lineno"> 1939</span>

</div>

<div class="line">

<span id="l01940"></span><span class="lineno"> 1940</span>
<span class="keyword">const</span> QEventPoint point =
te-\>points().first();

</div>

<div class="line">

<span id="l01941"></span><span class="lineno"> 1941</span>

</div>

<div class="line">

<span id="l01942"></span><span class="lineno"> 1942</span>
m_contentItem-\>m_lastDragDelta = point.scenePosition().x() -
point.sceneLastPosition().x();

</div>

<div class="line">

<span id="l01943"></span><span class="lineno"> 1943</span>
m_contentItem-\>setBoundedX(m_contentItem-\>m_touchDownX -
point.scenePressPosition().x() + point.scenePosition().x());

</div>

<div class="line">

<span id="l01944"></span><span class="lineno"> 1944</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l01945"></span><span class="lineno"> 1945</span> }

</div>

<div class="line">

<span id="l01946"></span><span class="lineno"> 1946</span>
<span class="keywordflow">case</span> QEvent::TouchEnd:

</div>

<div class="line">

<span id="l01947"></span><span class="lineno"> 1947</span>
<span class="keywordflow">case</span> QEvent::TouchCancel:

</div>

<div class="line">

<span id="l01948"></span><span class="lineno"> 1948</span>
m_contentItem-\>snapToItem();

</div>

<div class="line">

<span id="l01949"></span><span class="lineno"> 1949</span> m_dragging =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l01950"></span><span class="lineno"> 1950</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l01951"></span><span class="lineno"> 1951</span>
<span class="keywordflow">default</span>:

</div>

<div class="line">

<span id="l01952"></span><span class="lineno"> 1952</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l01953"></span><span class="lineno"> 1953</span> }

</div>

<div class="line">

<span id="l01954"></span><span class="lineno"> 1954</span>
<span class="keywordflow">return</span> QQuickItem::event(event);

</div>

<div class="line">

<span id="l01955"></span><span class="lineno"> 1955</span>}

</div>

<div class="line">

<span id="l01956"></span><span class="lineno"> 1956</span>

</div>

<div class="line">

<span id="l01957"></span><span class="lineno">
1957</span><span class="keywordtype">void</span>
ColumnView::mousePressEvent(QMouseEvent \*event)

</div>

<div class="line">

<span id="l01958"></span><span class="lineno"> 1958</span>{

</div>

<div class="line">

<span id="l01959"></span><span class="lineno"> 1959</span>
<span class="keywordflow">if</span> (!m_acceptsMouse && event-\>source()
== Qt::MouseEventNotSynthesized) {

</div>

<div class="line">

<span id="l01960"></span><span class="lineno"> 1960</span>
<span class="keyword">event</span>-\>setAccepted(<span class="keyword">false</span>);

</div>

<div class="line">

<span id="l01961"></span><span class="lineno"> 1961</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l01962"></span><span class="lineno"> 1962</span> }

</div>

<div class="line">

<span id="l01963"></span><span class="lineno"> 1963</span>

</div>

<div class="line">

<span id="l01964"></span><span class="lineno"> 1964</span>
<span class="keywordflow">if</span> (event-\>button() == Qt::BackButton
\|\| event-\>button() == Qt::ForwardButton) {

</div>

<div class="line">

<span id="l01965"></span><span class="lineno"> 1965</span>
<span class="keyword">event</span>-\>accept();

</div>

<div class="line">

<span id="l01966"></span><span class="lineno"> 1966</span> }

</div>

<div class="line">

<span id="l01967"></span><span class="lineno"> 1967</span>}

</div>

<div class="line">

<span id="l01968"></span><span class="lineno"> 1968</span>

</div>

<div class="line">

<span id="l01969"></span><span class="lineno">
1969</span><span class="keywordtype">void</span>
ColumnView::mouseReleaseEvent(QMouseEvent \*event)

</div>

<div class="line">

<span id="l01970"></span><span class="lineno"> 1970</span>{

</div>

<div class="line">

<span id="l01971"></span><span class="lineno"> 1971</span>
<span class="keywordflow">if</span> (event-\>button() == Qt::BackButton
&& m_currentIndex \> 0) {

</div>

<div class="line">

<span id="l01972"></span><span class="lineno"> 1972</span>
setCurrentIndex(m_currentIndex - 1);

</div>

<div class="line">

<span id="l01973"></span><span class="lineno"> 1973</span>
<span class="keyword">event</span>-\>accept();

</div>

<div class="line">

<span id="l01974"></span><span class="lineno"> 1974</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l01975"></span><span class="lineno"> 1975</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (event-\>button() ==
Qt::ForwardButton) {

</div>

<div class="line">

<span id="l01976"></span><span class="lineno"> 1976</span>
setCurrentIndex(m_currentIndex + 1);

</div>

<div class="line">

<span id="l01977"></span><span class="lineno"> 1977</span>
<span class="keyword">event</span>-\>accept();

</div>

<div class="line">

<span id="l01978"></span><span class="lineno"> 1978</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l01979"></span><span class="lineno"> 1979</span> }

</div>

<div class="line">

<span id="l01980"></span><span class="lineno"> 1980</span>}

</div>

<div class="line">

<span id="l01981"></span><span class="lineno"> 1981</span>

</div>

<div class="line">

<span id="l01982"></span><span class="lineno">
1982</span><span class="keywordtype">void</span>
ColumnView::classBegin()

</div>

<div class="line">

<span id="l01983"></span><span class="lineno"> 1983</span>{

</div>

<div class="line">

<span id="l01984"></span><span class="lineno"> 1984</span>
<span class="keyword">auto</span> syncColumnWidth =
\[<span class="keyword">this</span>\]() {

</div>

<div class="line">

<span id="l01985"></span><span class="lineno"> 1985</span>
m_contentItem-\>m_columnWidth =
privateQmlComponentsPoolSelf-\>instance(qmlEngine(<span class="keyword">this</span>))-\>m_units-\>gridUnit()
\* 20;

</div>

<div class="line">

<span id="l01986"></span><span class="lineno"> 1986</span> Q_EMIT
columnWidthChanged();

</div>

<div class="line">

<span id="l01987"></span><span class="lineno"> 1987</span> };

</div>

<div class="line">

<span id="l01988"></span><span class="lineno"> 1988</span>

</div>

<div class="line">

<span id="l01989"></span><span class="lineno"> 1989</span>
connect(QmlComponentsPoolSingleton::instance(qmlEngine(<span class="keyword">this</span>)),
&QmlComponentsPool::gridUnitChanged, <span class="keyword">this</span>,
syncColumnWidth);

</div>

<div class="line">

<span id="l01990"></span><span class="lineno"> 1990</span>
syncColumnWidth();

</div>

<div class="line">

<span id="l01991"></span><span class="lineno"> 1991</span>

</div>

<div class="line">

<span id="l01992"></span><span class="lineno"> 1992</span>
<span class="keyword">auto</span> syncDuration =
\[<span class="keyword">this</span>\]() {

</div>

<div class="line">

<span id="l01993"></span><span class="lineno"> 1993</span>
m_contentItem-\>m_slideAnim-\>setDuration(QmlComponentsPoolSingleton::instance(qmlEngine(<span class="keyword">this</span>))-\>m_units-\>veryLongDuration());

</div>

<div class="line">

<span id="l01994"></span><span class="lineno"> 1994</span> Q_EMIT
scrollDurationChanged();

</div>

<div class="line">

<span id="l01995"></span><span class="lineno"> 1995</span> };

</div>

<div class="line">

<span id="l01996"></span><span class="lineno"> 1996</span>

</div>

<div class="line">

<span id="l01997"></span><span class="lineno"> 1997</span>
connect(QmlComponentsPoolSingleton::instance(qmlEngine(<span class="keyword">this</span>)),
&QmlComponentsPool::longDurationChanged,
<span class="keyword">this</span>, syncDuration);

</div>

<div class="line">

<span id="l01998"></span><span class="lineno"> 1998</span>
syncDuration();

</div>

<div class="line">

<span id="l01999"></span><span class="lineno"> 1999</span>

</div>

<div class="line">

<span id="l02000"></span><span class="lineno"> 2000</span>
QQuickItem::classBegin();

</div>

<div class="line">

<span id="l02001"></span><span class="lineno"> 2001</span>}

</div>

<div class="line">

<span id="l02002"></span><span class="lineno"> 2002</span>

</div>

<div class="line">

<span id="l02003"></span><span class="lineno">
2003</span><span class="keywordtype">void</span>
ColumnView::componentComplete()

</div>

<div class="line">

<span id="l02004"></span><span class="lineno"> 2004</span>{

</div>

<div class="line">

<span id="l02005"></span><span class="lineno"> 2005</span> m_complete =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l02006"></span><span class="lineno"> 2006</span>
QQuickItem::componentComplete();

</div>

<div class="line">

<span id="l02007"></span><span class="lineno"> 2007</span>}

</div>

<div class="line">

<span id="l02008"></span><span class="lineno"> 2008</span>

</div>

<div class="line">

<span id="l02009"></span><span class="lineno">
2009</span><span class="keywordtype">void</span>
ColumnView::updatePolish()

</div>

<div class="line">

<span id="l02010"></span><span class="lineno"> 2010</span>{

</div>

<div class="line">

<span id="l02011"></span><span class="lineno"> 2011</span>
m_contentItem-\>layoutItems();

</div>

<div class="line">

<span id="l02012"></span><span class="lineno"> 2012</span>}

</div>

<div class="line">

<span id="l02013"></span><span class="lineno"> 2013</span>

</div>

<div class="line">

<span id="l02014"></span><span class="lineno">
2014</span><span class="keywordtype">void</span>
ColumnView::itemChange(QQuickItem::ItemChange change,
<span class="keyword">const</span> QQuickItem::ItemChangeData &value)

</div>

<div class="line">

<span id="l02015"></span><span class="lineno"> 2015</span>{

</div>

<div class="line">

<span id="l02016"></span><span class="lineno"> 2016</span>
<span class="keywordflow">switch</span> (change) {

</div>

<div class="line">

<span id="l02017"></span><span class="lineno"> 2017</span>
<span class="keywordflow">case</span> QQuickItem::ItemChildAddedChange:

</div>

<div class="line">

<span id="l02018"></span><span class="lineno"> 2018</span>
<span class="keywordflow">if</span> (m_contentItem && value.item !=
m_contentItem &&
!value.item-\>inherits(<span class="stringliteral">"QQuickRepeater"</span>))
{

</div>

<div class="line">

<span id="l02019"></span><span class="lineno"> 2019</span>
<a href="classColumnView.html#a7f2e27c3699eb1903702e182b9141d7b"
class="code hl_slot">addItem</a>(value.item);

</div>

<div class="line">

<span id="l02020"></span><span class="lineno"> 2020</span> }

</div>

<div class="line">

<span id="l02021"></span><span class="lineno"> 2021</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l02022"></span><span class="lineno"> 2022</span>
<span class="keywordflow">default</span>:

</div>

<div class="line">

<span id="l02023"></span><span class="lineno"> 2023</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l02024"></span><span class="lineno"> 2024</span> }

</div>

<div class="line">

<span id="l02025"></span><span class="lineno"> 2025</span>
QQuickItem::itemChange(change, value);

</div>

<div class="line">

<span id="l02026"></span><span class="lineno"> 2026</span>}

</div>

<div class="line">

<span id="l02027"></span><span class="lineno"> 2027</span>

</div>

<div class="line">

<span id="l02028"></span><span class="lineno">
2028</span><span class="keywordtype">void</span>
ColumnView::contentChildren_append(QQmlListProperty\<QQuickItem\>
\*prop, QQuickItem \*item)

</div>

<div class="line">

<span id="l02029"></span><span class="lineno"> 2029</span>{

</div>

<div class="line">

<span id="l02030"></span><span class="lineno"> 2030</span>
<span class="comment">// This can only be called from QML</span>

</div>

<div class="line">

<span id="l02031"></span><span class="lineno"> 2031</span> ColumnView
\*view = <span class="keyword">static_cast\<</span>ColumnView
\*<span class="keyword">\></span>(prop-\>object);

</div>

<div class="line">

<span id="l02032"></span><span class="lineno"> 2032</span>
<span class="keywordflow">if</span> (!view \|\| !item) {

</div>

<div class="line">

<span id="l02033"></span><span class="lineno"> 2033</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l02034"></span><span class="lineno"> 2034</span> }

</div>

<div class="line">

<span id="l02035"></span><span class="lineno"> 2035</span>
view-\><a href="classColumnView.html#a7f2e27c3699eb1903702e182b9141d7b"
class="code hl_slot">addItem</a>(item);

</div>

<div class="line">

<span id="l02036"></span><span class="lineno"> 2036</span>}

</div>

<div class="line">

<span id="l02037"></span><span class="lineno"> 2037</span>

</div>

<div class="line">

<span id="l02038"></span><span class="lineno"> 2038</span>qsizetype
ColumnView::contentChildren_count(QQmlListProperty\<QQuickItem\> \*prop)

</div>

<div class="line">

<span id="l02039"></span><span class="lineno"> 2039</span>{

</div>

<div class="line">

<span id="l02040"></span><span class="lineno"> 2040</span> ColumnView
\*view = <span class="keyword">static_cast\<</span>ColumnView
\*<span class="keyword">\></span>(prop-\>object);

</div>

<div class="line">

<span id="l02041"></span><span class="lineno"> 2041</span>
<span class="keywordflow">if</span> (!view) {

</div>

<div class="line">

<span id="l02042"></span><span class="lineno"> 2042</span>
<span class="keywordflow">return</span> 0;

</div>

<div class="line">

<span id="l02043"></span><span class="lineno"> 2043</span> }

</div>

<div class="line">

<span id="l02044"></span><span class="lineno"> 2044</span>

</div>

<div class="line">

<span id="l02045"></span><span class="lineno"> 2045</span>
<span class="keywordflow">return</span>
view-\>m_contentItem-\>m_items.count();

</div>

<div class="line">

<span id="l02046"></span><span class="lineno"> 2046</span>}

</div>

<div class="line">

<span id="l02047"></span><span class="lineno"> 2047</span>

</div>

<div class="line">

<span id="l02048"></span><span class="lineno"> 2048</span>QQuickItem
\*ColumnView::contentChildren_at(QQmlListProperty\<QQuickItem\> \*prop,
qsizetype index)

</div>

<div class="line">

<span id="l02049"></span><span class="lineno"> 2049</span>{

</div>

<div class="line">

<span id="l02050"></span><span class="lineno"> 2050</span> ColumnView
\*view = <span class="keyword">static_cast\<</span>ColumnView
\*<span class="keyword">\></span>(prop-\>object);

</div>

<div class="line">

<span id="l02051"></span><span class="lineno"> 2051</span>
<span class="keywordflow">if</span> (!view) {

</div>

<div class="line">

<span id="l02052"></span><span class="lineno"> 2052</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l02053"></span><span class="lineno"> 2053</span> }

</div>

<div class="line">

<span id="l02054"></span><span class="lineno"> 2054</span>

</div>

<div class="line">

<span id="l02055"></span><span class="lineno"> 2055</span>
<span class="keywordflow">if</span> (index \< 0 \|\| index \>=
view-\>m_contentItem-\>m_items.count()) {

</div>

<div class="line">

<span id="l02056"></span><span class="lineno"> 2056</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l02057"></span><span class="lineno"> 2057</span> }

</div>

<div class="line">

<span id="l02058"></span><span class="lineno"> 2058</span>
<span class="keywordflow">return</span>
view-\>m_contentItem-\>m_items.value(index);

</div>

<div class="line">

<span id="l02059"></span><span class="lineno"> 2059</span>}

</div>

<div class="line">

<span id="l02060"></span><span class="lineno"> 2060</span>

</div>

<div class="line">

<span id="l02061"></span><span class="lineno">
2061</span><span class="keywordtype">void</span>
ColumnView::contentChildren_clear(QQmlListProperty\<QQuickItem\> \*prop)

</div>

<div class="line">

<span id="l02062"></span><span class="lineno"> 2062</span>{

</div>

<div class="line">

<span id="l02063"></span><span class="lineno"> 2063</span> ColumnView
\*view = <span class="keyword">static_cast\<</span>ColumnView
\*<span class="keyword">\></span>(prop-\>object);

</div>

<div class="line">

<span id="l02064"></span><span class="lineno"> 2064</span>
<span class="keywordflow">if</span> (!view) {

</div>

<div class="line">

<span id="l02065"></span><span class="lineno"> 2065</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l02066"></span><span class="lineno"> 2066</span> }

</div>

<div class="line">

<span id="l02067"></span><span class="lineno"> 2067</span>

</div>

<div class="line">

<span id="l02068"></span><span class="lineno"> 2068</span>
view-\><a href="classColumnView.html#a9434ac01a4dc7a1e9b0706f8f9b34b60"
class="code hl_slot">clear</a>();

</div>

<div class="line">

<span id="l02069"></span><span class="lineno"> 2069</span>}

</div>

<div class="line">

<span id="l02070"></span><span class="lineno"> 2070</span>

</div>

<div class="line">

<span id="l02071"></span><span class="lineno">
2071</span>QQmlListProperty\<QQuickItem\>
<a href="classColumnView.html#a1f4edad7a5125d25ce9955a14ab0f1d3"
class="code hl_property">ColumnView::contentChildren</a>()

</div>

<div class="line">

<span id="l02072"></span><span class="lineno"> 2072</span>{

</div>

<div class="line">

<span id="l02073"></span><span class="lineno"> 2073</span>
<span class="keywordflow">return</span>
QQmlListProperty\<QQuickItem\>(<span class="keyword">this</span>,
<span class="comment">//</span>

</div>

<div class="line">

<span id="l02074"></span><span class="lineno"> 2074</span>
<span class="keyword">nullptr</span>,

</div>

<div class="line">

<span id="l02075"></span><span class="lineno"> 2075</span>
contentChildren_append,

</div>

<div class="line">

<span id="l02076"></span><span class="lineno"> 2076</span>
contentChildren_count,

</div>

<div class="line">

<span id="l02077"></span><span class="lineno"> 2077</span>
contentChildren_at,

</div>

<div class="line">

<span id="l02078"></span><span class="lineno"> 2078</span>
contentChildren_clear);

</div>

<div class="line">

<span id="l02079"></span><span class="lineno"> 2079</span>}

</div>

<div class="line">

<span id="l02080"></span><span class="lineno"> 2080</span>

</div>

<div class="line">

<span id="l02081"></span><span class="lineno">
2081</span><span class="keywordtype">void</span>
ColumnView::contentData_append(QQmlListProperty\<QObject\> \*prop,
QObject \*<span class="keywordtype">object</span>)

</div>

<div class="line">

<span id="l02082"></span><span class="lineno"> 2082</span>{

</div>

<div class="line">

<span id="l02083"></span><span class="lineno"> 2083</span> ColumnView
\*view = <span class="keyword">static_cast\<</span>ColumnView
\*<span class="keyword">\></span>(prop-\>object);

</div>

<div class="line">

<span id="l02084"></span><span class="lineno"> 2084</span>
<span class="keywordflow">if</span> (!view) {

</div>

<div class="line">

<span id="l02085"></span><span class="lineno"> 2085</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l02086"></span><span class="lineno"> 2086</span> }

</div>

<div class="line">

<span id="l02087"></span><span class="lineno"> 2087</span>

</div>

<div class="line">

<span id="l02088"></span><span class="lineno"> 2088</span>
view-\>m_contentData.append(<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l02089"></span><span class="lineno"> 2089</span> QQuickItem
\*item = qobject_cast\<QQuickItem
\*\>(<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l02090"></span><span class="lineno"> 2090</span>
<span class="comment">// exclude repeaters from layout</span>

</div>

<div class="line">

<span id="l02091"></span><span class="lineno"> 2091</span>
<span class="keywordflow">if</span> (item &&
item-\>inherits(<span class="stringliteral">"QQuickRepeater"</span>)) {

</div>

<div class="line">

<span id="l02092"></span><span class="lineno"> 2092</span>
item-\>setParentItem(view);

</div>

<div class="line">

<span id="l02093"></span><span class="lineno"> 2093</span>

</div>

<div class="line">

<span id="l02094"></span><span class="lineno"> 2094</span> connect(item,
SIGNAL(modelChanged()), view-\>m_contentItem,
SLOT(updateRepeaterModel()));

</div>

<div class="line">

<span id="l02095"></span><span class="lineno"> 2095</span>

</div>

<div class="line">

<span id="l02096"></span><span class="lineno"> 2096</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (item) {

</div>

<div class="line">

<span id="l02097"></span><span class="lineno"> 2097</span>
view-\><a href="classColumnView.html#a7f2e27c3699eb1903702e182b9141d7b"
class="code hl_slot">addItem</a>(item);

</div>

<div class="line">

<span id="l02098"></span><span class="lineno"> 2098</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l02099"></span><span class="lineno"> 2099</span>
<span class="keywordtype">object</span>-\>setParent(view);

</div>

<div class="line">

<span id="l02100"></span><span class="lineno"> 2100</span> }

</div>

<div class="line">

<span id="l02101"></span><span class="lineno"> 2101</span>}

</div>

<div class="line">

<span id="l02102"></span><span class="lineno"> 2102</span>

</div>

<div class="line">

<span id="l02103"></span><span class="lineno"> 2103</span>qsizetype
ColumnView::contentData_count(QQmlListProperty\<QObject\> \*prop)

</div>

<div class="line">

<span id="l02104"></span><span class="lineno"> 2104</span>{

</div>

<div class="line">

<span id="l02105"></span><span class="lineno"> 2105</span> ColumnView
\*view = <span class="keyword">static_cast\<</span>ColumnView
\*<span class="keyword">\></span>(prop-\>object);

</div>

<div class="line">

<span id="l02106"></span><span class="lineno"> 2106</span>
<span class="keywordflow">if</span> (!view) {

</div>

<div class="line">

<span id="l02107"></span><span class="lineno"> 2107</span>
<span class="keywordflow">return</span> 0;

</div>

<div class="line">

<span id="l02108"></span><span class="lineno"> 2108</span> }

</div>

<div class="line">

<span id="l02109"></span><span class="lineno"> 2109</span>

</div>

<div class="line">

<span id="l02110"></span><span class="lineno"> 2110</span>
<span class="keywordflow">return</span> view-\>m_contentData.count();

</div>

<div class="line">

<span id="l02111"></span><span class="lineno"> 2111</span>}

</div>

<div class="line">

<span id="l02112"></span><span class="lineno"> 2112</span>

</div>

<div class="line">

<span id="l02113"></span><span class="lineno"> 2113</span>QObject
\*ColumnView::contentData_at(QQmlListProperty\<QObject\> \*prop,
qsizetype index)

</div>

<div class="line">

<span id="l02114"></span><span class="lineno"> 2114</span>{

</div>

<div class="line">

<span id="l02115"></span><span class="lineno"> 2115</span> ColumnView
\*view = <span class="keyword">static_cast\<</span>ColumnView
\*<span class="keyword">\></span>(prop-\>object);

</div>

<div class="line">

<span id="l02116"></span><span class="lineno"> 2116</span>
<span class="keywordflow">if</span> (!view) {

</div>

<div class="line">

<span id="l02117"></span><span class="lineno"> 2117</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l02118"></span><span class="lineno"> 2118</span> }

</div>

<div class="line">

<span id="l02119"></span><span class="lineno"> 2119</span>

</div>

<div class="line">

<span id="l02120"></span><span class="lineno"> 2120</span>
<span class="keywordflow">if</span> (index \< 0 \|\| index \>=
view-\>m_contentData.count()) {

</div>

<div class="line">

<span id="l02121"></span><span class="lineno"> 2121</span>
<span class="keywordflow">return</span>
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l02122"></span><span class="lineno"> 2122</span> }

</div>

<div class="line">

<span id="l02123"></span><span class="lineno"> 2123</span>
<span class="keywordflow">return</span>
view-\>m_contentData.value(index);

</div>

<div class="line">

<span id="l02124"></span><span class="lineno"> 2124</span>}

</div>

<div class="line">

<span id="l02125"></span><span class="lineno"> 2125</span>

</div>

<div class="line">

<span id="l02126"></span><span class="lineno">
2126</span><span class="keywordtype">void</span>
ColumnView::contentData_clear(QQmlListProperty\<QObject\> \*prop)

</div>

<div class="line">

<span id="l02127"></span><span class="lineno"> 2127</span>{

</div>

<div class="line">

<span id="l02128"></span><span class="lineno"> 2128</span> ColumnView
\*view = <span class="keyword">static_cast\<</span>ColumnView
\*<span class="keyword">\></span>(prop-\>object);

</div>

<div class="line">

<span id="l02129"></span><span class="lineno"> 2129</span>
<span class="keywordflow">if</span> (!view) {

</div>

<div class="line">

<span id="l02130"></span><span class="lineno"> 2130</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l02131"></span><span class="lineno"> 2131</span> }

</div>

<div class="line">

<span id="l02132"></span><span class="lineno"> 2132</span>

</div>

<div class="line">

<span id="l02133"></span><span class="lineno"> 2133</span>
view-\><a href="classColumnView.html#a9434ac01a4dc7a1e9b0706f8f9b34b60"
class="code hl_slot">clear</a>();

</div>

<div class="line">

<span id="l02134"></span><span class="lineno"> 2134</span>
view-\>m_contentData.clear();

</div>

<div class="line">

<span id="l02135"></span><span class="lineno"> 2135</span>}

</div>

<div class="line">

<span id="l02136"></span><span class="lineno"> 2136</span>

</div>

<div class="line">

<span id="l02137"></span><span class="lineno">
2137</span>QQmlListProperty\<QObject\>
<a href="classColumnView.html#a2af033fd7df09ab144e022a8ecafab99"
class="code hl_property">ColumnView::contentData</a>()

</div>

<div class="line">

<span id="l02138"></span><span class="lineno"> 2138</span>{

</div>

<div class="line">

<span id="l02139"></span><span class="lineno"> 2139</span>
<span class="keywordflow">return</span>
QQmlListProperty\<QObject\>(<span class="keyword">this</span>,
<span class="comment">//</span>

</div>

<div class="line">

<span id="l02140"></span><span class="lineno"> 2140</span>
<span class="keyword">nullptr</span>,

</div>

<div class="line">

<span id="l02141"></span><span class="lineno"> 2141</span>
contentData_append,

</div>

<div class="line">

<span id="l02142"></span><span class="lineno"> 2142</span>
contentData_count,

</div>

<div class="line">

<span id="l02143"></span><span class="lineno"> 2143</span>
contentData_at,

</div>

<div class="line">

<span id="l02144"></span><span class="lineno"> 2144</span>
contentData_clear);

</div>

<div class="line">

<span id="l02145"></span><span class="lineno"> 2145</span>}

</div>

<div class="line">

<span id="l02146"></span><span class="lineno"> 2146</span>

</div>

<div class="line">

<span id="l02147"></span><span class="lineno">
2147</span><span class="preprocessor">\#include
"moc_columnview.cpp"</span>

</div>

<div class="line">

<span id="l02148"></span><span class="lineno">
2148</span><span class="preprocessor">\#include
"moc_columnview_p.cpp"</span>

</div>

<div id="aclassColumnView_html" class="ttc">

<div class="ttname">

[ColumnView](classColumnView.html)

</div>

<div class="ttdoc">

A container that lays out items horizontally in a row.

</div>

<div class="ttdef">

**Definition** [columnview.h:277](columnview_8h_source.html#l00276)

</div>

</div>

<div id="aclassColumnView_html_a103a70cfc214fe7b1cb09f34608390de"
class="ttc">

<div class="ttname">

[ColumnView::savedState](classColumnView.html#a103a70cfc214fe7b1cb09f34608390de)

</div>

<div class="ttdeci">

QString savedState

</div>

<div class="ttdef">

**Definition** [columnview.h:461](columnview_8h_source.html#l00461)

</div>

</div>

<div id="aclassColumnView_html_a1aab83c4d73cee96e591e8134827b9ca"
class="ttc">

<div class="ttname">

[ColumnView::removeItem](classColumnView.html#a1aab83c4d73cee96e591e8134827b9ca)

</div>

<div class="ttdeci">

QQuickItem \* removeItem(QQuickItem \*item)

</div>

<div class="ttdoc">

This method removes the specified item from the view.

</div>

<div class="ttdef">

**Definition** [columnview.cpp:1488](#l01488)

</div>

</div>

<div id="aclassColumnView_html_a1f4edad7a5125d25ce9955a14ab0f1d3"
class="ttc">

<div class="ttname">

[ColumnView::contentChildren](classColumnView.html#a1f4edad7a5125d25ce9955a14ab0f1d3)

</div>

<div class="ttdeci">

QQmlListProperty\< QQuickItem \> contentChildren

</div>

<div class="ttdef">

**Definition** [columnview.h:435](columnview_8h_source.html#l00435)

</div>

</div>

<div id="aclassColumnView_html_a228f3a81dbc8872a6192071b45fe5373"
class="ttc">

<div class="ttname">

[ColumnView::moving](classColumnView.html#a228f3a81dbc8872a6192071b45fe5373)

</div>

<div class="ttdeci">

bool moving

</div>

<div class="ttdef">

**Definition** [columnview.h:413](columnview_8h_source.html#l00413)

</div>

</div>

<div id="aclassColumnView_html_a2af033fd7df09ab144e022a8ecafab99"
class="ttc">

<div class="ttname">

[ColumnView::contentData](classColumnView.html#a2af033fd7df09ab144e022a8ecafab99)

</div>

<div class="ttdeci">

QQmlListProperty\< QObject \> contentData

</div>

<div class="ttdef">

**Definition** [columnview.h:442](columnview_8h_source.html#l00442)

</div>

</div>

<div id="aclassColumnView_html_a32eb264314ea21e8e3f96f24a9d4c2ae"
class="ttc">

<div class="ttname">

[ColumnView::itemRemoved](classColumnView.html#a32eb264314ea21e8e3f96f24a9d4c2ae)

</div>

<div class="ttdeci">

void itemRemoved(QQuickItem \*item)

</div>

</div>

<div id="aclassColumnView_html_a3cf8321b4e480528cde18dec9d2305d8"
class="ttc">

<div class="ttname">

[ColumnView::pop](classColumnView.html#a3cf8321b4e480528cde18dec9d2305d8)

</div>

<div class="ttdeci">

Q_INVOKABLE QQuickItem \* pop(const QVariant &item)

</div>

<div class="ttdoc">

This method removes all the items after the specified item or index from
the view and returns the las...

</div>

<div class="ttdef">

**Definition** [columnview.cpp:1629](#l01629)

</div>

</div>

<div id="aclassColumnView_html_a48d969346d02b4936ba322248dfbb9df"
class="ttc">

<div class="ttname">

[ColumnView::contentItem](classColumnView.html#a48d969346d02b4936ba322248dfbb9df)

</div>

<div class="ttdeci">

QQuickItem \* contentItem

</div>

<div class="ttdef">

**Definition** [columnview.h:329](columnview_8h_source.html#l00329)

</div>

</div>

<div id="aclassColumnView_html_a4c3b07207020d9a3d8817902556c1082"
class="ttc">

<div class="ttname">

[ColumnView::currentIndex](classColumnView.html#a4c3b07207020d9a3d8817902556c1082)

</div>

<div class="ttdeci">

int currentIndex

</div>

<div class="ttdef">

**Definition** [columnview.h:313](columnview_8h_source.html#l00313)

</div>

</div>

<div id="aclassColumnView_html_a5b6b977e5e3ea07d885a969491071276"
class="ttc">

<div class="ttname">

[ColumnView::replaceItem](classColumnView.html#a5b6b977e5e3ea07d885a969491071276)

</div>

<div class="ttdeci">

void replaceItem(int pos, QQuickItem \*item)

</div>

<div class="ttdef">

**Definition** [columnview.cpp:1396](#l01396)

</div>

</div>

<div id="aclassColumnView_html_a635e157840722a9e4fae53aaf5f80c57"
class="ttc">

<div class="ttname">

[ColumnView::trailingVisibleItem](classColumnView.html#a635e157840722a9e4fae53aaf5f80c57)

</div>

<div class="ttdeci">

QQuickItem \* trailingVisibleItem

</div>

<div class="ttdef">

**Definition** [columnview.h:396](columnview_8h_source.html#l00396)

</div>

</div>

<div id="aclassColumnView_html_a7143b1064876e9b13917074ab73c18c2"
class="ttc">

<div class="ttname">

[ColumnView::topPadding](classColumnView.html#a7143b1064876e9b13917074ab73c18c2)

</div>

<div class="ttdeci">

qreal topPadding

</div>

<div class="ttdef">

**Definition** [columnview.h:351](columnview_8h_source.html#l00351)

</div>

</div>

<div id="aclassColumnView_html_a7285f0dcaba938b295e88b2fbd3899aa"
class="ttc">

<div class="ttname">

[ColumnView::count](classColumnView.html#a7285f0dcaba938b295e88b2fbd3899aa)

</div>

<div class="ttdeci">

int count

</div>

<div class="ttdef">

**Definition** [columnview.h:306](columnview_8h_source.html#l00306)

</div>

</div>

<div id="aclassColumnView_html_a7f2e27c3699eb1903702e182b9141d7b"
class="ttc">

<div class="ttname">

[ColumnView::addItem](classColumnView.html#a7f2e27c3699eb1903702e182b9141d7b)

</div>

<div class="ttdeci">

void addItem(QQuickItem \*item)

</div>

<div class="ttdef">

**Definition** [columnview.cpp:1331](#l01331)

</div>

</div>

<div id="aclassColumnView_html_a805e8590dec61d495468773e8921e970"
class="ttc">

<div class="ttname">

[ColumnView::itemAt](classColumnView.html#a805e8590dec61d495468773e8921e970)

</div>

<div class="ttdeci">

QQuickItem \* itemAt(qreal x, qreal y)

</div>

<div class="ttdef">

**Definition** [columnview.cpp:1724](#l01724)

</div>

</div>

<div id="aclassColumnView_html_a84a27474066e09b34822cb7c5ebb755c"
class="ttc">

<div class="ttname">

[ColumnView::containsItem](classColumnView.html#a84a27474066e09b34822cb7c5ebb755c)

</div>

<div class="ttdeci">

bool containsItem(QQuickItem \*item)

</div>

<div class="ttdef">

**Definition** [columnview.cpp:1719](#l01719)

</div>

</div>

<div id="aclassColumnView_html_a9434ac01a4dc7a1e9b0706f8f9b34b60"
class="ttc">

<div class="ttname">

[ColumnView::clear](classColumnView.html#a9434ac01a4dc7a1e9b0706f8f9b34b60)

</div>

<div class="ttdeci">

void clear()

</div>

<div class="ttdef">

**Definition** [columnview.cpp:1707](#l01707)

</div>

</div>

<div id="aclassColumnView_html_a995d13cfc763b980d86d740e7e07fc4f"
class="ttc">

<div class="ttname">

[ColumnView::columnWidth](classColumnView.html#a995d13cfc763b980d86d740e7e07fc4f)

</div>

<div class="ttdeci">

qreal columnWidth

</div>

<div class="ttdef">

**Definition** [columnview.h:298](columnview_8h_source.html#l00298)

</div>

</div>

<div id="aclassColumnView_html_a9ac3385823de1e5f350daac2f70b14bb"
class="ttc">

<div class="ttname">

[ColumnView::visibleItems](classColumnView.html#a9ac3385823de1e5f350daac2f70b14bb)

</div>

<div class="ttdeci">

QList\< QQuickItem \* \> visibleItems

</div>

<div class="ttdef">

**Definition** [columnview.h:380](columnview_8h_source.html#l00380)

</div>

</div>

<div id="aclassColumnView_html_a9d1ecb5a4a3e7f612048404d0d1ee5f2"
class="ttc">

<div class="ttname">

[ColumnView::pop](classColumnView.html#a9d1ecb5a4a3e7f612048404d0d1ee5f2)

</div>

<div class="ttdeci">

Q_INVOKABLE QQuickItem \* pop()

</div>

<div class="ttdoc">

This method removes the last item from the view and returns it.

</div>

<div class="ttdef">

**Definition** [columnview.cpp:1684](#l01684)

</div>

</div>

<div id="aclassColumnView_html_a9e65342b72219eed9fa582dcbd8cb199"
class="ttc">

<div class="ttname">

[ColumnView::currentItem](classColumnView.html#a9e65342b72219eed9fa582dcbd8cb199)

</div>

<div class="ttdeci">

QQuickItem \* currentItem

</div>

<div class="ttdef">

**Definition** [columnview.h:321](columnview_8h_source.html#l00321)

</div>

</div>

<div id="aclassColumnView_html_a9f76ac086056cb803ff3b3fb6b300138"
class="ttc">

<div class="ttname">

[ColumnView::contentX](classColumnView.html#a9f76ac086056cb803ff3b3fb6b300138)

</div>

<div class="ttdeci">

qreal contentX

</div>

<div class="ttdef">

**Definition** [columnview.h:336](columnview_8h_source.html#l00336)

</div>

</div>

<div id="aclassColumnView_html_aa0b64d5fa59a79539581aad99b7c9c3b"
class="ttc">

<div class="ttname">

[ColumnView::get](classColumnView.html#aa0b64d5fa59a79539581aad99b7c9c3b)

</div>

<div class="ttdeci">

Q_INVOKABLE QQuickItem \* get(int index)

</div>

<div class="ttdoc">

This method gets the item at index, if available.

</div>

<div class="ttdef">

**Definition** [columnview.cpp:1620](#l01620)

</div>

</div>

<div id="aclassColumnView_html_aaf94770a1a88d4f6659598409b14299e"
class="ttc">

<div class="ttname">

[ColumnView::ColumnResizeMode](classColumnView.html#aaf94770a1a88d4f6659598409b14299e)

</div>

<div class="ttdeci">

ColumnResizeMode

</div>

<div class="ttdef">

**Definition** [columnview.h:471](columnview_8h_source.html#l00471)

</div>

</div>

<div id="aclassColumnView_html_ab46e5b4ef9c5dbc59b808a19331509a0"
class="ttc">

<div class="ttname">

[ColumnView::bottomPadding](classColumnView.html#ab46e5b4ef9c5dbc59b808a19331509a0)

</div>

<div class="ttdeci">

qreal bottomPadding

</div>

<div class="ttdef">

**Definition** [columnview.h:358](columnview_8h_source.html#l00358)

</div>

</div>

<div id="aclassColumnView_html_ab6f43d383f23d5c2703e380253f6cb5f"
class="ttc">

<div class="ttname">

[ColumnView::columnResizeMode](classColumnView.html#ab6f43d383f23d5c2703e380253f6cb5f)

</div>

<div class="ttdeci">

QML_ELEMENTColumnResizeMode columnResizeMode

</div>

<div class="ttdef">

**Definition** [columnview.h:291](columnview_8h_source.html#l00291)

</div>

</div>

<div id="aclassColumnView_html_aba42d955c58e79b65cacf4e3d75f247d"
class="ttc">

<div class="ttname">

[ColumnView::scrollDuration](classColumnView.html#aba42d955c58e79b65cacf4e3d75f247d)

</div>

<div class="ttdeci">

int scrollDuration

</div>

<div class="ttdef">

**Definition** [columnview.h:365](columnview_8h_source.html#l00365)

</div>

</div>

<div id="aclassColumnView_html_abe422a2f9ef3883660bb1cc28371318c"
class="ttc">

<div class="ttname">

[ColumnView::dragging](classColumnView.html#abe422a2f9ef3883660bb1cc28371318c)

</div>

<div class="ttdeci">

bool dragging

</div>

<div class="ttdef">

**Definition** [columnview.h:405](columnview_8h_source.html#l00405)

</div>

</div>

<div id="aclassColumnView_html_ac65602c500ccffadbcc249fa00adee1f"
class="ttc">

<div class="ttname">

[ColumnView::contentWidth](classColumnView.html#ac65602c500ccffadbcc249fa00adee1f)

</div>

<div class="ttdeci">

qreal contentWidth

</div>

<div class="ttdef">

**Definition** [columnview.h:344](columnview_8h_source.html#l00344)

</div>

</div>

<div id="aclassColumnView_html_ad0c8bb0b369d08eb54707eff33e4aa46"
class="ttc">

<div class="ttname">

[ColumnView::moveItem](classColumnView.html#ad0c8bb0b369d08eb54707eff33e4aa46)

</div>

<div class="ttdeci">

void moveItem(int from, int to)

</div>

<div class="ttdef">

**Definition** [columnview.cpp:1463](#l01463)

</div>

</div>

<div id="aclassColumnView_html_ad5445d93b4a33dd1491cca1287cdb700"
class="ttc">

<div class="ttname">

[ColumnView::acceptsMouse](classColumnView.html#ad5445d93b4a33dd1491cca1287cdb700)

</div>

<div class="ttdeci">

bool acceptsMouse

</div>

<div class="ttdef">

**Definition** [columnview.h:427](columnview_8h_source.html#l00427)

</div>

</div>

<div id="aclassColumnView_html_ae6052544b813fc360c9c470a238c8289"
class="ttc">

<div class="ttname">

[ColumnView::leadingVisibleItem](classColumnView.html#ae6052544b813fc360c9c470a238c8289)

</div>

<div class="ttdeci">

QQuickItem \* leadingVisibleItem

</div>

<div class="ttdef">

**Definition** [columnview.h:388](columnview_8h_source.html#l00388)

</div>

</div>

<div id="aclassColumnView_html_aeaa28a63c5c9d594d8ad1b6c68c113cb"
class="ttc">

<div class="ttname">

[ColumnView::insertItem](classColumnView.html#aeaa28a63c5c9d594d8ad1b6c68c113cb)

</div>

<div class="ttdeci">

void insertItem(int pos, QQuickItem \*item)

</div>

<div class="ttdef">

**Definition** [columnview.cpp:1336](#l01336)

</div>

</div>

<div id="aclassColumnView_html_aef0283f72dee7a0b47b9e2652f19bf54"
class="ttc">

<div class="ttname">

[ColumnView::interactive](classColumnView.html#aef0283f72dee7a0b47b9e2652f19bf54)

</div>

<div class="ttdeci">

bool interactive

</div>

<div class="ttdef">

**Definition** [columnview.h:420](columnview_8h_source.html#l00420)

</div>

</div>

<div id="aclassColumnView_html_aeff9803970fe3c9d0b24191fccb8db89"
class="ttc">

<div class="ttname">

[ColumnView::separatorVisible](classColumnView.html#aeff9803970fe3c9d0b24191fccb8db89)

</div>

<div class="ttdeci">

bool separatorVisible

</div>

<div class="ttdef">

**Definition** [columnview.h:372](columnview_8h_source.html#l00372)

</div>

</div>

<div id="aclassColumnView_html_afd34ef0aad4dce5d721d89dd85ece52e"
class="ttc">

<div class="ttname">

[ColumnView::itemInserted](classColumnView.html#afd34ef0aad4dce5d721d89dd85ece52e)

</div>

<div class="ttdeci">

void itemInserted(int position, QQuickItem \*item)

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
