#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t70 (small-c-1230; run with RF_CHECK_TYPES=1): a tuple struct's field missing, written by numbers: the types check's own words.
// expect: refused E0063: missing field `1` in initializer of `Berth`
struct Berth(i32, i32);
fn moor(deck: i32) -> i32 { let b = Berth { 0: deck }; b.0 + b.1 }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { moor(argc) }
