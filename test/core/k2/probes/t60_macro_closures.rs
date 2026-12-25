// t60 (rust-ctor-cast-1224): the closures of a macro_rules' body, expanded twice, have one place in rustc's text: each is called, laid out,
// dropped and reified by its own definition. rustc 1.99.1's program ends in 0
// expect: status 0
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
trait Z { fn z(&self) -> i32; }
macro_rules! k { ($e:expr) => { |x: i32| x * $e } }
macro_rules! cl { ($v:expr) => {{ let v = $v; move |x: i32| v as i32 + x }} }
struct D; static mut N: i32 = 0; impl Drop for D { fn drop(&mut self) { unsafe { N += 1; } } }
macro_rules! mk { ($v:expr) => {{ let v = $v; move || { let _r = &v; } }} }
fn ap<F: Fn(i32) -> i32>(f: F, x: i32) -> i32 { f(x) }
fn sz<F>(_: &F) -> i32 { core::mem::size_of::<F>() as i32 }
macro_rules! cl2 { ($v:expr) => {{ let v = $v; move |x: i32| { let _w = v; x } }} }
fn g<T: Copy>(t: T) -> i32 { let c = cl2!(t); sz(&c) }
fn p(b: i32) -> fn(i32) -> i32 { if b == 1 { k!(5) } else { k!(7) } }
#[unsafe(no_mangle)]
pub extern "C" fn main(c: i32, _v: *const *const u8) -> i32 {
    let (a, b) = (k!(2), k!(3));
    if a(c) != 2 { return 1; }
    if b(c) != 3 { return 2; }
    if ap(k!(4), c) != 4 { return 3; }
    if p(c)(c) != 5 { return 4; }
    if p(c + 1)(c) != 7 { return 5; }
    let (a, b) = (cl!(c as u8), cl!(c as u64 + 1));
    if a(1) != 2 || b(1) != 3 { return 6; }
    if sz(&a) != 1 || sz(&b) != 8 { return 7; }
    { let d = D; let f = mk!(&d); f(); }
    if unsafe { N } != 1 { return 8; }
    { let f = mk!(D); f(); }
    if unsafe { N } != 2 { return 9; }
    if g(1u8) != 1 || g(1i64) != 8 { return 10; }
    0
}
