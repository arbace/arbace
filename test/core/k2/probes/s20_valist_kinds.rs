#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// s20 (G6): C-variadic definitions as c2r prints them. next_arg of each type c2r reads (c_int, c_uint, c_long, c_ulong,
// c_longlong, c_double, pointers); the callers' arguments promoted as C promotes them, the casts written (rustc refuses f32 and
// the integers narrower than c_int to a variadic, E0617); a VaList passed to a Rust function and to an `extern "C"` one by
// value (C's va_list parameter); va_copy as VaList's clone, the copy read without moving the original. The code the first
// failing check.
use core::ffi::{c_char, c_double, c_int, c_long, c_longlong, c_uint, c_ulong, VaList};

#[unsafe(no_mangle)]
pub unsafe extern "C" fn kinds(n: c_int, mut ap: ...) -> c_int {
    if n != 8 { return 10; }
    let a = unsafe { ap.next_arg::<c_int>() };
    let b = unsafe { ap.next_arg::<c_uint>() };
    let c = unsafe { ap.next_arg::<c_long>() };
    let d = unsafe { ap.next_arg::<c_ulong>() };
    let e = unsafe { ap.next_arg::<c_longlong>() };
    let f = unsafe { ap.next_arg::<c_double>() };
    let p = unsafe { ap.next_arg::<*const c_char>() };
    let q = unsafe { ap.next_arg::<*mut c_int>() };
    if a != -7 { return 11; }
    if b != 4000000000 { return 12; }
    if c != -5000000000 { return 13; }
    if d != 18000000000000000000 { return 14; }
    if e != -9000000000000000000 { return 15; }
    if f != 2.5 { return 16; }
    if unsafe { *p.wrapping_add(1) } != 105 { return 17; }
    unsafe { *q = a; }
    0
}

// C's default argument promotions: char, short and their unsigned kinds to int, float to double
#[unsafe(no_mangle)]
pub unsafe extern "C" fn promoted(n: c_int, mut ap: ...) -> c_int {
    let mut s: c_int = n;
    let mut i = 0;
    while i < 4 { s = s.wrapping_mul(100).wrapping_add(unsafe { ap.next_arg::<c_int>() }); i += 1; }
    let x = unsafe { ap.next_arg::<c_double>() };
    if x != 0.75 { return -1; }
    s
}

unsafe fn vsum(n: c_int, mut ap: VaList) -> c_long {
    let mut s: c_long = 0; let mut i = 0;
    while i < n { s = s.wrapping_add(unsafe { ap.next_arg::<c_long>() }); i += 1; }
    s
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn vsum_c(n: c_int, mut ap: VaList) -> c_long {
    let mut s: c_long = 0; let mut i = 0;
    while i < n { s = s.wrapping_add(unsafe { ap.next_arg::<c_long>() }.wrapping_mul(2)); i += 1; }
    s
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn copies(n: c_int, mut ap: ...) -> c_long {
    let ap2 = ap.clone();
    let s1 = unsafe { vsum(n, ap2) };
    let s2 = unsafe { vsum_c(n, ap.clone()) };
    let first = unsafe { ap.next_arg::<c_long>() };
    let mut ap3 = ap.clone();
    let second = unsafe { ap3.next_arg::<c_long>() };
    let second_again = unsafe { ap.next_arg::<c_long>() };
    if second != second_again { return -1; }
    s1 * 1000000 + s2 * 1000 + first * 10 + second
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    let mut out: c_int = 0;
    let s = c"hi";
    let k = unsafe { kinds(8, -7 as c_int, 4000000000u32 as c_uint, -5000000000i64 as c_long, 18000000000000000000u64 as c_ulong,
                           -9000000000000000000i64 as c_longlong, 2.5f32 as c_double, s.as_ptr(), &raw mut out) };
    if k != 0 { return k; }
    if out != -7 { return 2; }
    let c: i8 = -3; let uc: u8 = 200; let sh: i16 = -12; let us: u16 = 60000; let fl: f32 = 0.75;
    let p = unsafe { promoted(1, c as c_int, uc as c_int, sh as c_int, us as c_int, fl as c_double) };
    if p != ((100 - 3) * 100 + 200) * 100 * 100 - 12 * 100 + 60000 { return 3; }
    let t = unsafe { copies(3, 1 as c_long, 2 as c_long, 3 as c_long) };
    if t != 6 * 1000000 + 12 * 1000 + 1 * 10 + 2 { return 4; }
    0
}
