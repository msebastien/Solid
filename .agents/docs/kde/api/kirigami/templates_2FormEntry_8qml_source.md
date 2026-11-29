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

templates/FormEntry.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2026 Marco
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
QtQuick.Templates as T

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>import
org.kde.kirigami.layouts as KirigamiLayouts

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="comment"> \qmltype FormEntry</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment"> \inqmlmodule
org.kde.kirigami.forms</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> \brief The base type of all Form
entries.</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> This element should always be positioned
in a FormGroup.</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> It is The base for all the items living
in a Form and will take</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> care of common styling and behaviors,
like positioning of titles and subtitles,</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> background and what happens when the
item is clicked even outside the contentItem.</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> Example usage:</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> \qml</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> import QtQuick.Controls as QQC</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> Kirigami.Form {</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> Kirigami.FormGroup {</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> title: "Global Settings"</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> Kirigami.FormEntry {</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> contentItem: QQC.CheckBox {</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> text: "Show Sidebar"</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> Kirigami.FormEntry {</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> contentItem: QQC.CheckBox {</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> text: "Auto Save"</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> Kirigami.FormGroup {</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> title: "Theme Options"</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> Kirigami.FormEntry {</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> title: "Colors"</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> contentItem: QQC.CheckBox {</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> text: "Dark Theme"</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> Kirigami.FormSeparator {}</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> Kirigami.FormEntry {</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> contentItem: QQC.CheckBox {</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> text: "High Contrast"</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> ...</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> \endqml</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> The form entry will contain a main
central contentItem, with optional title,</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> subtitle, and leading and trailing
items, with the following layout:</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> \image FormEntryLayout.png</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> \sa Form</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> \sa FormGroup</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> \since 6.24</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment">\*/</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>Item {

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> id: root

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> \brief Entry title.</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> If set, a title will be displayed nearby
the contentItem, either on top or on the left,</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
<a href="classFormEntry.html#a9b3edf06ab4208c2c503555966494106"
class="line">75</a></span><span class="comment"> Depending from the
style or form factor. Use this when the contentItem appearance
doesn't</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> provide enough explanation on what it
does.</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> property string
title: contentItem?.KirigamiLayouts.FormData.label

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> \brief Extra subtitle.</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
<a href="classFormEntry.html#a4a978f8f17c3fee66f6bc5c0865996d3"
class="line">83</a></span><span class="comment"> If set a subtitle
(potentially on multiple lines) will be displayed under the
contentItem.</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> Use this for form entries with a more
technical meaning that need more explanation or</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> entries that contain a potentially
dangerous action.</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> property string
subtitle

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
90</span><span class="comment"> \brief The main contents of this
entry.</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
<a href="classFormEntry.html#acbb909cf106d5afdacf806c5d2b22ba4"
class="line">92</a></span><span class="comment"> The contentItem is what
contains the main contents of the entry, which are usually a</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> simple Control such as a CheckBox, a
TextField and so on.</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> If is needed to have more than one
control, set a layout as contentItem, such as</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"> a RowLayout, GridLAyout and so
on.</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span> property Item
contentItem

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
<a href="classFormEntry.html#a40fa40fd65639129493a3ad12d530804"
class="line">99</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> \brief Items to be positioned before
the contentItem</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> a list of items to be laid out before
the contentItem (at the left on LTR locales)</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"> for instance a big icon, that will
cover the cumulative height of the title, contentItem and
subtitle.</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span> property
list\<Item\> leadingItems

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
<a href="classFormEntry.html#ae77b6cb5778ab0c77bfb5324c46d3cba"
class="line">106</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> \brief Items to be positioned after the
contentItem</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"> a list of items to be laid out after
the contentItem (at the right on LTR locales)</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"> for instance a ContextualHelpButton,
that will cover the cumulative height of the title, contentItem and
subtitle.</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
<span class="keyword">property</span> list\<Item\> trailingItems

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
<a href="classFormEntry.html#a9a3d6fbf3db373f0d38329896dd95283"
class="line">115</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"> \brief Make the whole entry behave like
a button</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"> When true, clicking anywhere on this
will emit the clicked signal.</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"> Depending on contentITem, if it's a
clickable item itself, the click will</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"> be passed to it: for instance if
contentItem is a CheckBox, clicking anywhere,</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment"> even outside the checkbox will toggle
the CheckBox checked status.</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
<a href="classFormEntry.html#adc467582664a4f17a1a9644a1f06d201"
class="line">122</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classFormEntry.html#a9a3d6fbf3db373f0d38329896dd95283"
class="code hl_property">clickEnabled</a>: {

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>
<span class="keyword">const</span> buddy =
root.contentItem?.KirigamiLayouts.FormData.buddyFor;

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>
<span class="keywordflow">return</span> buddy instanceof
T.AbstractButton \|\| buddy instanceof T.ComboBox \|\| buddy instanceof
T.TextField \|\| buddy instanceof T.SpinBox \|\| buddy instanceof
T.TextArea;

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span> }

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
<a href="classFormEntry.html#a4cf6a66f892d42a657bba1cca6ecbd95"
class="line">128</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="comment"> \brief Make sure the contentItem will
always take the full width</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span><span class="comment"> When true, there will never be a label
laid out on the left of the contentItem.</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="comment"> If a title is set, it will always be on
top</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classFormEntry.html#adc467582664a4f17a1a9644a1f06d201"
class="code hl_property">fullWidth</a>:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span> hovered:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
139</span><span class="comment"> Emitted when the user clicks or taps
over this Entry.</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
140</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span> signal
<a href="classFormEntry.html#a4cf6a66f892d42a657bba1cca6ecbd95"
class="code hl_signal">clicked</a>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>}

</div>

<div id="aclassFormEntry_html_a4cf6a66f892d42a657bba1cca6ecbd95"
class="ttc">

<div class="ttname">

[FormEntry::clicked](classFormEntry.html#a4cf6a66f892d42a657bba1cca6ecbd95)

</div>

<div class="ttdeci">

void clicked()

</div>

</div>

<div id="aclassFormEntry_html_a9a3d6fbf3db373f0d38329896dd95283"
class="ttc">

<div class="ttname">

[FormEntry::clickEnabled](classFormEntry.html#a9a3d6fbf3db373f0d38329896dd95283)

</div>

<div class="ttdeci">

bool clickEnabled

</div>

<div class="ttdoc">

Make the whole entry behave like a button.

</div>

<div class="ttdef">

**Definition** [templates/FormEntry.qml:115](#l00115)

</div>

</div>

<div id="aclassFormEntry_html_adc467582664a4f17a1a9644a1f06d201"
class="ttc">

<div class="ttname">

[FormEntry::fullWidth](classFormEntry.html#adc467582664a4f17a1a9644a1f06d201)

</div>

<div class="ttdeci">

bool fullWidth

</div>

<div class="ttdoc">

Make sure the contentItem will always take the full width.

</div>

<div class="ttdef">

**Definition** [templates/FormEntry.qml:122](#l00122)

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
