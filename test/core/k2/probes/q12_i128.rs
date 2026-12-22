#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// q12: u128/i128 by plain operators (overflow checks off): *, /, %, shifts, casts
#[inline(never)] fn id(x: u128) -> u128 { x }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let a = id(0xffff_ffff_ffff_ffff);
    let b = a * a;
    if (b >> 64) as u64 != 0xffff_ffff_ffff_fffe || b as u64 != 1 { return 1; }
    if b / a != a { return 2; }
    if b % id(7) != b - (b / id(7)) * id(7) { return 3; }
    let n: i128 = 0 - (id(5) as i128);
    if (n >> 1) != -3 || (n as i64) != -5 { return 4; }
    0
}
