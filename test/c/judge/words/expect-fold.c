/* __builtin_expect of a first operand whose fold ci does not know, with an effect in the second, which gcc drops where it folds the first
   (c2r-hosted-noted-1226): refused by name. Arbace's own, EPL-1.0. */
int x = 5;
int main(void) { int a = 0; return __builtin_expect(x % 1, a++) + a; }
