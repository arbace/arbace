package sample;

import java.lang.reflect.Field;
import java.util.Arrays;

// Record components named nil (NilNames' R beside, review-1206): an explicit, non-compact canonical
// constructor, whose parameters must have the components' names (JLS 8.10.4), so they are not
// renamed nil_ but written R/nil as the components are; and a compact constructor whose anonymous
// class captures the component, its field javac's val$nil.
public class NilCanonical {
  record Canon(int nil, int one) {
    Canon(int nil, int one) {
      this.nil = nil + 1;
      this.one = one;
    }
  }

  record Captured(int nil) {
    static String field;

    Captured {
      Object o = new Object() {
        @Override
        public String toString() {
          return "captured " + nil;
        }
      };
      String[] names =
          Arrays.stream(o.getClass().getDeclaredFields())
              .map(Field::getName)
              .filter(n -> n.startsWith("val$"))
              .sorted()
              .toArray(String[]::new);
      field = o + " " + String.join(",", names);
    }
  }

  public static void main(String[] args) {
    Canon c = new Canon(3, 4);
    System.out.println(c.nil() + " " + c.one());
    new Captured(5);
    System.out.println(Captured.field);
  }
}
