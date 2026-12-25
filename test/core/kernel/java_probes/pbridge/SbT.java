package pbridge;

public class SbT {
  public static void main(String[] a) {
    StringBuilder b = new StringBuilder("hello");
    System.out.println(b.length() + " " + b.charAt(1) + " " + b.substring(2) + " " + b.substring(1, 3));
    b.setLength(3); b.setCharAt(0, 'J'); b.append('x').append("yz");
    System.out.println(b + " " + b.codePointAt(0) + " " + b.capacity() + " " + b.subSequence(0, 2) + " " + b.compareTo(new StringBuilder("a")));
    b.trimToSize(); b.ensureCapacity(99); char[] c = new char[2]; b.getChars(0, 2, c, 0);
    System.out.println(new String(c) + b.offsetByCodePoints(0, 1) + b.codePointCount(0, 2) + b.codePointBefore(1));
    java.util.function.ToIntFunction<StringBuilder> f = StringBuilder::length;
    System.out.println(f.applyAsInt(b));
  }
}
