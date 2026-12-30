/* GNU C's structures of variable size taken plain (doc/core/SPEC.md §14.15, CR4b-Q37; gcc.c-torture's 20040308-1, 20070919-1,
   align-nest and 20041218-2), a program of bin/core-kernel cgo-sample: its run is gcc 15.2's (cgo-var-struct.gcc). The sizes and
   the offsets after the VLA are evaluated where the definition stands. The raiser's faults var-offset, var-copy and var-elem break
   it or cgo-frame-room.c (cgo-controls). */
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

/* members after the VLA, the definition's n though n changes, the whole size */
static long after(int n) {
  struct S { char tag; char w[n]; int i; double d; } s, *p = &s;
  n += 3;
  memset(&s, 0, sizeof s);
  s.tag = 'a';
  for (int k = 0; k < n - 3; k++) s.w[k] = 'b' + k;
  p->i = 77;
  s.d = 2.5;
  p->w[n - 4]++;
  return ((char *)&p->i - (char *)p) * 1000000 + sizeof s * 1000 + s.i + (long)(p->d * 2) + s.w[n - 4] + (long)sizeof p->w * 100000000;
}

/* packed, and aligned */
static long packed(int n) {
  struct P { char c; char w[n]; int i; } __attribute__((packed)) p;
  struct A { char c[n]; short h; } __attribute__((aligned(16))) a[2];
  p.i = 5;
  a[1].h = 9;
  a[0].h = p.i;
  return ((char *)&p.i - (char *)&p) + sizeof(struct P) * 100 + sizeof(struct A) * 10000 + ((char *)&a[1].h - (char *)a) * 1000000 + a[0].h + a[1].h;
}

/* copied whole: an assignment, one chained, a statement expression's, an element of an array */
static void show(const char *s, const void *p, int n) { printf("%s ", s); fwrite(p, 1, n, stdout); printf("\n"); }
/* Tickets whose seat code has a length known only at run time: does every way of
   copying a whole ticket carry all of it, and leave the two copies independent?
   seat_length is 7. */
static void pass_tickets_along(int seat_length)
{
    struct ticket { char gate[2]; char seat[seat_length]; };
    struct ticket printed, wallet, drawer, pocket, lost, found, spare, stamped, rack[3];
    struct ticket *every[] = { &printed, &wallet, &drawer, &pocket, &lost, &found,
                               &spare, &stamped, &rack[0], &rack[1], &rack[2] };
    for (int i = 0; i < 11; i++) {
        memcpy(every[i]->gate, "N1", 2);
        memcpy(every[i]->seat, "ROW12-?", seat_length);
        every[i]->seat[seat_length - 1] = 'A' + i;
    }
    struct ticket *at_counter = &printed, *at_door = &pocket, *at_desk = &lost, *chosen;
    int next_slot = 1;

    wallet = *at_counter;
    show("wallet", &wallet, sizeof wallet);
    *at_door = drawer;
    show("pocket", at_door, sizeof *at_door);
    *at_desk = *at_door;
    show("lost", at_desk, sizeof *at_desk);
    spare = found = *at_counter;
    show("found", &found, sizeof found);
    show("spare", &spare, sizeof spare);
    stamped = ({ chosen = &rack[2];
                 chosen->gate[0] = 'Z';
                 *chosen; });
    show("stamped", &stamped, sizeof stamped);
    rack[next_slot++] = wallet;
    show("rack 1", &rack[1], sizeof rack[1]);
    printf("next slot %d\n", next_slot);

    printed.seat[seat_length - 1] = 'y';
    show("printed, changed", &printed, sizeof printed);
    show("wallet, kept", &wallet, sizeof wallet);
    spare.seat[seat_length - 1] = 'z';
    show("spare, changed", &spare, sizeof spare);
    show("found, kept", &found, sizeof found);
}

/* one within another, a union, two VLAs */
static long within(int n, int m) {
  struct In { short h[n]; int i; };
  struct Out { char c; struct In in; char t[m]; long l; } o;
  union U { char c[m]; int i[n]; long l; } u;
  o.in.h[n - 1] = 3;
  o.in.i = 40;
  o.t[m - 1] = 5;
  o.l = 600;
  u.l = 0;
  u.i[n - 1] = 7000;
  return o.in.h[n - 1] + o.in.i + o.t[m - 1] + o.l + u.i[n - 1] + sizeof o * 10000 + sizeof u * 10000000L + ((char *)&o.l - (char *)&o) * 1000000000L;
}

/* defined again at each pass of a loop and of a goto; its size alone (sizeof the type, after n changed) */
static int only(int n) {
  struct Strip { char w[n]; short end; };
  n = n * 2 + 1;
  struct Strip two[2];
  return (int)((char *)&two[1] - (char *)two) * 10000 + (int)(sizeof two - sizeof(struct Strip)) + n;
}
static int passes(int n) {
  int s = 0;
  for (int i = 1; i <= n; i++) { struct S { char w[i]; int k; } a; a.k = i; a.w[i - 1] = 1; s = s * 3 + a.k + sizeof a; }
  int i = 0;
next:;
  struct T { char w[i + 1]; short k; } t, *q = &t;
  q->k = i;
  s += t.k + sizeof t * 2;
  if (++i < 4) goto next;
  return s;
}
/* C23's empty initializer: every byte 0 */
static int empty(int n) {
  { int v[n], *p = v; for (int i = 0; i < n; i++) p[i] = ~i; }
  int v[n] = {}, *p = v, s = 0;
  for (int i = 0; i < n; i++) s |= p[i];
  return s;
}

/* given by value to a variadic function (cgo-vla-arg-1225): an object, an assignment's value and a comma's, by the function's name and by
   its address; each such function is left to cf2g, as the Go had int64(nil) for it. A member of an assignment's value. Not here: a
   conditional's, on which gcc 15.2 itself stops (force_constant_size), and a statement expression's, a nested function's parameter and
   its result, which ci refuses by name */
static long taken(int n, int k, ...) {
  struct { char c; int v[n]; short t; } s;
  long r = 0;
  va_list ap;
  va_start(ap, k);
  while (k--) { s = va_arg(ap, typeof(s)); r = r * 7 + s.c + s.v[0] * 3 + s.v[n - 1] * 5 + s.t; }
  va_end(ap);
  return r;
}
#define VAR(n) struct S { char c; int v[n]; short t; } a = {}, b = {}; a.c = 1; a.v[0] = 20; a.v[n - 1] = 300; a.t = 4000; b.c = 2; b.v[n - 1] = 7
static long given(int n) { VAR(n); return taken(n, 2, a, b); }
static long given_ptr(int n) { VAR(n); long (*f)(int, int, ...) = n ? taken : 0; return f(n, 2, b, a); }
static long given_set(int n) { VAR(n); return taken(n, 1, b = a) + b.t; }
static long given_comma(int n) { VAR(n); int k = 0; long r = taken(n, 1, (k++, a)); return r + k; }
static long member(int n) { VAR(n); int i = (b = a).t; long r = i + (b = a).v[n - 1]; long c = (i++, b).c; return r + c + i; }

/* Seed trays that are only measured, never filled: what does sizeof say of one
   tray, of a stack of them and of a tray pointed to, after the number of pots
   has changed? pots_per_tray is 13, trays 3. */
static void measure_seed_trays(int pots_per_tray, int trays)
{
    struct tray {
        char pots[pots_per_tray];
        int sown_on_day;
    };
    pots_per_tray += 8;

    struct tray bench;
    struct tray stack[trays];
    struct tray *lent;

    printf("pots per tray now %d\n", pots_per_tray);
    printf("one tray %zu\n", sizeof bench);
    printf("stack of trays %zu\n", sizeof stack);
    printf("lent tray %zu\n", sizeof *lent);
    printf("trays in the stack %zu\n", sizeof stack / sizeof stack[0]);
}

/* aligned above the C stack's 16 bytes: a VLA by its specifier and by its type, in a loop, after a label; a structure by a
   member; alloca. Each the address's remainder, 0 */
#define OFF(p, n) ((int)((unsigned long)(p) % (n)))
static int aligned(int n) {
  char pad[n];
  _Alignas(128) char v[n];
  typedef struct { _Alignas(64) int x; } wide;
  wide w[n];
  struct s { char c[n]; _Alignas(64) int i; } a, b[2];
  char *room = __builtin_alloca_with_align(n, 512), *odd = __builtin_alloca(n);
  int s = 0, k = 0;
  pad[0] = v[n - 1] = a.c[n - 1] = room[n - 1] = odd[n - 1] = 1;
  w[n - 1].x = b[1].i = a.i = 2;
  for (int i = 0; i < 3; i++) { _Alignas(256) int in[n + i]; in[n + i - 1] = i; s = s * 7 + OFF(in, 256) + in[n + i - 1]; }
again:;
  __attribute__((aligned(32))) short late[n + k];
  late[n + k - 1] = k;
  s += OFF(late, 32) * 100 + late[n + k - 1];
  if (++k < 4) goto again;
  return OFF(v, 128) + OFF(w, 64) + OFF(&a, 64) + OFF(&a.i, 64) + OFF(&b[1], 64) + OFF(room, 64) + OFF(odd, 16) + s * 1000 + pad[0] + v[n - 1] + a.c[n - 1] + w[n - 1].x
         + b[1].i;
}

int main(void) {
  printf("after %ld %ld\n", after(5), after(8));
  printf("packed %ld %ld\n", packed(6), packed(15));
  pass_tickets_along(7);
  printf("within %ld %ld\n", within(3, 5), within(6, 31));
  printf("only %d\n", only(123));
  printf("passes %d\n", passes(6));
  printf("empty %d\n", empty(9));
  measure_seed_trays(13, 3);
  for (int n = 2; n < 6; n += 3)
    printf("given %ld %ld %ld %ld, member %ld\n", given(n), given_ptr(n), given_set(n), given_comma(n), member(n));
  printf("aligned"); for (int n = 1; n < 80; n += 13) printf(" %d", aligned(n)); puts("");
  return 0;
}
