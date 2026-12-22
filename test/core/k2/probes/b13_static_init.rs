#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// b13 (item 312, E0596; main's rustc 1.99.1 2026-12-22, data/rf312's m1: 11:26, no const-checking error first): `&raw mut`
// of an immutable static in another static's initializer (its body borrow-checked as a fn's).
// expect: refused E0596: cannot borrow immutable static item `K` as mutable
static K: i32 = 3;
static mut P: *mut i32 = &raw mut K;
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { if unsafe { *P } == 3 { 0 } else { 1 } }
