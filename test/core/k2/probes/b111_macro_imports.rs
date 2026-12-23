// b111 (rust-diff-1223; rustc's output; rust-traits-1223's program): a macro called twice in one function, the type's name in it another type at
// each call by a block's import (was the last call's for both, in silence)
// expect: ready
// expect: prints 12 12|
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
mod a { pub struct S; impl S { pub fn v() -> i32 { 1 } } pub mod b { pub struct S; impl S { pub fn v() -> i32 { 2 } } } }
use a::S;
macro_rules! mm { ($t:ident) => { $t::v() }; }
macro_rules! mn { () => { S::v() }; }
fn f() -> i32 { mm!(S) * 10 + { use a::b::S; mm!(S) } }
fn g() -> i32 { mn!() * 10 + { use a::b::S; mn!() } }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    printf(c"%d %d\n".as_ptr() as *mut i8, f(), g());
    0
}
