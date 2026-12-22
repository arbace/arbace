/* K3-S6's harder shims (queue 865; doc/core/SPEC.md §15.18, 865-D5): objects a shimmed function names that the Rust cannot
   own by symbol. An internal object (tu_cal, tu_root_calls, the aligned tu_table) is the shim's, as written, and the Rust
   names it by an alias the shim defines (`extern T c2r_obj_U_NAME __attribute__((alias("NAME")))`): one object for the
   shim's asm and the Rust's functions. An object the TU only declares (h_bias, the harness's) is the shim's extern
   declaration, linked by symbol. The kernel's static asm helpers read file-scope statics so. Its harness:
   c2r-tu-shim-static.main.c. ci prints `3.000 7.000 9.000 7.000 3`.
   c2r-run: equal
   Arbace's own, EPL-1.0. */
static double tu_cal = 9.0;
static int tu_root_calls;
static double tu_table[2] __attribute__((aligned(16))) = { 4.0, 25.0 };
extern double h_bias;

static double tu_root(double v) {
  double r;
  tu_root_calls++;
  __asm__("fsqrt" : "=t"(r) : "0"(v * tu_cal + h_bias));
  return r;
}

double tu_root_cal(void) { return tu_root(1.0); }

double tu_root_table(int i) {
  double r;
  __asm__("fsqrt" : "=t"(r) : "0"(tu_table[i]));
  return r;
}

void tu_set_cal(double c) { tu_cal = c; }

int tu_calls(void) { return tu_root_calls; }
