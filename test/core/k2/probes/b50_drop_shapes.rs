// b50 (rust-front-left-1223; rustc's output): drop glue with no record: cl2.c's inner scope, a guard hoisted as an Option and ended by `= None`
// (c2r's dispatch tier), a return in a loop, a plain struct's own Drop, a struct and an enum whose fields drop, a tuple, an array,
// a generic guard at two types, a closure that owns a guard, one moved into a function
// expect: ready
// expect: prints out 4|out 5|5|out 11|out 21|21|out 20|out 21|out 32|out 30|out 31|out 40|out 41|out 50|out 51|out 52|out 61|out 60|in|out 70|after|out 80|dropped|out 90|out 91|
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
unsafe extern "C" fn inner(k: i32) -> i32 {
    unsafe {
        let mut a: i32 = k;
        let _c2r_g1 = { let c2r_p1 = &raw mut a; c2r_rt::Cleanup(move || { out(c2r_p1); }) };
        {
            let mut z: i32 = 4;
            let _c2r_g2 = { let c2r_p2 = &raw mut z; c2r_rt::Cleanup(move || { out(c2r_p2); }) };
            a = a + z;
        }
        return a;
    }
}
unsafe extern "C" fn hoisted(k: i32) -> i32 {
    unsafe {
        let mut a: i32 = k;
        let mut _c2r_g1 = None;
        let mut i: i32 = 0;
        while i < 3 {
            a = a + 10;
            _c2r_g1 = Some({ let c2r_p1 = &raw mut a; c2r_rt::Cleanup(move || { out(c2r_p1); }) });
            if i == 1 { return a; }
            _c2r_g1 = None;
            i = i + 1;
        }
        a
    }
}
struct Own(i32);
impl Drop for Own { fn drop(&mut self) { unsafe { out(&raw mut self.0); } } }
struct Both { x: Own, n: i32, y: Own }
enum Kind { One(Own), Two { a: Own, b: Own }, Empty }
trait Num: Copy { fn num(self) -> i32; }
impl Num for u8 { fn num(self) -> i32 { self as i32 } }
impl Num for i16 { fn num(self) -> i32 { self as i32 } }
struct Gen<T: Num>(T);
impl<T: Num> Drop for Gen<T> { fn drop(&mut self) { let mut v: i32 = self.0.num(); unsafe { out(&raw mut v); } } }
fn take(o: Own) {}
fn call(f: impl FnOnce()) { f() }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    unsafe {
        printf(b"%d\n\0".as_ptr() as *mut i8, inner(1));
        printf(b"%d\n\0".as_ptr() as *mut i8, hoisted(1));
        { let b = Both { x: Own(20), n: 1, y: Own(21) }; }
        { let k = Kind::Two { a: Own(30), b: Own(31) }; let l = Kind::One(Own(32)); let m = Kind::Empty; }
        { let t = (Own(40), 1u8, Own(41)); }
        { let r = [Own(50), Own(51), Own(52)]; }
        { let g = Gen(60u8); let h = Gen(61i16); }
        { let o = Own(70); call(move || { let p = &o; printf(b"in\n\0".as_ptr() as *mut i8); }); printf(b"after\n\0".as_ptr() as *mut i8); }
        { let o = Own(80); take(o); printf(b"dropped\n\0".as_ptr() as *mut i8); }
        { let mut o = Own(90); o = Own(91); }
    }
    0
}
