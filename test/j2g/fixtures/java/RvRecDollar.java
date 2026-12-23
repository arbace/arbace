package j2g.fixtures;

/** rv-java-left, row 16: a record whose name has a dollar sign; its toString is getSimpleName's (for a top-level or local class the declared name). */
public class RvRecDollar {
  public static String tLocalDollar() { record D$E(int z) {} return new D$E(5).toString(); }
}
