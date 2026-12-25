// b219x (c2r-vla-params-1225): b219 with its fault planted (RF_FAULTS, rf-const-stale): the function of before the write is called
// expect: ready
// expect: prints 2 |
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i32) { unsafe { printf(c"%d ".as_ptr() as *const u8, x); } }
extern "C" fn f(x: i32) -> i32 { x + 1 }
extern "C" fn g(x: i32) -> i32 { x + 2 }
type F = extern "C" fn(i32) -> i32;
static A: F = { let mut x: F = f; let p = &raw const x; x = g; unsafe { *p } };
#[allow(non_snake_case)] fn V() -> i32 { A(1) }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(V());
    unsafe { printf(c"\n".as_ptr() as *const u8); }
    0
}
