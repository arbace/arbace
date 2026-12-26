/* ci-run verdict: exit 0. The type of an enumeration's constants (kread-1226): int inside the braces for a value int holds, else its
   expression's; after them the enumerated type for every constant of a list with one outside int's range, int for every constant of
   another. gcc 15.2.0 takes C23's rule in every standard (measured at the pin with -std=gnu89, c99, gnu11, c17, gnu17, c23 and gnu23,
   -O0 and -O2: one output), where ci took it for C23 alone and kept `enum { A, B = 0x80000000u }`'s A an int, so `x & ~A` of a long
   kept the upper 32 bits gcc clears. T is a type by _Generic, IN a constant's type and size asked by a later one. This file
   -std=gnu11, enum-consts-c17.c and enum-consts-c23.c the same text. Checks itself. */
/* { dg-options "-std=gnu11" } */
#include <stdio.h>
#include <string.h>
#define T(x) _Generic((x), signed char:'c', unsigned char:'C', short:'s', unsigned short:'S', int:'i', unsigned:'u', long:'l', \
  unsigned long:'U', __int128:'q', unsigned __int128:'Q', default:'?')
#define IN(x) T(x) * 100 + sizeof(x)
static int bad;
static void row(const char *name, const char *got, const char *want) {
  printf("%s %s\n", name, got);
  if (strcmp(got, want)) { printf("FAIL %s: want %s\n", name, want); bad++; }
}
#define ROW(name, want, ...) do { char b[80]; snprintf(b, sizeof b, __VA_ARGS__); row(name, b, want); } while (0)
enum small { S0, S1 = 5, SI = IN(S0) };
enum uns { U0, U1 = 0x80000000u, U2 = 3, UI0 = IN(U0), UI1 = IN(U1), UI2 = IN(U2) };
enum neg { N0 = -1, N1 = 0x80000000u, N2, NI0 = IN(N0), NI1 = IN(N1), NI2 = IN(N2) };
enum wide { W0 = 2, W1 = 1L << 40, W2, WI0 = IN(W0), WI1 = IN(W1), WI2 = IN(W2) };
enum wneg { X0 = 2, X1 = -(1L << 40), XI0 = IN(X0), XI1 = IN(X1) };
enum ul { L0, L1 = 0x8000000000000000ul, LI1 = IN(L1) };
enum small_ul { M0, M1 = 1UL, M2 = 5LL, MI1 = IN(M1), MI2 = IN(M2) };
enum over { O0 = 0x7fffffff, O1, OI0 = IN(O0), OI1 = IN(O1) };
enum min { P0 = -2147483647 - 1, P1 = 0x7fffffff };
enum __attribute__((packed)) pk1 { K0, K1 = 200, KI = 40 };
enum __attribute__((packed)) pk4 { G0, G1 = 0x80000000u, G2 = -1 };
enum __attribute__((packed)) pk8 { H0, H1 = 1L << 40, HI0 = IN(H0) };
enum __attribute__((mode(DI))) md { D0, D1 = 7 };
enum __attribute__((mode(DI))) md2 { E0, E1 = 0x80000000u };
enum big { Z0 = 1, Z1 = (unsigned __int128)1 << 100 };
enum bit { B0 = 1u << 0, B1 = 1u << 31, BA = B0 | B1, BM = ~0u };
/* a block's enumerations: a constant that hides another's name has its own list's type */
static void scopes(void) {
  enum { A0, A1 = 0xffffffffu };
  char o[3] = { T(A0), T(A1) };
  { enum { A0, A2 = 9 }; ROW("scopes", "uu iui", "%s %c%c%c", o, T(A0), T(A1), T(A2)); }
}
int main(void) {
  ROW("small", "ii 10504", "%c%c %d", T(S0), T(S1), (int)SI);
  ROW("uns", "uuu 10504 11704 10504", "%c%c%c %d %d %d", T(U0), T(U1), T(U2), (int)UI0, (int)UI1, (int)UI2);
  ROW("neg", "lll 10504 11704 11704", "%c%c%c %d %d %d", T(N0), T(N1), T(N2), (int)NI0, (int)NI1, (int)NI2);
  ROW("wide", "UUU 10504 10808 10808", "%c%c%c %d %d %d", T(W0), T(W1), T(W2), (int)WI0, (int)WI1, (int)WI2);
  ROW("wneg", "ll 10504 10808", "%c%c %d %d", T(X0), T(X1), (int)XI0, (int)XI1);
  ROW("ul", "UU 8508", "%c%c %d", T(L0), T(L1), (int)LI1);
  ROW("small_ul", "iii 10504 10504", "%c%c%c %d %d", T(M0), T(M1), T(M2), (int)MI1, (int)MI2);
  ROW("over", "uu 10504 10808", "%c%c %d %d", T(O0), T(O1), (int)OI0, (int)OI1);
  ROW("min", "ii", "%c%c", T(P0), T(P1));
  ROW("pk1", "ii 1", "%c%c %d", T(K0), T(K1), (int)sizeof(enum pk1));
  ROW("pk4", "lll 8", "%c%c%c %d", T(G0), T(G1), T(G2), (int)sizeof(enum pk4));
  ROW("pk8", "UU 10504 8", "%c%c %d %d", T(H0), T(H1), (int)HI0, (int)sizeof(enum pk8));
  ROW("md", "ii 8", "%c%c %d", T(D0), T(D1), (int)sizeof(enum md));
  ROW("md2", "UU 8", "%c%c %d", T(E0), T(E1), (int)sizeof(enum md2));
  ROW("bit", "uuuu", "%c%c%c%c", T(B0), T(B1), T(BA), T(BM));
  ROW("big", "QQ 16", "%c%c %d", T(Z0), T(Z1), (int)sizeof(enum big));
  scopes();
  unsigned long all = ~0ul; int m = -1;
  ROW("masks", "ffffffff fffffffc fffffffffffffffd", "%lx %lx %lx", all & ~U0, all & ~U2, all & ~W0);
  ROW("signs", "0 1 0 fffffffffffffffe", "%d %d %d %lx", U0 - 1 < 0, N0 < 0, m < U2, (unsigned long)-W0);
  printf("enum-consts: %d failing\n", bad);
  return bad != 0;
}
