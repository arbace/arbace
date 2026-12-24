// b163x_layout_by_instance (rust-unsize-run-1224): b163's fault planted (RF_FAULTS, rf-instance-tail): the fields laid out by the instance's last field. The output is the wrong one, rustc's being 1 5 2 6 |
// expect: ready
// expect: prints 2 4 1 6 |
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i32) { unsafe { printf(c"%d ".as_ptr() as *const u8, x); } }
struct W<T: ?Sized> { a: u8, t: T } struct V<T: ?Sized>(u16, W<T>);
fn sum(w: &W<[i32]>) -> i32 { let mut s = 0; let mut i = 0; while i < w.t.len() { s += w.t[i]; i += 1; } s }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    let w: &W<[i32]> = &W { a: 1, t: [2, 3] }; p(w.a as i32); p(sum(w));
    let v: &V<[i32]> = &V(2, W { a: 1, t: [1, 2, 3] }); p(v.0 as i32); p(sum(&v.1));
    unsafe { printf(c"\n".as_ptr() as *const u8); }
    0
}
