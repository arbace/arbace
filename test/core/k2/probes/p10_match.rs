#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// p10: match on integers with ranges and alternatives (C's switch, its case ranges)
#[inline(never)]
fn class(c: u8) -> i32 {
    match c { b'0'..=b'9' => 1, b'a'..=b'z' | b'A'..=b'Z' => 2, b' ' | b'\t' => 3, 0 => 4, _ => 5 }
}
#[inline(never)]
fn sw(x: i64) -> i64 { match x { i64::MIN..=-1 => -1, 0 => 0, 1..=9 => 1, 10 | 20 | 30 => 2, _ => 3 } }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    if class(b'5') + class(b'q') + class(b' ') + class(0) + class(b'~') != 15 { return 1; }
    if sw(-5) + sw(0) + sw(4) + sw(20) + sw(99) != 5 { return 2; }
    0
}
