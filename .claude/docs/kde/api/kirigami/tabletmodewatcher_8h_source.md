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

tabletmodewatcher.h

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
7</span><span class="preprocessor">\#ifndef
KIRIGAMI_TABLETMODEWATCHER_H</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#define
KIRIGAMI_TABLETMODEWATCHER_H</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QEvent\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<QObject\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="preprocessor">\#include
"kirigamiplatform_export.h"</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="keyword">namespace </span>Kirigami

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>{

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="keyword">namespace </span>Platform

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>{

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="keyword">class </span>TabletModeWatcherPrivate;

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \* \class
Kirigami::Platform::TabletModeChangedEvent</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> \* \inmodule KirigamiPlatform</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \* \inheaderfile
Kirigami/Platform/TabletModeWatcher</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> \* \brief Event sent by
TabletModeWatcher when the tablet mode changes.</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> \* \sa TabletModeWatcher</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00030" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00030"></span><span class="lineno">
<a href="classKirigami_1_1Platform_1_1TabletModeChangedEvent.html"
class="line">30</a></span><span class="keyword">class
</span>KIRIGAMIPLATFORM_EXPORT TabletModeChangedEvent :
<span class="keyword">public</span> QEvent

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>{

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>
TabletModeChangedEvent(<span class="keywordtype">bool</span> tablet)

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> :
QEvent(TabletModeChangedEvent::type)

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> ,
tabletMode(tablet)

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> {

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> }

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>
<span class="keywordtype">bool</span> tabletMode =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
<span class="keyword">inline</span> <span class="keyword">static</span>
QEvent::Type type = QEvent::None;

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>};

</div>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> \* \class
Kirigami::Platform::TabletModeWatcher</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> \* \inmodule KirigamiPlatform</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> \* \inheaderfile
Kirigami/Platform/TabletModeWatcher</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> \* \brief This class reports on the
status of certain transformable</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> \* devices which can be both tablets and
laptops at the same time,</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> \* with a detachable keyboard.</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> \* It reports whether the device
supports a tablet mode and if</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \* the device is currently in such mode
or not, emitting a signal</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> \* when the user switches.</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00057" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00057"></span><span class="lineno">
<a href="classKirigami_1_1Platform_1_1TabletModeWatcher.html"
class="line">57</a></span><span class="keyword">class
</span>KIRIGAMIPLATFORM_EXPORT TabletModeWatcher :
<span class="keyword">public</span> QObject

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>{

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> Q_OBJECT

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> \* \property
Kirigami::Platform::TabletModeWatcher::tabletModeAvailable</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> \* \c true if the device supports a
tablet mode and has a switch</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> \* to report when the device has been
transformed.</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> \* For debug purposes, if either the
environment variable QT_QUICK_CONTROLS_MOBILE</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> \* or KDE_KIRIGAMI_TABLET_MODE are set
to true, tabletModeAvailable will be true</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1TabletModeWatcher.html#adbd6583d119afb4bb19fee4ca65888b9"
class="line">70</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1TabletModeWatcher.html#adbd6583d119afb4bb19fee4ca65888b9"
class="code hl_property">tabletModeAvailable</a> READ
isTabletModeAvailable NOTIFY tabletModeAvailableChanged FINAL)

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \* \property
Kirigami::Platform::TabletModeWatcher::tabletMode</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> \* \c true if the machine is now in
tablet mode, such as the</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> \* laptop keyboard flipped away or
detached.</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"> \* Note that this doesn't mean exactly a
tablet form factor, but</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"> \* that the preferred input mode for the
device is the touch screen</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> \* and that pointer and keyboard are
either secondary or not available.</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> \* For debug purposes, if either the
environment variable QT_QUICK_CONTROLS_MOBILE</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> \* or KDE_KIRIGAMI_TABLET_MODE are set
to true, tabletMode will be true</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1TabletModeWatcher.html#a8f4ef71c91e2d0fd5c75e7894bac4145"
class="line">85</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1TabletModeWatcher.html#a8f4ef71c91e2d0fd5c75e7894bac4145"
class="code hl_property">tabletMode</a> READ isTabletMode NOTIFY
tabletModeChanged FINAL)

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>public:

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
~TabletModeWatcher() override;

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span> static
TabletModeWatcher \*self();

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>
<span class="keywordtype">bool</span> isTabletModeAvailable() const;

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>
<span class="keywordtype">bool</span> isTabletMode() const;

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"> \* Register an arbitrary QObject to send
events from this.</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"> \* At the moment only one event will be
sent: TabletModeChangedEvent</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>
<span class="keywordtype">void</span> <a
href="classKirigami_1_1Platform_1_1TabletModeWatcher.html#a3698be3816b1cdb8406eb094a163bb1f"
class="code hl_function">addWatcher</a>(QObject \*watcher);

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> \* Unsubscribe watcher from receiving
events from TabletModeWatcher.</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>
<span class="keywordtype">void</span> <a
href="classKirigami_1_1Platform_1_1TabletModeWatcher.html#a55be4aa7160cbca22a4851e2060cef11"
class="code hl_function">removeWatcher</a>(QObject \*watcher);

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>Q_SIGNALS:

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
<span class="keywordtype">void</span>
tabletModeAvailableChanged(<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1TabletModeWatcher.html#adbd6583d119afb4bb19fee4ca65888b9"
class="code hl_property">tabletModeAvailable</a>);

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
<span class="keywordtype">void</span>
tabletModeChanged(<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1TabletModeWatcher.html#a8f4ef71c91e2d0fd5c75e7894bac4145"
class="code hl_property">tabletMode</a>);

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>private:

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>
KIRIGAMIPLATFORM_NO_EXPORT explicit TabletModeWatcher(QObject \*parent =
<span class="keywordtype">nullptr</span>);

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>
TabletModeWatcherPrivate \*d;

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span> friend class
TabletModeWatcherSingleton;

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>};

</div>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>}

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>}

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="preprocessor">\#endif
</span><span class="comment">// KIRIGAMI_TABLETMODEWATCHER</span>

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

**Definition**
[tabletmodewatcher.cpp:151](tabletmodewatcher_8cpp_source.html#l00151)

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

**Definition**
[tabletmodewatcher.cpp:156](tabletmodewatcher_8cpp_source.html#l00156)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1TabletModeWatcher_html_a8f4ef71c91e2d0fd5c75e7894bac4145"
class="ttc">

<div class="ttname">

[Kirigami::Platform::TabletModeWatcher::tabletMode](classKirigami_1_1Platform_1_1TabletModeWatcher.html#a8f4ef71c91e2d0fd5c75e7894bac4145)

</div>

<div class="ttdeci">

bool tabletMode

</div>

<div class="ttdef">

**Definition** [tabletmodewatcher.h:85](#l00085)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1TabletModeWatcher_html_adbd6583d119afb4bb19fee4ca65888b9"
class="ttc">

<div class="ttname">

[Kirigami::Platform::TabletModeWatcher::tabletModeAvailable](classKirigami_1_1Platform_1_1TabletModeWatcher.html#adbd6583d119afb4bb19fee4ca65888b9)

</div>

<div class="ttdeci">

bool tabletModeAvailable

</div>

<div class="ttdef">

**Definition** [tabletmodewatcher.h:70](#l00070)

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
