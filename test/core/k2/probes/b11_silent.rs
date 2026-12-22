#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// b11 (item 312): what the mutability check must leave alone, each place mutable (or not judged): a `static mut` borrowed
// mutably and assigned, its field and element; `&raw const` and a read of an immutable static; a `let mut` local and its
// field; a `mut` parameter; `&mut *r` of an immutable `&mut` binding and `&raw mut *p` of an immutable `*mut` binding (a
// deref's place); a `for` loop's iterator (`next(&mut iter)`, its binding `mut`); a `let` without an initializer assigned
// once; a closure capturing a `let mut` by mutable reference; a match arm's `mut` binding. rustc 1.99.1 builds it.
// expect: ready
#[repr(C)]
struct Pair { a: i32, b: i32 }
static mut M: i32 = 3;
static mut MP: Pair = Pair { a: 1, b: 2 };
static mut MA: [i32; 3] = [1, 2, 3];
static K: i32 = 5;
#[inline(never)]
fn bump(mut x: i32) -> i32 { let p = &raw mut x; unsafe { *p += 1; } x }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 {
    let pm = &raw mut M;
    unsafe { *pm += 1; M += 1; MP.a = 7; MA[1] = 9; }
    let pf = unsafe { &raw mut MP.b };
    let pe = unsafe { &raw mut MA[2] };
    unsafe { *pf += 1; *pe += 1; }
    let pk = &raw const K;
    let mut s = Pair { a: 1, b: 2 };
    let ps = &raw mut s.a;
    unsafe { *ps = 3; }
    let mut y = 10;
    let r = &mut y;
    let rr = &mut *r;
    *rr += 1;
    let p: *mut i32 = &raw mut y;
    let q = unsafe { &raw mut *p };
    unsafe { *q += 1; }
    let mut t = 0;
    for i in 0..4 { t += i; }
    let d;
    d = 2;
    let mut c = 0;
    let mut add = |v: i32| c += v;
    add(3);
    let m = match argc { mut v => { v += 1; v } };
    let sum = unsafe { M + MP.a + MP.b + MA[1] + MA[2] + *pk } + s.a + y + t + d + c + m + bump(1);
    // 5 + 7 + 3 + 9 + 4 + 5 + 3 + 12 + 6 + 2 + 3 + (argc + 1) + 2
    if sum == 62 + argc { 0 } else { 1 }
}
