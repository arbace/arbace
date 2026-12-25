// b214 (rust-const-stale-1225; rustc's output): what a static's initializer reads through a pointer: a field by its reference, an element of an array
// by a pointer into it, a local borrowed anew at each turn of a loop, and one written again when no pointer to it lives
// expect: ready
// expect: prints 9 6 6 15 30 10 5 |
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i32) { unsafe { printf(c"%d ".as_ptr() as *const u8, x); } }
const fn second(s: &(i32, i32)) -> i32 { let r = &s.1; *r }
static A: i32 = second(&(7, 9));
static B: i32 = { let mut i = 0; let mut s = 0; while i < 4 { let r = &i; s += *r; i += 1; } s };
const fn get(r: &i32) -> i32 { *r }
static C: i32 = { let mut i = 0; let mut s = 0; while i < 4 { s += get(&i); i += 1; } s };
static D: i32 = { let mut x = 1; let a = get(&x); x = 5; a * 10 + get(&x) };
static E: i32 = { let a = [10, 20, 30]; let p = &raw const a as *const i32; unsafe { *p.wrapping_add(2) } };
static F: i32 = { let a = [10, 20, 30]; let p = &raw const a as *const i32; unsafe { *p } };
struct S { a: u8, b: i32 }
const fn b_of(s: &S) -> &i32 { &s.b }
static G: i32 = { let r = b_of(&S { a: 1, b: 5 }); *r };
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(A); p(B); p(C); p(D); p(E); p(F); p(G);
    unsafe { printf(c"\n".as_ptr() as *const u8); }
    0
}
