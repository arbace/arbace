package rv;

// review-1206 (af856379e): a record component named nil with an explicit (not compact) canonical constructor.
// JLS 8.10.4: the canonical constructor's parameters must have the components' names; repr/java renames the
// parameter nil_, so the printed Java does not compile ("invalid canonical constructor in record R").
public class Canon {
  record R(int nil) {
    R(int nil) {
      this.nil = nil + 1;
    }
  }

  public static void main(String[] args) {
    System.out.println(new R(3).nil());
  }
}
