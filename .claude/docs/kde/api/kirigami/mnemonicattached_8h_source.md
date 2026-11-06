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

mnemonicattached.h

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
7</span><span class="preprocessor">\#ifndef MNEMONICATTACHED_H</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="preprocessor">\#define MNEMONICATTACHED_H</span>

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
11</span><span class="preprocessor">\#include \<QQuickWindow\></span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="preprocessor">\#include \<QQmlEngine\></span>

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
16</span><span class="comment"> \* \qmltype MnemonicData</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \* \inqmlmodule
org.kde.kirigami.primitives</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> \* \brief An attached property used to
calculate automated keyboard sequences</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \* to trigger actions based upon their
text.</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \* If an "&" mnemonic is used (such as
"&Ok"), the system will attempt to assign</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> \* the desired letter giving it
priority, otherwise a letter among the ones</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> \* in the label will be used if possible
and not conflicting.</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> \* Different kinds of controls will have
different priorities in assigning the</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> \* shortcut: for instance the
"Ok/Cancel" buttons in a dialog will have priority</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> \* over fields of a FormLayout.</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> \* Usually the developer shouldn't use
this directly as base components</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> \* already use this, but only when
implementing a custom graphical Control.</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> \* \since 2.3</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00034" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00034"></span><span class="lineno">
<a href="classMnemonicAttached.html" class="line">34</a></span><span class="keyword">class
</span>MnemonicAttached : <span class="keyword">public</span> QObject

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>{

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> Q_OBJECT

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>
QML_NAMED_ELEMENT(MnemonicData)

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span>
QML_ATTACHED(MnemonicAttached)

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>
QML_UNCREATABLE(<span class="stringliteral">"Cannot create objects of
type MnemonicData, use it as an attached property"</span>)

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>
<span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> \* \qmlattachedproperty string
MnemonicData::label</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> \* The label of the control we want to
compute a mnemonic for, instance</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> \* "Label:" or "&Ok"</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
<a href="classMnemonicAttached.html#a7a18d6656a78578cab6f5d5e7b217a52"
class="line">47</a></span> Q_PROPERTY(QString
<a href="classMnemonicAttached.html#a7a18d6656a78578cab6f5d5e7b217a52"
class="code hl_property">label</a> READ
<a href="classMnemonicAttached.html#a7a18d6656a78578cab6f5d5e7b217a52"
class="code hl_property">label</a> WRITE setLabel NOTIFY labelChanged
FINAL)

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> \* \qmlattachedproperty string
MnemonicData::richTextLabel</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> \* The user-visible final label, which
will have the shortcut letter underlined,</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> \* such as "\<u\>O\</u\>k".</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
<a href="classMnemonicAttached.html#a155d6b3af5b93c12eb58b1173c4f6c0f"
class="line">55</a></span> Q_PROPERTY(QString
<a href="classMnemonicAttached.html#a155d6b3af5b93c12eb58b1173c4f6c0f"
class="code hl_property">richTextLabel</a> READ
<a href="classMnemonicAttached.html#a155d6b3af5b93c12eb58b1173c4f6c0f"
class="code hl_property">richTextLabel</a> NOTIFY richTextLabelChanged
FINAL)

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> \* \qmlattachedproperty string
MnemonicData::mnemonicLabel</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> \* The label with an "&" mnemonic in the
place which will have the shortcut</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> \* assigned, regardless of whether the &
was assigned by the user or automatically generated.</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
<a href="classMnemonicAttached.html#ae1120bb751bddc6165773ab1c17c8195"
class="line">63</a></span> Q_PROPERTY(QString
<a href="classMnemonicAttached.html#ae1120bb751bddc6165773ab1c17c8195"
class="code hl_property">mnemonicLabel</a> READ
<a href="classMnemonicAttached.html#ae1120bb751bddc6165773ab1c17c8195"
class="code hl_property">mnemonicLabel</a> NOTIFY mnemonicLabelChanged
FINAL)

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
66</span><span class="comment"> \* \qmlattachedproperty string
MnemonicData::plainTextLabel</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> \* The label in plain text with no
markup nor & markers.</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
<a href="classMnemonicAttached.html#ae2cb7da63164f56ce94f2afe2dd24406"
class="line">70</a></span> Q_PROPERTY(QString
<a href="classMnemonicAttached.html#ae2cb7da63164f56ce94f2afe2dd24406"
class="code hl_property">plainTextLabel</a> READ
<a href="classMnemonicAttached.html#ae2cb7da63164f56ce94f2afe2dd24406"
class="code hl_property">plainTextLabel</a> NOTIFY plainTextLabelChanged
FINAL)

</div>

<div class="line">

<span id="l00071"></span><span class="lineno">
71</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> \* \qmlattachedproperty bool
MnemonicData::enabled</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
74</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"> \* Only if true this mnemonic will be
considered for the global assignment.</span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> \* default: true</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno">
78</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
<a href="classMnemonicAttached.html#a9926049d4e4d2b2da6321f01b4ec9e55"
class="line">79</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span>
<a href="classMnemonicAttached.html#a9926049d4e4d2b2da6321f01b4ec9e55"
class="code hl_property">enabled</a> READ
<a href="classMnemonicAttached.html#a9926049d4e4d2b2da6321f01b4ec9e55"
class="code hl_property">enabled</a> WRITE setEnabled NOTIFY
enabledChanged FINAL)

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
82</span><span class="comment"> \* \qmlattachedproperty enumeration
MnemonicData::controlType</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> \* The type of control this mnemonic is
attached: different types of controls have different importance and
priority for shortcut assignment.</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno">
85</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"> \* \qmlenumeratorsfrom
MnemonicAttached::ControlType</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
<a href="classMnemonicAttached.html#ae2b6e3bf6139a2a26555357958a3aaac"
class="line">88</a></span>
Q_PROPERTY(MnemonicAttached::<a href="classMnemonicAttached.html#a8b1894946bedd3b1b51b46fbefc59b66"
class="code hl_enumeration">ControlType</a>
<a href="classMnemonicAttached.html#ae2b6e3bf6139a2a26555357958a3aaac"
class="code hl_property">controlType</a> READ
<a href="classMnemonicAttached.html#ae2b6e3bf6139a2a26555357958a3aaac"
class="code hl_property">controlType</a> WRITE setControlType NOTIFY
controlTypeChanged FINAL)

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
90</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> \* \qmlattachedproperty keysequence
MnemonicData::sequence</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> \* The final key sequence assigned, if
any: it will be Alt+alphanumeric char.</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
<a href="classMnemonicAttached.html#af269db885c8e96980af8b92b47ebcedd"
class="line">95</a></span> Q_PROPERTY(QKeySequence
<a href="classMnemonicAttached.html#af269db885c8e96980af8b92b47ebcedd"
class="code hl_property">sequence</a> READ
<a href="classMnemonicAttached.html#af269db885c8e96980af8b92b47ebcedd"
class="code hl_property">sequence</a> NOTIFY sequenceChanged FINAL)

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
98</span><span class="comment"> \* \qmlattachedproperty bool
MnemonicData::active</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> \* True when the user is pressing alt
and the accelerators should be shown.</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> \*</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> \* \since 5.72</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
103</span><span class="comment"> \* \since 2.15</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno">
104</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno">
<a href="classMnemonicAttached.html#acf6608d84917311e79fc7d9d437afc0d"
class="line">105</a></span>
Q_PROPERTY(<span class="keywordtype">bool</span>
<a href="classMnemonicAttached.html#acf6608d84917311e79fc7d9d437afc0d"
class="code hl_property">active</a> READ
<a href="classMnemonicAttached.html#acf6608d84917311e79fc7d9d437afc0d"
class="code hl_property">active</a> WRITE setActive NOTIFY activeChanged
FINAL)

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span>

</div>

<div class="line">

<span id="l00107"></span><span class="lineno">
107</span>public:<span class="comment"></span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno">
108</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno">
109</span><span class="comment"> \* \value ActionElement pushbuttons,
checkboxes etc</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno">
110</span><span class="comment"> \* \value DialogButton buttons for
dialogs</span>

</div>

<div class="line">

<span id="l00111"></span><span class="lineno">
111</span><span class="comment"> \* \value MenuItem Menu items</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno">
112</span><span class="comment"> \* \value FormLabel Buddy label in a
FormLayout</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno">
113</span><span class="comment"> \* \value SecondaryControl Other
controls that are considered not much important and low priority for
shortcuts</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno">
114</span><span class="comment"> \*/</span>

</div>

<div id="foldopen00115" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00115"></span><span class="lineno">
<a href="classMnemonicAttached.html#a8b1894946bedd3b1b51b46fbefc59b66"
class="line">115</a></span> enum
<a href="classMnemonicAttached.html#a8b1894946bedd3b1b51b46fbefc59b66"
class="code hl_enumeration">ControlType</a> {

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> ActionElement,

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span> DialogButton,

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span> MenuItem,

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span> FormLabel,

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span>
SecondaryControl,

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span> };

</div>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span>
Q_ENUM(ControlType)

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>
<span class="keyword">explicit</span>
<a href="classMnemonicAttached.html"
class="code hl_class">MnemonicAttached</a>(QObject \*parent =
<span class="keyword">nullptr</span>);

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>
<a href="classMnemonicAttached.html"
class="code hl_class">~MnemonicAttached</a>()
<span class="keyword">override</span>;

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span>
<span class="keywordtype">void</span>
setLabel(<span class="keyword">const</span> QString &text);

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span> QString
<a href="classMnemonicAttached.html#a7a18d6656a78578cab6f5d5e7b217a52"
class="code hl_property">label</a>() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span>

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span> QString
<a href="classMnemonicAttached.html#a155d6b3af5b93c12eb58b1173c4f6c0f"
class="code hl_property">richTextLabel</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span> QString
<a href="classMnemonicAttached.html#ae1120bb751bddc6165773ab1c17c8195"
class="code hl_property">mnemonicLabel</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span> QString
<a href="classMnemonicAttached.html#ae2cb7da63164f56ce94f2afe2dd24406"
class="code hl_property">plainTextLabel</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>
<span class="keywordtype">void</span>
setEnabled(<span class="keywordtype">bool</span>
<a href="classMnemonicAttached.html#a9926049d4e4d2b2da6321f01b4ec9e55"
class="code hl_property">enabled</a>);

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>
<span class="keywordtype">bool</span>
<a href="classMnemonicAttached.html#a9926049d4e4d2b2da6321f01b4ec9e55"
class="code hl_property">enabled</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>
<span class="keywordtype">void</span>
setControlType(<a href="classMnemonicAttached.html#a8b1894946bedd3b1b51b46fbefc59b66"
class="code hl_enumeration">MnemonicAttached::ControlType</a>
<a href="classMnemonicAttached.html#ae2b6e3bf6139a2a26555357958a3aaac"
class="code hl_property">controlType</a>);

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span> ControlType
<a href="classMnemonicAttached.html#ae2b6e3bf6139a2a26555357958a3aaac"
class="code hl_property">controlType</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span> QKeySequence
<a href="classMnemonicAttached.html#af269db885c8e96980af8b92b47ebcedd"
class="code hl_property">sequence</a>();

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span>

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span>
<span class="keywordtype">void</span>
setActive(<span class="keywordtype">bool</span>
<a href="classMnemonicAttached.html#acf6608d84917311e79fc7d9d437afc0d"
class="code hl_property">active</a>);

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>
<span class="keywordtype">bool</span>
<a href="classMnemonicAttached.html#acf6608d84917311e79fc7d9d437afc0d"
class="code hl_property">active</a>()
<span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span>

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span>
<span class="comment">// QML attached property</span>

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>
<span class="keyword">static</span> <a href="classMnemonicAttached.html"
class="code hl_class">MnemonicAttached</a>
\*qmlAttachedProperties(QObject
\*<span class="keywordtype">object</span>);

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno">
148</span><span class="keyword">protected</span>:

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span>
<span class="keywordtype">void</span> updateSequence();

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span>Q_SIGNALS:

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>
<span class="keywordtype">void</span> labelChanged();

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span>
<span class="keywordtype">void</span> enabledChanged();

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>
<span class="keywordtype">void</span> sequenceChanged();

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span>
<span class="keywordtype">void</span> richTextLabelChanged();

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span>
<span class="keywordtype">void</span> mnemonicLabelChanged();

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span>
<span class="keywordtype">void</span> plainTextLabelChanged();

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>
<span class="keywordtype">void</span> controlTypeChanged();

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span>
<span class="keywordtype">void</span> activeChanged();

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span>

</div>

<div class="line">

<span id="l00161"></span><span class="lineno">
161</span><span class="keyword">private</span>:

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span> QWindow
\*window() <span class="keyword">const</span>;

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span>

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span>
<span class="keywordtype">void</span> onAltPressed();

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span>
<span class="keywordtype">void</span> onAltReleased();

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span>
<span class="keywordtype">void</span> calculateWeights();

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span>
<span class="comment">// TODO: to have support for
DIALOG_BUTTON_EXTRA_WEIGHT etc, a type enum should be exported</span>

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>
<span class="keyword">enum</span> {

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span>
<span class="comment">// Additional weight for first character in
string</span>

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span>
FIRST_CHARACTER_EXTRA_WEIGHT = 50,

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>
<span class="comment">// Additional weight for the beginning of a
word</span>

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>
WORD_BEGINNING_EXTRA_WEIGHT = 50,

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span>
<span class="comment">// Additional weight for a 'wanted' accelerator ie
string with '&'</span>

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span>
WANTED_ACCEL_EXTRA_WEIGHT = 150,

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span>
<span class="comment">// Default weight for an 'action' widget (ie,
pushbuttons)</span>

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span>
ACTION_ELEMENT_WEIGHT = 50,

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span>
<span class="comment">// Additional weight for the dialog buttons
(large, we basically never want these reassigned)</span>

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span>
DIALOG_BUTTON_EXTRA_WEIGHT = 300,

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>
<span class="comment">// Weight for FormLayout labels (low)</span>

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>
FORM_LABEL_WEIGHT = 20,

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>
<span class="comment">// Weight for Secondary controls which are
considered less important (low)</span>

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span>
SECONDARY_CONTROL_WEIGHT = 10,

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span>
<span class="comment">// Default weight for menu items</span>

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span>
MENU_ITEM_WEIGHT = 250,

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span> };

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span>

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span>
<span class="comment">// order word letters by weight</span>

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span>
<span class="keywordtype">int</span> m_weight = 0;

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span>
<span class="keywordtype">int</span> m_baseWeight = 0;

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span>
<a href="classMnemonicAttached.html#a8b1894946bedd3b1b51b46fbefc59b66"
class="code hl_enumeration">ControlType</a> m_controlType =
SecondaryControl;

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span> QMap\<int,
QChar\> m_weights;

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span>

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span> QString
m_label;

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span> QString
m_actualRichTextLabel;

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span> QString
m_richTextLabel;

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span> QString
m_mnemonicLabel;

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span> QKeySequence
m_sequence;

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>
<span class="keywordtype">bool</span> m_enabled =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span>
<span class="keywordtype">bool</span> m_active =
<span class="keyword">false</span>;

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span>
QPointer\<QQuickWindow\> m_window;

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span>

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span>
<span class="comment">// global mapping of mnemonics</span>

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span>
<span class="comment">// TODO: map by QWindow</span>

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span>
<span class="keyword">static</span> QHash\<QKeySequence,
MnemonicAttached \*\> s_sequenceToObject;

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span>};

</div>

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span>

</div>

<div class="line">

<span id="l00210"></span><span class="lineno">
210</span>QML_DECLARE_TYPEINFO(<a href="classMnemonicAttached.html"
class="code hl_class">MnemonicAttached</a>, QML_HAS_ATTACHED_PROPERTIES)

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span>

</div>

<div class="line">

<span id="l00212"></span><span class="lineno">
212</span><span class="preprocessor">\#endif
</span><span class="comment">// MnemonicATTACHED_H</span>

</div>

<div id="aclassMnemonicAttached_html" class="ttc">

<div class="ttname">

[MnemonicAttached](classMnemonicAttached.html)

</div>

<div class="ttdoc">

An attached property used to calculate automated keyboard sequences to
trigger actions based upon the...

</div>

<div class="ttdef">

**Definition** [mnemonicattached.h:35](#l00034)

</div>

</div>

<div id="aclassMnemonicAttached_html_a155d6b3af5b93c12eb58b1173c4f6c0f"
class="ttc">

<div class="ttname">

[MnemonicAttached::richTextLabel](classMnemonicAttached.html#a155d6b3af5b93c12eb58b1173c4f6c0f)

</div>

<div class="ttdeci">

QString richTextLabel

</div>

<div class="ttdef">

**Definition** [mnemonicattached.h:55](#l00055)

</div>

</div>

<div id="aclassMnemonicAttached_html_a7a18d6656a78578cab6f5d5e7b217a52"
class="ttc">

<div class="ttname">

[MnemonicAttached::label](classMnemonicAttached.html#a7a18d6656a78578cab6f5d5e7b217a52)

</div>

<div class="ttdeci">

QString label

</div>

<div class="ttdef">

**Definition** [mnemonicattached.h:47](#l00047)

</div>

</div>

<div id="aclassMnemonicAttached_html_a8b1894946bedd3b1b51b46fbefc59b66"
class="ttc">

<div class="ttname">

[MnemonicAttached::ControlType](classMnemonicAttached.html#a8b1894946bedd3b1b51b46fbefc59b66)

</div>

<div class="ttdeci">

ControlType

</div>

<div class="ttdef">

**Definition** [mnemonicattached.h:115](#l00115)

</div>

</div>

<div id="aclassMnemonicAttached_html_a9926049d4e4d2b2da6321f01b4ec9e55"
class="ttc">

<div class="ttname">

[MnemonicAttached::enabled](classMnemonicAttached.html#a9926049d4e4d2b2da6321f01b4ec9e55)

</div>

<div class="ttdeci">

bool enabled

</div>

<div class="ttdef">

**Definition** [mnemonicattached.h:79](#l00079)

</div>

</div>

<div id="aclassMnemonicAttached_html_acf6608d84917311e79fc7d9d437afc0d"
class="ttc">

<div class="ttname">

[MnemonicAttached::active](classMnemonicAttached.html#acf6608d84917311e79fc7d9d437afc0d)

</div>

<div class="ttdeci">

bool active

</div>

<div class="ttdef">

**Definition** [mnemonicattached.h:105](#l00105)

</div>

</div>

<div id="aclassMnemonicAttached_html_ae1120bb751bddc6165773ab1c17c8195"
class="ttc">

<div class="ttname">

[MnemonicAttached::mnemonicLabel](classMnemonicAttached.html#ae1120bb751bddc6165773ab1c17c8195)

</div>

<div class="ttdeci">

QString mnemonicLabel

</div>

<div class="ttdef">

**Definition** [mnemonicattached.h:63](#l00063)

</div>

</div>

<div id="aclassMnemonicAttached_html_ae2b6e3bf6139a2a26555357958a3aaac"
class="ttc">

<div class="ttname">

[MnemonicAttached::controlType](classMnemonicAttached.html#ae2b6e3bf6139a2a26555357958a3aaac)

</div>

<div class="ttdeci">

MnemonicAttached::ControlType controlType

</div>

<div class="ttdef">

**Definition** [mnemonicattached.h:88](#l00088)

</div>

</div>

<div id="aclassMnemonicAttached_html_ae2cb7da63164f56ce94f2afe2dd24406"
class="ttc">

<div class="ttname">

[MnemonicAttached::plainTextLabel](classMnemonicAttached.html#ae2cb7da63164f56ce94f2afe2dd24406)

</div>

<div class="ttdeci">

QString plainTextLabel

</div>

<div class="ttdef">

**Definition** [mnemonicattached.h:70](#l00070)

</div>

</div>

<div id="aclassMnemonicAttached_html_af269db885c8e96980af8b92b47ebcedd"
class="ttc">

<div class="ttname">

[MnemonicAttached::sequence](classMnemonicAttached.html#af269db885c8e96980af8b92b47ebcedd)

</div>

<div class="ttdeci">

QKeySequence sequence

</div>

<div class="ttdef">

**Definition** [mnemonicattached.h:95](#l00095)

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
