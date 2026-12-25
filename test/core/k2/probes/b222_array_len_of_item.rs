// b222 (rust-small-consts-1225; rustc's output): an array's length by another item's `len()`
// expect: ready
// expect: prints 4 7 3 20 4 6 9 13 4 4 |
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i64) { unsafe { printf(c"%lld ".as_ptr() as *const u8, x); } }
static A: [i32; 4] = [1; 4]; const K: [i32; 4] = [0; 4]; const N: usize = K.len(); static T: [u8; N] = [7; N];
const L: &[&str] = &["a", "b", "c"]; static TB: [bool; L.len()] = [true; L.len()]; const R: &[u8; 5] = &[1, 2, 3, 4, 5];
struct S { a: [u16; R.len() + 1], b: [u8; K.len() * 2] } enum E { A = 1, B = K.len() as isize }
mod m { pub const Q: [u8; super::M] = [3; super::M]; pub static Z: [u32; Q.len()] = [9; Q.len()]; } const M: usize = 6;
fn f(x: [u8; m::Q.len()]) -> usize { let y = [1u8; K.len()]; let z: [u8; (L.len())] = [2; 3]; x.len() + y.len() + z.len() }
fn g<const J: usize>(x: [u8; J]) -> usize { J }
#[unsafe(no_mangle)]
pub extern "C" fn main(c: i32, _v: *const *const u8) -> i32 {
    p(T.len() as i64); p(T[c as usize] as i64); p(TB.len() as i64); p(core::mem::size_of::<S>() as i64); p(E::B as i64); p(m::Z.len() as i64); p(m::Z[5] as i64);
    p(f([0; 6]) as i64); p(g::<{ K.len() }>([0; 4]) as i64); p(g::<N>([1; 4]) as i64); unsafe { printf(c"\n".as_ptr() as *const u8); } 0
}
