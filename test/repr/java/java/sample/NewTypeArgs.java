package sample;

import java.util.ArrayList;
import java.util.List;

// JB6's frameworks (queue 642, JUnit's NodeTestTask and opentest4j's MultipleFailuresError): explicit type
// arguments on `new`, written back as ^{:type-args [...]} (java-print-1129), whose types the read without
// javac declined (:names/type-tree). The control: a diamond and a raw creation.
class NewTypeArgs {
  List<String> simple() { return new ArrayList<String>(); }
  Object nested() { return new java.util.HashMap<String, List<Integer>>(); }
  List<String> diamond() { return new ArrayList<>(); }
  @SuppressWarnings("rawtypes")
  List raw() { return new ArrayList(); }
}
