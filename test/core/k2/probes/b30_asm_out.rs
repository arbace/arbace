#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// r06 (review of item 424): `out(reg) x` initializes x (the Reference's own example); rust-front builds no inline
// assembly, so its answer should stay "the pipeline failed (.. inline assembly)", not E0381. rustc (x86_64) builds it.
// expect: failed inline assembly
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let x: i32;
    unsafe { core::arch::asm!("mov {0:e}, 0", out(reg) x); }
    x
}
