// b95 (rust-diff-1223; rustc's output): const arguments that are negative, a char's or a bool's (their instances' callees were refused:
// `v0 of the type [:cexpr "-5"]`), and one type a value whatever is written (`1_000` and `1000`)
// expect: ready
// expect: prints -8 7 195 20 -3 -128 -254 1 2 -7 
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! {
    loop {}
}
unsafe extern "C" {
    fn printf(f: *const u8, ...) -> i32;
}
fn p(x: i64) {
    unsafe {
        printf(c"%lld ".as_ptr() as *const u8, x);
    }
}
struct S<T, const K: i8>(T);
impl<T, const K: i8> S<T, K> { const H: i64 = K as i64 + 1;
fn h(&self) -> i64 { Self::H * 2 }
fn k() -> i64 { K as i64 } }
struct C<const K: char, const B: bool>;
impl<const K: char, const B: bool> C<K, B> { fn h(&self) -> i64 { K as u32 as i64 * 2 + B as i64 } }
struct N<const K: usize>;
impl N<1000> { fn n(&self) -> i64 { 1 } }
impl N<7> { fn n(&self) -> i64 { 2 } }
fn a(x: N<1_000>) -> N<1000> { x }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(S::<u8, -5>(1).h());
    p(S::<u16, 7>::k());
    p(C::<'a', true>.h());
    p(C::<'\n', false>.h());
    p(S::<u16, { -3 }>::k());
    p(S::<u16, { i8::MIN }>::k());
    p(S::<u8, -128>(1).h());
    p(a(N::<1_000>).n());
    p(N::<0b111>.n());
    p(S::<u8, { 2 - 9 }>::k());
    0
}
