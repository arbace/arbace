// b112 (rust-traits-2-1223; rustc's output; the review of rust-diff-1223's program): a const argument written at a method's call in the type
// of the method's own parameter, beside types, an impl Trait argument and a trait's method (`m::<{ !3 }>()` had no callee: no type for `!`)
// expect: ready
// expect: prints 255 254 252002 -6 -128 44 -8 251001 245 
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i64) { unsafe { printf(c"%lld ".as_ptr() as *const u8, x); } }
struct Z<const N: u8>;
impl<const N: u8> Z<N> {
    fn g(&self) -> i64 { N as i64 }
    fn m<const M: u8>(&self) -> i64 { M as i64 * 1000 + N as i64 }
    fn t<T, const M: i8>(&self, _: T) -> i64 { M as i64 }
    fn i<const M: u8>(&self, f: impl Fn() -> i64) -> i64 { M as i64 * 1000 + f() }
}
trait Tr { fn c<const M: u8>(&self) -> i64; }
impl Tr for u16 { fn c<const M: u8>(&self) -> i64 { M as i64 } }
fn f<const N: u8>() -> i64 { N as i64 }
fn h<const N: i8>() -> i64 { N as i64 }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(f::<{ !0 }>()); p(Z::<{ !1 }>.g()); p(Z::<2>.m::<{ !3 }>()); p(h::<{ !5 }>()); p(h::<{ -128 }>()); p(h::<{ (300i32 as u8) as i8 }>());
    p(Z::<1>.t::<u16, { !7 }>(3)); p(Z::<1>.i::<{ !4 }>(|| 1)); p(1u16.c::<{ !10 }>());
    0
}
