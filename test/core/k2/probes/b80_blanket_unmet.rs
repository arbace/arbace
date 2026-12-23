// b80 (rust-traits-1223; rustc's output): a blanket impl whose bound a type parameter does not meet gives it nothing: the next step's
// trait is taken, by a call, a path, within another type, in a closure
// expect: ready
// expect: prints 1 1 1 1 1 2|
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
trait M1 {}
trait M2 {}
impl M1 for u16 {}
impl M2 for u16 {}
struct V<T>(T);
impl<T: M1> M1 for V<T> {}
impl<T: M2> M2 for V<T> {}
trait Al { fn s(self) -> i32; fn mk() -> i32; }
trait Sh { fn s(&self) -> i32; fn mk() -> i32; }
impl<T: M2> Al for T { fn s(self) -> i32 { 2 } fn mk() -> i32 { 2 } }
impl<T: M1> Sh for T { fn s(&self) -> i32 { 1 } fn mk() -> i32 { 1 } }
fn a<T: M1>(t: T) -> i32 { t.s() }
fn b<T: M1>(t: V<T>) -> i32 { t.s() }
fn c<T: M1>() -> i32 { T::mk() }
fn d<T: M1>() -> i32 { V::<T>::mk() }
fn e<T: M1>(t: T) -> i32 { let g = move || t.s(); g() }
fn f<T: M2>(t: T) -> i32 { t.s() }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    printf(c"%d %d %d %d %d %d\n".as_ptr() as *mut i8, a(1u16), b(V(1u16)), c::<u16>(), d::<u16>(), e(1u16), f(1u16));
    0
}
