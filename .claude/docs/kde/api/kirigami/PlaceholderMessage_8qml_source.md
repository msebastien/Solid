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

PlaceholderMessage.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2020 Nate
Graham \<nate@kde.org\></span>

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
QtQuick.Layouts

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>import
QtQuick.Controls as QQC2

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
org.kde.kirigami.controls as KC

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>import
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> \qmltype PlaceholderMessage</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \brief A placeholder message indicating
that a view is empty.</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> The message comprises a label with text,
an optional explanation below the main text,</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> an optional icon above all the text, and
an optional button below all the text which</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> can be used to easily show the user what
to do next to add content to the view.</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> The explanatory text is selectable and
can contain clickable links. In this latter</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> case, client code must implement an \c
onLinkactivated: signal handler or the links</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> will not work.</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> The top-level component is a
ColumnLayout, so additional components items can</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> simply be added as child items and they
will be positioned sanely.</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> Example usage:</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> Used as a "this view is empty"
message:</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> \qml</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> ListView {</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> id: listView</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> model: \[...\]</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> delegate: \[...\]</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> Kirigami.PlaceholderMessage {</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> anchors.centerIn: parent</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> width: parent.width -
(Kirigami.Units.largeSpacing \* 4)</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> visible: listView.count === 0</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> text: "There are no items in this
list"</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> \endqml</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> Used as a "here's how to proceed"
message:</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \qml</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> ListView {</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> id: listView</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> model: \[...\]</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> delegate: \[...\]</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> Kirigami.PlaceholderMessage {</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> anchors.centerIn: parent</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> width: parent.width -
(Kirigami.Units.largeSpacing \* 4)</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> visible: listView.count === 0</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> text: "Add an item to proceed"</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> helpfulAction: Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> icon.name: "list-add"</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> text: "Add item..."</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> onTriggered: {</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> \[...\]</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"> \[...\]</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
80</span><span class="comment"> \endqml</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> Used as a "there was a problem here"
message:</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> \qml</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"> Kirigami.Page {</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> id: root</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> readonly property bool networkConnected:
\[...\]</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> Kirigami.PlaceholderMessage {</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> anchors.centerIn: parent</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> width: parent.width -
(Kirigami.Units.largeSpacing \* 4)</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> visible: root.networkConnected</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"> icon.name: "network-disconnect"</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno">
97</span><span class="comment"> text: "Unable to load content"</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno">
98</span><span class="comment"> explanation: "Please try again later."
+</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"> " Visit \<a
href='https://foo.com/com'\>this link\</a\> for more details."</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> onLinkActivated: link =\>
Qt.openUrlExternally(link)</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"> \endqml</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
105</span><span class="comment"> Used as a "Here's what you do next"
button:</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno">
106</span><span class="comment"> \qml</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"> Kirigami.Page {</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"> id: root</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> Kirigami.PlaceholderMessage {</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"> anchors.centerIn: parent</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"> width: parent.width -
(Kirigami.Units.largeSpacing \* 4)</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno">
115</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"> visible: root.loading</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"> helpfulAction: Kirigami.Action {</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"> icon.name: "list-add"</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"> text: "Add item..."</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment"> onTriggered: {</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span><span class="comment"> \[...\]</span>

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
125</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><span class="comment"> }</span>

</div>

<div id="foldopen00127" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00127"></span><span class="lineno">
<a href="classPlaceholderMessage.html" class="line">127</a></span><span class="comment">
\endqml</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>ColumnLayout {

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span> id: root

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span> enum Type {

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span> Actionable,

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span> Informational

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span> }

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment">//BEGIN
properties</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno">
139</span><span class="comment"> \qmlproperty enumeration
PlaceholderMessage::type</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno">
140</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno">
141</span><span class="comment"> \brief This property holds the
PlaceholderMessage type.</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
142</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
143</span><span class="comment"> The type of the message. This can
be:</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
144</span><span class="comment"> \list</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="comment"> \li
Kirigami.PlaceholderMessage.Type.Actionable: Makes it more
attention-getting. Useful when the user is expected to interact with the
message.</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="comment"> \li
Kirigami.PlaceholderMessage.Type.Informational: Makes it less prominent.
Useful when the message in only informational.</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="comment"> \endlist</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
<a href="classPlaceholderMessage.html#a9e328d43e2c6757b174fafd4a3900b51"
class="line">148</a></span><span class="comment"> default: if a
helpfulAction is provided this will be of type Actionable otherwise of
type Informational.</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
149</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
150</span><span class="comment"> \since 5.94</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno">
151</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span> property int
type: actionButton.action?.enabled

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span> ?
PlaceholderMessage.Type.Actionable

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span> :
PlaceholderMessage.Type.Informational

</div>

<div class="line">

<span id="l00155"></span><span class="lineno">
155</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno">
156</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00157"></span><span class="lineno">
157</span><span class="comment"> \brief This property holds the text to
show in the placeholder label.</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno">
<a href="classPlaceholderMessage.html#adf30dbb0edab6c36eb566fa4df4a937c"
class="line">158</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno">
159</span><span class="comment"> Optional; if not defined, the message
will have no large text label</span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno">
160</span><span class="comment"> text. If both text and explanation are
omitted, the message will have</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno">
161</span><span class="comment"> no text and only an icon, action
button, and/or other custom content.</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno">
162</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno">
163</span><span class="comment"> \since 5.70</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno">
164</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span> property
string text

</div>

<div class="line">

<span id="l00166"></span><span class="lineno">
166</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno">
167</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno">
168</span><span class="comment"> \brief This property holds the smaller
explanatory text to show below the larger title-style text</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno">
<a href="classPlaceholderMessage.html#a4f8340c4cc8323f962febe438417c3e2"
class="line">169</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno">
170</span><span class="comment"> Useful for providing a user-friendly
explanation on how to proceed.</span>

</div>

<div class="line">

<span id="l00171"></span><span class="lineno">
171</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno">
172</span><span class="comment"> Optional; if not defined, the message
will have no supplementary</span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno">
173</span><span class="comment"> explanatory text.</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno">
174</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno">
175</span><span class="comment"> \since 5.80</span>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno">
176</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span> property
string explanation

</div>

<div class="line">

<span id="l00178"></span><span class="lineno">
178</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00179"></span><span class="lineno">
179</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno">
180</span><span class="comment"> \qmlproperty string
PlaceholderMessage::icon.name</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno">
181</span><span class="comment"> \qmlproperty string
PlaceholderMessage::icon.source</span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno">
182</span><span class="comment"> \qmlproperty int
PlaceholderMessage::icon.width</span>

</div>

<div class="line">

<span id="l00183"></span><span class="lineno">
183</span><span class="comment"> \qmlproperty int
PlaceholderMessage::icon.height</span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno">
184</span><span class="comment"> \qmlproperty color
PlaceholderMessage::icon.color</span>

</div>

<div class="line">

<span id="l00185"></span><span class="lineno">
185</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno">
186</span><span class="comment"> \brief This property provides an icon
to display above the top text label.</span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno">
187</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00188"></span><span class="lineno">
<a href="classPlaceholderMessage.html#ae063cecea338b28974561a1c3938226a"
class="line">188</a></span><span class="comment"> \note It accepts
icon.name and icon.source to set the icon source.</span>

</div>

<div class="line">

<span id="l00189"></span><span class="lineno">
189</span><span class="comment"> It is suggested to use
icon.name.</span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno">
190</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00191"></span><span class="lineno">
191</span><span class="comment"> Optional; if undefined, the message
will have no icon.</span>

</div>

<div class="line">

<span id="l00192"></span><span class="lineno">
192</span><span class="comment"> Falls back to \c undefined if the
specified icon is not valid or cannot</span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno">
193</span><span class="comment"> be loaded.</span>

</div>

<div class="line">

<span id="l00194"></span><span class="lineno">
194</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00195"></span><span class="lineno">
195</span><span class="comment"> \since 5.70</span>

</div>

<div class="line">

<span id="l00196"></span><span class="lineno">
196</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span> property
Primitives.IconPropertiesGroup icon: Primitives.IconPropertiesGroup {

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span> width:
Math.round(Platform.Units.iconSizes.huge \* 1.5)

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span> height:
Math.round(Platform.Units.iconSizes.huge \* 1.5)

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span> color:
Platform.Theme.textColor

</div>

<div class="line">

<span id="l00201"></span><span class="lineno">
<a href="classPlaceholderMessage.html#a17af9a42a037454a4d4e67689d169fc7"
class="line">201</a></span> }

</div>

<div class="line">

<span id="l00202"></span><span class="lineno">
202</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00203"></span><span class="lineno">
203</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00204"></span><span class="lineno">
204</span><span class="comment"> \qmlproperty QtQuick.Controls.Action
PlaceholderMessage::helpfulAction</span>

</div>

<div class="line">

<span id="l00205"></span><span class="lineno">
205</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00206"></span><span class="lineno">
206</span><span class="comment"> \brief This property holds an action
that helps the user proceed.</span>

</div>

<div class="line">

<span id="l00207"></span><span class="lineno">
207</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00208"></span><span class="lineno">
208</span><span class="comment"> Typically used to guide the user to the
next step for adding</span>

</div>

<div class="line">

<span id="l00209"></span><span class="lineno">
<a href="classPlaceholderMessage.html#a64150821b1782b240589012e5552d8fa"
class="line">209</a></span><span class="comment"> content or items to an
empty view.</span>

</div>

<div class="line">

<span id="l00210"></span><span class="lineno">
210</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00211"></span><span class="lineno">
211</span><span class="comment"> Optional; if undefined, no button will
appear below the text label.</span>

</div>

<div class="line">

<span id="l00212"></span><span class="lineno">
212</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00213"></span><span class="lineno">
213</span><span class="comment"> \since 5.70</span>

</div>

<div class="line">

<span id="l00214"></span><span class="lineno">
214</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span> property alias
helpfulAction: actionButton.action

</div>

<div class="line">

<span id="l00216"></span><span class="lineno">
<a href="classPlaceholderMessage.html#a87d2cdcd71239e2f7586d032f5066f26"
class="line">216</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00217"></span><span class="lineno">
217</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00218"></span><span class="lineno">
218</span><span class="comment"> \qmlproperty string
PlaceholderMessage::hoveredLink</span>

</div>

<div class="line">

<span id="l00219"></span><span class="lineno">
219</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00220"></span><span class="lineno">
220</span><span class="comment"> This property holds the link embedded
in the explanatory message text that</span>

</div>

<div class="line">

<span id="l00221"></span><span class="lineno">
221</span><span class="comment"> the user is hovering over.</span>

</div>

<div class="line">

<span id="l00222"></span><span class="lineno">
222</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00223"></span><span class="lineno">
<a href="classPlaceholderMessage.html#a349415568681c6cace09623f2cee041d"
class="line">223</a></span> readonly property alias hoveredLink:
label.hoveredLink

</div>

<div class="line">

<span id="l00224"></span><span class="lineno">
224</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00225"></span><span class="lineno">
225</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00226"></span><span class="lineno">
226</span><span class="comment"> This signal is emitted when a link is
hovered in the explanatory message</span>

</div>

<div class="line">

<span id="l00227"></span><span class="lineno">
227</span><span class="comment"> text.</span>

</div>

<div class="line">

<span id="l00228"></span><span class="lineno">
228</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00229"></span><span class="lineno">
229</span><span class="comment"> \a link The hovered link.</span>

</div>

<div class="line">

<span id="l00230"></span><span class="lineno">
230</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span> signal
linkHovered(string link)

</div>

</div>

<div class="line">

<span id="l00232"></span><span class="lineno">
232</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00233"></span><span class="lineno">
233</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00234"></span><span class="lineno">
234</span><span class="comment"> This signal is emitted when a link is
clicked or tapped in the explanatory</span>

</div>

<div class="line">

<span id="l00235"></span><span class="lineno">
235</span><span class="comment"> message text.</span>

</div>

<div class="line">

<span id="l00236"></span><span class="lineno">
236</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00237"></span><span class="lineno">
237</span><span class="comment"> \a link The clicked or tapped
link.</span>

</div>

<div class="line">

<span id="l00238"></span><span class="lineno">
238</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span> signal
linkActivated(string link)

</div>

<div class="line">

<span id="l00240"></span><span class="lineno">
240</span><span class="comment">//END properties</span>

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span>

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span> spacing:
Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span>

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span>
Component.onCompleted: \_announce();

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span>
onVisibleChanged: {

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span> \_announce();

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span> }

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span> function
\_announce()

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span> {

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span>
<span class="keywordflow">if</span> (visible && Accessible.announce) {

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span>
<span class="comment">// Accessible.announce was added in Qt
6.8.0</span>

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span>
<span class="keywordflow">if</span> (root.text.length \> 0)

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span>
Accessible.announce(root.text);

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span>
<span class="keywordflow">if</span> (root.explanation.length \> 0)

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span>
Accessible.announce(root.explanation);

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span> }

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span> }

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span>

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span>
Primitives.Icon {

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span> visible:
source !== undefined

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span> opacity:
root.type === <a href="classPlaceholderMessage.html"
class="code hl_class">PlaceholderMessage</a>.Type.Actionable ? 1 : 0.75

</div>

<div class="line">

<span id="l00262"></span><span class="lineno"> 262</span>

</div>

<div class="line">

<span id="l00263"></span><span class="lineno"> 263</span>
Layout.alignment: Qt.AlignHCenter

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span>
Layout.preferredWidth: root.icon.width

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span>
Layout.preferredHeight: root.icon.height

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span>

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span> color:
root.icon.color

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span>

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span> source: {

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span>
<span class="keywordflow">if</span> (root.icon.source?.length \> 0) {

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span>
<span class="keywordflow">return</span> root.icon.source

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (root.icon.name.length \> 0) {

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span>
<span class="keywordflow">return</span> root.icon.name

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span> }

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span>
<span class="keywordflow">return</span> undefined

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span> }

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span> }

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span>

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span> KC.Heading {

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span> text:
root.text

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span> visible:
text.length \> 0

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span>

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span> type:
KC.Heading.Primary

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span> opacity:
root.type === <a href="classPlaceholderMessage.html"
class="code hl_class">PlaceholderMessage</a>.Type.Actionable ? 1 : 0.75

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span>

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span>

</div>

<div class="line">

<span id="l00287"></span><span class="lineno"> 287</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span>
horizontalAlignment: Qt.AlignHCenter

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> 289</span>
verticalAlignment: Qt.AlignVCenter

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span>

</div>

<div class="line">

<span id="l00291"></span><span class="lineno"> 291</span> wrapMode:
Text.Wrap

</div>

<div class="line">

<span id="l00292"></span><span class="lineno"> 292</span> }

</div>

<div class="line">

<span id="l00293"></span><span class="lineno"> 293</span>

</div>

<div class="line">

<span id="l00294"></span><span class="lineno"> 294</span>
KC.SelectableLabel {

</div>

<div class="line">

<span id="l00295"></span><span class="lineno"> 295</span> id: label

</div>

<div class="line">

<span id="l00296"></span><span class="lineno"> 296</span>

</div>

<div class="line">

<span id="l00297"></span><span class="lineno"> 297</span> text:
root.explanation

</div>

<div class="line">

<span id="l00298"></span><span class="lineno"> 298</span> visible:
root.explanation.length \> 0

</div>

<div class="line">

<span id="l00299"></span><span class="lineno"> 299</span> opacity:
root.type === <a href="classPlaceholderMessage.html"
class="code hl_class">PlaceholderMessage</a>.Type.Actionable ? 1 : 0.75

</div>

<div class="line">

<span id="l00300"></span><span class="lineno"> 300</span>

</div>

<div class="line">

<span id="l00301"></span><span class="lineno"> 301</span>
horizontalAlignment: Qt.AlignHCenter

</div>

<div class="line">

<span id="l00302"></span><span class="lineno"> 302</span> wrapMode:
Text.Wrap

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> 303</span>

</div>

<div class="line">

<span id="l00304"></span><span class="lineno"> 304</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span>

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span> onLinkHovered:
link =\> root.linkHovered(link)

</div>

<div class="line">

<span id="l00307"></span><span class="lineno"> 307</span>
onLinkActivated: link =\> root.linkActivated(link)

</div>

<div class="line">

<span id="l00308"></span><span class="lineno"> 308</span> }

</div>

<div class="line">

<span id="l00309"></span><span class="lineno"> 309</span>

</div>

<div class="line">

<span id="l00310"></span><span class="lineno"> 310</span> QQC2.Button {

</div>

<div class="line">

<span id="l00311"></span><span class="lineno"> 311</span> id:
actionButton

</div>

<div class="line">

<span id="l00312"></span><span class="lineno"> 312</span>

</div>

<div class="line">

<span id="l00313"></span><span class="lineno"> 313</span>
Layout.alignment: Qt.AlignHCenter

</div>

<div class="line">

<span id="l00314"></span><span class="lineno"> 314</span>
Layout.topMargin: Platform.Units.gridUnit

</div>

<div class="line">

<span id="l00315"></span><span class="lineno"> 315</span>
Layout.maximumWidth: implicitWidth

</div>

<div class="line">

<span id="l00316"></span><span class="lineno"> 316</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00317"></span><span class="lineno"> 317</span>

</div>

<div class="line">

<span id="l00318"></span><span class="lineno"> 318</span> visible:
action?.enabled ?? <span class="keyword">false</span>

</div>

<div class="line">

<span id="l00319"></span><span class="lineno"> 319</span> }

</div>

<div class="line">

<span id="l00320"></span><span class="lineno"> 320</span>}

</div>

<div id="aclassPlaceholderMessage_html" class="ttc">

<div class="ttname">

[PlaceholderMessage](classPlaceholderMessage.html)

</div>

<div class="ttdoc">

A placeholder message indicating that a view is empty.

</div>

<div class="ttdef">

**Definition** [PlaceholderMessage.qml:127](#l00127)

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
