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

inputmethod.cpp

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
7</span><span class="preprocessor">\#include "inputmethod.h"</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include
"virtualkeyboardwatcher.h"</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="keyword">namespace </span>Kirigami

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>{

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="keyword">namespace </span>Platform

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>{

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="keyword">class </span>KIRIGAMIPLATFORM_NO_EXPORT
<a href="classKirigami_1_1Platform_1_1InputMethod.html"
class="code hl_class">InputMethod</a>::Private

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>{

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>
<span class="keywordtype">bool</span> available =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>
<span class="keywordtype">bool</span> enabled =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>
<span class="keywordtype">bool</span> active =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>
<span class="keywordtype">bool</span> visible =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>};

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span>InputMethod::InputMethod(QObject \*parent)

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> :
QObject(parent)

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span> ,
d(std::make_unique\<Private\>())

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>{

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>
<span class="keyword">auto</span> watcher =
VirtualKeyboardWatcher::self();

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>
connect(watcher, &VirtualKeyboardWatcher::availableChanged,
<span class="keyword">this</span>,
\[<span class="keyword">this</span>\]() {

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> d-\>available =
VirtualKeyboardWatcher::self()-\>available();

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> Q_EMIT
availableChanged();

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> });

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>
connect(watcher, &VirtualKeyboardWatcher::enabledChanged,
<span class="keyword">this</span>,
\[<span class="keyword">this</span>\]() {

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> d-\>enabled =
VirtualKeyboardWatcher::self()-\>enabled();

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span> Q_EMIT
enabledChanged();

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> });

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
connect(watcher, &VirtualKeyboardWatcher::activeChanged,
<span class="keyword">this</span>,
\[<span class="keyword">this</span>\]() {

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> d-\>active =
VirtualKeyboardWatcher::self()-\>active();

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> Q_EMIT
activeChanged();

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> });

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>
connect(watcher, &VirtualKeyboardWatcher::visibleChanged,
<span class="keyword">this</span>,
\[<span class="keyword">this</span>\]() {

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span> d-\>visible =
VirtualKeyboardWatcher::self()-\>visible();

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> Q_EMIT
visibleChanged();

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> });

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
connect(watcher, &VirtualKeyboardWatcher::willShowOnActiveChanged,
<span class="keyword">this</span>,
\[<span class="keyword">this</span>\]() {

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span> Q_EMIT
willShowOnActiveChanged();

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span> });

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span> d-\>available =
watcher-\>available();

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> d-\>enabled =
watcher-\>enabled();

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span> d-\>active =
watcher-\>active();

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> d-\>visible =
watcher-\>visible();

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>}

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span>InputMethod::~InputMethod() =
<span class="keywordflow">default</span>;

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="keywordtype">bool</span>
InputMethod::available()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>
<span class="keywordflow">return</span> d-\>available;

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>}

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="keywordtype">bool</span>
InputMethod::enabled()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>
<span class="keywordflow">return</span> d-\>enabled;

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>}

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="keywordtype">bool</span>
InputMethod::active()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>
<span class="keywordflow">return</span> d-\>active;

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>}

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="keywordtype">bool</span>
InputMethod::visible()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>
<span class="keywordflow">return</span> d-\>visible;

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>}

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="keywordtype">bool</span>
InputMethod::willShowOnActive()<span class="keyword"> const</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="keyword"></span>{

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>
<span class="keywordflow">return</span>
VirtualKeyboardWatcher::self()-\>willShowOnActive();

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>}

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>}

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>}

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="preprocessor">\#include
"moc_inputmethod.cpp"</span>

</div>

<div id="aclassKirigami_1_1Platform_1_1InputMethod_html" class="ttc">

<div class="ttname">

[Kirigami::Platform::InputMethod](classKirigami_1_1Platform_1_1InputMethod.html)

</div>

<div class="ttdoc">

This exposes information about the current used input method.

</div>

<div class="ttdef">

**Definition** [inputmethod.h:29](inputmethod_8h_source.html#l00028)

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
