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

formlayoutattached.h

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2017 Marco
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
7</span><span class="preprocessor">\#ifndef FORMLAYOUTATTACHED_H</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#define FORMLAYOUTATTACHED_H</span>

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

<span id="l00012"></span><span class="lineno"> 12</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="keyword">class </span>QQuickItem;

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
16</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \* \qmltype FormData</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \* \inqmlmodule
org.kde.kirigami.layouts</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \* \brief An attached property with
information for decorating a FormLayout.</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \* It contains the text labels of fields
and information about sections.</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \* Some of its properties can be used
with other Layout types.</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> \* \qml</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> \* import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> \* Kirigami.FormLayout {</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> \* TextField {</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> \* Kirigami.FormData.label:
"User:"</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> \* TextField {</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> \* Kirigami.FormData.label:
"Password:"</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> \* \endqml</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> \* \sa FormLayout</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> \* \since 2.3</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00040" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00040"></span><span class="lineno">
<a href="classFormLayoutAttached.html" class="line">40</a></span><span class="keyword">class
</span>FormLayoutAttached : <span class="keyword">public</span> QObject

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>{

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> Q_OBJECT

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>
QML_NAMED_ELEMENT(FormData)

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
QML_ATTACHED(FormLayoutAttached)

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>
QML_UNCREATABLE(<span class="stringliteral">""</span>)<span class="comment"></span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> \* \qmlattachedproperty string
FormData::label</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> \* The label for a FormLayout
field</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
<a href="classFormLayoutAttached.html#a8bf864c6fa2a6882ffdce54428e4cf90"
class="line">51</a></span> Q_PROPERTY(QString
<a href="classFormLayoutAttached.html#a8bf864c6fa2a6882ffdce54428e4cf90"
class="code hl_property">label</a> READ
<a href="classFormLayoutAttached.html#a8bf864c6fa2a6882ffdce54428e4cf90"
class="code hl_property">label</a> WRITE setLabel NOTIFY labelChanged
FINAL)<span class="comment"></span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> \* \qmlattachedproperty int
FormData::labelAlignment</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> \* The alignment for the label of a
FormLayout field</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
<a href="classFormLayoutAttached.html#a966a11af2fce49cfd4eae604b77b10e2"
class="line">57</a></span>
Q_PROPERTY(<span class="keywordtype">int</span>
<a href="classFormLayoutAttached.html#a966a11af2fce49cfd4eae604b77b10e2"
class="code hl_property">labelAlignment</a> READ
<a href="classFormLayoutAttached.html#a966a11af2fce49cfd4eae604b77b10e2"
class="code hl_property">labelAlignment</a> WRITE setLabelAlignment
NOTIFY labelAlignmentChanged FINAL)<span class="comment"></span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> \* \qmlattachedproperty bool
FormData::isSection</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> \* If true, the child item of a
FormLayout becomes a section separator, and</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> \* may have different looks:</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> \* To make it just a space between two
fields, just put an empty item with \c{FormData.isSection}:</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> \* \code</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> \* TextField {</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> \* Kirigami.FormData.label:
"Label:"</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> \* Item {</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> \* Kirigami.FormData.isSection:
true</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> \* TextField {</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \* Kirigami.FormData.label:
"Label:"</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> \* \endcode</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> \* To make it a space with a section
title:</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"> \* \code</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"> \* TextField {</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> \* Kirigami.FormData.label:
"Label:"</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> \* Item {</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> \* Kirigami.FormData.label: "Section
Title"</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> \* Kirigami.FormData.isSection:
true</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"> \* TextField {</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> \* Kirigami.FormData.label:
"Label:"</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"> \* \endcode</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> \* To make it a space with a section
title and a separator line:</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> \* \code</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> \* TextField {</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> \* Kirigami.FormData.label:
"Label:"</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"> \* Kirigami.Separator {</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"> \* Kirigami.FormData.label: "Section
Title"</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"> \* Kirigami.FormData.isSection:
true</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> \* TextField {</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> \* Kirigami.FormData.label:
"Label:"</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"> \* \endcode</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
<a href="classFormLayoutAttached.html#aaf2c3dc4d250291feaa2572e4e1488e1"
class="line">105</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span>
<a href="classFormLayoutAttached.html#aaf2c3dc4d250291feaa2572e4e1488e1"
class="code hl_property">isSection</a> READ
<a href="classFormLayoutAttached.html#aaf2c3dc4d250291feaa2572e4e1488e1"
class="code hl_property">isSection</a> WRITE setIsSection NOTIFY
isSectionChanged FINAL)

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> \* \qmlattachedproperty Item
FormData::buddyFor</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"> \* This property can only be
used</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"> \* in conjunction with a
FormData::label,</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> \* often in a layout that is a child of
a FormLayout.</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"> \* It then turns the item specified
into a "buddy"</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"> \* of the label, making it work as if
it were</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"> \* a child of the FormLayout.</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"> \* A buddy item is useful for instance
when the label has a keyboard accelerator,</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"> \* which when triggered provides active
keyboard focus to the buddy item.</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment"> \* By default buddy is the item that
FormData is attached to.</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span><span class="comment"> \* Custom buddy can only be a direct
child of that item; nested components</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="comment"> \* are not supported at the
moment.</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="comment"> \* \code</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><span class="comment"> \* Kirigami.FormLayout {</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="comment"> \* Layouts.ColumnLayout {</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><span class="comment"> \* // If the accelerator is in the
letter S,</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="comment"> \* // pressing Alt+S gives focus to the
slider.</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"> \* Kirigami.FormData.label: "Slider
label:"</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span><span class="comment"> \* Kirigami.FormData.buddyFor:
slider</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"> \* QQC2.Slider {</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
134</span><span class="comment"> \* id: slider</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
135</span><span class="comment"> \* from: 0</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
136</span><span class="comment"> \* to: 100</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment"> \* value: 50</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
139</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
140</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
141</span><span class="comment"> \* \endcode</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
142</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
<a href="classFormLayoutAttached.html#a8d53ac45830ffb8399f93d59d3bde98a"
class="line">143</a></span> Q_PROPERTY(QQuickItem
\*<a href="classFormLayoutAttached.html#a8d53ac45830ffb8399f93d59d3bde98a"
class="code hl_property">buddyFor</a> READ
<a href="classFormLayoutAttached.html#a8d53ac45830ffb8399f93d59d3bde98a"
class="code hl_property">buddyFor</a> WRITE setBuddyFor NOTIFY
buddyForChanged FINAL)

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span>public:

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span> explicit
FormLayoutAttached(QObject \*parent =
<span class="keywordtype">nullptr</span>);

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>
~FormLayoutAttached() override;

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span>
<span class="keywordtype">void</span> setLabel(const QString &text);

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span> QString
<a href="classFormLayoutAttached.html#a8bf864c6fa2a6882ffdce54428e4cf90"
class="code hl_property">label</a>() const;

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>
<span class="keywordtype">void</span>
setIsSection(<span class="keywordtype">bool</span> section);

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>
<span class="keywordtype">bool</span>
<a href="classFormLayoutAttached.html#aaf2c3dc4d250291feaa2572e4e1488e1"
class="code hl_property">isSection</a>() const;

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span> QQuickItem
\*<a href="classFormLayoutAttached.html#a8d53ac45830ffb8399f93d59d3bde98a"
class="code hl_property">buddyFor</a>() const;

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>
<span class="keywordtype">void</span> setBuddyFor(QQuickItem
\*aBuddyFor);

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>
<span class="keywordtype">int</span>
<a href="classFormLayoutAttached.html#a966a11af2fce49cfd4eae604b77b10e2"
class="code hl_property">labelAlignment</a>() const;

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>
<span class="keywordtype">void</span>
setLabelAlignment(<span class="keywordtype">int</span> alignment);

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>
<span class="comment">// QML attached property</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span> static
FormLayoutAttached \*qmlAttachedProperties(QObject
\*<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span>Q_SIGNALS:

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span>
<span class="keywordtype">void</span> labelChanged();

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>
<span class="keywordtype">void</span> isSectionChanged();

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>
<span class="keywordtype">void</span> buddyForChanged();

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>
<span class="keywordtype">void</span> labelAlignmentChanged();

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>private:

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>
<span class="keywordtype">void</span> resetBuddyFor();

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span> QString
m_label;

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span> QString
m_actualDecoratedLabel;

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span> QString
m_decoratedLabel;

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span>
QPointer\<QQuickItem\> m_buddyFor;

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span>
<span class="keywordtype">bool</span> m_isSection = false;

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span>
<span class="keywordtype">int</span> m_labelAlignment = 0;

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span>};

</div>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno">
181</span>QML_DECLARE_TYPEINFO(FormLayoutAttached,
QML_HAS_ATTACHED_PROPERTIES)

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno">
183</span><span class="preprocessor">\#endif
</span><span class="comment">// FORMLAYOUTATTACHED_H</span>

</div>

<div id="aclassFormLayoutAttached_html_a8bf864c6fa2a6882ffdce54428e4cf90"
class="ttc">

<div class="ttname">

[FormLayoutAttached::label](classFormLayoutAttached.html#a8bf864c6fa2a6882ffdce54428e4cf90)

</div>

<div class="ttdeci">

QString label

</div>

<div class="ttdef">

**Definition** [formlayoutattached.h:51](#l00051)

</div>

</div>

<div id="aclassFormLayoutAttached_html_a8d53ac45830ffb8399f93d59d3bde98a"
class="ttc">

<div class="ttname">

[FormLayoutAttached::buddyFor](classFormLayoutAttached.html#a8d53ac45830ffb8399f93d59d3bde98a)

</div>

<div class="ttdeci">

QQuickItem \* buddyFor

</div>

<div class="ttdef">

**Definition** [formlayoutattached.h:143](#l00143)

</div>

</div>

<div id="aclassFormLayoutAttached_html_a966a11af2fce49cfd4eae604b77b10e2"
class="ttc">

<div class="ttname">

[FormLayoutAttached::labelAlignment](classFormLayoutAttached.html#a966a11af2fce49cfd4eae604b77b10e2)

</div>

<div class="ttdeci">

int labelAlignment

</div>

<div class="ttdef">

**Definition** [formlayoutattached.h:57](#l00057)

</div>

</div>

<div id="aclassFormLayoutAttached_html_aaf2c3dc4d250291feaa2572e4e1488e1"
class="ttc">

<div class="ttname">

[FormLayoutAttached::isSection](classFormLayoutAttached.html#aaf2c3dc4d250291feaa2572e4e1488e1)

</div>

<div class="ttdeci">

bool isSection

</div>

<div class="ttdef">

**Definition** [formlayoutattached.h:105](#l00105)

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
