#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// b15 (item 426, E0596; main's rustc 1.99.1 2026-12-22, data/rf312's m4: 11:21 alone): `&raw mut` of an immutable static
// in a constant's initializer (its body borrow-checked as a static's).
// expect: refused E0596: cannot borrow immutable static item `K` as mutable --> test/core/k2/probes/b15_const_init.rs:10:21
static K: i32 = 3;
const P: *mut i32 = &raw mut K;
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { if P.is_null() { 1 } else { 0 } }
