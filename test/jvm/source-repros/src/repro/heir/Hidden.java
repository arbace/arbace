package repro.heir;

// HiddenMemberThroughHeir's package-private class: its member class reached from another package through Heir
class Hidden {
    public static class Member {
        public String toString() {
            return "member";
        }
    }
}
