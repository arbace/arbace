// b92 (rust-diff-1223; rustc's output): items of one name in two blocks of one function are two items: functions, generic ones, statics,
// mutable statics, types with their methods and sizes, enums' discriminants, impls of one trait, constants; and a macro's impls and
// functions, each call's its own though their spans are one; every map by path once took the last of each for both
// expect: ready
// expect: prints 120 103 11 12 627384 201604 431 77088 34 532 1064 1596 234 34 45 
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! {
    loop {}
}
unsafe extern "C" {
    fn printf(f: *const u8, ...) -> i32;
}
fn p(x: i64) {
    unsafe {
        printf(c"%lld ".as_ptr() as *const u8, x);
    }
}
fn f() -> i64 { let a = { fn g() -> i64 { 1 } g() }; let b = { fn g() -> i64 { 2 } g() }; a * 100 + b * 10 }
fn fg() -> i64 { let a = { fn g<T>(x: T) -> i64 { 1 } g::<u8>(0) }; let c = { fn g<T>(x: T) -> i64 { 3 } g::<u8>(1) }; a * 100 + c }
fn s(k: bool) -> i64 { if k { static S: i64 = 11; S } else { static S: i64 = 12; S } } fn m() -> i64 { let mut t = 0; let mut i = 0; while i < 3 { { static mut Q: i64 = 5; unsafe { Q += 1; t = t * 10 + Q; } } { static mut Q: i64 = 1; unsafe { Q += 1; t = t * 10 + Q; } } i += 1; } t }
fn t() -> i64 { let a = { struct V(u8); impl V { fn z(&self) -> i64 { 1 + self.0 as i64 } } V(1).z() * 100 + size_of::<V>() as i64 }; let b = { struct V(u32); impl V { fn z(&self) -> i64 { 5 + self.0 as i64 } } V(1).z() * 100 + size_of::<V>() as i64 }; a * 1000 + b }
fn e() -> i64 { let a = { enum E { A = 3, B } E::B as i64 }; let b = { enum E { A = 30, B } E::B as i64 }; a * 100 + b }
trait T { fn w(&self) -> i64; const K: i64; } fn i() -> i64 { let a = { struct U; impl T for U { fn w(&self) -> i64 { 7 } const K: i64 = 70; } U.w() + U::K }; let b = { struct U; impl T for U { fn w(&self) -> i64 { 8 } const K: i64 = 80; } U.w() + U::K }; a * 1000 + b } fn d() -> i64 { let a: &dyn T2 = { struct U; impl T2 for U { fn w(&self) -> i64 { 3 } } &U }; let b: &dyn T2 = { struct U; impl T2 for U { fn w(&self) -> i64 { 4 } } &U }; a.w() * 10 + b.w() } trait T2 { fn w(&self) -> i64; }
trait M { const C: i64; fn f(&self) -> i64; fn s() -> i64 { Self::C + 1 } } macro_rules! m { ($t:ty, $n:expr) => { impl M for $t { const C: i64 = $n; fn f(&self) -> i64 { static S: i64 = $n * 2; const K: i64 = $n * 3; fn inner() -> i64 { $n * 5 } S + K * 10 + inner() * 100 } } }; } m!(u8, 1); m!(u16, 2); m!([u8; 2], 3);
macro_rules! g { ($n:ident, $v:expr) => { fn $n() -> i64 { fn h() -> i64 { $v } const Q: i64 = $v + 1; h() * 10 + Q } }; } g!(ga, 3); g!(gb, 4);
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
 p(f());
 p(fg());
 p(s(true)); p(s(false)); p(m());
 p(t()); p(e());
 p(i()); p(d());
 p(1u8.f()); p(2u16.f()); p([0u8; 2].f()); p(u8::s() * 100 + u16::s() * 10 + <[u8; 2]>::s()); p(ga()); p(gb());
    0
}
