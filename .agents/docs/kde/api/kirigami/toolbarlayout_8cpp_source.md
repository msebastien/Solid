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

toolbarlayout.cpp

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
7</span><span class="preprocessor">\#include "toolbarlayout.h"</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include \<cmath\></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<unordered_map\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include \<QDeadlineTimer\></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="preprocessor">\#include \<QElapsedTimer\></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="preprocessor">\#include \<QQmlComponent\></span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="preprocessor">\#include \<QTimer\></span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="preprocessor">\#include "loggingcategory.h"</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="preprocessor">\#include
"toolbarlayoutdelegate.h"</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="keyword">using namespace
</span>Qt::StringLiterals;

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span>ToolBarLayoutAttached::ToolBarLayoutAttached(QObject \*parent)

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span> :
QObject(parent)

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>{

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>}

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>QObject
\*ToolBarLayoutAttached::action()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>
<span class="keywordflow">return</span> m_action;

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>}

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="keywordtype">void</span>
ToolBarLayoutAttached::setAction(QObject \*action)

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>{

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> m_action =
action;

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>}

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="keyword">class </span>ToolBarLayoutPrivate

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>{

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> ToolBarLayout
\*<span class="keyword">const</span> q;

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>
ToolBarLayoutPrivate(ToolBarLayout \*qq)

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> : q(qq)

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> {

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> }

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>
~ToolBarLayoutPrivate()

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span> {

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>
<span class="keywordflow">if</span> (moreButtonIncubator) {

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>
moreButtonIncubator-\>clear();

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
<span class="keyword">delete</span> moreButtonIncubator;

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> }

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span> }

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>
<span class="keywordtype">void</span> calculateImplicitSize();

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
<span class="keywordtype">void</span> performLayout();

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>
QList\<ToolBarLayoutDelegate \*\> createDelegates();

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
ToolBarLayoutDelegate \*createDelegate(QObject \*action);

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> qreal
layoutStart(qreal layoutWidth);

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
<span class="keywordtype">void</span>
maybeHideDelegate(<span class="keywordtype">int</span> index, qreal
&currentWidth, qreal totalWidth);

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span> QList\<QObject
\*\> actions;

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
<a href="classToolBarLayout.html#accbfe706b2594e3584c7a035f0e38901"
class="code hl_typedef">ToolBarLayout::ActionsProperty</a>
actionsProperty;

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span> QList\<QObject
\*\> hiddenActions;

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span> QQmlComponent
\*fullDelegate = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span> QQmlComponent
\*iconDelegate = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> QQmlComponent
\*separatorDelegate = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> QQmlComponent
\*moreButton = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> qreal spacing =
0.0;

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> Qt::Alignment
alignment = Qt::AlignLeft;

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> qreal
visibleActionsWidth = 0.0;

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> qreal
visibleWidth = 0.0;

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>
Qt::LayoutDirection layoutDirection = Qt::LeftToRight;

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>
ToolBarLayout::HeightMode heightMode = ToolBarLayout::ConstrainIfLarger;

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>
<span class="keywordtype">bool</span> completed =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>
<span class="keywordtype">bool</span> actionsChanged =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>
<span class="keywordtype">bool</span> implicitSizeValid =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>
std::unordered_map\<QObject \*,
std::unique_ptr\<ToolBarLayoutDelegate\>\> delegates;

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>
QList\<ToolBarLayoutDelegate \*\> sortedDelegates;

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> QQuickItem
\*moreButtonInstance = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>
ToolBarDelegateIncubator \*moreButtonIncubator =
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>
<span class="keywordtype">bool</span> shouldShowMoreButton =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
<span class="keywordtype">int</span> firstHiddenIndex = -1;

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> QList\<QObject
\*\> removedActions;

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> QTimer
\*removalTimer = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span> QElapsedTimer
performanceTimer;

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>
<span class="keyword">static</span>
<span class="keywordtype">void</span>
appendAction(<a href="classToolBarLayout.html#accbfe706b2594e3584c7a035f0e38901"
class="code hl_typedef">ToolBarLayout::ActionsProperty</a> \*list,
QObject \*action);

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>
<span class="keyword">static</span> qsizetype
actionCount(<a href="classToolBarLayout.html#accbfe706b2594e3584c7a035f0e38901"
class="code hl_typedef">ToolBarLayout::ActionsProperty</a> \*list);

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>
<span class="keyword">static</span> QObject
\*action(<a href="classToolBarLayout.html#accbfe706b2594e3584c7a035f0e38901"
class="code hl_typedef">ToolBarLayout::ActionsProperty</a> \*list,
qsizetype index);

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>
<span class="keyword">static</span>
<span class="keywordtype">void</span>
clearActions(<a href="classToolBarLayout.html#accbfe706b2594e3584c7a035f0e38901"
class="code hl_typedef">ToolBarLayout::ActionsProperty</a> \*list);

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>};

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span>ToolBarLayout::ToolBarLayout(QQuickItem \*parent)

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span> :
QQuickItem(parent)

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> ,
d(std::make_unique\<ToolBarLayoutPrivate\>(this))

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span>{

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>
d-\>actionsProperty = ActionsProperty(<span class="keyword">this</span>,

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>
<span class="keyword">this</span>,

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span>
ToolBarLayoutPrivate::appendAction,

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
ToolBarLayoutPrivate::actionCount,

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
ToolBarLayoutPrivate::action,

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>
ToolBarLayoutPrivate::clearActions);

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
<span class="comment">// To prevent multiple assignments to actions from
constantly recreating</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
<span class="comment">// delegates, we cache the delegates and only
remove them once they are no</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>
<span class="comment">// longer being used. This timer is responsible
for triggering that removal.</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>
d-\>removalTimer = <span class="keyword">new</span>
QTimer{<span class="keyword">this</span>};

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>
d-\>removalTimer-\>setInterval(1000);

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
d-\>removalTimer-\>setSingleShot(<span class="keyword">true</span>);

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
connect(d-\>removalTimer, &QTimer::timeout,
<span class="keyword">this</span>,
\[<span class="keyword">this</span>\]() {

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span> for (auto
action : std::as_const(d-\>removedActions)) {

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> if
(!d-\>actions.contains(action)) {

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>
d-\>delegates.erase(action);

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span> }

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span> }

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>
d-\>removedActions.clear();

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span> });

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>}

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span>ToolBarLayout::~ToolBarLayout()

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>{

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>}

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><a href="classToolBarLayout.html#accbfe706b2594e3584c7a035f0e38901"
class="code hl_typedef">ToolBarLayout::ActionsProperty</a>
ToolBarLayout::actionsProperty()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>
<span class="keywordflow">return</span> d-\>actionsProperty;

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>}

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="keywordtype">void</span>
ToolBarLayout::addAction(QObject \*action)

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>{

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>
<span class="keywordflow">if</span> (action ==
<span class="keyword">nullptr</span>) {

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span> }

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>
d-\>actions.append(action);

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>
d-\>actionsChanged = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>
connect(action, &QObject::destroyed, <span class="keyword">this</span>,
\[<span class="keyword">this</span>\](QObject \*action) {

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>
<span class="keyword">auto</span> itr = d-\>delegates.find(action);

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>
<span class="keywordflow">if</span> (itr != d-\>delegates.end()) {

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>
d-\>delegates.erase(itr);

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span> }

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>
d-\>actions.removeOne(action);

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>
d-\>actionsChanged = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>
<a href="classToolBarLayout.html#a0ec57ee016a319c78803205174136bb6"
class="code hl_function">relayout</a>();

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span> });

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>
<a href="classToolBarLayout.html#a0ec57ee016a319c78803205174136bb6"
class="code hl_function">relayout</a>();

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>}

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno">
156</span><span class="keywordtype">void</span>
ToolBarLayout::removeAction(QObject \*action)

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>{

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>
<span class="keyword">auto</span> itr = d-\>delegates.find(action);

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>
<span class="keywordflow">if</span> (itr != d-\>delegates.end()) {

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>
itr-\>second-\>hide();

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span> }

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>
d-\>actions.removeOne(action);

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span>
d-\>removedActions.append(action);

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span>
d-\>removalTimer-\>start();

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>
d-\>actionsChanged = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>
<a href="classToolBarLayout.html#a0ec57ee016a319c78803205174136bb6"
class="code hl_function">relayout</a>();

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>}

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno">
171</span><span class="keywordtype">void</span>
ToolBarLayout::clearActions()

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span>{

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
action : std::as_const(d-\>actions)) {

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>
<span class="keyword">auto</span> itr = d-\>delegates.find(action);

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span>
<span class="keywordflow">if</span> (itr != d-\>delegates.end()) {

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span>
itr-\>second-\>hide();

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span> }

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span> }

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span>
d-\>removedActions.append(d-\>actions);

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>
d-\>actions.clear();

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>
d-\>actionsChanged = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span>
<a href="classToolBarLayout.html#a0ec57ee016a319c78803205174136bb6"
class="code hl_function">relayout</a>();

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span>}

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span>QList\<QObject
\*\> <a href="classToolBarLayout.html#ad83c0f51f628f701c22ecac53c1fc1ff"
class="code hl_property">ToolBarLayout::hiddenActions</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00188"></span><span class="lineno">
188</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span>
<span class="keywordflow">return</span> d-\>hiddenActions;

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span>}

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span>

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span>QQmlComponent
\*<a href="classToolBarLayout.html#aadd6732b0ab0e816b3d6408649d7e4a5"
class="code hl_property">ToolBarLayout::fullDelegate</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno">
193</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>
<span class="keywordflow">return</span> d-\>fullDelegate;

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span>}

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno">
197</span><span class="keywordtype">void</span>
ToolBarLayout::setFullDelegate(QQmlComponent \*newFullDelegate)

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span>{

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span>
<span class="keywordflow">if</span> (newFullDelegate ==
d-\>fullDelegate) {

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span> }

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span>
d-\>fullDelegate = newFullDelegate;

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span>
d-\>delegates.clear();

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span>
<a href="classToolBarLayout.html#a0ec57ee016a319c78803205174136bb6"
class="code hl_function">relayout</a>();

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span> Q_EMIT
fullDelegateChanged();

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span>}

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span>

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span>QQmlComponent
\*<a href="classToolBarLayout.html#a017e5f636f2ecf50e89bb78c87976dbb"
class="code hl_property">ToolBarLayout::iconDelegate</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00210"></span><span class="lineno">
210</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span>
<span class="keywordflow">return</span> d-\>iconDelegate;

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span>}

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span>

</div>

<div class="line">

<span id="l00214"></span><span class="lineno">
214</span><span class="keywordtype">void</span>
ToolBarLayout::setIconDelegate(QQmlComponent \*newIconDelegate)

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span>{

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span>
<span class="keywordflow">if</span> (newIconDelegate ==
d-\>iconDelegate) {

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span> }

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span>

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span>
d-\>iconDelegate = newIconDelegate;

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>
d-\>delegates.clear();

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span>
<a href="classToolBarLayout.html#a0ec57ee016a319c78803205174136bb6"
class="code hl_function">relayout</a>();

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span> Q_EMIT
iconDelegateChanged();

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span>}

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span>

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>QQmlComponent
\*<a href="classToolBarLayout.html#aca4417dc4c3c5303b803dadba3d6a27d"
class="code hl_property">ToolBarLayout::separatorDelegate</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00227"></span><span class="lineno">
227</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span>
<span class="keywordflow">return</span> d-\>separatorDelegate;

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span>}

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span>

</div>

<div class="line">

<span id="l00231"></span><span class="lineno">
231</span><span class="keywordtype">void</span>
ToolBarLayout::setSeparatorDelegate(QQmlComponent
\*newSeparatorDelegate)

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span>{

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span>
<span class="keywordflow">if</span> (newSeparatorDelegate ==
d-\>separatorDelegate) {

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span> }

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span>

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span>
d-\>separatorDelegate = newSeparatorDelegate;

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span>
d-\>delegates.clear();

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span>
<a href="classToolBarLayout.html#a0ec57ee016a319c78803205174136bb6"
class="code hl_function">relayout</a>();

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span> Q_EMIT
separatorDelegateChanged();

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span>}

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span>

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span>QQmlComponent
\*<a href="classToolBarLayout.html#a249a4bd414e1ae174855a215ec7b1841"
class="code hl_property">ToolBarLayout::moreButton</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00244"></span><span class="lineno">
244</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span>
<span class="keywordflow">return</span> d-\>moreButton;

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>}

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span>

</div>

<div class="line">

<span id="l00248"></span><span class="lineno">
248</span><span class="keywordtype">void</span>
ToolBarLayout::setMoreButton(QQmlComponent \*newMoreButton)

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span>{

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span>
<span class="keywordflow">if</span> (newMoreButton == d-\>moreButton) {

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span> }

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span>

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span> d-\>moreButton
= newMoreButton;

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span>
<span class="keywordflow">if</span> (d-\>moreButtonInstance) {

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span>
d-\>moreButtonInstance-\>deleteLater();

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span>
d-\>moreButtonInstance = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span> }

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span>
<a href="classToolBarLayout.html#a0ec57ee016a319c78803205174136bb6"
class="code hl_function">relayout</a>();

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span> Q_EMIT
moreButtonChanged();

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span>}

</div>

<div class="line">

<span id="l00262"></span><span class="lineno"> 262</span>

</div>

<div class="line">

<span id="l00263"></span><span class="lineno"> 263</span>qreal
<a href="classToolBarLayout.html#a875bf7e584bf2ce7d46d57ce43cc7461"
class="code hl_property">ToolBarLayout::spacing</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00264"></span><span class="lineno">
264</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span>
<span class="keywordflow">return</span> d-\>spacing;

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
ToolBarLayout::setSpacing(qreal newSpacing)

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span>{

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span>
<span class="keywordflow">if</span> (newSpacing == d-\>spacing) {

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span> }

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span>

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span> d-\>spacing =
newSpacing;

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span>
<a href="classToolBarLayout.html#a0ec57ee016a319c78803205174136bb6"
class="code hl_function">relayout</a>();

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span> Q_EMIT
spacingChanged();

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span>}

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span>

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span>Qt::Alignment
<a href="classToolBarLayout.html#a13a06732c90f5c74c4a922aca39340cb"
class="code hl_property">ToolBarLayout::alignment</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00280"></span><span class="lineno">
280</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span>
<span class="keywordflow">return</span> d-\>alignment;

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span>}

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span>

</div>

<div class="line">

<span id="l00284"></span><span class="lineno">
284</span><span class="keywordtype">void</span>
ToolBarLayout::setAlignment(Qt::Alignment newAlignment)

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span>{

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span>
<span class="keywordflow">if</span> (newAlignment == d-\>alignment) {

</div>

<div class="line">

<span id="l00287"></span><span class="lineno"> 287</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span> }

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> 289</span>

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span> d-\>alignment
= newAlignment;

</div>

<div class="line">

<span id="l00291"></span><span class="lineno"> 291</span>
<a href="classToolBarLayout.html#a0ec57ee016a319c78803205174136bb6"
class="code hl_function">relayout</a>();

</div>

<div class="line">

<span id="l00292"></span><span class="lineno"> 292</span> Q_EMIT
alignmentChanged();

</div>

<div class="line">

<span id="l00293"></span><span class="lineno"> 293</span>}

</div>

<div class="line">

<span id="l00294"></span><span class="lineno"> 294</span>

</div>

<div class="line">

<span id="l00295"></span><span class="lineno"> 295</span>qreal
<a href="classToolBarLayout.html#a84d7ea2b341f2345da79c3768e8308ac"
class="code hl_property">ToolBarLayout::visibleWidth</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00296"></span><span class="lineno">
296</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00297"></span><span class="lineno"> 297</span>
<span class="keywordflow">return</span> d-\>visibleWidth;

</div>

<div class="line">

<span id="l00298"></span><span class="lineno"> 298</span>}

</div>

<div class="line">

<span id="l00299"></span><span class="lineno"> 299</span>

</div>

<div class="line">

<span id="l00300"></span><span class="lineno"> 300</span>qreal
<a href="classToolBarLayout.html#a8ae66a78e4046673fc51c5e843482fee"
class="code hl_property">ToolBarLayout::minimumWidth</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00301"></span><span class="lineno">
301</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00302"></span><span class="lineno"> 302</span>
<span class="keywordflow">return</span> d-\>moreButtonInstance ?
d-\>moreButtonInstance-\>width() : 0;

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> 303</span>}

</div>

<div class="line">

<span id="l00304"></span><span class="lineno"> 304</span>

</div>

<div class="line">

<span id="l00305"></span><span class="lineno">
305</span>Qt::LayoutDirection
<a href="classToolBarLayout.html#a64299cf6b2ea6dab0f0d64e25458c3b9"
class="code hl_property">ToolBarLayout::layoutDirection</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00306"></span><span class="lineno">
306</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00307"></span><span class="lineno"> 307</span>
<span class="keywordflow">return</span> d-\>layoutDirection;

</div>

<div class="line">

<span id="l00308"></span><span class="lineno"> 308</span>}

</div>

<div class="line">

<span id="l00309"></span><span class="lineno"> 309</span>

</div>

<div class="line">

<span id="l00310"></span><span class="lineno">
310</span><span class="keywordtype">void</span>
ToolBarLayout::setLayoutDirection(Qt::LayoutDirection
&newLayoutDirection)

</div>

<div class="line">

<span id="l00311"></span><span class="lineno"> 311</span>{

</div>

<div class="line">

<span id="l00312"></span><span class="lineno"> 312</span>
<span class="keywordflow">if</span> (newLayoutDirection ==
d-\>layoutDirection) {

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

</div>

<div class="line">

<span id="l00316"></span><span class="lineno"> 316</span>
d-\>layoutDirection = newLayoutDirection;

</div>

<div class="line">

<span id="l00317"></span><span class="lineno"> 317</span>
<a href="classToolBarLayout.html#a0ec57ee016a319c78803205174136bb6"
class="code hl_function">relayout</a>();

</div>

<div class="line">

<span id="l00318"></span><span class="lineno"> 318</span> Q_EMIT
layoutDirectionChanged();

</div>

<div class="line">

<span id="l00319"></span><span class="lineno"> 319</span>}

</div>

<div class="line">

<span id="l00320"></span><span class="lineno"> 320</span>

</div>

<div class="line">

<span id="l00321"></span><span class="lineno">
321</span>ToolBarLayout::HeightMode
<a href="classToolBarLayout.html#a6c14e09cbaf356aad42e8a320f6d0404"
class="code hl_property">ToolBarLayout::heightMode</a>()<span class="keyword">
const</span>

</div>

<div class="line">

<span id="l00322"></span><span class="lineno">
322</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00323"></span><span class="lineno"> 323</span>
<span class="keywordflow">return</span> d-\>heightMode;

</div>

<div class="line">

<span id="l00324"></span><span class="lineno"> 324</span>}

</div>

<div class="line">

<span id="l00325"></span><span class="lineno"> 325</span>

</div>

<div class="line">

<span id="l00326"></span><span class="lineno">
326</span><span class="keywordtype">void</span>
ToolBarLayout::setHeightMode(HeightMode newHeightMode)

</div>

<div class="line">

<span id="l00327"></span><span class="lineno"> 327</span>{

</div>

<div class="line">

<span id="l00328"></span><span class="lineno"> 328</span>
<span class="keywordflow">if</span> (newHeightMode == d-\>heightMode) {

</div>

<div class="line">

<span id="l00329"></span><span class="lineno"> 329</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00330"></span><span class="lineno"> 330</span> }

</div>

<div class="line">

<span id="l00331"></span><span class="lineno"> 331</span>

</div>

<div class="line">

<span id="l00332"></span><span class="lineno"> 332</span> d-\>heightMode
= newHeightMode;

</div>

<div class="line">

<span id="l00333"></span><span class="lineno"> 333</span>
<a href="classToolBarLayout.html#a0ec57ee016a319c78803205174136bb6"
class="code hl_function">relayout</a>();

</div>

<div class="line">

<span id="l00334"></span><span class="lineno"> 334</span> Q_EMIT
heightModeChanged();

</div>

<div class="line">

<span id="l00335"></span><span class="lineno"> 335</span>}

</div>

<div class="line">

<span id="l00336"></span><span class="lineno"> 336</span>

</div>

<div id="foldopen00337" class="foldopen" data-start="{" data-end="}">

<div class="line">

<span id="l00337"></span><span class="lineno">
<a href="classToolBarLayout.html#a0ec57ee016a319c78803205174136bb6"
class="line">337</a></span><span class="keywordtype">void</span>
<a href="classToolBarLayout.html#a0ec57ee016a319c78803205174136bb6"
class="code hl_function">ToolBarLayout::relayout</a>()

</div>

<div class="line">

<span id="l00338"></span><span class="lineno"> 338</span>{

</div>

<div class="line">

<span id="l00339"></span><span class="lineno"> 339</span>
d-\>implicitSizeValid = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00340"></span><span class="lineno"> 340</span> polish();

</div>

<div class="line">

<span id="l00341"></span><span class="lineno"> 341</span>}

</div>

</div>

<div class="line">

<span id="l00342"></span><span class="lineno"> 342</span>

</div>

<div class="line">

<span id="l00343"></span><span class="lineno">
343</span><span class="keywordtype">void</span>
ToolBarLayout::componentComplete()

</div>

<div class="line">

<span id="l00344"></span><span class="lineno"> 344</span>{

</div>

<div class="line">

<span id="l00345"></span><span class="lineno"> 345</span>
QQuickItem::componentComplete();

</div>

<div class="line">

<span id="l00346"></span><span class="lineno"> 346</span> d-\>completed
= <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00347"></span><span class="lineno"> 347</span>
d-\>performLayout();

</div>

<div class="line">

<span id="l00348"></span><span class="lineno"> 348</span>}

</div>

<div class="line">

<span id="l00349"></span><span class="lineno"> 349</span>

</div>

<div class="line">

<span id="l00350"></span><span class="lineno">
350</span><span class="keywordtype">void</span>
ToolBarLayout::geometryChange(<span class="keyword">const</span> QRectF
&newGeometry, <span class="keyword">const</span> QRectF &oldGeometry)

</div>

<div class="line">

<span id="l00351"></span><span class="lineno"> 351</span>{

</div>

<div class="line">

<span id="l00352"></span><span class="lineno"> 352</span>
<span class="keywordflow">if</span> (newGeometry != oldGeometry) {

</div>

<div class="line">

<span id="l00353"></span><span class="lineno"> 353</span>
<a href="classToolBarLayout.html#a0ec57ee016a319c78803205174136bb6"
class="code hl_function">relayout</a>();

</div>

<div class="line">

<span id="l00354"></span><span class="lineno"> 354</span> }

</div>

<div class="line">

<span id="l00355"></span><span class="lineno"> 355</span>
QQuickItem::geometryChange(newGeometry, oldGeometry);

</div>

<div class="line">

<span id="l00356"></span><span class="lineno"> 356</span>}

</div>

<div class="line">

<span id="l00357"></span><span class="lineno"> 357</span>

</div>

<div class="line">

<span id="l00358"></span><span class="lineno">
358</span><span class="keywordtype">void</span>
ToolBarLayout::itemChange(QQuickItem::ItemChange change,
<span class="keyword">const</span> QQuickItem::ItemChangeData &data)

</div>

<div class="line">

<span id="l00359"></span><span class="lineno"> 359</span>{

</div>

<div class="line">

<span id="l00360"></span><span class="lineno"> 360</span>
<span class="keywordflow">if</span> (change == ItemSceneChange) {

</div>

<div class="line">

<span id="l00361"></span><span class="lineno"> 361</span>
<a href="classToolBarLayout.html#a0ec57ee016a319c78803205174136bb6"
class="code hl_function">relayout</a>();

</div>

<div class="line">

<span id="l00362"></span><span class="lineno"> 362</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (change == ItemVisibleHasChanged) {

</div>

<div class="line">

<span id="l00363"></span><span class="lineno"> 363</span>
<span class="comment">// If we just became visible we want all the
actions to be visible and laid out,</span>

</div>

<div class="line">

<span id="l00364"></span><span class="lineno"> 364</span>
<span class="comment">// in order to not draw a frame with an empty
toolbar</span>

</div>

<div class="line">

<span id="l00365"></span><span class="lineno"> 365</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
&delegate : std::as_const(d-\>delegates)) {

</div>

<div class="line">

<span id="l00366"></span><span class="lineno"> 366</span>
delegate.second-\>forceCompletion();

</div>

<div class="line">

<span id="l00367"></span><span class="lineno"> 367</span> }

</div>

<div class="line">

<span id="l00368"></span><span class="lineno"> 368</span>
d-\>implicitSizeValid = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00369"></span><span class="lineno"> 369</span>
d-\>performLayout();

</div>

<div class="line">

<span id="l00370"></span><span class="lineno"> 370</span> }

</div>

<div class="line">

<span id="l00371"></span><span class="lineno"> 371</span>
QQuickItem::itemChange(change, data);

</div>

<div class="line">

<span id="l00372"></span><span class="lineno"> 372</span>}

</div>

<div class="line">

<span id="l00373"></span><span class="lineno"> 373</span>

</div>

<div class="line">

<span id="l00374"></span><span class="lineno">
374</span><span class="keywordtype">void</span>
ToolBarLayout::updatePolish()

</div>

<div class="line">

<span id="l00375"></span><span class="lineno"> 375</span>{

</div>

<div class="line">

<span id="l00376"></span><span class="lineno"> 376</span>
d-\>performLayout();

</div>

<div class="line">

<span id="l00377"></span><span class="lineno"> 377</span>}

</div>

<div class="line">

<span id="l00378"></span><span class="lineno"> 378</span>

</div>

<div class="line">

<span id="l00379"></span><span class="lineno">
379</span><span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00380"></span><span class="lineno">
380</span><span class="comment"> \* Calculate the implicit size for this
layout.</span>

</div>

<div class="line">

<span id="l00381"></span><span class="lineno">
381</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00382"></span><span class="lineno">
382</span><span class="comment"> \* This is a separate step from
performing the actual layout, because of a nasty</span>

</div>

<div class="line">

<span id="l00383"></span><span class="lineno">
383</span><span class="comment"> \* little issue with Control, where it
will unconditionally set the height of</span>

</div>

<div class="line">

<span id="l00384"></span><span class="lineno">
384</span><span class="comment"> \* its contentItem, which means
QQuickItem::heightValid() becomes useless. So</span>

</div>

<div class="line">

<span id="l00385"></span><span class="lineno">
385</span><span class="comment"> \* instead, we first calculate our
implicit size, ignoring any explicitly set</span>

</div>

<div class="line">

<span id="l00386"></span><span class="lineno">
386</span><span class="comment"> \* item size. Then we follow that by
performing the actual layouting, using the</span>

</div>

<div class="line">

<span id="l00387"></span><span class="lineno">
387</span><span class="comment"> \* width and height retrieved from the
item, as those will return the explicitly</span>

</div>

<div class="line">

<span id="l00388"></span><span class="lineno">
388</span><span class="comment"> \* set width/height if set and the
implicit size otherwise. Since control</span>

</div>

<div class="line">

<span id="l00389"></span><span class="lineno">
389</span><span class="comment"> \* watches for implicit size changes,
we end up with correct behaviour both when</span>

</div>

<div class="line">

<span id="l00390"></span><span class="lineno">
390</span><span class="comment"> \* we get an explicit size set and when
we're relying on implicit size</span>

</div>

<div class="line">

<span id="l00391"></span><span class="lineno">
391</span><span class="comment"> \* calculation.</span>

</div>

<div class="line">

<span id="l00392"></span><span class="lineno">
392</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00393"></span><span class="lineno">
393</span><span class="keywordtype">void</span>
ToolBarLayoutPrivate::calculateImplicitSize()

</div>

<div class="line">

<span id="l00394"></span><span class="lineno"> 394</span>{

</div>

<div class="line">

<span id="l00395"></span><span class="lineno"> 395</span>
<span class="keywordflow">if</span> (!completed) {

</div>

<div class="line">

<span id="l00396"></span><span class="lineno"> 396</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00397"></span><span class="lineno"> 397</span> }

</div>

<div class="line">

<span id="l00398"></span><span class="lineno"> 398</span>

</div>

<div class="line">

<span id="l00399"></span><span class="lineno"> 399</span>
<span class="keywordflow">if</span> (!fullDelegate \|\| !iconDelegate
\|\| !separatorDelegate \|\| !moreButton) {

</div>

<div class="line">

<span id="l00400"></span><span class="lineno"> 400</span>
qCWarning(KirigamiLayoutsLog) \<\<
<span class="stringliteral">"ToolBarLayout: Unable to layout, required
properties are not set"</span>;

</div>

<div class="line">

<span id="l00401"></span><span class="lineno"> 401</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00402"></span><span class="lineno"> 402</span> }

</div>

<div class="line">

<span id="l00403"></span><span class="lineno"> 403</span>

</div>

<div class="line">

<span id="l00404"></span><span class="lineno"> 404</span>
<span class="keywordflow">if</span> (actions.isEmpty()) {

</div>

<div class="line">

<span id="l00405"></span><span class="lineno"> 405</span>
q-\>setImplicitSize(0., 0.);

</div>

<div class="line">

<span id="l00406"></span><span class="lineno"> 406</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00407"></span><span class="lineno"> 407</span> }

</div>

<div class="line">

<span id="l00408"></span><span class="lineno"> 408</span>

</div>

<div class="line">

<span id="l00409"></span><span class="lineno"> 409</span>
hiddenActions.clear();

</div>

<div class="line">

<span id="l00410"></span><span class="lineno"> 410</span>
firstHiddenIndex = -1;

</div>

<div class="line">

<span id="l00411"></span><span class="lineno"> 411</span>

</div>

<div class="line">

<span id="l00412"></span><span class="lineno"> 412</span>
sortedDelegates = createDelegates();

</div>

<div class="line">

<span id="l00413"></span><span class="lineno"> 413</span>

</div>

<div class="line">

<span id="l00414"></span><span class="lineno"> 414</span>
<span class="keywordtype">bool</span> ready =
std::all_of(delegates.cbegin(), delegates.cend(),
\[\](<span class="keyword">const</span> std::pair\<QObject
\*<span class="keyword">const</span>,
std::unique_ptr\<ToolBarLayoutDelegate\>\> &entry) {

</div>

<div class="line">

<span id="l00415"></span><span class="lineno"> 415</span>
<span class="comment">// If the delegate wants to always be hidden we
don't care if it's still loading</span>

</div>

<div class="line">

<span id="l00416"></span><span class="lineno"> 416</span> return
entry.second-\>isReady() \|\| entry.second-\>isHidden();

</div>

<div class="line">

<span id="l00417"></span><span class="lineno"> 417</span> });

</div>

<div class="line">

<span id="l00418"></span><span class="lineno"> 418</span>
<span class="keywordflow">if</span> (!ready \|\| !moreButtonInstance) {

</div>

<div class="line">

<span id="l00419"></span><span class="lineno"> 419</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00420"></span><span class="lineno"> 420</span> }

</div>

<div class="line">

<span id="l00421"></span><span class="lineno"> 421</span>

</div>

<div class="line">

<span id="l00422"></span><span class="lineno"> 422</span> qreal
maxHeight = 0.0;

</div>

<div class="line">

<span id="l00423"></span><span class="lineno"> 423</span> qreal maxWidth
= 0.0;

</div>

<div class="line">

<span id="l00424"></span><span class="lineno"> 424</span>

</div>

<div class="line">

<span id="l00425"></span><span class="lineno"> 425</span>
<span class="comment">// First, calculate the total width and maximum
height of all delegates.</span>

</div>

<div class="line">

<span id="l00426"></span><span class="lineno"> 426</span>
<span class="comment">// This will be used to determine which actions to
show, which ones to</span>

</div>

<div class="line">

<span id="l00427"></span><span class="lineno"> 427</span>
<span class="comment">// collapse to icon-only etc.</span>

</div>

<div class="line">

<span id="l00428"></span><span class="lineno"> 428</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
entry : std::as_const(sortedDelegates)) {

</div>

<div class="line">

<span id="l00429"></span><span class="lineno"> 429</span>
<span class="keywordflow">if</span> (!entry-\>isActionVisible()) {

</div>

<div class="line">

<span id="l00430"></span><span class="lineno"> 430</span>
entry-\>hide();

</div>

<div class="line">

<span id="l00431"></span><span class="lineno"> 431</span>
<span class="keywordflow">continue</span>;

</div>

<div class="line">

<span id="l00432"></span><span class="lineno"> 432</span> }

</div>

<div class="line">

<span id="l00433"></span><span class="lineno"> 433</span>

</div>

<div class="line">

<span id="l00434"></span><span class="lineno"> 434</span>
<span class="keywordflow">if</span> (entry-\>isHidden()) {

</div>

<div class="line">

<span id="l00435"></span><span class="lineno"> 435</span>
entry-\>hide();

</div>

<div class="line">

<span id="l00436"></span><span class="lineno"> 436</span>
hiddenActions.append(entry-\>action());

</div>

<div class="line">

<span id="l00437"></span><span class="lineno"> 437</span>
<span class="keywordflow">continue</span>;

</div>

<div class="line">

<span id="l00438"></span><span class="lineno"> 438</span> }

</div>

<div class="line">

<span id="l00439"></span><span class="lineno"> 439</span>

</div>

<div class="line">

<span id="l00440"></span><span class="lineno"> 440</span>
<span class="keywordflow">if</span> (entry-\>isIconOnly()) {

</div>

<div class="line">

<span id="l00441"></span><span class="lineno"> 441</span>
entry-\>showIcon();

</div>

<div class="line">

<span id="l00442"></span><span class="lineno"> 442</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00443"></span><span class="lineno"> 443</span>
entry-\>showFull();

</div>

<div class="line">

<span id="l00444"></span><span class="lineno"> 444</span> }

</div>

<div class="line">

<span id="l00445"></span><span class="lineno"> 445</span>

</div>

<div class="line">

<span id="l00446"></span><span class="lineno"> 446</span> maxWidth +=
entry-\>width() + spacing;

</div>

<div class="line">

<span id="l00447"></span><span class="lineno"> 447</span> maxHeight =
std::max(maxHeight, entry-\>maxHeight());

</div>

<div class="line">

<span id="l00448"></span><span class="lineno"> 448</span> }

</div>

<div class="line">

<span id="l00449"></span><span class="lineno"> 449</span>

</div>

<div class="line">

<span id="l00450"></span><span class="lineno"> 450</span>
<span class="comment">// The last entry also gets spacing but shouldn't,
so remove that.</span>

</div>

<div class="line">

<span id="l00451"></span><span class="lineno"> 451</span> maxWidth -=
spacing;

</div>

<div class="line">

<span id="l00452"></span><span class="lineno"> 452</span>

</div>

<div class="line">

<span id="l00453"></span><span class="lineno"> 453</span>
visibleActionsWidth = 0.0;

</div>

<div class="line">

<span id="l00454"></span><span class="lineno"> 454</span>

</div>

<div class="line">

<span id="l00455"></span><span class="lineno"> 455</span>
q-\>setImplicitWidth(maxWidth);

</div>

<div class="line">

<span id="l00456"></span><span class="lineno"> 456</span>

</div>

<div class="line">

<span id="l00457"></span><span class="lineno"> 457</span>
<span class="keywordflow">if</span> (maxWidth \> q-\>width() -
(hiddenActions.isEmpty() ? 0.0 : moreButtonInstance-\>width() +
spacing)) {

</div>

<div class="line">

<span id="l00458"></span><span class="lineno"> 458</span>
<span class="comment">// We have more items than fit into the view, so
start hiding some.</span>

</div>

<div class="line">

<span id="l00459"></span><span class="lineno"> 459</span>

</div>

<div class="line">

<span id="l00460"></span><span class="lineno"> 460</span> qreal
layoutWidth = q-\>width() - (moreButtonInstance-\>width() + spacing);

</div>

<div class="line">

<span id="l00461"></span><span class="lineno"> 461</span>
<span class="keywordflow">if</span> (alignment & Qt::AlignHCenter) {

</div>

<div class="line">

<span id="l00462"></span><span class="lineno"> 462</span>
<span class="comment">// When centering, we need to reserve space on
both sides to make sure</span>

</div>

<div class="line">

<span id="l00463"></span><span class="lineno"> 463</span>
<span class="comment">// things are properly centered, otherwise we will
be to the right of</span>

</div>

<div class="line">

<span id="l00464"></span><span class="lineno"> 464</span>
<span class="comment">// the center.</span>

</div>

<div class="line">

<span id="l00465"></span><span class="lineno"> 465</span> layoutWidth -=
(moreButtonInstance-\>width() + spacing);

</div>

<div class="line">

<span id="l00466"></span><span class="lineno"> 466</span> }

</div>

<div class="line">

<span id="l00467"></span><span class="lineno"> 467</span>

</div>

<div class="line">

<span id="l00468"></span><span class="lineno"> 468</span>
<span class="keywordflow">for</span>
(<span class="keywordtype">int</span> i = 0; i \<
sortedDelegates.size(); ++i) {

</div>

<div class="line">

<span id="l00469"></span><span class="lineno"> 469</span>
<span class="keyword">auto</span> delegate = sortedDelegates.at(i);

</div>

<div class="line">

<span id="l00470"></span><span class="lineno"> 470</span>

</div>

<div class="line">

<span id="l00471"></span><span class="lineno"> 471</span>
maybeHideDelegate(i, visibleActionsWidth, layoutWidth);

</div>

<div class="line">

<span id="l00472"></span><span class="lineno"> 472</span>

</div>

<div class="line">

<span id="l00473"></span><span class="lineno"> 473</span>
<span class="keywordflow">if</span> (delegate-\>isVisible()) {

</div>

<div class="line">

<span id="l00474"></span><span class="lineno"> 474</span>
visibleActionsWidth += delegate-\>width() + spacing;

</div>

<div class="line">

<span id="l00475"></span><span class="lineno"> 475</span> }

</div>

<div class="line">

<span id="l00476"></span><span class="lineno"> 476</span> }

</div>

<div class="line">

<span id="l00477"></span><span class="lineno"> 477</span>
<span class="keywordflow">if</span> (!qFuzzyIsNull(visibleActionsWidth))
{

</div>

<div class="line">

<span id="l00478"></span><span class="lineno"> 478</span>
<span class="comment">// Like above, remove spacing on the last element
that incorrectly gets spacing added.</span>

</div>

<div class="line">

<span id="l00479"></span><span class="lineno"> 479</span>
visibleActionsWidth -= spacing;

</div>

<div class="line">

<span id="l00480"></span><span class="lineno"> 480</span> }

</div>

<div class="line">

<span id="l00481"></span><span class="lineno"> 481</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00482"></span><span class="lineno"> 482</span>
visibleActionsWidth = maxWidth;

</div>

<div class="line">

<span id="l00483"></span><span class="lineno"> 483</span> }

</div>

<div class="line">

<span id="l00484"></span><span class="lineno"> 484</span>

</div>

<div class="line">

<span id="l00485"></span><span class="lineno"> 485</span>
<span class="keywordflow">if</span> (!hiddenActions.isEmpty()) {

</div>

<div class="line">

<span id="l00486"></span><span class="lineno"> 486</span> maxHeight =
std::max(maxHeight, moreButtonInstance-\>implicitHeight());

</div>

<div class="line">

<span id="l00487"></span><span class="lineno"> 487</span> };

</div>

<div class="line">

<span id="l00488"></span><span class="lineno"> 488</span>

</div>

<div class="line">

<span id="l00489"></span><span class="lineno"> 489</span>
q-\>setImplicitHeight(maxHeight);

</div>

<div class="line">

<span id="l00490"></span><span class="lineno"> 490</span>

</div>

<div class="line">

<span id="l00491"></span><span class="lineno"> 491</span> Q_EMIT
q-\>hiddenActionsChanged();

</div>

<div class="line">

<span id="l00492"></span><span class="lineno"> 492</span>

</div>

<div class="line">

<span id="l00493"></span><span class="lineno"> 493</span>
implicitSizeValid = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00494"></span><span class="lineno"> 494</span>

</div>

<div class="line">

<span id="l00495"></span><span class="lineno"> 495</span> q-\>polish();

</div>

<div class="line">

<span id="l00496"></span><span class="lineno"> 496</span>}

</div>

<div class="line">

<span id="l00497"></span><span class="lineno"> 497</span>

</div>

<div class="line">

<span id="l00498"></span><span class="lineno">
498</span><span class="keywordtype">void</span>
ToolBarLayoutPrivate::performLayout()

</div>

<div class="line">

<span id="l00499"></span><span class="lineno"> 499</span>{

</div>

<div class="line">

<span id="l00500"></span><span class="lineno"> 500</span>
<span class="keywordflow">if</span> (!completed \|\| actions.isEmpty())
{

</div>

<div class="line">

<span id="l00501"></span><span class="lineno"> 501</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00502"></span><span class="lineno"> 502</span> }

</div>

<div class="line">

<span id="l00503"></span><span class="lineno"> 503</span>

</div>

<div class="line">

<span id="l00504"></span><span class="lineno"> 504</span>
<span class="keywordflow">if</span> (!implicitSizeValid) {

</div>

<div class="line">

<span id="l00505"></span><span class="lineno"> 505</span>
calculateImplicitSize();

</div>

<div class="line">

<span id="l00506"></span><span class="lineno"> 506</span> }

</div>

<div class="line">

<span id="l00507"></span><span class="lineno"> 507</span>

</div>

<div class="line">

<span id="l00508"></span><span class="lineno"> 508</span>
<span class="keywordflow">if</span> (sortedDelegates.isEmpty() \|\|
!moreButtonInstance) {

</div>

<div class="line">

<span id="l00509"></span><span class="lineno"> 509</span>
sortedDelegates = createDelegates();

</div>

<div class="line">

<span id="l00510"></span><span class="lineno"> 510</span> }

</div>

<div class="line">

<span id="l00511"></span><span class="lineno"> 511</span>

</div>

<div class="line">

<span id="l00512"></span><span class="lineno"> 512</span>
<span class="keywordtype">bool</span> ready =
std::all_of(delegates.cbegin(), delegates.cend(),
\[\](<span class="keyword">const</span> std::pair\<QObject
\*<span class="keyword">const</span>,
std::unique_ptr\<ToolBarLayoutDelegate\>\> &entry) {

</div>

<div class="line">

<span id="l00513"></span><span class="lineno"> 513</span>
<span class="comment">// If the delegate wants to always be hidden we
don't care if it's still loading</span>

</div>

<div class="line">

<span id="l00514"></span><span class="lineno"> 514</span> return
entry.second-\>isReady() \|\| entry.second-\>isHidden();

</div>

<div class="line">

<span id="l00515"></span><span class="lineno"> 515</span> });

</div>

<div class="line">

<span id="l00516"></span><span class="lineno"> 516</span>
<span class="keywordflow">if</span> (!ready) {

</div>

<div class="line">

<span id="l00517"></span><span class="lineno"> 517</span>
<span class="comment">// Don't continue to layout if all delegates
aren't ready yet</span>

</div>

<div class="line">

<span id="l00518"></span><span class="lineno"> 518</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00519"></span><span class="lineno"> 519</span> }

</div>

<div class="line">

<span id="l00520"></span><span class="lineno"> 520</span>

</div>

<div class="line">

<span id="l00521"></span><span class="lineno"> 521</span> qreal width =
q-\>width();

</div>

<div class="line">

<span id="l00522"></span><span class="lineno"> 522</span> qreal height =
q-\>height();

</div>

<div class="line">

<span id="l00523"></span><span class="lineno"> 523</span>

</div>

<div class="line">

<span id="l00524"></span><span class="lineno"> 524</span>
<span class="keywordflow">if</span> (!hiddenActions.isEmpty()) {

</div>

<div class="line">

<span id="l00525"></span><span class="lineno"> 525</span>
<span class="keywordflow">if</span> (layoutDirection == Qt::LeftToRight)
{

</div>

<div class="line">

<span id="l00526"></span><span class="lineno"> 526</span>
moreButtonInstance-\>setX(width - moreButtonInstance-\>width());

</div>

<div class="line">

<span id="l00527"></span><span class="lineno"> 527</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00528"></span><span class="lineno"> 528</span>
moreButtonInstance-\>setX(0.0);

</div>

<div class="line">

<span id="l00529"></span><span class="lineno"> 529</span> }

</div>

<div class="line">

<span id="l00530"></span><span class="lineno"> 530</span>

</div>

<div class="line">

<span id="l00531"></span><span class="lineno"> 531</span>
<span class="keywordflow">if</span> (heightMode ==
ToolBarLayout::AlwaysFill) {

</div>

<div class="line">

<span id="l00532"></span><span class="lineno"> 532</span>
moreButtonInstance-\>setHeight(height);

</div>

<div class="line">

<span id="l00533"></span><span class="lineno"> 533</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (heightMode ==
ToolBarLayout::ConstrainIfLarger) {

</div>

<div class="line">

<span id="l00534"></span><span class="lineno"> 534</span>
<span class="keywordflow">if</span>
(moreButtonInstance-\>implicitHeight() \> height) {

</div>

<div class="line">

<span id="l00535"></span><span class="lineno"> 535</span>
moreButtonInstance-\>setHeight(height);

</div>

<div class="line">

<span id="l00536"></span><span class="lineno"> 536</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00537"></span><span class="lineno"> 537</span>
moreButtonInstance-\>resetHeight();

</div>

<div class="line">

<span id="l00538"></span><span class="lineno"> 538</span> }

</div>

<div class="line">

<span id="l00539"></span><span class="lineno"> 539</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00540"></span><span class="lineno"> 540</span>
moreButtonInstance-\>resetHeight();

</div>

<div class="line">

<span id="l00541"></span><span class="lineno"> 541</span> }

</div>

<div class="line">

<span id="l00542"></span><span class="lineno"> 542</span>

</div>

<div class="line">

<span id="l00543"></span><span class="lineno"> 543</span>
moreButtonInstance-\>setY(qRound((height -
moreButtonInstance-\>height()) / 2.0));

</div>

<div class="line">

<span id="l00544"></span><span class="lineno"> 544</span>
shouldShowMoreButton = <span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00545"></span><span class="lineno"> 545</span>
moreButtonInstance-\>setVisible(<span class="keyword">true</span>);

</div>

<div class="line">

<span id="l00546"></span><span class="lineno"> 546</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00547"></span><span class="lineno"> 547</span>
shouldShowMoreButton = <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00548"></span><span class="lineno"> 548</span>
moreButtonInstance-\>setVisible(<span class="keyword">false</span>);

</div>

<div class="line">

<span id="l00549"></span><span class="lineno"> 549</span> }

</div>

<div class="line">

<span id="l00550"></span><span class="lineno"> 550</span>

</div>

<div class="line">

<span id="l00551"></span><span class="lineno"> 551</span> qreal currentX
= layoutStart(visibleActionsWidth);

</div>

<div class="line">

<span id="l00552"></span><span class="lineno"> 552</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
entry : std::as_const(sortedDelegates)) {

</div>

<div class="line">

<span id="l00553"></span><span class="lineno"> 553</span>
<span class="keywordflow">if</span> (!entry-\>isVisible()) {

</div>

<div class="line">

<span id="l00554"></span><span class="lineno"> 554</span>
<span class="keywordflow">continue</span>;

</div>

<div class="line">

<span id="l00555"></span><span class="lineno"> 555</span> }

</div>

<div class="line">

<span id="l00556"></span><span class="lineno"> 556</span>

</div>

<div class="line">

<span id="l00557"></span><span class="lineno"> 557</span>
<span class="keywordflow">if</span> (heightMode ==
ToolBarLayout::AlwaysFill) {

</div>

<div class="line">

<span id="l00558"></span><span class="lineno"> 558</span>
entry-\>setHeight(height);

</div>

<div class="line">

<span id="l00559"></span><span class="lineno"> 559</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (heightMode ==
ToolBarLayout::ConstrainIfLarger) {

</div>

<div class="line">

<span id="l00560"></span><span class="lineno"> 560</span>
<span class="keywordflow">if</span> (entry-\>implicitHeight() \> height)
{

</div>

<div class="line">

<span id="l00561"></span><span class="lineno"> 561</span>
entry-\>setHeight(height);

</div>

<div class="line">

<span id="l00562"></span><span class="lineno"> 562</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00563"></span><span class="lineno"> 563</span>
entry-\>resetHeight();

</div>

<div class="line">

<span id="l00564"></span><span class="lineno"> 564</span> }

</div>

<div class="line">

<span id="l00565"></span><span class="lineno"> 565</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00566"></span><span class="lineno"> 566</span>
entry-\>resetHeight();

</div>

<div class="line">

<span id="l00567"></span><span class="lineno"> 567</span> }

</div>

<div class="line">

<span id="l00568"></span><span class="lineno"> 568</span>

</div>

<div class="line">

<span id="l00569"></span><span class="lineno"> 569</span> qreal y =
qRound((height - entry-\>height()) / 2.0);

</div>

<div class="line">

<span id="l00570"></span><span class="lineno"> 570</span>

</div>

<div class="line">

<span id="l00571"></span><span class="lineno"> 571</span>
<span class="keywordflow">if</span> (layoutDirection == Qt::LeftToRight)
{

</div>

<div class="line">

<span id="l00572"></span><span class="lineno"> 572</span>
entry-\>setPosition(currentX, y);

</div>

<div class="line">

<span id="l00573"></span><span class="lineno"> 573</span> currentX +=
entry-\>width() + spacing;

</div>

<div class="line">

<span id="l00574"></span><span class="lineno"> 574</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00575"></span><span class="lineno"> 575</span>
entry-\>setPosition(currentX - entry-\>width(), y);

</div>

<div class="line">

<span id="l00576"></span><span class="lineno"> 576</span> currentX -=
entry-\>width() + spacing;

</div>

<div class="line">

<span id="l00577"></span><span class="lineno"> 577</span> }

</div>

<div class="line">

<span id="l00578"></span><span class="lineno"> 578</span>

</div>

<div class="line">

<span id="l00579"></span><span class="lineno"> 579</span>
entry-\>show();

</div>

<div class="line">

<span id="l00580"></span><span class="lineno"> 580</span> }

</div>

<div class="line">

<span id="l00581"></span><span class="lineno"> 581</span>

</div>

<div class="line">

<span id="l00582"></span><span class="lineno"> 582</span> qreal
newVisibleWidth = visibleActionsWidth;

</div>

<div class="line">

<span id="l00583"></span><span class="lineno"> 583</span>
<span class="keywordflow">if</span> (moreButtonInstance-\>isVisible()) {

</div>

<div class="line">

<span id="l00584"></span><span class="lineno"> 584</span>
newVisibleWidth += moreButtonInstance-\>width() + (newVisibleWidth \>
0.0 ? spacing : 0.0);

</div>

<div class="line">

<span id="l00585"></span><span class="lineno"> 585</span> }

</div>

<div class="line">

<span id="l00586"></span><span class="lineno"> 586</span>
<span class="keywordflow">if</span> (!qFuzzyCompare(newVisibleWidth,
visibleWidth)) {

</div>

<div class="line">

<span id="l00587"></span><span class="lineno"> 587</span> visibleWidth =
newVisibleWidth;

</div>

<div class="line">

<span id="l00588"></span><span class="lineno"> 588</span> Q_EMIT
q-\>visibleWidthChanged();

</div>

<div class="line">

<span id="l00589"></span><span class="lineno"> 589</span> }

</div>

<div class="line">

<span id="l00590"></span><span class="lineno"> 590</span>

</div>

<div class="line">

<span id="l00591"></span><span class="lineno"> 591</span>
<span class="keywordflow">if</span> (actionsChanged) {

</div>

<div class="line">

<span id="l00592"></span><span class="lineno"> 592</span>
<span class="comment">// Due to the way QQmlListProperty works, if we
emit changed every time</span>

</div>

<div class="line">

<span id="l00593"></span><span class="lineno"> 593</span>
<span class="comment">// an action is added/removed, we end up emitting
way too often. So</span>

</div>

<div class="line">

<span id="l00594"></span><span class="lineno"> 594</span>
<span class="comment">// instead only do it after everything else is
done.</span>

</div>

<div class="line">

<span id="l00595"></span><span class="lineno"> 595</span> Q_EMIT
q-\>actionsChanged();

</div>

<div class="line">

<span id="l00596"></span><span class="lineno"> 596</span> actionsChanged
= <span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00597"></span><span class="lineno"> 597</span> }

</div>

<div class="line">

<span id="l00598"></span><span class="lineno"> 598</span>

</div>

<div class="line">

<span id="l00599"></span><span class="lineno"> 599</span>
sortedDelegates.clear();

</div>

<div class="line">

<span id="l00600"></span><span class="lineno"> 600</span>}

</div>

<div class="line">

<span id="l00601"></span><span class="lineno"> 601</span>

</div>

<div class="line">

<span id="l00602"></span><span class="lineno">
602</span>QList\<ToolBarLayoutDelegate \*\>
ToolBarLayoutPrivate::createDelegates()

</div>

<div class="line">

<span id="l00603"></span><span class="lineno"> 603</span>{

</div>

<div class="line">

<span id="l00604"></span><span class="lineno"> 604</span>
QList\<ToolBarLayoutDelegate \*\> result;

</div>

<div class="line">

<span id="l00605"></span><span class="lineno"> 605</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
action : std::as_const(actions)) {

</div>

<div class="line">

<span id="l00606"></span><span class="lineno"> 606</span>
<span class="keywordflow">if</span> (delegates.find(action) !=
delegates.end()) {

</div>

<div class="line">

<span id="l00607"></span><span class="lineno"> 607</span>
result.append(delegates.at(action).get());

</div>

<div class="line">

<span id="l00608"></span><span class="lineno"> 608</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (action) {

</div>

<div class="line">

<span id="l00609"></span><span class="lineno"> 609</span>
<span class="keyword">auto</span> delegate =
std::unique_ptr\<ToolBarLayoutDelegate\>(createDelegate(action));

</div>

<div class="line">

<span id="l00610"></span><span class="lineno"> 610</span>
<span class="keywordflow">if</span> (delegate) {

</div>

<div class="line">

<span id="l00611"></span><span class="lineno"> 611</span>
result.append(delegate.get());

</div>

<div class="line">

<span id="l00612"></span><span class="lineno"> 612</span>
delegates.emplace(action, std::move(delegate));

</div>

<div class="line">

<span id="l00613"></span><span class="lineno"> 613</span> }

</div>

<div class="line">

<span id="l00614"></span><span class="lineno"> 614</span> }

</div>

<div class="line">

<span id="l00615"></span><span class="lineno"> 615</span> }

</div>

<div class="line">

<span id="l00616"></span><span class="lineno"> 616</span>

</div>

<div class="line">

<span id="l00617"></span><span class="lineno"> 617</span>
<span class="keywordflow">if</span> (!moreButtonInstance && moreButton)
{

</div>

<div class="line">

<span id="l00618"></span><span class="lineno"> 618</span>
moreButtonInstance = qobject_cast\<QQuickItem \*\>(

</div>

<div class="line">

<span id="l00619"></span><span class="lineno"> 619</span>
moreButton-\>createWithInitialProperties({{u<span class="stringliteral">"parent"</span>\_s,
QVariant::fromValue(q)},
{u<span class="stringliteral">"visible"</span>\_s, false}},
qmlContext(moreButton)));

</div>

<div class="line">

<span id="l00620"></span><span class="lineno"> 620</span>

</div>

<div class="line">

<span id="l00621"></span><span class="lineno"> 621</span>
<span class="keywordflow">if</span> (moreButtonInstance) {

</div>

<div class="line">

<span id="l00622"></span><span class="lineno"> 622</span>
moreButtonInstance-\>setParent(q);

</div>

<div class="line">

<span id="l00623"></span><span class="lineno"> 623</span>
QObject::connect(moreButtonInstance, &QQuickItem::visibleChanged, q,
\[<span class="keyword">this</span>\]() {

</div>

<div class="line">

<span id="l00624"></span><span class="lineno"> 624</span>
moreButtonInstance-\>setVisible(shouldShowMoreButton);

</div>

<div class="line">

<span id="l00625"></span><span class="lineno"> 625</span> });

</div>

<div class="line">

<span id="l00626"></span><span class="lineno"> 626</span>
QObject::connect(moreButtonInstance, &QQuickItem::widthChanged, q,
&ToolBarLayout::minimumWidthChanged);

</div>

<div class="line">

<span id="l00627"></span><span class="lineno"> 627</span>
q-\>relayout();

</div>

<div class="line">

<span id="l00628"></span><span class="lineno"> 628</span> Q_EMIT
q-\>minimumWidthChanged();

</div>

<div class="line">

<span id="l00629"></span><span class="lineno"> 629</span> }

</div>

<div class="line">

<span id="l00630"></span><span class="lineno"> 630</span> }

</div>

<div class="line">

<span id="l00631"></span><span class="lineno"> 631</span>

</div>

<div class="line">

<span id="l00632"></span><span class="lineno"> 632</span>
<span class="keywordflow">return</span> result;

</div>

<div class="line">

<span id="l00633"></span><span class="lineno"> 633</span>}

</div>

<div class="line">

<span id="l00634"></span><span class="lineno"> 634</span>

</div>

<div class="line">

<span id="l00635"></span><span class="lineno">
635</span>ToolBarLayoutDelegate
\*ToolBarLayoutPrivate::createDelegate(QObject \*action)

</div>

<div class="line">

<span id="l00636"></span><span class="lineno"> 636</span>{

</div>

<div class="line">

<span id="l00637"></span><span class="lineno"> 637</span> QQmlComponent
\*fullComponent = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00638"></span><span class="lineno"> 638</span>
<span class="keyword">auto</span> displayComponent =
action-\>property(<span class="stringliteral">"displayComponent"</span>);

</div>

<div class="line">

<span id="l00639"></span><span class="lineno"> 639</span>
<span class="keywordflow">if</span> (displayComponent.isValid()) {

</div>

<div class="line">

<span id="l00640"></span><span class="lineno"> 640</span> fullComponent
= displayComponent.value\<QQmlComponent \*\>();

</div>

<div class="line">

<span id="l00641"></span><span class="lineno"> 641</span> }

</div>

<div class="line">

<span id="l00642"></span><span class="lineno"> 642</span>

</div>

<div class="line">

<span id="l00643"></span><span class="lineno"> 643</span>
<span class="keywordflow">if</span> (!fullComponent) {

</div>

<div class="line">

<span id="l00644"></span><span class="lineno"> 644</span> fullComponent
= fullDelegate;

</div>

<div class="line">

<span id="l00645"></span><span class="lineno"> 645</span> }

</div>

<div class="line">

<span id="l00646"></span><span class="lineno"> 646</span>

</div>

<div class="line">

<span id="l00647"></span><span class="lineno"> 647</span>
<span class="keyword">auto</span> separator =
action-\>property(<span class="stringliteral">"separator"</span>);

</div>

<div class="line">

<span id="l00648"></span><span class="lineno"> 648</span>
<span class="keywordflow">if</span> (separator.isValid() &&
separator.toBool()) {

</div>

<div class="line">

<span id="l00649"></span><span class="lineno"> 649</span> fullComponent
= separatorDelegate;

</div>

<div class="line">

<span id="l00650"></span><span class="lineno"> 650</span> }

</div>

<div class="line">

<span id="l00651"></span><span class="lineno"> 651</span>

</div>

<div class="line">

<span id="l00652"></span><span class="lineno"> 652</span>
<span class="keyword">auto</span> result =
<span class="keyword">new</span> ToolBarLayoutDelegate(q);

</div>

<div class="line">

<span id="l00653"></span><span class="lineno"> 653</span>
result-\>setAction(action);

</div>

<div class="line">

<span id="l00654"></span><span class="lineno"> 654</span>
result-\>createItems(fullComponent, iconDelegate,
\[<span class="keyword">this</span>, action\](QQuickItem \*newItem) {

</div>

<div class="line">

<span id="l00655"></span><span class="lineno"> 655</span>
newItem-\>setParentItem(q);

</div>

<div class="line">

<span id="l00656"></span><span class="lineno"> 656</span>
newItem-\>setParent(q);

</div>

<div class="line">

<span id="l00657"></span><span class="lineno"> 657</span>
<span class="keyword">auto</span> attached =
<span class="keyword">static_cast\<</span>ToolBarLayoutAttached
\*<span class="keyword">\></span>(qmlAttachedPropertiesObject\<ToolBarLayout\>(newItem,
<span class="keyword">true</span>));

</div>

<div class="line">

<span id="l00658"></span><span class="lineno"> 658</span>
attached-\>setAction(action);

</div>

<div class="line">

<span id="l00659"></span><span class="lineno"> 659</span>

</div>

<div class="line">

<span id="l00660"></span><span class="lineno"> 660</span>
<span class="keywordflow">if</span> (!q-\>childItems().isEmpty() &&
q-\>childItems().first() != newItem) {

</div>

<div class="line">

<span id="l00661"></span><span class="lineno"> 661</span>
<span class="comment">// Due to asynchronous item creation, we end up
creating the last item</span>

</div>

<div class="line">

<span id="l00662"></span><span class="lineno"> 662</span>
<span class="comment">// first. So move items before previously inserted
items to ensure</span>

</div>

<div class="line">

<span id="l00663"></span><span class="lineno"> 663</span>
<span class="comment">// we have a more sensible tab order.</span>

</div>

<div class="line">

<span id="l00664"></span><span class="lineno"> 664</span>
<span class="comment">// Note that this will be incorrect if we end up
completing in random</span>

</div>

<div class="line">

<span id="l00665"></span><span class="lineno"> 665</span>
<span class="comment">// order.</span>

</div>

<div class="line">

<span id="l00666"></span><span class="lineno"> 666</span>
newItem-\>stackBefore(q-\>childItems().first());

</div>

<div class="line">

<span id="l00667"></span><span class="lineno"> 667</span> }

</div>

<div class="line">

<span id="l00668"></span><span class="lineno"> 668</span> });

</div>

<div class="line">

<span id="l00669"></span><span class="lineno"> 669</span>

</div>

<div class="line">

<span id="l00670"></span><span class="lineno"> 670</span>
<span class="keywordflow">return</span> result;

</div>

<div class="line">

<span id="l00671"></span><span class="lineno"> 671</span>}

</div>

<div class="line">

<span id="l00672"></span><span class="lineno"> 672</span>

</div>

<div class="line">

<span id="l00673"></span><span class="lineno"> 673</span>qreal
ToolBarLayoutPrivate::layoutStart(qreal layoutWidth)

</div>

<div class="line">

<span id="l00674"></span><span class="lineno"> 674</span>{

</div>

<div class="line">

<span id="l00675"></span><span class="lineno"> 675</span> qreal
availableWidth = moreButtonInstance-\>isVisible() ? q-\>width() -
(moreButtonInstance-\>width() + spacing) : q-\>width();

</div>

<div class="line">

<span id="l00676"></span><span class="lineno"> 676</span>

</div>

<div class="line">

<span id="l00677"></span><span class="lineno"> 677</span>
<span class="keywordflow">if</span> (alignment & Qt::AlignLeft) {

</div>

<div class="line">

<span id="l00678"></span><span class="lineno"> 678</span>
<span class="keywordflow">return</span> layoutDirection ==
Qt::LeftToRight ? 0.0 : q-\>width();

</div>

<div class="line">

<span id="l00679"></span><span class="lineno"> 679</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (alignment & Qt::AlignHCenter) {

</div>

<div class="line">

<span id="l00680"></span><span class="lineno"> 680</span>
<span class="keywordflow">return</span> (q-\>width() / 2) +
(layoutDirection == Qt::LeftToRight ? -layoutWidth / 2.0 : layoutWidth /
2.0);

</div>

<div class="line">

<span id="l00681"></span><span class="lineno"> 681</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (alignment & Qt::AlignRight) {

</div>

<div class="line">

<span id="l00682"></span><span class="lineno"> 682</span> qreal offset =
availableWidth - layoutWidth;

</div>

<div class="line">

<span id="l00683"></span><span class="lineno"> 683</span>
<span class="keywordflow">return</span> layoutDirection ==
Qt::LeftToRight ? offset : q-\>width() - offset;

</div>

<div class="line">

<span id="l00684"></span><span class="lineno"> 684</span> }

</div>

<div class="line">

<span id="l00685"></span><span class="lineno"> 685</span>
<span class="keywordflow">return</span> 0.0;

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
ToolBarLayoutPrivate::maybeHideDelegate(<span class="keywordtype">int</span>
index, qreal &currentWidth, qreal totalWidth)

</div>

<div class="line">

<span id="l00689"></span><span class="lineno"> 689</span>{

</div>

<div class="line">

<span id="l00690"></span><span class="lineno"> 690</span>
<span class="keyword">auto</span> delegate = sortedDelegates.at(index);

</div>

<div class="line">

<span id="l00691"></span><span class="lineno"> 691</span>

</div>

<div class="line">

<span id="l00692"></span><span class="lineno"> 692</span>
<span class="keywordflow">if</span> (!delegate-\>isVisible()) {

</div>

<div class="line">

<span id="l00693"></span><span class="lineno"> 693</span>
<span class="comment">// If the delegate isn't visible anyway, do
nothing.</span>

</div>

<div class="line">

<span id="l00694"></span><span class="lineno"> 694</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00695"></span><span class="lineno"> 695</span> }

</div>

<div class="line">

<span id="l00696"></span><span class="lineno"> 696</span>

</div>

<div class="line">

<span id="l00697"></span><span class="lineno"> 697</span>
<span class="keywordflow">if</span> (currentWidth + delegate-\>width()
\< totalWidth && (firstHiddenIndex \< 0 \|\| index \< firstHiddenIndex))
{

</div>

<div class="line">

<span id="l00698"></span><span class="lineno"> 698</span>
<span class="comment">// If the delegate is fully visible and we have
not already hidden</span>

</div>

<div class="line">

<span id="l00699"></span><span class="lineno"> 699</span>
<span class="comment">// actions, do nothing.</span>

</div>

<div class="line">

<span id="l00700"></span><span class="lineno"> 700</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00701"></span><span class="lineno"> 701</span> }

</div>

<div class="line">

<span id="l00702"></span><span class="lineno"> 702</span>

</div>

<div class="line">

<span id="l00703"></span><span class="lineno"> 703</span>
<span class="keywordflow">if</span> (delegate-\>isKeepVisible()) {

</div>

<div class="line">

<span id="l00704"></span><span class="lineno"> 704</span>
<span class="comment">// If the action is marked as KeepVisible, we need
to try our best to</span>

</div>

<div class="line">

<span id="l00705"></span><span class="lineno"> 705</span>
<span class="comment">// keep it in view. If the full size delegate does
not fit, we try the</span>

</div>

<div class="line">

<span id="l00706"></span><span class="lineno"> 706</span>
<span class="comment">// icon-only delegate. If that also does not fit,
try and find other</span>

</div>

<div class="line">

<span id="l00707"></span><span class="lineno"> 707</span>
<span class="comment">// actions to hide. Finally, if that also fails,
we will hide the</span>

</div>

<div class="line">

<span id="l00708"></span><span class="lineno"> 708</span>
<span class="comment">// delegate.</span>

</div>

<div class="line">

<span id="l00709"></span><span class="lineno"> 709</span>
<span class="keywordflow">if</span> (currentWidth +
delegate-\>iconWidth() \> totalWidth) {

</div>

<div class="line">

<span id="l00710"></span><span class="lineno"> 710</span>
<span class="comment">// First, hide any earlier actions that are not
marked as KeepVisible.</span>

</div>

<div class="line">

<span id="l00711"></span><span class="lineno"> 711</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
currentIndex = index - 1; currentIndex \>= 0; --currentIndex) {

</div>

<div class="line">

<span id="l00712"></span><span class="lineno"> 712</span>
<span class="keyword">auto</span> previousDelegate =
sortedDelegates.at(currentIndex);

</div>

<div class="line">

<span id="l00713"></span><span class="lineno"> 713</span>
<span class="keywordflow">if</span> (!previousDelegate-\>isVisible()
\|\| previousDelegate-\>isKeepVisible()) {

</div>

<div class="line">

<span id="l00714"></span><span class="lineno"> 714</span>
<span class="keywordflow">continue</span>;

</div>

<div class="line">

<span id="l00715"></span><span class="lineno"> 715</span> }

</div>

<div class="line">

<span id="l00716"></span><span class="lineno"> 716</span>

</div>

<div class="line">

<span id="l00717"></span><span class="lineno"> 717</span>
<span class="keyword">auto</span> width = previousDelegate-\>width();

</div>

<div class="line">

<span id="l00718"></span><span class="lineno"> 718</span>
previousDelegate-\>hide();

</div>

<div class="line">

<span id="l00719"></span><span class="lineno"> 719</span>
hiddenActions.append(previousDelegate-\>action());

</div>

<div class="line">

<span id="l00720"></span><span class="lineno"> 720</span> currentWidth
-= (width + spacing);

</div>

<div class="line">

<span id="l00721"></span><span class="lineno"> 721</span>

</div>

<div class="line">

<span id="l00722"></span><span class="lineno"> 722</span>
<span class="keywordflow">if</span> (currentWidth +
delegate-\>fullWidth() \<= totalWidth) {

</div>

<div class="line">

<span id="l00723"></span><span class="lineno"> 723</span>
delegate-\>showFull();

</div>

<div class="line">

<span id="l00724"></span><span class="lineno"> 724</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00725"></span><span class="lineno"> 725</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (currentWidth +
delegate-\>iconWidth() \<= totalWidth) {

</div>

<div class="line">

<span id="l00726"></span><span class="lineno"> 726</span>
delegate-\>showIcon();

</div>

<div class="line">

<span id="l00727"></span><span class="lineno"> 727</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00728"></span><span class="lineno"> 728</span> }

</div>

<div class="line">

<span id="l00729"></span><span class="lineno"> 729</span> }

</div>

<div class="line">

<span id="l00730"></span><span class="lineno"> 730</span>

</div>

<div class="line">

<span id="l00731"></span><span class="lineno"> 731</span>
<span class="keywordflow">if</span> (currentWidth + delegate-\>width()
\<= totalWidth) {

</div>

<div class="line">

<span id="l00732"></span><span class="lineno"> 732</span>
<span class="keywordflow">return</span>;

</div>

<div class="line">

<span id="l00733"></span><span class="lineno"> 733</span> }

</div>

<div class="line">

<span id="l00734"></span><span class="lineno"> 734</span>

</div>

<div class="line">

<span id="l00735"></span><span class="lineno"> 735</span>
<span class="comment">// Hiding normal actions did not help enough, so
go through actions</span>

</div>

<div class="line">

<span id="l00736"></span><span class="lineno"> 736</span>
<span class="comment">// with KeepVisible set and try and collapse them
to IconOnly.</span>

</div>

<div class="line">

<span id="l00737"></span><span class="lineno"> 737</span>
<span class="keywordflow">for</span> (<span class="keyword">auto</span>
currentIndex = index - 1; currentIndex \>= 0; --currentIndex) {

</div>

<div class="line">

<span id="l00738"></span><span class="lineno"> 738</span>
<span class="keyword">auto</span> previousDelegate =
sortedDelegates.at(currentIndex);

</div>

<div class="line">

<span id="l00739"></span><span class="lineno"> 739</span>
<span class="keywordflow">if</span> (!previousDelegate-\>isVisible()
\|\| !previousDelegate-\>isKeepVisible()) {

</div>

<div class="line">

<span id="l00740"></span><span class="lineno"> 740</span>
<span class="keywordflow">continue</span>;

</div>

<div class="line">

<span id="l00741"></span><span class="lineno"> 741</span> }

</div>

<div class="line">

<span id="l00742"></span><span class="lineno"> 742</span>

</div>

<div class="line">

<span id="l00743"></span><span class="lineno"> 743</span>
<span class="keyword">auto</span> extraSpace =
previousDelegate-\>width() - previousDelegate-\>iconWidth();

</div>

<div class="line">

<span id="l00744"></span><span class="lineno"> 744</span>
previousDelegate-\>showIcon();

</div>

<div class="line">

<span id="l00745"></span><span class="lineno"> 745</span> currentWidth
-= extraSpace;

</div>

<div class="line">

<span id="l00746"></span><span class="lineno"> 746</span>

</div>

<div class="line">

<span id="l00747"></span><span class="lineno"> 747</span>
<span class="keywordflow">if</span> (currentWidth +
delegate-\>fullWidth() \<= totalWidth) {

</div>

<div class="line">

<span id="l00748"></span><span class="lineno"> 748</span>
delegate-\>showFull();

</div>

<div class="line">

<span id="l00749"></span><span class="lineno"> 749</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00750"></span><span class="lineno"> 750</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (currentWidth +
delegate-\>iconWidth() \<= totalWidth) {

</div>

<div class="line">

<span id="l00751"></span><span class="lineno"> 751</span>
delegate-\>showIcon();

</div>

<div class="line">

<span id="l00752"></span><span class="lineno"> 752</span>
<span class="keywordflow">break</span>;

</div>

<div class="line">

<span id="l00753"></span><span class="lineno"> 753</span> }

</div>

<div class="line">

<span id="l00754"></span><span class="lineno"> 754</span> }

</div>

<div class="line">

<span id="l00755"></span><span class="lineno"> 755</span>

</div>

<div class="line">

<span id="l00756"></span><span class="lineno"> 756</span>
<span class="comment">// If that also did not work, then hide this
action after all.</span>

</div>

<div class="line">

<span id="l00757"></span><span class="lineno"> 757</span>
<span class="keywordflow">if</span> (currentWidth + delegate-\>width()
\> totalWidth) {

</div>

<div class="line">

<span id="l00758"></span><span class="lineno"> 758</span>
delegate-\>hide();

</div>

<div class="line">

<span id="l00759"></span><span class="lineno"> 759</span>
hiddenActions.append(delegate-\>action());

</div>

<div class="line">

<span id="l00760"></span><span class="lineno"> 760</span> }

</div>

<div class="line">

<span id="l00761"></span><span class="lineno"> 761</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00762"></span><span class="lineno"> 762</span>
delegate-\>showIcon();

</div>

<div class="line">

<span id="l00763"></span><span class="lineno"> 763</span> }

</div>

<div class="line">

<span id="l00764"></span><span class="lineno"> 764</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00765"></span><span class="lineno"> 765</span>
<span class="comment">// The action is not marked as KeepVisible and it
does not fit within</span>

</div>

<div class="line">

<span id="l00766"></span><span class="lineno"> 766</span>
<span class="comment">// the current layout, so hide it.</span>

</div>

<div class="line">

<span id="l00767"></span><span class="lineno"> 767</span>
delegate-\>hide();

</div>

<div class="line">

<span id="l00768"></span><span class="lineno"> 768</span>
hiddenActions.append(delegate-\>action());

</div>

<div class="line">

<span id="l00769"></span><span class="lineno"> 769</span>

</div>

<div class="line">

<span id="l00770"></span><span class="lineno"> 770</span>
<span class="comment">// If this is the first item to be hidden, mark it
so we know we should</span>

</div>

<div class="line">

<span id="l00771"></span><span class="lineno"> 771</span>
<span class="comment">// also hide the following items.</span>

</div>

<div class="line">

<span id="l00772"></span><span class="lineno"> 772</span>
<span class="keywordflow">if</span> (firstHiddenIndex \< 0) {

</div>

<div class="line">

<span id="l00773"></span><span class="lineno"> 773</span>
firstHiddenIndex = index;

</div>

<div class="line">

<span id="l00774"></span><span class="lineno"> 774</span> }

</div>

<div class="line">

<span id="l00775"></span><span class="lineno"> 775</span> }

</div>

<div class="line">

<span id="l00776"></span><span class="lineno"> 776</span>}

</div>

<div class="line">

<span id="l00777"></span><span class="lineno"> 777</span>

</div>

<div class="line">

<span id="l00778"></span><span class="lineno">
778</span><span class="keywordtype">void</span>
ToolBarLayoutPrivate::appendAction(<a href="classToolBarLayout.html#accbfe706b2594e3584c7a035f0e38901"
class="code hl_typedef">ToolBarLayout::ActionsProperty</a> \*list,
QObject \*action)

</div>

<div class="line">

<span id="l00779"></span><span class="lineno"> 779</span>{

</div>

<div class="line">

<span id="l00780"></span><span class="lineno"> 780</span>
<span class="keyword">auto</span> layout =
<span class="keyword">reinterpret_cast\<</span>ToolBarLayout
\*<span class="keyword">\></span>(list-\>data);

</div>

<div class="line">

<span id="l00781"></span><span class="lineno"> 781</span>
layout-\>addAction(action);

</div>

<div class="line">

<span id="l00782"></span><span class="lineno"> 782</span>}

</div>

<div class="line">

<span id="l00783"></span><span class="lineno"> 783</span>

</div>

<div class="line">

<span id="l00784"></span><span class="lineno"> 784</span>qsizetype
ToolBarLayoutPrivate::actionCount(<a href="classToolBarLayout.html#accbfe706b2594e3584c7a035f0e38901"
class="code hl_typedef">ToolBarLayout::ActionsProperty</a> \*list)

</div>

<div class="line">

<span id="l00785"></span><span class="lineno"> 785</span>{

</div>

<div class="line">

<span id="l00786"></span><span class="lineno"> 786</span>
<span class="keywordflow">return</span>
<span class="keyword">reinterpret_cast\<</span>ToolBarLayout
\*<span class="keyword">\></span>(list-\>data)-\>d-\>actions.count();

</div>

<div class="line">

<span id="l00787"></span><span class="lineno"> 787</span>}

</div>

<div class="line">

<span id="l00788"></span><span class="lineno"> 788</span>

</div>

<div class="line">

<span id="l00789"></span><span class="lineno"> 789</span>QObject
\*ToolBarLayoutPrivate::action(<a href="classToolBarLayout.html#accbfe706b2594e3584c7a035f0e38901"
class="code hl_typedef">ToolBarLayout::ActionsProperty</a> \*list,
qsizetype index)

</div>

<div class="line">

<span id="l00790"></span><span class="lineno"> 790</span>{

</div>

<div class="line">

<span id="l00791"></span><span class="lineno"> 791</span>
<span class="keywordflow">return</span>
<span class="keyword">reinterpret_cast\<</span>ToolBarLayout
\*<span class="keyword">\></span>(list-\>data)-\>d-\>actions.at(index);

</div>

<div class="line">

<span id="l00792"></span><span class="lineno"> 792</span>}

</div>

<div class="line">

<span id="l00793"></span><span class="lineno"> 793</span>

</div>

<div class="line">

<span id="l00794"></span><span class="lineno">
794</span><span class="keywordtype">void</span>
ToolBarLayoutPrivate::clearActions(<a href="classToolBarLayout.html#accbfe706b2594e3584c7a035f0e38901"
class="code hl_typedef">ToolBarLayout::ActionsProperty</a> \*list)

</div>

<div class="line">

<span id="l00795"></span><span class="lineno"> 795</span>{

</div>

<div class="line">

<span id="l00796"></span><span class="lineno"> 796</span>
<span class="keyword">reinterpret_cast\<</span>ToolBarLayout
\*<span class="keyword">\></span>(list-\>data)-\>clearActions();

</div>

<div class="line">

<span id="l00797"></span><span class="lineno"> 797</span>}

</div>

<div class="line">

<span id="l00798"></span><span class="lineno"> 798</span>

</div>

<div class="line">

<span id="l00799"></span><span class="lineno">
799</span><span class="preprocessor">\#include
"moc_toolbarlayout.cpp"</span>

</div>

<div id="aclassToolBarLayout_html_a017e5f636f2ecf50e89bb78c87976dbb"
class="ttc">

<div class="ttname">

[ToolBarLayout::iconDelegate](classToolBarLayout.html#a017e5f636f2ecf50e89bb78c87976dbb)

</div>

<div class="ttdeci">

QQmlComponent \* iconDelegate

</div>

<div class="ttdef">

**Definition** [toolbarlayout.h:83](toolbarlayout_8h_source.html#l00083)

</div>

</div>

<div id="aclassToolBarLayout_html_a0ec57ee016a319c78803205174136bb6"
class="ttc">

<div class="ttname">

[ToolBarLayout::relayout](classToolBarLayout.html#a0ec57ee016a319c78803205174136bb6)

</div>

<div class="ttdeci">

Q_SLOT void relayout()

</div>

<div class="ttdef">

**Definition** [toolbarlayout.cpp:337](#l00337)

</div>

</div>

<div id="aclassToolBarLayout_html_a13a06732c90f5c74c4a922aca39340cb"
class="ttc">

<div class="ttname">

[ToolBarLayout::alignment](classToolBarLayout.html#a13a06732c90f5c74c4a922aca39340cb)

</div>

<div class="ttdeci">

Qt::Alignment alignment

</div>

<div class="ttdef">

**Definition**
[toolbarlayout.h:120](toolbarlayout_8h_source.html#l00120)

</div>

</div>

<div id="aclassToolBarLayout_html_a249a4bd414e1ae174855a215ec7b1841"
class="ttc">

<div class="ttname">

[ToolBarLayout::moreButton](classToolBarLayout.html#a249a4bd414e1ae174855a215ec7b1841)

</div>

<div class="ttdeci">

QQmlComponent \* moreButton

</div>

<div class="ttdef">

**Definition**
[toolbarlayout.h:103](toolbarlayout_8h_source.html#l00103)

</div>

</div>

<div id="aclassToolBarLayout_html_a64299cf6b2ea6dab0f0d64e25458c3b9"
class="ttc">

<div class="ttname">

[ToolBarLayout::layoutDirection](classToolBarLayout.html#a64299cf6b2ea6dab0f0d64e25458c3b9)

</div>

<div class="ttdeci">

Qt::LayoutDirection layoutDirection

</div>

<div class="ttdef">

**Definition**
[toolbarlayout.h:150](toolbarlayout_8h_source.html#l00150)

</div>

</div>

<div id="aclassToolBarLayout_html_a6c14e09cbaf356aad42e8a320f6d0404"
class="ttc">

<div class="ttname">

[ToolBarLayout::heightMode](classToolBarLayout.html#a6c14e09cbaf356aad42e8a320f6d0404)

</div>

<div class="ttdeci">

HeightMode heightMode

</div>

<div class="ttdef">

**Definition**
[toolbarlayout.h:167](toolbarlayout_8h_source.html#l00167)

</div>

</div>

<div id="aclassToolBarLayout_html_a84d7ea2b341f2345da79c3768e8308ac"
class="ttc">

<div class="ttname">

[ToolBarLayout::visibleWidth](classToolBarLayout.html#a84d7ea2b341f2345da79c3768e8308ac)

</div>

<div class="ttdeci">

qreal visibleWidth

</div>

<div class="ttdef">

**Definition**
[toolbarlayout.h:126](toolbarlayout_8h_source.html#l00126)

</div>

</div>

<div id="aclassToolBarLayout_html_a875bf7e584bf2ce7d46d57ce43cc7461"
class="ttc">

<div class="ttname">

[ToolBarLayout::spacing](classToolBarLayout.html#a875bf7e584bf2ce7d46d57ce43cc7461)

</div>

<div class="ttdeci">

qreal spacing

</div>

<div class="ttdef">

**Definition**
[toolbarlayout.h:109](toolbarlayout_8h_source.html#l00109)

</div>

</div>

<div id="aclassToolBarLayout_html_a8ae66a78e4046673fc51c5e843482fee"
class="ttc">

<div class="ttname">

[ToolBarLayout::minimumWidth](classToolBarLayout.html#a8ae66a78e4046673fc51c5e843482fee)

</div>

<div class="ttdeci">

qreal minimumWidth

</div>

<div class="ttdef">

**Definition**
[toolbarlayout.h:134](toolbarlayout_8h_source.html#l00134)

</div>

</div>

<div id="aclassToolBarLayout_html_aadd6732b0ab0e816b3d6408649d7e4a5"
class="ttc">

<div class="ttname">

[ToolBarLayout::fullDelegate](classToolBarLayout.html#aadd6732b0ab0e816b3d6408649d7e4a5)

</div>

<div class="ttdeci">

QQmlComponent \* fullDelegate

</div>

<div class="ttdef">

**Definition** [toolbarlayout.h:75](toolbarlayout_8h_source.html#l00075)

</div>

</div>

<div id="aclassToolBarLayout_html_aca4417dc4c3c5303b803dadba3d6a27d"
class="ttc">

<div class="ttname">

[ToolBarLayout::separatorDelegate](classToolBarLayout.html#aca4417dc4c3c5303b803dadba3d6a27d)

</div>

<div class="ttdeci">

QQmlComponent \* separatorDelegate

</div>

<div class="ttdef">

**Definition** [toolbarlayout.h:93](toolbarlayout_8h_source.html#l00093)

</div>

</div>

<div id="aclassToolBarLayout_html_accbfe706b2594e3584c7a035f0e38901"
class="ttc">

<div class="ttname">

[ToolBarLayout::ActionsProperty](classToolBarLayout.html#accbfe706b2594e3584c7a035f0e38901)

</div>

<div class="ttdeci">

QQmlListProperty\< QObject \> ActionsProperty

</div>

<div class="ttdef">

**Definition**
[toolbarlayout.h:176](toolbarlayout_8h_source.html#l00176)

</div>

</div>

<div id="aclassToolBarLayout_html_ad83c0f51f628f701c22ecac53c1fc1ff"
class="ttc">

<div class="ttname">

[ToolBarLayout::hiddenActions](classToolBarLayout.html#ad83c0f51f628f701c22ecac53c1fc1ff)

</div>

<div class="ttdeci">

QList\< QObject \* \> hiddenActions

</div>

<div class="ttdef">

**Definition** [toolbarlayout.h:62](toolbarlayout_8h_source.html#l00062)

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
