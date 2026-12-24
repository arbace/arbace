// b164_object_tails (rust-unsize-run-1224): a struct whose last field is a trait object: the field's place by the vtable's alignment; a program's own pointer and a cell of its own inside it unsized
// expect: ready
// expect: prints 1 2 102 3 4 5 2 7 9 11 |
#![feature(coerce_unsized, unsize)]
#![no_std]
#![no_main]
#![allow(warnings)]
use core::marker::Unsize; use core::ops::CoerceUnsized;
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; fn malloc(n: usize) -> *mut u8; fn free(p: *mut u8); }
fn p(x: i32) { unsafe { printf(c"%d ".as_ptr() as *const u8, x); } }
trait Tr { fn t(&self) -> i32; fn set(&mut self, k: i32) {} }
struct A(i32); impl Tr for A { fn t(&self) -> i32 { self.0 } fn set(&mut self, k: i32) { self.0 = k } } impl Drop for A { fn drop(&mut self) { p(100 + self.0) } }
#[repr(align(32))] struct Big(u8, i32); impl Tr for Big { fn t(&self) -> i32 { self.1 } }
struct W<T: ?Sized> { a: u8, t: T }
// the tail's place, by the alignment in its vtable
fn w1(w: &W<dyn Tr>) { p(w.a as i32); p(w.t.t()); }
struct In<T: ?Sized> { n: usize, v: T }
struct RC<T: ?Sized> { b: usize, v: T } impl<T> RC<T> { fn new(t: T) -> RC<T> { RC { b: 0, v: t } } } impl<T: ?Sized> RC<T> { fn as_ptr(&self) -> *mut T { &raw const self.v as *mut T } }
struct Own<T: ?Sized>(*mut In<T>);
impl<T: ?Sized + Unsize<U>, U: ?Sized> CoerceUnsized<Own<U>> for Own<T> {}
impl<T> Own<T> { fn new(v: T) -> Self { unsafe { let q = malloc(core::mem::size_of::<In<T>>()) as *mut In<T>; q.write(In { n: 1, v }); Own(q) } } }
impl<T: ?Sized> core::ops::Deref for Own<T> { type Target = T; fn deref(&self) -> &T { unsafe { &(*self.0).v } } }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    { w1(&W { a: 1, t: A(2) }); w1(&W { a: 3, t: Big(0, 4) });
    let o: Own<dyn Tr> = Own::new(A(5)); p(o.t()); let q: Own<[i32]> = Own::new([6, 7]); p(q.len() as i32); p(q[1]);
    { let r: Own<RC<dyn Tr>> = Own::new(RC::new(A(8))); unsafe { (*r.as_ptr()).set(9); } p(unsafe { &*r.as_ptr() }.t()); }
    let c: &RC<dyn Tr> = &RC::new(Big(1, 11)); p(unsafe { &*c.as_ptr() }.t()); }
    unsafe { printf(c"\n".as_ptr() as *const u8); }
    0
}
