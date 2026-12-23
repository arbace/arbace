/* object-assert-plain.c's harness: c2r's object calls plain once (K3-D4 (a)); gcc's at -O1 folds the constant and never calls
   it, so the harness prints only plaincall's answer, which is the same either way. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int plaincall(void);
void plain(void) {}
int main(void) { printf("%d\n", plaincall()); return 0; }
