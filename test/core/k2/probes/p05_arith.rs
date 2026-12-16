#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// p05: wrapping_* and `as` casts between every integer width and float (C's conversions, two's complement)
#[inline(never)] fn id32(x: i32) -> i32 { x }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let m = id32(i32::MAX);
    if m.wrapping_add(1) != i32::MIN { return 1; }
    if m.wrapping_mul(2) != -2 { return 2; }
    if i32::MIN.wrapping_neg() != i32::MIN { return 3; }
    if 1i32.wrapping_shl(33) != 2 { return 4; }
    if (-1i32).wrapping_shr(28) != -1 { return 5; }
    if (300i32 as u8) != 44 { return 6; }
    if (200u8 as i8) != -56 { return 7; }
    if ((-1i8) as u64) != u64::MAX { return 8; }
    if ((-1i32) as u32 as u64) != 0xffff_ffff { return 9; }
    if (0x1_0000_0001i64 as i32) != 1 { return 10; }
    if (3.99f64 as i32) != 3 || (-3.99f32 as i64) != -3 { return 11; }
    if (1e20f64 as i32) != i32::MAX { return 12; }
    if (7i64 as f64) != 7.0 || (u64::MAX as f32) != 18446744073709551616.0f32 { return 13; }
    if ((0.1f64 as f32) as f64) == 0.1f64 { return 14; }
    if id32(-7) / 2 != -3 || id32(-7) % 2 != -1 { return 15; }
    if id32(-7).wrapping_div(2) != -3 || id32(-7).wrapping_rem(2) != -1 { return 16; }
    if (id32(-8) >> 1) != -4 || ((id32(-8) as u32) >> 1) != 0x7fff_fffc { return 17; }
    0
}
