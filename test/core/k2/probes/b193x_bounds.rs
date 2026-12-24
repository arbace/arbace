// b193x (rust-silent-5-1224): with rf-wf-bounds a bound, an impl's header and an associated type whose types' own clauses fail are taken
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
fn f<A: G<N>>(x: A) {}
trait U: G<N> {}
impl G<N> for u8 {}
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    0
}
