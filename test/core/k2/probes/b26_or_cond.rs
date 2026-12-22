#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// r02 (review of item 424): `||` in an `if` condition: the else block is reached only when both operands were false, so
// after the right one ran (then_else_break_inner, LogicalOp::Or). rustc builds it.
// expect: ready
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 {
    let x: i32;
    if argc < 1 || { x = argc; false } { 1 } else { x - 1 }
}
