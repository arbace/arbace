// b195x (rust-silent-5-1224): with rf-wf-bodies a type in a body whose own clauses fail is taken
// expect: ready
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
struct N;
trait T {}
trait G<A: T> {}
struct Q<A: T>(A);
fn f() { let x: Option<&Q<N>> = None; }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    0
}
