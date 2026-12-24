// expect: line E0004: non-exhaustive patterns
// rust-silent-2-1224: a match over a union's fields that does not cover it: MIR's unreachable took the other values in silence
#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
#[derive(Clone, Copy)] union U { a: u8, b: i8 }
fn f(u: U) -> i32 { unsafe { match u { U { a: 1 } => 1, U { b: 2 } => 2 } } }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    unsafe { printf(b"%d %d\n\0".as_ptr(), f(U { a: 1 }), f(U { a: 2 })) };
    0
}
