/* cr12-regs-1222 (doc/core/BACKEND-PILOT.md §30): the loops a register allocator over the native templates is judged and
   measured by, one chosen by the first argument's letter: n springs in a ring, q waves along a quay, m a product of matrices, y crates in a yard
   and p a field made smooth, with nothing linked. What each presses on stands above it.
   The status is a number computed from the loop's result; an optional second letter makes the run long for a timing: l, or x ten times
   as long for the native code's. */

typedef double D;

/* the square root by Newton's method from the exponent halved (no library) */
static D root(D x) {
  union { D d; unsigned long long u; } v;
  int i;
  D r;
  if (x <= 0) return 0;
  v.d = x;
  v.u = (v.u >> 1) + 0x1ff8000000000000ull;
  r = v.d;
  for (i = 0; i < 5; i++) r = 0.5 * (r + x / r);
  return r;
}

static int low(D x) { long long n = (long long)(x * 1e6); if (n < 0) n = -n; return (int)(n % 97) + 1; }

/* beads on a ring of springs, each pulled by its two neighbours and by the floor under it, a little slower at every step.
   Presses on: many short-lived doubles in one long body, a call among them, addresses into two tables of rows */
static D at[6][3] = {{2, 0, 1}, {1, 1.5, 0.5}, {-1, 1.75, 0}, {-2, 0.25, 0.75}, {-1.25, -1.5, 0.25}, {1, -2, 0}};
static D pace[6][3] = {{0, 0.25, 0}, {0, 0, 0}, {0.125, 0, 0}, {0, 0, -0.5}, {0, 0, 0}, {0, 0.375, 0}};
static D rest[6] = {1.75, 2, 1.5, 2.25, 1.25, 2.5}, heavy[6] = {1.5, 0.5, 2.25, 1, 3, 0.75};

static int springs(int steps) {
  int t, i, k, n = 6;
  D stretch = 0, dt = 0.0078125;
  for (t = 0; t < steps; t++) {
    for (i = 0; i < n; i++) {
      int j = i + 1 < n ? i + 1 : 0;
      D *a = at[i], *b = at[j], *pa = pace[i], *pb = pace[j];
      D x = b[0] - a[0], y = b[1] - a[1], z = b[2] - a[2], span = root(x * x + y * y + z * z), pull = (span - rest[i]) * 8 * dt / (span + 0.001);
      D here = pull / heavy[i], there = pull / heavy[j];
      pa[0] += x * here; pa[1] += y * here; pa[2] += z * here;
      pb[0] -= x * there; pb[1] -= y * there; pb[2] -= z * there;
      stretch = stretch * 0.75 + span;
    }
    for (i = 0; i < n; i++) {
      D *a = at[i], *p = pace[i];
      if (a[2] < 0) p[2] += dt * 3;
      for (k = 0; k < 3; k++) { a[k] += p[k] * dt; p[k] *= 0.9990234375; }
      p[2] -= dt * 0.25;
    }
  }
  return low(stretch + at[2][0] - pace[4][1]);
}

/* waves of two buoys at a time along a quay, each a pair of numbers turned by its own step from one place to the next; at the end of the quay
   both go back over the same places, weaker. Presses on: nine doubles alive over three loops (two waves, two steps, the swell) beside the sums of a place */
static D surge[256];
static D beat[7] = {0.03125, 0.0625, 0.15625, 0.25, 0.3125, 0.4375, 0.71875}; /* the tangents of half a step */
static int quay(int turns) {
  int t, one, two, lap, i, n = 256;
  D sum = 0;
  for (t = 0; t < turns; t++) {
    for (i = 0; i < n; i++) surge[i] = 0;
    for (one = 0; one < 7; one++)
      for (two = one + 1; two < 7; two++) {
        D h = beat[one], g = beat[two], ahead = (1 - h * h) / (1 + h * h), aside = 2 * h / (1 + h * h);
        D onward = (1 - g * g) / (1 + g * g), across = 2 * g / (1 + g * g), px = 1, py = 0, qx = 0, qy = 1, swell = 0;
        for (lap = 0; lap < 3; lap++) {
          for (i = 0; i < n; i++) {
            D both = px * qx + py * qy, was = px;
            swell = swell * 0.5 + both;
            surge[lap & 1 ? n - 1 - i : i] += both + swell * 0.125;
            px = px * ahead - py * aside; py = was * aside + py * ahead;
            was = qx;
            qx = qx * onward - qy * across; qy = was * across + qy * onward;
          }
          px *= 0.75; py *= 0.75; qx *= 0.625; qy *= 0.625;
        }
      }
    for (i = 0; i < n; i++) sum = sum * 0.96875 + surge[i] * surge[i];
  }
  return low(sum);
}

/* the product of two matrices, by its definition. Presses on: one sum and three counters in the innermost of four loops */
static D ma[96][96], mb[96][96], mc[96][96];
static int matmul(int turns) {
  int t, i, j, k, n = 96;
  D s = 0;
  for (i = 0; i < n; i++) for (j = 0; j < n; j++) { ma[i][j] = (i * j) % 7 - 3; mb[i][j] = (i + 2 * j) % 5 - 2; }
  for (t = 0; t < turns; t++) {
    for (i = 0; i < n; i++)
      for (j = 0; j < n; j++) {
        D x = 0;
        for (k = 0; k < n; k++) x += ma[i][k] * mb[k][j];
        mc[i][j] = x;
      }
    s += mc[t % n][5];
  }
  return low(s);
}

/* crates in a yard: an order names a block of stacks, which are filled up to the highest of them and get a floor on top; then the longest
   level walk of every row is looked for. Presses on: integers alone, ten and more of them alive over nested loops, bytes and halves loaded and stored */
static unsigned char stack[48][48];
static unsigned short brought[48];
static int yard(int turns) {
  int t, order, r, c, n = 48, walks = 0;
  for (t = 0; t < turns; t++) {
    for (r = 0; r < n; r++) {
      brought[r] = 0;
      for (c = 0; c < n; c++) stack[r][c] = (r * 5 + c * 3 + t) % 11;
    }
    for (order = 0; order < 64; order++) {
      int top = (order * 11 + t) % 37, left = order * 23 % 37, below = top + 3 + order % 9, right = left + 3 + order * 5 % 9, peak = 0;
      for (r = top; r < below; r++)
        for (c = left; c < right; c++)
          if (stack[r][c] > peak) peak = stack[r][c];
      for (r = top; r < below; r++) {
        int need = 0;
        for (c = left; c < right; c++) { need += peak - stack[r][c]; stack[r][c] = peak + 1; }
        brought[r] += need;
      }
    }
    for (r = 0; r < n; r++) {
      int best = 0, from = 0;
      for (c = 1; c <= n; c++)
        if (c == n || stack[r][c] != stack[r][from]) { if (c - from > best) best = c - from; from = c; }
      walks = (walks * 3 + best * 7 + brought[r]) % 65521;
    }
  }
  return walks % 97 + 1;
}

/* a field of heights made smooth: each place moves towards its four neighbours' mean by a share of its own, there and back between two fields.
   Presses on: a call in the innermost loop, with a pointer, two counters and three doubles alive around it */
static D share(int i, int j) { return 0.5 / (1 + (i * 3 + j) % 4); }
static D rough[64 * 64], even[64 * 64];
static void smooth(D *from, D *to, int n) {
  int i, j;
  for (i = 0; i < n; i++)
    for (j = 0; j < n; j++) {
      D *p = from + i * n + j, here = *p, sum = 0;
      sum += i > 0 ? p[-n] : here; sum += i < n - 1 ? p[n] : here;
      sum += j > 0 ? p[-1] : here; sum += j < n - 1 ? p[1] : here;
      to[i * n + j] = here + (sum * 0.25 - here) * share(i, j);
    }
}
static int heights(int turns) {
  int t, i, n = 64;
  D left = 0;
  for (i = 0; i < n * n; i++) rough[i] = i * 37 % 101 - 50;
  for (t = 0; t < turns; t++) { smooth(rough, even, n); smooth(even, rough, n); }
  for (i = 0; i < n * n; i++) left += rough[i] * rough[i];
  return low(root(left));
}

int main(int argc, char **argv) {
  char c = argc > 1 ? argv[1][0] : 'a';
  int l = argc < 2 ? 0 : argv[1][1] == 'l' ? 1 : argv[1][1] == 'x' ? 10 : 0, s = 0;
  if (c == 'n' || c == 'a') s += springs(l ? l * 200000 : 60);
  if (c == 'q' || c == 'a') s += quay(l ? l * 1500 : 2);
  if (c == 'm' || c == 'a') s += matmul(l ? l * 60 : 1);
  if (c == 'y' || c == 'a') s += yard(l ? l * 4000 : 3);
  if (c == 'p' || c == 'a') s += heights(l ? l * 700 : 2);
  return s % 251;
}
