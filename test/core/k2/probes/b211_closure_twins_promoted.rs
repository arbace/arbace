// b211 (rust-closure-layout-1224, abe5007's finding; rustc's output): two closures of one macro print alike and capture a u8 and a
// u64: a promoted Option of each, and a structure's offset past it, by its own layout; and a generic function's closure at u8 and i64
// expect: ready
// expect: prints 2 3 2 16 7003 7024 2 7003 16 7024|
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
macro_rules! cl { ($v:expr) => {{ let v = $v; move |x: i32| v as i32 + x }} }
fn none<F: 'static>(_: &F) -> &'static Option<F> { &None }
fn sz<F: 'static>(_: &'static Option<F>) -> i32 { core::mem::size_of::<Option<F>>() as i32 }
#[repr(C)] struct P<F>(u8, Option<F>, u8);
fn at<F: 'static>(_: &F) -> i32 { let p: &'static P<F> = &P(1, None, 7); ((&p.2 as *const u8 as usize) - (p as *const P<F> as usize) + p.2 as usize * 1000) as i32 }
fn g<T: Copy + Into<i64> + 'static>(t: T) -> (i32, i32) { let c = move |x: i32| { let y: i64 = t.into(); y as i32 + x }; (sz(none(&c)), at(&c)) }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    let (a, b) = (cl!(1u8), cl!(2u64));
    let (p, q) = (g(1u8), g(2i64));
    printf(c"%d %d %d %d %d %d %d %d %d %d\n".as_ptr() as *mut i8, a(1), b(1), sz(none(&a)), sz(none(&b)), at(&a), at(&b), p.0, p.1, q.0, q.1);
    0
}
