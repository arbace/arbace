// b192 (rust-silent-5-1224; rustc's output): `S { a, .. } = v`, an array's element named in a closure, a function item as a number and as a
// raw pointer, a method by value of a trait whose supertrait asks Self: Sized
// expect: ready
// expect: prints 7 9 3 2 1 5 1 8 |
#![no_std]
#![no_main]
#![allow(warnings)]
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
macro_rules! p { ($e:expr) => { unsafe { printf(b"%d \0".as_ptr(), $e as i32) } } }
struct S { a: i32, b: u8 }
fn assign(v: S) -> i32 { let mut a = 1; S { a, .. } = v; S { .. } = S { a, b: 1 }; a }
fn index(z: [i32; 3], i: usize) -> i32 { let f = || { let _ = z[1]; let _ = z[i]; 9 }; f() }
fn slice(z: &[u8]) -> usize { let f = || { let _ = z[0]; z.len() }; f() }
fn g(x: i32) -> i32 { x * 2 }
fn call(a: usize) -> i32 { let f: fn(i32) -> i32 = unsafe { core::mem::transmute(a) }; f(1) }
trait T: Clone { fn v(&self) -> i32; fn t(self) -> i32 { self.v() } }
impl T for i32 { fn v(&self) -> i32 { *self } }
struct D<K, I: Iterator<Item = K>>(I);
fn first<K, I: Iterator<Item = K>>(mut d: D<K, I>) -> Option<K> { d.0.next() }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    p!(assign(S { a: 7, b: 2 }));
    p!(index([1, 2, 3], 2));
    p!(slice(&[1, 2, 3]));
    p!(call(g as usize));
    p!(g as *const () as usize == g as usize);
    p!(T::t(5));
    p!(printf as *const u8 as usize != 0);
    p!(match first(D(8..9)) { Some(x) => x, None => 0 });
    unsafe { printf(b"\n\0".as_ptr()) };
    0
}
