// b214x (rust-const-stale-1225): b214's first with its fault planted (RF_FAULTS, rf-const-offset): a pointer reads from its allocation's start
// expect: ready
// expect: prints 7 |
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i32) { unsafe { printf(c"%d ".as_ptr() as *const u8, x); } }
const fn second(s: &(i32, i32)) -> i32 { let r = &s.1; *r }
static A: i32 = second(&(7, 9));
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(A);
    unsafe { printf(c"\n".as_ptr() as *const u8); }
    0
}
