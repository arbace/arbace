// t59 (rust-ctor-cast-1224): a closure in a generic item, at two instances: called, given to a generic function, reified, its layout, its
// upvars, an object's. rustc prints the two types alike, and what the build kept by the text was the last one's: one instance's shim
// called the other's closure, in silence. rustc 1.99.1's program ends in 0
// expect: status 0
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
trait Z { fn z(&self) -> i32; }
struct A(i32);
struct B(u8, i32);
impl Z for A { fn z(&self) -> i32 { self.0 } }
impl Z for B { fn z(&self) -> i32 { self.1 * 100 } }
fn ap<F: Fn(i32) -> i32>(f: F, x: i32) -> i32 { f(x) }
fn once<F: FnOnce() -> i32>(f: F) -> i32 { f() }
fn g<const K: i32>(x: i32) -> i32 { let f = |y: i32| y * K; f(x) }
fn h<const K: i32>(x: i32) -> i32 { ap(|y| y * K, x) }
fn hp<const K: i32>(x: i32) -> i32 { let p: fn(i32) -> i32 = |y| y * K; p(x) }
fn t<T: Z>(v: T) -> i32 { let f = || v.z(); f() + f() }
fn o<T: Z>(v: T) -> i32 { once(move || v.z()) }
fn d<const K: i32>(x: i32) -> i32 { let f: &dyn Fn(i32) -> i32 = &|y| y * K; f(x) }
fn r<F: Fn(i32) -> i32>(x: i32) -> fn(i32) -> i32 { fn q<F>(x: i32) -> i32 { x + core::mem::size_of::<F>() as i32 } q::<F> }
fn of<F: Fn(i32) -> i32>(_: &F) -> fn(i32) -> i32 { fn q<F>(x: i32) -> i32 { x + core::mem::size_of::<F>() as i32 } q::<F> }
fn s<T: Copy>(v: T, x: i32) -> i32 { let c = move |y: i32| { let _w = v; y }; of(&c)(x) }
#[unsafe(no_mangle)]
pub extern "C" fn main(c: i32, _v: *const *const u8) -> i32 {
    if g::<6>(c) != 6 { return 1; }
    if g::<-3>(c) != -3 { return 2; }
    if h::<6>(c) != 6 { return 3; }
    if h::<-3>(c) != -3 { return 4; }
    if hp::<6>(c) != 6 { return 5; }
    if hp::<-3>(c) != -3 { return 6; }
    if t(A(c)) != 2 { return 7; }
    if t(B(9, c)) != 200 { return 8; }
    if o(A(c)) != 1 { return 9; }
    if o(B(9, c)) != 100 { return 10; }
    if d::<6>(c) != 6 { return 11; }
    if d::<-3>(c) != -3 { return 12; }
    if s(1u8, c) != 2 { return 13; }
    if s(1u64, c) != 9 { return 14; }
    0
}
