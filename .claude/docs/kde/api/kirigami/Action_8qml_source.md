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

Action.qml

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
3</span><span class="comment"> \* SPDX-FileCopyrightText: 2023 ivan
tkachenko \<me@ratijas.tk\></span>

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

<span id="l00007"></span><span class="lineno"> 7</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="keyword">import</span> QtQml

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>import QtQuick

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
QtQuick.Controls as QQC2

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
QtQuick.Templates as T

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>import
org.kde.kirigami.controls as KC

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>import
org.kde.kirigami.layouts as KL

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>import
org.kde.kirigami.private as P

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \qmltype Action</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"></span>

</div>

<div id="foldopen00021" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00021"></span><span class="lineno">
<a href="classAction.html" class="line">21</a></span><span class="comment">
\brief An item that represents an abstract Action.</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>QQC2.Action {

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span> id: action

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment">//BEGIN
properties</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> \brief This property holds whether the
graphic representation of the action</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> is supposed to be visible.</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> It's up to the action representation to
honor this property.</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
<a href="classAction.html#a38d1628b04ad7789b86a51eb784b8f08"
class="line">32</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> default: \c true</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> property bool
visible: !fromQAction \|\| fromQAction.visible

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> \brief This property holds the tooltip
text that is shown when the cursor is hovering over the control.</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
<a href="classAction.html#a76ffd189ddf71ceeac28349c8b5326db"
class="line">40</a></span><span class="comment"> Leaving this undefined
or setting it to an empty string means that no tooltip will be shown
when</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> the cursor is hovering over the control
that triggers the tooltip.</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> \warning Tooltips may not be supported
on all platforms.</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span> property string
tooltip: fromQAction?.toolTip ?? ""

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
<a href="classAction.html#a73a24341be4b4d711aa74c98fcbd40ea"
class="line">46</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> \brief This property sets whether this
action is a separator action.</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> default: \c false</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> property bool
separator: false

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
54</span><span class="comment"> \brief This property holds whether
auto-exclusivity is enabled.</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> If auto-exclusivity is enabled,
checkable actions that belong to the</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
<a href="classAction.html#a088093a8ce52d7c82706414741c85599"
class="line">57</a></span><span class="comment"> same parent item behave
as if they were part of the same ButtonGroup.</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> Only one action can be checked at any
time; checking another action</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> automatically unchecks the previously
checked one.</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> default: \c false</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span> property bool
autoExclusive: false

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
<a href="classAction.html#add66cce661e967c2e726ed853fb2c81a"
class="line">66</a></span><span class="comment"> \brief This property
sets whether this action becomes a title displaying</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> its child actions as sub-items in
GlobalDrawers and ContextDrawers.</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> default: \c false</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
<a href="classAction.html#a5dffe351f43b99d34ee39c4fe60c5582"
class="line">71</a></span><span class="comment"> \since 2.6</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span> property bool
expandible: false

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> \qmlproperty Action parent</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> \brief This property holds the parent
action.</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> property
T.Action parent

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
82</span><span class="comment"> \qmlproperty enumeration
Action::displayHint</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> \brief This property sets this action's
display type.</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
<a href="classAction.html#ac9af322fa9186906c8216c5b3b1259d7"
class="line">86</a></span><span class="comment"> These are provided to
implementations to indicate a preference for certain display</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> styles.</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"> default: \c
Kirigami.DisplayHint.NoPreference</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> \note This property contains only
preferences, implementations may choose to disregard them.</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
<a href="classAction.html#aefb1cbd04f785dd1064995705559e7dd"
class="line">92</a></span><span class="comment"> \sa DisplayHint</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> \since 2.12</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span> property int
displayHint: KL.DisplayHint.NoPreference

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
98</span><span class="comment"> \brief This property holds the component
that should be used for displaying this action.</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"> \note This can be used to display custom
components in the toolbar.</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> \since 5.65</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span> property
Component displayComponent

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="comment"> \qmlproperty list\<Action\>
children</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"> \brief This property holds a list of
child actions.</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> This is useful for tree-like menus,
such as the GlobalDrawer.</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"> Example usage:</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"> \code</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> import QtQuick.Controls as QQC2</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"> text: "Tools"</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
<a href="classAction.html#ab2392812474261f08432937c19992527"
class="line">117</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"> QQC2.Action {</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"> text: "Action1"</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span><span class="comment"> text: "Action2"</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
<a href="classAction.html#a6fcf205a46cc3dbb0e08c87060f36d15"
class="line">125</a></span><span class="comment"> \endcode</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span> default
property list\<T.Action\>
<a href="classAction.html#ab2392812474261f08432937c19992527"
class="code hl_property">children</a>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"> This property holds a QAction.</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="comment"> When provided Kirigami.Action will be
initialized from the given QAction.</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
134</span><span class="comment"> \since Kirigami 6.4</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
<a href="classAction.html#a8b201585089941a4e1470adaf47a7ef2"
class="line">135</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>
<span class="keyword">property</span> QtObject
<a href="classAction.html#a6fcf205a46cc3dbb0e08c87060f36d15"
class="code hl_property">fromQAction</a>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment">//END properties</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>
onChildrenChanged: {

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>
<a href="classAction.html#ab2392812474261f08432937c19992527"
class="code hl_property">children</a>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span> .filter(action
=\> action instanceof Action)

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>
.forEach(action =\> {

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span> action.parent
= <span class="keyword">this</span>;

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span> });

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span> }

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
<a href="classAction.html#a68e1f8fdb9d52e7ac8e8e39feb5cae8d"
class="line">148</a></span><span class="comment"> \qmlproperty
list\<Action\> visibleChildren</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
149</span><span class="comment"> \brief This property holds the action's
visible child actions.</span>

</div>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
150</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span> readonly
<span class="keyword">property</span> list\<T.Action\>
<a href="classAction.html#a8b201585089941a4e1470adaf47a7ef2"
class="code hl_property">visibleChildren</a>:
<a href="classAction.html#ab2392812474261f08432937c19992527"
class="code hl_property">children</a>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span> .filter(action
=\> !(action instanceof Action) \|\| action.visible)

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>
<span class="comment">// TODO: Remove workaround once we can depend on
Qt 6.11. See
https://codereview.qt-project.org/c/qt/qtdeclarative/+/751770</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span> shortcut:
<span class="keywordflow">if</span>
(<a href="classAction.html#a6fcf205a46cc3dbb0e08c87060f36d15"
class="code hl_property">fromQAction</a>) {

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>
<span class="keywordflow">return</span>
P.ActionHelper.nativeKey(<a href="classAction.html#a6fcf205a46cc3dbb0e08c87060f36d15"
class="code hl_property">fromQAction</a>.shortcut);

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span> }

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span> text:
fromQAction?.text ?? <span class="stringliteral">''</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span> icon.name: {

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>
<span class="keywordflow">if</span> (!fromQAction) {

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>
<span class="keywordflow">return</span>
<span class="stringliteral">""</span>;

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span> }

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>
<span class="comment">// Need to check this as fromQAction.icon?.name
\|\| P.ActionHelper.iconName(fromQAction.icon)</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span>
<span class="comment">// might end up calling P.ActionHelper.iconName()
with something that is not a QIcon</span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span>
<span class="keywordflow">if</span>
(fromQAction.icon?.hasOwnProperty(<span class="stringliteral">"name"</span>))
{

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>
<span class="keywordflow">return</span> fromQAction.icon.name

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span> }

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>
<span class="keywordflow">return</span>
P.ActionHelper.iconName(fromQAction.icon);

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span> }

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span> onTriggered:
<span class="keywordflow">if</span> (fromQAction) {

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span>
fromQAction.trigger();

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span> }

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span> checkable:
fromQAction?.checkable ?? <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span> checked:
fromQAction?.checked ?? <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span> enabled:
!fromQAction \|\| fromQAction.enabled

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span> readonly
<span class="keyword">property</span> Connections \_\_changeConnection:
Connections {

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span> target:
action.fromQAction

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span> function
onChanged() {

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>
action.fromQActionChanged()

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span> }

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span> }

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span> readonly
<span class="keyword">property</span> Shortcut alternateShortcut :
Shortcut {

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span> enabled:
action.enabled

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span> sequences:
P.ActionHelper.alternateShortcuts(action.fromQAction)

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span> onActivated:
action.trigger()

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span> }

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span>}

</div>

<div id="aclassAction_html_a6fcf205a46cc3dbb0e08c87060f36d15"
class="ttc">

<div class="ttname">

[Action::fromQAction](classAction.html#a6fcf205a46cc3dbb0e08c87060f36d15)

</div>

<div class="ttdeci">

QtObject fromQAction

</div>

<div class="ttdef">

**Definition** [Action.qml:125](#l00125)

</div>

</div>

<div id="aclassAction_html_a8b201585089941a4e1470adaf47a7ef2"
class="ttc">

<div class="ttname">

[Action::visibleChildren](classAction.html#a8b201585089941a4e1470adaf47a7ef2)

</div>

<div class="ttdeci">

listTAction visibleChildren

</div>

<div class="ttdoc">

This property holds the action's visible child actions.

</div>

<div class="ttdef">

**Definition** [Action.qml:135](#l00135)

</div>

</div>

<div id="aclassAction_html_ab2392812474261f08432937c19992527"
class="ttc">

<div class="ttname">

[Action::children](classAction.html#ab2392812474261f08432937c19992527)

</div>

<div class="ttdeci">

listTAction children

</div>

<div class="ttdoc">

This property holds a list of child actions.

</div>

<div class="ttdef">

**Definition** [Action.qml:117](#l00117)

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
