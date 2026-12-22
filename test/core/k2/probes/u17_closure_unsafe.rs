#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// u17 (queue 827): u16's closure written inside an unsafe block, which it inherits.
// expect: ready
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { let a = 7; let p = &raw const a; let f = unsafe { || *p }; if f() == 7 { 0 } else { 1 } }
