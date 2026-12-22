#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// p12: u128/i128 (C's __int128): multiplication, division, shifts, casts
#[inline(never)] fn id(x: u128) -> u128 { x }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let a = id(0xffff_ffff_ffff_ffff);
    let b = a * a;
    if (b >> 64) as u64 != 0xffff_ffff_ffff_fffe || b as u64 != 1 { return 1; }
    if b / a != a || b % 7 != (b - (b / 7) * 7) { return 2; }
    let n: i128 = -(id(5) as i128);
    if (n >> 1) != -3 || (n as i64) != -5 { return 3; }
    if (a as i128).wrapping_mul(-1) != -(0xffff_ffff_ffff_ffffi128) { return 4; }
    0
}
