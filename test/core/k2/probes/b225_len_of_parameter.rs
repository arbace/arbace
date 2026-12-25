// b225 (rust-small-consts-1225; rustc: a constant expression depends on a generic parameter): a length by a parameter's constant
// expect: failed mono: an array's length
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i64) { unsafe { printf(c"%lld ".as_ptr() as *const u8, x); } }
trait T { const A: [u8; 4]; } struct Y; impl T for Y { const A: [u8; 4] = [0; 4]; }
fn f<X: T>() -> usize { let a = [0u8; X::A.len()]; a.len() }
#[unsafe(no_mangle)]
pub extern "C" fn main(c: i32, _v: *const *const u8) -> i32 { p(f::<Y>() as i64); 0 }
