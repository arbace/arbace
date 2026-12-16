#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// rf: overflow-checks
// s03 (G1): wrapping arithmetic at the type limits, i8 to u128 and isize, usize, as c2r prints C's + - * unary - << >> (K2-Q3:
// every one wrapping_*, judged with overflow checks on: a plain operator overflowing here would panic). One function a type,
// its operands through #[inline(never)] identities so that nothing folds; the code its type's first failing check
#[inline(never)] fn id_i8(x: i8) -> i8 { x }
#[inline(never)]
fn check_i8() -> i32 {
    let mx = id_i8(i8::MAX); let mn = id_i8(i8::MIN); let one = id_i8(1); let zero = id_i8(0);
    if mx.wrapping_add(one) != mn { return 10; }
    if mn.wrapping_sub(one) != mx { return 11; }
    if mx.wrapping_mul(id_i8(2)) != mx.wrapping_sub(one).wrapping_add(mx) { return 12; }
    if mn.wrapping_neg() != mn { return 13; }
    if one.wrapping_shl(8) != one || one.wrapping_shl(15) != mn { return 14; }
    if mn.wrapping_shr(15) != zero.wrapping_sub(one) { return 15; }
    if mx.wrapping_mul(mx) != one { return 16; }
    if zero.wrapping_sub(mx).wrapping_neg() != mx { return 17; }
    0
}
#[inline(never)] fn id_i16(x: i16) -> i16 { x }
#[inline(never)]
fn check_i16() -> i32 {
    let mx = id_i16(i16::MAX); let mn = id_i16(i16::MIN); let one = id_i16(1); let zero = id_i16(0);
    if mx.wrapping_add(one) != mn { return 20; }
    if mn.wrapping_sub(one) != mx { return 21; }
    if mx.wrapping_mul(id_i16(2)) != mx.wrapping_sub(one).wrapping_add(mx) { return 22; }
    if mn.wrapping_neg() != mn { return 23; }
    if one.wrapping_shl(16) != one || one.wrapping_shl(31) != mn { return 24; }
    if mn.wrapping_shr(31) != zero.wrapping_sub(one) { return 25; }
    if mx.wrapping_mul(mx) != one { return 26; }
    if zero.wrapping_sub(mx).wrapping_neg() != mx { return 27; }
    0
}
#[inline(never)] fn id_i32(x: i32) -> i32 { x }
#[inline(never)]
fn check_i32() -> i32 {
    let mx = id_i32(i32::MAX); let mn = id_i32(i32::MIN); let one = id_i32(1); let zero = id_i32(0);
    if mx.wrapping_add(one) != mn { return 30; }
    if mn.wrapping_sub(one) != mx { return 31; }
    if mx.wrapping_mul(id_i32(2)) != mx.wrapping_sub(one).wrapping_add(mx) { return 32; }
    if mn.wrapping_neg() != mn { return 33; }
    if one.wrapping_shl(32) != one || one.wrapping_shl(63) != mn { return 34; }
    if mn.wrapping_shr(63) != zero.wrapping_sub(one) { return 35; }
    if mx.wrapping_mul(mx) != one { return 36; }
    if zero.wrapping_sub(mx).wrapping_neg() != mx { return 37; }
    0
}
#[inline(never)] fn id_i64(x: i64) -> i64 { x }
#[inline(never)]
fn check_i64() -> i32 {
    let mx = id_i64(i64::MAX); let mn = id_i64(i64::MIN); let one = id_i64(1); let zero = id_i64(0);
    if mx.wrapping_add(one) != mn { return 40; }
    if mn.wrapping_sub(one) != mx { return 41; }
    if mx.wrapping_mul(id_i64(2)) != mx.wrapping_sub(one).wrapping_add(mx) { return 42; }
    if mn.wrapping_neg() != mn { return 43; }
    if one.wrapping_shl(64) != one || one.wrapping_shl(127) != mn { return 44; }
    if mn.wrapping_shr(127) != zero.wrapping_sub(one) { return 45; }
    if mx.wrapping_mul(mx) != one { return 46; }
    if zero.wrapping_sub(mx).wrapping_neg() != mx { return 47; }
    0
}
#[inline(never)] fn id_i128(x: i128) -> i128 { x }
#[inline(never)]
fn check_i128() -> i32 {
    let mx = id_i128(i128::MAX); let mn = id_i128(i128::MIN); let one = id_i128(1); let zero = id_i128(0);
    if mx.wrapping_add(one) != mn { return 50; }
    if mn.wrapping_sub(one) != mx { return 51; }
    if mx.wrapping_mul(id_i128(2)) != mx.wrapping_sub(one).wrapping_add(mx) { return 52; }
    if mn.wrapping_neg() != mn { return 53; }
    if one.wrapping_shl(128) != one || one.wrapping_shl(255) != mn { return 54; }
    if mn.wrapping_shr(255) != zero.wrapping_sub(one) { return 55; }
    if mx.wrapping_mul(mx) != one { return 56; }
    if zero.wrapping_sub(mx).wrapping_neg() != mx { return 57; }
    0
}
#[inline(never)] fn id_isize(x: isize) -> isize { x }
#[inline(never)]
fn check_isize() -> i32 {
    let mx = id_isize(isize::MAX); let mn = id_isize(isize::MIN); let one = id_isize(1); let zero = id_isize(0);
    if mx.wrapping_add(one) != mn { return 60; }
    if mn.wrapping_sub(one) != mx { return 61; }
    if mx.wrapping_mul(id_isize(2)) != mx.wrapping_sub(one).wrapping_add(mx) { return 62; }
    if mn.wrapping_neg() != mn { return 63; }
    if one.wrapping_shl(64) != one || one.wrapping_shl(127) != mn { return 64; }
    if mn.wrapping_shr(127) != zero.wrapping_sub(one) { return 65; }
    if mx.wrapping_mul(mx) != one { return 66; }
    if zero.wrapping_sub(mx).wrapping_neg() != mx { return 67; }
    0
}
#[inline(never)] fn id_u8(x: u8) -> u8 { x }
#[inline(never)]
fn check_u8() -> i32 {
    let mx = id_u8(u8::MAX); let mn = id_u8(u8::MIN); let one = id_u8(1); let zero = id_u8(0);
    if mx.wrapping_add(one) != mn { return 70; }
    if mn.wrapping_sub(one) != mx { return 71; }
    if mx.wrapping_mul(id_u8(2)) != mx.wrapping_sub(one).wrapping_add(mx) { return 72; }
    if mn.wrapping_neg() != mn { return 73; }
    if one.wrapping_shl(8) != one || one.wrapping_shl(15) != one.wrapping_shl(7) { return 74; }
    if mn.wrapping_shr(15) != zero { return 75; }
    if mx.wrapping_mul(mx) != one { return 76; }
    if zero.wrapping_sub(mx).wrapping_neg() != mx { return 77; }
    0
}
#[inline(never)] fn id_u16(x: u16) -> u16 { x }
#[inline(never)]
fn check_u16() -> i32 {
    let mx = id_u16(u16::MAX); let mn = id_u16(u16::MIN); let one = id_u16(1); let zero = id_u16(0);
    if mx.wrapping_add(one) != mn { return 80; }
    if mn.wrapping_sub(one) != mx { return 81; }
    if mx.wrapping_mul(id_u16(2)) != mx.wrapping_sub(one).wrapping_add(mx) { return 82; }
    if mn.wrapping_neg() != mn { return 83; }
    if one.wrapping_shl(16) != one || one.wrapping_shl(31) != one.wrapping_shl(15) { return 84; }
    if mn.wrapping_shr(31) != zero { return 85; }
    if mx.wrapping_mul(mx) != one { return 86; }
    if zero.wrapping_sub(mx).wrapping_neg() != mx { return 87; }
    0
}
#[inline(never)] fn id_u32(x: u32) -> u32 { x }
#[inline(never)]
fn check_u32() -> i32 {
    let mx = id_u32(u32::MAX); let mn = id_u32(u32::MIN); let one = id_u32(1); let zero = id_u32(0);
    if mx.wrapping_add(one) != mn { return 90; }
    if mn.wrapping_sub(one) != mx { return 91; }
    if mx.wrapping_mul(id_u32(2)) != mx.wrapping_sub(one).wrapping_add(mx) { return 92; }
    if mn.wrapping_neg() != mn { return 93; }
    if one.wrapping_shl(32) != one || one.wrapping_shl(63) != one.wrapping_shl(31) { return 94; }
    if mn.wrapping_shr(63) != zero { return 95; }
    if mx.wrapping_mul(mx) != one { return 96; }
    if zero.wrapping_sub(mx).wrapping_neg() != mx { return 97; }
    0
}
#[inline(never)] fn id_u64(x: u64) -> u64 { x }
#[inline(never)]
fn check_u64() -> i32 {
    let mx = id_u64(u64::MAX); let mn = id_u64(u64::MIN); let one = id_u64(1); let zero = id_u64(0);
    if mx.wrapping_add(one) != mn { return 100; }
    if mn.wrapping_sub(one) != mx { return 101; }
    if mx.wrapping_mul(id_u64(2)) != mx.wrapping_sub(one).wrapping_add(mx) { return 102; }
    if mn.wrapping_neg() != mn { return 103; }
    if one.wrapping_shl(64) != one || one.wrapping_shl(127) != one.wrapping_shl(63) { return 104; }
    if mn.wrapping_shr(127) != zero { return 105; }
    if mx.wrapping_mul(mx) != one { return 106; }
    if zero.wrapping_sub(mx).wrapping_neg() != mx { return 107; }
    0
}
#[inline(never)] fn id_u128(x: u128) -> u128 { x }
#[inline(never)]
fn check_u128() -> i32 {
    let mx = id_u128(u128::MAX); let mn = id_u128(u128::MIN); let one = id_u128(1); let zero = id_u128(0);
    if mx.wrapping_add(one) != mn { return 110; }
    if mn.wrapping_sub(one) != mx { return 111; }
    if mx.wrapping_mul(id_u128(2)) != mx.wrapping_sub(one).wrapping_add(mx) { return 112; }
    if mn.wrapping_neg() != mn { return 113; }
    if one.wrapping_shl(128) != one || one.wrapping_shl(255) != one.wrapping_shl(127) { return 114; }
    if mn.wrapping_shr(255) != zero { return 115; }
    if mx.wrapping_mul(mx) != one { return 116; }
    if zero.wrapping_sub(mx).wrapping_neg() != mx { return 117; }
    0
}
#[inline(never)] fn id_usize(x: usize) -> usize { x }
#[inline(never)]
fn check_usize() -> i32 {
    let mx = id_usize(usize::MAX); let mn = id_usize(usize::MIN); let one = id_usize(1); let zero = id_usize(0);
    if mx.wrapping_add(one) != mn { return 120; }
    if mn.wrapping_sub(one) != mx { return 121; }
    if mx.wrapping_mul(id_usize(2)) != mx.wrapping_sub(one).wrapping_add(mx) { return 122; }
    if mn.wrapping_neg() != mn { return 123; }
    if one.wrapping_shl(64) != one || one.wrapping_shl(127) != one.wrapping_shl(63) { return 124; }
    if mn.wrapping_shr(127) != zero { return 125; }
    if mx.wrapping_mul(mx) != one { return 126; }
    if zero.wrapping_sub(mx).wrapping_neg() != mx { return 127; }
    0
}
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let rs = [check_i8(), check_i16(), check_i32(), check_i64(), check_i128(), check_isize(),
              check_u8(), check_u16(), check_u32(), check_u64(), check_u128(), check_usize()];
    let mut i = 0;
    while i < 12 { if rs[i] != 0 { return rs[i]; } i += 1; }
    if id_i8(-128).wrapping_mul(id_i8(-1)) != -128 { return 130; }
    if id_u64(u64::MAX).wrapping_mul(id_u64(u64::MAX)) != 1 { return 131; }
    if id_i128(i128::MIN).wrapping_shr(127) != -1 { return 132; }
    if id_u128(1).wrapping_shl(127).wrapping_shr(126) != 2 { return 133; }
    0
}
