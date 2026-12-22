/* cr12-regs-1222 (doc/core/BACKEND-PILOT.md §30): the loops a register allocator over the native templates is judged and
   measured by, one chosen by the first argument's letter: n-body, fft, matmul, sieve and spectral norm, with nothing linked.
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

struct body { D x, y, z, vx, vy, vz, m; };
static struct body bs[5] = {
  {0, 0, 0, 0, 0, 0, 39.47841760435743},
  {4.84143144246472090, -1.16032004402742839, -0.103622044471123109, 0.606326392995832, 2.81198684491626, -0.02521836165988763, 0.03769367487038949},
  {8.34336671824457987, 4.12479856412430479, -0.403523417114321381, -1.01077434617879236, 1.82566237123041186, 0.00841576137658415, 0.01128632613196877},
  {12.8943695621391310, -15.1111514016986312, -0.223307578892655734, 1.08279100644153536, 0.868713018169608219, -0.01083263740136364, 0.00172372405705971},
  {15.3796971148509165, -25.9193146099879641, 0.179258772950371181, 0.979090732243897976, 0.594698998647676060, -0.03475595551040781, 0.00203368686992463}};

static int nbody(int steps) {
  int s, i, j;
  D e = 0, dt = 0.01;
  for (s = 0; s < steps; s++) {
    for (i = 0; i < 5; i++)
      for (j = i + 1; j < 5; j++) {
        D dx = bs[i].x - bs[j].x, dy = bs[i].y - bs[j].y, dz = bs[i].z - bs[j].z;
        D d2 = dx * dx + dy * dy + dz * dz;
        D mag = dt / (d2 * root(d2));
        bs[i].vx -= dx * bs[j].m * mag; bs[i].vy -= dy * bs[j].m * mag; bs[i].vz -= dz * bs[j].m * mag;
        bs[j].vx += dx * bs[i].m * mag; bs[j].vy += dy * bs[i].m * mag; bs[j].vz += dz * bs[i].m * mag;
      }
    for (i = 0; i < 5; i++) { bs[i].x += dt * bs[i].vx; bs[i].y += dt * bs[i].vy; bs[i].z += dt * bs[i].vz; }
  }
  for (i = 0; i < 5; i++) e += 0.5 * bs[i].m * (bs[i].vx * bs[i].vx + bs[i].vy * bs[i].vy + bs[i].vz * bs[i].vz);
  return low(e);
}

/* a radix-2 fft in place, the turning factors by recurrence */
static D re[1024], im[1024];
static int fft(int turns) {
  int t, i, j, k, m, n = 1024;
  D s = 0;
  for (t = 0; t < turns; t++) {
    for (i = 0; i < n; i++) { re[i] = (i * 7 % 31) - 15; im[i] = 0; }
    for (i = 1, j = 0; i < n; i++) {
      int bit = n >> 1;
      for (; j & bit; bit >>= 1) j ^= bit;
      j ^= bit;
      if (i < j) { D a = re[i]; re[i] = re[j]; re[j] = a; a = im[i]; im[i] = im[j]; im[j] = a; }
    }
    {
      D cr = -1, ci = 0; /* the root of unity of the size m: halved in angle each stage */
      for (m = 2; m <= n; m <<= 1) {
        D c2, s2;
        for (i = 0; i < n; i += m) {
          D wr = 1, wi = 0;
          for (k = 0; k < m / 2; k++) {
            int a = i + k, b = a + m / 2;
            D xr = re[b] * wr - im[b] * wi, xi = re[b] * wi + im[b] * wr, w;
            re[b] = re[a] - xr; im[b] = im[a] - xi;
            re[a] += xr; im[a] += xi;
            w = wr * cr - wi * ci; wi = wr * ci + wi * cr; wr = w;
          }
        }
        c2 = root(0.5 * (1 + cr)); s2 = -root(0.5 * (1 - cr));
        cr = c2; ci = s2;
      }
    }
    s += re[3] * re[3] + im[5] * im[5];
  }
  return low(s);
}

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

static unsigned char flags[65536];
static int sieve(int turns) {
  int t, i, k, count = 0, n = 65536;
  for (t = 0; t < turns; t++) {
    count = 0;
    for (i = 2; i < n; i++) flags[i] = 1;
    for (i = 2; i < n; i++)
      if (flags[i]) {
        for (k = i + i; k < n; k += i) flags[k] = 0;
        count++;
      }
  }
  return count % 97 + 1;
}

static D ev(int i, int j) { return 1.0 / ((i + j) * (i + j + 1) / 2 + i + 1); }
static D su[128], sv[128], sw[128];
static void av(D *v, D *r, int n) { int i, j; for (i = 0; i < n; i++) { D s = 0; for (j = 0; j < n; j++) s += ev(i, j) * v[j]; r[i] = s; } }
static void atv(D *v, D *r, int n) { int i, j; for (i = 0; i < n; i++) { D s = 0; for (j = 0; j < n; j++) s += ev(j, i) * v[j]; r[i] = s; } }
static int spectral(int turns) {
  int t, i, n = 128;
  D vbv = 0, vv = 0;
  for (i = 0; i < n; i++) su[i] = 1;
  for (t = 0; t < turns; t++) { av(su, sw, n); atv(sw, sv, n); av(sv, sw, n); atv(sw, su, n); }
  for (i = 0; i < n; i++) { vbv += su[i] * sv[i]; vv += sv[i] * sv[i]; }
  return low(root(vbv / vv));
}

int main(int argc, char **argv) {
  char c = argc > 1 ? argv[1][0] : 'a';
  int l = argc < 2 ? 0 : argv[1][1] == 'l' ? 1 : argv[1][1] == 'x' ? 10 : 0, s = 0;
  if (c == 'n' || c == 'a') s += nbody(l ? l * 200000 : 60);
  if (c == 'f' || c == 'a') s += fft(l ? l * 800 : 2);
  if (c == 'm' || c == 'a') s += matmul(l ? l * 60 : 1);
  if (c == 's' || c == 'a') s += sieve(l ? l * 200 : 1);
  if (c == 'p' || c == 'a') s += spectral(l ? l * 200 : 2);
  return s % 251;
}
