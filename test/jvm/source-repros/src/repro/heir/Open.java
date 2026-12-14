package repro.heir;

// HiddenMemberThroughHeirControl's public class with a member class
public class Open {
    public static class Member {
        public String toString() {
            return "member";
        }
    }
}
