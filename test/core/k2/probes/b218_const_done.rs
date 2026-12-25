// b218 (rust-const-stale-1225; rustc's output): a local written again when the pointer to it is still in its scope but read no more, in a line and in
// a loop
// expect: ready
// expect: prints 12 6 6 8 172 |
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i32) { unsafe { printf(c"%d ".as_ptr() as *const u8, x); } }
const unsafe fn ext<'a>(q: &i32) -> &'a i32 { unsafe { &*(q as *const i32) } }
static A: i32 = { let mut x = 1; let p = &raw const x; let y = unsafe { *p }; x = 2; y * 10 + x };
static B: i32 = { let mut i = 0; let mut s = 0; while i < 4 { let p = &raw const i; s += unsafe { *p }; i += 1; } s };
static C: i32 = { let mut i = 0; let mut s = 0; while i < 4 { let r = unsafe { ext(&i) }; s += *r; i += 1; } s };
static D: i32 = { let n = "abc"; let mut x = 1; let r = &x; let y = *r; x = 4; y + x + n.len() as i32 };
static E: i32 = { let mut x = 1; let y = 7; let mut p = &raw const x; let a = unsafe { *p }; p = &raw const y; x = 2; a * 100 + unsafe { *p } * 10 + x };
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(A); p(B); p(C); p(D); p(E);
    unsafe { printf(c"\n".as_ptr() as *const u8); }
    0
}
