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

columnview.h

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2019 Marco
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
7</span><span class="preprocessor">\#pragma once</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="preprocessor">\#include \<QObject\></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="preprocessor">\#include \<QPointer\></span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="preprocessor">\#include \<QQuickItem\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="preprocessor">\#include \<QVariant\></span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="keyword">class </span>ContentItem;

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="keyword">class
</span><a href="classColumnView.html" class="code hl_class">ColumnView</a>;

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="keyword">class </span>ScrollIntentionEvent :
<span class="keyword">public</span> QObject

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span>{

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span> Q_OBJECT

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span>
Q_PROPERTY(QPointF delta MEMBER delta CONSTANT FINAL)

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>
Q_PROPERTY(<span class="keywordtype">bool</span> accepted MEMBER
accepted FINAL)

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>
ScrollIntentionEvent()

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span> {

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> }

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span>
~ScrollIntentionEvent()<span class="keyword"> override</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="keyword"> </span>{

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> }

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> QPointF delta;

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>
<span class="keywordtype">bool</span> accepted =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>};

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="keyword">class </span>ColumnViewAttached :
<span class="keyword">public</span> QObject

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>{

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> Q_OBJECT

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
39</span><span class="comment"> \* \qmlattachedproperty int
ColumnView::index</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> \* The index position of the column in
the view, starting from 0</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>
Q_PROPERTY(<span class="keywordtype">int</span> index READ index WRITE
setIndex NOTIFY indexChanged FINAL)

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> \* \qmlattachedproperty bool
ColumnView::fillWidth</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> \* If true, the column will expand to
take the whole viewport space minus reservedSpace</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
Q_PROPERTY(<span class="keywordtype">bool</span> fillWidth READ
fillWidth WRITE setFillWidth NOTIFY fillWidthChanged FINAL)

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> \* \qmlattachedproperty real
ColumnView::reservedSpace</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> \* When a column is fillWidth, it will
keep reservedSpace amount of pixels from going to fill the full viewport
width</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
Q_PROPERTY(qreal reservedSpace READ reservedSpace WRITE setReservedSpace
NOTIFY reservedSpaceChanged FINAL)

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> \* \qmlattachedproperty real
ColumnView::minimumWidth</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> \* When a column is
interactiveResizeEnabled, when resizing manually it will bound</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> \* the column size between minimumWidth
and maximumWidth</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> \* \since 6.16</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>
Q_PROPERTY(qreal minimumWidth READ minimumWidth WRITE setMinimumWidth
NOTIFY minimumWidthChanged FINAL)

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> \* \qmlattachedproperty real
ColumnView::preferredWidth</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> \* When we are in DynamicColumns mode,
the columns will be resized to preferredWidth.</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \* When the column is resized with the
mouse, this property will be updated by the drag</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> \* And will always be between
minimumWidth and maximumWidth</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> \* \since 6.16</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>
Q_PROPERTY(qreal preferredWidth READ preferredWidth WRITE
setPreferredWidth NOTIFY preferredWidthChanged FINAL)

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> \* \qmlattachedproperty real
ColumnView::maximumWidth</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> \* When a column is
interactiveResizeEnabled, when resizing manually it will bound</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> \* the column size between minimumWidth
and maximumWidth</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"> \* \since 6.16</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
Q_PROPERTY(qreal maximumWidth READ maximumWidth WRITE setMaximumWidth
NOTIFY maximumWidthChanged FINAL)

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> \* \qmlattachedproperty bool
ColumnView::preventStealing</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> \* Like the same property of MouseArea,
when this is true, the column view won't</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> \* try to manage events by itself when
filtering from a child, not</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
95</span><span class="comment"> \* disturbing user interaction</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno">
96</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>
Q_PROPERTY(<span class="keywordtype">bool</span> preventStealing READ
preventStealing WRITE setPreventStealing NOTIFY preventStealingChanged
FINAL)

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> \* \qmlattachedproperty bool
ColumnView::pinned</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> \* If true the page will never go out
of view, but will stay either</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"> \* at the right or left side of the
ColumnView</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>
Q_PROPERTY(<span class="keywordtype">bool</span> pinned READ isPinned
WRITE setPinned NOTIFY pinnedChanged FINAL)

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> \* \qmlattachedproperty ColumnView
ColumnView::view</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"> \* \readonly</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"> \* The view this column belongs
to</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
Q_PROPERTY(ColumnView \*view READ view NOTIFY viewChanged FINAL)

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"> \* \qmlattachedproperty bool
ColumnView::inViewport</span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"> \* \readonly</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"> \* True if this column is at least
partly visible in the ColumnView's viewport.</span>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"> \* \since 5.77</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>
Q_PROPERTY(<span class="keywordtype">bool</span> inViewport READ
inViewport NOTIFY inViewportChanged FINAL)

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno">
125</span><span class="comment"> \* \qmlattachedproperty bool
ColumnView::interactiveResizeEnabled</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno">
126</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno">
127</span><span class="comment"> \* True if this column supports
interactive resize with mouse.</span>

</div>

<div class="line">

<span id="l00128"></span><span class="lineno">
128</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno">
129</span><span class="comment"> \* If the sizes should be saved and
restored on application startup,</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno">
130</span><span class="comment"> \* it is the application responsibility
to implement this, for instance exposing</span>

</div>

<div class="line">

<span id="l00131"></span><span class="lineno">
131</span><span class="comment"> \* and object with properties for the
desired column widths which</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno">
132</span><span class="comment"> \* reads and writes to the config. at
the main Component.onCompleted of the</span>

</div>

<div class="line">

<span id="l00133"></span><span class="lineno">
133</span><span class="comment"> \* ApplicationWindow root Item it will
apply the preferred sizes of the desired pages.</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno">
134</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno">
135</span><span class="comment"> \* The property will be written at
interactiveResizingChanged signal handler.</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno">
136</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno">
137</span><span class="comment"> \* \since 6.16</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno">
138</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>
Q_PROPERTY(<span class="keywordtype">bool</span>
interactiveResizeEnabled READ interactiveResizeEnabled WRITE
setInteractiveResizeEnabled NOTIFY interactiveResizeEnabledChanged)

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno">
142</span><span class="comment"> \* \qmlattachedproperty bool
ColumnView::interactiveResizing</span>

</div>

<div class="line">

<span id="l00143"></span><span class="lineno">
143</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00144"></span><span class="lineno">
144</span><span class="comment"> \* True when the user is actively
resizing a column with the mouse.</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno">
145</span><span class="comment"> \* If the application wants to write
the column sizes to config,</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno">
146</span><span class="comment"> \* it can sync to some global object
property at interactiveResizingChanged:</span>

</div>

<div class="line">

<span id="l00147"></span><span class="lineno">
147</span><span class="comment"> \* \qml</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
148</span><span class="comment"> \*
Kirigami.ColumnView.onInteractiveResizingChanged: {</span>

</div>

<div class="line">

<span id="l00149"></span><span class="lineno">
149</span><span class="comment"> \* if
(!Kirigami.ColumnView.interactiveResizing) {</span>

</div>

<div class="line">

<span id="l00150"></span><span class="lineno">
150</span><span class="comment"> \* myAppObject.leftColumnWidth =
page.implicitWidth;</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno">
151</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00152"></span><span class="lineno">
152</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00153"></span><span class="lineno">
153</span><span class="comment"> \* \endqml</span>

</div>

<div class="line">

<span id="l00154"></span><span class="lineno">
154</span><span class="comment"> \* \since 6.16</span>

</div>

<div class="line">

<span id="l00155"></span><span class="lineno">
155</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>
Q_PROPERTY(<span class="keywordtype">bool</span> interactiveResizing
READ interactiveResizing WRITE setInteractiveResizing NOTIFY
interactiveResizingChanged)

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno">
159</span><span class="comment"> \* \qmlattachedproperty Item
ColumnView::globalHeader</span>

</div>

<div class="line">

<span id="l00160"></span><span class="lineno">
160</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>
Q_PROPERTY(QQuickItem \*globalHeader READ globalHeader WRITE
setGlobalHeader NOTIFY globalHeaderChanged FINAL)

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno">
164</span><span class="comment"> \* \qmlattachedproperty Item
ColumnView::globalFooter</span>

</div>

<div class="line">

<span id="l00165"></span><span class="lineno">
165</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>
Q_PROPERTY(QQuickItem \*globalFooter READ globalFooter WRITE
setGlobalFooter NOTIFY globalFooterChanged FINAL)

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>

</div>

<div class="line">

<span id="l00168"></span><span class="lineno">
168</span><span class="keyword">public</span>:

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>
ColumnViewAttached(QObject \*parent =
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>
~ColumnViewAttached() <span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span>
<span class="keywordtype">void</span>
setIndex(<span class="keywordtype">int</span> index);

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>
<span class="keywordtype">int</span> index()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span>
<span class="keywordtype">void</span>
setFillWidth(<span class="keywordtype">bool</span> fill);

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span>
<span class="keywordtype">bool</span> fillWidth()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span> qreal
reservedSpace() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span>
<span class="keywordtype">void</span> setReservedSpace(qreal space);

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span> qreal
minimumWidth() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>
<span class="keywordtype">void</span> setMinimumWidth(qreal space);

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span> qreal
preferredWidth() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span>
<span class="keywordtype">void</span> setPreferredWidth(qreal space);

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span>

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span> qreal
maximumWidth() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span>
<span class="keywordtype">void</span> setMaximumWidth(qreal space);

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span> ColumnView
\*view();

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span>
<span class="keywordtype">void</span> setView(ColumnView \*view);

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span>

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span>
<span class="comment">// Private API, not for QML use</span>

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span> QQuickItem
\*originalParent() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span>
<span class="keywordtype">void</span> setOriginalParent(QQuickItem
\*parent);

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span>

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span>
<span class="keywordtype">bool</span> shouldDeleteOnRemove()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span>
<span class="keywordtype">void</span>
setShouldDeleteOnRemove(<span class="keywordtype">bool</span> del);

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span>

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>
<span class="keywordtype">bool</span> preventStealing()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span>
<span class="keywordtype">void</span>
setPreventStealing(<span class="keywordtype">bool</span> prevent);

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span>
<span class="keywordtype">bool</span> isPinned()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span>
<span class="keywordtype">void</span>
setPinned(<span class="keywordtype">bool</span> pinned);

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span>

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span>
<span class="keywordtype">bool</span> inViewport()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span>
<span class="keywordtype">void</span>
setInViewport(<span class="keywordtype">bool</span> inViewport);

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span>

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span>
<span class="keywordtype">bool</span> interactiveResizeEnabled()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span>
<span class="keywordtype">void</span>
setInteractiveResizeEnabled(<span class="keywordtype">bool</span>
interactive);

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span>

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span>
<span class="keywordtype">bool</span> interactiveResizing()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span>
<span class="keywordtype">void</span>
setInteractiveResizing(<span class="keywordtype">bool</span>
interactive);

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span>

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span> QQuickItem
\*globalHeader() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span>
<span class="keywordtype">void</span> setGlobalHeader(QQuickItem
\*header);

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span>

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span> QQuickItem
\*globalFooter() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span>
<span class="keywordtype">void</span> setGlobalFooter(QQuickItem
\*footer);

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span>

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>Q_SIGNALS:

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span>
<span class="keywordtype">void</span> indexChanged();

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span>
<span class="keywordtype">void</span> fillWidthChanged();

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span>
<span class="keywordtype">void</span> reservedSpaceChanged();

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span>
<span class="keywordtype">void</span> minimumWidthChanged();

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>
<span class="keywordtype">void</span> preferredWidthChanged();

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span>
<span class="keywordtype">void</span> maximumWidthChanged();

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span>
<span class="keywordtype">void</span> viewChanged();

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span>
<span class="keywordtype">void</span> preventStealingChanged();

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span>
<span class="keywordtype">void</span> pinnedChanged();

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span>
<span class="keywordtype">void</span>
scrollIntention(ScrollIntentionEvent \*event);

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span>
<span class="keywordtype">void</span> inViewportChanged();

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span>
<span class="keywordtype">void</span> interactiveResizeEnabledChanged();

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span>
<span class="keywordtype">void</span> interactiveResizingChanged();

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span>
<span class="keywordtype">void</span> globalHeaderChanged(QQuickItem
\*oldHeader, QQuickItem \*newHeader);

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span>
<span class="keywordtype">void</span> globalFooterChanged(QQuickItem
\*oldFooter, QQuickItem \*newFooter);

</div>

<div class="line">

<span id="l00237"></span><span class="lineno"> 237</span>

</div>

<div class="line">

<span id="l00238"></span><span class="lineno">
238</span><span class="keyword">private</span>:

</div>

<div class="line">

<span id="l00239"></span><span class="lineno"> 239</span>
<span class="keywordtype">int</span> m_index = -1;

</div>

<div class="line">

<span id="l00240"></span><span class="lineno"> 240</span>
<span class="keywordtype">bool</span> m_fillWidth =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span> qreal
m_reservedSpace = 0;

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span> qreal
m_minimumWidth = -1;

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span> qreal
m_preferredWidth = -1;

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span> qreal
m_maximumWidth = -1;

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span>
QPointer\<ColumnView\> m_view;

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span>
QPointer\<QQuickItem\> m_originalParent;

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span>
<span class="keywordtype">bool</span> m_customFillWidth =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span>
<span class="keywordtype">bool</span> m_customReservedSpace =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span>
<span class="keywordtype">bool</span> m_shouldDeleteOnRemove =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span>
<span class="keywordtype">bool</span> m_preventStealing =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span>
<span class="keywordtype">bool</span> m_pinned =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span>
<span class="keywordtype">bool</span> m_inViewport =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span>
<span class="keywordtype">bool</span> m_interactiveResizeEnabled =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span>
<span class="keywordtype">bool</span> m_interactiveResizing =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span>
QPointer\<QQuickItem\> m_globalHeader;

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span>
QPointer\<QQuickItem\> m_globalFooter;

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span>};

</div>

<div class="line">

<span id="l00258"></span><span class="lineno">
258</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00259"></span><span class="lineno">
259</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00260"></span><span class="lineno">
260</span><span class="comment"> \* \qmltype ColumnView</span>

</div>

<div class="line">

<span id="l00261"></span><span class="lineno">
261</span><span class="comment"> \* \inqmlmodule
org.kde.kirigami.layouts</span>

</div>

<div class="line">

<span id="l00262"></span><span class="lineno">
262</span><span class="comment"> \* \inherits Item</span>

</div>

<div class="line">

<span id="l00263"></span><span class="lineno">
263</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00264"></span><span class="lineno">
264</span><span class="comment"> \* \brief A container that lays out
items horizontally in a row.</span>

</div>

<div class="line">

<span id="l00265"></span><span class="lineno">
265</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00266"></span><span class="lineno">
266</span><span class="comment"> \* When not all items fit in the
ColumnView, it will behave like a Flickable and will be a scrollable
view which shows only a determined number of columns.</span>

</div>

<div class="line">

<span id="l00267"></span><span class="lineno">
267</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00268"></span><span class="lineno">
268</span><span class="comment"> \* The columns can either all have the
same fixed size (recommended),</span>

</div>

<div class="line">

<span id="l00269"></span><span class="lineno">
269</span><span class="comment"> \* size themselves with implicitWidth,
or automatically expand to take all the available width: by default the
last column will always be the expanding one.</span>

</div>

<div class="line">

<span id="l00270"></span><span class="lineno">
270</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00271"></span><span class="lineno">
271</span><span class="comment"> \* Items inside the ColumnView can
access info of the view and set layouting hints via the ColumnView
attached property.</span>

</div>

<div class="line">

<span id="l00272"></span><span class="lineno">
272</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00273"></span><span class="lineno">
273</span><span class="comment"> \* This is the base for the
implementation of PageRow.</span>

</div>

<div class="line">

<span id="l00274"></span><span class="lineno">
274</span><span class="comment"> \* \since 2.7</span>

</div>

<div class="line">

<span id="l00275"></span><span class="lineno">
275</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00276" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00276"></span><span class="lineno">
<a href="classColumnView.html" class="line">276</a></span><span class="keyword">class
</span>ColumnView : <span class="keyword">public</span> QQuickItem

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span>{

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span> Q_OBJECT

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span> QML_ELEMENT

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span>
QML_ATTACHED(ColumnViewAttached)

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span>

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00283"></span><span class="lineno">
283</span><span class="comment"> \* \qmlproperty enumeration
ColumnView::columnResizeMode</span>

</div>

<div class="line">

<span id="l00284"></span><span class="lineno">
284</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00285"></span><span class="lineno">
285</span><span class="comment"> \* The strategy to follow while
automatically resizing the columns</span>

</div>

<div class="line">

<span id="l00286"></span><span class="lineno">
286</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00287"></span><span class="lineno">
287</span><span class="comment"> \* \qmlenumeratorsfrom
ColumnView::ColumnResizeMode</span>

</div>

<div class="line">

<span id="l00288"></span><span class="lineno">
288</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00289"></span><span class="lineno">
289</span><span class="comment"> \* The default is FixedColumns.</span>

</div>

<div class="line">

<span id="l00290"></span><span class="lineno">
290</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00291"></span><span class="lineno">
<a href="classColumnView.html#ab6f43d383f23d5c2703e380253f6cb5f"
class="line">291</a></span>
Q_PROPERTY(<a href="classColumnView.html#aaf94770a1a88d4f6659598409b14299e"
class="code hl_enumeration">ColumnResizeMode</a>
<a href="classColumnView.html#ab6f43d383f23d5c2703e380253f6cb5f"
class="code hl_property">columnResizeMode</a> READ
<a href="classColumnView.html#ab6f43d383f23d5c2703e380253f6cb5f"
class="code hl_property">columnResizeMode</a> WRITE setColumnResizeMode
NOTIFY columnResizeModeChanged FINAL)

</div>

<div class="line">

<span id="l00292"></span><span class="lineno">
292</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00293"></span><span class="lineno">
293</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00294"></span><span class="lineno">
294</span><span class="comment"> \* \qmlproperty real
ColumnView::columnWidth</span>

</div>

<div class="line">

<span id="l00295"></span><span class="lineno">
295</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00296"></span><span class="lineno">
296</span><span class="comment"> \* The width of all columns when
columnResizeMode is FixedColumns</span>

</div>

<div class="line">

<span id="l00297"></span><span class="lineno">
297</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00298"></span><span class="lineno">
<a href="classColumnView.html#a995d13cfc763b980d86d740e7e07fc4f"
class="line">298</a></span> Q_PROPERTY(qreal
<a href="classColumnView.html#a995d13cfc763b980d86d740e7e07fc4f"
class="code hl_property">columnWidth</a> READ
<a href="classColumnView.html#a995d13cfc763b980d86d740e7e07fc4f"
class="code hl_property">columnWidth</a> WRITE setColumnWidth NOTIFY
columnWidthChanged FINAL)

</div>

<div class="line">

<span id="l00299"></span><span class="lineno">
299</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00300"></span><span class="lineno">
300</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00301"></span><span class="lineno">
301</span><span class="comment"> \* \qmlproperty int
ColumnView::count</span>

</div>

<div class="line">

<span id="l00302"></span><span class="lineno">
302</span><span class="comment"> \* \readonly</span>

</div>

<div class="line">

<span id="l00303"></span><span class="lineno">
303</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00304"></span><span class="lineno">
304</span><span class="comment"> \* How many columns this view
contains</span>

</div>

<div class="line">

<span id="l00305"></span><span class="lineno">
305</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00306"></span><span class="lineno">
<a href="classColumnView.html#a7285f0dcaba938b295e88b2fbd3899aa"
class="line">306</a></span>
Q_PROPERTY(<span class="keywordtype">int</span>
<a href="classColumnView.html#a7285f0dcaba938b295e88b2fbd3899aa"
class="code hl_property">count</a> READ
<a href="classColumnView.html#a7285f0dcaba938b295e88b2fbd3899aa"
class="code hl_property">count</a> NOTIFY countChanged FINAL)

</div>

<div class="line">

<span id="l00307"></span><span class="lineno">
307</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00308"></span><span class="lineno">
308</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00309"></span><span class="lineno">
309</span><span class="comment"> \* \qmlproperty int
ColumnView::currentIndex</span>

</div>

<div class="line">

<span id="l00310"></span><span class="lineno">
310</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00311"></span><span class="lineno">
311</span><span class="comment"> \* The position of the currently active
column. The current column will also have keyboard focus</span>

</div>

<div class="line">

<span id="l00312"></span><span class="lineno">
312</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00313"></span><span class="lineno">
<a href="classColumnView.html#a4c3b07207020d9a3d8817902556c1082"
class="line">313</a></span>
Q_PROPERTY(<span class="keywordtype">int</span>
<a href="classColumnView.html#a4c3b07207020d9a3d8817902556c1082"
class="code hl_property">currentIndex</a> READ
<a href="classColumnView.html#a4c3b07207020d9a3d8817902556c1082"
class="code hl_property">currentIndex</a> WRITE setCurrentIndex NOTIFY
currentIndexChanged FINAL)

</div>

<div class="line">

<span id="l00314"></span><span class="lineno">
314</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00315"></span><span class="lineno">
315</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00316"></span><span class="lineno">
316</span><span class="comment"> \* \qmlproperty Item
ColumnView::currentItem</span>

</div>

<div class="line">

<span id="l00317"></span><span class="lineno">
317</span><span class="comment"> \* \readonly</span>

</div>

<div class="line">

<span id="l00318"></span><span class="lineno">
318</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00319"></span><span class="lineno">
319</span><span class="comment"> \* The currently active column. The
current column will also have keyboard focus</span>

</div>

<div class="line">

<span id="l00320"></span><span class="lineno">
320</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00321"></span><span class="lineno">
<a href="classColumnView.html#a9e65342b72219eed9fa582dcbd8cb199"
class="line">321</a></span> Q_PROPERTY(QQuickItem
\*<a href="classColumnView.html#a9e65342b72219eed9fa582dcbd8cb199"
class="code hl_property">currentItem</a> READ
<a href="classColumnView.html#a9e65342b72219eed9fa582dcbd8cb199"
class="code hl_property">currentItem</a> NOTIFY currentItemChanged
FINAL)

</div>

<div class="line">

<span id="l00322"></span><span class="lineno">
322</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00323"></span><span class="lineno">
323</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00324"></span><span class="lineno">
324</span><span class="comment"> \* \qmlproperty Item
ColumnView::contentItem</span>

</div>

<div class="line">

<span id="l00325"></span><span class="lineno">
325</span><span class="comment"> \* \readonly</span>

</div>

<div class="line">

<span id="l00326"></span><span class="lineno">
326</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00327"></span><span class="lineno">
327</span><span class="comment"> \* The main content item of this view:
it's the parent of the column items</span>

</div>

<div class="line">

<span id="l00328"></span><span class="lineno">
328</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00329"></span><span class="lineno">
<a href="classColumnView.html#a48d969346d02b4936ba322248dfbb9df"
class="line">329</a></span> Q_PROPERTY(QQuickItem
\*<a href="classColumnView.html#a48d969346d02b4936ba322248dfbb9df"
class="code hl_property">contentItem</a> READ
<a href="classColumnView.html#a48d969346d02b4936ba322248dfbb9df"
class="code hl_property">contentItem</a> CONSTANT FINAL)

</div>

<div class="line">

<span id="l00330"></span><span class="lineno">
330</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00331"></span><span class="lineno">
331</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00332"></span><span class="lineno">
332</span><span class="comment"> \* \qmlproperty real
ColumnView::contentX</span>

</div>

<div class="line">

<span id="l00333"></span><span class="lineno">
333</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00334"></span><span class="lineno">
334</span><span class="comment"> \* The value of the horizontal scroll
of the view, in pixels</span>

</div>

<div class="line">

<span id="l00335"></span><span class="lineno">
335</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00336"></span><span class="lineno">
<a href="classColumnView.html#a9f76ac086056cb803ff3b3fb6b300138"
class="line">336</a></span> Q_PROPERTY(qreal
<a href="classColumnView.html#a9f76ac086056cb803ff3b3fb6b300138"
class="code hl_property">contentX</a> READ
<a href="classColumnView.html#a9f76ac086056cb803ff3b3fb6b300138"
class="code hl_property">contentX</a> WRITE setContentX NOTIFY
contentXChanged FINAL)

</div>

<div class="line">

<span id="l00337"></span><span class="lineno">
337</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00338"></span><span class="lineno">
338</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00339"></span><span class="lineno">
339</span><span class="comment"> \* \qmlproperty real
ColumnView::contentWidth</span>

</div>

<div class="line">

<span id="l00340"></span><span class="lineno">
340</span><span class="comment"> \* \readonly</span>

</div>

<div class="line">

<span id="l00341"></span><span class="lineno">
341</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00342"></span><span class="lineno">
342</span><span class="comment"> \* The compound width of all columns in
the view</span>

</div>

<div class="line">

<span id="l00343"></span><span class="lineno">
343</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00344"></span><span class="lineno">
<a href="classColumnView.html#ac65602c500ccffadbcc249fa00adee1f"
class="line">344</a></span> Q_PROPERTY(qreal
<a href="classColumnView.html#ac65602c500ccffadbcc249fa00adee1f"
class="code hl_property">contentWidth</a> READ
<a href="classColumnView.html#ac65602c500ccffadbcc249fa00adee1f"
class="code hl_property">contentWidth</a> NOTIFY contentWidthChanged
FINAL)

</div>

<div class="line">

<span id="l00345"></span><span class="lineno">
345</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00346"></span><span class="lineno">
346</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00347"></span><span class="lineno">
347</span><span class="comment"> \* \qmlproperty real
ColumnView::topPadding</span>

</div>

<div class="line">

<span id="l00348"></span><span class="lineno">
348</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00349"></span><span class="lineno">
349</span><span class="comment"> \* The padding this will have at the
top</span>

</div>

<div class="line">

<span id="l00350"></span><span class="lineno">
350</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00351"></span><span class="lineno">
<a href="classColumnView.html#a7143b1064876e9b13917074ab73c18c2"
class="line">351</a></span> Q_PROPERTY(qreal
<a href="classColumnView.html#a7143b1064876e9b13917074ab73c18c2"
class="code hl_property">topPadding</a> READ
<a href="classColumnView.html#a7143b1064876e9b13917074ab73c18c2"
class="code hl_property">topPadding</a> WRITE setTopPadding NOTIFY
topPaddingChanged FINAL)

</div>

<div class="line">

<span id="l00352"></span><span class="lineno">
352</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00353"></span><span class="lineno">
353</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00354"></span><span class="lineno">
354</span><span class="comment"> \* \qmlproperty real
ColumnView::bottomPadding</span>

</div>

<div class="line">

<span id="l00355"></span><span class="lineno">
355</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00356"></span><span class="lineno">
356</span><span class="comment"> \* The padding this will have at the
bottom</span>

</div>

<div class="line">

<span id="l00357"></span><span class="lineno">
357</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00358"></span><span class="lineno">
<a href="classColumnView.html#ab46e5b4ef9c5dbc59b808a19331509a0"
class="line">358</a></span> Q_PROPERTY(qreal
<a href="classColumnView.html#ab46e5b4ef9c5dbc59b808a19331509a0"
class="code hl_property">bottomPadding</a> READ
<a href="classColumnView.html#ab46e5b4ef9c5dbc59b808a19331509a0"
class="code hl_property">bottomPadding</a> WRITE setBottomPadding NOTIFY
bottomPaddingChanged FINAL)

</div>

<div class="line">

<span id="l00359"></span><span class="lineno">
359</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00360"></span><span class="lineno">
360</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00361"></span><span class="lineno">
361</span><span class="comment"> \* \qmlproperty int
ColumnView::scrollDuration</span>

</div>

<div class="line">

<span id="l00362"></span><span class="lineno">
362</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00363"></span><span class="lineno">
363</span><span class="comment"> \* The duration for scrolling
animations</span>

</div>

<div class="line">

<span id="l00364"></span><span class="lineno">
364</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00365"></span><span class="lineno">
<a href="classColumnView.html#aba42d955c58e79b65cacf4e3d75f247d"
class="line">365</a></span>
Q_PROPERTY(<span class="keywordtype">int</span>
<a href="classColumnView.html#aba42d955c58e79b65cacf4e3d75f247d"
class="code hl_property">scrollDuration</a> READ
<a href="classColumnView.html#aba42d955c58e79b65cacf4e3d75f247d"
class="code hl_property">scrollDuration</a> WRITE setScrollDuration
NOTIFY scrollDurationChanged FINAL)

</div>

<div class="line">

<span id="l00366"></span><span class="lineno">
366</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00367"></span><span class="lineno">
367</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00368"></span><span class="lineno">
368</span><span class="comment"> \* \qmlproperty bool
ColumnView::separatorVisible</span>

</div>

<div class="line">

<span id="l00369"></span><span class="lineno">
369</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00370"></span><span class="lineno">
370</span><span class="comment"> \* True if columns should be visually
separated by a separator line</span>

</div>

<div class="line">

<span id="l00371"></span><span class="lineno">
371</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00372"></span><span class="lineno">
<a href="classColumnView.html#aeff9803970fe3c9d0b24191fccb8db89"
class="line">372</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span>
<a href="classColumnView.html#aeff9803970fe3c9d0b24191fccb8db89"
class="code hl_property">separatorVisible</a> READ
<a href="classColumnView.html#aeff9803970fe3c9d0b24191fccb8db89"
class="code hl_property">separatorVisible</a> WRITE setSeparatorVisible
NOTIFY separatorVisibleChanged FINAL)

</div>

<div class="line">

<span id="l00373"></span><span class="lineno">
373</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00374"></span><span class="lineno">
374</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00375"></span><span class="lineno">
375</span><span class="comment"> \* \qmlproperty list\<QtObject\>
ColumnView::visibleItems</span>

</div>

<div class="line">

<span id="l00376"></span><span class="lineno">
376</span><span class="comment"> \* \readonly</span>

</div>

<div class="line">

<span id="l00377"></span><span class="lineno">
377</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00378"></span><span class="lineno">
378</span><span class="comment"> \* The list of all visible column items
that are at least partially in the viewport at any given moment</span>

</div>

<div class="line">

<span id="l00379"></span><span class="lineno">
379</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00380"></span><span class="lineno">
<a href="classColumnView.html#a9ac3385823de1e5f350daac2f70b14bb"
class="line">380</a></span> Q_PROPERTY(QList\<QQuickItem \*\>
<a href="classColumnView.html#a9ac3385823de1e5f350daac2f70b14bb"
class="code hl_property">visibleItems</a> READ
<a href="classColumnView.html#a9ac3385823de1e5f350daac2f70b14bb"
class="code hl_property">visibleItems</a> NOTIFY visibleItemsChanged
FINAL)

</div>

<div class="line">

<span id="l00381"></span><span class="lineno">
381</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00382"></span><span class="lineno">
382</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00383"></span><span class="lineno">
383</span><span class="comment"> \* \qmlproperty Item
ColumnView::leadingVisibleItem</span>

</div>

<div class="line">

<span id="l00384"></span><span class="lineno">
384</span><span class="comment"> \* \readonly</span>

</div>

<div class="line">

<span id="l00385"></span><span class="lineno">
385</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00386"></span><span class="lineno">
386</span><span class="comment"> \* The first of visibleItems provided
from convenience</span>

</div>

<div class="line">

<span id="l00387"></span><span class="lineno">
387</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00388"></span><span class="lineno">
<a href="classColumnView.html#ae6052544b813fc360c9c470a238c8289"
class="line">388</a></span> Q_PROPERTY(QQuickItem
\*<a href="classColumnView.html#ae6052544b813fc360c9c470a238c8289"
class="code hl_property">leadingVisibleItem</a> READ
<a href="classColumnView.html#ae6052544b813fc360c9c470a238c8289"
class="code hl_property">leadingVisibleItem</a> NOTIFY
leadingVisibleItemChanged FINAL)

</div>

<div class="line">

<span id="l00389"></span><span class="lineno">
389</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00390"></span><span class="lineno">
390</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00391"></span><span class="lineno">
391</span><span class="comment"> \* \qmlproperty Item
ColumnView::trailingVisibleItem</span>

</div>

<div class="line">

<span id="l00392"></span><span class="lineno">
392</span><span class="comment"> \* \readonly</span>

</div>

<div class="line">

<span id="l00393"></span><span class="lineno">
393</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00394"></span><span class="lineno">
394</span><span class="comment"> \* The last of visibleItems provided
from convenience</span>

</div>

<div class="line">

<span id="l00395"></span><span class="lineno">
395</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00396"></span><span class="lineno">
<a href="classColumnView.html#a635e157840722a9e4fae53aaf5f80c57"
class="line">396</a></span> Q_PROPERTY(QQuickItem
\*<a href="classColumnView.html#a635e157840722a9e4fae53aaf5f80c57"
class="code hl_property">trailingVisibleItem</a> READ
<a href="classColumnView.html#a635e157840722a9e4fae53aaf5f80c57"
class="code hl_property">trailingVisibleItem</a> NOTIFY
trailingVisibleItemChanged FINAL)

</div>

<div class="line">

<span id="l00397"></span><span class="lineno"> 397</span>

</div>

<div class="line">

<span id="l00398"></span><span class="lineno"> 398</span>
<span class="comment">// Properties to make it similar to
Flickable</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00399"></span><span class="lineno">
399</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00400"></span><span class="lineno">
400</span><span class="comment"> \* \qmlproperty bool
ColumnView::dragging</span>

</div>

<div class="line">

<span id="l00401"></span><span class="lineno">
401</span><span class="comment"> \* \readonly</span>

</div>

<div class="line">

<span id="l00402"></span><span class="lineno">
402</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00403"></span><span class="lineno">
403</span><span class="comment"> \* True when the user is dragging
around with touch gestures the view contents</span>

</div>

<div class="line">

<span id="l00404"></span><span class="lineno">
404</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00405"></span><span class="lineno">
<a href="classColumnView.html#abe422a2f9ef3883660bb1cc28371318c"
class="line">405</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span>
<a href="classColumnView.html#abe422a2f9ef3883660bb1cc28371318c"
class="code hl_property">dragging</a> READ
<a href="classColumnView.html#abe422a2f9ef3883660bb1cc28371318c"
class="code hl_property">dragging</a> NOTIFY draggingChanged FINAL)

</div>

<div class="line">

<span id="l00406"></span><span class="lineno">
406</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00407"></span><span class="lineno">
407</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00408"></span><span class="lineno">
408</span><span class="comment"> \* \qmlproperty bool
ColumnView::moving</span>

</div>

<div class="line">

<span id="l00409"></span><span class="lineno">
409</span><span class="comment"> \* \readonly</span>

</div>

<div class="line">

<span id="l00410"></span><span class="lineno">
410</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00411"></span><span class="lineno">
411</span><span class="comment"> \* True both when the user is dragging
around with touch gestures the view contents or the view is
animating</span>

</div>

<div class="line">

<span id="l00412"></span><span class="lineno">
412</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00413"></span><span class="lineno">
<a href="classColumnView.html#a228f3a81dbc8872a6192071b45fe5373"
class="line">413</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span>
<a href="classColumnView.html#a228f3a81dbc8872a6192071b45fe5373"
class="code hl_property">moving</a> READ
<a href="classColumnView.html#a228f3a81dbc8872a6192071b45fe5373"
class="code hl_property">moving</a> NOTIFY movingChanged FINAL)

</div>

<div class="line">

<span id="l00414"></span><span class="lineno">
414</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00415"></span><span class="lineno">
415</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00416"></span><span class="lineno">
416</span><span class="comment"> \* \qmlproperty bool
ColumnView::interactive</span>

</div>

<div class="line">

<span id="l00417"></span><span class="lineno">
417</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00418"></span><span class="lineno">
418</span><span class="comment"> \* True if it supports moving the
contents by dragging</span>

</div>

<div class="line">

<span id="l00419"></span><span class="lineno">
419</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00420"></span><span class="lineno">
<a href="classColumnView.html#aef0283f72dee7a0b47b9e2652f19bf54"
class="line">420</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span>
<a href="classColumnView.html#aef0283f72dee7a0b47b9e2652f19bf54"
class="code hl_property">interactive</a> READ
<a href="classColumnView.html#aef0283f72dee7a0b47b9e2652f19bf54"
class="code hl_property">interactive</a> WRITE setInteractive NOTIFY
interactiveChanged FINAL)

</div>

<div class="line">

<span id="l00421"></span><span class="lineno">
421</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00422"></span><span class="lineno">
422</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00423"></span><span class="lineno">
423</span><span class="comment"> \* \deprecated \qmlproperty bool
ColumnView::acceptsMouse</span>

</div>

<div class="line">

<span id="l00424"></span><span class="lineno">
424</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00425"></span><span class="lineno">
425</span><span class="comment"> \* This property is deprecated and
doesn't have any effect</span>

</div>

<div class="line">

<span id="l00426"></span><span class="lineno">
426</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00427"></span><span class="lineno">
<a href="classColumnView.html#ad5445d93b4a33dd1491cca1287cdb700"
class="line">427</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span>
<a href="classColumnView.html#ad5445d93b4a33dd1491cca1287cdb700"
class="code hl_property">acceptsMouse</a> READ
<a href="classColumnView.html#ad5445d93b4a33dd1491cca1287cdb700"
class="code hl_property">acceptsMouse</a> WRITE setAcceptsMouse NOTIFY
acceptsMouseChanged FINAL)

</div>

<div class="line">

<span id="l00428"></span><span class="lineno"> 428</span>

</div>

<div class="line">

<span id="l00429"></span><span class="lineno"> 429</span>
<span class="comment">// Default
properties</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00430"></span><span class="lineno">
430</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00431"></span><span class="lineno">
431</span><span class="comment"> \* \qmlproperty list\<Item\>
ColumnView::contentChildren</span>

</div>

<div class="line">

<span id="l00432"></span><span class="lineno">
432</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00433"></span><span class="lineno">
433</span><span class="comment"> \* Every column item the view
contains</span>

</div>

<div class="line">

<span id="l00434"></span><span class="lineno">
434</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00435"></span><span class="lineno">
<a href="classColumnView.html#a1f4edad7a5125d25ce9955a14ab0f1d3"
class="line">435</a></span> Q_PROPERTY(QQmlListProperty\<QQuickItem\>
<a href="classColumnView.html#a1f4edad7a5125d25ce9955a14ab0f1d3"
class="code hl_property">contentChildren</a> READ
<a href="classColumnView.html#a1f4edad7a5125d25ce9955a14ab0f1d3"
class="code hl_property">contentChildren</a> NOTIFY
contentChildrenChanged FINAL)<span class="comment"></span>

</div>

<div class="line">

<span id="l00436"></span><span class="lineno">
436</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00437"></span><span class="lineno">
437</span><span class="comment"> \* \qmlproperty list\<QtObject\>
ColumnView::contentData</span>

</div>

<div class="line">

<span id="l00438"></span><span class="lineno">
438</span><span class="comment"> \* \qmldefault</span>

</div>

<div class="line">

<span id="l00439"></span><span class="lineno">
439</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00440"></span><span class="lineno">
440</span><span class="comment"> \* every item declared inside the view,
both visual and non-visual items</span>

</div>

<div class="line">

<span id="l00441"></span><span class="lineno">
441</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00442"></span><span class="lineno">
<a href="classColumnView.html#a2af033fd7df09ab144e022a8ecafab99"
class="line">442</a></span> Q_PROPERTY(QQmlListProperty\<QObject\>
<a href="classColumnView.html#a2af033fd7df09ab144e022a8ecafab99"
class="code hl_property">contentData</a> READ
<a href="classColumnView.html#a2af033fd7df09ab144e022a8ecafab99"
class="code hl_property">contentData</a> FINAL)

</div>

<div class="line">

<span id="l00443"></span><span class="lineno">
443</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00444"></span><span class="lineno">
444</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00445"></span><span class="lineno">
445</span><span class="comment"> \* \qmlproperty string
ColumnView::savedState</span>

</div>

<div class="line">

<span id="l00446"></span><span class="lineno">
446</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00447"></span><span class="lineno">
447</span><span class="comment"> \* A JSon serialization of the columns
widths.</span>

</div>

<div class="line">

<span id="l00448"></span><span class="lineno">
448</span><span class="comment"> \* When columnResizeMode is
DynamicColumns, columns can be resized via mouse.</span>

</div>

<div class="line">

<span id="l00449"></span><span class="lineno">
449</span><span class="comment"> \* When this is the case, the sizes
should be saved and restored on application startup.</span>

</div>

<div class="line">

<span id="l00450"></span><span class="lineno">
450</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00451"></span><span class="lineno">
451</span><span class="comment"> \* Example code for saving and restore,
assuming that the application exposes a singleton</span>

</div>

<div class="line">

<span id="l00452"></span><span class="lineno">
452</span><span class="comment"> \* called App that has a
"columnViewState" property that reads and writes to the config
file:</span>

</div>

<div class="line">

<span id="l00453"></span><span class="lineno">
453</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00454"></span><span class="lineno">
454</span><span class="comment"> \* \qml</span>

</div>

<div class="line">

<span id="l00455"></span><span class="lineno">
455</span><span class="comment"> \* Component.onCompleted:
pageStack.columnView.savedState = App.columnViewState;</span>

</div>

<div class="line">

<span id="l00456"></span><span class="lineno">
456</span><span class="comment"> \* columnView.onSavedStateChanged:
{</span>

</div>

<div class="line">

<span id="l00457"></span><span class="lineno">
457</span><span class="comment"> \* App.columnViewState =
pageStack.columnView.savedState;</span>

</div>

<div class="line">

<span id="l00458"></span><span class="lineno">
458</span><span class="comment"> \* }</span>

</div>

<div class="line">

<span id="l00459"></span><span class="lineno">
459</span><span class="comment"> \* \endqml</span>

</div>

<div class="line">

<span id="l00460"></span><span class="lineno">
460</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00461"></span><span class="lineno">
<a href="classColumnView.html#a103a70cfc214fe7b1cb09f34608390de"
class="line">461</a></span> Q_PROPERTY(QString
<a href="classColumnView.html#a103a70cfc214fe7b1cb09f34608390de"
class="code hl_property">savedState</a> READ
<a href="classColumnView.html#a103a70cfc214fe7b1cb09f34608390de"
class="code hl_property">savedState</a> WRITE setSavedState NOTIFY
savedStateChanged)

</div>

<div class="line">

<span id="l00462"></span><span class="lineno"> 462</span>

</div>

<div class="line">

<span id="l00463"></span><span class="lineno"> 463</span>
Q_CLASSINFO(<span class="stringliteral">"DefaultProperty"</span>,
<span class="stringliteral">"contentData"</span>)

</div>

<div class="line">

<span id="l00464"></span><span class="lineno"> 464</span>

</div>

<div class="line">

<span id="l00465"></span><span class="lineno">
465</span>public:<span class="comment"></span>

</div>

<div class="line">

<span id="l00466"></span><span class="lineno">
466</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00467"></span><span class="lineno">
467</span><span class="comment"> \* \value FixedColumns Every column is
fixed at the same width of the columnWidth property</span>

</div>

<div class="line">

<span id="l00468"></span><span class="lineno">
468</span><span class="comment"> \* \value DynamicColumns Columns take
their width from their implicitWidth</span>

</div>

<div class="line">

<span id="l00469"></span><span class="lineno">
469</span><span class="comment"> \* \value SingleColumn Only one column
at a time is shown, as wide as the viewport, eventual reservedSpace on
the column's attached property is ignored</span>

</div>

<div class="line">

<span id="l00470"></span><span class="lineno">
470</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00471" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00471"></span><span class="lineno">
<a href="classColumnView.html#aaf94770a1a88d4f6659598409b14299e"
class="line">471</a></span> enum
<a href="classColumnView.html#aaf94770a1a88d4f6659598409b14299e"
class="code hl_enumeration">ColumnResizeMode</a> {

</div>

<div class="line">

<span id="l00472"></span><span class="lineno"> 472</span> FixedColumns =
0,

</div>

<div class="line">

<span id="l00473"></span><span class="lineno"> 473</span>
DynamicColumns,

</div>

<div class="line">

<span id="l00474"></span><span class="lineno"> 474</span> SingleColumn,

</div>

<div class="line">

<span id="l00475"></span><span class="lineno"> 475</span> };

</div>

</div>

<div class="line">

<span id="l00476"></span><span class="lineno"> 476</span>
Q_ENUM(<a href="classColumnView.html#aaf94770a1a88d4f6659598409b14299e"
class="code hl_enumeration">ColumnResizeMode</a>)

</div>

<div class="line">

<span id="l00477"></span><span class="lineno"> 477</span>

</div>

<div class="line">

<span id="l00478"></span><span class="lineno"> 478</span>
<a href="classColumnView.html" class="code hl_class">ColumnView</a>(QQuickItem
\*parent = <span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00479"></span><span class="lineno"> 479</span>
<a href="classColumnView.html" class="code hl_class">~ColumnView</a>()
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00480"></span><span class="lineno"> 480</span>

</div>

<div class="line">

<span id="l00481"></span><span class="lineno"> 481</span>
<span class="comment">// QML property accessors</span>

</div>

<div class="line">

<span id="l00482"></span><span class="lineno"> 482</span>
<a href="classColumnView.html#aaf94770a1a88d4f6659598409b14299e"
class="code hl_enumeration">ColumnResizeMode</a>
<a href="classColumnView.html#ab6f43d383f23d5c2703e380253f6cb5f"
class="code hl_property">columnResizeMode</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00483"></span><span class="lineno"> 483</span>
<span class="keywordtype">void</span>
setColumnResizeMode(<a href="classColumnView.html#aaf94770a1a88d4f6659598409b14299e"
class="code hl_enumeration">ColumnResizeMode</a> mode);

</div>

<div class="line">

<span id="l00484"></span><span class="lineno"> 484</span>

</div>

<div class="line">

<span id="l00485"></span><span class="lineno"> 485</span> qreal
<a href="classColumnView.html#a995d13cfc763b980d86d740e7e07fc4f"
class="code hl_property">columnWidth</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00486"></span><span class="lineno"> 486</span>
<span class="keywordtype">void</span> setColumnWidth(qreal width);

</div>

<div class="line">

<span id="l00487"></span><span class="lineno"> 487</span>

</div>

<div class="line">

<span id="l00488"></span><span class="lineno"> 488</span>
<span class="keywordtype">int</span>
<a href="classColumnView.html#a4c3b07207020d9a3d8817902556c1082"
class="code hl_property">currentIndex</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00489"></span><span class="lineno"> 489</span>
<span class="keywordtype">void</span>
setCurrentIndex(<span class="keywordtype">int</span> index);

</div>

<div class="line">

<span id="l00490"></span><span class="lineno"> 490</span>

</div>

<div class="line">

<span id="l00491"></span><span class="lineno"> 491</span>
<span class="keywordtype">int</span>
<a href="classColumnView.html#aba42d955c58e79b65cacf4e3d75f247d"
class="code hl_property">scrollDuration</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00492"></span><span class="lineno"> 492</span>
<span class="keywordtype">void</span>
setScrollDuration(<span class="keywordtype">int</span> duration);

</div>

<div class="line">

<span id="l00493"></span><span class="lineno"> 493</span>

</div>

<div class="line">

<span id="l00494"></span><span class="lineno"> 494</span>
<span class="keywordtype">bool</span>
<a href="classColumnView.html#aeff9803970fe3c9d0b24191fccb8db89"
class="code hl_property">separatorVisible</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00495"></span><span class="lineno"> 495</span>
<span class="keywordtype">void</span>
setSeparatorVisible(<span class="keywordtype">bool</span> visible);

</div>

<div class="line">

<span id="l00496"></span><span class="lineno"> 496</span>

</div>

<div class="line">

<span id="l00497"></span><span class="lineno"> 497</span>
<span class="keywordtype">int</span>
<a href="classColumnView.html#a7285f0dcaba938b295e88b2fbd3899aa"
class="code hl_property">count</a>() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00498"></span><span class="lineno"> 498</span>

</div>

<div class="line">

<span id="l00499"></span><span class="lineno"> 499</span> qreal
<a href="classColumnView.html#a7143b1064876e9b13917074ab73c18c2"
class="code hl_property">topPadding</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00500"></span><span class="lineno"> 500</span>
<span class="keywordtype">void</span> setTopPadding(qreal padding);

</div>

<div class="line">

<span id="l00501"></span><span class="lineno"> 501</span>

</div>

<div class="line">

<span id="l00502"></span><span class="lineno"> 502</span> qreal
<a href="classColumnView.html#ab46e5b4ef9c5dbc59b808a19331509a0"
class="code hl_property">bottomPadding</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00503"></span><span class="lineno"> 503</span>
<span class="keywordtype">void</span> setBottomPadding(qreal padding);

</div>

<div class="line">

<span id="l00504"></span><span class="lineno"> 504</span>

</div>

<div class="line">

<span id="l00505"></span><span class="lineno"> 505</span> QQuickItem
\*<a href="classColumnView.html#a9e65342b72219eed9fa582dcbd8cb199"
class="code hl_property">currentItem</a>();

</div>

<div class="line">

<span id="l00506"></span><span class="lineno"> 506</span>

</div>

<div class="line">

<span id="l00507"></span><span class="lineno"> 507</span>
QList\<QQuickItem \*\>
<a href="classColumnView.html#a9ac3385823de1e5f350daac2f70b14bb"
class="code hl_property">visibleItems</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00508"></span><span class="lineno"> 508</span> QQuickItem
\*<a href="classColumnView.html#ae6052544b813fc360c9c470a238c8289"
class="code hl_property">leadingVisibleItem</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00509"></span><span class="lineno"> 509</span> QQuickItem
\*<a href="classColumnView.html#a635e157840722a9e4fae53aaf5f80c57"
class="code hl_property">trailingVisibleItem</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00510"></span><span class="lineno"> 510</span>

</div>

<div class="line">

<span id="l00511"></span><span class="lineno"> 511</span> QQuickItem
\*<a href="classColumnView.html#a48d969346d02b4936ba322248dfbb9df"
class="code hl_property">contentItem</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00512"></span><span class="lineno"> 512</span>

</div>

<div class="line">

<span id="l00513"></span><span class="lineno"> 513</span>
QQmlListProperty\<QQuickItem\>
<a href="classColumnView.html#a1f4edad7a5125d25ce9955a14ab0f1d3"
class="code hl_property">contentChildren</a>();

</div>

<div class="line">

<span id="l00514"></span><span class="lineno"> 514</span>
QQmlListProperty\<QObject\>
<a href="classColumnView.html#a2af033fd7df09ab144e022a8ecafab99"
class="code hl_property">contentData</a>();

</div>

<div class="line">

<span id="l00515"></span><span class="lineno"> 515</span>

</div>

<div class="line">

<span id="l00516"></span><span class="lineno"> 516</span>
<span class="keywordtype">bool</span>
<a href="classColumnView.html#abe422a2f9ef3883660bb1cc28371318c"
class="code hl_property">dragging</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00517"></span><span class="lineno"> 517</span>
<span class="keywordtype">bool</span>
<a href="classColumnView.html#a228f3a81dbc8872a6192071b45fe5373"
class="code hl_property">moving</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00518"></span><span class="lineno"> 518</span> qreal
<a href="classColumnView.html#ac65602c500ccffadbcc249fa00adee1f"
class="code hl_property">contentWidth</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00519"></span><span class="lineno"> 519</span>

</div>

<div class="line">

<span id="l00520"></span><span class="lineno"> 520</span> qreal
<a href="classColumnView.html#a9f76ac086056cb803ff3b3fb6b300138"
class="code hl_property">contentX</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00521"></span><span class="lineno"> 521</span>
<span class="keywordtype">void</span> setContentX(qreal x)
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00522"></span><span class="lineno"> 522</span>

</div>

<div class="line">

<span id="l00523"></span><span class="lineno"> 523</span>
<span class="keywordtype">bool</span>
<a href="classColumnView.html#aef0283f72dee7a0b47b9e2652f19bf54"
class="code hl_property">interactive</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00524"></span><span class="lineno"> 524</span>
<span class="keywordtype">void</span>
setInteractive(<span class="keywordtype">bool</span>
<a href="classColumnView.html#aef0283f72dee7a0b47b9e2652f19bf54"
class="code hl_property">interactive</a>);

</div>

<div class="line">

<span id="l00525"></span><span class="lineno"> 525</span>

</div>

<div class="line">

<span id="l00526"></span><span class="lineno"> 526</span>
<span class="keywordtype">bool</span>
<a href="classColumnView.html#ad5445d93b4a33dd1491cca1287cdb700"
class="code hl_property">acceptsMouse</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00527"></span><span class="lineno"> 527</span>
<span class="keywordtype">void</span>
setAcceptsMouse(<span class="keywordtype">bool</span> accepts);

</div>

<div class="line">

<span id="l00528"></span><span class="lineno">
528</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00529"></span><span class="lineno">
529</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00530"></span><span class="lineno">
530</span><span class="comment"> \* \qmlmethod Item ColumnView::get(int
index)</span>

</div>

<div class="line">

<span id="l00531"></span><span class="lineno">
531</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00532"></span><span class="lineno">
532</span><span class="comment"> \* \brief This method gets the item at
index, if available</span>

</div>

<div class="line">

<span id="l00533"></span><span class="lineno">
533</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00534"></span><span class="lineno">
534</span><span class="comment"> \* Note that if an invalid index is
passed (either negative or greater</span>

</div>

<div class="line">

<span id="l00535"></span><span class="lineno">
535</span><span class="comment"> \* then depth - 1) nullptr will be
returned</span>

</div>

<div class="line">

<span id="l00536"></span><span class="lineno">
536</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00537"></span><span class="lineno">
537</span><span class="comment"> \* \a index The index of the item to
get.</span>

</div>

<div class="line">

<span id="l00538"></span><span class="lineno">
538</span><span class="comment"> \* \since 6.16</span>

</div>

<div class="line">

<span id="l00539"></span><span class="lineno">
539</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00540"></span><span class="lineno"> 540</span> Q_INVOKABLE
QQuickItem
\*<a href="classColumnView.html#aa0b64d5fa59a79539581aad99b7c9c3b"
class="code hl_function">get</a>(<span class="keywordtype">int</span>
index);

</div>

<div class="line">

<span id="l00541"></span><span class="lineno">
541</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00542"></span><span class="lineno">
542</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00543"></span><span class="lineno">
543</span><span class="comment"> \* \qmlmethod Item ColumnView::pop(var
item)</span>

</div>

<div class="line">

<span id="l00544"></span><span class="lineno">
544</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00545"></span><span class="lineno">
545</span><span class="comment"> \* \brief This method removes all the
items after the specified item or</span>

</div>

<div class="line">

<span id="l00546"></span><span class="lineno">
546</span><span class="comment"> \* index from the view and returns the
last item that was removed.</span>

</div>

<div class="line">

<span id="l00547"></span><span class="lineno">
547</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00548"></span><span class="lineno">
548</span><span class="comment"> \* Note that if the passed value is
neither of the values said below, it</span>

</div>

<div class="line">

<span id="l00549"></span><span class="lineno">
549</span><span class="comment"> \* will return a nullptr.</span>

</div>

<div class="line">

<span id="l00550"></span><span class="lineno">
550</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00551"></span><span class="lineno">
551</span><span class="comment"> \* \a item the item to remove. It can
be an item, index or not defined</span>

</div>

<div class="line">

<span id="l00552"></span><span class="lineno">
552</span><span class="comment"> \* in which case it will pop the last
item.</span>

</div>

<div class="line">

<span id="l00553"></span><span class="lineno">
553</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00554"></span><span class="lineno"> 554</span> Q_INVOKABLE
QQuickItem
\*<a href="classColumnView.html#a9d1ecb5a4a3e7f612048404d0d1ee5f2"
class="code hl_function">pop</a>(<span class="keyword">const</span>
QVariant &item);

</div>

<div class="line">

<span id="l00555"></span><span class="lineno">
555</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00556"></span><span class="lineno">
556</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00557"></span><span class="lineno">
557</span><span class="comment"> \* \brief This method removes all the
items after the specified item from</span>

</div>

<div class="line">

<span id="l00558"></span><span class="lineno">
558</span><span class="comment"> \* the view and returns the last item
that was removed.</span>

</div>

<div class="line">

<span id="l00559"></span><span class="lineno">
559</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00560"></span><span class="lineno">
560</span><span class="comment"> \* \sa ::removeItem()</span>

</div>

<div class="line">

<span id="l00561"></span><span class="lineno">
561</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00562"></span><span class="lineno">
562</span><span class="comment"> \* \a the item where the iteration
should stop at</span>

</div>

<div class="line">

<span id="l00563"></span><span class="lineno">
563</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00564"></span><span class="lineno">
564</span><span class="comment"> \* Returns the last item that has been
removed</span>

</div>

<div class="line">

<span id="l00565"></span><span class="lineno">
565</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00566"></span><span class="lineno"> 566</span> QQuickItem
\*<a href="classColumnView.html#a9d1ecb5a4a3e7f612048404d0d1ee5f2"
class="code hl_function">pop</a>(QQuickItem \*item);

</div>

<div class="line">

<span id="l00567"></span><span class="lineno">
567</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00568"></span><span class="lineno">
568</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00569"></span><span class="lineno">
569</span><span class="comment"> \* \brief This method removes all the
items after the specified position</span>

</div>

<div class="line">

<span id="l00570"></span><span class="lineno">
570</span><span class="comment"> \* from the view and returns the last
item that was removed.</span>

</div>

<div class="line">

<span id="l00571"></span><span class="lineno">
571</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00572"></span><span class="lineno">
572</span><span class="comment"> \* It starts iterating from the last
item to the first item calling</span>

</div>

<div class="line">

<span id="l00573"></span><span class="lineno">
573</span><span class="comment"> \* removeItem() for each of them until
it reaches the specified position.</span>

</div>

<div class="line">

<span id="l00574"></span><span class="lineno">
574</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00575"></span><span class="lineno">
575</span><span class="comment"> \* \sa removeItem()</span>

</div>

<div class="line">

<span id="l00576"></span><span class="lineno">
576</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00577"></span><span class="lineno">
577</span><span class="comment"> \* \a index the position where the
iteration should stop at</span>

</div>

<div class="line">

<span id="l00578"></span><span class="lineno">
578</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00579"></span><span class="lineno">
579</span><span class="comment"> \* Returnss the last item that has been
removed</span>

</div>

<div class="line">

<span id="l00580"></span><span class="lineno">
580</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00581"></span><span class="lineno"> 581</span> QQuickItem
\*<a href="classColumnView.html#a9d1ecb5a4a3e7f612048404d0d1ee5f2"
class="code hl_function">pop</a>(<span class="keywordtype">int</span>
index);

</div>

<div class="line">

<span id="l00582"></span><span class="lineno">
582</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00583"></span><span class="lineno">
583</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00584"></span><span class="lineno">
584</span><span class="comment"> \* \qmlmethod Item
ColumnView::pop()</span>

</div>

<div class="line">

<span id="l00585"></span><span class="lineno">
585</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00586"></span><span class="lineno">
586</span><span class="comment"> \* \brief This method removes the last
item from the view and returns it.</span>

</div>

<div class="line">

<span id="l00587"></span><span class="lineno">
587</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00588"></span><span class="lineno">
588</span><span class="comment"> \* This method calls removeItem() on
the last item.</span>

</div>

<div class="line">

<span id="l00589"></span><span class="lineno">
589</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00590"></span><span class="lineno">
590</span><span class="comment"> \* \sa removeItem()</span>

</div>

<div class="line">

<span id="l00591"></span><span class="lineno">
591</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00592"></span><span class="lineno">
592</span><span class="comment"> \* Returns the removed item</span>

</div>

<div class="line">

<span id="l00593"></span><span class="lineno">
593</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00594"></span><span class="lineno"> 594</span> Q_INVOKABLE
QQuickItem
\*<a href="classColumnView.html#a9d1ecb5a4a3e7f612048404d0d1ee5f2"
class="code hl_function">pop</a>();

</div>

<div class="line">

<span id="l00595"></span><span class="lineno">
595</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00596"></span><span class="lineno">
596</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00597"></span><span class="lineno">
597</span><span class="comment"> \* \brief This method removes the
specified item from the view.</span>

</div>

<div class="line">

<span id="l00598"></span><span class="lineno">
598</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00599"></span><span class="lineno">
599</span><span class="comment"> \* Items will be reparented to their
old parent. If they have JavaScript</span>

</div>

<div class="line">

<span id="l00600"></span><span class="lineno">
600</span><span class="comment"> \* ownership and they didn't have an
old parent, they will be destroyed.</span>

</div>

<div class="line">

<span id="l00601"></span><span class="lineno">
601</span><span class="comment"> \* CurrentIndex may be changed in order
to keep the same currentItem</span>

</div>

<div class="line">

<span id="l00602"></span><span class="lineno">
602</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00603"></span><span class="lineno">
603</span><span class="comment"> \* \a item pointer to the item to
remove</span>

</div>

<div class="line">

<span id="l00604"></span><span class="lineno">
604</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00605"></span><span class="lineno">
605</span><span class="comment"> \* Returns the removed item</span>

</div>

<div class="line">

<span id="l00606"></span><span class="lineno">
606</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00607"></span><span class="lineno"> 607</span> QQuickItem
\*<a href="classColumnView.html#a1aab83c4d73cee96e591e8134827b9ca"
class="code hl_function">removeItem</a>(QQuickItem \*item);

</div>

<div class="line">

<span id="l00608"></span><span class="lineno">
608</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00609"></span><span class="lineno">
609</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00610"></span><span class="lineno">
610</span><span class="comment"> \* \brief This method removes an item
at a given index from the view.</span>

</div>

<div class="line">

<span id="l00611"></span><span class="lineno">
611</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00612"></span><span class="lineno">
612</span><span class="comment"> \* This method calls
removeItem(QQuickItem \*item) to remove the item at</span>

</div>

<div class="line">

<span id="l00613"></span><span class="lineno">
613</span><span class="comment"> \* the specified index.</span>

</div>

<div class="line">

<span id="l00614"></span><span class="lineno">
614</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00615"></span><span class="lineno">
615</span><span class="comment"> \* \a index the index of the item which
should be removed</span>

</div>

<div class="line">

<span id="l00616"></span><span class="lineno">
616</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00617"></span><span class="lineno">
617</span><span class="comment"> \* Returns the removed item</span>

</div>

<div class="line">

<span id="l00618"></span><span class="lineno">
618</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00619"></span><span class="lineno"> 619</span> QQuickItem
\*<a href="classColumnView.html#a1aab83c4d73cee96e591e8134827b9ca"
class="code hl_function">removeItem</a>(<span class="keywordtype">int</span>
index);

</div>

<div class="line">

<span id="l00620"></span><span class="lineno"> 620</span>

</div>

<div class="line">

<span id="l00621"></span><span class="lineno"> 621</span> QString
<a href="classColumnView.html#a103a70cfc214fe7b1cb09f34608390de"
class="code hl_property">savedState</a>();

</div>

<div class="line">

<span id="l00622"></span><span class="lineno"> 622</span>
<span class="keywordtype">void</span>
setSavedState(<span class="keyword">const</span> QString &state);

</div>

<div class="line">

<span id="l00623"></span><span class="lineno"> 623</span>

</div>

<div class="line">

<span id="l00624"></span><span class="lineno"> 624</span>
<span class="comment">// QML attached property</span>

</div>

<div class="line">

<span id="l00625"></span><span class="lineno"> 625</span>
<span class="keyword">static</span> ColumnViewAttached
\*qmlAttachedProperties(QObject
\*<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00626"></span><span class="lineno"> 626</span>

</div>

<div class="line">

<span id="l00627"></span><span class="lineno">
627</span><span class="keyword">public</span>
Q_SLOTS:<span class="comment"></span>

</div>

<div class="line">

<span id="l00628"></span><span class="lineno">
628</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00629"></span><span class="lineno">
629</span><span class="comment"> \* Pushes a new item at the end of the
view</span>

</div>

<div class="line">

<span id="l00630"></span><span class="lineno">
630</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00631"></span><span class="lineno">
631</span><span class="comment"> \* \a item the new item which will be
reparented and managed</span>

</div>

<div class="line">

<span id="l00632"></span><span class="lineno">
632</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00633"></span><span class="lineno"> 633</span>
<span class="keywordtype">void</span>
<a href="classColumnView.html#a7f2e27c3699eb1903702e182b9141d7b"
class="code hl_slot">addItem</a>(QQuickItem \*item);

</div>

<div class="line">

<span id="l00634"></span><span class="lineno">
634</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00635"></span><span class="lineno">
635</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00636"></span><span class="lineno">
636</span><span class="comment"> \* \qmlmethod Item
ColumnView::removeItem(var item)</span>

</div>

<div class="line">

<span id="l00637"></span><span class="lineno">
637</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00638"></span><span class="lineno">
638</span><span class="comment"> \* \brief This method removes an item
from the view.</span>

</div>

<div class="line">

<span id="l00639"></span><span class="lineno">
639</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00640"></span><span class="lineno">
640</span><span class="comment"> \* If the argument is a number, this
method dispatches to removeItem(int index)</span>

</div>

<div class="line">

<span id="l00641"></span><span class="lineno">
641</span><span class="comment"> \* to remove an item by its index.
Otherwise the argument should be the item</span>

</div>

<div class="line">

<span id="l00642"></span><span class="lineno">
642</span><span class="comment"> \* itself to be removed itself, and
this method will dispatch to removeItem(QQuickItem \*item).</span>

</div>

<div class="line">

<span id="l00643"></span><span class="lineno">
643</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00644"></span><span class="lineno">
644</span><span class="comment"> \* \a item the item which should be
removed</span>

</div>

<div class="line">

<span id="l00645"></span><span class="lineno">
645</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00646"></span><span class="lineno">
646</span><span class="comment"> \* Returns the removed item</span>

</div>

<div class="line">

<span id="l00647"></span><span class="lineno">
647</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00648"></span><span class="lineno"> 648</span> Q_INVOKABLE
QQuickItem
\*<a href="classColumnView.html#a1aab83c4d73cee96e591e8134827b9ca"
class="code hl_function">removeItem</a>(<span class="keyword">const</span>
QVariant &item);

</div>

<div class="line">

<span id="l00649"></span><span class="lineno">
649</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00650"></span><span class="lineno">
650</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00651"></span><span class="lineno">
651</span><span class="comment"> \* Inserts a new item in the view at a
given position.</span>

</div>

<div class="line">

<span id="l00652"></span><span class="lineno">
652</span><span class="comment"> \* The current Item will not be
changed, currentIndex will be adjusted</span>

</div>

<div class="line">

<span id="l00653"></span><span class="lineno">
653</span><span class="comment"> \* accordingly if needed to keep the
same current item.</span>

</div>

<div class="line">

<span id="l00654"></span><span class="lineno">
654</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00655"></span><span class="lineno">
655</span><span class="comment"> \* \a pos the position we want the new
item to be inserted in</span>

</div>

<div class="line">

<span id="l00656"></span><span class="lineno">
656</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00657"></span><span class="lineno">
657</span><span class="comment"> \* \a item the new item which will be
reparented and managed</span>

</div>

<div class="line">

<span id="l00658"></span><span class="lineno">
658</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00659"></span><span class="lineno"> 659</span>
<span class="keywordtype">void</span>
<a href="classColumnView.html#aeaa28a63c5c9d594d8ad1b6c68c113cb"
class="code hl_slot">insertItem</a>(<span class="keywordtype">int</span>
pos, QQuickItem \*item);

</div>

<div class="line">

<span id="l00660"></span><span class="lineno">
660</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00661"></span><span class="lineno">
661</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00662"></span><span class="lineno">
662</span><span class="comment"> \* Replaces an item in the view at a
given position with a new item.</span>

</div>

<div class="line">

<span id="l00663"></span><span class="lineno">
663</span><span class="comment"> \* The current Item and currentIndex
will not be changed.</span>

</div>

<div class="line">

<span id="l00664"></span><span class="lineno">
664</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00665"></span><span class="lineno">
665</span><span class="comment"> \* \a pos the position we want the new
item to be placed in</span>

</div>

<div class="line">

<span id="l00666"></span><span class="lineno">
666</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00667"></span><span class="lineno">
667</span><span class="comment"> \* \a item the new item which will be
reparented and managed</span>

</div>

<div class="line">

<span id="l00668"></span><span class="lineno">
668</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00669"></span><span class="lineno"> 669</span>
<span class="keywordtype">void</span>
<a href="classColumnView.html#a5b6b977e5e3ea07d885a969491071276"
class="code hl_slot">replaceItem</a>(<span class="keywordtype">int</span>
pos, QQuickItem \*item);

</div>

<div class="line">

<span id="l00670"></span><span class="lineno">
670</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00671"></span><span class="lineno">
671</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00672"></span><span class="lineno">
672</span><span class="comment"> \* Move an item inside the view.</span>

</div>

<div class="line">

<span id="l00673"></span><span class="lineno">
673</span><span class="comment"> \* The currentIndex property may be
changed in order to keep currentItem the same.</span>

</div>

<div class="line">

<span id="l00674"></span><span class="lineno">
674</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00675"></span><span class="lineno">
675</span><span class="comment"> \* \a from the old position</span>

</div>

<div class="line">

<span id="l00676"></span><span class="lineno">
676</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00677"></span><span class="lineno">
677</span><span class="comment"> \* \a to the new position</span>

</div>

<div class="line">

<span id="l00678"></span><span class="lineno">
678</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00679"></span><span class="lineno"> 679</span>
<span class="keywordtype">void</span>
<a href="classColumnView.html#ad0c8bb0b369d08eb54707eff33e4aa46"
class="code hl_slot">moveItem</a>(<span class="keywordtype">int</span>
from, <span class="keywordtype">int</span> to);

</div>

<div class="line">

<span id="l00680"></span><span class="lineno">
680</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00681"></span><span class="lineno">
681</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00682"></span><span class="lineno">
682</span><span class="comment"> \* Removes every item in the
view.</span>

</div>

<div class="line">

<span id="l00683"></span><span class="lineno">
683</span><span class="comment"> \* Items will be reparented to their
old parent.</span>

</div>

<div class="line">

<span id="l00684"></span><span class="lineno">
684</span><span class="comment"> \* If they have JavaScript ownership
and they didn't have an old parent, they will be destroyed</span>

</div>

<div class="line">

<span id="l00685"></span><span class="lineno">
685</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00686"></span><span class="lineno"> 686</span>
<span class="keywordtype">void</span>
<a href="classColumnView.html#a9434ac01a4dc7a1e9b0706f8f9b34b60"
class="code hl_slot">clear</a>();

</div>

<div class="line">

<span id="l00687"></span><span class="lineno">
687</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00688"></span><span class="lineno">
688</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00689"></span><span class="lineno">
689</span><span class="comment"> \* Returnss true if the view contains
the given item</span>

</div>

<div class="line">

<span id="l00690"></span><span class="lineno">
690</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00691"></span><span class="lineno"> 691</span>
<span class="keywordtype">bool</span>
<a href="classColumnView.html#a84a27474066e09b34822cb7c5ebb755c"
class="code hl_slot">containsItem</a>(QQuickItem \*item);

</div>

<div class="line">

<span id="l00692"></span><span class="lineno">
692</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00693"></span><span class="lineno">
693</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00694"></span><span class="lineno">
694</span><span class="comment"> \* Returns the visible item containing
the point x, y in content coordinates.</span>

</div>

<div class="line">

<span id="l00695"></span><span class="lineno">
695</span><span class="comment"> \* If there is no item at the point
specified, or the item is not visible null is returned.</span>

</div>

<div class="line">

<span id="l00696"></span><span class="lineno">
696</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00697"></span><span class="lineno"> 697</span> QQuickItem
\*<a href="classColumnView.html#a805e8590dec61d495468773e8921e970"
class="code hl_slot">itemAt</a>(qreal x, qreal y);

</div>

<div class="line">

<span id="l00698"></span><span class="lineno"> 698</span>

</div>

<div class="line">

<span id="l00699"></span><span class="lineno">
699</span><span class="keyword">protected</span>:

</div>

<div class="line">

<span id="l00700"></span><span class="lineno"> 700</span>
<span class="keywordtype">void</span> classBegin()
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00701"></span><span class="lineno"> 701</span>
<span class="keywordtype">void</span> componentComplete()
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00702"></span><span class="lineno"> 702</span>
<span class="keywordtype">void</span> updatePolish()
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00703"></span><span class="lineno"> 703</span>
<span class="keywordtype">void</span> itemChange(QQuickItem::ItemChange
change, <span class="keyword">const</span> QQuickItem::ItemChangeData
&value) <span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00704"></span><span class="lineno"> 704</span>
<span class="keywordtype">void</span>
geometryChange(<span class="keyword">const</span> QRectF &newGeometry,
<span class="keyword">const</span> QRectF &oldGeometry)
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00705"></span><span class="lineno"> 705</span>
<span class="keywordtype">bool</span> childMouseEventFilter(QQuickItem
\*item, QEvent \*event) <span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00706"></span><span class="lineno"> 706</span>
<span class="keywordtype">bool</span> event(QEvent \*event)
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00707"></span><span class="lineno"> 707</span>
<span class="keywordtype">void</span> mousePressEvent(QMouseEvent
\*event) <span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00708"></span><span class="lineno"> 708</span>
<span class="keywordtype">void</span> mouseReleaseEvent(QMouseEvent
\*event) <span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00709"></span><span class="lineno"> 709</span>

</div>

<div class="line">

<span id="l00710"></span><span class="lineno">
710</span>Q_SIGNALS:<span class="comment"></span>

</div>

<div class="line">

<span id="l00711"></span><span class="lineno">
711</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00712"></span><span class="lineno">
712</span><span class="comment"> \* \qmlsignal
ColumnView::itemInserted(int position, Item item)</span>

</div>

<div class="line">

<span id="l00713"></span><span class="lineno">
713</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00714"></span><span class="lineno">
714</span><span class="comment"> \* A new item has been inserted</span>

</div>

<div class="line">

<span id="l00715"></span><span class="lineno">
715</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00716"></span><span class="lineno">
716</span><span class="comment"> \* \a position where the page has been
inserted</span>

</div>

<div class="line">

<span id="l00717"></span><span class="lineno">
717</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00718"></span><span class="lineno">
718</span><span class="comment"> \* \a item a pointer to the new
item</span>

</div>

<div class="line">

<span id="l00719"></span><span class="lineno">
719</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00720"></span><span class="lineno">
<a href="classColumnView.html#afd34ef0aad4dce5d721d89dd85ece52e"
class="line">720</a></span> <span class="keywordtype">void</span>
<a href="classColumnView.html#afd34ef0aad4dce5d721d89dd85ece52e"
class="code hl_signal">itemInserted</a>(<span class="keywordtype">int</span>
position, QQuickItem \*item);

</div>

<div class="line">

<span id="l00721"></span><span class="lineno">
721</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00722"></span><span class="lineno">
722</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00723"></span><span class="lineno">
723</span><span class="comment"> \* \qmlsignal
ColumnView::itemRemoved(Item item)</span>

</div>

<div class="line">

<span id="l00724"></span><span class="lineno">
724</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00725"></span><span class="lineno">
725</span><span class="comment"> \* An item has just been removed from
the view</span>

</div>

<div class="line">

<span id="l00726"></span><span class="lineno">
726</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00727"></span><span class="lineno">
727</span><span class="comment"> \* \a item a pointer to the item that
has just been removed</span>

</div>

<div class="line">

<span id="l00728"></span><span class="lineno">
728</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00729"></span><span class="lineno">
<a href="classColumnView.html#a32eb264314ea21e8e3f96f24a9d4c2ae"
class="line">729</a></span> <span class="keywordtype">void</span>
<a href="classColumnView.html#a32eb264314ea21e8e3f96f24a9d4c2ae"
class="code hl_signal">itemRemoved</a>(QQuickItem \*item);

</div>

<div class="line">

<span id="l00730"></span><span class="lineno"> 730</span>

</div>

<div class="line">

<span id="l00731"></span><span class="lineno"> 731</span>
<span class="comment">// Property notifiers</span>

</div>

<div class="line">

<span id="l00732"></span><span class="lineno"> 732</span>
<span class="keywordtype">void</span> contentChildrenChanged();

</div>

<div class="line">

<span id="l00733"></span><span class="lineno"> 733</span>
<span class="keywordtype">void</span> columnResizeModeChanged();

</div>

<div class="line">

<span id="l00734"></span><span class="lineno"> 734</span>
<span class="keywordtype">void</span> columnWidthChanged();

</div>

<div class="line">

<span id="l00735"></span><span class="lineno"> 735</span>
<span class="keywordtype">void</span> currentIndexChanged();

</div>

<div class="line">

<span id="l00736"></span><span class="lineno"> 736</span>
<span class="keywordtype">void</span> currentItemChanged();

</div>

<div class="line">

<span id="l00737"></span><span class="lineno"> 737</span>
<span class="keywordtype">void</span> visibleItemsChanged();

</div>

<div class="line">

<span id="l00738"></span><span class="lineno"> 738</span>
<span class="keywordtype">void</span> countChanged();

</div>

<div class="line">

<span id="l00739"></span><span class="lineno"> 739</span>
<span class="keywordtype">void</span> draggingChanged();

</div>

<div class="line">

<span id="l00740"></span><span class="lineno"> 740</span>
<span class="keywordtype">void</span> movingChanged();

</div>

<div class="line">

<span id="l00741"></span><span class="lineno"> 741</span>
<span class="keywordtype">void</span> contentXChanged();

</div>

<div class="line">

<span id="l00742"></span><span class="lineno"> 742</span>
<span class="keywordtype">void</span> contentWidthChanged();

</div>

<div class="line">

<span id="l00743"></span><span class="lineno"> 743</span>
<span class="keywordtype">void</span> interactiveChanged();

</div>

<div class="line">

<span id="l00744"></span><span class="lineno"> 744</span>
<span class="keywordtype">void</span> acceptsMouseChanged();

</div>

<div class="line">

<span id="l00745"></span><span class="lineno"> 745</span>
<span class="keywordtype">void</span> scrollDurationChanged();

</div>

<div class="line">

<span id="l00746"></span><span class="lineno"> 746</span>
<span class="keywordtype">void</span> separatorVisibleChanged();

</div>

<div class="line">

<span id="l00747"></span><span class="lineno"> 747</span>
<span class="keywordtype">void</span> leadingVisibleItemChanged();

</div>

<div class="line">

<span id="l00748"></span><span class="lineno"> 748</span>
<span class="keywordtype">void</span> trailingVisibleItemChanged();

</div>

<div class="line">

<span id="l00749"></span><span class="lineno"> 749</span>
<span class="keywordtype">void</span> topPaddingChanged();

</div>

<div class="line">

<span id="l00750"></span><span class="lineno"> 750</span>
<span class="keywordtype">void</span> bottomPaddingChanged();

</div>

<div class="line">

<span id="l00751"></span><span class="lineno"> 751</span>
<span class="keywordtype">void</span> savedStateChanged();

</div>

<div class="line">

<span id="l00752"></span><span class="lineno"> 752</span>

</div>

<div class="line">

<span id="l00753"></span><span class="lineno">
753</span><span class="keyword">private</span>:

</div>

<div class="line">

<span id="l00754"></span><span class="lineno"> 754</span>
<span class="keyword">static</span>
<span class="keywordtype">void</span>
contentChildren_append(QQmlListProperty\<QQuickItem\> \*prop, QQuickItem
\*<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00755"></span><span class="lineno"> 755</span>
<span class="keyword">static</span> qsizetype
contentChildren_count(QQmlListProperty\<QQuickItem\> \*prop);

</div>

<div class="line">

<span id="l00756"></span><span class="lineno"> 756</span>
<span class="keyword">static</span> QQuickItem
\*contentChildren_at(QQmlListProperty\<QQuickItem\> \*prop, qsizetype
index);

</div>

<div class="line">

<span id="l00757"></span><span class="lineno"> 757</span>
<span class="keyword">static</span>
<span class="keywordtype">void</span>
contentChildren_clear(QQmlListProperty\<QQuickItem\> \*prop);

</div>

<div class="line">

<span id="l00758"></span><span class="lineno"> 758</span>

</div>

<div class="line">

<span id="l00759"></span><span class="lineno"> 759</span>
<span class="keyword">static</span>
<span class="keywordtype">void</span>
contentData_append(QQmlListProperty\<QObject\> \*prop, QObject
\*<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00760"></span><span class="lineno"> 760</span>
<span class="keyword">static</span> qsizetype
contentData_count(QQmlListProperty\<QObject\> \*prop);

</div>

<div class="line">

<span id="l00761"></span><span class="lineno"> 761</span>
<span class="keyword">static</span> QObject
\*contentData_at(QQmlListProperty\<QObject\> \*prop, qsizetype index);

</div>

<div class="line">

<span id="l00762"></span><span class="lineno"> 762</span>
<span class="keyword">static</span>
<span class="keywordtype">void</span>
contentData_clear(QQmlListProperty\<QObject\> \*prop);

</div>

<div class="line">

<span id="l00763"></span><span class="lineno"> 763</span>

</div>

<div class="line">

<span id="l00764"></span><span class="lineno"> 764</span> QList\<QObject
\*\> m_contentData;

</div>

<div class="line">

<span id="l00765"></span><span class="lineno"> 765</span>

</div>

<div class="line">

<span id="l00766"></span><span class="lineno"> 766</span> ContentItem
\*m_contentItem;

</div>

<div class="line">

<span id="l00767"></span><span class="lineno"> 767</span>
QPointer\<QQuickItem\> m_currentItem;

</div>

<div class="line">

<span id="l00768"></span><span class="lineno"> 768</span> QHash\<int,
qreal\> m_state;

</div>

<div class="line">

<span id="l00769"></span><span class="lineno"> 769</span>

</div>

<div class="line">

<span id="l00770"></span><span class="lineno"> 770</span>
<span class="keywordtype">int</span> m_currentIndex = -1;

</div>

<div class="line">

<span id="l00771"></span><span class="lineno"> 771</span> qreal
m_topPadding = 0;

</div>

<div class="line">

<span id="l00772"></span><span class="lineno"> 772</span> qreal
m_bottomPadding = 0;

</div>

<div class="line">

<span id="l00773"></span><span class="lineno"> 773</span>

</div>

<div class="line">

<span id="l00774"></span><span class="lineno"> 774</span>
<span class="keywordtype">bool</span> m_interactive =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00775"></span><span class="lineno"> 775</span>
<span class="comment">// The user is dragging horizontally the
ColumnView</span>

</div>

<div class="line">

<span id="l00776"></span><span class="lineno"> 776</span>
<span class="keywordtype">bool</span> m_dragging =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00777"></span><span class="lineno"> 777</span>
<span class="comment">// The user is dragging vertically the contents of
a page</span>

</div>

<div class="line">

<span id="l00778"></span><span class="lineno"> 778</span>
<span class="keywordtype">bool</span> m_verticalScrollIntercepted =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00779"></span><span class="lineno"> 779</span>
<span class="keywordtype">bool</span> m_moving =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00780"></span><span class="lineno"> 780</span>
<span class="keywordtype">bool</span> m_separatorVisible =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00781"></span><span class="lineno"> 781</span>
<span class="keywordtype">bool</span> m_complete =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00782"></span><span class="lineno"> 782</span>
<span class="keywordtype">bool</span> m_acceptsMouse =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00783"></span><span class="lineno"> 783</span>};

</div>

</div>

<div class="line">

<span id="l00784"></span><span class="lineno"> 784</span>

</div>

<div class="line">

<span id="l00785"></span><span class="lineno">
785</span>QML_DECLARE_TYPEINFO(<a href="classColumnView.html" class="code hl_class">ColumnView</a>,
QML_HAS_ATTACHED_PROPERTIES)

</div>

<div id="aclassColumnView_html" class="ttc">

<div class="ttname">

[ColumnView](classColumnView.html)

</div>

<div class="ttdoc">

A container that lays out items horizontally in a row.

</div>

<div class="ttdef">

**Definition** [columnview.h:277](#l00276)

</div>

</div>

<div id="aclassColumnView_html_a103a70cfc214fe7b1cb09f34608390de"
class="ttc">

<div class="ttname">

[ColumnView::savedState](classColumnView.html#a103a70cfc214fe7b1cb09f34608390de)

</div>

<div class="ttdeci">

QString savedState

</div>

<div class="ttdef">

**Definition** [columnview.h:461](#l00461)

</div>

</div>

<div id="aclassColumnView_html_a1aab83c4d73cee96e591e8134827b9ca"
class="ttc">

<div class="ttname">

[ColumnView::removeItem](classColumnView.html#a1aab83c4d73cee96e591e8134827b9ca)

</div>

<div class="ttdeci">

QQuickItem \* removeItem(QQuickItem \*item)

</div>

<div class="ttdoc">

This method removes the specified item from the view.

</div>

<div class="ttdef">

**Definition** [columnview.cpp:1488](columnview_8cpp_source.html#l01488)

</div>

</div>

<div id="aclassColumnView_html_a1f4edad7a5125d25ce9955a14ab0f1d3"
class="ttc">

<div class="ttname">

[ColumnView::contentChildren](classColumnView.html#a1f4edad7a5125d25ce9955a14ab0f1d3)

</div>

<div class="ttdeci">

QQmlListProperty\< QQuickItem \> contentChildren

</div>

<div class="ttdef">

**Definition** [columnview.h:435](#l00435)

</div>

</div>

<div id="aclassColumnView_html_a228f3a81dbc8872a6192071b45fe5373"
class="ttc">

<div class="ttname">

[ColumnView::moving](classColumnView.html#a228f3a81dbc8872a6192071b45fe5373)

</div>

<div class="ttdeci">

bool moving

</div>

<div class="ttdef">

**Definition** [columnview.h:413](#l00413)

</div>

</div>

<div id="aclassColumnView_html_a2af033fd7df09ab144e022a8ecafab99"
class="ttc">

<div class="ttname">

[ColumnView::contentData](classColumnView.html#a2af033fd7df09ab144e022a8ecafab99)

</div>

<div class="ttdeci">

QQmlListProperty\< QObject \> contentData

</div>

<div class="ttdef">

**Definition** [columnview.h:442](#l00442)

</div>

</div>

<div id="aclassColumnView_html_a32eb264314ea21e8e3f96f24a9d4c2ae"
class="ttc">

<div class="ttname">

[ColumnView::itemRemoved](classColumnView.html#a32eb264314ea21e8e3f96f24a9d4c2ae)

</div>

<div class="ttdeci">

void itemRemoved(QQuickItem \*item)

</div>

</div>

<div id="aclassColumnView_html_a48d969346d02b4936ba322248dfbb9df"
class="ttc">

<div class="ttname">

[ColumnView::contentItem](classColumnView.html#a48d969346d02b4936ba322248dfbb9df)

</div>

<div class="ttdeci">

QQuickItem \* contentItem

</div>

<div class="ttdef">

**Definition** [columnview.h:329](#l00329)

</div>

</div>

<div id="aclassColumnView_html_a4c3b07207020d9a3d8817902556c1082"
class="ttc">

<div class="ttname">

[ColumnView::currentIndex](classColumnView.html#a4c3b07207020d9a3d8817902556c1082)

</div>

<div class="ttdeci">

int currentIndex

</div>

<div class="ttdef">

**Definition** [columnview.h:313](#l00313)

</div>

</div>

<div id="aclassColumnView_html_a5b6b977e5e3ea07d885a969491071276"
class="ttc">

<div class="ttname">

[ColumnView::replaceItem](classColumnView.html#a5b6b977e5e3ea07d885a969491071276)

</div>

<div class="ttdeci">

void replaceItem(int pos, QQuickItem \*item)

</div>

<div class="ttdef">

**Definition** [columnview.cpp:1396](columnview_8cpp_source.html#l01396)

</div>

</div>

<div id="aclassColumnView_html_a635e157840722a9e4fae53aaf5f80c57"
class="ttc">

<div class="ttname">

[ColumnView::trailingVisibleItem](classColumnView.html#a635e157840722a9e4fae53aaf5f80c57)

</div>

<div class="ttdeci">

QQuickItem \* trailingVisibleItem

</div>

<div class="ttdef">

**Definition** [columnview.h:396](#l00396)

</div>

</div>

<div id="aclassColumnView_html_a7143b1064876e9b13917074ab73c18c2"
class="ttc">

<div class="ttname">

[ColumnView::topPadding](classColumnView.html#a7143b1064876e9b13917074ab73c18c2)

</div>

<div class="ttdeci">

qreal topPadding

</div>

<div class="ttdef">

**Definition** [columnview.h:351](#l00351)

</div>

</div>

<div id="aclassColumnView_html_a7285f0dcaba938b295e88b2fbd3899aa"
class="ttc">

<div class="ttname">

[ColumnView::count](classColumnView.html#a7285f0dcaba938b295e88b2fbd3899aa)

</div>

<div class="ttdeci">

int count

</div>

<div class="ttdef">

**Definition** [columnview.h:306](#l00306)

</div>

</div>

<div id="aclassColumnView_html_a7f2e27c3699eb1903702e182b9141d7b"
class="ttc">

<div class="ttname">

[ColumnView::addItem](classColumnView.html#a7f2e27c3699eb1903702e182b9141d7b)

</div>

<div class="ttdeci">

void addItem(QQuickItem \*item)

</div>

<div class="ttdef">

**Definition** [columnview.cpp:1331](columnview_8cpp_source.html#l01331)

</div>

</div>

<div id="aclassColumnView_html_a805e8590dec61d495468773e8921e970"
class="ttc">

<div class="ttname">

[ColumnView::itemAt](classColumnView.html#a805e8590dec61d495468773e8921e970)

</div>

<div class="ttdeci">

QQuickItem \* itemAt(qreal x, qreal y)

</div>

<div class="ttdef">

**Definition** [columnview.cpp:1724](columnview_8cpp_source.html#l01724)

</div>

</div>

<div id="aclassColumnView_html_a84a27474066e09b34822cb7c5ebb755c"
class="ttc">

<div class="ttname">

[ColumnView::containsItem](classColumnView.html#a84a27474066e09b34822cb7c5ebb755c)

</div>

<div class="ttdeci">

bool containsItem(QQuickItem \*item)

</div>

<div class="ttdef">

**Definition** [columnview.cpp:1719](columnview_8cpp_source.html#l01719)

</div>

</div>

<div id="aclassColumnView_html_a9434ac01a4dc7a1e9b0706f8f9b34b60"
class="ttc">

<div class="ttname">

[ColumnView::clear](classColumnView.html#a9434ac01a4dc7a1e9b0706f8f9b34b60)

</div>

<div class="ttdeci">

void clear()

</div>

<div class="ttdef">

**Definition** [columnview.cpp:1707](columnview_8cpp_source.html#l01707)

</div>

</div>

<div id="aclassColumnView_html_a995d13cfc763b980d86d740e7e07fc4f"
class="ttc">

<div class="ttname">

[ColumnView::columnWidth](classColumnView.html#a995d13cfc763b980d86d740e7e07fc4f)

</div>

<div class="ttdeci">

qreal columnWidth

</div>

<div class="ttdef">

**Definition** [columnview.h:298](#l00298)

</div>

</div>

<div id="aclassColumnView_html_a9ac3385823de1e5f350daac2f70b14bb"
class="ttc">

<div class="ttname">

[ColumnView::visibleItems](classColumnView.html#a9ac3385823de1e5f350daac2f70b14bb)

</div>

<div class="ttdeci">

QList\< QQuickItem \* \> visibleItems

</div>

<div class="ttdef">

**Definition** [columnview.h:380](#l00380)

</div>

</div>

<div id="aclassColumnView_html_a9d1ecb5a4a3e7f612048404d0d1ee5f2"
class="ttc">

<div class="ttname">

[ColumnView::pop](classColumnView.html#a9d1ecb5a4a3e7f612048404d0d1ee5f2)

</div>

<div class="ttdeci">

Q_INVOKABLE QQuickItem \* pop()

</div>

<div class="ttdoc">

This method removes the last item from the view and returns it.

</div>

<div class="ttdef">

**Definition** [columnview.cpp:1684](columnview_8cpp_source.html#l01684)

</div>

</div>

<div id="aclassColumnView_html_a9e65342b72219eed9fa582dcbd8cb199"
class="ttc">

<div class="ttname">

[ColumnView::currentItem](classColumnView.html#a9e65342b72219eed9fa582dcbd8cb199)

</div>

<div class="ttdeci">

QQuickItem \* currentItem

</div>

<div class="ttdef">

**Definition** [columnview.h:321](#l00321)

</div>

</div>

<div id="aclassColumnView_html_a9f76ac086056cb803ff3b3fb6b300138"
class="ttc">

<div class="ttname">

[ColumnView::contentX](classColumnView.html#a9f76ac086056cb803ff3b3fb6b300138)

</div>

<div class="ttdeci">

qreal contentX

</div>

<div class="ttdef">

**Definition** [columnview.h:336](#l00336)

</div>

</div>

<div id="aclassColumnView_html_aa0b64d5fa59a79539581aad99b7c9c3b"
class="ttc">

<div class="ttname">

[ColumnView::get](classColumnView.html#aa0b64d5fa59a79539581aad99b7c9c3b)

</div>

<div class="ttdeci">

Q_INVOKABLE QQuickItem \* get(int index)

</div>

<div class="ttdoc">

This method gets the item at index, if available.

</div>

<div class="ttdef">

**Definition** [columnview.cpp:1620](columnview_8cpp_source.html#l01620)

</div>

</div>

<div id="aclassColumnView_html_aaf94770a1a88d4f6659598409b14299e"
class="ttc">

<div class="ttname">

[ColumnView::ColumnResizeMode](classColumnView.html#aaf94770a1a88d4f6659598409b14299e)

</div>

<div class="ttdeci">

ColumnResizeMode

</div>

<div class="ttdef">

**Definition** [columnview.h:471](#l00471)

</div>

</div>

<div id="aclassColumnView_html_ab46e5b4ef9c5dbc59b808a19331509a0"
class="ttc">

<div class="ttname">

[ColumnView::bottomPadding](classColumnView.html#ab46e5b4ef9c5dbc59b808a19331509a0)

</div>

<div class="ttdeci">

qreal bottomPadding

</div>

<div class="ttdef">

**Definition** [columnview.h:358](#l00358)

</div>

</div>

<div id="aclassColumnView_html_ab6f43d383f23d5c2703e380253f6cb5f"
class="ttc">

<div class="ttname">

[ColumnView::columnResizeMode](classColumnView.html#ab6f43d383f23d5c2703e380253f6cb5f)

</div>

<div class="ttdeci">

QML_ELEMENTColumnResizeMode columnResizeMode

</div>

<div class="ttdef">

**Definition** [columnview.h:291](#l00291)

</div>

</div>

<div id="aclassColumnView_html_aba42d955c58e79b65cacf4e3d75f247d"
class="ttc">

<div class="ttname">

[ColumnView::scrollDuration](classColumnView.html#aba42d955c58e79b65cacf4e3d75f247d)

</div>

<div class="ttdeci">

int scrollDuration

</div>

<div class="ttdef">

**Definition** [columnview.h:365](#l00365)

</div>

</div>

<div id="aclassColumnView_html_abe422a2f9ef3883660bb1cc28371318c"
class="ttc">

<div class="ttname">

[ColumnView::dragging](classColumnView.html#abe422a2f9ef3883660bb1cc28371318c)

</div>

<div class="ttdeci">

bool dragging

</div>

<div class="ttdef">

**Definition** [columnview.h:405](#l00405)

</div>

</div>

<div id="aclassColumnView_html_ac65602c500ccffadbcc249fa00adee1f"
class="ttc">

<div class="ttname">

[ColumnView::contentWidth](classColumnView.html#ac65602c500ccffadbcc249fa00adee1f)

</div>

<div class="ttdeci">

qreal contentWidth

</div>

<div class="ttdef">

**Definition** [columnview.h:344](#l00344)

</div>

</div>

<div id="aclassColumnView_html_ad0c8bb0b369d08eb54707eff33e4aa46"
class="ttc">

<div class="ttname">

[ColumnView::moveItem](classColumnView.html#ad0c8bb0b369d08eb54707eff33e4aa46)

</div>

<div class="ttdeci">

void moveItem(int from, int to)

</div>

<div class="ttdef">

**Definition** [columnview.cpp:1463](columnview_8cpp_source.html#l01463)

</div>

</div>

<div id="aclassColumnView_html_ad5445d93b4a33dd1491cca1287cdb700"
class="ttc">

<div class="ttname">

[ColumnView::acceptsMouse](classColumnView.html#ad5445d93b4a33dd1491cca1287cdb700)

</div>

<div class="ttdeci">

bool acceptsMouse

</div>

<div class="ttdef">

**Definition** [columnview.h:427](#l00427)

</div>

</div>

<div id="aclassColumnView_html_ae6052544b813fc360c9c470a238c8289"
class="ttc">

<div class="ttname">

[ColumnView::leadingVisibleItem](classColumnView.html#ae6052544b813fc360c9c470a238c8289)

</div>

<div class="ttdeci">

QQuickItem \* leadingVisibleItem

</div>

<div class="ttdef">

**Definition** [columnview.h:388](#l00388)

</div>

</div>

<div id="aclassColumnView_html_aeaa28a63c5c9d594d8ad1b6c68c113cb"
class="ttc">

<div class="ttname">

[ColumnView::insertItem](classColumnView.html#aeaa28a63c5c9d594d8ad1b6c68c113cb)

</div>

<div class="ttdeci">

void insertItem(int pos, QQuickItem \*item)

</div>

<div class="ttdef">

**Definition** [columnview.cpp:1336](columnview_8cpp_source.html#l01336)

</div>

</div>

<div id="aclassColumnView_html_aef0283f72dee7a0b47b9e2652f19bf54"
class="ttc">

<div class="ttname">

[ColumnView::interactive](classColumnView.html#aef0283f72dee7a0b47b9e2652f19bf54)

</div>

<div class="ttdeci">

bool interactive

</div>

<div class="ttdef">

**Definition** [columnview.h:420](#l00420)

</div>

</div>

<div id="aclassColumnView_html_aeff9803970fe3c9d0b24191fccb8db89"
class="ttc">

<div class="ttname">

[ColumnView::separatorVisible](classColumnView.html#aeff9803970fe3c9d0b24191fccb8db89)

</div>

<div class="ttdeci">

bool separatorVisible

</div>

<div class="ttdef">

**Definition** [columnview.h:372](#l00372)

</div>

</div>

<div id="aclassColumnView_html_afd34ef0aad4dce5d721d89dd85ece52e"
class="ttc">

<div class="ttname">

[ColumnView::itemInserted](classColumnView.html#afd34ef0aad4dce5d721d89dd85ece52e)

</div>

<div class="ttdeci">

void itemInserted(int position, QQuickItem \*item)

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
