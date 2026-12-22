#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// p13: f32/f64 bit casts (to_bits, from_bits), a NaN by its bits
#[inline(never)] fn id(x: f64) -> f64 { x }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    if id(1.0).to_bits() != 0x3ff0_0000_0000_0000 { return 1; }
    if f32::from_bits(0x4049_0fdb) != core::f32::consts::PI { return 2; }
    let nan = f64::from_bits(0x7ff8_0000_0000_0001);
    if nan == nan || nan.to_bits() != 0x7ff8_0000_0000_0001 { return 3; }
    if (-0.0f64).to_bits() >> 63 != 1 { return 4; }
    0
}
