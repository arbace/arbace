package repro;

import repro.heir.Open;

// the control of HiddenMemberThroughHeir: a member class of another package's public class
public class HiddenMemberThroughHeirControl {
    public static void main(String[] args) {
        Open.Member m = new Open.Member();
        System.out.println(m);
    }
}
