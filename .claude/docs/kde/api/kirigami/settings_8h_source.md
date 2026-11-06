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

settings.h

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2016 Marco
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

<span id="l00006"></span><span class="lineno">
6</span><span class="preprocessor">\#ifndef SETTINGS_H</span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno">
7</span><span class="preprocessor">\#define SETTINGS_H</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include \<QObject\></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QVariant\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include
\<qqmlregistration.h\></span>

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

<span id="l00018"></span><span class="lineno">
18</span>{<span class="comment"></span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \* \qmlsingletontype Settings</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> \* \inqmlmodule
org.kde.kirigami.platform</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> \* \brief Provides global kirigami
settings about</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \* the current device setup under the
singleton "Settings".</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00026" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00026"></span><span class="lineno">
<a href="classKirigami_1_1Platform_1_1Settings.html" class="line">26</a></span><span class="keyword">class
</span>KIRIGAMIPLATFORM_EXPORT Settings :
<span class="keyword">public</span> QObject

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>{

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> Q_OBJECT

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span> QML_ELEMENT

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> QML_SINGLETON

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> \* \qmlproperty bool
Settings::tabletModeAvailable</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> \* This property holds whether the
system can dynamically enter and exit tablet mode</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> \* (or the device is actually a
tablet).</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> \* This is the case for foldable
convertibles and transformable laptops that support</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> \* keyboard detachment.</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1Settings.html#a602b0c84ee08c0a4fa93239a86c340a7"
class="line">40</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1Settings.html#a602b0c84ee08c0a4fa93239a86c340a7"
class="code hl_property">tabletModeAvailable</a> READ
isTabletModeAvailable NOTIFY tabletModeAvailableChanged FINAL)

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> \* \qmlproperty bool
Settings::isMobile</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> \* This property holds whether the
application is running on a small mobile device</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> \* such as a mobile phone. This is used
when we want to do specific adaptations to</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> \* the UI for small screen form factors,
such as having bigger touch areas.</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1Settings.html#abae81b4f287d9a96a44e1953f9833596"
class="line">49</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1Settings.html#abae81b4f287d9a96a44e1953f9833596"
class="code hl_property">isMobile</a> READ <a
href="classKirigami_1_1Platform_1_1Settings.html#abae81b4f287d9a96a44e1953f9833596"
class="code hl_property">isMobile</a> NOTIFY isMobileChanged FINAL)

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> \* \qmlproperty bool
Settings::tabletMode</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \* This property holds whether the
application is running on a device that is</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> \* behaving like a tablet.</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> \* \note This doesn't mean exactly a
tablet form factor, but</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> \* that the preferred input mode for the
device is the touch screen</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> \* and that pointer and keyboard are
either secondary or not available.</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1Settings.html#ad0e5d3914e8a36983e44a3bd35a9528f"
class="line">61</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1Settings.html#ad0e5d3914e8a36983e44a3bd35a9528f"
class="code hl_property">tabletMode</a> READ <a
href="classKirigami_1_1Platform_1_1Settings.html#ad0e5d3914e8a36983e44a3bd35a9528f"
class="code hl_property">tabletMode</a> NOTIFY tabletModeChanged FINAL)

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> \* \qmlproperty bool
Settings::hasPlatformMenuBar</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> \* This property holds whether the
system has a platform menu bar; e.g. a user is</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> \* on macOS or has a global menu on KDE
Plasma.</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> \* \warning Android has a platform menu
bar; which may not be what you expected.</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1Settings.html#a0bc84370a84aa08044dca2cf3ea77750"
class="line">71</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1Settings.html#a0bc84370a84aa08044dca2cf3ea77750"
class="code hl_property">hasPlatformMenuBar</a> READ <a
href="classKirigami_1_1Platform_1_1Settings.html#a0bc84370a84aa08044dca2cf3ea77750"
class="code hl_property">hasPlatformMenuBar</a> CONSTANT FINAL)

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> \* \qmlproperty bool
Settings::hasTransientTouchInput</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> \* This property holds whether the user
in this moment is interacting with the app</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> \* with the touch screen.</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1Settings.html#a2a909d7c57e97d3062264a4929f9284e"
class="line">79</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1Settings.html#a2a909d7c57e97d3062264a4929f9284e"
class="code hl_property">hasTransientTouchInput</a> READ <a
href="classKirigami_1_1Platform_1_1Settings.html#a2a909d7c57e97d3062264a4929f9284e"
class="code hl_property">hasTransientTouchInput</a> NOTIFY
hasTransientTouchInputChanged FINAL)

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> \* \qmlproperty string
Settings::style</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> \* This property holds the name of the
QtQuickControls2 style the application is using,</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> \* for instance org.kde.desktop, Plasma,
Material, Universal etc</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1Settings.html#a4e4259415425a181236b120325378a0e"
class="line">87</a></span> Q_PROPERTY(QString <a
href="classKirigami_1_1Platform_1_1Settings.html#a4e4259415425a181236b120325378a0e"
class="code hl_property">style</a> READ <a
href="classKirigami_1_1Platform_1_1Settings.html#a4e4259415425a181236b120325378a0e"
class="code hl_property">style</a> CONSTANT FINAL)

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>
<span class="comment">// TODO: make this adapt without file
watchers?</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> \* \qmlproperty int
Settings::mouseWheelScrollLines</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> \* This property holds the number of
lines of text the mouse wheel should scroll.</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1Settings.html#a1a232b4fd19e7da0d933fccd585514cc"
class="line">95</a></span>
Q_PROPERTY(<span class="keywordtype">int</span> <a
href="classKirigami_1_1Platform_1_1Settings.html#a1a232b4fd19e7da0d933fccd585514cc"
class="code hl_property">mouseWheelScrollLines</a> READ <a
href="classKirigami_1_1Platform_1_1Settings.html#a1a232b4fd19e7da0d933fccd585514cc"
class="code hl_property">mouseWheelScrollLines</a> CONSTANT FINAL)

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"> \* \qmlproperty bool
Settings::smoothScroll</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> \* This property holds whether to
display animated transitions when scrolling with a</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> \* mouse wheel or the keyboard.</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1Settings.html#a34557cf74c6f8e8272a3eacb9052e4c7"
class="line">103</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1Settings.html#a34557cf74c6f8e8272a3eacb9052e4c7"
class="code hl_property">smoothScroll</a> READ <a
href="classKirigami_1_1Platform_1_1Settings.html#a34557cf74c6f8e8272a3eacb9052e4c7"
class="code hl_property">smoothScroll</a> NOTIFY smoothScrollChanged
FINAL)

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"> \* \qmlproperty list\<string\>
Settings::information</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> \* This property holds the runtime
information about the libraries in use.</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"> \* \since 5.52</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1Settings.html#aa388864b94017c3620701e7bfca2933b"
class="line">112</a></span> Q_PROPERTY(QStringList <a
href="classKirigami_1_1Platform_1_1Settings.html#aa388864b94017c3620701e7bfca2933b"
class="code hl_property">information</a> READ <a
href="classKirigami_1_1Platform_1_1Settings.html#aa388864b94017c3620701e7bfca2933b"
class="code hl_property">information</a> CONSTANT FINAL)

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"> \* \qmlproperty var
Settings::applicationWindowIcon</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"> \* This property holds the name of the
application window icon.</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"> \* \sa
QGuiApplication::windowIcon()</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"> \* \since 5.62</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1Settings.html#a7b47cb879ff6ae14310adfdca9ebd664"
class="line">121</a></span> Q_PROPERTY(QVariant <a
href="classKirigami_1_1Platform_1_1Settings.html#a7b47cb879ff6ae14310adfdca9ebd664"
class="code hl_property">applicationWindowIcon</a> READ <a
href="classKirigami_1_1Platform_1_1Settings.html#a7b47cb879ff6ae14310adfdca9ebd664"
class="code hl_property">applicationWindowIcon</a> CONSTANT FINAL)

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>public:

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>
Settings(QObject \*parent = <span class="keywordtype">nullptr</span>);

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span> ~Settings()
override;

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>
<span class="keywordtype">void</span>
setTabletModeAvailable(<span class="keywordtype">bool</span> mobile);

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
<span class="keywordtype">bool</span> isTabletModeAvailable() const;

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>
<span class="keywordtype">void</span>
setIsMobile(<span class="keywordtype">bool</span> mobile);

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>
<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1Settings.html#abae81b4f287d9a96a44e1953f9833596"
class="code hl_property">isMobile</a>() const;

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>
<span class="keywordtype">void</span>
setTabletMode(<span class="keywordtype">bool</span> tablet);

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>
<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1Settings.html#ad0e5d3914e8a36983e44a3bd35a9528f"
class="code hl_property">tabletMode</a>() const;

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>
<span class="keywordtype">void</span>
setTransientTouchInput(<span class="keywordtype">bool</span> touch);

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>
<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1Settings.html#a2a909d7c57e97d3062264a4929f9284e"
class="code hl_property">hasTransientTouchInput</a>() const;

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>
<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1Settings.html#a0bc84370a84aa08044dca2cf3ea77750"
class="code hl_property">hasPlatformMenuBar</a>() const;

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span> QString <a
href="classKirigami_1_1Platform_1_1Settings.html#a4e4259415425a181236b120325378a0e"
class="code hl_property">style</a>() const;

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>
<span class="keywordtype">void</span> setStyle(const QString &<a
href="classKirigami_1_1Platform_1_1Settings.html#a4e4259415425a181236b120325378a0e"
class="code hl_property">style</a>);

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>
<span class="keywordtype">int</span> <a
href="classKirigami_1_1Platform_1_1Settings.html#a1a232b4fd19e7da0d933fccd585514cc"
class="code hl_property">mouseWheelScrollLines</a>() const;

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>
<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1Settings.html#a34557cf74c6f8e8272a3eacb9052e4c7"
class="code hl_property">smoothScroll</a>() const;

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span> QStringList <a
href="classKirigami_1_1Platform_1_1Settings.html#aa388864b94017c3620701e7bfca2933b"
class="code hl_property">information</a>() const;

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span> QVariant <a
href="classKirigami_1_1Platform_1_1Settings.html#a7b47cb879ff6ae14310adfdca9ebd664"
class="code hl_property">applicationWindowIcon</a>() const;

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>protected:

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>
<span class="keywordtype">bool</span> eventFilter(QObject \*watched,
QEvent \*event) override;

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>Q_SIGNALS:

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>
<span class="keywordtype">void</span> tabletModeAvailableChanged();

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>
<span class="keywordtype">void</span> tabletModeChanged();

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>
<span class="keywordtype">void</span> isMobileChanged();

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>
<span class="keywordtype">void</span> hasTransientTouchInputChanged();

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>
<span class="keywordtype">void</span> smoothScrollChanged();

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span>private:

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span> QString
m_style;

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span>
<span class="keywordtype">int</span> m_scrollLines = 0;

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span>
<span class="keywordtype">bool</span> m_smoothScroll : 1;

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>
<span class="keywordtype">bool</span> m_tabletModeAvailable : 1;

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>
<span class="keywordtype">bool</span> m_mobile : 1;

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>
<span class="keywordtype">bool</span> m_tabletMode : 1;

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>
<span class="keywordtype">bool</span> m_hasTouchScreen : 1;

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>
<span class="keywordtype">bool</span> m_hasTransientTouchInput : 1;

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>
<span class="keywordtype">bool</span> m_hasPlatformMenuBar : 1;

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span>};

</div>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>}

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span>}

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno">
177</span><span class="preprocessor">\#endif</span>

</div>

<div id="aclassKirigami_1_1Platform_1_1Settings_html_a0bc84370a84aa08044dca2cf3ea77750"
class="ttc">

<div class="ttname">

[Kirigami::Platform::Settings::hasPlatformMenuBar](classKirigami_1_1Platform_1_1Settings.html#a0bc84370a84aa08044dca2cf3ea77750)

</div>

<div class="ttdeci">

bool hasPlatformMenuBar

</div>

<div class="ttdef">

**Definition** [settings.h:71](#l00071)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1Settings_html_a1a232b4fd19e7da0d933fccd585514cc"
class="ttc">

<div class="ttname">

[Kirigami::Platform::Settings::mouseWheelScrollLines](classKirigami_1_1Platform_1_1Settings.html#a1a232b4fd19e7da0d933fccd585514cc)

</div>

<div class="ttdeci">

int mouseWheelScrollLines

</div>

<div class="ttdef">

**Definition** [settings.h:95](#l00095)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1Settings_html_a2a909d7c57e97d3062264a4929f9284e"
class="ttc">

<div class="ttname">

[Kirigami::Platform::Settings::hasTransientTouchInput](classKirigami_1_1Platform_1_1Settings.html#a2a909d7c57e97d3062264a4929f9284e)

</div>

<div class="ttdeci">

bool hasTransientTouchInput

</div>

<div class="ttdef">

**Definition** [settings.h:79](#l00079)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1Settings_html_a34557cf74c6f8e8272a3eacb9052e4c7"
class="ttc">

<div class="ttname">

[Kirigami::Platform::Settings::smoothScroll](classKirigami_1_1Platform_1_1Settings.html#a34557cf74c6f8e8272a3eacb9052e4c7)

</div>

<div class="ttdeci">

bool smoothScroll

</div>

<div class="ttdef">

**Definition** [settings.h:103](#l00103)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1Settings_html_a4e4259415425a181236b120325378a0e"
class="ttc">

<div class="ttname">

[Kirigami::Platform::Settings::style](classKirigami_1_1Platform_1_1Settings.html#a4e4259415425a181236b120325378a0e)

</div>

<div class="ttdeci">

QString style

</div>

<div class="ttdef">

**Definition** [settings.h:87](#l00087)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1Settings_html_a602b0c84ee08c0a4fa93239a86c340a7"
class="ttc">

<div class="ttname">

[Kirigami::Platform::Settings::tabletModeAvailable](classKirigami_1_1Platform_1_1Settings.html#a602b0c84ee08c0a4fa93239a86c340a7)

</div>

<div class="ttdeci">

QML_SINGLETONbool tabletModeAvailable

</div>

<div class="ttdef">

**Definition** [settings.h:40](#l00040)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1Settings_html_a7b47cb879ff6ae14310adfdca9ebd664"
class="ttc">

<div class="ttname">

[Kirigami::Platform::Settings::applicationWindowIcon](classKirigami_1_1Platform_1_1Settings.html#a7b47cb879ff6ae14310adfdca9ebd664)

</div>

<div class="ttdeci">

QVariant applicationWindowIcon

</div>

<div class="ttdef">

**Definition** [settings.h:121](#l00121)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1Settings_html_aa388864b94017c3620701e7bfca2933b"
class="ttc">

<div class="ttname">

[Kirigami::Platform::Settings::information](classKirigami_1_1Platform_1_1Settings.html#aa388864b94017c3620701e7bfca2933b)

</div>

<div class="ttdeci">

QStringList information

</div>

<div class="ttdef">

**Definition** [settings.h:112](#l00112)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1Settings_html_abae81b4f287d9a96a44e1953f9833596"
class="ttc">

<div class="ttname">

[Kirigami::Platform::Settings::isMobile](classKirigami_1_1Platform_1_1Settings.html#abae81b4f287d9a96a44e1953f9833596)

</div>

<div class="ttdeci">

bool isMobile

</div>

<div class="ttdef">

**Definition** [settings.h:49](#l00049)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1Settings_html_ad0e5d3914e8a36983e44a3bd35a9528f"
class="ttc">

<div class="ttname">

[Kirigami::Platform::Settings::tabletMode](classKirigami_1_1Platform_1_1Settings.html#ad0e5d3914e8a36983e44a3bd35a9528f)

</div>

<div class="ttdeci">

bool tabletMode

</div>

<div class="ttdef">

**Definition** [settings.h:61](#l00061)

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
