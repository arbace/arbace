// b150: core's const methods of an integer in a constant that is a pattern, and in a length; std's float constants as patterns (rust-takes-1224; rustc's output)
// expect: ready
// expect: prints 81 32 4 255 44 139 2 -32 2147483647 0 -32768 -128 3 16675 -4 1 4 12 9 -128 -128 -1 4 13330 72 32 16 6 5 4 4 3 200 128 1 32 1 3 9 ||
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
#[inline(never)] fn bb<T>(x: T) -> T { x }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i64) { unsafe { printf(c"%lld ".as_ptr() as *const u8, x); } }
static T: [u8; C0 as usize - 79] = [7; 9u8.isqrt() as usize - 1];
const C0: u32 = 3u32.pow(4);
const C1: i32 = 2i32.pow(5);
const C2: u8 = 250u8.wrapping_add(10);
const C3: u8 = 5u8.wrapping_sub(6);
const C4: i8 = 100i8.wrapping_mul(3);
const C5: u8 = 3u8.wrapping_pow(7);
const C6: u8 = 0x81u8.wrapping_shl(9);
const C7: i8 = i8::MIN.wrapping_shr(10);
const C8: i32 = i32::MAX.saturating_add(1);
const C9: u16 = 5u16.saturating_sub(9);
const C10: i16 = i16::MIN.saturating_mul(2);
const C11: i8 = (-3i8).saturating_pow(5);
const C12: u8 = 0x81u8.rotate_left(1);
const C13: u16 = 0x1234u16.rotate_right(4);
const C14: i32 = (-7i32).div_euclid(2);
const C15: i32 = (-7i32).rem_euclid(-2);
const C16: u32 = 7u32.div_ceil(2);
const C17: u32 = 9u32.next_multiple_of(4);
const C18: i64 = (-9i64).abs();
const C19: i8 = i8::MIN.wrapping_abs();
const C20: i8 = i8::MIN.wrapping_neg();
const C21: i16 = (-3i16).signum();
const C22: u32 = 17u32.isqrt();
const C23: u16 = 0x1234u16.swap_bytes();
const C24: u8 = 0x12u8.reverse_bits();
const C25: u32 = 17u32.next_power_of_two();
const C26: u32 = (-1i16).count_ones();
const C27: u32 = 5u8.count_zeros();
const C28: u32 = 5u8.leading_zeros();
const C29: u32 = 48i32.trailing_zeros();
const C30: u32 = 0xf1u8.leading_ones();
const C31: u32 = 7u64.trailing_ones();
const C32: u8 = (-100i8).abs_diff(100);
const C33: u8 = i8::MIN.unsigned_abs();
const C34: u8 = 1u8.saturating_pow(200);
struct L { a: [u8; 2usize.pow(3)], b: [u8; 10usize.next_multiple_of(4) + 9usize.isqrt()], c: [u8; (-9i32).unsigned_abs() as usize] }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(match bb(C0) { C0 => C0 as i64, _ => -999 });
    p(match bb(C1) { C1 => C1 as i64, _ => -999 });
    p(match bb(C2) { C2 => C2 as i64, _ => -999 });
    p(match bb(C3) { C3 => C3 as i64, _ => -999 });
    p(match bb(C4) { C4 => C4 as i64, _ => -999 });
    p(match bb(C5) { C5 => C5 as i64, _ => -999 });
    p(match bb(C6) { C6 => C6 as i64, _ => -999 });
    p(match bb(C7) { C7 => C7 as i64, _ => -999 });
    p(match bb(C8) { C8 => C8 as i64, _ => -999 });
    p(match bb(C9) { C9 => C9 as i64, _ => -999 });
    p(match bb(C10) { C10 => C10 as i64, _ => -999 });
    p(match bb(C11) { C11 => C11 as i64, _ => -999 });
    p(match bb(C12) { C12 => C12 as i64, _ => -999 });
    p(match bb(C13) { C13 => C13 as i64, _ => -999 });
    p(match bb(C14) { C14 => C14 as i64, _ => -999 });
    p(match bb(C15) { C15 => C15 as i64, _ => -999 });
    p(match bb(C16) { C16 => C16 as i64, _ => -999 });
    p(match bb(C17) { C17 => C17 as i64, _ => -999 });
    p(match bb(C18) { C18 => C18 as i64, _ => -999 });
    p(match bb(C19) { C19 => C19 as i64, _ => -999 });
    p(match bb(C20) { C20 => C20 as i64, _ => -999 });
    p(match bb(C21) { C21 => C21 as i64, _ => -999 });
    p(match bb(C22) { C22 => C22 as i64, _ => -999 });
    p(match bb(C23) { C23 => C23 as i64, _ => -999 });
    p(match bb(C24) { C24 => C24 as i64, _ => -999 });
    p(match bb(C25) { C25 => C25 as i64, _ => -999 });
    p(match bb(C26) { C26 => C26 as i64, _ => -999 });
    p(match bb(C27) { C27 => C27 as i64, _ => -999 });
    p(match bb(C28) { C28 => C28 as i64, _ => -999 });
    p(match bb(C29) { C29 => C29 as i64, _ => -999 });
    p(match bb(C30) { C30 => C30 as i64, _ => -999 });
    p(match bb(C31) { C31 => C31 as i64, _ => -999 });
    p(match bb(C32) { C32 => C32 as i64, _ => -999 });
    p(match bb(C33) { C33 => C33 as i64, _ => -999 });
    p(match bb(C34) { C34 => C34 as i64, _ => -999 });
    let l = L { a: [0; 8], b: [0; 15], c: [0; 9] };
    p((l.a.len() + l.b.len() + l.c.len()) as i64);
    p(match bb(f32::INFINITY) { f32::INFINITY => 1, _ => 0 });
    p(match bb(-1.0f64) { f64::NEG_INFINITY => 1, f64::MAX => 2, -1.0 => 3, _ => 0 });
    p(T.len() as i64 + T[1] as i64);
    unsafe { printf(c"|\n".as_ptr() as *const u8); }
    0
}
