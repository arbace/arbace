// b229 (rust-small-consts-2-1225; rustc's output, the Mac's r12): a constant and an inline const of a generic function that read a static
// expect: ready
// expect: prints 8 5 15 10 28 9 3 13 2 3 |
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i64) { unsafe { printf(c"%lld ".as_ptr() as *const u8, x); } }
static A: [u8; 4] = [1, 2, 3, 4]; static B: usize = A.len() * 2; static ST: &str = "abcd";
trait HasN { const N: usize; } impl HasN for u8 { const N: usize = 1; } impl HasN for u16 { const N: usize = 3; }
fn g<T: HasN>() -> usize { const { B } } fn h<T: HasN>() -> usize { let a = [0u8; A.len() + 1]; a.len() * T::N } fn i<T: HasN>() -> usize { const { B * T::N + A[T::N] as usize } }
const C: usize = B + 1; const E: u8 = A[2]; fn j<T>() -> usize { const { ST.len() + C } } fn k() -> u8 { const { A[1] } } const Z: [u8; 4] = A;
#[unsafe(no_mangle)]
pub extern "C" fn main(c: i32, _v: *const *const u8) -> i32 { p(g::<u8>() as i64); p(h::<u8>() as i64); p(h::<u16>() as i64); p(i::<u8>() as i64); p(i::<u16>() as i64); p(C as i64); p(E as i64); p(j::<u8>() as i64); p(k() as i64); p(Z[c as usize + 1] as i64); unsafe { printf(c"\n".as_ptr() as *const u8); } 0 }
