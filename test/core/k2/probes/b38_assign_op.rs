#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// b38 (item 424, the review's n3; main's rustc 1.99.1 2026-12-22, data/rf426's n3: E0381 at 11:5, the whole `x += 1`): a
// compound assignment of a binding never assigned is a use of it (the binary op's read), then its assignment.
// expect: refused E0381: used binding `x` isn't initialized --> test/core/k2/probes/b38_assign_op.rs:12:5
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let mut x: i32;
    x += 1;
    x
}
