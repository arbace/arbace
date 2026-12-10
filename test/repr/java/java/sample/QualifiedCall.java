package sample;

// JB6's frameworks (queue 642, TestNG's GuiceHelper and asserts/Assertion): a static call through a fully
// qualified class name. The method's qualifier is a type name whose own qualifier is a package name (JLS
// 6.5.4.2, 6.5.5.2: TreeInfo.symbol's kind PCK), which the read without javac declined (:names/hoist: no
// symbol, asking whether evaluating `sample` or `java.util` can complete abruptly). The control: the same
// calls through the simple names.
class QualifiedCall {
  static boolean ok(boolean b) { return b; }
  int n;
  void own() { sample.QualifiedCall.ok(true); }
  Object platform(Object o) { return java.util.Objects.requireNonNull(o); }
  int increment() { sample.QualifiedCall.ok(true); return n++; }
  void control() { QualifiedCall.ok(true); ok(false); }
}
