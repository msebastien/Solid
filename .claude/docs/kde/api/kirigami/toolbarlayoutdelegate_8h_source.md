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

toolbarlayoutdelegate.h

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
7</span><span class="preprocessor">\#ifndef
TOOLBARLAYOUTDELEGATE_H</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#define
TOOLBARLAYOUTDELEGATE_H</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include "displayhint.h"</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<QQmlIncubator\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include \<QQuickItem\></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="keyword">class
</span><a href="classToolBarLayout.html"
class="code hl_class">ToolBarLayout</a>;

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \* A helper subclass of QQmlIncubator
that allows us to do some things more</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \* easily.</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="keyword">class </span>ToolBarDelegateIncubator :
<span class="keyword">public</span> QQmlIncubator

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>{

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>
ToolBarDelegateIncubator(QQmlComponent \*component, QQmlContext
\*context);

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>
<span class="keywordtype">void</span>
setStateCallback(std::function\<<span class="keywordtype">void</span>(QQuickItem
\*)\> callback);

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>
<span class="keywordtype">void</span>
setCompletedCallback(std::function\<<span class="keywordtype">void</span>(ToolBarDelegateIncubator
\*)\> callback);

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>
<span class="keywordtype">void</span> create();

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>
<span class="keywordtype">bool</span> isFinished();

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="keyword">private</span>:

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>
<span class="keywordtype">void</span> setInitialState(QObject
\*<span class="keywordtype">object</span>)
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>
<span class="keywordtype">void</span>
statusChanged(QQmlIncubator::Status status)
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> QQmlComponent
\*m_component;

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> QQmlContext
\*m_context;

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
std::function\<void(QQuickItem \*)\> m_stateCallback;

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>
std::function\<void(ToolBarDelegateIncubator \*)\> m_completedCallback;

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>
<span class="keywordtype">bool</span> m_finished =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>};

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment">/\*</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> \* A helper class to encapsulate some of
the delegate functionality used by</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> \* ToolBarLayout. Primarily, this hides
some of the difference that delegates</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> \* are two items instead of one.</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="keyword">class </span>ToolBarLayoutDelegate :
<span class="keyword">public</span> QObject

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>{

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span> Q_OBJECT

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
ToolBarLayoutDelegate(ToolBarLayout \*parent);

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>
~ToolBarLayoutDelegate() <span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span> QObject
\*action() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>
<span class="keywordtype">void</span> setAction(QObject \*action);

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
<span class="keywordtype">void</span> createItems(QQmlComponent
\*fullComponent, QQmlComponent \*iconComponent,
std::function\<<span class="keywordtype">void</span>(QQuickItem \*)\>
callback);

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
<span class="keywordtype">bool</span> isReady()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>
<span class="keywordtype">bool</span> isActionVisible()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>
<span class="keywordtype">bool</span> isHidden()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>
<span class="keywordtype">bool</span> isIconOnly()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>
<span class="keywordtype">bool</span> isKeepVisible()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>
<span class="keywordtype">bool</span> isVisible()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
<span class="keywordtype">void</span> hide();

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>
<span class="keywordtype">void</span> showIcon();

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>
<span class="keywordtype">void</span> showFull();

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>
<span class="keywordtype">void</span> show();

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>
<span class="keywordtype">void</span> forceCompletion();

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>
<span class="keywordtype">void</span> setPosition(qreal x, qreal y);

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>
<span class="keywordtype">void</span> setHeight(qreal height);

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>
<span class="keywordtype">void</span> resetHeight();

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> qreal width()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> qreal height()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> qreal
implicitWidth() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> qreal
implicitHeight() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> qreal
maxHeight() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span> qreal
iconWidth() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span> qreal
fullWidth() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="keyword">private</span>:

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> Q_SLOT
<span class="keywordtype">void</span> actionVisibleChanged();

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> Q_SLOT
<span class="keywordtype">void</span> displayHintChanged();

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
<span class="keyword">inline</span>
<span class="keywordtype">void</span> ensureItemVisibility()

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span> {

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>
<span class="keywordflow">if</span> (m_full) {

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>
m_full-\>setVisible(m_fullVisible);

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> }

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>
<span class="keywordflow">if</span> (m_icon) {

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>
m_icon-\>setVisible(m_iconVisible);

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span> }

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> }

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>
<span class="keywordtype">void</span> cleanupIncubators();

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>
<span class="keywordtype">void</span> triggerRelayout();

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span> ToolBarLayout
\*m_parent = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> QObject
\*m_action = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span> QQuickItem
\*m_full = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span> QQuickItem
\*m_icon = <span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
ToolBarDelegateIncubator \*m_fullIncubator =
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
ToolBarDelegateIncubator \*m_iconIncubator =
<span class="keyword">nullptr</span>;

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
DisplayHint::DisplayHints m_displayHint = DisplayHint::NoPreference;

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
<span class="keywordtype">bool</span> m_ready =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
<span class="keywordtype">bool</span> m_actionVisible =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>
<span class="keywordtype">bool</span> m_fullVisible =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>
<span class="keywordtype">bool</span> m_iconVisible =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>};

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="preprocessor">\#endif
</span><span class="comment">// TOOLBARLAYOUTDELEGATE_H</span>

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
