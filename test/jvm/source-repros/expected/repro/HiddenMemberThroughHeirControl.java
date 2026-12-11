package repro;

import repro.heir.Open;

public class HiddenMemberThroughHeirControl {
    public static void main(String[] args) {
        Open.Member m = new Open.Member();
        System.out.println(m);
    }
}
