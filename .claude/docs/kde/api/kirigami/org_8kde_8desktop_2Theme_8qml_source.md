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

org.kde.desktop/Theme.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2015 Marco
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
7</span><span class="keyword">import</span> QtQuick

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>import
org.kde.kirigami as Kirigami

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span>Kirigami.BasicThemeDefinition {

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span> textColor:
palette.windowText

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>
disabledTextColor: disabledPalette.windowText

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span> highlightColor:
palette.highlight

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>
highlightedTextColor: palette.highlightedText

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>
backgroundColor: palette.window

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>
alternateBackgroundColor: Qt.darker(palette.window, 1.05)

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>
activeTextColor: palette.highlightedText

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>
activeBackgroundColor: palette.highlight

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span> linkColor:
"#2980B9"

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>
linkBackgroundColor: <span class="stringliteral">"#2980B9"</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span>
visitedLinkColor: <span class="stringliteral">"#7F8C8D"</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>
visitedLinkBackgroundColor: <span class="stringliteral">"#7F8C8D"</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span> hoverColor:
palette.highlight

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> focusColor:
palette.highlight

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>
negativeTextColor: <span class="stringliteral">"#DA4453"</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>
negativeBackgroundColor: <span class="stringliteral">"#DA4453"</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span>
neutralTextColor: <span class="stringliteral">"#F67400"</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>
neutralBackgroundColor: <span class="stringliteral">"#F67400"</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>
positiveTextColor: <span class="stringliteral">"#27AE60"</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>
positiveBackgroundColor: <span class="stringliteral">"#27AE60"</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>
buttonTextColor: palette.buttonText

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>
buttonBackgroundColor: palette.button

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>
buttonAlternateBackgroundColor: Qt.darker(palette.button, 1.05)

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span>
buttonHoverColor: palette.highlight

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>
buttonFocusColor: palette.highlight

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span> viewTextColor:
palette.text

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>
viewBackgroundColor: palette.base

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
viewAlternateBackgroundColor: palette.alternateBase

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> viewHoverColor:
palette.highlight

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> viewFocusColor:
palette.highlight

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>
selectionTextColor: palette.highlightedText

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>
selectionBackgroundColor: palette.highlight

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
selectionAlternateBackgroundColor: Qt.darker(palette.highlight, 1.05)

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>
selectionHoverColor: palette.highlight

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span>
selectionFocusColor: palette.highlight

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
tooltipTextColor: palette.text

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
tooltipBackgroundColor: palette.base

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>
tooltipAlternateBackgroundColor: palette.alternateBase

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>
tooltipHoverColor: palette.highlight

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
tooltipFocusColor: palette.highlight

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
complementaryTextColor: palette.text

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>
complementaryBackgroundColor: palette.base

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
complementaryAlternateBackgroundColor: palette.alternateBase

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>
complementaryHoverColor: palette.highlight

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span>
complementaryFocusColor: palette.highlight

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>
headerTextColor: palette.text

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span>
headerBackgroundColor: palette.base

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>
headerAlternateBackgroundColor: palette.alternateBase

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span>
headerHoverColor: palette.highlight

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
headerFocusColor: palette.highlight

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> defaultFont:
fontMetrics.font

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span>
<span class="keyword">property</span> list\<QtObject\> children: \[

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span> TextMetrics {

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> id: fontMetrics

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span> },

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> SystemPalette {

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span> id: palette

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> colorGroup:
SystemPalette.Active

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> },

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> SystemPalette {

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> id:
disabledPalette

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> colorGroup:
SystemPalette.Disabled

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span> }

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span> \]

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span> function
\_\_propagateColorSet(<span class="keywordtype">object</span>, context)
{}

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> function
\_\_propagateTextColor(<span class="keywordtype">object</span>, color)
{}

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span> function
\_\_propagateBackgroundColor(<span class="keywordtype">object</span>,
color) {}

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span> function
\_\_propagatePrimaryColor(<span class="keywordtype">object</span>,
color) {}

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> function
\_\_propagateAccentColor(<span class="keywordtype">object</span>, color)
{}

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>}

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
