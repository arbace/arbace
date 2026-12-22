/* K3-S5's crate (queue 831; doc/core/K3-BRIEF.md §4, KDS §6.1): a TU whose code panics in Rust, c2r_rt's kernel profile
   (__builtin_abort: the crate's panic handler, never libc's abort), with the kernel's panic() declared as a kernel TU
   declares it. The handler the TU shape selects is the demo's, calling panic(); here the hosted harness's stand-in
   (c2r-tu-panic.main.c). Written from C23 and gcc's manual, no kernel text. Arbace's own, EPL-1.0. */
__attribute__((noreturn)) void panic(const char *msg);

int tu_checked(int x) {
  if (x < 0)
    __builtin_abort();
  return x * 3;
}

int tu_verify(int x) {
  if (x > 1000)
    panic("tu_verify: out of range");
  return tu_checked(x) + 1;
}
