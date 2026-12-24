// b187 (rust-silent-4-1224; rustc's output): an object whose supertrait is Send, `let _ = z` in a closure, an operator whose right side is
// known later, a match whose other arm gives `!` before a remainder, a call that gives an uninhabited struct, a C-variadic pointer
// expect: ready
// expect: prints 3 1 2 3 120 2 8 1 2.50 1099511627776 x 4 |
#![no_std]
#![no_main]
#![allow(warnings)]
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; fn abort() -> !; }
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
macro_rules! p { ($e:expr) => { unsafe { printf(b"%d \0".as_ptr(), $e as i32) } } }
trait N { fn n(&self) -> i32; }
trait S: N + Send {}
struct P(i32);
impl N for P { fn n(&self) -> i32 { self.0 } }
impl S for P {}
fn send(x: &(dyn N + Send)) -> i32 { x.n() }
fn f(x: &dyn S) -> i32 { send(x) }
fn dr<T>(t: T) {}
struct D(i32);
impl Drop for D { fn drop(&mut self) { p!(self.0); } }
fn u(z: D) { let g = || { let _ = z; _ = z; p!(1); }; g(); dr(z); p!(3); }
fn fix(f: &dyn Fn(&dyn Fn(u32) -> u32, u32) -> u32, a: u32) -> u32 { f(&|b| fix(f, b), a) }
fn gix<R>(f: &dyn Fn(&dyn Fn(u32) -> R, u32) -> R, a: u32) -> R { f(&|b| gix(f, b), a) }
fn never() -> ! { unsafe { abort() } }
fn e(o: Option<fn(i32) -> i32>) -> i32 { (match o { Some(g) => g(5), None => never() }) % 3 }
fn g(x: i32) -> i32 { x * 7 }
enum Vo {}
struct W(Vo);
fn w() -> W { unsafe { abort() } }
fn i(c: bool) -> i32 { let x: i32; if c { x = 8 } else { w(); } x }
type V = unsafe extern "C" fn(*const u8, ...) -> i32;
fn v(p: V, a: f64, b: i64) { unsafe { p(b"%d %.2f %lld %s \0".as_ptr(), 1i32, a, b, b"x\0".as_ptr()); p(b"%d \0".as_ptr(), 4i32); } }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    p!(f(&P(3)));
    u(D(2));
    let r: u32 = gix(&|s, n: u32| if n < 2 { 1 } else { n * s(n - 1) }, 5);
    p!(r);
    p!(e(Some(g)));
    p!(i(true));
    v(printf, 2.5, 1 << 40);
    unsafe { printf(b"\n\0".as_ptr()) };
    0
}
