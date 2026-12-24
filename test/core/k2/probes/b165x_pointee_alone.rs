// b165x_pointee_alone (rust-unsize-run-1224): b165's fault planted (RF_FAULTS, rf-unsize-tail): the unsizing cast's struct tails not looked into: no vtable is found, and the cast is refused by name
// expect: line codegen refused (unsupported cast PointerCoercion(Unsize
#![feature(coerce_unsized, unsize)]
#![no_std]
#![no_main]
#![allow(warnings)]
use core::marker::{PhantomData, Unsize}; use core::ops::CoerceUnsized;
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i32) { unsafe { printf(c"%d ".as_ptr() as *const u8, x); } }
trait Up { fn u(&self) -> i32; } trait Tr: Up { fn t(&self) -> i32; }
struct A(i32); impl Up for A { fn u(&self) -> i32 { -self.0 } } impl Tr for A { fn t(&self) -> i32 { self.0 } } impl Drop for A { fn drop(&mut self) { p(100 + self.0) } }
#[repr(align(16))] struct Big(i32); impl Up for Big { fn u(&self) -> i32 { (self as *const Big as usize % 16) as i32 } } impl Tr for Big { fn t(&self) -> i32 { self.0 } }
#[repr(C)] struct C2<T: ?Sized> { a: u8, b: u16, t: T }
struct Deep<T: ?Sized>(u8, C2<T>);
#[repr(C)] struct Pk<T: ?Sized> { a: u8, t: T }
struct Ptr<'a, T: ?Sized>(*const T, PhantomData<&'a T>); impl<'a, T: ?Sized + Unsize<U>, U: ?Sized> CoerceUnsized<Ptr<'a, U>> for Ptr<'a, T> {}
// more than its pointer: the other fields copied
struct Tagged<'a, T: ?Sized> { n: u32, r: &'a T, m: u64 } impl<'a, T: ?Sized + Unsize<U>, U: ?Sized> CoerceUnsized<Tagged<'a, U>> for Tagged<'a, T> {}
fn d(x: &Deep<dyn Tr>) { p(x.0 as i32); p(x.1.a as i32); p(x.1.b as i32); unsafe { p(x.1.t.t()); p(x.1.t.u()); } }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    { d(&Deep(1, C2 { a: 2, b: 3, t: A(4) })); d(&Deep(5, C2 { a: 6, b: 7, t: Big(8) })); }
    { let k: &Pk<dyn Tr> = &Pk { a: 9, t: A(10) }; p(k.a as i32); p(k.t.t()); }
    { let a = Big(11); let q: Ptr<dyn Tr> = Ptr(&a, PhantomData); p(unsafe { &*q.0 }.t()); let q: Ptr<dyn Up> = q; p(unsafe { &*q.0 }.u()); }
    { let mut b = C2 { a: 1, b: 2, t: Big(12) }; let m: &mut C2<dyn Tr> = &mut b; m.b = 13; p(m.b as i32); p(m.t.t()); let u: &C2<dyn Up> = m; p(u.t.u()); }
    unsafe { printf(c"\n".as_ptr() as *const u8); }
    0
}
