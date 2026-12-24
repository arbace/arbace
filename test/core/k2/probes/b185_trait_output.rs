// b185 (rust-silent-3-1224): a trait's `-> impl Trait` answered with a type that lacks the trait: E0277
// expect: refused E0277: the bound
#![no_std]
#![no_main]
#![allow(warnings)]
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
macro_rules! p { ($e:expr) => { unsafe { printf(b"%d \0".as_ptr(), $e as i32) } } }
trait N { fn n(&self) -> i32 { 6 } }
struct P;
struct Q;
impl N for Q {}
trait T { fn o() -> impl N; }
impl T for P { fn o() -> P { P } }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    let x = P::o();
    p!(6);
    unsafe { printf(b"\n\0".as_ptr()) };
    0
}
