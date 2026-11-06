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

templates/InlineMessage.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2018 Eike Hein
\<hein@kde.org\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment"> \* SPDX-FileCopyrightText: 2022 ivan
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
8</span><span class="keyword">import</span> QtQuick

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>import
QtQuick.Controls as QQC2

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
QtQuick.Templates as T

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
org.kde.kirigami.controls as KirigamiControls

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>import
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>import
org.kde.kirigami.platform as Platform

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
16</span><span class="comment"> \qmltype InlineMessage</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \inherits Control</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \brief An inline message item with
support for associated actions.</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> InlineMessage can be used to provide
non-modal information or interactivity</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> without requiring the use of a dialog.
To learn when to use it, see</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment">
https://develop.kde.org/hig/status_changes/#in-app-notifications.</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> InlineMessage has two visibility modes:
inline (default) and borderless. The</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> inline version includes outer padding
suitable for being displayed amidst</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> page content. The borderless version is
best used used as a header or footer</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> where it is expected to touch the edges
of its parent view, and is activated</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> using the \l position property.</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> The InlineMessage item is hidden by
default. It also manages its</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> height (and implicitHeight) during an
animated reveal when shown.</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> You should avoid setting height on an
InlineMessage unless it is</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> already visible.</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> The \l type property determines the
message's coloration and default icon.</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> This icon can be overridden using the \l
icon property.</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> No close button is shown by default,
which means you're responsible for</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> hiding the message when it's no longer
relevant. Optionally, a close button</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> can be added using the \l
showCloseButton property.</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> Actions are added from leading to
trailing, and aligned to the trailing</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> position. If more actions are set than
can fit, an overflow menu is provided.</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> Example displayed inline:</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> \qml</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> Kirigami.InlineMessage {</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> type: Kirigami.MessageType.Error</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> text: i18n("My error message")</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> actions: \[</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> icon.name: "list-add"</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> text: i18n("Add")</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> onTriggered: source =\> {</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> // do stuff</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> },</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> icon.name: "edit"</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> text: i18n("Edit")</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> onTriggered: source =\> {</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> // do stuff</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> \]</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \endqml</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> Example displayed in the header
position:</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> \qml</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"> Kirigami.Page {</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> header: Kirigami.InlineMessage {</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> position:
Kirigami.InlineMessage.Position.Header</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> type:
Kirigami.MessageType.Warning</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> text: i18n("My warning message")</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"> actions: \[</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> icon.name: "edit-undo"</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"> text: i18n("Undo")</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> onTriggered: source =\> {</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> // do stuff</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> \]</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"> // Add page content here</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment">}</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment">\endqml</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> \since 5.45</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>T.Control {

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span> id: root

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span> visible: false

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"></span>

</div>

<div id="foldopen00109" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00109"></span><span class="lineno">
<a href="classInlineMessage.html#aea2927862f4c503595b16de9c55ab1a4"
class="line">109</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"> Defines a position for the message:
whether it's to be used as an inline component inside the page,</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"> a page header, or a page footer.</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span> enum Position
{

</div>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span> Inline,

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span> Header,

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> Footer

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span> }

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"> \qmlproperty enumeration
InlineMessage::position</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span><span class="comment"> Adjust the look of the message based
upon the position.</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="comment"> If a message is positioned in the
header area or in the footer area</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno">
124</span><span class="comment"> of a page, it might be desirable to not
have borders but just a line</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="comment"> separating it from the content area. In
this case, use the Header or</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><span class="comment"> Footer position.</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><span class="comment"> Possible values are:</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="comment"> \list</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"> \li
InlineMessage.Position.Inline</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span><span class="comment"> \li
InlineMessage.Position.Header</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
<a href="classInlineMessage.html#a9ce1e40b5cc046b8f5703b4afae4e3c3"
class="line">132</a></span><span class="comment"> \li
InlineMessage.Position.Footer</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"> \endlist</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
134</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
135</span><span class="comment"> Default is
InlineMessage.Position.Inline</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
136</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span> property int
position: InlineMessage.Position.Inline

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
<a href="classInlineMessage.html#ac3984aaf23cb3be36c6c611f9a67773b"
class="line">138</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
139</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
140</span><span class="comment"> This signal is emitted when a link is
hovered in the message text.</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
141</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
142</span><span class="comment"> \a link The hovered link.</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
143</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
<a href="classInlineMessage.html#a4f41f123daa8e038b04bc78b4b446cdc"
class="line">144</a></span> signal linkHovered(string link)

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="comment"> This signal is emitted when a link is
clicked or tapped in the message text.</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
148</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
149</span><span class="comment"> \a link The clicked or tapped
link.</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
150</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno">
<a href="classInlineMessage.html#a2136d7dc55a8666842d4e3b0283284be"
class="line">151</a></span> signal linkActivated(string link)

</div>

<div class="line">

<span id="l00152"></span><span class="lineno">
152</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno">
153</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno">
154</span><span class="comment"> \qmlproperty string
InlineMessage::hoveredLink</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno">
155</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno">
156</span><span class="comment"> This property holds the link embedded
in the message text that the user is hovering over.</span>

</div>

<div class="line">

<span id="l00157"></span><span class="lineno">
157</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span> readonly
property alias hoveredLink: label.hoveredLink

</div>

<div class="line">

<span id="l00159"></span><span class="lineno">
159</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno">
160</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno">
161</span><span class="comment"> \qmlproperty enumeration
InlineMessage::type</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno">
162</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno">
163</span><span class="comment"> This property holds the message
type.</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno">
164</span><span class="comment"> One of</span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno">
165</span><span class="comment"> \list</span>

</div>

<div class="line">

<span id="l00166"></span><span class="lineno">
<a href="classInlineMessage.html#a5c1fc50dd3d74d952caaba4b1aead6d2"
class="line">166</a></span><span class="comment"> \li Information</span>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno">
167</span><span class="comment"> \li Positive</span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno">
168</span><span class="comment"> \li Warning</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno">
169</span><span class="comment"> \li Error</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno">
170</span><span class="comment"> \endlist</span>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno">
171</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno">
172</span><span class="comment"> The default is
Kirigami.MessageType.Information.</span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno">
173</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span> property int
type: KirigamiControls.MessageType.Information

</div>

<div class="line">

<span id="l00175"></span><span class="lineno">
175</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno">
176</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno">
177</span><span class="comment"> \qmlproperty string icon.name</span>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno">
178</span><span class="comment"> \qmlproperty var icon.source</span>

</div>

<div class="line">

<span id="l00179"></span><span class="lineno">
<a href="classInlineMessage.html#ad37a07f6bde5908128936dde7b3d467c"
class="line">179</a></span><span class="comment"> \qmlproperty color
icon.color</span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno">
180</span><span class="comment"> \qmlproperty real icon.width</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno">
181</span><span class="comment"> \qmlproperty real icon.height</span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno">
182</span><span class="comment"> \qmlproperty function
icon.fromControlsIcon</span>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno">
<a href="classInlineMessage.html#a39e1b722687df29be0f14387d068a4d3"
class="line">183</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno">
184</span><span class="comment"> This grouped property holds the
description of an optional icon.</span>

</div>

<div class="line">

<span id="l00185"></span><span class="lineno">
185</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno">
186</span><span class="comment"> \include iconpropertiesgroup.qdocinc
grouped-properties</span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno">
187</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span> property
Primitives.IconPropertiesGroup icon: Primitives.IconPropertiesGroup {}

</div>

<div class="line">

<span id="l00189"></span><span class="lineno">
<a href="classInlineMessage.html#aa7f9c3e958c2b6fa277f65a2b6fd717b"
class="line">189</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno">
190</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00191"></span><span class="lineno">
191</span><span class="comment"> This property holds the message
text.</span>

</div>

<div class="line">

<span id="l00192"></span><span class="lineno">
192</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span> property
string text

</div>

<div class="line">

<span id="l00194"></span><span class="lineno">
194</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00195"></span><span class="lineno">
195</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00196"></span><span class="lineno">
196</span><span class="comment"> This property holds whether the close
button is displayed.</span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno">
<a href="classInlineMessage.html#aa77bfc2672bcc26d09a548c37179df56"
class="line">197</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00198"></span><span class="lineno">
198</span><span class="comment"> The default is \c false.</span>

</div>

<div class="line">

<span id="l00199"></span><span class="lineno">
199</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span> property bool
showCloseButton: false

</div>

<div class="line">

<span id="l00201"></span><span class="lineno">
201</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00202"></span><span class="lineno">
<a href="classInlineMessage.html#a8de1df9792863ef4796bcaa951dc32b7"
class="line">202</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00203"></span><span class="lineno">
203</span><span class="comment"> \qmlproperty list\<Action\>
actions</span>

</div>

<div class="line">

<span id="l00204"></span><span class="lineno">
204</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00205"></span><span class="lineno">
205</span><span class="comment"> This property holds the list of actions
to show. Actions are added from</span>

</div>

<div class="line">

<span id="l00206"></span><span class="lineno">
206</span><span class="comment"> leading to trailing. If more actions
are set than can fit, an overflow</span>

</div>

<div class="line">

<span id="l00207"></span><span class="lineno">
207</span><span class="comment"> menu is provided.</span>

</div>

<div class="line">

<span id="l00208"></span><span class="lineno">
208</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span> property
list\<T.Action\>
<a href="classInlineMessage.html#aa77bfc2672bcc26d09a548c37179df56"
class="code hl_property">actions</a>

</div>

<div class="line">

<span id="l00210"></span><span class="lineno">
210</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00211"></span><span class="lineno">
211</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00212"></span><span class="lineno">
212</span><span class="comment"> This property holds whether the current
message item is animating.</span>

</div>

<div class="line">

<span id="l00213"></span><span class="lineno">
213</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span> readonly
<span class="keyword">property</span>
<span class="keywordtype">bool</span>
<a href="classInlineMessage.html#a8de1df9792863ef4796bcaa951dc32b7"
class="code hl_property">animating</a>: \_animating

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span>

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span> \_animating:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span>

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span>
implicitHeight: visible ? (contentLayout.implicitHeight + topPadding +
bottomPadding) : 0

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span>

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span> padding:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span>
Accessible.role: Accessible.AlertMessage

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span>
Accessible.ignored: !visible

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span>

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span> Behavior on
implicitHeight {

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span> enabled:
!root.visible

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span>

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span>
SequentialAnimation {

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span> PropertyAction
{ targets: root; property:
<span class="stringliteral">"\_animating"</span>; value:
<span class="keyword">true</span> }

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span>
NumberAnimation { duration: Platform.Units.longDuration }

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span> }

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span> }

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span>

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span>
onVisibleChanged: {

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span>
<span class="keywordflow">if</span> (!visible) {

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span>
contentLayout.opacity = 0;

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span> }

</div>

<div class="line">

<span id="l00238"></span><span class="lineno"> 238</span> }

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span>

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span> opacity:
visible ? 1 : 0

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span>

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span> Behavior on
opacity {

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span> enabled:
!root.visible

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span>

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span>
NumberAnimation { duration: Platform.Units.shortDuration }

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span> }

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span>

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span>
onOpacityChanged: {

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span>
<span class="keywordflow">if</span> (opacity === 0) {

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span>
contentLayout.opacity = 0;

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (opacity === 1) {

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span>
contentLayout.opacity = 1;

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span> }

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span> }

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span>

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span>
onImplicitHeightChanged: {

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span> height =
implicitHeight;

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span> }

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span>

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span> contentItem:
Item {

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span> id:
contentLayout

</div>

<div class="line">

<span id="l00262"></span><span class="lineno"> 262</span>

</div>

<div class="line">

<span id="l00263"></span><span class="lineno"> 263</span>
<span class="comment">// Used to defer opacity animation until we know
if InlineMessage was</span>

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span>
<span class="comment">// initialized visible.</span>

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span> complete:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span>

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span> Behavior on
opacity {

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span> enabled:
root.visible && contentLayout.complete

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span>

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span>
SequentialAnimation {

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span>
NumberAnimation { duration: Platform.Units.shortDuration \* 2 }

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span> PropertyAction
{ targets: root; property:
<span class="stringliteral">"\_animating"</span>; value:
<span class="keyword">false</span> }

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span> }

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span> }

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span>

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span>
implicitHeight: {

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span> let
maximumTopHeight = Math.max(label.implicitHeight, icon.implicitHeight,
(root.showCloseButton ? closeButton.implicitHeight : 0))

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span>
<span class="keywordflow">if</span> (atBottom) {

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span>
<span class="keywordflow">return</span> maximumTopHeight +
actionsLayout.implicitHeight + Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span>
<span class="keywordflow">return</span> Math.max(maximumTopHeight,
actionsLayout.implicitHeight)

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span> }

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span> }

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span>

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span>
Accessible.ignored: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span>

</div>

<div class="line">

<span id="l00287"></span><span class="lineno"> 287</span> readonly
<span class="keyword">property</span> real fixedContentWidth:
icon.width + Platform.Units.largeSpacing + Platform.Units.smallSpacing
\* 2 + (root.showCloseButton ? closeButton.width +
Platform.Units.smallSpacing : 0)

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span> readonly
property real remainingWidth: width - fixedContentWidth -
label.implicitWidth

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> 289</span> readonly
property bool multiline: remainingWidth \<= 0 \|\| atBottom

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span> readonly
property bool atBottom: (root.actions.length \> 0) && (label.lineCount
\> 1 \|\| actionsLayout.implicitWidth \> remainingWidth)

</div>

<div class="line">

<span id="l00291"></span><span class="lineno"> 291</span>

</div>

<div class="line">

<span id="l00292"></span><span class="lineno"> 292</span>
Primitives.<a href="classIcon.html" class="code hl_class">Icon</a> {

</div>

<div class="line">

<span id="l00293"></span><span class="lineno"> 293</span> id: icon

</div>

<div class="line">

<span id="l00294"></span><span class="lineno"> 294</span>

</div>

<div class="line">

<span id="l00295"></span><span class="lineno"> 295</span> width:
Platform.Units.iconSizes.smallMedium

</div>

<div class="line">

<span id="l00296"></span><span class="lineno"> 296</span> height:
Platform.Units.iconSizes.smallMedium

</div>

<div class="line">

<span id="l00297"></span><span class="lineno"> 297</span>

</div>

<div class="line">

<span id="l00298"></span><span class="lineno"> 298</span> anchors {

</div>

<div class="line">

<span id="l00299"></span><span class="lineno"> 299</span> left:
parent.left

</div>

<div class="line">

<span id="l00300"></span><span class="lineno"> 300</span> leftMargin:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00301"></span><span class="lineno"> 301</span> topMargin:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00302"></span><span class="lineno"> 302</span> }

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> 303</span>

</div>

<div class="line">

<span id="l00304"></span><span class="lineno"> 304</span> states: \[

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span> State {

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span> name:
<span class="stringliteral">"multi-line"</span>

</div>

<div class="line">

<span id="l00307"></span><span class="lineno"> 307</span> when:
contentLayout.atBottom \|\| label.height \> icon.height \* 1.7

</div>

<div class="line">

<span id="l00308"></span><span class="lineno"> 308</span> AnchorChanges
{

</div>

<div class="line">

<span id="l00309"></span><span class="lineno"> 309</span> target: icon

</div>

<div class="line">

<span id="l00310"></span><span class="lineno"> 310</span> anchors.top:
icon.parent.top

</div>

<div class="line">

<span id="l00311"></span><span class="lineno"> 311</span>
anchors.verticalCenter: undefined

</div>

<div class="line">

<span id="l00312"></span><span class="lineno"> 312</span> }

</div>

<div class="line">

<span id="l00313"></span><span class="lineno"> 313</span> },

</div>

<div class="line">

<span id="l00314"></span><span class="lineno"> 314</span>
<span class="comment">// States are evaluated in the order they are
declared.</span>

</div>

<div class="line">

<span id="l00315"></span><span class="lineno"> 315</span>
<span class="comment">// This is a fallback state.</span>

</div>

<div class="line">

<span id="l00316"></span><span class="lineno"> 316</span> State {

</div>

<div class="line">

<span id="l00317"></span><span class="lineno"> 317</span> name:
<span class="stringliteral">"single-line"</span>

</div>

<div class="line">

<span id="l00318"></span><span class="lineno"> 318</span> when: true

</div>

<div class="line">

<span id="l00319"></span><span class="lineno"> 319</span> AnchorChanges
{

</div>

<div class="line">

<span id="l00320"></span><span class="lineno"> 320</span> target: icon

</div>

<div class="line">

<span id="l00321"></span><span class="lineno"> 321</span> anchors.top:
undefined

</div>

<div class="line">

<span id="l00322"></span><span class="lineno"> 322</span>
anchors.verticalCenter: parent.verticalCenter

</div>

<div class="line">

<span id="l00323"></span><span class="lineno"> 323</span> }

</div>

<div class="line">

<span id="l00324"></span><span class="lineno"> 324</span> }

</div>

<div class="line">

<span id="l00325"></span><span class="lineno"> 325</span> \]

</div>

<div class="line">

<span id="l00326"></span><span class="lineno"> 326</span>

</div>

<div class="line">

<span id="l00327"></span><span class="lineno"> 327</span> source: {

</div>

<div class="line">

<span id="l00328"></span><span class="lineno"> 328</span>
<span class="keywordflow">if</span> (root.icon.name) {

</div>

<div class="line">

<span id="l00329"></span><span class="lineno"> 329</span> return
root.icon.name;

</div>

<div class="line">

<span id="l00330"></span><span class="lineno"> 330</span> }
<span class="keywordflow">else</span> if (root.icon.source) {

</div>

<div class="line">

<span id="l00331"></span><span class="lineno"> 331</span> return
root.icon.source;

</div>

<div class="line">

<span id="l00332"></span><span class="lineno"> 332</span> }

</div>

<div class="line">

<span id="l00333"></span><span class="lineno"> 333</span>

</div>

<div class="line">

<span id="l00334"></span><span class="lineno"> 334</span> switch
(root.type) {

</div>

<div class="line">

<span id="l00335"></span><span class="lineno"> 335</span> case
KirigamiControls.MessageType.Positive:

</div>

<div class="line">

<span id="l00336"></span><span class="lineno"> 336</span> return
<span class="stringliteral">"emblem-success"</span>;

</div>

<div class="line">

<span id="l00337"></span><span class="lineno"> 337</span> case
KirigamiControls.MessageType.Warning:

</div>

<div class="line">

<span id="l00338"></span><span class="lineno"> 338</span> return
<span class="stringliteral">"emblem-warning"</span>;

</div>

<div class="line">

<span id="l00339"></span><span class="lineno"> 339</span> case
KirigamiControls.MessageType.Error:

</div>

<div class="line">

<span id="l00340"></span><span class="lineno"> 340</span> return
<span class="stringliteral">"emblem-error"</span>;

</div>

<div class="line">

<span id="l00341"></span><span class="lineno"> 341</span> default:

</div>

<div class="line">

<span id="l00342"></span><span class="lineno"> 342</span> return
<span class="stringliteral">"emblem-information"</span>;

</div>

<div class="line">

<span id="l00343"></span><span class="lineno"> 343</span> }

</div>

<div class="line">

<span id="l00344"></span><span class="lineno"> 344</span> }

</div>

<div class="line">

<span id="l00345"></span><span class="lineno"> 345</span>

</div>

<div class="line">

<span id="l00346"></span><span class="lineno"> 346</span> color:
root.icon.color

</div>

<div class="line">

<span id="l00347"></span><span class="lineno"> 347</span>

</div>

<div class="line">

<span id="l00348"></span><span class="lineno"> 348</span>
Accessible.ignored: !root.visible

</div>

<div class="line">

<span id="l00349"></span><span class="lineno"> 349</span>
Accessible.name: {

</div>

<div class="line">

<span id="l00350"></span><span class="lineno"> 350</span>
<span class="keywordflow">switch</span> (root.type) {

</div>

<div class="line">

<span id="l00351"></span><span class="lineno"> 351</span>
<span class="keywordflow">case</span>
KirigamiControls.MessageType.Positive:

</div>

<div class="line">

<span id="l00352"></span><span class="lineno"> 352</span>
<span class="keywordflow">return</span>
qsTr(<span class="stringliteral">"Success"</span>);

</div>

<div class="line">

<span id="l00353"></span><span class="lineno"> 353</span>
<span class="keywordflow">case</span>
KirigamiControls.MessageType.Warning:

</div>

<div class="line">

<span id="l00354"></span><span class="lineno"> 354</span>
<span class="keywordflow">return</span>
qsTr(<span class="stringliteral">"Warning"</span>);

</div>

<div class="line">

<span id="l00355"></span><span class="lineno"> 355</span>
<span class="keywordflow">case</span>
KirigamiControls.MessageType.Error:

</div>

<div class="line">

<span id="l00356"></span><span class="lineno"> 356</span>
<span class="keywordflow">return</span>
qsTr(<span class="stringliteral">"Error"</span>);

</div>

<div class="line">

<span id="l00357"></span><span class="lineno"> 357</span>
<span class="keywordflow">default</span>:

</div>

<div class="line">

<span id="l00358"></span><span class="lineno"> 358</span>
<span class="keywordflow">return</span>
qsTr(<span class="stringliteral">"Note"</span>);

</div>

<div class="line">

<span id="l00359"></span><span class="lineno"> 359</span> }

</div>

<div class="line">

<span id="l00360"></span><span class="lineno"> 360</span> }

</div>

<div class="line">

<span id="l00361"></span><span class="lineno"> 361</span> }

</div>

<div class="line">

<span id="l00362"></span><span class="lineno"> 362</span>

</div>

<div class="line">

<span id="l00363"></span><span class="lineno"> 363</span>
KirigamiControls.SelectableLabel {

</div>

<div class="line">

<span id="l00364"></span><span class="lineno"> 364</span> id: label

</div>

<div class="line">

<span id="l00365"></span><span class="lineno"> 365</span>

</div>

<div class="line">

<span id="l00366"></span><span class="lineno"> 366</span> anchors {

</div>

<div class="line">

<span id="l00367"></span><span class="lineno"> 367</span> left:
icon.right

</div>

<div class="line">

<span id="l00368"></span><span class="lineno"> 368</span> leftMargin:
Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00369"></span><span class="lineno"> 369</span> top:
parent.top

</div>

<div class="line">

<span id="l00370"></span><span class="lineno"> 370</span> bottom:
parent.bottom

</div>

<div class="line">

<span id="l00371"></span><span class="lineno"> 371</span> }

</div>

<div class="line">

<span id="l00372"></span><span class="lineno"> 372</span>

</div>

<div class="line">

<span id="l00373"></span><span class="lineno"> 373</span> width:
Math.min(parent.width - parent.fixedContentWidth, implicitWidth)

</div>

<div class="line">

<span id="l00374"></span><span class="lineno"> 374</span>

</div>

<div class="line">

<span id="l00375"></span><span class="lineno"> 375</span> color:
Platform.Theme.textColor

</div>

<div class="line">

<span id="l00376"></span><span class="lineno"> 376</span> wrapMode:
Text.WordWrap

</div>

<div class="line">

<span id="l00377"></span><span class="lineno"> 377</span>

</div>

<div class="line">

<span id="l00378"></span><span class="lineno"> 378</span> text:
root.text

</div>

<div class="line">

<span id="l00379"></span><span class="lineno"> 379</span>

</div>

<div class="line">

<span id="l00380"></span><span class="lineno"> 380</span>
verticalAlignment: Text.AlignVCenter

</div>

<div class="line">

<span id="l00381"></span><span class="lineno"> 381</span>

</div>

<div class="line">

<span id="l00382"></span><span class="lineno"> 382</span>
<span class="comment">// QTBUG-117667 TextEdit (super-type of
SelectableLabel) needs</span>

</div>

<div class="line">

<span id="l00383"></span><span class="lineno"> 383</span>
<span class="comment">// very specific state-management trick so it
doesn't get stuck.</span>

</div>

<div class="line">

<span id="l00384"></span><span class="lineno"> 384</span>
<span class="comment">// State names serve purely as a
description.</span>

</div>

<div class="line">

<span id="l00385"></span><span class="lineno"> 385</span> states: \[

</div>

<div class="line">

<span id="l00386"></span><span class="lineno"> 386</span> State {

</div>

<div class="line">

<span id="l00387"></span><span class="lineno"> 387</span> name:
<span class="stringliteral">"multi-line"</span>

</div>

<div class="line">

<span id="l00388"></span><span class="lineno"> 388</span> when:
contentLayout.multiline

</div>

<div class="line">

<span id="l00389"></span><span class="lineno"> 389</span> AnchorChanges
{

</div>

<div class="line">

<span id="l00390"></span><span class="lineno"> 390</span> target: label

</div>

<div class="line">

<span id="l00391"></span><span class="lineno"> 391</span>
anchors.bottom: undefined

</div>

<div class="line">

<span id="l00392"></span><span class="lineno"> 392</span> }

</div>

<div class="line">

<span id="l00393"></span><span class="lineno"> 393</span>
PropertyChanges {

</div>

<div class="line">

<span id="l00394"></span><span class="lineno"> 394</span> label.height:
label.implicitHeight

</div>

<div class="line">

<span id="l00395"></span><span class="lineno"> 395</span> }

</div>

<div class="line">

<span id="l00396"></span><span class="lineno"> 396</span> }

</div>

<div class="line">

<span id="l00397"></span><span class="lineno"> 397</span> \]

</div>

<div class="line">

<span id="l00398"></span><span class="lineno"> 398</span>

</div>

<div class="line">

<span id="l00399"></span><span class="lineno"> 399</span> onLinkHovered:
link =\> root.linkHovered(link)

</div>

<div class="line">

<span id="l00400"></span><span class="lineno"> 400</span>
onLinkActivated: link =\> root.linkActivated(link)

</div>

<div class="line">

<span id="l00401"></span><span class="lineno"> 401</span>

</div>

<div class="line">

<span id="l00402"></span><span class="lineno"> 402</span>
Accessible.ignored: !root.visible

</div>

<div class="line">

<span id="l00403"></span><span class="lineno"> 403</span> }

</div>

<div class="line">

<span id="l00404"></span><span class="lineno"> 404</span>

</div>

<div class="line">

<span id="l00405"></span><span class="lineno"> 405</span>
KirigamiControls.ActionToolBar {

</div>

<div class="line">

<span id="l00406"></span><span class="lineno"> 406</span> id:
actionsLayout

</div>

<div class="line">

<span id="l00407"></span><span class="lineno"> 407</span>

</div>

<div class="line">

<span id="l00408"></span><span class="lineno"> 408</span> flat:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00409"></span><span class="lineno"> 409</span> actions:
root.actions

</div>

<div class="line">

<span id="l00410"></span><span class="lineno"> 410</span> visible:
root.actions.length \> 0

</div>

<div class="line">

<span id="l00411"></span><span class="lineno"> 411</span>
Accessible.ignored: !visible \|\| !root.visible

</div>

<div class="line">

<span id="l00412"></span><span class="lineno"> 412</span> alignment:
Qt.AlignRight

</div>

<div class="line">

<span id="l00413"></span><span class="lineno"> 413</span>

</div>

<div class="line">

<span id="l00414"></span><span class="lineno"> 414</span> anchors {

</div>

<div class="line">

<span id="l00415"></span><span class="lineno"> 415</span> bottom:
parent.bottom

</div>

<div class="line">

<span id="l00416"></span><span class="lineno"> 416</span> right:
(!contentLayout.atBottom && root.showCloseButton) ? closeButton.left :
parent.right

</div>

<div class="line">

<span id="l00417"></span><span class="lineno"> 417</span> rightMargin:
!contentLayout.atBottom && root.showCloseButton ?
Platform.Units.smallSpacing : 0

</div>

<div class="line">

<span id="l00418"></span><span class="lineno"> 418</span> }

</div>

<div class="line">

<span id="l00419"></span><span class="lineno"> 419</span>

</div>

<div class="line">

<span id="l00420"></span><span class="lineno"> 420</span> width:
Math.min(implicitWidth, parent.width)

</div>

<div class="line">

<span id="l00421"></span><span class="lineno"> 421</span> }

</div>

<div class="line">

<span id="l00422"></span><span class="lineno"> 422</span>

</div>

<div class="line">

<span id="l00423"></span><span class="lineno"> 423</span>
QQC2.ToolButton {

</div>

<div class="line">

<span id="l00424"></span><span class="lineno"> 424</span> id:
closeButton

</div>

<div class="line">

<span id="l00425"></span><span class="lineno"> 425</span>

</div>

<div class="line">

<span id="l00426"></span><span class="lineno"> 426</span> visible:
root.showCloseButton

</div>

<div class="line">

<span id="l00427"></span><span class="lineno"> 427</span>

</div>

<div class="line">

<span id="l00428"></span><span class="lineno"> 428</span> anchors {

</div>

<div class="line">

<span id="l00429"></span><span class="lineno"> 429</span>
verticalCenter: parent.verticalCenter

</div>

<div class="line">

<span id="l00430"></span><span class="lineno"> 430</span> right:
parent.right

</div>

<div class="line">

<span id="l00431"></span><span class="lineno"> 431</span> }

</div>

<div class="line">

<span id="l00432"></span><span class="lineno"> 432</span>

</div>

<div class="line">

<span id="l00433"></span><span class="lineno"> 433</span>
<span class="comment">// Incompatible anchors need to be evaluated in a
given order,</span>

</div>

<div class="line">

<span id="l00434"></span><span class="lineno"> 434</span>
<span class="comment">// which simple declarative bindings cannot
assure</span>

</div>

<div class="line">

<span id="l00435"></span><span class="lineno"> 435</span> states: State
{

</div>

<div class="line">

<span id="l00436"></span><span class="lineno"> 436</span> name:
<span class="stringliteral">"onTop"</span>

</div>

<div class="line">

<span id="l00437"></span><span class="lineno"> 437</span> when:
contentLayout.atBottom

</div>

<div class="line">

<span id="l00438"></span><span class="lineno"> 438</span> AnchorChanges
{

</div>

<div class="line">

<span id="l00439"></span><span class="lineno"> 439</span> target:
closeButton

</div>

<div class="line">

<span id="l00440"></span><span class="lineno"> 440</span> anchors.top:
parent.top

</div>

<div class="line">

<span id="l00441"></span><span class="lineno"> 441</span>
anchors.verticalCenter: undefined

</div>

<div class="line">

<span id="l00442"></span><span class="lineno"> 442</span> }

</div>

<div class="line">

<span id="l00443"></span><span class="lineno"> 443</span> }

</div>

<div class="line">

<span id="l00444"></span><span class="lineno"> 444</span>

</div>

<div class="line">

<span id="l00445"></span><span class="lineno"> 445</span> text:
qsTr(<span class="stringliteral">"Close"</span>)

</div>

<div class="line">

<span id="l00446"></span><span class="lineno"> 446</span> display:
QQC2.ToolButton.IconOnly

</div>

<div class="line">

<span id="l00447"></span><span class="lineno"> 447</span> icon.name:
<span class="stringliteral">"dialog-close"</span>

</div>

<div class="line">

<span id="l00448"></span><span class="lineno"> 448</span>

</div>

<div class="line">

<span id="l00449"></span><span class="lineno"> 449</span> onClicked:
root.visible = false

</div>

<div class="line">

<span id="l00450"></span><span class="lineno"> 450</span>

</div>

<div class="line">

<span id="l00451"></span><span class="lineno"> 451</span>
Accessible.ignored: !root.visible

</div>

<div class="line">

<span id="l00452"></span><span class="lineno"> 452</span> }

</div>

<div class="line">

<span id="l00453"></span><span class="lineno"> 453</span>

</div>

<div class="line">

<span id="l00454"></span><span class="lineno"> 454</span>
Component.onCompleted: complete = true

</div>

<div class="line">

<span id="l00455"></span><span class="lineno"> 455</span> }

</div>

<div class="line">

<span id="l00456"></span><span class="lineno"> 456</span>}

</div>

<div id="aclassIcon_html" class="ttc">

<div class="ttname">

[Icon](classIcon.html)

</div>

<div class="ttdoc">

Class for rendering an icon supporting many different sources.

</div>

<div class="ttdef">

**Definition** [icon.h:45](icon_8h_source.html#l00044)

</div>

</div>

<div id="aclassInlineMessage_html_a8de1df9792863ef4796bcaa951dc32b7"
class="ttc">

<div class="ttname">

[InlineMessage::animating](classInlineMessage.html#a8de1df9792863ef4796bcaa951dc32b7)

</div>

<div class="ttdeci">

bool animating

</div>

<div class="ttdef">

**Definition** [templates/InlineMessage.qml:202](#l00202)

</div>

</div>

<div id="aclassInlineMessage_html_aa77bfc2672bcc26d09a548c37179df56"
class="ttc">

<div class="ttname">

[InlineMessage::actions](classInlineMessage.html#aa77bfc2672bcc26d09a548c37179df56)

</div>

<div class="ttdeci">

listTAction actions

</div>

<div class="ttdef">

**Definition** [templates/InlineMessage.qml:197](#l00197)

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
