#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// r07 (review of item 424): a destructuring assignment of an array (rustc_ast_lowering destructure_assign: `{ let [lhs,
// lhs] = ..; a = lhs; b = lhs; }`). rustc builds it.
// expect: ready
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 {
    let a: i32;
    let b: i32;
    [a, b] = [argc, 1];
    a - b
}
