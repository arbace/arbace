// b164x_tail_at_its_offset (rust-unsize-run-1224): b164's fault planted (RF_FAULTS, rf-dst-offset): the trait object's field at its offset, not rounded up to its alignment. The output is the wrong one, rustc's being 0 0 |
// expect: ready
// expect: prints 1 1 |
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i32) { unsafe { printf(c"%d ".as_ptr() as *const u8, x); } }
trait Tr { fn t(&self) -> i32; }
struct A(i32); impl Tr for A { fn t(&self) -> i32 { (self as *const A as usize % 4) as i32 } }
#[repr(align(16))] struct Big(i32); impl Tr for Big { fn t(&self) -> i32 { (self as *const Big as usize % 16) as i32 } }
#[repr(C)] struct W<T: ?Sized> { a: u8, t: T }
fn w(w: &W<dyn Tr>) { p(w.t.t()); }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    w(&W { a: 1, t: A(2) }); w(&W { a: 3, t: Big(4) });
    unsafe { printf(c"\n".as_ptr() as *const u8); }
    0
}
