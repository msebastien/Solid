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

displayhint.h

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

<span id="l00006"></span><span class="lineno"> 6</span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno">
7</span><span class="preprocessor">\#ifndef DISPLAYHINT_H</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#define DISPLAYHINT_H</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QObject\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<QQmlEngine\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"> \* \qmlsingletontype DisplayHint</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> \* \inqmlmodule
org.kde.kirigami.layouts</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \* \brief Hints for implementations
using Actions indicating preferences about how to display the
action.</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \* This is a singleton type.</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> \* Possible hint values are:</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \* \list</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> \* \li NoPreference: Indicates there is
no specific preference.</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \* \li IconOnly: Only display an icon
for this Action</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> \* \li KeepVisible: Try to keep the
action visible even when space constrained. Mutually exclusive with
AlwaysHide, KeepVisible has priority.</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> \* \li AlwaysHide: If possible, hide the
action in an overflow menu or similar location. Mutually exclusive with
KeepVisible, KeepVisible has priority.</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> \* \li HideChildIndicator: When this
action has children, do not display any indicator (like a menu arrow)
for this action.</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> \* \endlist</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00030" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00030"></span><span class="lineno">
<a href="classDisplayHint.html" class="line">30</a></span><span class="keyword">class
</span><a href="classDisplayHint.html" class="code hl_class">DisplayHint</a>
: <span class="keyword">public</span> QObject

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>{

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> Q_OBJECT

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> QML_ELEMENT

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> QML_SINGLETON

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>
<span class="keyword">enum</span> Hint : uint {

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span> NoPreference =
0,

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> IconOnly = 1,

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span> KeepVisible =
2,

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span> AlwaysHide = 4,

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>
HideChildIndicator = 8,

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> };

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
Q_DECLARE_FLAGS(DisplayHints, Hint)

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span> Q_ENUM(Hint)

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>
Q_FLAG(DisplayHints)

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>
<span class="comment">// Note: These functions are instance methods
because they need to be</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>
<span class="comment">// exposed to QML. Unfortunately static methods
are not supported.</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> \* \qmlmethod bool
DisplayHint::displayHintSet(DisplayHints values, Hint hint)</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \* Helper function to check if a certain
display hint has been set.</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> \* This function is mostly convenience
to enforce certain behaviour of the</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> \* various display hints, primarily the
mutual exclusivity of KeepVisible</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> \* and AlwaysHide.</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> \* \a values The display hints to
check.</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> \* \a hint The display hint to check if
it is set.</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> \* Return \c true if the hint was set
for this action, false if not.</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> \* \since 2.14</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> Q_INVOKABLE
<span class="keywordtype">bool</span>
<a href="classDisplayHint.html#a67ad4f5c71514b2558a36a86a0786751"
class="code hl_function">displayHintSet</a>(DisplayHints values, Hint
hint);

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> \* \qmlmethod bool
DisplayHint::displayHintSet(QtObject object, Hint hint)</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \* Check if a certain display hint has
been set on an object.</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> \* This overloads
displayHintSet(DisplayHints, Hint) to accept a QObject</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> \* instance. This object is checked to
see if it has a displayHint property</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> \* and if so, if that property has \a
hint set.</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"> \* \a object The object to check.</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> \* \a hint The hint to check for.</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> \* Returns \c false if object is null,
object has no displayHint property or</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> \* the hint was not set. \c true if it
has the property and the hint is</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> \* set.</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> Q_INVOKABLE
<span class="keywordtype">bool</span>
<a href="classDisplayHint.html#a67ad4f5c71514b2558a36a86a0786751"
class="code hl_function">displayHintSet</a>(QObject
\*<span class="keywordtype">object</span>, Hint hint);

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> \* Static version of
displayHintSet(DisplayHints, Hint) that can be</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> \* called from C++ code.</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>
<span class="keyword">static</span>
<span class="keywordtype">bool</span>
<a href="classDisplayHint.html#a4666e851b1e12b9a15ca16cb5ec8e6e4"
class="code hl_function">isDisplayHintSet</a>(DisplayHints values, Hint
hint);

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span>};

</div>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span>Q_DECLARE_OPERATORS_FOR_FLAGS(DisplayHint::DisplayHints)

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="preprocessor">\#endif
</span><span class="comment">// DISPLAYHINT_H</span>

</div>

<div id="aclassDisplayHint_html" class="ttc">

<div class="ttname">

[DisplayHint](classDisplayHint.html)

</div>

<div class="ttdoc">

Hints for implementations using Actions indicating preferences about how
to display the action.

</div>

<div class="ttdef">

**Definition** [displayhint.h:31](#l00030)

</div>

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

<div id="aclassDisplayHint_html_a67ad4f5c71514b2558a36a86a0786751"
class="ttc">

<div class="ttname">

[DisplayHint::displayHintSet](classDisplayHint.html#a67ad4f5c71514b2558a36a86a0786751)

</div>

<div class="ttdeci">

Q_INVOKABLE bool displayHintSet(DisplayHints values, Hint hint)

</div>

<div class="ttdef">

**Definition** [displayhint.cpp:13](displayhint_8cpp_source.html#l00013)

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
