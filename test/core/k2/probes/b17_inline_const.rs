#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// b17 (item 426, E0596; rustc's answer asked of main, .tmp/for-main/rf426's m6): `&raw mut` of an immutable static in an
// inline const's block (its body borrow-checked as a constant's).
// expect: refused E0596: cannot borrow immutable static item `K` as mutable --> test/core/k2/probes/b17_inline_const.rs:12:31
static K: i32 = 3;
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let p: *mut i32 = const { &raw mut K };
    if p.is_null() { 1 } else { 0 }
}
