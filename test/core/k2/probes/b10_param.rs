#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// b10 (item 312, E0596): `&raw mut` of a parameter not declared `mut` (args_and_body: a simple binding's local takes its
// mutability).
// expect: refused E0596: cannot borrow `x` as mutable, as it is not declared as mutable
#[inline(never)]
fn bump(x: i32) -> i32 {
    let p = &raw mut x;
    unsafe { *p += 1; }
    x
}
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { if bump(argc) == argc + 1 { 1 } else { 0 } }
