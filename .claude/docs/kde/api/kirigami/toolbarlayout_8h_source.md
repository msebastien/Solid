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

toolbarlayout.h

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
7</span><span class="preprocessor">\#ifndef TOOLBARLAYOUT_H</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#define TOOLBARLAYOUT_H</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QQuickItem\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<memory\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="keyword">class </span>ToolBarLayoutPrivate;

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="keyword">class </span>ToolBarLayoutAttached :
<span class="keyword">public</span> QObject

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>{

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span> Q_OBJECT

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>
Q_PROPERTY(QObject \*action READ action CONSTANT FINAL)

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>
ToolBarLayoutAttached(QObject \*parent =
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span> QObject
\*action() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>
<span class="keywordtype">void</span> setAction(QObject \*action);

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="keyword">private</span>:

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> QObject
\*m_action = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>};

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> \* \qmltype ToolBarLayout</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> \* \inqmlmodule
org.kde.kirigami.layouts</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> \* \inherits Item</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> \* \brief An item that creates delegates
for actions and lays them out in a row.</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> \* This effectively combines RowLayout
and Repeater in a single item, with the</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> \* addition of some extra performance
enhancing tweaks. It will create instances</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> \* of fullDelegate and itemDelegate for
each action in actions. These are</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> \* then positioned horizontally. Any
action that ends up being placed outside</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> \* the width of the item is hidden and
will be part of hiddenActions.</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> \* The items created as delegates are
always created asynchronously, to avoid</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> \* creation lag spikes. Each delegate
has access to the action it was created</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> \* for through the action attached
property.</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00046" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00046"></span><span class="lineno">
<a href="classToolBarLayout.html" class="line">46</a></span><span class="keyword">class
</span>ToolBarLayout : <span class="keyword">public</span> QQuickItem

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>{

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> Q_OBJECT

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> QML_ELEMENT

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
QML_ATTACHED(ToolBarLayoutAttached)<span class="comment"></span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> \* \qmlproperty list\<QtObject\>
ToolBarLayout::actions</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \* The actions this layout should create
delegates for.</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
<a href="classToolBarLayout.html#a93d1f0f34e96019d9ebdad3bf67534bb"
class="line">56</a></span> Q_PROPERTY(QQmlListProperty\<QObject\>
<a href="classToolBarLayout.html#a93d1f0f34e96019d9ebdad3bf67534bb"
class="code hl_property">actions</a> READ actionsProperty NOTIFY
actionsChanged FINAL)<span class="comment"></span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> \* \qmlproperty list\<QtObject\>
ToolBarLayout::hiddenActions</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> \* A list of actions that do not fit in
the current view and are thus hidden.</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
<a href="classToolBarLayout.html#ad83c0f51f628f701c22ecac53c1fc1ff"
class="line">62</a></span> Q_PROPERTY(QList\<QObject \*\>
<a href="classToolBarLayout.html#ad83c0f51f628f701c22ecac53c1fc1ff"
class="code hl_property">hiddenActions</a> READ
<a href="classToolBarLayout.html#ad83c0f51f628f701c22ecac53c1fc1ff"
class="code hl_property">hiddenActions</a> NOTIFY hiddenActionsChanged
FINAL)<span class="comment"></span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> \* \qmlproperty Component
ToolBarLayout::fullDelegate</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> \* A component that is used to create
full-size delegates from.</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> \* Each delegate has three states, it
can be full-size, icon-only or hidden.</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> \* By default, the full-size delegate is
used. When the action has the</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> \* DisplayHint.IconOnly hint set, it
will always use the iconDelegate. When</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> \* it has the DisplayHint.KeepVisible
hint set, it will use the full-size</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> \* delegate when it fits. If not, it
will use the iconDelegate, unless even</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \* that does not fit, in which case it
will still be hidden.</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
<a href="classToolBarLayout.html#aadd6732b0ab0e816b3d6408649d7e4a5"
class="line">75</a></span> Q_PROPERTY(QQmlComponent
\*<a href="classToolBarLayout.html#aadd6732b0ab0e816b3d6408649d7e4a5"
class="code hl_property">fullDelegate</a> READ
<a href="classToolBarLayout.html#aadd6732b0ab0e816b3d6408649d7e4a5"
class="code hl_property">fullDelegate</a> WRITE setFullDelegate NOTIFY
fullDelegateChanged FINAL)<span class="comment"></span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> \* \qmlproperty Component
ToolBarLayout::iconDelegate</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"> \* A component that is used to create
icon-only delegates from.</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> \* \sa fullDelegate</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
<a href="classToolBarLayout.html#a017e5f636f2ecf50e89bb78c87976dbb"
class="line">83</a></span> Q_PROPERTY(QQmlComponent
\*<a href="classToolBarLayout.html#a017e5f636f2ecf50e89bb78c87976dbb"
class="code hl_property">iconDelegate</a> READ
<a href="classToolBarLayout.html#a017e5f636f2ecf50e89bb78c87976dbb"
class="code hl_property">iconDelegate</a> WRITE setIconDelegate NOTIFY
iconDelegateChanged FINAL)<span class="comment"></span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> \* \qmlproperty Component
ToolBarLayout::separatorDelegate</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> \* A component that is used to create
separator delegates from.</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"> \* \since 6.7</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> \* \sa fullDelegate</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
<a href="classToolBarLayout.html#aca4417dc4c3c5303b803dadba3d6a27d"
class="line">93</a></span> Q_PROPERTY(QQmlComponent
\*<a href="classToolBarLayout.html#aca4417dc4c3c5303b803dadba3d6a27d"
class="code hl_property">separatorDelegate</a> READ
<a href="classToolBarLayout.html#aca4417dc4c3c5303b803dadba3d6a27d"
class="code hl_property">separatorDelegate</a> WRITE
setSeparatorDelegate NOTIFY separatorDelegateChanged
FINAL)<span class="comment"></span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"> \* \qmlproperty Component
ToolBarLayout::moreButton</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"> \* A component that is used to create
the "more button" item from.</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"> \* The more button is shown when there
are actions that do not fit the</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> \* current view. It is intended to have
functionality to show these hidden</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> \* actions, like popup a menu with them
showing.</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
<a href="classToolBarLayout.html#a249a4bd414e1ae174855a215ec7b1841"
class="line">103</a></span> Q_PROPERTY(QQmlComponent
\*<a href="classToolBarLayout.html#a249a4bd414e1ae174855a215ec7b1841"
class="code hl_property">moreButton</a> READ
<a href="classToolBarLayout.html#a249a4bd414e1ae174855a215ec7b1841"
class="code hl_property">moreButton</a> WRITE setMoreButton NOTIFY
moreButtonChanged FINAL)<span class="comment"></span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="comment"> \* \qmlproperty real
ToolBarLayout::spacing</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"> \* The amount of spacing between
individual delegates.</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
<a href="classToolBarLayout.html#a875bf7e584bf2ce7d46d57ce43cc7461"
class="line">109</a></span> Q_PROPERTY(qreal
<a href="classToolBarLayout.html#a875bf7e584bf2ce7d46d57ce43cc7461"
class="code hl_property">spacing</a> READ
<a href="classToolBarLayout.html#a875bf7e584bf2ce7d46d57ce43cc7461"
class="code hl_property">spacing</a> WRITE setSpacing NOTIFY
spacingChanged FINAL)<span class="comment"></span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"> \* \qmlproperty Qt.Alignment
ToolBarLayout::alignment</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"> \* How to align the delegates within
this layout.</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"> \* When there is more space available
than required by the visible delegates,</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"> \* we need to determine how to place
the delegates. This property determines</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"> \* how to do that. Note that the
moreButton, if visible, will always be</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"> \* placed at the end of the
layout.</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
<a href="classToolBarLayout.html#a13a06732c90f5c74c4a922aca39340cb"
class="line">120</a></span> Q_PROPERTY(Qt::Alignment
<a href="classToolBarLayout.html#a13a06732c90f5c74c4a922aca39340cb"
class="code hl_property">alignment</a> READ
<a href="classToolBarLayout.html#a13a06732c90f5c74c4a922aca39340cb"
class="code hl_property">alignment</a> WRITE setAlignment NOTIFY
alignmentChanged FINAL)<span class="comment"></span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span><span class="comment"> \* \qmlproperty real
ToolBarLayout::visibleWidth</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="comment"> \* The combined width of visible
delegates in this layout.</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
<a href="classToolBarLayout.html#a84d7ea2b341f2345da79c3768e8308ac"
class="line">126</a></span> Q_PROPERTY(qreal
<a href="classToolBarLayout.html#a84d7ea2b341f2345da79c3768e8308ac"
class="code hl_property">visibleWidth</a> READ
<a href="classToolBarLayout.html#a84d7ea2b341f2345da79c3768e8308ac"
class="code hl_property">visibleWidth</a> NOTIFY visibleWidthChanged
FINAL)<span class="comment"></span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><span class="comment"> \* \qmlproperty real
ToolBarLayout::minimumWidth</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"> \* The minimum width this layout can
have.</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="comment"> \* This is equal to the width of the
moreButton.</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
<a href="classToolBarLayout.html#a8ae66a78e4046673fc51c5e843482fee"
class="line">134</a></span> Q_PROPERTY(qreal
<a href="classToolBarLayout.html#a8ae66a78e4046673fc51c5e843482fee"
class="code hl_property">minimumWidth</a> READ
<a href="classToolBarLayout.html#a8ae66a78e4046673fc51c5e843482fee"
class="code hl_property">minimumWidth</a> NOTIFY minimumWidthChanged
FINAL)<span class="comment"></span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
135</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
136</span><span class="comment"> \* \qmlproperty Qt.LayoutDirection
ToolBarLayout::layoutDirection</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="comment"> \* Which direction to layout in.</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
139</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
140</span><span class="comment"> \* This is primarily intended to
support right-to-left layouts. When set to</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
141</span><span class="comment"> \* LeftToRight, delegates will be
layout with the first item on the left and</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
142</span><span class="comment"> \* following items to the right of
that. The more button will be placed at</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
143</span><span class="comment"> \* the rightmost position. Alignment
flags work normally.</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
144</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="comment"> \* When set to RightToLeft, delegates
will be layout with the first item on</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="comment"> \* the right and following items to the
left of that. The more button will</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="comment"> \* be placed at the leftmost position.
Alignment flags are inverted, so</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
148</span><span class="comment"> \* AlignLeft will align items to the
right, and vice-versa.</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
149</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
<a href="classToolBarLayout.html#a64299cf6b2ea6dab0f0d64e25458c3b9"
class="line">150</a></span> Q_PROPERTY(Qt::LayoutDirection
<a href="classToolBarLayout.html#a64299cf6b2ea6dab0f0d64e25458c3b9"
class="code hl_property">layoutDirection</a> READ
<a href="classToolBarLayout.html#a64299cf6b2ea6dab0f0d64e25458c3b9"
class="code hl_property">layoutDirection</a> WRITE setLayoutDirection
NOTIFY layoutDirectionChanged FINAL)<span class="comment"></span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno">
151</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno">
152</span><span class="comment"> \* \qmlproperty enumeration
ToolBarLayout::heightMode</span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno">
153</span><span class="comment"> \* How to handle items that do not
match the toolbar's height.</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno">
154</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno">
155</span><span class="comment"> \* When toolbar items do not match the
height of the toolbar, there are</span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno">
156</span><span class="comment"> \* several ways we can deal with this.
This property sets the preferred way.</span>

</div>

<div class="line">

<span id="l00157"></span><span class="lineno">
157</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno">
158</span><span class="comment"> \* Available are:</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno">
159</span><span class="comment"> \* \list</span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno">
160</span><span class="comment"> \* \li AlwaysCenter Always center
items, allowing them to go outside the bounds of the layout if they are
larger</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno">
161</span><span class="comment"> \* \li AlwaysFill Always match the
height of the layout. Larger items will be reduced in height, smaller
items will be increased</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno">
162</span><span class="comment"> \* \li ConstrainIfLarger If the item is
larger than the toolbar, reduce its height. Otherwise center it in the
toolbar</span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno">
163</span><span class="comment"> \* \endlist</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno">
164</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno">
165</span><span class="comment"> \* The default is
HeightMode::ConstrainIfLarger .</span>

</div>

<div class="line">

<span id="l00166"></span><span class="lineno">
166</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno">
<a href="classToolBarLayout.html#a6c14e09cbaf356aad42e8a320f6d0404"
class="line">167</a></span> Q_PROPERTY(HeightMode
<a href="classToolBarLayout.html#a6c14e09cbaf356aad42e8a320f6d0404"
class="code hl_property">heightMode</a> READ
<a href="classToolBarLayout.html#a6c14e09cbaf356aad42e8a320f6d0404"
class="code hl_property">heightMode</a> WRITE setHeightMode NOTIFY
heightModeChanged FINAL)

</div>

<div class="line">

<span id="l00168"></span><span class="lineno">
168</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno">
169</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno">
170</span><span class="comment"> \* \qmlattachedproperty QtObject
ToolBarLayout::action</span>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno">
171</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno">
172</span><span class="comment"> \* The action this delegate was created
for.</span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno">
173</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span>public:

</div>

<div class="line">

<span id="l00176"></span><span class="lineno">
<a href="classToolBarLayout.html#accbfe706b2594e3584c7a035f0e38901"
class="line">176</a></span> using
<a href="classToolBarLayout.html#accbfe706b2594e3584c7a035f0e38901"
class="code hl_typedef">ActionsProperty</a> =
QQmlListProperty\<QObject\>;

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span> enum
HeightMode {

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span> AlwaysCenter,

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span> AlwaysFill,

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>
ConstrainIfLarger,

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span> };

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>
Q_ENUM(HeightMode)

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span>

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span>
<a href="classToolBarLayout.html"
class="code hl_class">ToolBarLayout</a>(QQuickItem \*parent =
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span>
<a href="classToolBarLayout.html"
class="code hl_class">~ToolBarLayout</a>()
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span>

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span>
<a href="classToolBarLayout.html#accbfe706b2594e3584c7a035f0e38901"
class="code hl_typedef">ActionsProperty</a> actionsProperty()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span>
<span class="keywordtype">void</span> addAction(QObject \*action);

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span>

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span>
<span class="keywordtype">void</span> removeAction(QObject \*action);

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span>

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>
<span class="keywordtype">void</span> clearActions();

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span> Q_SIGNAL
<span class="keywordtype">void</span> actionsChanged();

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span> QList\<QObject
\*\> <a href="classToolBarLayout.html#ad83c0f51f628f701c22ecac53c1fc1ff"
class="code hl_property">hiddenActions</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span> Q_SIGNAL
<span class="keywordtype">void</span> hiddenActionsChanged();

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span>

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span> QQmlComponent
\*<a href="classToolBarLayout.html#aadd6732b0ab0e816b3d6408649d7e4a5"
class="code hl_property">fullDelegate</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span>
<span class="keywordtype">void</span> setFullDelegate(QQmlComponent
\*newFullDelegate);

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span> Q_SIGNAL
<span class="keywordtype">void</span> fullDelegateChanged();

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span>

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span> QQmlComponent
\*<a href="classToolBarLayout.html#a017e5f636f2ecf50e89bb78c87976dbb"
class="code hl_property">iconDelegate</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span>
<span class="keywordtype">void</span> setIconDelegate(QQmlComponent
\*newIconDelegate);

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span> Q_SIGNAL
<span class="keywordtype">void</span> iconDelegateChanged();

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span>

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span> QQmlComponent
\*<a href="classToolBarLayout.html#aca4417dc4c3c5303b803dadba3d6a27d"
class="code hl_property">separatorDelegate</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span>
<span class="keywordtype">void</span> setSeparatorDelegate(QQmlComponent
\*newSeparatorDelegate);

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span> Q_SIGNAL
<span class="keywordtype">void</span> separatorDelegateChanged();

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span>

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span> QQmlComponent
\*<a href="classToolBarLayout.html#a249a4bd414e1ae174855a215ec7b1841"
class="code hl_property">moreButton</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span>
<span class="keywordtype">void</span> setMoreButton(QQmlComponent
\*newMoreButton);

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span> Q_SIGNAL
<span class="keywordtype">void</span> moreButtonChanged();

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span>

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span> qreal
<a href="classToolBarLayout.html#a875bf7e584bf2ce7d46d57ce43cc7461"
class="code hl_property">spacing</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span>
<span class="keywordtype">void</span> setSpacing(qreal newSpacing);

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span> Q_SIGNAL
<span class="keywordtype">void</span> spacingChanged();

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span>

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span> Qt::Alignment
<a href="classToolBarLayout.html#a13a06732c90f5c74c4a922aca39340cb"
class="code hl_property">alignment</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>
<span class="keywordtype">void</span> setAlignment(Qt::Alignment
newAlignment);

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span> Q_SIGNAL
<span class="keywordtype">void</span> alignmentChanged();

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span>

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span> qreal
<a href="classToolBarLayout.html#a84d7ea2b341f2345da79c3768e8308ac"
class="code hl_property">visibleWidth</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span> Q_SIGNAL
<span class="keywordtype">void</span> visibleWidthChanged();

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span> qreal
<a href="classToolBarLayout.html#a8ae66a78e4046673fc51c5e843482fee"
class="code hl_property">minimumWidth</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span> Q_SIGNAL
<span class="keywordtype">void</span> minimumWidthChanged();

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span>

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span>
Qt::LayoutDirection
<a href="classToolBarLayout.html#a64299cf6b2ea6dab0f0d64e25458c3b9"
class="code hl_property">layoutDirection</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span>
<span class="keywordtype">void</span>
setLayoutDirection(Qt::LayoutDirection &newLayoutDirection);

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span> Q_SIGNAL
<span class="keywordtype">void</span> layoutDirectionChanged();

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span>

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span> HeightMode
<a href="classToolBarLayout.html#a6c14e09cbaf356aad42e8a320f6d0404"
class="code hl_property">heightMode</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span>
<span class="keywordtype">void</span> setHeightMode(HeightMode
newHeightMode);

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span> Q_SIGNAL
<span class="keywordtype">void</span> heightModeChanged();

</div>

<div class="line">

<span id="l00237"></span><span class="lineno">
237</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00238"></span><span class="lineno">
238</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00239"></span><span class="lineno">
239</span><span class="comment"> \* \qmlmethod void
ToolBarLayout::relayout()</span>

</div>

<div class="line">

<span id="l00240"></span><span class="lineno">
240</span><span class="comment"> \* Queue a relayout of this
layout.</span>

</div>

<div class="line">

<span id="l00241"></span><span class="lineno">
241</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00242"></span><span class="lineno">
242</span><span class="comment"> \* \note The layouting happens during
the next scene graph polishing phase.</span>

</div>

<div class="line">

<span id="l00243"></span><span class="lineno">
243</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span> Q_SLOT
<span class="keywordtype">void</span>
<a href="classToolBarLayout.html#a0ec57ee016a319c78803205174136bb6"
class="code hl_function">relayout</a>();

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span>

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>
<span class="keyword">static</span> ToolBarLayoutAttached
\*qmlAttachedProperties(QObject
\*<span class="keywordtype">object</span>)

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span> {

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span>
<span class="keywordflow">return</span> <span class="keyword">new</span>
ToolBarLayoutAttached(<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span> }

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span>

</div>

<div class="line">

<span id="l00251"></span><span class="lineno">
251</span><span class="keyword">protected</span>:

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span>
<span class="keywordtype">void</span> componentComplete()
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span>
<span class="keywordtype">void</span>
geometryChange(<span class="keyword">const</span> QRectF &newGeometry,
<span class="keyword">const</span> QRectF &oldGeometry)
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span>
<span class="keywordtype">void</span> itemChange(QQuickItem::ItemChange
change, <span class="keyword">const</span> QQuickItem::ItemChangeData
&data) <span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span>
<span class="keywordtype">void</span> updatePolish()
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span>

</div>

<div class="line">

<span id="l00257"></span><span class="lineno">
257</span><span class="keyword">private</span>:

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span>
<span class="keyword">friend</span> <span class="keyword">class
</span>ToolBarLayoutPrivate;

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span>
<span class="keyword">const</span>
std::unique_ptr\<ToolBarLayoutPrivate\> d;

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span>};

</div>

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span>

</div>

<div class="line">

<span id="l00262"></span><span class="lineno">
262</span>QML_DECLARE_TYPEINFO(<a href="classToolBarLayout.html"
class="code hl_class">ToolBarLayout</a>, QML_HAS_ATTACHED_PROPERTIES)

</div>

<div class="line">

<span id="l00263"></span><span class="lineno"> 263</span>

</div>

<div class="line">

<span id="l00264"></span><span class="lineno">
264</span><span class="preprocessor">\#endif
</span><span class="comment">// TOOLBARLAYOUT_H</span>

</div>

<div id="aclassToolBarLayout_html" class="ttc">

<div class="ttname">

[ToolBarLayout](classToolBarLayout.html)

</div>

<div class="ttdoc">

An item that creates delegates for actions and lays them out in a row.

</div>

<div class="ttdef">

**Definition** [toolbarlayout.h:47](#l00046)

</div>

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

**Definition** [toolbarlayout.h:83](#l00083)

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

**Definition**
[toolbarlayout.cpp:337](toolbarlayout_8cpp_source.html#l00337)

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

**Definition** [toolbarlayout.h:120](#l00120)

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

**Definition** [toolbarlayout.h:103](#l00103)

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

**Definition** [toolbarlayout.h:150](#l00150)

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

**Definition** [toolbarlayout.h:167](#l00167)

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

**Definition** [toolbarlayout.h:126](#l00126)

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

**Definition** [toolbarlayout.h:109](#l00109)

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

**Definition** [toolbarlayout.h:134](#l00134)

</div>

</div>

<div id="aclassToolBarLayout_html_a93d1f0f34e96019d9ebdad3bf67534bb"
class="ttc">

<div class="ttname">

[ToolBarLayout::actions](classToolBarLayout.html#a93d1f0f34e96019d9ebdad3bf67534bb)

</div>

<div class="ttdeci">

QML_ELEMENTQQmlListProperty\< QObject \> actions

</div>

<div class="ttdef">

**Definition** [toolbarlayout.h:56](#l00056)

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

**Definition** [toolbarlayout.h:75](#l00075)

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

**Definition** [toolbarlayout.h:93](#l00093)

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

**Definition** [toolbarlayout.h:176](#l00176)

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

**Definition** [toolbarlayout.h:62](#l00062)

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
