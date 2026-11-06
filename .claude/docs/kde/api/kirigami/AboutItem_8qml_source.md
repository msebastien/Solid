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

AboutItem.qml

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
2</span><span class="comment"> \* SPDX-FileCopyrightText: 2018 Aleix Pol
Gonzalez \<aleixpol@blue-systems.com\></span>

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

<span id="l00007"></span><span class="lineno"> 7</span>pragma
ComponentBehavior: Bound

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
QtQuick.Controls as QQC2

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
QtQuick.Layouts

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>import
QtQuick.Window

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>import
org.kde.kirigami.platform as Platform

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span>import
org.kde.kirigami.primitives as Primitives

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>import
org.kde.kirigami.forms as KF

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span>import
org.kde.kirigami.controls as KC

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno">
18</span><span class="comment">//TODO: Kf6: move somewhere else which
can depend from KAboutData?</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00019"></span><span class="lineno">
19</span><span class="comment">/\*!</span>

</div>

<div class="line">

<span id="l00020"></span><span class="lineno">
20</span><span class="comment"> \qmltype AboutItem</span>

</div>

<div class="line">

<span id="l00021"></span><span class="lineno">
21</span><span class="comment"> \inqmlmodule org.kde.kirigami</span>

</div>

<div class="line">

<span id="l00022"></span><span class="lineno">
22</span><span class="comment"> \brief An about item that displays the
about data.</span>

</div>

<div class="line">

<span id="l00023"></span><span class="lineno">
23</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00024"></span><span class="lineno">
24</span><span class="comment"> Allows to show the copyright notice of
the application</span>

</div>

<div class="line">

<span id="l00025"></span><span class="lineno">
25</span><span class="comment"> together with the contributors and some
information of which platform it's</span>

</div>

<div class="line">

<span id="l00026"></span><span class="lineno">
26</span><span class="comment"> running on.</span>

</div>

<div id="foldopen00027" class="foldopen" data-start="{" data-end="};">

<div class="line">

<span id="l00027"></span><span class="lineno">
<a href="classAboutItem.html" class="line">27</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00028"></span><span class="lineno">
28</span><span class="comment"> \since 5.87</span>

</div>

<div class="line">

<span id="l00029"></span><span class="lineno">
29</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span>Item {

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> id:
aboutItem<span class="comment"></span>

</div>

<div class="line">

<span id="l00032"></span><span class="lineno">
32</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno">
33</span><span class="comment"> \brief This property holds an object
with the same shape as KAboutData.</span>

</div>

<div class="line">

<span id="l00034"></span><span class="lineno">
34</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00035"></span><span class="lineno">
35</span><span class="comment"> Example usage:</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno">
36</span><span class="comment"> \badcode</span>

</div>

<div class="line">

<span id="l00037"></span><span class="lineno">
37</span><span class="comment"> aboutData: {</span>

</div>

<div class="line">

<span id="l00038"></span><span class="lineno">
38</span><span class="comment"> "displayName" : "KirigamiApp",</span>

</div>

<div class="line">

<span id="l00039"></span><span class="lineno">
39</span><span class="comment"> "productName" : "kirigami/app",</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno">
40</span><span class="comment"> "componentName" : "kirigamiapp",</span>

</div>

<div class="line">

<span id="l00041"></span><span class="lineno">
41</span><span class="comment"> "shortDescription" : "A Kirigami
example",</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno">
42</span><span class="comment"> "homepage" : "",</span>

</div>

<div class="line">

<span id="l00043"></span><span class="lineno">
43</span><span class="comment"> "bugAddress" :
"submit@bugs.kde.org",</span>

</div>

<div class="line">

<span id="l00044"></span><span class="lineno">
44</span><span class="comment"> "version" : "5.14.80",</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno">
45</span><span class="comment"> "otherText" : "",</span>

</div>

<div class="line">

<span id="l00046"></span><span class="lineno">
46</span><span class="comment"> "authors" : \[</span>

</div>

<div class="line">

<span id="l00047"></span><span class="lineno">
47</span><span class="comment"> {</span>

</div>

<div class="line">

<span id="l00048"></span><span class="lineno">
48</span><span class="comment"> "name" : "...",</span>

</div>

<div class="line">

<span id="l00049"></span><span class="lineno">
49</span><span class="comment"> "task" : "",</span>

</div>

<div class="line">

<span id="l00050"></span><span class="lineno">
50</span><span class="comment"> "emailAddress" :
"somebody@kde.org",</span>

</div>

<div class="line">

<span id="l00051"></span><span class="lineno">
51</span><span class="comment"> "webAddress" : "",</span>

</div>

<div class="line">

<span id="l00052"></span><span class="lineno">
52</span><span class="comment"> "ocsUsername" : ""</span>

</div>

<div class="line">

<span id="l00053"></span><span class="lineno">
53</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00054"></span><span class="lineno">
54</span><span class="comment"> \],</span>

</div>

<div class="line">

<span id="l00055"></span><span class="lineno">
55</span><span class="comment"> "credits" : \[\],</span>

</div>

<div class="line">

<span id="l00056"></span><span class="lineno">
56</span><span class="comment"> "translators" : \[\],</span>

</div>

<div class="line">

<span id="l00057"></span><span class="lineno">
57</span><span class="comment"> "licenses" : \[</span>

</div>

<div class="line">

<span id="l00058"></span><span class="lineno">
58</span><span class="comment"> {</span>

</div>

<div class="line">

<span id="l00059"></span><span class="lineno">
59</span><span class="comment"> "name" : "GPL v2",</span>

</div>

<div class="line">

<span id="l00060"></span><span class="lineno">
60</span><span class="comment"> "text" : "long, boring, license
text",</span>

</div>

<div class="line">

<span id="l00061"></span><span class="lineno">
61</span><span class="comment"> "spdx" : "GPL-2.0"</span>

</div>

<div class="line">

<span id="l00062"></span><span class="lineno">
62</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00063"></span><span class="lineno">
63</span><span class="comment"> \],</span>

</div>

<div class="line">

<span id="l00064"></span><span class="lineno">
64</span><span class="comment"> "copyrightStatement" : "© 2010-2018
Plasma Development Team",</span>

</div>

<div class="line">

<span id="l00065"></span><span class="lineno">
65</span><span class="comment"> "desktopFileName" :
"org.kde.kirigamiapp"</span>

</div>

<div class="line">

<span id="l00066"></span><span class="lineno">
66</span><span class="comment"> }</span>

</div>

<div class="line">

<span id="l00067"></span><span class="lineno">
67</span><span class="comment"> \endcode</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno">
<a href="classAboutItem.html#a2e455ffb7b5719a890afb4ae0e71977f"
class="line">68</a></span><span class="comment"></span>

</div>

<div class="line">

<span id="l00069"></span><span class="lineno">
69</span><span class="comment"> \sa KAboutData</span>

</div>

<div class="line">

<span id="l00070"></span><span class="lineno">
70</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> property var
aboutData

</div>

<div class="line">

<span id="l00072"></span><span class="lineno">
72</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00073"></span><span class="lineno">
73</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno">
<a href="classAboutItem.html#a4c39ab79073b11bfe33abc78a8bfae8f"
class="line">74</a></span><span class="comment"> \brief This property
holds a link to a "Get Involved" page.</span>

</div>

<div class="line">

<span id="l00075"></span><span class="lineno">
75</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00076"></span><span class="lineno">
76</span><span class="comment"> default:
"https://community.kde.org/Get_Involved" when application id starts with
"org.kde.", otherwise it is empty.</span>

</div>

<div class="line">

<span id="l00077"></span><span class="lineno">
77</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span> property url
getInvolvedUrl: aboutData.desktopFileName.startsWith("org.kde.") ?
<span class="stringliteral">"https://community.kde.org/Get_Involved"</span>
: <span class="stringliteral">""</span>

</div>

<div class="line">

<span id="l00079"></span><span class="lineno">
79</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00080"></span><span class="lineno">
<a href="classAboutItem.html#a260d2005ec82792b2af06da5a3317e9e"
class="line">80</a></span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00081"></span><span class="lineno">
81</span><span class="comment"> \brief This property holds a link to a
"Donate" page.</span>

</div>

<div class="line">

<span id="l00082"></span><span class="lineno">
82</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00083"></span><span class="lineno">
83</span><span class="comment"> default:
"https://kde.org/community/donations" when application id starts with
"org.kde.", otherwise it is empty.</span>

</div>

<div class="line">

<span id="l00084"></span><span class="lineno">
84</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00085"></span><span class="lineno"> 85</span> property url
<a href="classAboutItem.html#a260d2005ec82792b2af06da5a3317e9e"
class="code hl_property">donateUrl</a>:
<a href="classAboutItem.html#a2e455ffb7b5719a890afb4ae0e71977f"
class="code hl_property">aboutData</a>.desktopFileName.startsWith(<span class="stringliteral">"org.kde."</span>)
?
<span class="stringliteral">"https://kde.org/community/donations"</span>
: <span class="stringliteral">""</span>

</div>

<div class="line">

<span id="l00086"></span><span class="lineno">
86</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00087"></span><span class="lineno">
87</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00088"></span><span class="lineno">
88</span><span class="comment"> \brief This property defines whether to
show "Libraries in use".</span>

</div>

<div class="line">

<span id="l00089"></span><span class="lineno">
89</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00090"></span><span class="lineno">
<a href="classAboutItem.html#a1a8201609fe4650d1262082bce7c70fa"
class="line">90</a></span><span class="comment"> Set it to false when
the about data describes a plugin rather than the</span>

</div>

<div class="line">

<span id="l00091"></span><span class="lineno">
91</span><span class="comment"> application itself.</span>

</div>

<div class="line">

<span id="l00092"></span><span class="lineno">
92</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00093"></span><span class="lineno">
93</span><span class="comment"> default: \c true</span>

</div>

<div class="line">

<span id="l00094"></span><span class="lineno">
94</span><span class="comment"> \since 6.32</span>

</div>

<div class="line">

<span id="l00095"></span><span class="lineno">
<a href="classAboutItem.html#ac459e06d4272dc81c1d56f6e364c6fd1"
class="line">95</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00096"></span><span class="lineno"> 96</span> property bool
<a href="classAboutItem.html#a1a8201609fe4650d1262082bce7c70fa"
class="code hl_property">showLibraries</a>: true

</div>

<div class="line">

<span id="l00097"></span><span class="lineno"> 97</span>

</div>

<div class="line">

<span id="l00098"></span><span class="lineno"> 98</span> property bool
\_usePageStack: false

</div>

<div class="line">

<span id="l00099"></span><span class="lineno">
99</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00100"></span><span class="lineno">
100</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00101"></span><span class="lineno">
101</span><span class="comment"> \qmlproperty bool wideMode</span>

</div>

<div class="line">

<span id="l00102"></span><span class="lineno">
102</span><span class="comment"> Deprecated: this property has no
effect</span>

</div>

<div class="line">

<span id="l00103"></span><span class="lineno">
<a href="classAboutItem.html#a5bc2cec7850879eb7114b11692c01b46"
class="line">103</a></span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00104"></span><span class="lineno"> 104</span> property bool
<a href="classAboutItem.html#ac459e06d4272dc81c1d56f6e364c6fd1"
class="code hl_property">wideMode</a>: false

</div>

<div class="line">

<span id="l00105"></span><span class="lineno"> 105</span>

</div>

<div class="line">

<span id="l00106"></span><span class="lineno"> 106</span> default
property alias \_content: form.data

</div>

<div class="line">

<span id="l00107"></span><span class="lineno"> 107</span>

</div>

<div class="line">

<span id="l00108"></span><span class="lineno"> 108</span>
<span class="comment">// if aboutData is a native KAboutData object,
avatarUrl should be a proper url instance,</span>

</div>

<div class="line">

<span id="l00109"></span><span class="lineno"> 109</span>
<span class="comment">// otherwise if it was defined as a string in pure
JavaScript it should work too.</span>

</div>

<div class="line">

<span id="l00110"></span><span class="lineno"> 110</span> readonly
property bool \_\_hasAvatars:
aboutItem.<a href="classAboutItem.html#a2e455ffb7b5719a890afb4ae0e71977f"
class="code hl_property">aboutData</a>.authors.some(\_\_hasAvatar)

</div>

<div class="line">

<span id="l00111"></span><span class="lineno"> 111</span>

</div>

<div class="line">

<span id="l00112"></span><span class="lineno"> 112</span> function
\_\_hasAvatar(person): bool {

</div>

<div class="line">

<span id="l00113"></span><span class="lineno"> 113</span> return typeof
person.avatarUrl !== <span class="stringliteral">"undefined"</span>

</div>

<div class="line">

<span id="l00114"></span><span class="lineno"> 114</span> &&
person.avatarUrl.toString().length \> 0;

</div>

<div class="line">

<span id="l00115"></span><span class="lineno"> 115</span> }

</div>

<div class="line">

<span id="l00116"></span><span class="lineno">
116</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00117"></span><span class="lineno">
117</span><span class="comment"> /\*!</span>

</div>

<div class="line">

<span id="l00118"></span><span class="lineno">
118</span><span class="comment"> \brief This property controls whether
to load avatars by URL.</span>

</div>

<div class="line">

<span id="l00119"></span><span class="lineno">
119</span><span class="comment"></span>

</div>

</div>

<div class="line">

<span id="l00120"></span><span class="lineno">
120</span><span class="comment"> If set to false, a fallback "user" icon
will be displayed.</span>

</div>

<div class="line">

<span id="l00121"></span><span class="lineno">
121</span><span class="comment"></span>

</div>

<div class="line">

<span id="l00122"></span><span class="lineno">
122</span><span class="comment"> default: false</span>

</div>

<div class="line">

<span id="l00123"></span><span class="lineno">
123</span><span class="comment"> \*/</span>

</div>

<div class="line">

<span id="l00124"></span><span class="lineno"> 124</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span> loadAvatars:
<span class="keyword">false</span>

</div>

<div class="line">

<span id="l00125"></span><span class="lineno"> 125</span>

</div>

<div class="line">

<span id="l00126"></span><span class="lineno"> 126</span>
implicitHeight: form.implicitHeight

</div>

<div class="line">

<span id="l00127"></span><span class="lineno"> 127</span> implicitWidth:
form.implicitWidth

</div>

<div class="line">

<span id="l00128"></span><span class="lineno"> 128</span>

</div>

<div class="line">

<span id="l00129"></span><span class="lineno"> 129</span> Component {

</div>

<div class="line">

<span id="l00130"></span><span class="lineno"> 130</span> id:
personDelegate

</div>

<div class="line">

<span id="l00131"></span><span class="lineno"> 131</span>

</div>

<div class="line">

<span id="l00132"></span><span class="lineno"> 132</span> KF.FormEntry {

</div>

<div class="line">

<span id="l00133"></span><span class="lineno"> 133</span> id: delegate

</div>

<div class="line">

<span id="l00134"></span><span class="lineno"> 134</span>

</div>

<div class="line">

<span id="l00135"></span><span class="lineno"> 135</span>
<span class="comment">// type: KAboutPerson \| { name?, task?,
emailAddress?, webAddress?, avatarUrl? }</span>

</div>

<div class="line">

<span id="l00136"></span><span class="lineno"> 136</span> required
<span class="keyword">property</span> var modelData

</div>

<div class="line">

<span id="l00137"></span><span class="lineno"> 137</span>

</div>

<div class="line">

<span id="l00138"></span><span class="lineno"> 138</span>
<span class="keyword">property</span>
<span class="keywordtype">bool</span> hasAvatar:
aboutItem.\_\_hasAvatar(modelData)

</div>

<div class="line">

<span id="l00139"></span><span class="lineno"> 139</span>

</div>

<div class="line">

<span id="l00140"></span><span class="lineno"> 140</span>

</div>

<div class="line">

<span id="l00141"></span><span class="lineno"> 141</span> leadingItems:
KC.Avatar {

</div>

<div class="line">

<span id="l00142"></span><span class="lineno"> 142</span> implicitWidth:
Platform.Units.iconSizes.medium

</div>

<div class="line">

<span id="l00143"></span><span class="lineno"> 143</span>
implicitHeight: implicitWidth

</div>

<div class="line">

<span id="l00144"></span><span class="lineno"> 144</span> name:
delegate.modelData.name

</div>

<div class="line">

<span id="l00145"></span><span class="lineno"> 145</span> source: {

</div>

<div class="line">

<span id="l00146"></span><span class="lineno"> 146</span>
<span class="keywordflow">if</span> (delegate.hasAvatar &&
aboutItem.loadAvatars) {

</div>

<div class="line">

<span id="l00147"></span><span class="lineno"> 147</span>
<span class="comment">// Appending to the params of the url does not
work, thus the search is set</span>

</div>

<div class="line">

<span id="l00148"></span><span class="lineno"> 148</span>
<span class="keyword">const</span> url =
<span class="keyword">new</span> URL(delegate.modelData.avatarUrl);

</div>

<div class="line">

<span id="l00149"></span><span class="lineno"> 149</span>
<span class="keyword">const</span> params =
<span class="keyword">new</span> URLSearchParams(url.search);

</div>

<div class="line">

<span id="l00150"></span><span class="lineno"> 150</span>
params.append(<span class="stringliteral">"s"</span>, width);

</div>

<div class="line">

<span id="l00151"></span><span class="lineno"> 151</span> url.search =
params.toString();

</div>

<div class="line">

<span id="l00152"></span><span class="lineno"> 152</span>
<span class="keywordflow">return</span> url;

</div>

<div class="line">

<span id="l00153"></span><span class="lineno"> 153</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00154"></span><span class="lineno"> 154</span>
<span class="keywordflow">return</span>
<span class="stringliteral">""</span>;

</div>

<div class="line">

<span id="l00155"></span><span class="lineno"> 155</span> }

</div>

<div class="line">

<span id="l00156"></span><span class="lineno"> 156</span> }

</div>

<div class="line">

<span id="l00157"></span><span class="lineno"> 157</span> }

</div>

<div class="line">

<span id="l00158"></span><span class="lineno"> 158</span>

</div>

<div class="line">

<span id="l00159"></span><span class="lineno"> 159</span> contentItem:
QQC2.Label {

</div>

<div class="line">

<span id="l00160"></span><span class="lineno"> 160</span> readonly
<span class="keyword">property</span>
<span class="keywordtype">bool</span> withTask:
typeof(delegate.modelData.task) !==
<span class="stringliteral">"undefined"</span> &&
delegate.modelData.task.length \> 0

</div>

<div class="line">

<span id="l00161"></span><span class="lineno"> 161</span>
<span class="comment">// Without a subtitle nothing else fills the row,
which would push the name away from the avatar</span>

</div>

<div class="line">

<span id="l00162"></span><span class="lineno"> 162</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00163"></span><span class="lineno"> 163</span> text:
delegate.modelData.name

</div>

<div class="line">

<span id="l00164"></span><span class="lineno"> 164</span> wrapMode:
Text.WordWrap

</div>

<div class="line">

<span id="l00165"></span><span class="lineno"> 165</span> }

</div>

<div class="line">

<span id="l00166"></span><span class="lineno"> 166</span>

</div>

<div class="line">

<span id="l00167"></span><span class="lineno"> 167</span> subtitle:
delegate.modelData.task

</div>

<div class="line">

<span id="l00168"></span><span class="lineno"> 168</span>

</div>

<div class="line">

<span id="l00169"></span><span class="lineno"> 169</span> trailingItems:
\[

</div>

<div class="line">

<span id="l00170"></span><span class="lineno"> 170</span>
QQC2.ToolButton {

</div>

<div class="line">

<span id="l00171"></span><span class="lineno"> 171</span> visible:
typeof(delegate.modelData.ocsUsername) !==
<span class="stringliteral">"undefined"</span> &&
delegate.modelData.ocsUsername.length \> 0

</div>

<div class="line">

<span id="l00172"></span><span class="lineno"> 172</span> icon.name:
<span class="stringliteral">"get-hot-new-stuff-symbolic"</span>

</div>

<div class="line">

<span id="l00173"></span><span class="lineno"> 173</span>
QQC2.ToolTip.delay: Platform.Units.toolTipDelay

</div>

<div class="line">

<span id="l00174"></span><span class="lineno"> 174</span>
QQC2.ToolTip.visible: hovered

</div>

<div class="line">

<span id="l00175"></span><span class="lineno"> 175</span>
QQC2.ToolTip.text: qsTr(<span class="stringliteral">"Visit %1's KDE
Store page"</span>).arg(delegate.modelData.name)

</div>

<div class="line">

<span id="l00176"></span><span class="lineno"> 176</span> onClicked:
Qt.openUrlExternally(<span class="stringliteral">"https://store.kde.org/u/%1"</span>.arg(delegate.modelData.ocsUsername))

</div>

<div class="line">

<span id="l00177"></span><span class="lineno"> 177</span> },

</div>

<div class="line">

<span id="l00178"></span><span class="lineno"> 178</span>
QQC2.ToolButton {

</div>

<div class="line">

<span id="l00179"></span><span class="lineno"> 179</span> visible:
typeof(delegate.modelData.webAddress) !==
<span class="stringliteral">"undefined"</span> &&
delegate.modelData.webAddress.length \> 0

</div>

<div class="line">

<span id="l00180"></span><span class="lineno"> 180</span> icon.name:
<span class="stringliteral">"globe"</span>

</div>

<div class="line">

<span id="l00181"></span><span class="lineno"> 181</span>
QQC2.ToolTip.delay: Platform.Units.toolTipDelay

</div>

<div class="line">

<span id="l00182"></span><span class="lineno"> 182</span>
QQC2.ToolTip.visible: hovered

</div>

<div class="line">

<span id="l00183"></span><span class="lineno"> 183</span>
QQC2.ToolTip.text: (typeof(delegate.modelData.webAddress) ===
<span class="stringliteral">"undefined"</span> &&
delegate.modelData.webAddress.length \> 0) ?
<span class="stringliteral">""</span> : delegate.modelData.webAddress

</div>

<div class="line">

<span id="l00184"></span><span class="lineno"> 184</span> onClicked:
Qt.openUrlExternally(delegate.modelData.webAddress)

</div>

<div class="line">

<span id="l00185"></span><span class="lineno"> 185</span> },

</div>

<div class="line">

<span id="l00186"></span><span class="lineno"> 186</span>
QQC2.ToolButton {

</div>

<div class="line">

<span id="l00187"></span><span class="lineno"> 187</span> visible:
typeof(delegate.modelData.emailAddress) !==
<span class="stringliteral">"undefined"</span> &&
delegate.modelData.emailAddress.length \> 0

</div>

<div class="line">

<span id="l00188"></span><span class="lineno"> 188</span> icon.name:
<span class="stringliteral">"mail-sent"</span>

</div>

<div class="line">

<span id="l00189"></span><span class="lineno"> 189</span>
QQC2.ToolTip.delay: Platform.Units.toolTipDelay

</div>

<div class="line">

<span id="l00190"></span><span class="lineno"> 190</span>
QQC2.ToolTip.visible: hovered

</div>

<div class="line">

<span id="l00191"></span><span class="lineno"> 191</span>
QQC2.ToolTip.text: qsTr(<span class="stringliteral">"Send an email to
%1"</span>).arg(delegate.modelData.emailAddress)

</div>

<div class="line">

<span id="l00192"></span><span class="lineno"> 192</span> onClicked:
Qt.openUrlExternally(<span class="stringliteral">"mailto:%1"</span>.arg(delegate.modelData.emailAddress))

</div>

<div class="line">

<span id="l00193"></span><span class="lineno"> 193</span> }

</div>

<div class="line">

<span id="l00194"></span><span class="lineno"> 194</span> \]

</div>

<div class="line">

<span id="l00195"></span><span class="lineno"> 195</span> }

</div>

<div class="line">

<span id="l00196"></span><span class="lineno"> 196</span> }

</div>

<div class="line">

<span id="l00197"></span><span class="lineno"> 197</span>

</div>

<div class="line">

<span id="l00198"></span><span class="lineno"> 198</span> KF.Form {

</div>

<div class="line">

<span id="l00199"></span><span class="lineno"> 199</span> id: form

</div>

<div class="line">

<span id="l00200"></span><span class="lineno"> 200</span>

</div>

<div class="line">

<span id="l00201"></span><span class="lineno"> 201</span> anchors.fill:
parent

</div>

<div class="line">

<span id="l00202"></span><span class="lineno"> 202</span>

</div>

<div class="line">

<span id="l00203"></span><span class="lineno"> 203</span> KF.FormGroup {

</div>

<div class="line">

<span id="l00204"></span><span class="lineno"> 204</span> KF.FormEntry {

</div>

<div class="line">

<span id="l00205"></span><span class="lineno"> 205</span> contentItem:
ColumnLayout {

</div>

<div class="line">

<span id="l00206"></span><span class="lineno"> 206</span> KC.Heading {

</div>

<div class="line">

<span id="l00207"></span><span class="lineno"> 207</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00208"></span><span class="lineno"> 208</span> text:
aboutItem.aboutData.displayName + <span class="stringliteral">"
"</span> + aboutItem.aboutData.version

</div>

<div class="line">

<span id="l00209"></span><span class="lineno"> 209</span> }

</div>

<div class="line">

<span id="l00210"></span><span class="lineno"> 210</span> KC.Heading {

</div>

<div class="line">

<span id="l00211"></span><span class="lineno"> 211</span>
Layout.fillWidth: <span class="keyword">true</span>

</div>

<div class="line">

<span id="l00212"></span><span class="lineno"> 212</span> level: 3

</div>

<div class="line">

<span id="l00213"></span><span class="lineno"> 213</span> type:
KC.Heading.Type.Secondary

</div>

<div class="line">

<span id="l00214"></span><span class="lineno"> 214</span> wrapMode:
Text.WordWrap

</div>

<div class="line">

<span id="l00215"></span><span class="lineno"> 215</span> text:
aboutItem.aboutData.shortDescription

</div>

<div class="line">

<span id="l00216"></span><span class="lineno"> 216</span> }

</div>

<div class="line">

<span id="l00217"></span><span class="lineno"> 217</span> }

</div>

<div class="line">

<span id="l00218"></span><span class="lineno"> 218</span> leadingItems:
Primitives.Icon {

</div>

<div class="line">

<span id="l00219"></span><span class="lineno"> 219</span>
Layout.preferredHeight: Platform.Units.iconSizes.huge

</div>

<div class="line">

<span id="l00220"></span><span class="lineno"> 220</span>
Layout.preferredWidth: height

</div>

<div class="line">

<span id="l00221"></span><span class="lineno"> 221</span>
Layout.maximumWidth: aboutItem.width / 3;

</div>

<div class="line">

<span id="l00222"></span><span class="lineno"> 222</span>
Layout.rightMargin: Platform.Units.largeSpacing

</div>

<div class="line">

<span id="l00223"></span><span class="lineno"> 223</span> source:
aboutItem.aboutData.programLogo \|\|
Platform.Settings.applicationWindowIcon \|\|
aboutItem.aboutData.componentName

</div>

<div class="line">

<span id="l00224"></span><span class="lineno"> 224</span> }

</div>

<div class="line">

<span id="l00225"></span><span class="lineno"> 225</span> }

</div>

<div class="line">

<span id="l00226"></span><span class="lineno"> 226</span>
KF.FormSeparator {

</div>

<div class="line">

<span id="l00227"></span><span class="lineno"> 227</span> visible:
copyrightEntry.subtitle.length \> 0

</div>

<div class="line">

<span id="l00228"></span><span class="lineno"> 228</span> }

</div>

<div class="line">

<span id="l00229"></span><span class="lineno"> 229</span> KF.FormEntry {

</div>

<div class="line">

<span id="l00230"></span><span class="lineno"> 230</span> id:
copyrightEntry

</div>

<div class="line">

<span id="l00231"></span><span class="lineno"> 231</span> contentItem:
QQC2.Label {

</div>

<div class="line">

<span id="l00232"></span><span class="lineno"> 232</span> text:
qsTr(<span class="stringliteral">"Copyright"</span>)

</div>

<div class="line">

<span id="l00233"></span><span class="lineno"> 233</span> }

</div>

<div class="line">

<span id="l00234"></span><span class="lineno"> 234</span>
<span class="comment">// FIXME</span>

</div>

<div class="line">

<span id="l00235"></span><span class="lineno"> 235</span> subtitle:
aboutItem.aboutData.copyrightStatement

</div>

<div class="line">

<span id="l00236"></span><span class="lineno"> 236</span> visible:
subtitle.length \> 0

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

<span id="l00240"></span><span class="lineno"> 240</span> KF.FormGroup {

</div>

<div class="line">

<span id="l00241"></span><span class="lineno"> 241</span> title:
qsTr(<span class="stringliteral">"License"</span>)

</div>

<div class="line">

<span id="l00242"></span><span class="lineno"> 242</span> visible:
repLicenses.count \> 0

</div>

<div class="line">

<span id="l00243"></span><span class="lineno"> 243</span> Repeater {

</div>

<div class="line">

<span id="l00244"></span><span class="lineno"> 244</span> id:
repLicenses

</div>

<div class="line">

<span id="l00245"></span><span class="lineno"> 245</span> model:
aboutItem.aboutData.licenses

</div>

<div class="line">

<span id="l00246"></span><span class="lineno"> 246</span> delegate:
KF.FormAction {

</div>

<div class="line">

<span id="l00247"></span><span class="lineno"> 247</span> id:
licenseLinkButton

</div>

<div class="line">

<span id="l00248"></span><span class="lineno"> 248</span> required
<span class="keyword">property</span> var modelData

</div>

<div class="line">

<span id="l00249"></span><span class="lineno"> 249</span> action:
KC.Action {

</div>

<div class="line">

<span id="l00250"></span><span class="lineno"> 250</span> text:
licenseLinkButton.modelData.name

</div>

<div class="line">

<span id="l00251"></span><span class="lineno"> 251</span> onTriggered: {

</div>

<div class="line">

<span id="l00252"></span><span class="lineno"> 252</span>
<span class="comment">// License texts are hard-wrapped at ~76 columns.
Join each line with the</span>

</div>

<div class="line">

<span id="l00253"></span><span class="lineno"> 253</span>
<span class="comment">// next one so paragraphs wrap to the sheet's
width, but keep empty lines</span>

</div>

<div class="line">

<span id="l00254"></span><span class="lineno"> 254</span>
<span class="comment">// and lines starting with whitespace (headings,
list items) on their own.</span>

</div>

<div class="line">

<span id="l00255"></span><span class="lineno"> 255</span>
licenseSheet.text =
licenseLinkButton.modelData.text.replace(/(\[^\r\n\])\r?\n(?!\s)/g,
<span class="stringliteral">"\$1 "</span>)

</div>

<div class="line">

<span id="l00256"></span><span class="lineno"> 256</span>
licenseSheet.title = licenseLinkButton.modelData.name

</div>

<div class="line">

<span id="l00257"></span><span class="lineno"> 257</span>
licenseSheet.open()

</div>

<div class="line">

<span id="l00258"></span><span class="lineno"> 258</span> }

</div>

<div class="line">

<span id="l00259"></span><span class="lineno"> 259</span> }

</div>

<div class="line">

<span id="l00260"></span><span class="lineno"> 260</span> }

</div>

<div class="line">

<span id="l00261"></span><span class="lineno"> 261</span> }

</div>

<div class="line">

<span id="l00262"></span><span class="lineno"> 262</span> }

</div>

<div class="line">

<span id="l00263"></span><span class="lineno"> 263</span>

</div>

<div class="line">

<span id="l00264"></span><span class="lineno"> 264</span> KF.FormGroup {

</div>

<div class="line">

<span id="l00265"></span><span class="lineno"> 265</span> id: linksGroup

</div>

<div class="line">

<span id="l00266"></span><span class="lineno"> 266</span>

</div>

<div class="line">

<span id="l00267"></span><span class="lineno"> 267</span> readonly
<span class="keyword">property</span>
<span class="keywordtype">bool</span> hasHomepage:
aboutItem.aboutData.homepage.toString().length \> 0

</div>

<div class="line">

<span id="l00268"></span><span class="lineno"> 268</span> readonly
<span class="keyword">property</span>
<span class="keywordtype">bool</span> hasDonate:
aboutItem.donateUrl.toString().length \> 0

</div>

<div class="line">

<span id="l00269"></span><span class="lineno"> 269</span> readonly
<span class="keyword">property</span>
<span class="keywordtype">bool</span> hasGetInvolved:
aboutItem.getInvolvedUrl.toString().length \> 0

</div>

<div class="line">

<span id="l00270"></span><span class="lineno"> 270</span> readonly
<span class="keyword">property</span>
<span class="keywordtype">string</span> bugUrl: {

</div>

<div class="line">

<span id="l00271"></span><span class="lineno"> 271</span>
<span class="keyword">const</span> bugAddress =
aboutItem.aboutData.bugAddress ?? <span class="stringliteral">""</span>;

</div>

<div class="line">

<span id="l00272"></span><span class="lineno"> 272</span>
<span class="keywordflow">if</span> (bugAddress !==
<span class="stringliteral">"submit@bugs.kde.org"</span>) {

</div>

<div class="line">

<span id="l00273"></span><span class="lineno"> 273</span>
<span class="comment">// A plain email address can only be opened with a
mailto: scheme.</span>

</div>

<div class="line">

<span id="l00274"></span><span class="lineno"> 274</span>
<span class="keywordflow">if</span>
(bugAddress.includes(<span class="stringliteral">"@"</span>) &&
!bugAddress.includes(<span class="stringliteral">":"</span>)) {

</div>

<div class="line">

<span id="l00275"></span><span class="lineno"> 275</span>
<span class="keywordflow">return</span>
<span class="stringliteral">"mailto:"</span> + bugAddress;

</div>

<div class="line">

<span id="l00276"></span><span class="lineno"> 276</span> }

</div>

<div class="line">

<span id="l00277"></span><span class="lineno"> 277</span>
<span class="keywordflow">return</span> bugAddress;

</div>

<div class="line">

<span id="l00278"></span><span class="lineno"> 278</span> }

</div>

<div class="line">

<span id="l00279"></span><span class="lineno"> 279</span>
<span class="keyword">const</span> elements =
(aboutItem.aboutData.productName ??
<span class="stringliteral">""</span>).split(<span class="charliteral">'/'</span>);

</div>

<div class="line">

<span id="l00280"></span><span class="lineno"> 280</span> let url =
\`https:<span class="comment">//bugs.kde.org/enter_bug.cgi?format=guided&product=\${elements\[0\]}&version=\${aboutItem.aboutData.version}\`;</span>

</div>

<div class="line">

<span id="l00281"></span><span class="lineno"> 281</span>
<span class="keywordflow">if</span> (elements.length === 2) {

</div>

<div class="line">

<span id="l00282"></span><span class="lineno"> 282</span> url +=
<span class="stringliteral">"&component="</span> + elements\[1\];

</div>

<div class="line">

<span id="l00283"></span><span class="lineno"> 283</span> }

</div>

<div class="line">

<span id="l00284"></span><span class="lineno"> 284</span>
<span class="keywordflow">return</span> url;

</div>

<div class="line">

<span id="l00285"></span><span class="lineno"> 285</span> }

</div>

<div class="line">

<span id="l00286"></span><span class="lineno"> 286</span> readonly
<span class="keyword">property</span>
<span class="keywordtype">bool</span> hasBugUrl: bugUrl.length \> 0

</div>

<div class="line">

<span id="l00287"></span><span class="lineno"> 287</span>

</div>

<div class="line">

<span id="l00288"></span><span class="lineno"> 288</span> visible:
hasHomepage \|\| hasDonate \|\| hasGetInvolved \|\| hasBugUrl

</div>

<div class="line">

<span id="l00289"></span><span class="lineno"> 289</span>

</div>

<div class="line">

<span id="l00290"></span><span class="lineno"> 290</span> KF.FormAction
{

</div>

<div class="line">

<span id="l00291"></span><span class="lineno"> 291</span> action:
KC.Action {

</div>

<div class="line">

<span id="l00292"></span><span class="lineno"> 292</span> icon.name:
<span class="stringliteral">"globe-symbolic"</span>

</div>

<div class="line">

<span id="l00293"></span><span class="lineno"> 293</span> text:
qsTr(<span class="stringliteral">"Homepage"</span>)

</div>

<div class="line">

<span id="l00294"></span><span class="lineno"> 294</span> onTriggered: {

</div>

<div class="line">

<span id="l00295"></span><span class="lineno"> 295</span>
Qt.openUrlExternally(aboutItem.aboutData.homepage)

</div>

<div class="line">

<span id="l00296"></span><span class="lineno"> 296</span> }

</div>

<div class="line">

<span id="l00297"></span><span class="lineno"> 297</span> }

</div>

<div class="line">

<span id="l00298"></span><span class="lineno"> 298</span>
triggerIcon.name:
<span class="stringliteral">"open-link-symbolic"</span>

</div>

<div class="line">

<span id="l00299"></span><span class="lineno"> 299</span> visible:
linksGroup.hasHomepage

</div>

<div class="line">

<span id="l00300"></span><span class="lineno"> 300</span> }

</div>

<div class="line">

<span id="l00301"></span><span class="lineno"> 301</span>
KF.FormSeparator {

</div>

<div class="line">

<span id="l00302"></span><span class="lineno"> 302</span> visible:
linksGroup.hasHomepage && (linksGroup.hasDonate \|\|
linksGroup.hasGetInvolved \|\| linksGroup.hasBugUrl)

</div>

<div class="line">

<span id="l00303"></span><span class="lineno"> 303</span> }

</div>

<div class="line">

<span id="l00304"></span><span class="lineno"> 304</span> KF.FormAction
{

</div>

<div class="line">

<span id="l00305"></span><span class="lineno"> 305</span> action:
KC.Action {

</div>

<div class="line">

<span id="l00306"></span><span class="lineno"> 306</span> icon.name:
<span class="stringliteral">"donate-symbolic"</span>

</div>

<div class="line">

<span id="l00307"></span><span class="lineno"> 307</span> text:
qsTr(<span class="stringliteral">"Donate"</span>)

</div>

<div class="line">

<span id="l00308"></span><span class="lineno"> 308</span> onTriggered: {

</div>

<div class="line">

<span id="l00309"></span><span class="lineno"> 309</span>
Qt.openUrlExternally(aboutItem.donateUrl +
<span class="stringliteral">"?app="</span> +
aboutItem.aboutData.componentName)

</div>

<div class="line">

<span id="l00310"></span><span class="lineno"> 310</span> }

</div>

<div class="line">

<span id="l00311"></span><span class="lineno"> 311</span> }

</div>

<div class="line">

<span id="l00312"></span><span class="lineno"> 312</span>
triggerIcon.name:
<span class="stringliteral">"open-link-symbolic"</span>

</div>

<div class="line">

<span id="l00313"></span><span class="lineno"> 313</span> visible:
linksGroup.hasDonate

</div>

<div class="line">

<span id="l00314"></span><span class="lineno"> 314</span> }

</div>

<div class="line">

<span id="l00315"></span><span class="lineno"> 315</span>
KF.FormSeparator {

</div>

<div class="line">

<span id="l00316"></span><span class="lineno"> 316</span> visible:
linksGroup.hasDonate && (linksGroup.hasGetInvolved \|\|
linksGroup.hasBugUrl)

</div>

<div class="line">

<span id="l00317"></span><span class="lineno"> 317</span> }

</div>

<div class="line">

<span id="l00318"></span><span class="lineno"> 318</span> KF.FormAction
{

</div>

<div class="line">

<span id="l00319"></span><span class="lineno"> 319</span> action:
KC.Action {

</div>

<div class="line">

<span id="l00320"></span><span class="lineno"> 320</span> icon.name:
<span class="stringliteral">"applications-development-symbolic"</span>

</div>

<div class="line">

<span id="l00321"></span><span class="lineno"> 321</span> text:
qsTr(<span class="stringliteral">"Get Involved"</span>)

</div>

<div class="line">

<span id="l00322"></span><span class="lineno"> 322</span> onTriggered: {

</div>

<div class="line">

<span id="l00323"></span><span class="lineno"> 323</span>
Qt.openUrlExternally(aboutItem.getInvolvedUrl)

</div>

<div class="line">

<span id="l00324"></span><span class="lineno"> 324</span> }

</div>

<div class="line">

<span id="l00325"></span><span class="lineno"> 325</span> }

</div>

<div class="line">

<span id="l00326"></span><span class="lineno"> 326</span>
triggerIcon.name:
<span class="stringliteral">"open-link-symbolic"</span>

</div>

<div class="line">

<span id="l00327"></span><span class="lineno"> 327</span> visible:
linksGroup.hasGetInvolved

</div>

<div class="line">

<span id="l00328"></span><span class="lineno"> 328</span> }

</div>

<div class="line">

<span id="l00329"></span><span class="lineno"> 329</span>
KF.FormSeparator {

</div>

<div class="line">

<span id="l00330"></span><span class="lineno"> 330</span> visible:
linksGroup.hasGetInvolved && linksGroup.hasBugUrl

</div>

<div class="line">

<span id="l00331"></span><span class="lineno"> 331</span> }

</div>

<div class="line">

<span id="l00332"></span><span class="lineno"> 332</span> KF.FormAction
{

</div>

<div class="line">

<span id="l00333"></span><span class="lineno"> 333</span> action:
KC.Action {

</div>

<div class="line">

<span id="l00334"></span><span class="lineno"> 334</span> icon.name:
<span class="stringliteral">"tools-report-bug-symbolic"</span>

</div>

<div class="line">

<span id="l00335"></span><span class="lineno"> 335</span> text:
qsTr(<span class="stringliteral">"Report a bug"</span>)

</div>

<div class="line">

<span id="l00336"></span><span class="lineno"> 336</span> onTriggered: {

</div>

<div class="line">

<span id="l00337"></span><span class="lineno"> 337</span>
Qt.openUrlExternally(linksGroup.bugUrl)

</div>

<div class="line">

<span id="l00338"></span><span class="lineno"> 338</span> }

</div>

<div class="line">

<span id="l00339"></span><span class="lineno"> 339</span> }

</div>

<div class="line">

<span id="l00340"></span><span class="lineno"> 340</span>
triggerIcon.name:
<span class="stringliteral">"open-link-symbolic"</span>

</div>

<div class="line">

<span id="l00341"></span><span class="lineno"> 341</span> visible:
linksGroup.hasBugUrl

</div>

<div class="line">

<span id="l00342"></span><span class="lineno"> 342</span> }

</div>

<div class="line">

<span id="l00343"></span><span class="lineno"> 343</span> }

</div>

<div class="line">

<span id="l00344"></span><span class="lineno"> 344</span>

</div>

<div class="line">

<span id="l00345"></span><span class="lineno"> 345</span> KF.FormGroup {

</div>

<div class="line">

<span id="l00346"></span><span class="lineno"> 346</span> title:
qsTr(<span class="stringliteral">"Libraries in use"</span>)

</div>

<div class="line">

<span id="l00347"></span><span class="lineno"> 347</span> visible:
aboutItem.showLibraries

</div>

<div class="line">

<span id="l00348"></span><span class="lineno"> 348</span> Repeater {

</div>

<div class="line">

<span id="l00349"></span><span class="lineno"> 349</span> model:
aboutItem.showLibraries ? Platform.Settings.information : null

</div>

<div class="line">

<span id="l00350"></span><span class="lineno"> 350</span> delegate:
KF.FormEntry {

</div>

<div class="line">

<span id="l00351"></span><span class="lineno"> 351</span> id: delegate

</div>

<div class="line">

<span id="l00352"></span><span class="lineno"> 352</span> required
<span class="keyword">property</span>
<span class="keywordtype">string</span> modelData

</div>

<div class="line">

<span id="l00353"></span><span class="lineno"> 353</span> contentItem:
QQC2.Label {

</div>

<div class="line">

<span id="l00354"></span><span class="lineno"> 354</span> wrapMode:
Text.WordWrap

</div>

<div class="line">

<span id="l00355"></span><span class="lineno"> 355</span> id: libraries

</div>

<div class="line">

<span id="l00356"></span><span class="lineno"> 356</span> text:
delegate.modelData

</div>

<div class="line">

<span id="l00357"></span><span class="lineno"> 357</span> }

</div>

<div class="line">

<span id="l00358"></span><span class="lineno"> 358</span> }

</div>

<div class="line">

<span id="l00359"></span><span class="lineno"> 359</span> }

</div>

<div class="line">

<span id="l00360"></span><span class="lineno"> 360</span> }

</div>

<div class="line">

<span id="l00361"></span><span class="lineno"> 361</span>

</div>

<div class="line">

<span id="l00362"></span><span class="lineno"> 362</span> QQC2.CheckBox
{

</div>

<div class="line">

<span id="l00363"></span><span class="lineno"> 363</span> id:
remoteAvatars

</div>

<div class="line">

<span id="l00364"></span><span class="lineno"> 364</span> visible:
aboutItem.\_\_hasAvatars

</div>

<div class="line">

<span id="l00365"></span><span class="lineno"> 365</span> checked:
aboutItem.loadAvatars

</div>

<div class="line">

<span id="l00366"></span><span class="lineno"> 366</span> onToggled:
aboutItem.loadAvatars = checked

</div>

<div class="line">

<span id="l00367"></span><span class="lineno"> 367</span> text:
qsTr(<span class="stringliteral">"Show author photos"</span>)

</div>

<div class="line">

<span id="l00368"></span><span class="lineno"> 368</span> }

</div>

<div class="line">

<span id="l00369"></span><span class="lineno"> 369</span> KF.FormGroup {

</div>

<div class="line">

<span id="l00370"></span><span class="lineno"> 370</span> title:
qsTr(<span class="stringliteral">"Authors"</span>)

</div>

<div class="line">

<span id="l00371"></span><span class="lineno"> 371</span> visible:
repAuthors.count \> 0

</div>

<div class="line">

<span id="l00372"></span><span class="lineno"> 372</span> Repeater {

</div>

<div class="line">

<span id="l00373"></span><span class="lineno"> 373</span> id: repAuthors

</div>

<div class="line">

<span id="l00374"></span><span class="lineno"> 374</span> model:
aboutItem.aboutData.authors

</div>

<div class="line">

<span id="l00375"></span><span class="lineno"> 375</span> delegate:
personDelegate

</div>

<div class="line">

<span id="l00376"></span><span class="lineno"> 376</span> }

</div>

<div class="line">

<span id="l00377"></span><span class="lineno"> 377</span> }

</div>

<div class="line">

<span id="l00378"></span><span class="lineno"> 378</span>

</div>

<div class="line">

<span id="l00379"></span><span class="lineno"> 379</span> KF.FormGroup {

</div>

<div class="line">

<span id="l00380"></span><span class="lineno"> 380</span> title:
qsTr(<span class="stringliteral">"Credits"</span>)

</div>

<div class="line">

<span id="l00381"></span><span class="lineno"> 381</span> visible:
repCredits.count \> 0

</div>

<div class="line">

<span id="l00382"></span><span class="lineno"> 382</span> Repeater {

</div>

<div class="line">

<span id="l00383"></span><span class="lineno"> 383</span> id: repCredits

</div>

<div class="line">

<span id="l00384"></span><span class="lineno"> 384</span> model:
aboutItem.aboutData.credits

</div>

<div class="line">

<span id="l00385"></span><span class="lineno"> 385</span> delegate:
personDelegate

</div>

<div class="line">

<span id="l00386"></span><span class="lineno"> 386</span> }

</div>

<div class="line">

<span id="l00387"></span><span class="lineno"> 387</span> }

</div>

<div class="line">

<span id="l00388"></span><span class="lineno"> 388</span>

</div>

<div class="line">

<span id="l00389"></span><span class="lineno"> 389</span> KF.FormGroup {

</div>

<div class="line">

<span id="l00390"></span><span class="lineno"> 390</span> title:
qsTr(<span class="stringliteral">"Translators"</span>)

</div>

<div class="line">

<span id="l00391"></span><span class="lineno"> 391</span> visible:
repTranslators.count \> 0

</div>

<div class="line">

<span id="l00392"></span><span class="lineno"> 392</span> Repeater {

</div>

<div class="line">

<span id="l00393"></span><span class="lineno"> 393</span> id:
repTranslators

</div>

<div class="line">

<span id="l00394"></span><span class="lineno"> 394</span> model:
aboutItem.aboutData.translators

</div>

<div class="line">

<span id="l00395"></span><span class="lineno"> 395</span> delegate:
personDelegate

</div>

<div class="line">

<span id="l00396"></span><span class="lineno"> 396</span> }

</div>

<div class="line">

<span id="l00397"></span><span class="lineno"> 397</span> }

</div>

<div class="line">

<span id="l00398"></span><span class="lineno"> 398</span>

</div>

<div class="line">

<span id="l00399"></span><span class="lineno"> 399</span>
<a href="classOverlaySheet.html" class="code hl_class">OverlaySheet</a>
{

</div>

<div class="line">

<span id="l00400"></span><span class="lineno"> 400</span> id:
licenseSheet

</div>

<div class="line">

<span id="l00401"></span><span class="lineno"> 401</span> width:
Math.min(aboutItem.width - Platform.Units.gridUnit \* 2,
Platform.Units.gridUnit \* 30, bodyLabel.implicitWidth)

</div>

<div class="line">

<span id="l00402"></span><span class="lineno"> 402</span> height:
parent.Window.window.height - Platform.Units.gridUnit \* 8

</div>

<div class="line">

<span id="l00403"></span><span class="lineno"> 403</span>
<span class="keyword">property</span> alias text: bodyLabel.text

</div>

<div class="line">

<span id="l00404"></span><span class="lineno"> 404</span>

</div>

<div class="line">

<span id="l00405"></span><span class="lineno"> 405</span>
<a href="classSelectableLabel.html"
class="code hl_class">SelectableLabel</a> {

</div>

<div class="line">

<span id="l00406"></span><span class="lineno"> 406</span> id: bodyLabel

</div>

<div class="line">

<span id="l00407"></span><span class="lineno"> 407</span> text:
licenseSheet.text

</div>

<div class="line">

<span id="l00408"></span><span class="lineno"> 408</span> wrapMode:
Text.Wrap

</div>

<div class="line">

<span id="l00409"></span><span class="lineno"> 409</span> }

</div>

<div class="line">

<span id="l00410"></span><span class="lineno"> 410</span> }

</div>

<div class="line">

<span id="l00411"></span><span class="lineno"> 411</span> }

</div>

<div class="line">

<span id="l00412"></span><span class="lineno"> 412</span>}

</div>

<div id="aclassAboutItem_html_a1a8201609fe4650d1262082bce7c70fa"
class="ttc">

<div class="ttname">

[AboutItem::showLibraries](classAboutItem.html#a1a8201609fe4650d1262082bce7c70fa)

</div>

<div class="ttdeci">

bool showLibraries

</div>

<div class="ttdoc">

This property defines whether to show "Libraries in use".

</div>

<div class="ttdef">

**Definition** [AboutItem.qml:90](#l00090)

</div>

</div>

<div id="aclassAboutItem_html_a260d2005ec82792b2af06da5a3317e9e"
class="ttc">

<div class="ttname">

[AboutItem::donateUrl](classAboutItem.html#a260d2005ec82792b2af06da5a3317e9e)

</div>

<div class="ttdeci">

url donateUrl

</div>

<div class="ttdoc">

This property holds a link to a "Donate" page.

</div>

<div class="ttdef">

**Definition** [AboutItem.qml:80](#l00080)

</div>

</div>

<div id="aclassAboutItem_html_a2e455ffb7b5719a890afb4ae0e71977f"
class="ttc">

<div class="ttname">

[AboutItem::aboutData](classAboutItem.html#a2e455ffb7b5719a890afb4ae0e71977f)

</div>

<div class="ttdeci">

var aboutData

</div>

<div class="ttdoc">

This property holds an object with the same shape as KAboutData.

</div>

<div class="ttdef">

**Definition** [AboutItem.qml:68](#l00068)

</div>

</div>

<div id="aclassAboutItem_html_ac459e06d4272dc81c1d56f6e364c6fd1"
class="ttc">

<div class="ttname">

[AboutItem::wideMode](classAboutItem.html#ac459e06d4272dc81c1d56f6e364c6fd1)

</div>

<div class="ttdeci">

bool wideMode

</div>

<div class="ttdef">

**Definition** [AboutItem.qml:95](#l00095)

</div>

</div>

<div id="aclassOverlaySheet_html" class="ttc">

<div class="ttname">

[OverlaySheet](classOverlaySheet.html)

</div>

<div class="ttdoc">

An overlay sheet that covers the current Page content.

</div>

<div class="ttdef">

**Definition**
[controls/OverlaySheet.qml:8](controls_2OverlaySheet_8qml_source.html#l00008)

</div>

</div>

<div id="aclassSelectableLabel_html" class="ttc">

<div class="ttname">

[SelectableLabel](classSelectableLabel.html)

</div>

<div class="ttdoc">

This is a label which supports text selection.

</div>

<div class="ttdef">

**Definition**
[SelectableLabel.qml:31](SelectableLabel_8qml_source.html#l00031)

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
