/* ci-run verdict: exit 0. The cleanup attribute on every way out of a scope (queue 870, after-tag 201: ci never called the handler,
   without a word). gcc 15.2: doc/extend.texi:7216 (the handler gets the variable's address when it goes out of scope; several in
   one scope, the last defined first; its value ignored); c/c-decl.cc:6127 and c/c-typeck.cc:13480 (what follows the declaration
   in its block is a TRY_FINALLY, its finally the call), tree-eh.cc:604 (a goto leaves the region or not by its label, a computed
   goto isn't looked at), gimplify.cc:1863 (a return's value is computed into the result before the handlers), c-typeck.cc:13417
   (a statement expression's value into a temporary, likewise). Each case writes a trace: a handler the letter its variable
   holds; the program prints the traces that differ. gcc 15.2's run is owed to the oracle tier (bin/ci record-ref --corpus
   ci-run --only cleanup-scope.c). */
#include <semaphore.h>
#include <stdio.h>
#include <string.h>

static char tr[256];
static int bad;
static void t (char c) { tr[strlen (tr)] = c; }
static void h (char *p) { t (*p); }
static void hc (const char *p) { t (*p); }
static void hf (int (**p) (int)) { t (*p ? '1' : '0'); }
static void hp (char **p) { t (**p); }
static int hi (int *p) { t ('0' + *p); return *p; }	/* its value is ignored */

static void
want (const char *name, const char *w)
{
  if (strcmp (tr, w) != 0)
    {
      printf ("%s: %s, not %s\n", name, tr, w);
      bad++;
    }
  memset (tr, 0, sizeof tr);
}

#define C(f) __attribute__ ((cleanup (f)))
#define V(n, c) char n C (h) = c

/* the end of the scope: last defined first, the inner scope before, the value at the end, an attribute's other spellings */
static void
fall (void)
{
  V (a, 'a');
  V (b, 'b');
  {
    [[gnu::__cleanup__ (h)]] char c = 'c', d = 'd';
    __attribute__ ((__cleanup__ (h))) char e;
    e = 'e';
    t ('1');
  }
  char g C (h);
  g = 'g';
  b = 'B';
  t ('2');
}

/* return: its value first */
static int ret_i (int n) { int x C (hi) = n; V (a, 'a'); if (n) return x++ * 10 + a; return -1; }
static void set_d (double *p) { *p = 0; t ('d'); }
static double ret_d (void) { double x C (set_d) = 1.5; return x; }
static float ret_f (void) { double x C (set_d) = 2.5; { return x; } }
static void set_l (long double *p) { *p = 0; t ('l'); }
static long double ret_l (void) { long double x C (set_l) = 3.5L; return x; }
struct S { int a[5]; char c; };
static void set_s (struct S *p) { memset (p, 0, sizeof *p); t ('s'); }
static struct S ret_s (void) { struct S x C (set_s) = { { 1, 2, 3, 4, 5 }, 'x' }; return x; }
static void set_p (int **p) { **p = 9; t ('p'); }
static int *ret_p (int *q) { int *x C (set_p) = q; return x; }
static _Complex double ret_c (void) { double x C (set_d) = 4; return x + 2.0i; }
static void ret_v (int n) { V (a, 'a'); if (n) return; t ('n'); }
static void ret_vv (void) { V (a, 'a'); return ret_v (0); }
static __int128 ret_w (void) { double x C (set_d) = 7; return (__int128) x << 70; }
static char r3 (int n) { V (a, 'a'); for (;;) { V (b, 'b'); switch (n) { default: { V (c, 'c'); return a = c; } } } }

/* break and continue: the loop's own variable each time round, the loop's scopes only */
static void
loops (void)
{
  V (o, 'o');
  for (int i = 0; i < 4; i++)
    {
      char c C (h) = '0' + i;
      if (i == 1)
	continue;
      {
	V (d, 'd');
	if (i == 2)
	  break;
      }
      t ('.');
    }
  int n = 2;
  while (n--) { V (w, 'w'); if (n) continue; t (','); }
  do { V (x, 'x'); if (!n) break; n = 0; continue; } while (t (';'), 1);
  t ('|');
}

/* a for's own variable: once, after the loop, a break's too; the condition and step are in its scope */
static void
forinit (void)
{
  for (int i C (hi) = 0, j C (hi) = 7; i < 3; i++)
    {
      V (b, 'b');
      if (i == 2)
	break;
    }
  t ('|');
  for (int i C (hi) = 0; i < 2; i++)
    ;
}

/* a switch: a break leaves the body's scope, a case after the declaration is in it */
static void
sw (int n)
{
  switch (n)
    {
      char s C (h);
    case 1:
      s = 's';
      {
	V (a, 'a');
	break;
      }
    case 2:
      s = 'S';
    case 3:
      { V (b, 'b'); }
      s = 'z';
      break;
    default:
      s = '-';
    }
  t ('|');
}

/* goto: out, inwards stays in, backwards over the declaration and after it */
static void
gotos (int n)
{
  int k = 0;
  V (o, 'o');
again:;
  char a C (h) = 'a' + k;
  k++;
in:;
  V (b, 'b');
  if (k < 3)
    goto again;		/* leaves b's and a's regions, not o's */
  if (k++ < 5)
    goto in;		/* leaves b's alone */
  {
    V (c, 'c');
    {
      V (d, 'd');
      if (n)
	goto same;
      goto out;
    }
  same:
    t ('=');
  }
out:
  t ('.');
}

/* a goto into a scope past the declaration: the handler runs at its end */
static void
into (void)
{
  static char keep = 'k';
  goto mid;
  {
    char *p C (hp);
  mid:
    p = &keep;
    t ('m');
  }
}

/* a statement expression: its value before the handler. A jump out of one, here not taken: ci's eval drops a taken one, with or
   without a cleanup, until queue 680's fix is merged (its stmt-expr-jumps.c) */
static void
stmtexpr (void)
{
  int v = ({ int x C (hi) = 3; x + 1; });
  t ('0' + v);
  struct S s = ({ struct S x C (set_s) = { { 6, 7 }, 'q' }; x; });
  t ('0' + s.a[1]);
  ({ V (a, 'a'); t ('v'); });
}
static int se_ret (int n) { V (a, 'a'); int r = n + ({ V (b, 'b'); if (n) return n + 4; 1; }); return r; }
static void se_goto (int n) { V (a, 'a'); int r = ({ V (b, 'b'); if (n) goto l; 1; }); t ('0' + r); l: t ('l'); }
/* a declaration's own initializer isn't in its region, an earlier one's is */
static int init_ret (int n) { V (a, 'a'), b C (h) = ({ if (n) return 2; 'b'; }); return 1; }

/* a VLA: the handler while the array is there; another variable of its scope; round a loop */
static int vn;
static void set_v (int (*p)[]) { t ('0' + (*p)[vn - 1]); }
static void
vla (int n)
{
  for (int i = 0; i < 2; i++)
    {
      vn = n + i;
      int a[vn] C (set_v);
      V (b, 'b');
      int c[vn];
      a[vn - 1] = c[vn - 1] = i + 4;
      if (i)
	continue;
      t ('.');
    }
}

/* none: a static variable's and a parameter's attribute (ignored), a computed goto out; the last of two handlers wins */
static void th (char *p) { t ('T'); }
static void
none (char par C (th))
{
  static char s C (th) = 's';
  static void *const l[] = { &&out };
  {
    V (a, 'a');
    char two __attribute__ ((cleanup (th), cleanup (h))) = '2';
    t (s);
  }
  {
    V (c, 'c');
    goto *l[0];
  }
out:
  t ('.');
}

/* a handler that is a nested function, one whose name a local hides later, one with handlers of its own */
static void hh (char *p) { V (i, 'i'); t (*p); }
static void
handlers (void)
{
  int up = 0;
  auto void nest (char *p) { up++; t (*p); }
  {
    char a C (nest) = 'a', b C (hh) = 'b';
    int hh = 1;
    up = hh;
  }
  t ('0' + up);
}

/* a handler only the attribute names, of the library; a label before the declaration; a constexpr; a nested function's own */
static void
more (void)
{
  sem_t sem C (sem_destroy);
  sem_init (&sem, 0, 1);
  int k = 0;
  V (a, 'a');
  auto char in (void) { V (n, 'n'); for (;;) { V (m, 'm'); return m; } }
l:
  V (b, 'b');
  constexpr char c C (hc) = 'c';
  if (!k++)
    goto l;
  t (in ());
  auto int (*fp) (int) C (hf) = 0;
}

/* the region of a switch in a loop, a goto out of both, an if without braces, an else */
static void
mixed (int n)
{
  V (o, 'o');
  for (;;)
    {
      V (l, 'l');
      switch (n)
	{
	case 0: { V (c, 'c'); n = 2; continue; }
	case 1: { V (d, 'd'); goto done; }
	default: { V (e, 'e'); n--; break; }
	}
      if (n) { V (i, 'i'); } else { V (j, 'j'); }
    }
done:
  t ('.');
}

#define OK(c) do { if (!(c)) { printf ("line %d: %s\n", __LINE__, #c); bad++; } } while (0)

int
main (void)
{
  int q = 5;
  fall ();
  want ("fall", "1edc2gBa");
  OK (ret_i (2) == 117);	/* 2 * 10 + 'a'; then the handlers see 3 */
  want ("ret_i", "a3");
  OK (ret_i (0) == -1);
  want ("ret_i 0", "a0");
  OK (ret_d () == 1.5 && ret_f () == 2.5f && ret_l () == 3.5L && (long) (ret_w () >> 70) == 7);
  want ("ret_d, f, l, w", "ddld");
  struct S s = ret_s ();
  OK (s.a[0] == 1 && s.a[4] == 5 && s.c == 'x');
  want ("ret_s", "s");
  OK (*ret_p (&q) == 9);	/* the pointer before, what it points at after */
  want ("ret_p", "p");
  _Complex double z = ret_c ();
  OK (__real__ z == 4 && __imag__ z == 2);
  want ("ret_c", "d");
  ret_v (1);
  ret_vv ();
  want ("ret_v", "anaa");
  OK (r3 (0) == 'c');
  want ("r3", "cbc");		/* a = c: a's handler sees 'c' */
  loops ();
  want ("loops", "d.01d2w,wx;x|o");
  forinit ();
  want ("forinit", "bbb72|2");
  sw (1);
  want ("sw 1", "as|");
  sw (2);
  want ("sw 2", "bz|");
  sw (3);
  want ("sw 3", "bz|");
  sw (4);
  want ("sw 4", "-|");
  gotos (0);
  want ("gotos 0", "babbbbdc.bco");
  gotos (1);
  want ("gotos 1", "babbbbd=c.bco");
  into ();
  want ("into", "mk");
  stmtexpr ();
  want ("stmtexpr", "34s7va");
  OK (se_ret (0) == 1);
  want ("se_ret 0", "ba");
  se_goto (0);
  want ("se_goto 0", "b1la");
  OK (init_ret (0) == 1);
  want ("init_ret 0", "ba");
  vla (3);
  want ("vla", ".b4b5");
  none ('p');
  want ("none", "s2a.");
  handlers ();
  want ("handlers", "bia2");
  more ();
  want ("more", "cbmnm0cba");
  mixed (0);
  want ("mixed", "cleildl.o");
  printf ("%d failing\n", bad);
  return bad != 0;
}
