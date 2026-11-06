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

inputmethod.h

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2021 Arjen
Hiemstra \<ahiemstra@heimr.nl\></span>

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
7</span><span class="preprocessor">\#ifndef INPUTMETHOD_H</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#define INPUTMETHOD_H</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<memory\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include \<QObject\></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="preprocessor">\#include
\<qqmlregistration.h\></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="preprocessor">\#include
"kirigamiplatform_export.h"</span>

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

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> \* \qmlsingletontype InputMethod</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \* \inqmlmodule
org.kde.kirigami.platform</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> \* \brief This exposes information about
the current used input method.</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00028" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00028"></span><span class="lineno">
<a href="classKirigami_1_1Platform_1_1InputMethod.html"
class="line">28</a></span><span class="keyword">class
</span>KIRIGAMIPLATFORM_EXPORT InputMethod :
<span class="keyword">public</span> QObject

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>{

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> Q_OBJECT

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> QML_ELEMENT

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> QML_SINGLETON

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>
InputMethod(QObject \*parent = <span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> ~InputMethod()
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> \* \qmlproperty bool
InputMethod::available</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> \* \readonly</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> \* Is an input method available?</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> \* This will be true if there is an
input method available. When it is</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> \* false it means there's no special
input method configured and input</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> \* happens directly through keyboard
events.</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1InputMethod.html#a27318b6f6fcc0cb6305e1c409ceb5e67"
class="line">49</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1InputMethod.html#a27318b6f6fcc0cb6305e1c409ceb5e67"
class="code hl_property">available</a> READ <a
href="classKirigami_1_1Platform_1_1InputMethod.html#a27318b6f6fcc0cb6305e1c409ceb5e67"
class="code hl_property">available</a> NOTIFY availableChanged FINAL)

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1InputMethod.html#a27318b6f6fcc0cb6305e1c409ceb5e67"
class="code hl_property">available</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> Q_SIGNAL
<span class="keywordtype">void</span> availableChanged();

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \* \qmlproperty bool
InputMethod::enabled</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> \* \readonly</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> \* Is the current input method
enabled?</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> \* If this is false, that means the
input method is available but not in use.</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1InputMethod.html#a22de81eea8b264c1e6d02a8aa8dbeaf8"
class="line">62</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1InputMethod.html#a22de81eea8b264c1e6d02a8aa8dbeaf8"
class="code hl_property">enabled</a> READ <a
href="classKirigami_1_1Platform_1_1InputMethod.html#a22de81eea8b264c1e6d02a8aa8dbeaf8"
class="code hl_property">enabled</a> NOTIFY enabledChanged FINAL)

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>
<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1InputMethod.html#a22de81eea8b264c1e6d02a8aa8dbeaf8"
class="code hl_property">enabled</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span> Q_SIGNAL
<span class="keywordtype">void</span> enabledChanged();

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> \* \qmlproperty bool
InputMethod::active</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> \* \readonly</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> \* Is the current input method
active?</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \* What active means depends on the type
of input method. In case of a</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> \* virtual keyboard for example, it
would mean the virtual keyboard is</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> \* visible.</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1InputMethod.html#ac9ad91a34cda7ef3073c273e6f41f911"
class="line">77</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1InputMethod.html#ac9ad91a34cda7ef3073c273e6f41f911"
class="code hl_property">active</a> READ <a
href="classKirigami_1_1Platform_1_1InputMethod.html#ac9ad91a34cda7ef3073c273e6f41f911"
class="code hl_property">active</a> NOTIFY activeChanged FINAL)

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>
<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1InputMethod.html#ac9ad91a34cda7ef3073c273e6f41f911"
class="code hl_property">active</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> Q_SIGNAL
<span class="keywordtype">void</span> activeChanged();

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
82</span><span class="comment"> \* \qmlproperty bool
InputMethod::visible</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> \* \readonly</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"> \* Is the current input method
visible?</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> \* For some input methods this will
match active however for others this</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"> \* may differ.</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1InputMethod.html#aad9c0ce3c7e1bae2077fa1f8c709ab9b"
class="line">91</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1InputMethod.html#aad9c0ce3c7e1bae2077fa1f8c709ab9b"
class="code hl_property">visible</a> READ <a
href="classKirigami_1_1Platform_1_1InputMethod.html#aad9c0ce3c7e1bae2077fa1f8c709ab9b"
class="code hl_property">visible</a> NOTIFY visibleChanged FINAL)

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>
<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1InputMethod.html#aad9c0ce3c7e1bae2077fa1f8c709ab9b"
class="code hl_property">visible</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span> Q_SIGNAL
<span class="keywordtype">void</span> visibleChanged();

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
96</span><span class="comment"> \* \qmlproperty bool
InputMethod::willShowOnActive</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"> \* \readonly</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> \* Will the input method be shown when
a text input field gains focus?</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> \* This is intended to be used to
decide whether to give an input field</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"> \* default focus. For certain input
methods, like virtual keyboards, it may</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"> \* not be desirable to show it by
default. For example, having a search</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="comment"> \* field focused on application startup
may cause the virtual keyboard to</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"> \* show, greatly reducing the available
application space.</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> <a
href="classKirigami_1_1Platform_1_1InputMethod.html#aeeeb32f2cdcf57cd94b1a6d891aa0536"
class="line">108</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1InputMethod.html#aeeeb32f2cdcf57cd94b1a6d891aa0536"
class="code hl_property">willShowOnActive</a> READ <a
href="classKirigami_1_1Platform_1_1InputMethod.html#aeeeb32f2cdcf57cd94b1a6d891aa0536"
class="code hl_property">willShowOnActive</a> NOTIFY
willShowOnActiveChanged FINAL)

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
<span class="keywordtype">bool</span> <a
href="classKirigami_1_1Platform_1_1InputMethod.html#aeeeb32f2cdcf57cd94b1a6d891aa0536"
class="code hl_property">willShowOnActive</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span> Q_SIGNAL
<span class="keywordtype">void</span> willShowOnActiveChanged();

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="keyword">private</span>:

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
<span class="keyword">class </span>Private;

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
<span class="keyword">const</span> std::unique_ptr\<Private\> d;

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>};

</div>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span>}

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span>}

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="preprocessor">\#endif
</span><span class="comment">// INPUTMETHOD_H</span>

</div>

<div id="aclassKirigami_1_1Platform_1_1InputMethod_html_a22de81eea8b264c1e6d02a8aa8dbeaf8"
class="ttc">

<div class="ttname">

[Kirigami::Platform::InputMethod::enabled](classKirigami_1_1Platform_1_1InputMethod.html#a22de81eea8b264c1e6d02a8aa8dbeaf8)

</div>

<div class="ttdeci">

bool enabled

</div>

<div class="ttdef">

**Definition** [inputmethod.h:62](#l00062)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1InputMethod_html_a27318b6f6fcc0cb6305e1c409ceb5e67"
class="ttc">

<div class="ttname">

[Kirigami::Platform::InputMethod::available](classKirigami_1_1Platform_1_1InputMethod.html#a27318b6f6fcc0cb6305e1c409ceb5e67)

</div>

<div class="ttdeci">

bool available

</div>

<div class="ttdef">

**Definition** [inputmethod.h:49](#l00049)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1InputMethod_html_aad9c0ce3c7e1bae2077fa1f8c709ab9b"
class="ttc">

<div class="ttname">

[Kirigami::Platform::InputMethod::visible](classKirigami_1_1Platform_1_1InputMethod.html#aad9c0ce3c7e1bae2077fa1f8c709ab9b)

</div>

<div class="ttdeci">

bool visible

</div>

<div class="ttdef">

**Definition** [inputmethod.h:91](#l00091)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1InputMethod_html_ac9ad91a34cda7ef3073c273e6f41f911"
class="ttc">

<div class="ttname">

[Kirigami::Platform::InputMethod::active](classKirigami_1_1Platform_1_1InputMethod.html#ac9ad91a34cda7ef3073c273e6f41f911)

</div>

<div class="ttdeci">

bool active

</div>

<div class="ttdef">

**Definition** [inputmethod.h:77](#l00077)

</div>

</div>

<div id="aclassKirigami_1_1Platform_1_1InputMethod_html_aeeeb32f2cdcf57cd94b1a6d891aa0536"
class="ttc">

<div class="ttname">

[Kirigami::Platform::InputMethod::willShowOnActive](classKirigami_1_1Platform_1_1InputMethod.html#aeeeb32f2cdcf57cd94b1a6d891aa0536)

</div>

<div class="ttdeci">

bool willShowOnActive

</div>

<div class="ttdef">

**Definition** [inputmethod.h:108](#l00108)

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
