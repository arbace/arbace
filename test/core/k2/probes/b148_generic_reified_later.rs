// b148 (rust-front-diff-4-1224, a29f9's M1; rustc's output): a generic function made a pointer out of a local is an instance to build too
// expect: ready
// expect: prints 5 8 4 3 7|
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
fn gn<T: Copy>(x: T) -> T { x }
fn sz<T>(n: usize) -> usize { n + core::mem::size_of::<T>() }
fn pick<T: Copy + 'static>(b: bool) -> fn(T) -> T { let g = gn::<T>; let h = |x: T| x; if b { g } else { h } }
fn sized(b: bool) -> fn(usize) -> usize { if b { sz::<u8> } else { sz::<u32> } }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(argc: i32, _argv: *mut *mut i8) -> i32 {
    let t = argc == 1;
    let g = gn::<i32>; let f: fn(i32) -> i32 = g;
    printf(c"%d %d %d %d %d\n".as_ptr() as *mut i8, f(5), sized(t)(7) as i32, sized(!t)(0) as i32, pick::<u8>(t)(3) as i32, pick::<i64>(!t)(7) as i32);
    0
}
