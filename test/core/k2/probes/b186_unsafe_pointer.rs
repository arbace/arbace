// b186 (rust-silent-3-1224; rustc's output): a safe function pointer as an unsafe one, by a `let`, an `as` and an argument, and a closure
// called once that writes through a `&mut` it borrows
// expect: ready
// expect: prints 2 3 4 5 9 |
#![no_std]
#![no_main]
#![allow(warnings)]
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
macro_rules! p { ($e:expr) => { unsafe { printf(b"%d \0".as_ptr(), $e as i32) } } }
fn one(x: i32) -> i32 { x + 1 }
extern "C" fn two(x: i32) -> i32 { x + 2 }
fn call(f: unsafe fn(i32) -> i32, x: i32) -> i32 { unsafe { f(x) } }
fn once(f: impl FnOnce()) { f() }
fn add(v: &mut i32) { once(|| { once(|| *v += 4); }); }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    let p: fn(i32) -> i32 = one;
    let q: extern "C" fn(i32) -> i32 = two;
    let a: unsafe fn(i32) -> i32 = p;
    let b = q as unsafe extern "C" fn(i32) -> i32;
    let c: fn(_) -> _ = p;
    let mut n = 5;
    add(&mut n);
    p!(unsafe { a(1) }); p!(unsafe { b(1) }); p!(call(p, 3)); p!(c(4)); p!(n);
    unsafe { printf(b"\n\0".as_ptr()) };
    0
}
