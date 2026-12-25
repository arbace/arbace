/* ci-run verdict: exit 0 (gcc 15.2's). A bit-field after a member of variable size: gcc lays it at the next unit after the
   member; ci's checker gave it the offset an empty member would leave, over the array, and the program answered wrong with
   no message (c-vla-bits-1225). Refused by name (class vla). */
int main(int argc, char **argv) {
  int n = argc + 2;
  struct S { int a[n]; int b:3; unsigned e:5; } s;
  s.a[0] = -1; s.a[1] = -1; s.a[2] = -1;
  s.b = 1; s.e = 2;
  return !(s.a[0] == -1 && s.a[2] == -1 && s.b == 1 && s.e == 2 && sizeof s == 16);
}
