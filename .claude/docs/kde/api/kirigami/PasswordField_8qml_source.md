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

PasswordField.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2019
Carl-Lucien Schwan \<carl@carlschwan.eu\></span>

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
org.kde.kirigami.controls as KC

</div>

<div class="line">

<span id="l00009"></span><span class="lineno">
9</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00010"></span><span class="lineno">
10</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00011"></span><span class="lineno">
11</span><span class="comment"> \qmltype PasswordField</span>

</div>

<div class="line">

<span id="l00012"></span><span class="lineno">
12</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno">
13</span><span class="comment"> \inherits ActionTextField</span>

</div>

<div class="line">

<span id="l00014"></span><span class="lineno">
14</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00015"></span><span class="lineno">
15</span><span class="comment"> \brief This is a standard password text
field.</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno">
16</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00017"></span><span class="lineno">
17</span><span class="comment"> Example usage:</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment"> \code</span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment"> import org.kde.kirigami as
Kirigami</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> Kirigami.PasswordField {</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> id: passwordField</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"> onAccepted: {</span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> // check if passwordField.text is
valid</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00027"></span><span class="lineno">
27</span><span class="comment"> \endcode</span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"></span>

</div>

<div id="foldopen00029" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00029"></span><span class="lineno">
<a href="classPasswordField.html" class="line">29</a></span><span class="comment">
\since 5.57</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno">
30</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00031"></span><span class="lineno">
31</span>KC.ActionTextField {

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span> id: root

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> \brief This property tells whether the
password will be displayed in cleartext rather than obfuscated.</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> default: \c false</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
<a href="classPasswordField.html#a7c67b8999488e0dba50d860cd8070f5e"
class="line">38</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> \since 5.57</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span> property bool
showPassword: false

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> echoMode:
root.showPassword ? TextInput.Normal : TextInput.Password

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>
placeholderText: qsTr("Password")

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>
inputMethodHints: Qt.ImhNoAutoUppercase \| Qt.ImhNoPredictiveText \|
Qt.ImhSensitiveData

</div>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span> rightActions:
KC.Action {

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span> text:
root.<a href="classPasswordField.html#a7c67b8999488e0dba50d860cd8070f5e"
class="code hl_property">showPassword</a> ?
qsTr(<span class="stringliteral">"Hide Password"</span>) :
qsTr(<span class="stringliteral">"Show Password"</span>)

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span> icon.name:
root.<a href="classPasswordField.html#a7c67b8999488e0dba50d860cd8070f5e"
class="code hl_property">showPassword</a> ?
<span class="stringliteral">"password-show-off"</span> :
<span class="stringliteral">"password-show-on"</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> onTriggered:
root.<a href="classPasswordField.html#a7c67b8999488e0dba50d860cd8070f5e"
class="code hl_property">showPassword</a> =
!root.<a href="classPasswordField.html#a7c67b8999488e0dba50d860cd8070f5e"
class="code hl_property">showPassword</a>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span> }

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span> Keys.onPressed:
event =\> {

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>
<span class="keywordflow">if</span> (event.matches(StandardKey.Undo)) {

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span>
<span class="comment">// Disable undo action for security reasons</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span>
<span class="comment">// See QTBUG-103934</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> event.accepted
= true

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span> }

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span> }

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span>}

</div>

<div id="aclassPasswordField_html_a7c67b8999488e0dba50d860cd8070f5e"
class="ttc">

<div class="ttname">

[PasswordField::showPassword](classPasswordField.html#a7c67b8999488e0dba50d860cd8070f5e)

</div>

<div class="ttdeci">

bool showPassword

</div>

<div class="ttdoc">

This property tells whether the password will be displayed in cleartext
rather than obfuscated.

</div>

<div class="ttdef">

**Definition** [PasswordField.qml:38](#l00038)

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
