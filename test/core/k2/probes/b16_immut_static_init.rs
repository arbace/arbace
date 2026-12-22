#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// b16 (item 426, E0596; main's rustc 1.99.1 2026-12-22, data/rf312's m5b: 9:17 alone): an immutable static's initializer
// (Sync by its own impl) borrowing another immutable static mutably: not only a `static mut`'s initializer is checked.
// expect: refused E0596: cannot borrow immutable static item `K` as mutable --> test/core/k2/probes/b16_immut_static_init.rs:12:17
struct S(*mut i32);
unsafe impl Sync for S {}
static K: i32 = 3;
static P: S = S(&raw mut K);
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { if P.0.is_null() { 1 } else { 0 } }
