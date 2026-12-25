// b232 (rust-small-consts-2-1225; rustc: generic parameters may not be used in const operations): the length by a constant of a type that a parameter is written in
// expect: failed mono: an array's length
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i64) { unsafe { printf(c"%lld ".as_ptr() as *const u8, x); } }
struct W<const N: usize>; impl<const N: usize> W<N> { const C: [u8; 4] = [0; 4]; } fn g<const N: usize>() -> usize { let a = [0u8; W::<N>::C.len()]; a.len() }
#[unsafe(no_mangle)]
pub extern "C" fn main(c: i32, _v: *const *const u8) -> i32 { p(g::<2>() as i64); unsafe { printf(c"\n".as_ptr() as *const u8); } 0 }
