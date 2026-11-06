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

padding.h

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2023 Marco
Martin \<mart@kde.org\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment"> \* SPDX-FileCopyrightText: 2024 Harald
Sitter \<sitter@kde.org\></span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno">
5</span><span class="comment"> \* SPDX-License-Identifier:
LGPL-2.0-or-later</span>

</div>

<div class="line">

<span id="l00006"></span><span class="lineno">
6</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno">
7</span><span class="preprocessor">\#ifndef PADDING_H</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#define PADDING_H</span>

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
11</span><span class="preprocessor">\#include \<qtmetamacros.h\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="keyword">class </span>PaddingPrivate;

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> \* \qmltype Padding</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \* \inqmlmodule
org.kde.kirigami.layouts</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \* \inherits Item</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \* \brief This item simply adds an
external padding to contentItem's size.</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \* Padding item behaves similarly to
Control::padding,</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> \* but is more lightweight and thus
efficient. Its implicit size is set</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \* to that of its contentItem's implicit
size plus padding.</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> \* \code</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> \* import QtQuick.Controls as
QQC2</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> \* import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> \* Kirigami.Padding {</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> \* padding:
Kirigami.Units.largeSpacing</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> \* contentItem: QQC2.Button {}</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> \* \endcode</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> \* With this component it is possible to
add external paddings as a</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> \* placeholder for an item, whereas with
QtQuick Layouts} you would need to</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> \* manually assign or bind attached
properties whenever content item changes.</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> \* \code</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> \* import QtQuick</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> \* import QtQuick.Layouts</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> \* import QtQuick.Controls as
QQC2</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> \* import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> \* ColumnLayout {</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> \* property alias contentItem:
container.contentItem</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> \* Kirigami.Heading {</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> \* Layout.fillWidth: true</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> \* Layout.margins:
Kirigami.Units.largeSpacing</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \* Kirigami.Padding {</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> \* id: container</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> \* Layout.fillWidth: true</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> \* padding:
Kirigami.Units.largeSpacing</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> \* \endcode</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> \* \since 6.0</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00064" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00064"></span><span class="lineno">
<a href="classPadding.html" class="line">64</a></span><span class="keyword">class
</span>Padding : <span class="keyword">public</span> QQuickItem

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>{

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> Q_OBJECT

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> QML_ELEMENT

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> \* \qmlproperty Item
Padding::contentItem</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> \* \brief This property holds the visual
content Item.</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> \* It will automatically resized taking
into account all the paddings</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
<a href="classPadding.html#ad5a5842f15b1de95f68f86fee99bf8bd"
class="line">76</a></span> Q_PROPERTY(QQuickItem
\*<a href="classPadding.html#ad5a5842f15b1de95f68f86fee99bf8bd"
class="code hl_property">contentItem</a> READ
<a href="classPadding.html#ad5a5842f15b1de95f68f86fee99bf8bd"
class="code hl_property">contentItem</a> WRITE setContentItem NOTIFY
contentItemChanged FINAL)

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"> \* \qmlproperty real
Padding::padding</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> \* \brief This property holds the
default padding.</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> \* Padding adds a space between each
edge of this ITem and its contentItem, effectively controlling its
size.</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> \* To specify a padding value for a
specific edge of the control, set its relevant property:</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> \* \list</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"> \* \li leftPadding</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> \* \li rightPadding</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> \* \li topPadding</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"> \* \li bottomPadding</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> \* \endlist</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
<a href="classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca"
class="line">92</a></span> Q_PROPERTY(qreal
<a href="classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca"
class="code hl_property">padding</a> READ
<a href="classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca"
class="code hl_property">padding</a> WRITE setPadding NOTIFY
paddingChanged RESET resetPadding FINAL)

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"> \* \qmlproperty real
Padding::horizontalPadding</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"> \* \brief This property holds the
horizontal padding.</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"> \* Unless explicitly set, the value is
equal to padding.</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
<a href="classPadding.html#ad527028e1ae13971df99e82bfba1405a"
class="line">101</a></span> Q_PROPERTY(qreal
<a href="classPadding.html#ad527028e1ae13971df99e82bfba1405a"
class="code hl_property">horizontalPadding</a> READ
<a href="classPadding.html#ad527028e1ae13971df99e82bfba1405a"
class="code hl_property">horizontalPadding</a> WRITE
setHorizontalPadding NOTIFY horizontalPaddingChanged RESET
resetHorizontalPadding FINAL)

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"> \* \qmlproperty real
Padding::verticalPadding</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"> \* \brief This property holds the
vertical padding.</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> \* Unless explicitly set, the value is
equal to padding.</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
<a href="classPadding.html#a5cfa4adde4ed052b6e691c7b6f0f1689"
class="line">110</a></span> Q_PROPERTY(qreal
<a href="classPadding.html#a5cfa4adde4ed052b6e691c7b6f0f1689"
class="code hl_property">verticalPadding</a> READ
<a href="classPadding.html#a5cfa4adde4ed052b6e691c7b6f0f1689"
class="code hl_property">verticalPadding</a> WRITE setVerticalPadding
NOTIFY verticalPaddingChanged RESET resetVerticalPadding FINAL)

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"> \* \qmlproperty real
Padding::leftPadding</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"> \* \brief This property holds the
padding on the left side.</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"> \* Unless explicitly set, it falls back
to horizontalPadding and then to padding.</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"> \* This always refers to the actual
left, it won't be flipped on RTL layouts.</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
<a href="classPadding.html#a73dbc36700a0d7c9a0e33bf293a947db"
class="line">120</a></span> Q_PROPERTY(qreal
<a href="classPadding.html#a73dbc36700a0d7c9a0e33bf293a947db"
class="code hl_property">leftPadding</a> READ
<a href="classPadding.html#a73dbc36700a0d7c9a0e33bf293a947db"
class="code hl_property">leftPadding</a> WRITE setLeftPadding NOTIFY
leftPaddingChanged RESET resetLeftPadding FINAL)

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="comment"> \* \qmlproperty real
Padding::topPadding</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="comment"> \* \brief the padding on the top
side.</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="comment"> \* Unless explicitly set, it falls back
to verticalPadding and then to padding.</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
<a href="classPadding.html#aaf85322451aa283e6394833b43e56645"
class="line">129</a></span> Q_PROPERTY(qreal
<a href="classPadding.html#aaf85322451aa283e6394833b43e56645"
class="code hl_property">topPadding</a> READ
<a href="classPadding.html#aaf85322451aa283e6394833b43e56645"
class="code hl_property">topPadding</a> WRITE setTopPadding NOTIFY
topPaddingChanged RESET resetTopPadding FINAL)

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="comment"> \* \qmlproperty real
Padding::rightPadding</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
134</span><span class="comment"> \* \brief This property holds the
padding on the right side.</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
135</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
136</span><span class="comment"> \* Unless explicitly set, it falls back
to horizontalPadding and then to padding.</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment"> \* This always refers to the actual
right, it won't be flipped on RTL layouts.</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
<a href="classPadding.html#a11c4d6ed528d8d31c8b19ec40eb1b3e8"
class="line">139</a></span> Q_PROPERTY(qreal
<a href="classPadding.html#a11c4d6ed528d8d31c8b19ec40eb1b3e8"
class="code hl_property">rightPadding</a> READ
<a href="classPadding.html#a11c4d6ed528d8d31c8b19ec40eb1b3e8"
class="code hl_property">rightPadding</a> WRITE setRightPadding NOTIFY
rightPaddingChanged RESET resetRightPadding FINAL)

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
140</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
141</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
142</span><span class="comment"> \* \qmlproperty real
Padding::bottomPadding</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
143</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
144</span><span class="comment"> \* \brief This property holds the
padding on the bottom side.</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="comment"> \* Unless explicitly set, it falls back
to verticalPadding and then to padding.</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
<a href="classPadding.html#a276ceeed7134e27dc408fb5d111cd2b4"
class="line">148</a></span> Q_PROPERTY(qreal
<a href="classPadding.html#a276ceeed7134e27dc408fb5d111cd2b4"
class="code hl_property">bottomPadding</a> READ
<a href="classPadding.html#a276ceeed7134e27dc408fb5d111cd2b4"
class="code hl_property">bottomPadding</a> WRITE setBottomPadding NOTIFY
bottomPaddingChanged RESET resetBottomPadding FINAL)

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
149</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
150</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno">
151</span><span class="comment"> \* \qmlproperty real
Padding::availableWidth</span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno">
152</span><span class="comment"> \* \readonly</span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno">
153</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno">
154</span><span class="comment"> \* \brief The width available to the
contentItem after deducting horizontal padding from the width of the
Padding.</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno">
155</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno">
<a href="classPadding.html#afa5445791efd45be3c25c2f80865fe87"
class="line">156</a></span> Q_PROPERTY(qreal
<a href="classPadding.html#afa5445791efd45be3c25c2f80865fe87"
class="code hl_property">availableWidth</a> READ
<a href="classPadding.html#afa5445791efd45be3c25c2f80865fe87"
class="code hl_property">availableWidth</a> NOTIFY availableWidthChanged
FINAL)

</div>

<div class="line">

<span id="l00157"></span><span class="lineno">
157</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno">
158</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno">
159</span><span class="comment"> \* \qmlproperty real
Padding::availableHeight</span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno">
160</span><span class="comment"> \* \readonly</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno">
161</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno">
162</span><span class="comment"> \* \brief The height available to the
contentItem after deducting vertical padding from the width of the
Padding.</span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno">
163</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno">
<a href="classPadding.html#a83cdfd348cbd72dad542586c5db7da0a"
class="line">164</a></span> Q_PROPERTY(qreal
<a href="classPadding.html#a83cdfd348cbd72dad542586c5db7da0a"
class="code hl_property">availableHeight</a> READ
<a href="classPadding.html#a83cdfd348cbd72dad542586c5db7da0a"
class="code hl_property">availableHeight</a> NOTIFY
availableHeightChanged FINAL)

</div>

<div class="line">

<span id="l00165"></span><span class="lineno">
165</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00166"></span><span class="lineno">
166</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno">
167</span><span class="comment"> \* \qmlproperty real
Padding::implicitContentWidth</span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno">
168</span><span class="comment"> \* \readonly</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno">
169</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno">
170</span><span class="comment"> \* \brief The implicitWidth of its
contentItem, or 0 if not present.</span>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno">
171</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno">
<a href="classPadding.html#a3885d47731f877c3f15f9c60310ca361"
class="line">172</a></span> Q_PROPERTY(qreal
<a href="classPadding.html#a3885d47731f877c3f15f9c60310ca361"
class="code hl_property">implicitContentWidth</a> READ
<a href="classPadding.html#a3885d47731f877c3f15f9c60310ca361"
class="code hl_property">implicitContentWidth</a> NOTIFY
implicitContentWidthChanged FINAL)

</div>

<div class="line">

<span id="l00173"></span><span class="lineno">
173</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno">
174</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno">
175</span><span class="comment"> \* \qmlproperty real
Padding::implicitContentHeight</span>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno">
176</span><span class="comment"> \* \readonly</span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno">
177</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno">
178</span><span class="comment"> \* \brief The implicitHeight of its
contentItem, or 0 if not present.</span>

</div>

<div class="line">

<span id="l00179"></span><span class="lineno">
179</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno">
<a href="classPadding.html#af16e4226779d31a2a4e309bc9d48ec8c"
class="line">180</a></span> Q_PROPERTY(qreal
<a href="classPadding.html#af16e4226779d31a2a4e309bc9d48ec8c"
class="code hl_property">implicitContentHeight</a> READ
<a href="classPadding.html#af16e4226779d31a2a4e309bc9d48ec8c"
class="code hl_property">implicitContentHeight</a> NOTIFY
implicitContentHeightChanged FINAL)

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>public:

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>
Padding(QQuickItem \*parent = <span class="keywordtype">nullptr</span>);

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span> ~Padding()
override;

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span>
<span class="keywordtype">void</span> setContentItem(QQuickItem \*item);

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span> QQuickItem
\*<a href="classPadding.html#ad5a5842f15b1de95f68f86fee99bf8bd"
class="code hl_property">contentItem</a>();

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span>

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span>
<span class="keywordtype">void</span> setPadding(qreal
<a href="classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca"
class="code hl_property">padding</a>);

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span>
<span class="keywordtype">void</span> resetPadding();

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span> qreal
<a href="classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca"
class="code hl_property">padding</a>() const;

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span>
<span class="keywordtype">void</span> setHorizontalPadding(qreal
<a href="classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca"
class="code hl_property">padding</a>);

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>
<span class="keywordtype">void</span> resetHorizontalPadding();

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span> qreal
<a href="classPadding.html#ad527028e1ae13971df99e82bfba1405a"
class="code hl_property">horizontalPadding</a>() const;

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span>
<span class="keywordtype">void</span> setVerticalPadding(qreal
<a href="classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca"
class="code hl_property">padding</a>);

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span>
<span class="keywordtype">void</span> resetVerticalPadding();

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span> qreal
<a href="classPadding.html#a5cfa4adde4ed052b6e691c7b6f0f1689"
class="code hl_property">verticalPadding</a>() const;

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span>
<span class="keywordtype">void</span> setLeftPadding(qreal
<a href="classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca"
class="code hl_property">padding</a>);

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>
<span class="keywordtype">void</span> resetLeftPadding();

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span> qreal
<a href="classPadding.html#a73dbc36700a0d7c9a0e33bf293a947db"
class="code hl_property">leftPadding</a>() const;

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span>

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span>
<span class="keywordtype">void</span> setTopPadding(qreal
<a href="classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca"
class="code hl_property">padding</a>);

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span>
<span class="keywordtype">void</span> resetTopPadding();

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span> qreal
<a href="classPadding.html#aaf85322451aa283e6394833b43e56645"
class="code hl_property">topPadding</a>() const;

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span>

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span>
<span class="keywordtype">void</span> setRightPadding(qreal
<a href="classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca"
class="code hl_property">padding</a>);

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span>
<span class="keywordtype">void</span> resetRightPadding();

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span> qreal
<a href="classPadding.html#a11c4d6ed528d8d31c8b19ec40eb1b3e8"
class="code hl_property">rightPadding</a>() const;

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span>

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span>
<span class="keywordtype">void</span> setBottomPadding(qreal
<a href="classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca"
class="code hl_property">padding</a>);

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span>
<span class="keywordtype">void</span> resetBottomPadding();

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span> qreal
<a href="classPadding.html#a276ceeed7134e27dc408fb5d111cd2b4"
class="code hl_property">bottomPadding</a>() const;

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span>

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span> qreal
<a href="classPadding.html#afa5445791efd45be3c25c2f80865fe87"
class="code hl_property">availableWidth</a>() const;

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span> qreal
<a href="classPadding.html#a83cdfd348cbd72dad542586c5db7da0a"
class="code hl_property">availableHeight</a>() const;

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span>

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span> qreal
<a href="classPadding.html#a3885d47731f877c3f15f9c60310ca361"
class="code hl_property">implicitContentWidth</a>() const;

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span> qreal
<a href="classPadding.html#af16e4226779d31a2a4e309bc9d48ec8c"
class="code hl_property">implicitContentHeight</a>() const;

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span>

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span>Q_SIGNALS:

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span>
<span class="keywordtype">void</span> contentItemChanged();

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span>
<span class="keywordtype">void</span> paddingChanged();

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>
<span class="keywordtype">void</span> horizontalPaddingChanged();

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span>
<span class="keywordtype">void</span> verticalPaddingChanged();

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span>
<span class="keywordtype">void</span> leftPaddingChanged();

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span>
<span class="keywordtype">void</span> topPaddingChanged();

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span>
<span class="keywordtype">void</span> rightPaddingChanged();

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span>
<span class="keywordtype">void</span> bottomPaddingChanged();

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span>
<span class="keywordtype">void</span> availableHeightChanged();

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span>
<span class="keywordtype">void</span> availableWidthChanged();

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span>
<span class="keywordtype">void</span> implicitContentWidthChanged();

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span>
<span class="keywordtype">void</span> implicitContentHeightChanged();

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span>

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span>protected:

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span>
<span class="keywordtype">void</span> geometryChange(const QRectF
&newGeometry, const QRectF &oldGeometry) override;

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span>
<span class="keywordtype">void</span> updatePolish() override;

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span>
<span class="keywordtype">void</span> componentComplete() override;

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span>

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span>private:

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span> friend class
PaddingPrivate;

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span> const
std::unique_ptr\<PaddingPrivate\> d;

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span>};

</div>

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>

</div>

<div class="line">

<span id="l00247"></span><span class="lineno">
247</span><span class="preprocessor">\#endif</span>

</div>

<div id="aclassPadding_html_a11c4d6ed528d8d31c8b19ec40eb1b3e8"
class="ttc">

<div class="ttname">

[Padding::rightPadding](classPadding.html#a11c4d6ed528d8d31c8b19ec40eb1b3e8)

</div>

<div class="ttdeci">

qreal rightPadding

</div>

<div class="ttdoc">

This property holds the padding on the right side.

</div>

<div class="ttdef">

**Definition** [padding.h:139](#l00139)

</div>

</div>

<div id="aclassPadding_html_a276ceeed7134e27dc408fb5d111cd2b4"
class="ttc">

<div class="ttname">

[Padding::bottomPadding](classPadding.html#a276ceeed7134e27dc408fb5d111cd2b4)

</div>

<div class="ttdeci">

qreal bottomPadding

</div>

<div class="ttdoc">

This property holds the padding on the bottom side.

</div>

<div class="ttdef">

**Definition** [padding.h:148](#l00148)

</div>

</div>

<div id="aclassPadding_html_a3885d47731f877c3f15f9c60310ca361"
class="ttc">

<div class="ttname">

[Padding::implicitContentWidth](classPadding.html#a3885d47731f877c3f15f9c60310ca361)

</div>

<div class="ttdeci">

qreal implicitContentWidth

</div>

<div class="ttdoc">

The implicitWidth of its contentItem, or 0 if not present.

</div>

<div class="ttdef">

**Definition** [padding.h:172](#l00172)

</div>

</div>

<div id="aclassPadding_html_a5cfa4adde4ed052b6e691c7b6f0f1689"
class="ttc">

<div class="ttname">

[Padding::verticalPadding](classPadding.html#a5cfa4adde4ed052b6e691c7b6f0f1689)

</div>

<div class="ttdeci">

qreal verticalPadding

</div>

<div class="ttdoc">

This property holds the vertical padding.

</div>

<div class="ttdef">

**Definition** [padding.h:110](#l00110)

</div>

</div>

<div id="aclassPadding_html_a73dbc36700a0d7c9a0e33bf293a947db"
class="ttc">

<div class="ttname">

[Padding::leftPadding](classPadding.html#a73dbc36700a0d7c9a0e33bf293a947db)

</div>

<div class="ttdeci">

qreal leftPadding

</div>

<div class="ttdoc">

This property holds the padding on the left side.

</div>

<div class="ttdef">

**Definition** [padding.h:120](#l00120)

</div>

</div>

<div id="aclassPadding_html_a83cdfd348cbd72dad542586c5db7da0a"
class="ttc">

<div class="ttname">

[Padding::availableHeight](classPadding.html#a83cdfd348cbd72dad542586c5db7da0a)

</div>

<div class="ttdeci">

qreal availableHeight

</div>

<div class="ttdoc">

The height available to the contentItem after deducting vertical padding
from the width of the Paddin...

</div>

<div class="ttdef">

**Definition** [padding.h:164](#l00164)

</div>

</div>

<div id="aclassPadding_html_a98d2e41e2e46fe5d996e583a86ba34ca"
class="ttc">

<div class="ttname">

[Padding::padding](classPadding.html#a98d2e41e2e46fe5d996e583a86ba34ca)

</div>

<div class="ttdeci">

qreal padding

</div>

<div class="ttdoc">

This property holds the default padding.

</div>

<div class="ttdef">

**Definition** [padding.h:92](#l00092)

</div>

</div>

<div id="aclassPadding_html_aaf85322451aa283e6394833b43e56645"
class="ttc">

<div class="ttname">

[Padding::topPadding](classPadding.html#aaf85322451aa283e6394833b43e56645)

</div>

<div class="ttdeci">

qreal topPadding

</div>

<div class="ttdoc">

the padding on the top side.

</div>

<div class="ttdef">

**Definition** [padding.h:129](#l00129)

</div>

</div>

<div id="aclassPadding_html_ad527028e1ae13971df99e82bfba1405a"
class="ttc">

<div class="ttname">

[Padding::horizontalPadding](classPadding.html#ad527028e1ae13971df99e82bfba1405a)

</div>

<div class="ttdeci">

qreal horizontalPadding

</div>

<div class="ttdoc">

This property holds the horizontal padding.

</div>

<div class="ttdef">

**Definition** [padding.h:101](#l00101)

</div>

</div>

<div id="aclassPadding_html_ad5a5842f15b1de95f68f86fee99bf8bd"
class="ttc">

<div class="ttname">

[Padding::contentItem](classPadding.html#ad5a5842f15b1de95f68f86fee99bf8bd)

</div>

<div class="ttdeci">

QML_ELEMENTQQuickItem \* contentItem

</div>

<div class="ttdoc">

This property holds the visual content Item.

</div>

<div class="ttdef">

**Definition** [padding.h:76](#l00076)

</div>

</div>

<div id="aclassPadding_html_af16e4226779d31a2a4e309bc9d48ec8c"
class="ttc">

<div class="ttname">

[Padding::implicitContentHeight](classPadding.html#af16e4226779d31a2a4e309bc9d48ec8c)

</div>

<div class="ttdeci">

qreal implicitContentHeight

</div>

<div class="ttdoc">

The implicitHeight of its contentItem, or 0 if not present.

</div>

<div class="ttdef">

**Definition** [padding.h:180](#l00180)

</div>

</div>

<div id="aclassPadding_html_afa5445791efd45be3c25c2f80865fe87"
class="ttc">

<div class="ttname">

[Padding::availableWidth](classPadding.html#afa5445791efd45be3c25c2f80865fe87)

</div>

<div class="ttdeci">

qreal availableWidth

</div>

<div class="ttdoc">

The width available to the contentItem after deducting horizontal
padding from the width of the Paddi...

</div>

<div class="ttdef">

**Definition** [padding.h:156](#l00156)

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
