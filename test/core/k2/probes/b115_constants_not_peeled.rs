// b115 (rust-traits-2-1223; rustc's output; the review of this branch): references peeled before a variant's path, however it is written, and
// a literal's or a range's, not before a constant's, whatever its type (pat.rs' AdjustMode::Pass; b116 what rustc refuses)
// expect: ready
// expect: prints 1 2 1 1 1 2 1 2 1 2 3 1 2 1 
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i32) { unsafe { printf(c"%d ".as_ptr() as *const u8, x); } }
enum E { A, B(i32) }
impl E { const K: i32 = 5; fn f(&self) -> i32 { match self { Self::A => 1, Self::B(_) => 2 } } }
type Al = E;
type Op = Option<i32>;
const R: &i32 = &3;
const I: i32 = 4;
const Z: Option<i32> = None;
fn a1(x: &E) -> i32 { match x { Al::A => 1, _ => 0 } }
fn a2(x: &E) -> i32 { match x { <E>::A => 1, _ => 0 } }
fn a3(x: &&Option<i32>) -> i32 { match x { Op::None => 1, _ => 2 } }
fn a5(x: &i32) -> i32 { match x { R => 1, _ => 2 } }
fn a7(x: &Option<i32>) -> i32 { match *x { Z => 1, Some(I) => 2, _ => 0 } }
fn a8(x: &(i32, Option<i32>)) -> i32 { match x { (I, Z) => 1, (i32::MAX, _) => 2, (E::K, None) => 3, _ => 0 } }
fn b1(x: &i32) -> i32 { match x { I..=9 => 1, i32::MIN..=0 => 2, _ => 0 } }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(E::A.f()); p(E::B(1).f()); p(a1(&E::A)); p(a2(&E::A)); p(a3(&&None)); p(a3(&&Some(1))); p(a5(&3)); p(a7(&Some(4))); p(a7(&None));
    p(a8(&(i32::MAX, None))); p(a8(&(5, None))); p(a8(&(4, None))); p(b1(&-7)); p(b1(&5));
    0
}
