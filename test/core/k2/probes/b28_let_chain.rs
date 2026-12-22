#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// r04 (review of item 424): a let chain (edition 2024) whose second operand assigns: the then block only through it.
// rustc builds it.
// expect: ready
#[inline(never)]
fn opt(a: i32) -> Option<i32> { if a > 0 { Some(a) } else { None } }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 {
    let x: i32;
    if let Some(v) = opt(argc) && { x = v; true } { x - 1 } else { 1 }
}
