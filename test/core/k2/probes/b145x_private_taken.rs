// expect: refused E0616
// rust-silent-1224: the private one taken (rf-private-fields): the body's own check says so, before it `1 2` was printed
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
