// a32a3ed's second look at 4ed9bd0550 (e/l03, l05 and their kin): a part no execution reaches from its branch, which a goto or a case
// enters by its label -- the call of a function with GNU's error attribute there reached. g++ 15.2 and clang++ 23 refuse it. A control: refused
// at 4ed9bd0550 too (a case matched, so nothing was dead), it holds switch-dead-items' rule that an item with a label is live.
extern "C" int er(int) __attribute__((error("er must not be called")));
extern "C" int er(int) { return 1; }
int nn = 3;
int main() {
  goto L; switch (0) { case 0: break; case 1: L: er(1); }
  return 0;
}
