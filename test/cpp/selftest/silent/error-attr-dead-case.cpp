// a32a3ed's second look at 4ed9bd0550 (e/l03, l05 and their kin): a part no execution reaches from its branch, which a goto or a case
// enters by its label -- the call of a function with GNU's error attribute there reached. g++ 15.2 and clang++ 23 refuse it; taken at
// 4ed9bd0550, which judged the part dead by its condition alone. A part holding a label is live (contains-label?).
extern "C" int er(int) __attribute__((error("er must not be called")));
extern "C" int er(int) { return 1; }
int nn = 3;
int main() {
  switch (nn) { if (nullptr) { case 3: er(1); } }
  return 0;
}
