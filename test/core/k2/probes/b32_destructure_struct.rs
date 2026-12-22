#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// r08 (review of item 424): a destructuring assignment of a struct, shorthand fields. rustc builds it.
// expect: ready
struct Pair { a: i32, b: i32 }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 {
    let a: i32;
    let b: i32;
    Pair { a, b } = Pair { a: argc, b: 1 };
    a - b
}
