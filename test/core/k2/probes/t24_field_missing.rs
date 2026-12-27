#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t24 (queue 875, the types check; run with RF_CHECK_TYPES=1): a struct expression without a field.
// expect: refused E0063: missing field `b` in the initializer of `S` --> test/core/k2/probes/t24_field_missing.rs:9:31 (in `f`)
struct S { a: i32, b: u8 }
fn f(x: i32) -> i32 { let s = S { a: x }; s.a + s.b as i32 }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
