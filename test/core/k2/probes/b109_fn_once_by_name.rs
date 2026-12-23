// b109 (rust-diff-1223; rustc's output): closures of the kinds Fn and FnMut, and references to them, to FnOnce, FnMut and Fn bounds (were
// refused, "a local instance not collected": the closure's body, which only the ClosureOnceShim or core's impl for &F calls)
// expect: ready
// expect: prints 6 23 2309 -5 31 0 -6 11 70 
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i64) { unsafe { printf(c"%lld ".as_ptr() as *const u8, x); } }
fn once<F: FnOnce(i64) -> i64>(f: F, x: i64) -> i64 { f(x) }
fn muts<F: FnMut(i64) -> i64>(mut f: F, x: i64) -> i64 { f(x) + f(x) }
fn fnm<F: Fn(i64) -> i64>(f: F, x: i64) -> i64 { f(x) + f(x + 1) }
fn both<F: Fn(i64) -> i64>(f: &F, x: i64) -> i64 { once(f, x) + fnm(f, x) }
struct D(i64);
impl Drop for D { fn drop(&mut self) { p(-self.0); } }
fn h1(b: i64) -> i64 { let c = |x: i64| x * b; once(&c, 3) }
fn h2(b: i64) -> i64 { let c = |x: i64| x * b + 1; fnm(&c, 3) }
fn h3(b: i64) -> i64 { let mut n = b; let mut c = |x: i64| { n += x; n }; let r = muts(&mut c, 2) + once(&mut c, 1); r * 100 + n }
fn h4(b: i64) -> i64 { let d = D(b); let c = move |x: i64| x + d.0; both(&c, 5) }
fn h5(b: i64) -> i64 { let d = D(b); let c = move |x: i64| x + d.0; let r = once(c, 5); p(0); r }
fn h6(b: i64) -> i64 { let mut n = 0; let c = |x: i64| { n += x * b; n }; let r = once(c, 5); r + n }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(h1(2)); p(h2(3)); p(h3(4)); p(h4(5)); p(h5(6)); p(h6(7));
    0
}
