// expect: line no callee for S::<neg(3)>::i
// rust-silent-2-1224: not run (rf-no-const-run): refused by name, at the first method of such a type
#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
const fn sum(n: usize) -> usize { let mut i = 0; let mut s = 0; while i < n { i += 1; if i == 2 { continue; } s += i; } s }
const fn neg(a: i32) -> i32 { if a % 2 == 1 { -a } else { a << 1 } }
const N: usize = sum(5);
struct G<const N: usize>;
impl<const N: usize> Drop for G<N> { fn drop(&mut self) { unsafe { printf(b"drop %d\n\0".as_ptr(), N as i32) }; } }
struct S<const I: i32>;
impl<const I: i32> S<I> { fn i(&self) -> i32 { I } }
static A: [u8; N] = [1; N];
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    let g: G<{ sum(4) }> = G;
    let s: S<{ neg(3) }> = S;
    let b = [2u8; sum(3)];
    unsafe { printf(b"%d %d %d\n\0".as_ptr(), A.len() as i32, s.i(), b.len() as i32) };
    0
}
