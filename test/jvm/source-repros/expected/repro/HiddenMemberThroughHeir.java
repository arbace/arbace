package repro;

import repro.heir.Heir;

public class HiddenMemberThroughHeir {
    public static void main(String[] args) {
        Heir.Member m = new Heir.Member();
        System.out.println(m);
    }
}
