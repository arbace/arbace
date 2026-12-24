/* ci-run verdict: exit 0. c-constraints-1224: the statement a break or a continue in a statement expression belongs to where it stands in a loop's condition or
   step or in a switch's operand: the enclosing one, as gcc 15.2 has it, not the loop or switch whose operand it is. Without an enclosing
   one it is an error, test/c/refused/jumps.c. Self-checking: the status is the number of the first wrong line, 0 when none is. */
static int bad;
static void is(int line, int i, int wi, int n, int wn) { if (!bad && (i != wi || n != wn)) bad = line; }
#define IS(wi, wn) is(k++, i, wi, n, wn)
#define OUTER n = 0; for (i = 0; i < 3; i++)
int main(void) {
  int n, i, j, k = 1;
  OUTER { for (j = 0; ; ({ if (j > 1) break; j++; })) n++; n += 100; }
  IS(0, 3);
  OUTER { for (j = 0; ; ({ if (j > 1) continue; j++; })) n++; n += 100; }
  IS(3, 9);
  OUTER { while (({ if (n > 3) break; 1; })) n++; n += 100; }
  IS(0, 4);
  OUTER { while (({ if (n > 3) continue; 1; })) n++; n += 100; }
  IS(3, 4);
  OUTER { do n++; while (({ if (n > 3) break; 1; })); n += 100; }
  IS(0, 4);
  OUTER { do n++; while (({ if (n > 3) continue; 1; })); n += 100; }
  IS(3, 6);
  OUTER { switch (({ if (i == 1) break; i; })) { default: n++; } n += 100; }
  IS(1, 101);
  OUTER { switch (({ if (i == 1) continue; i; })) { default: n++; break; } n += 100; }
  IS(3, 202);
  OUTER { for (({ if (i == 1) break; 0; }); n < 5; ) n++; n += 100; }
  IS(1, 105);
  OUTER { for (; ({ if (n > 3) continue; 1; }); ) n++; n += 100; }
  IS(3, 4);
  n = i = 0;
  switch (1) { case 1: while (({ if (n > 3) break; 1; })) n++; n += 100; }
  IS(0, 4);
  return bad;
}
