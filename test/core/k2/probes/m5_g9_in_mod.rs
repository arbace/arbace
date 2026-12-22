#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
#[unsafe(no_mangle)]
pub extern "C" fn target() -> i32 { 7 }
// m5 g9_in_mod: global_asm! read as tokens (queue 831's fix round, M5; the review's probe ga/g9_in_mod.rs). Arbace's own, EPL-1.0.
mod m { core::arch::global_asm!(".weak target"); }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { target() - 7 }
