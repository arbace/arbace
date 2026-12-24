package p738;

import java.util.ArrayList;
import java.util.function.Supplier;

// super.m() of a method the superclass takes from its interfaces: the most specific default (JLS 9.4.1.3, 15.12.3; JVMS
// 5.4.3.3), not the first interface's that has one, and a method of a class of the world before any default.
public class SuperDefault {
    interface U { default String u() { return "U"; } default String w(int n) { return "U" + n; } }
    interface V extends U { default String u() { return "V+" + U.super.u(); } }
    interface W extends U { }
    interface X extends W, V { }
    interface Y extends X { default String w(int n) { return "Y" + X.super.w(n) + X.super.u(); } }
    interface A { String u(); }
    interface S { default int size() { return -1; } default String own() { return "own" + size(); } }

    static class First implements W, V { }
    static class SubFirst extends First { public String u() { return super.u() + "!"; } }
    static class Base implements U { }
    static class Mid extends Base implements V { }
    static class SubMid extends Mid { public String u() { return super.u() + "!"; } public String w(int n) { return super.w(n) + "!"; } }
    static class Again extends First implements U { }
    static class SubAgain extends Again { public String u() { return super.u() + "!"; } Supplier<String> ref() { return super::u; } }
    static class Deep extends Mid implements Y { }
    static class SubDeep extends Deep { public String w(int n) { return super.w(n) + "!"; } public String u() { return super.u() + "!"; } }
    static abstract class Abs implements A, V { public String u() { return V.super.u() + "?"; } }
    static class SubAbs extends Abs { public String u() { return super.u() + "!"; } }
    static class Less implements U, V { }
    static class SubLess extends Less { public String u() { return super.u() + "!"; } String mid() { return super.w(4) + this.u(); } }
    static class Li extends ArrayList<String> implements S { }
    static class SubLi extends Li { public int size() { return super.size() + 10; } public String own() { return super.own() + "!"; } int plain() { return super.size(); } }

    public static void main(String[] args) {
        System.out.println(new First().u() + " " + new SubFirst().u());
        System.out.println(new Mid().u() + " " + new SubMid().u() + " " + new SubMid().w(1));
        System.out.println(new Again().u() + " " + new SubAgain().u() + " " + new SubAgain().ref().get());
        System.out.println(new Deep().w(2) + " " + new SubDeep().w(3) + " " + new SubDeep().u());
        System.out.println(new SubAbs().u());
        SubLi l = new SubLi();
        l.add("a");
        System.out.println(new Li().size() + " " + l.size() + " " + l.plain() + " " + l.own() + " " + new Li().own());
        System.out.println(new Less().u() + " " + new SubLess().u() + " " + new SubLess().mid());
        System.out.println(new SubFirst() { public String u() { return super.u() + "anon"; } }.u());
    }
}
