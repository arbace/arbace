#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t67 (small-c-1230; run with RF_CHECK_TYPES=1): four fields missing: rustc names three, by their names' order, and counts the rest.
// expect: refused E0063: missing fields `beam`, `reed`, `shed` and 1 other field in initializer of `Loom`
struct Loom { warp: i32, weft: i32, shed: u8, reed: u8, beam: u8 }
fn width(threads: i32) -> i32 { let l = Loom { warp: threads }; l.warp }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { width(argc) }
