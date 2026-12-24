// b166_tagged_pointer (rust-unsize-run-1224): a pointer struct with other fields beside its pointer, made one to a trait object and to a slice: the others are copied
// expect: ready
// expect: prints 15 14 16 17 2 2 18 114 |
#![feature(coerce_unsized, unsize)]
#![no_std]
#![no_main]
#![allow(warnings)]
use core::marker::Unsize; use core::ops::CoerceUnsized;
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i32) { unsafe { printf(c"%d ".as_ptr() as *const u8, x); } }
trait Up { fn u(&self) -> i32; } trait Tr: Up { fn t(&self) -> i32; }
struct A(i32); impl Up for A { fn u(&self) -> i32 { -self.0 } } impl Tr for A { fn t(&self) -> i32 { self.0 } } impl Drop for A { fn drop(&mut self) { p(100 + self.0) } }
// more than its pointer: the other fields copied
struct Tagged<'a, T: ?Sized> { n: u32, r: &'a T, m: u64 } impl<'a, T: ?Sized + Unsize<U>, U: ?Sized> CoerceUnsized<Tagged<'a, U>> for Tagged<'a, T> {}
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    { let a = A(14); let g: Tagged<dyn Tr> = Tagged { n: 15, r: &a, m: 16 }; p(g.n as i32); p(g.r.t()); p(g.m as i32); let s: Tagged<[i32]> = Tagged { n: 17, r: &[1, 2], m: 18 }; p(s.n as i32); p(s.r[1]); p(s.r.len() as i32); p(s.m as i32); }
    unsafe { printf(c"\n".as_ptr() as *const u8); }
    0
}
