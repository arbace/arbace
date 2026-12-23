// b49 (rust-front-left-1223; cl1.c's print, gcc's output): two guards of closures in one function, one struct's drop glue at two
// closures of it: "unknown global", the glue, before
// expect: ready
// expect: prints out 4|out 5|5|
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
mod c2r_rt {
    pub struct Cleanup<F: FnMut()>(pub F);
    impl<F: FnMut()> Drop for Cleanup<F> {
        fn drop(&mut self) { (self.0)(); }
    }
}
unsafe extern "C" fn out(p: *mut i32) {
    unsafe { printf(b"out %d\n\0".as_ptr() as *mut i8, *p); }
}
unsafe extern "C" fn cl(k: i32) -> i32 {
    unsafe {
        let mut a: i32 = k;
        let _c2r_g1 = { let c2r_p1 = &raw mut a; c2r_rt::Cleanup(move || { out(c2r_p1); }) };
        let mut z: i32 = 4;
        let _c2r_g2 = { let c2r_p2 = &raw mut z; c2r_rt::Cleanup(move || { out(c2r_p2); }) };
        a = a + z;
        return a;
    }
}
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    unsafe { printf(b"%d\n\0".as_ptr() as *mut i8, cl(1)); }
    0
}
