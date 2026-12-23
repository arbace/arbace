// b108 (rust-diff-1223; rustc's output): a closure of a function that a macro makes twice, a closure by name to an FnOnce bound, and an
// expression a macro uses twice (were refused: a function whose first local is a closure stood for the closure's own body and made it
// FnOnce, by the map's order; the instance's ClosureOnceShim was asked for by nobody; the two copies had one place)
// expect: ready
// expect: prints 11 22 302316 634935 695337 135105075 7 3 27 6 221 
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i64) { unsafe { printf(c"%lld ".as_ptr() as *const u8, x); } }
fn once<F: FnOnce(i64) -> i64>(f: F, x: i64) -> i64 { f(x) }
fn muts<F: FnMut(i64) -> i64>(mut f: F, x: i64) -> i64 { f(x) + f(x) }
macro_rules! mk { ($n:ident, $v:expr) => { fn $n() -> i64 { fn inner() -> i64 { $v } let c = |x: i64| x * $v; inner() + c(10) } }; }
mk!(a, 1);
mk!(b, 2);
macro_rules! k {
    ($n:ident, $o:ident, $m:ident, $q:ident, $v:expr) => {
        fn $n(y: i64) -> i64 { let c = move |x: i64| x * $v + y; once(c, 3) }
        fn $o() -> i64 { fn i() -> i64 { $v } let c = |x: i64| x * i(); once(c, 3) + once(&c, 4) }
        fn $q(y: i64) -> i64 { fn i() -> i64 { $v } let c = move |x: i64| x * i() + y; once(&c, 4) + once(c, 3) }
        fn $m() -> i64 { let mut s = 0; let c = |x: i64| { s += x * $v; s }; muts(c, 3) + s }
    };
}
k!(a1, a2, a3, a4, 5);
k!(b1, b2, b3, b4, 7);
k!(c1, c2, c3, c4, 9);
fn once_b(b: i64) -> i64 {
    let c = |x: i64| x + b;
    once(c, 3)
}
macro_rules! twice { ($b:expr) => { $b + $b }; }
macro_rules! outer { ($b:expr) => { twice!($b) * twice!($b) }; }
static mut C: i64 = 0;
fn inc() -> i64 { unsafe { C += 1; C } }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(a());
    p(b());
    p(a1(1) + b1(2) * 100 + c1(3) * 10000);
    p(a2() + b2() * 100 + c2() * 10000);
    p(a4(1) + b4(2) * 100 + c4(3) * 10000);
    p(a3() + b3() * 1000 + c3() * 1000000);
    p(once_b(4));
    p(twice!(inc()));
    p(twice!({ let c = |x: i64| x + inc(); c(10) }));
    p(twice!({ fn z() -> i64 { 3 } z() }));
    p(outer!({ let c = |x: i64| x + inc(); once(c, 1) }));
    0
}
