/* The control beside g1: an asm goto in a function naming a label no function defines (item 352's own case, data/885p's
   f3 shape): gcc 15.2's "label 'out' used but not defined", ci's too. */
int f(int v) {
  asm goto("" : : "r"(v) : : out);
  return v;
}
int main(void) { return f(0); }
