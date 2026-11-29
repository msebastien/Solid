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

DialogHeaderTopContent.qml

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
2</span><span class="comment"> SPDX-FileCopyrightText: 2021 Devin Lin
\<espidev@gmail.com\></span>

</div>

<div class="line">

<span id="l00003"></span><span class="lineno">
3</span><span class="comment"> SPDX-FileCopyrightText: 2021 Noah Davis
\<noahadvs@gmail.com\></span>

</div>

<div class="line">

<span id="l00004"></span><span class="lineno">
4</span><span class="comment"> SPDX-FileCopyrightText: 2022 ivan
tkachenko \<me@ratijas.tk\></span>

</div>

<div class="line">

<span id="l00005"></span><span class="lineno">
5</span><span class="comment"> SPDX-FileCopyrightText: 2025 Nate Graham
\<nate@kde.org\></span>

</div>

<div class="line">

<span id="l00006"></span><span class="lineno">
6</span><span class="comment"> SPDX-License-Identifier: LGPL-2.1-only OR
LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL</span>

</div>

<div class="line">

<span id="l00007"></span><span class="lineno">
7</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno"> 8</span>

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="keyword">import</span> QtQuick

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
QtQuick.Layouts

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
QtQuick.Templates as T

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>import
QtQuick.Controls as QQC2

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>import
org.kde.kirigami.controls as KirigamiControls

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> \qmltype DialogHeaderTopContent</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \inqmlmodule
org.kde.kirigami.dialogs</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \brief Standard top content for a
Dialog, including header text and an</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> optional close button.</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> Provides appropriate padding and a
bottom separator when the dialog's content</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> is scrollable.</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> Chiefly useful as the first item in a
\`ColumnLayout\` inside a custom header,</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> for when you want a custom header that
only consists of extra content, and</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> does not need to override the standard
content. Example usage for a this:</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> \qml</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span><span class="comment"> import QtQuick</span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> import QtQuick.Layouts</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> import org.kde.kirigami.dialogs as
KDialogs</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> Kirigami.Dialog {</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> id: myDialog</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> title: i18n("My Dialog")</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> standardButtons: Kirigami.Dialog.Ok \|
Kirigami.Dialog.Cancel</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> header: KDialogs.DialogHeader {</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> dialog: myDialog</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> contentItem: ColumnLayout {</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> Spacing:
Kirigami.Units.smallSpacing</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> KDialogs.DialogHeaderTopContent {</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> dialog: myDialog</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> \[...\]</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> \[...\]</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> }</span>

</div>

<div id="foldopen00058" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00058"></span><span class="lineno">
<a href="classDialogHeaderTopContent.html" class="line">58</a></span><span class="comment">
\endqml</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span>RowLayout {

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span> id: root

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> \qmlproperty Dialog
DialogHeaderTopContent::dialog</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> <a
href="classDialogHeaderTopContent.html#a53e356e7ad36481360e53806c7b74a29"
class="line">66</a></span><span class="comment"> This property points to
the parent dialog, some of whose properties</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> need to be available here.</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
68</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> required
property T.Dialog dialog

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
72</span><span class="comment"> \qmlproperty bool
DialogHeaderTopContent::showCloseButton</span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> <a
href="classDialogHeaderTopContent.html#a415d664cfaf6f73cb70a2ca6df99cd1d"
class="line">74</a></span><span class="comment"> Whether the close
button should be visible.</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> Defaults to \c true.</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> property alias
showCloseButton: closeButton.visible

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span>

</div>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> spacing:
Platform.Units.smallSpacing

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>
KirigamiControls.Heading {

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>
Layout.fillWidth: true

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
Layout.alignment: Qt.AlignVCenter

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> text:
root.dialog.title.length === 0 ? " " : root.dialog.title
<span class="comment">// always have text to ensure header height</span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> textFormat:
Text.PlainText

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span> elide:
Text.ElideRight

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span>
<span class="comment">// use tooltip for long text that is elided</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span>
QQC2.ToolTip.visible: truncated && titleHoverHandler.hovered

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span>
QQC2.ToolTip.text: root.dialog.title

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> HoverHandler {

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span> id:
titleHoverHandler

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> }

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span> }

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> QQC2.ToolButton
{

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span> id:
closeButton

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span>
Layout.alignment: Qt.AlignRight \| Qt.AlignTop

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span> icon.name:
hovered ? <span class="stringliteral">"window-close"</span> :
<span class="stringliteral">"window-close-symbolic"</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span> text:
qsTr(<span class="stringliteral">"Close"</span>,
<span class="stringliteral">"@action:button close dialog"</span>)

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span> display:
QQC2.AbstractButton.IconOnly

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span> visible:
(root.dialog as
<a href="classDialog.html" class="code hl_class">Dialog</a>)?.showCloseButton
?? true

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span> onClicked:
root.dialog.reject()

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span> }

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>}

</div>

<div id="aclassDialog_html" class="ttc">

<div class="ttname">

[Dialog](classDialog.html)

</div>

<div class="ttdoc">

Popup dialog that is used for short tasks and user interaction.

</div>

<div class="ttdef">

**Definition** [Dialog.qml:117](Dialog_8qml_source.html#l00117)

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
