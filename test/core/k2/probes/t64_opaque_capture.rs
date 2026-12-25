// t64 (rust-ctor-cast-1224): with rf-opaque-capture the types a closure captures are not revealed: one that holds an `impl Fn` has no layout,
// and the program is refused by name; t62's both runs it
// expect: refused unsupported no layout for
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
fn mk(a: i32) -> impl Fn(i32) -> i32 { move |x| x * 3 + a }
fn t<T: Copy>(a: T) -> impl Fn() -> T { move || a }
fn b<T: Copy>(a: i32, t0: T) -> impl Fn(i32) -> (i32, T) { let (g, h) = (mk(a), t(t0)); move |x| (g(x), h()) }
#[unsafe(no_mangle)]
pub extern "C" fn main(c: i32, _v: *const *const u8) -> i32 { let (x, y) = b(1, 7u8)(c); if x != 4 || y != 7 { return 1; } 0 }
