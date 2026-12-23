// b113 (rust-traits-2-1223; rustc's output; the review of rust-diff-1223): a const argument of type bool written as a block: comparisons,
// !, && and ||, constants, at a function's, a method's and a type's (`b::<{ 1 > 2 }>()` was refused by name)
// expect: ready
// expect: prints 0 111 11 1 101 110 1 
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i32) { unsafe { printf(c"%d ".as_ptr() as *const u8, x); } }
struct Z<const B: bool>;
impl<const B: bool> Z<B> {
    fn g(&self) -> i32 { B as i32 }
    fn m<const C: bool>(&self) -> i32 { C as i32 * 10 + B as i32 }
}
fn b<const B: bool>() -> i32 { B as i32 }
fn same(_: Z<true>) -> i32 { 1 }
const K: usize = 3;
const T: bool = K > 2;
const F: bool = !T;
fn a1() -> i32 { b::<{ 1 > 2 }>() }
fn a2() -> i32 { b::<{ K > 2 }>() + b::<{ K == 3 && 1 < 2 }>() * 10 + b::<{ !(K != 3) }>() * 100 }
fn a3() -> i32 { Z::<{ 2 >= 2 }>.m::<{ !false }>() }
fn a4() -> i32 { let z: Z<{ K < 1 || true }> = Z; z.g() }
fn a5() -> i32 { b::<T>() + b::<F>() * 10 + b::<{ T }>() * 100 + b::<{ T && F }>() * 1000 }
fn a6() -> i32 { b::<{ size_of::<u32>() != 4 }>() + b::<{ -1 < 0 }>() * 10 + b::<{ (200u8 as i8) < 0 }>() * 100 }
fn a7() -> i32 { let z: Z<T> = Z; same(z) }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 { p(a1()); p(a2()); p(a3()); p(a4()); p(a5()); p(a6()); p(a7()); 0 }
