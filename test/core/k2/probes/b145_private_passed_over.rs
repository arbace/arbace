// expect: ready
// expect: prints 7 9|
// rust-silent-1224: `w.v` of a W whose own `v` is private: its Deref target's
#![no_std]
#![no_main]
use core::ops::Deref;
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
pub struct N { pub v: i32, pub w: i32 }
mod m {
    pub struct W { v: i32, w: i32, n: super::N }
    impl W { pub fn new() -> W { W { v: 1, w: 2, n: super::N { v: 7, w: 9 } } } pub fn sum(&self) -> i32 { self.v + self.w } }
    impl core::ops::Deref for W { type Target = super::N; fn deref(&self) -> &super::N { &self.n } }
}
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    let w = m::W::new();
    if w.sum() != 3 { return 1; }
    unsafe { printf(b"%d %d\n\0".as_ptr(), w.v, w.w) };
    0
}
