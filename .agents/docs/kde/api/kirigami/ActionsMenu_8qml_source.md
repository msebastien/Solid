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

ActionsMenu.qml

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
Gonzalez \<aleixpol@kde.org\></span>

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

<span id="l00009"></span><span class="lineno"> 9</span>import
QtQuick.Controls as QQC2

</div>

<div class="line">

<span id="l00010"></span><span class="lineno"> 10</span>import
QtQuick.Templates as T

</div>

<div class="line">

<span id="l00011"></span><span class="lineno"> 11</span>import
org.kde.kirigami.controls as KC

</div>

<div class="line">

<span id="l00012"></span><span class="lineno"> 12</span>

</div>

<div class="line">

<span id="l00013"></span><span class="lineno"> 13</span>QQC2.Menu {

</div>

<div class="line">

<span id="l00014"></span><span class="lineno"> 14</span> id: root

</div>

<div class="line">

<span id="l00015"></span><span class="lineno"> 15</span>

</div>

<div class="line">

<span id="l00016"></span><span class="lineno"> 16</span> property alias
actions: actionsInstantiator.model

</div>

<div class="line">

<span id="l00017"></span><span class="lineno"> 17</span>

</div>

<div class="line">

<span id="l00018"></span><span class="lineno"> 18</span> property
Component submenuComponent

</div>

<div class="line">

<span id="l00019"></span><span class="lineno"> 19</span> property
Component itemDelegate: ActionMenuItem {}

</div>

<div class="line">

<span id="l00020"></span><span class="lineno"> 20</span> property
Component separatorDelegate: QQC2.MenuSeparator {

</div>

<div class="line">

<span id="l00021"></span><span class="lineno"> 21</span> property
T.Action action

</div>

<div class="line">

<span id="l00022"></span><span class="lineno"> 22</span> visible:
(action as KC.Action)?.visible ?? true

</div>

<div class="line">

<span id="l00023"></span><span class="lineno"> 23</span> height: visible
? implicitHeight : 0

</div>

<div class="line">

<span id="l00024"></span><span class="lineno"> 24</span> }

</div>

<div class="line">

<span id="l00025"></span><span class="lineno"> 25</span> property
Component loaderDelegate: Loader {

</div>

<div class="line">

<span id="l00026"></span><span class="lineno"> 26</span> property
T.Action action

</div>

<div class="line">

<span id="l00027"></span><span class="lineno"> 27</span> visible:
(action as KC.Action)?.visible ?? true

</div>

<div class="line">

<span id="l00028"></span><span class="lineno"> 28</span> height: visible
? implicitHeight : 0

</div>

<div class="line">

<span id="l00029"></span><span class="lineno"> 29</span> }

</div>

<div class="line">

<span id="l00030"></span><span class="lineno"> 30</span> property
T.Action parentAction

</div>

<div class="line">

<span id="l00031"></span><span class="lineno"> 31</span> property
T.MenuItem parentItem

</div>

<div class="line">

<span id="l00032"></span><span class="lineno"> 32</span>

</div>

<div class="line">

<span id="l00033"></span><span class="lineno"> 33</span> Instantiator {

</div>

<div class="line">

<span id="l00034"></span><span class="lineno"> 34</span> id:
actionsInstantiator

</div>

<div class="line">

<span id="l00035"></span><span class="lineno"> 35</span>

</div>

<div class="line">

<span id="l00036"></span><span class="lineno"> 36</span> active:
root.visible

</div>

<div class="line">

<span id="l00037"></span><span class="lineno"> 37</span> delegate:
QtObject {

</div>

<div class="line">

<span id="l00038"></span><span class="lineno"> 38</span> required
property T.Action modelData

</div>

<div class="line">

<span id="l00039"></span><span class="lineno"> 39</span>

</div>

<div class="line">

<span id="l00040"></span><span class="lineno"> 40</span> readonly
property T.Action action: modelData

</div>

<div class="line">

<span id="l00041"></span><span class="lineno"> 41</span>

</div>

<div class="line">

<span id="l00042"></span><span class="lineno"> 42</span> property
QtObject item: null

</div>

<div class="line">

<span id="l00043"></span><span class="lineno"> 43</span> property bool
isSubMenu: false

</div>

<div class="line">

<span id="l00044"></span><span class="lineno"> 44</span>

</div>

<div class="line">

<span id="l00045"></span><span class="lineno"> 45</span>
Component.onCompleted: {

</div>

<div class="line">

<span id="l00046"></span><span class="lineno"> 46</span> const
asKirigamiAction = action as KC.Action;

</div>

<div class="line">

<span id="l00047"></span><span class="lineno"> 47</span>
<span class="keywordflow">if</span> (!asKirigamiAction \|\|
asKirigamiAction.children.length === 0) {

</div>

<div class="line">

<span id="l00048"></span><span class="lineno"> 48</span>
<span class="keywordflow">if</span> (asKirigamiAction?.separator) {

</div>

<div class="line">

<span id="l00049"></span><span class="lineno"> 49</span> item =
root.separatorDelegate.createObject(null, { action });

</div>

<div class="line">

<span id="l00050"></span><span class="lineno"> 50</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (asKirigamiAction?.displayComponent)
{

</div>

<div class="line">

<span id="l00051"></span><span class="lineno"> 51</span> item =
root.loaderDelegate.createObject(null, {

</div>

<div class="line">

<span id="l00052"></span><span class="lineno"> 52</span> action,

</div>

<div class="line">

<span id="l00053"></span><span class="lineno"> 53</span>
sourceComponent: asKirigamiAction.displayComponent,

</div>

<div class="line">

<span id="l00054"></span><span class="lineno"> 54</span> });

</div>

<div class="line">

<span id="l00055"></span><span class="lineno"> 55</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00056"></span><span class="lineno"> 56</span> item =
root.itemDelegate.createObject(null, { action });

</div>

<div class="line">

<span id="l00057"></span><span class="lineno"> 57</span> }

</div>

<div class="line">

<span id="l00058"></span><span class="lineno"> 58</span>
root.addItem(item)

</div>

<div class="line">

<span id="l00059"></span><span class="lineno"> 59</span> }
<span class="keywordflow">else</span>
<span class="keywordflow">if</span> (root.submenuComponent) {

</div>

<div class="line">

<span id="l00060"></span><span class="lineno"> 60</span> item =
root.submenuComponent.createObject(null, {

</div>

<div class="line">

<span id="l00061"></span><span class="lineno"> 61</span> parentAction:
asKirigamiAction,

</div>

<div class="line">

<span id="l00062"></span><span class="lineno"> 62</span> icon:
asKirigamiAction.icon,

</div>

<div class="line">

<span id="l00063"></span><span class="lineno"> 63</span> title:
asKirigamiAction.text,

</div>

<div class="line">

<span id="l00064"></span><span class="lineno"> 64</span> actions:
asKirigamiAction.children,

</div>

<div class="line">

<span id="l00065"></span><span class="lineno"> 65</span>
submenuComponent: root.submenuComponent,

</div>

<div class="line">

<span id="l00066"></span><span class="lineno"> 66</span> });

</div>

<div class="line">

<span id="l00067"></span><span class="lineno"> 67</span>

</div>

<div class="line">

<span id="l00068"></span><span class="lineno"> 68</span>
root.insertMenu(root.count, item);

</div>

<div class="line">

<span id="l00069"></span><span class="lineno"> 69</span> item.parentItem
= root.contentData\[root.contentData.length - 1\];

</div>

<div class="line">

<span id="l00070"></span><span class="lineno"> 70</span> isSubMenu =
<span class="keyword">true</span>;

</div>

<div class="line">

<span id="l00071"></span><span class="lineno"> 71</span> }

</div>

<div class="line">

<span id="l00072"></span><span class="lineno"> 72</span> }

</div>

<div class="line">

<span id="l00073"></span><span class="lineno"> 73</span>

</div>

<div class="line">

<span id="l00074"></span><span class="lineno"> 74</span>
Component.onDestruction: {

</div>

<div class="line">

<span id="l00075"></span><span class="lineno"> 75</span>
<span class="keywordflow">if</span> (isSubMenu) {

</div>

<div class="line">

<span id="l00076"></span><span class="lineno"> 76</span>
root.removeMenu(item);

</div>

<div class="line">

<span id="l00077"></span><span class="lineno"> 77</span> }
<span class="keywordflow">else</span> {

</div>

<div class="line">

<span id="l00078"></span><span class="lineno"> 78</span>
root.removeItem(item);

</div>

<div class="line">

<span id="l00079"></span><span class="lineno"> 79</span> }

</div>

<div class="line">

<span id="l00080"></span><span class="lineno"> 80</span> item.destroy();

</div>

<div class="line">

<span id="l00081"></span><span class="lineno"> 81</span> }

</div>

<div class="line">

<span id="l00082"></span><span class="lineno"> 82</span> }

</div>

<div class="line">

<span id="l00083"></span><span class="lineno"> 83</span> }

</div>

<div class="line">

<span id="l00084"></span><span class="lineno"> 84</span>}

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
