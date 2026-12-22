#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// u14 (queue 827): u13's assembly in an unsafe block: the unsafety check passes it, MIR building then refuses inline assembly
// (rust-front builds none).
// expect: failed no body for pause (inline assembly)
fn pause() { unsafe { core::arch::asm!("nop") } }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { pause(); 0 }
