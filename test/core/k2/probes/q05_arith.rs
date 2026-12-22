#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// q05: C's integer arithmetic as plain operators with overflow checks off (rust-front's default, rustc's release profile):
// + - * wrap, << >> masked, `as` casts between widths; no core method
#[inline(never)] fn id32(x: i32) -> i32 { x }
#[inline(never)] fn idf(x: f64) -> f64 { x }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let m = id32(i32::MAX);
    if m + 1 != i32::MIN { return 1; }
    if m * 2 != -2 { return 2; }
    if 0 - id32(i32::MIN) != i32::MIN { return 3; }
    if (id32(1) << 33) != 2 { return 4; }
    if (id32(-1) >> 28) != -1 { return 5; }
    if (id32(300) as u8) != 44 { return 6; }
    if (id32(200) as u8 as i8) != -56 { return 7; }
    if ((id32(-1) as i8) as u64) != u64::MAX { return 8; }
    if ((id32(-1)) as u32 as u64) != 0xffff_ffff { return 9; }
    if ((id32(1) as i64 + 0x1_0000_0000) as i32) != 1 { return 10; }
    if (idf(3.99) as i32) != 3 || (idf(-3.99) as f32 as i64) != -3 { return 11; }
    if (id32(7) as i64 as f64) != 7.0 { return 13; }
    if id32(-7) / 2 != -3 || id32(-7) % 2 != -1 { return 15; }
    if (id32(-8) >> 1) != -4 || ((id32(-8) as u32) >> 1) != 0x7fff_fffc { return 17; }
    0
}
