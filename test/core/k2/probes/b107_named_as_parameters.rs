// b107 (rust-diff-1223; rustc's output): structs named as the type parameters of the program's generic functions, by value, in arrays and
// in a closure (was refused, "no layout for B": the parameter's want of a layout stood for the struct of the same text)
// expect: ready
// expect: prints 23 84 -1 25 6 -3 9 -5 -4 -2 
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i64) { unsafe { printf(c"%lld ".as_ptr() as *const u8, x); } }
struct B(i64);
impl Drop for B { fn drop(&mut self) { p(-self.0); } }
struct A(u8, u8, u8);
fn sz<A, B>(a: &A, b: &B) -> i64 { let k = |q: &A, r: &B| (size_of::<A>() * 10 + size_of::<B>()) as i64; k(a, b) }
fn mv<A, B>(a: A, b: B) -> (B, A) { let t = [b]; let [b] = t; (b, a) }
struct G<B, const N: usize> { a: [B; N], b: B }
impl<B: Copy, const N: usize> G<B, N> { fn f(&self) -> i64 { let x = self.a; (size_of::<B>() * x.len()) as i64 } }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(sz(&1u16, &A(1, 2, 3)));
    p(sz(&B(1), &3u32));
    let (x, y) = mv(B(2), 5u8);
    p(x as i64 + y.0 * 10);
    p(G::<u16, 3> { a: [1, 2, 3], b: 4 }.f());
    let mut z = [B(3), B(4)]; z[0] = B(5);
    p(9);
    0
}
