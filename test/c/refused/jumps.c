/* { dg-do compile } */
/* { dg-options "-std=gnu23 -w" } */
/* c-constraints-1224: labels, break and continue where no statement they belong to stands (C23 6.8.2, 6.8.5, 6.8.7). */
/* (gcc 15.2's errors, a line each; the lines without one it takes) */
void a1(void) { case 1: ; } /* { dg-error "case label not within a switch statement" } */
void a2(void) { default: ; } /* { dg-error ".default. label not within a switch statement" } */
void a3(int n) { switch (n) { default: n++; default: ; } } /* { dg-error "multiple default labels in one switch" } */
void a4(int n) { switch (n) { default: switch (n) { default: ; } case 1: ; } }
void a5(int n) { switch (n) for (;;) { case 1: break; default: continue; } }
void a6(int n) { switch (n) { case 0: if (n) { case 1: n++; } else { case 2: n--; } } }
void b1(void) { break; } /* { dg-error "break statement not within loop or switch" } */
void b2(int n) { if (n) break; } /* { dg-error "break statement not within loop or switch" } */
void b3(void) { continue; } /* { dg-error "continue statement not within a loop" } */
void b4(int n) { switch (n) { case 1: continue; } } /* { dg-error "continue statement not within a loop" } */
void b5(int n) { while (({ break; 1; })) ; } /* { dg-error "break statement not within loop or switch" } */
void b6(int n) { while (n) { for (;; ({ break; })) ; } }
void b7(int n) { while (n) ({ if (n) break; else continue; }); }
void b8(int n) { do { if (n) continue; break; } while (({ n; })); }
void b9(int n) { while (n) { void g(void) { break; } } } /* { dg-error "break statement not within loop or switch" } */
void c1(int n) { switch (n) { int a[n]; case 1: ; } } /* { dg-error "switch jumps into scope of identifier with variably modified type" } */
void c2(int n) { switch (n) { case 1: ; int a[n]; case 2: ; } } /* { dg-error "switch jumps into scope of identifier with variably modified type" } */
void c3(int n) { switch (n) { case 1: { int a[n]; a[0] = 1; } break; case 2: ; } }
void c4(int n) { int a[n]; switch (n) { case 1: ; default: ; } }
void c5(int n) { switch (n) { case 1: ; int a[2]; a[0] = 1; case 2: ; } }
void d1(void) { void *p = &&nope; } /* { dg-error "label .nope. used but not defined" } */
void d2(int n) { static void *t[] = {&&a, &&b}; goto *t[n]; a: return; b: ; }
void d3(int n) { void *t = &&a; goto *t; { int v[n]; a: ; } }
void e1(void) { int i; for (i = 0; i < 3; ({ break; })) ; } /* { dg-error "break statement not within loop or switch" } */
void e2(void) { int i; for (i = 0; i < 3; ({ continue; })) ; } /* { dg-error "continue statement not within a loop" } */
void e3(int n) { while (({ continue; n; })) ; } /* { dg-error "continue statement not within a loop" } */
void e4(int n) { do ; while (({ continue; n; })); } /* { dg-error "continue statement not within a loop" } */
void e5(int n) { do ; while (({ break; n; })); } /* { dg-error "break statement not within loop or switch" } */
void e6(int n) { switch (({ break; n; })) { case 1: ; } } /* { dg-error "break statement not within loop or switch" } */
void e7(int n) { switch (({ continue; n; })) { case 1: ; } } /* { dg-error "continue statement not within a loop" } */
void e8(int n) { switch (n) { case 1: while (({ continue; n; })) ; } } /* { dg-error "continue statement not within a loop" } */
int e9(int n) { ({ break; }); return 1; } /* { dg-error "break statement not within loop or switch" } */
void f1(int n) { while (n) switch (({ if (n > 1) continue; else break; n; })) { case 1: ; } }
void f2(int n) { switch (n) { case 1: while (({ break; n; })) ; } while (n) { do ; while (({ break; n; })); for (;; ({ continue; })) ; } }
