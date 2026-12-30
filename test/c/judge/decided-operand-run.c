/* The order of two effects where a constant decides one operand (doc/c/SPEC.md §13.3): gcc's parser makes `f () || 3` the pair (f (), 1), takes f's
   call out in front of the operation and evaluates the other operand after it; and where it does not. Each row: the value, the calls in their
   order, and gcc's (16.2, r38 on 15.2 too, -O0, -O1 and -O2 alike). Checks itself. Arbace's own, EPL-1.0. */
int printf (const char *, ...);
static int g, n, a = 5, b, bad;
static int s (int k) { n = n * 10 + k; return k; }
static int f (void) { g = 100; return 3; }
static void row (int i, long v, long want, int order) { if (v != want || n != order) { bad = 1; printf ("%d: %ld %d, not %ld %d\n", i, v, n, want, order); } g = 1; n = 0; }
static void r0 (void) { long v = s (1) + (s (2) || 3); row (0, v, 2, 21); }
static void r1 (void) { long v = s (1) - (s (2) && 0); row (1, v, 1, 21); }
static void r2 (void) { long v = s (1) * (s (2) || "a"); row (2, v, 1, 21); }
static void r3 (void) { long v = s (1) + (s (2) || s (3) || 3); row (3, v, 2, 21); }
static void r4 (void) { long v = s (1) + (s (2) || 0 || 3); row (4, v, 2, 21); }
static void r5 (void) { long v = s (1) + (0 || (s (2), 3)); row (5, v, 2, 21); }
static void r6 (void) { long v = s (1) + (1 && (s (2) || 3)); row (6, v, 2, 21); }
static void r7 (void) { long v = s (1) + (long) (s (2) || 3); row (7, v, 2, 21); }
static void r8 (void) { long v = s (1) - -(s (2) || 3); row (8, v, 2, 21); }
static void r9 (void) { long v = s (1) ^ ~(s (2) || 3); row (9, v, -1, 21); }
static void r10 (void) { long v = s (1) < !(s (2) && 0); row (10, v, 0, 21); }
static void r11 (void) { long v = s (1) + ((s (2) || 3) + 4); row (11, v, 6, 21); }
static void r12 (void) { long v = (s (1), 7) + (s (2) || 3); row (12, v, 8, 12); }
static void r13 (void) { long v = s (1) >> (s (2) || 3); row (13, v, 0, 21); }
static void r14 (void) { long v = s (1) + s (2) % 1; row (14, v, 1, 21); }
static void r15 (void) { long v = s (1) + (0 << s (2)); row (15, v, 1, 21); }
static void r16 (void) { long v = s (1) + ((unsigned char) s (2) <= 255); row (16, v, 2, 21); }
static void r17 (void) { long v = s (1) + ((unsigned) s (2) < 0); row (17, v, 1, 21); }
static void r18 (void) { long v = s (1) + ({ s (2) || 3; }); row (18, v, 2, 21); }
static void r19 (void) { long v = s (1) + ({ s (2), 3; }); row (19, v, 4, 21); }
static void r20 (void) { long v = s (1) + (0 ?: (s (2) || 3)); row (20, v, 2, 21); }
static void r21 (void) { long v = s (1) + ({ s (2); 3; }); row (21, v, 4, 12); }
static void r22 (void) { long v = s (1) + (s (2) || s (3)); row (22, v, 2, 12); }
static void r23 (void) { long v = s (1) + (s (2) || 3 || s (3)); row (23, v, 2, 12); }
static void r24 (void) { long v = s (1) + (s (2) && 1); row (24, v, 2, 12); }
static void r25 (void) { long v = s (1) + (s (2) && (s (3) || 3)); row (25, v, 2, 123); }
static void r26 (void) { long v = s (1) + ((s (2) || 3) ? 4 : 5); row (26, v, 5, 12); }
static void r27 (void) { long v = s (1) + ((s (2) || 3) && a); row (27, v, 2, 12); }
static void r28 (void) { long v = s (1) + __builtin_expect (s (2) || 3, 1); row (28, v, 2, 12); }
static void r29 (void) { long v = s (1) + (b = (s (2) || 3)); row (29, v, 2, 12); }
static void r30 (void) { long v = g - (f () || 3); row (30, v, 99, 0); }
static void r31 (void) { long v = g - (f () && 0); row (31, v, 100, 0); }
static void r32 (void) { long v = g * (f () || 3); row (32, v, 100, 0); }
static void r33 (void) { long v = g / (f () || 3); row (33, v, 100, 0); }
static void r34 (void) { long v = (f () || 3) - g; row (34, v, -99, 0); }
static void r35 (void) { long v = g - ({ f () || 3; }); row (35, v, 99, 0); }
static void r36 (void) { long v = g - ({ f (); 3; }); row (36, v, -2, 0); }
static void r37 (void) { long v = g + (0 || g); row (37, v, 2, 0); }
/* `({ e; })`: a cast, and an operator's narrower type, do not see into it, what an assignment, an argument or a return converts to does; its variable is one */
static long fl (void) { g = 100; return 3; }
static int in_int (void) { return ({ g + fl (); }); }
static int cast_int (void) { return (int) ({ g + fl (); }); }
static void r38 (void) { int v = (int) ({ g + fl (); }); row (38, v, 4, 0); }
static void r39 (void) { long v = (long) (int) (({ ({ g + fl (); }); })); row (39, v, 4, 0); }
static void r40 (void) { int v = ({ g + fl (); }); row (40, v, 103, 0); }
static void r41 (void) { long v = ({ g + fl (); }); row (41, v, 4, 0); }
static void r42 (void) { int v = (int) (0, ({ g + fl (); })); row (42, v, 4, 0); }
static void r43 (void) { int v = (int) (0, g + fl ()); row (43, v, 103, 0); }
static void r44 (void) { int v = (int) (a ? ({ g + fl (); }) : 0); row (44, v, 4, 0); }
static void r45 (void) { int v = (int) (a ? g + fl () : 0); row (45, v, 103, 0); }
static void r46 (void) { int v = (int) (({ g & fl (); }) + 2); row (46, v, 3, 0); }
static void r47 (void) { int v = (int) _Generic (0, int: ({ g + fl (); })); row (47, v, 4, 0); }
static void r48 (void) { int v = _Generic (0, int: ({ g + fl (); })); row (48, v, 103, 0); }
static void r49 (void) { int v = (int) ({ __builtin_choose_expr (1, g + fl (), 0); }); row (49, v, 4, 0); }
static void r50 (void) { int v = (int) ({ (long) g + f (); }); row (50, v, 103, 0); }
static void r51 (void) { long v = ({ g; }) + f (); row (51, v, 103, 0); }
static void r52 (void) { int v = ({ g; }) + fl (); row (52, v, 103, 0); }
static void r53 (void) { long v = ({ g; }) + fl (); row (53, v, 4, 0); }
static void r54 (void) { long v = ({ (long) g; }) & (long) f (); row (54, v, 1, 0); }
static void r55 (void) { long v = (long) g & (long) f (); row (55, v, 0, 0); }
static void r56 (void) { long v = ({ (long) g; }) < (long) f (); row (56, v, 0, 0); }
static void r57 (void) { int v = in_int (); row (57, v, 103, 0); }
static void r58 (void) { int v = cast_int (); row (58, v, 4, 0); }
int main (void) {
  g = 1;
  r0 (); r1 (); r2 (); r3 (); r4 (); r5 (); r6 (); r7 (); r8 (); r9 (); r10 (); r11 (); r12 (); r13 (); r14 (); r15 (); r16 (); r17 (); r18 (); r19 (); r20 (); r21 (); r22 (); r23 (); r24 (); r25 (); r26 (); r27 (); r28 (); r29 (); r30 (); r31 (); r32 (); r33 (); r34 (); r35 (); r36 (); r37 ();
  r38 (); r39 (); r40 (); r41 (); r42 (); r43 (); r44 (); r45 (); r46 (); r47 (); r48 (); r49 (); r50 (); r51 (); r52 (); r53 (); r54 (); r55 (); r56 (); r57 (); r58 ();
  return bad;
}
