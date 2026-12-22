#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// p11: function pointers, Option<unsafe extern "C" fn> (C's nullable function pointer), a table of them
unsafe extern "C" fn add(a: i32, b: i32) -> i32 { a + b }
unsafe extern "C" fn sub(a: i32, b: i32) -> i32 { a - b }
type Op = Option<unsafe extern "C" fn(i32, i32) -> i32>;
static OPS: [Op; 3] = [Some(add), Some(sub), None];
#[inline(never)] fn apply(f: fn(i32) -> i32, x: i32) -> i32 { f(x) }
fn twice(x: i32) -> i32 { x * 2 }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let mut r = 0;
    let mut i = 0;
    while i < 3 { if let Some(f) = OPS[i] { r += unsafe { f(10, 3) }; } i += 1; }
    if r != 20 { return 1; }
    if apply(twice, 21) != 42 { return 2; }
    if OPS[2].is_some() { return 3; }
    0
}
