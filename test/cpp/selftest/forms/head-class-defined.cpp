// std: gnu++17
// after-tag 259: a class or an enumeration defined in the init-statement of a for, an if or a switch is printed (the print had dropped the
// group and did not compile)
int main() {
  int r = 0;
  for (struct Q { int a; } q {}; q.a < 1; q.a++) r += q.a;
  if (struct P { int b; } p = {2}; p.b == 2) r += 0;
  switch (enum E { e0, e1 } e = e1; e) { case e1: break; default: r = 1; }
  for (struct R { int c; } x = {0}, y = {1}; x.c < y.c; x.c++) r += 0;
  return r;
}
