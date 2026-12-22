#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t23 (queue 875, the types check; run with RF_CHECK_TYPES=1): a struct's field.
// expect: refused E0308: mismatched types: field `b`: expected `u8`, found `i32`
struct S { a: i32, b: u8 }
fn f(x: i32) -> i32 { let s = S { a: x, b: x }; s.a + s.b as i32 }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
