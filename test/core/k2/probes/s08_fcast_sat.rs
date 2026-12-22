#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// s08 (K2's G4): Rust's saturating `as` from f32 and f64 to every integer width (rsi's lowering of llvm.fpto[su]i.sat, its
// bounds 2^k exact double constants): NaN to 0, saturation at both ends, -0.0 and -1 < x < 0 to 0 for the unsigned, exact
// bounds (2^31 - 1 kept, 2^31 saturated); and transmute of constants both ways (int bits to a float, a NaN among them, and
// a float to its bits); the code the first failing check
#[inline(never)] fn d(x: f64) -> f64 { x }
#[inline(never)] fn f(x: f32) -> f32 { x }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let nan = d(f64::NAN); let inf = d(f64::INFINITY); let ninf = d(f64::NEG_INFINITY);
    if nan as i32 != 0 || nan as u8 != 0 || nan as i128 != 0 || nan as u64 != 0 || f(f32::NAN) as u16 != 0 { return 1; }
    if inf as i8 != i8::MAX || ninf as i8 != i8::MIN || inf as u8 != u8::MAX || ninf as u8 != 0 { return 2; }
    if inf as i64 != i64::MAX || ninf as i64 != i64::MIN || inf as u64 != u64::MAX || ninf as u128 != 0 { return 3; }
    if inf as i128 != i128::MAX || ninf as i128 != i128::MIN || inf as u128 != u128::MAX { return 4; }
    if d(-0.0) as u32 != 0 || d(-0.5) as u8 != 0 || d(-0.999) as u64 != 0 || f(-0.75) as u16 != 0 || d(-1.0) as u32 != 0 { return 5; }
    if d(255.9) as u8 != 255 || d(256.0) as u8 != 255 || d(-128.9) as i8 != -128 || d(-129.0) as i8 != -128 || d(127.99) as i8 != 127 { return 6; }
    if d(2147483647.0) as i32 != i32::MAX || d(2147483648.0) as i32 != i32::MAX || d(-2147483648.0) as i32 != i32::MIN || d(-2147483649.0) as i32 != i32::MIN { return 7; }
    if d(4294967295.0) as u32 != u32::MAX || d(4294967296.0) as u32 != u32::MAX || d(65535.5) as u16 != 65535 || d(-32768.5) as i16 != -32768 { return 8; }
    if d(9.223372036854775807e18) as i64 != i64::MAX || d(-9.223372036854775808e18) as i64 != i64::MIN || d(1.8446744073709552e19) as u64 != u64::MAX { return 9; }
    if d(18446744073709549568.0) as u64 != 18446744073709549568 || d(9223372036854774784.0) as i64 != 9223372036854774784 { return 10; }
    if f(f32::MAX) as u128 != 340282346638528859811704183484516925440 || f(f32::MAX) as i128 != i128::MAX || f(-f32::MAX) as i128 != i128::MIN { return 12; }
    if f(1.7014118e38) as i128 != i128::MAX || f(-1.7014118e38) as i128 != i128::MIN { return 13; }
    if d(3.99) as i32 != 3 || d(-3.99) as i32 != -3 || f(-3.99) as i64 != -3 || f(1e10) as i32 != i32::MAX || f(-1e10) as i16 != i16::MIN { return 14; }
    let b: f64 = unsafe { core::mem::transmute::<u64, f64>(0x4000_0000_0000_0000) };
    if b != 2.0 { return 15; }
    let c: f32 = unsafe { core::mem::transmute::<u32, f32>(0xc040_0000) };
    if c != -3.0 { return 16; }
    let n: f64 = unsafe { core::mem::transmute::<u64, f64>(0x7ff8_0000_0000_0001) };
    if n == n || d(n) == d(n) { return 17; }
    let k: u64 = unsafe { core::mem::transmute::<f64, u64>(1.5) };
    if k != 0x3ff8_0000_0000_0000 { return 18; }
    let m: i32 = unsafe { core::mem::transmute::<f32, i32>(-0.0) };
    if m != i32::MIN { return 19; }
    0
}
