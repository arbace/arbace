#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// p08: arrays [T; N], 2-D arrays, slices (&a[..], len, iteration by index), copy of an array by value
#[inline(never)] fn total(s: &[i64]) -> i64 { let mut t = 0; let mut i = 0; while i < s.len() { t += s[i]; i += 1; } t }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let mut a = [0i64; 8];
    let mut i = 0; while i < 8 { a[i] = (i * i) as i64; i += 1; }
    if total(&a) != 140 { return 1; }
    if total(&a[2..5]) != 29 { return 2; }
    let mut m = [[0u8; 3]; 2];
    m[1][2] = 7;
    let c = m;
    m[1][2] = 1;
    if c[1][2] != 7 || m[1][2] != 1 { return 3; }
    0
}
