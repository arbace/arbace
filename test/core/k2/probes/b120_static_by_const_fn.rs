// b120 (rust-front-diff-3-1223; rustc's output): a static whose value a const fn's call gives: scalars, arrays, tuples, structs, enums with
// a payload, an associated constant, a loop in its block, another static's address
// expect: ready
// expect: prints 26|29762 57290042 -1|155 1 7|7 21 7|4 12|1 9 2 1 1923|64 6|65535 5|12 21 64|
#![no_std]
#![no_main]
#![allow(warnings)]
unsafe extern "C" {
    fn abort() -> !;
    fn printf(_: *mut i8, ...) -> i32;
}
#[panic_handler]
fn c2r_panic(_: &core::panic::PanicInfo) -> ! {
    unsafe { abort() }
}
const fn f(a: i64, n: u32) -> i64 { let mut r = a; let mut i = 0; while i < n { r = r.wrapping_mul(31) ^ i as i64; i += 1; } r }
const fn sq(a: i32) -> i32 { a * a }
struct Pt { x: i32, y: u16, z: [u8; 3] }
impl Pt { const fn new(x: i32) -> Pt { Pt { x, y: x as u16 * 3, z: [x as u8; 3] } } const ORIGIN: Pt = Pt::new(4); }
enum Sh { Un, Sq(u32), Re { w: u8, h: Option<i64> } }
static A0: i32 = sq(5) + 1;
static A1: [i64; 3] = [f(1, 3), f(2, 5), -1];
static A2: (i64, Option<u8>) = (f(5, 1), Some(7));
static A3: Pt = Pt::new(7);
static A4: Pt = Pt::ORIGIN;
static A5: [Sh; 3] = [Sh::Sq(sq(3) as u32), Sh::Un, Sh::Re { w: 1, h: Some(f(2, 2)) }];
static A6: fn(i32) -> i32 = sq;
static A7: &[u16] = &[1, 2 + 3, u16::MAX];
static mut B0: u32 = { let mut i = 0u32; while i < 10 { i += 3; } i };
static B1: &Pt = &A3;
static B2: usize = core::mem::size_of::<Pt>() * 4 + A7L;
const A7L: usize = [0u8; sq(2) as usize].len() * 4;
fn p(v: *const u8) {}
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(argc: i32, _argv: *mut *mut i8) -> i32 {
    let o = argc as usize - 1;
    printf(c"%d\n".as_ptr() as *mut i8, A0);
    printf(c"%lld %lld %lld\n".as_ptr() as *mut i8, A1[o], A1[o + 1], A1[o + 2]);
    printf(c"%lld %d %d\n".as_ptr() as *mut i8, A2.0, match A2.1 { Some(_) => 1i32, None => 0 }, match A2.1 { Some(b) => b as i32, None => 0 });
    printf(c"%d %d %d\n".as_ptr() as *mut i8, A3.x, A3.y as i32, A3.z[o + 2] as i32);
    printf(c"%d %d\n".as_ptr() as *mut i8, A4.x, A4.y as i32);
    printf(c"%d %d %d %d %lld\n".as_ptr() as *mut i8, match A5[o] { Sh::Un => 0i32, Sh::Sq(_) => 1, _ => 2 }, match A5[o] { Sh::Sq(n) => n, _ => 0 }, match A5[o + 2] { Sh::Re { .. } => 2i32, _ => 0 },
        match A5[o + 2] { Sh::Re { w, .. } => w as i32, _ => 0 }, match A5[o + 2] { Sh::Re { h: Some(h), .. } => h, _ => 0 });
    printf(c"%d %d\n".as_ptr() as *mut i8, A6(8), A7[o + 1] as i32 + o as i32 + 1);
    printf(c"%d %d\n".as_ptr() as *mut i8, A7[o + 2] as i32, A7[o + 1] as i32);
    B0 += 0;
    printf(c"%d %d %d\n".as_ptr() as *mut i8, B0, B1.y as i32, B2 as i32 + 0);
    0
}
