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

PrivateActionToolButton.qml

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

<span id="l00006"></span><span class="lineno"> 6</span>pragma
ComponentBehavior: Bound

</div>

<div class="line">

<span id="l00007"></span><span class="lineno"> 7</span>

</div>

<div class="line">

<span id="l00008"></span><span class="lineno">
8</span><span class="keyword">import</span> QtQuick

</div>

<div class="line">

<span id="l00009"></span><span class="lineno"> 9</span>import QtQml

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

<span id="l00012"></span><span class="lineno"> 12</span>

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
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>QQC2.ToolButton
{

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span> id: control

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span> signal
menuAboutToShow()

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span> hoverEnabled:
true

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span> display:
QQC2.ToolButton.TextBesideIcon

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> property bool
showMenuArrow: !KL.DisplayHint.displayHintSet(action,
KL.DisplayHint.HideChildIndicator)

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> property int
position: QQC2.ToolBar.Header

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> property
list\<T.Action\> menuActions: {

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span>
<span class="keywordflow">return</span> (action as KC.Action)?.children
?? \[\]

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> }

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span>
<span class="keyword">property</span> Component menuComponent:
ActionsMenu {

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span> x:
control.position === QQC2.ToolBar.Footer ? parent.width - width : 0

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> y:
control.position === QQC2.ToolBar.Footer ? -height : 0

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span>
submenuComponent: ActionsMenu { }

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span> }

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span>
<span class="keyword">property</span> T.Menu menu: null

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>
<span class="comment">// We create the menu instance only when there are
any actual menu items.</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span>
<span class="comment">// This also happens in the background, avoiding
slowdowns due to menu item</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
<span class="comment">// creation on the main thread.</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>
onMenuActionsChanged: {

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span>
<span class="keywordflow">if</span> (menuComponent && menuActions.length
\> 0) {

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
<span class="keywordflow">if</span> (!menu) {

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>
<span class="keyword">const</span> setupIncubatedMenu = incubatedMenu
=\> {

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> menu =
incubatedMenu

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span>
<span class="comment">// Important: We handle the press on parent in the
parent, so ignore it here.</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>
menu.closePolicy = QQC2.Popup.CloseOnEscape \|
QQC2.Popup.CloseOnPressOutsideParent

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span>
menu.closed.connect(() =\> control.checked =
<span class="keyword">false</span>)

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span> menu.actions =
control.menuActions

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> }

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
<span class="keyword">const</span> incubator =
menuComponent.incubateObject(control, { actions: menuActions })

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span>
<span class="keywordflow">if</span> (incubator.status !==
Component.Ready) {

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span>
incubator.onStatusChanged = status =\> {

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>
<span class="keywordflow">if</span> (status === Component.Ready) {

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>
setupIncubatedMenu(incubator.object)

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> }

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span> }

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span>
setupIncubatedMenu(incubator.object);

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span> }

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> menu.actions =
menuActions

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span> }

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span> }

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> }

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> visible:
(action as KC.Action)?.visible ?? <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span> autoExclusive:
(action as
KC.<a href="classAction.html" class="code hl_class">Action</a>)?.autoExclusive
?? false

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>
<span class="comment">// Workaround for QTBUG-85941</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span> Binding {

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span> target: control

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> property:
<span class="stringliteral">"checkable"</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> value:
(control.action?.checkable ?? false) \|\| (control.menuActions.length \>
0)

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> restoreMode:
Binding.RestoreBinding

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> }

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span>
<span class="comment">// Important: This cannot be a direct
onVisibleChanged handler in the button</span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span>
<span class="comment">// because it breaks action assignment if we do
that. However, this slightly</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>
<span class="comment">// more indirect Connections object does not have
that effect.</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span> Connections {

</div>

<div class="line">

<span id="l00086"></span><span class="lineno"> 86</span> target: control

</div>

<div class="line">

<span id="l00087"></span><span class="lineno"> 87</span> function
onVisibleChanged() {

</div>

<div class="line">

<span id="l00088"></span><span class="lineno"> 88</span>
<span class="keywordflow">if</span> (!control.visible && control.menu &&
control.menu.visible) {

</div>

<div class="line">

<span id="l00089"></span><span class="lineno"> 89</span>
control.menu.dismiss()

</div>

<div class="line">

<span id="l00090"></span><span class="lineno"> 90</span> }

</div>

<div class="line">

<span id="l00091"></span><span class="lineno"> 91</span> }

</div>

<div class="line">

<span id="l00092"></span><span class="lineno"> 92</span> }

</div>

<div class="line">

<span id="l00093"></span><span class="lineno"> 93</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno"> 94</span> onToggled: {

</div>

<div class="line">

<span id="l00095"></span><span class="lineno"> 95</span>
<span class="keywordflow">if</span> (menuActions.length \> 0 && menu) {

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span>
<span class="keywordflow">if</span> (checked) {

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>
control.menuAboutToShow();

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span>
menu.popup(control, 0, control.height)

</div>

<div class="line">

<span id="l00099"></span><span class="lineno"> 99</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00100"></span><span class="lineno"> 100</span> menu.dismiss()

</div>

<div class="line">

<span id="l00101"></span><span class="lineno"> 101</span> }

</div>

<div class="line">

<span id="l00102"></span><span class="lineno"> 102</span> }

</div>

<div class="line">

<span id="l00103"></span><span class="lineno"> 103</span> }

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span>

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span> QQC2.ToolTip {

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span> visible:
control.hovered && text.length \> 0 && !(control.menu &&
control.menu.visible) && !control.pressed &&
!Platform.Settings.hasTransientTouchInput

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span> text: {

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
<span class="keyword">const</span> a = control.action;

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
<span class="keyword">const</span> ka = a as KC.Action

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span>
<span class="keywordflow">if</span> (a) {

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span> let tooltip;

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span>
<span class="comment">// Use the defiend tooltip, otherwise fallback to
the action's text where applicable.</span>

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span>
<span class="comment">// If the action has no text (bad!) then display
the shortcut if defined. Ultimately display no tooltip in the worst
case.</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span>
<span class="keywordflow">if</span> (ka?.tooltip && ka?.tooltip !==
ka.text) {

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span> tooltip =
ka.tooltip;

</div>

<div class="line">

<span id="l00116"></span><span class="lineno"> 116</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (a.text && control.display ===
QQC2.Button.IconOnly) {

</div>

<div class="line">

<span id="l00117"></span><span class="lineno"> 117</span> tooltip =
a.text;

</div>

<div class="line">

<span id="l00118"></span><span class="lineno"> 118</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (a.shortcut) {

</div>

<div class="line">

<span id="l00119"></span><span class="lineno"> 119</span>
<span class="keywordflow">return</span>
qsTranslate(<span class="stringliteral">"@info:tooltip %1 is a keyboard
shorcut"</span>, <span class="stringliteral">"Trigger this action with
%1"</span>).arg(a.shortcut);

</div>

<div class="line">

<span id="l00120"></span><span class="lineno"> 120</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00121"></span><span class="lineno"> 121</span>
<span class="keywordflow">return</span>
<span class="stringliteral">""</span>;

</div>

<div class="line">

<span id="l00122"></span><span class="lineno"> 122</span> }

</div>

<div class="line">

<span id="l00123"></span><span class="lineno"> 123</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>
<span class="comment">// Add shortcut to an existing tooltip if
defined.</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>
<span class="keywordflow">if</span> (a.shortcut) {

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span> tooltip =
qsTranslate(<span class="stringliteral">"@info:tooltip %1 is the tooltip
of an action, %2 is its keyboard shorcut"</span>,
<span class="stringliteral">"%1
(%2)"</span>).arg(tooltip).arg(a.shortcut);

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span> }

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>
<span class="keywordflow">return</span> tooltip;

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span> }

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span>
<span class="keywordflow">return</span>
<span class="stringliteral">""</span>;

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span> }

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span> }

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span>

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>
<span class="comment">// This will set showMenuArrow when using
qqc2-desktop-style.</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>
Accessible.role: (control.showMenuArrow && control.menuActions.length \>
0) ? Accessible.ButtonMenu : Accessible.Button

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span>
Accessible.ignored: !visible

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>}

</div>

<div id="aclassAction_html" class="ttc">

<div class="ttname">

[Action](classAction.html)

</div>

<div class="ttdoc">

An item that represents an abstract Action.

</div>

<div class="ttdef">

**Definition** [Action.qml:21](Action_8qml_source.html#l00021)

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
