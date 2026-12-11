package repro;

import repro.heir.Heir;

// the decompiler route's t06391 (patch 0034): a member class of another package's package-private class, named through a
// public class extending it: printed import repro.heir.Hidden; Hidden.Member, which javac refuses
public class HiddenMemberThroughHeir {
    public static void main(String[] args) {
        Heir.Member m = new Heir.Member();
        System.out.println(m);
    }
}
