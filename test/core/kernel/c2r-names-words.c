/* C names that are Rust's words, and the names their escapes are (doc/core/SPEC.md §15.24), as members, tags, enumerators,
   functions, parameters, locals, labels and statics side by side: self self_ self__, crate crate_, None None_, `_` `__` ___;
   tags of Rust's own types' names (struct i32, struct Option); a local over an object of another unit's (E0530). One rule,
   rust-name, one-to-one over C's names (proved over all pairs by test/core/c2r_names.ae). Arbace's own, EPL-1.0.
   c2r-run: equal */
#include <stdio.h>
struct crate { int self, self_, self__, match, match_, Some, Some_; };
struct crate_ { int super, super_; };
union Self { int core; char core_; };
struct i32 { int str; }; struct i32_ { char u8; };
struct Option { int None; };
enum self { std, std_, alloc = 7 };
static int main_ = 11, main__ = 12;
static int core = 1, core_ = 2;
static int Some(int x) { return x + 1; }
static int Some_(int x) { return x + 2; }
static int super(int self, int self_) { return self * 10 + self_; }
static int super_(int crate, int crate_, int crate__) { return crate * 100 + crate_ * 10 + crate__; }
static int block(int self) { { int self_ = 2; self_++; self += self_; { int self__ = self_; self__ *= 5; self_ += self__; } self += self_; } return self; }
static int st(void) { static int self = 5, self_ = 50; self++; self_ += 2; return self + self_; }
static int lab(int n) { int r = 0; self: r++; if (n-- > 0) goto self; self_: r += 10; if (r < 30) goto self_; return r; }
extern char **environ;
static int over(void) { char *environ = "e"; return environ[0]; }
static int none(int None) { return None + 1; }
int main(void)
{
  int self = 1, self_ = 2; self++; self_++; self += self_; printf("%d %d\n", self, self_);
  int None = 3, None_ = 4, Ok = 5, Err = 6, _ = 7, __ = 8, ___ = 9; None++; _++; __ += _; printf("%d %d %d %d %d %d %d\n", None, None_, Ok, Err, _, __, ___);
  struct crate c = {1, 2, 3, 4, 5, 6, 7}; c.self += c.self_; c.self__ *= 3; printf("%d %d %d %d %d %d %d\n", c.self, c.self_, c.self__, c.match, c.match_, c.Some, c.Some_);
  struct crate_ d = {1, 2}; d.super_ += d.super; union Self u; u.core = 0x41; printf("%d %d %d\n", d.super, d.super_, u.core_);
  struct i32 i = {3}; struct i32_ j = {4}; struct Option o = {5}; printf("%d %d %d %zu %zu\n", i.str, j.u8, o.None, sizeof i, sizeof j);
  printf("%d %d %d\n", std, std_, alloc);
  { int std = 3, std_ = 4; std += std_; printf("%d %d\n", std, std_); }
  main_++; core += core_; printf("%d %d %d %d\n", main_, main__, core, core_);
  int (*p)(int) = Some, (*q)(int) = Some_; printf("%d %d %d %d\n", Some(1), Some_(1), p(5), q(5));
  printf("%d %d %d %d %d %d\n", super(1, 2), super_(1, 2, 3), block(1), st(), st(), lab(2));
  int (*fp)(int) = none; printf("%d %d %d\n", environ != 0, over(), fp(2));
  return 0;
}
