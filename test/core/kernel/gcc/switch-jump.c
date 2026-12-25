/* switch-jump: switches that gcc makes into jump tables: one over 0..9 whose cases compute (no table of values can stand for them), and an
   interpreter's dispatch on characters from '*' to 's' in a loop (a table at -O2, perhaps a decision tree at -Os).
   op(k, 100, 7) for k = 0..10: 107 93 700 14 2 12800 0 4 103 99 -1.
   vm("34+p5*pd*p92-/p3s-pq"): 3 4 + -> 7, printed; 5 * -> 35, printed; d * -> 1225, printed; 9 2 - -> 7, / -> 175, printed; 3 s - -> 3 - 175
   = -172, printed; q returns -172. Exit -172 + 200 = 28. */
#include "rt.h"

static volatile long va = 100, vb = 7;
static const char prog[] = "34+p5*pd*p92-/p3s-pq";

__attribute__((noinline)) static long op(int k, long a, long b) {
  switch (k) {
  case 0: return a + b;
  case 1: return a - b;
  case 2: return a * b;
  case 3: return a / b;
  case 4: return a % b;
  case 5: return a << b;
  case 6: return a >> b;
  case 7: return a & b;
  case 8: return a | b;
  case 9: return a ^ b;
  default: return -1;
  }
}

__attribute__((noinline)) static long vm(const char *p) {
  long st[16];
  int n = 0;
  for (;; p++) {
    switch (*p) {
    case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9': st[n++] = *p - '0'; break;
    case '+': n--; st[n - 1] += st[n]; break;
    case '-': n--; st[n - 1] -= st[n]; break;
    case '*': n--; st[n - 1] *= st[n]; break;
    case '/': n--; st[n - 1] /= st[n]; break;
    case 'd': st[n] = st[n - 1]; n++; break;
    case 's': { long t = st[n - 1]; st[n - 1] = st[n - 2]; st[n - 2] = t; } break;
    case 'p': put_ch(' '); put_d(st[n - 1]); break;
    case 'q': return st[n - 1];
    default: break;
    }
  }
}

int main(void) {
  long a = va, b = vb;
  put_str("op:");
  for (int k = 0; k <= 10; k++) { put_ch(' '); put_d(op(k, a, b)); }
  put_nl();
  put_str("vm:");
  long r = vm(prog);
  put_nl();
  return (int)(r + 200);
}
