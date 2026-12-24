// b124 (rust-front-diff-3-1223; rustc's output): the `break`s of a loop and of a labeled block coerce to the expected type, each its own function (was
// the first one's for both, in silence)
// expect: ready
// expect: prints 4 1 4 1 3|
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
fn id(x: i32) -> i32 { x }
fn id3(x: i32) -> i32 { x + 3 }
fn a(b: bool) -> i32 { let f: fn(i32) -> i32 = loop { if b { break id } break id3 }; f(1) }
fn c(b: bool) -> i32 { let f: fn(i32) -> i32 = 'a: { if b { break 'a id } id3 }; f(1) }
fn d(v: &[i32; 3], b: bool) -> usize { let s: &[i32] = loop { if b { break &[] } break v }; s.len() }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(argc: i32, _argv: *mut *mut i8) -> i32 {
    let t = argc == 1;
    printf(c"%d %d %d %d %d\n".as_ptr() as *mut i8, a(!t), a(t), c(!t), c(t), d(&[1, 2, 3], !t) as i32);
    0
}
