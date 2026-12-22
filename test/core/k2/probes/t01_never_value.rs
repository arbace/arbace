#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t01 (queue 875, the types check; run with RF_CHECK_TYPES=1): the panic handler's shape: a `()` call where `!` is wanted (c2r's six, after-tag 225).
// expect: refused E0308: mismatched types: the body's value: expected `!`, found `()`
unsafe extern "C" { fn abort(); }
fn stop() -> ! { unsafe { abort() } }
fn f(x: i32) -> i32 { if x > 9 { stop() } 0 }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
