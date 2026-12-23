// b99 (rust-diff-1223; rustc's output): closures reified as function pointers, called through arrays, locals and a struct's field, and a
// closure as `&dyn Fn` (were refused: a local instance not collected, the shims' own)
// expect: ready
// expect: prints 45 16 34 12 77 3 12 
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! {
    loop {}
}
unsafe extern "C" {
    fn printf(f: *const u8, ...) -> i32;
}
fn p(x: i64) {
    unsafe {
        printf(c"%lld ".as_ptr() as *const u8, x);
    }
}
struct S { f: fn(i64, i64) -> i64, d: fn() }
fn ap(f: fn(i64) -> i64, x: i64) -> i64 { f(x) }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    let t: [fn(i64) -> i64; 2] = [|x| x + 5, |x| x * 8];
    p(t[0](t[1](5)));
    p(t[1](2));
    let f = |a: i64, b: i64| a * 10 + b;
    let s = S { f, d: || p(77) };
    p((s.f)(3, 4));
    p(f(1, 2));
    (s.d)();
    p(ap(|x| x - 1, 4));
    let b = 8;
    let g = |x: i64| b + x;
    let d: &dyn Fn(i64) -> i64 = &g;
    p(d(4));
    0
}
