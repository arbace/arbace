// b228 (rust-small-consts-2-1225; rustc's output, the Mac's programs r08 to r13): a length by a type's own constant's `len()`, `K::C.len()`
// expect: ready
// expect: prints 2 8 5 2 30 4 7 3 6 9 |
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i64) { unsafe { printf(c"%lld ".as_ptr() as *const u8, x); } }
const A: [u8; 3] = [1, 2, 3]; static B: [u16; 4] = [0; 4]; const SL: &[u8] = &[1, 2, 3, 4, 5];
struct K; impl K { const C: [i8; 2] = [0, 0]; const D: &[u8; Self::N] = &[1; Self::N]; const N: usize = 7; const F: &'static [u8] = &[1, 2, 3]; } struct Li<'a>(&'a u8); impl<'a> Li<'a> { const C: [u8; 6] = [0; 6]; }
mod m { pub struct K2; impl K2 { pub const C: [u8; Q] = [0; Q]; } const Q: usize = 9; }
struct S { a: [u8; A.len()], b: [u16; SL.len() * 2], c: [u8; B.len()], d: [i8; K::C.len()] }
fn g(x: &[u16; K::C.len() * 2]) -> usize { x.len() }
#[unsafe(no_mangle)]
pub extern "C" fn main(c: i32, _v: *const *const u8) -> i32 { 
    let x = [0u8; K::C.len()]; let y = [0u8; B.len() + K::C.len() * 2]; let z = [0u8; SL.len() - A.len() + K::C.len() + 1]; p(x.len() as i64); p(y.len() as i64); p(z.len() as i64);
    let s = S { a: [0; 3], b: [0; 10], c: [0; 4], d: [0; 2] }; p(s.d.len() as i64); p(core::mem::size_of::<S>() as i64); p(g(&[0; 4]) as i64);
    let d = [0u8; K::D.len()]; let f = [0u8; K::F.len()]; let l = [0u8; Li::C.len()]; let q = [0u8; m::K2::C.len()]; p(d.len() as i64); p(f.len() as i64); p(l.len() as i64); p(q.len() as i64); unsafe { printf(c"\n".as_ptr() as *const u8); } 0 }
