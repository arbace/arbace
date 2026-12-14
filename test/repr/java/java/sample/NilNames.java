package sample;

import java.io.StringReader;
import java.util.function.IntUnaryOperator;

// Java names the reader reads as a literal, nil (true and false are Java's literals too): Ghidra's
// SleighProgramCompiler (a pattern binding and locals named nil; G4, 2026-12-06). Locals,
// parameters and pattern bindings named nil are renamed by the converter (nil_, or more
// underscores when the compilation unit has a variable so named); the API's names (a field, a
// method, a record component, an enum constant) are written qualified by their class, R/nil.
public class NilNames {
  record R(int nil) {
    R {
      if (nil < 0) {
        nil = -nil;
      }
    }
  }

  enum E { nil, one }

  int nil = 7;

  static int nil() {
    return 40;
  }

  int field() {
    return nil + this.nil + nil();
  }

  static int param(int nil) {
    int nil_ = 2;
    return nil * 10 + nil_;
  }

  static int lambda() {
    IntUnaryOperator f = nil -> nil + 1;
    return f.applyAsInt(4);
  }

  static int pattern(Object o) {
    if (o instanceof String nil) {
      return nil.length();
    }
    return -1;
  }

  static int record(Object o) {
    if (o instanceof R(int nil)) {
      return nil;
    }
    return 0;
  }

  static int sw(E e) {
    switch (e) {
      case nil:
        return 1;
      default:
        return 2;
    }
  }

  static int blocks() {
    int r = 0;
    for (int nil : new int[] {1, 2, 3}) {
      r += nil;
    }
    try (StringReader nil = new StringReader("x")) {
      r += nil.read();
    } catch (Exception nil) {
      r = -1;
    }
    nil:
    for (int i = 1; i < 3; i++) {
      for (int j = 0; j < 3; j++) {
        if (j == 2) {
          r += i;
          break nil;
        }
      }
    }
    return r;
  }

  public static void main(String[] args) {
    System.out.println(new NilNames().field());
    System.out.println(param(3));
    System.out.println(lambda());
    System.out.println(pattern("four"));
    System.out.println(pattern(4));
    System.out.println(record(new R(-5)));
    System.out.println(new R(6).nil());
    System.out.println(sw(E.nil) + " " + sw(E.one) + " " + E.nil);
    System.out.println(blocks());
  }
}
