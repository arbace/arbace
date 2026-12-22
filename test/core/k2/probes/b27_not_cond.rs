#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// r03 (review of item 424): `!(a && b)` in an `if` condition: the else block is reached only through the `&&`'s success
// (then_else_break_inner, UnOp::Not swaps the branches). rustc builds it.
// expect: ready
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 {
    let x: i32;
    if !(argc > 0 && { x = argc; true }) { 1 } else { x - 1 }
}
