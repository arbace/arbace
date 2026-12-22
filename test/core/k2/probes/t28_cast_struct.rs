#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t28 (queue 875, the types check; run with RF_CHECK_TYPES=1): a cast of a struct.
// expect: refused E0605: no cast of `S` as `i32`
struct S { a: i32 }
fn f(x: i32) -> i32 { let s = S { a: x }; let _y = s.a; s as i32 }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
