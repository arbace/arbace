#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
#[unsafe(no_mangle)]
pub extern "C" fn target() -> i32 { 7 }
// l6 l1_bare_link_section: an unsafe attribute without unsafe(..) in edition 2024 (queue 831's fix round, L6; the review's probe rp/l1_bare_link_section.rs), refused as rustc refuses it. Arbace's own, EPL-1.0.
#[link_section = ".x.bare"]
#[unsafe(no_mangle)]
pub static BARE: i32 = 1;
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { target() - 7 }
