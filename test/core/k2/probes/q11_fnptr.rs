#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// q11: function pointers as values (locals, arguments, Option<unsafe extern "C" fn>), none in a static
unsafe extern "C" fn add(a: i32, b: i32) -> i32 { a + b }
unsafe extern "C" fn sub(a: i32, b: i32) -> i32 { a - b }
#[inline(never)] fn apply(f: Option<unsafe extern "C" fn(i32, i32) -> i32>, x: i32) -> i32 {
    match f { Some(g) => unsafe { g(x, 3) }, None => -1 }
}
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let ops: [Option<unsafe extern "C" fn(i32, i32) -> i32>; 3] = [Some(add), Some(sub), None];
    let mut r = 0; let mut i = 0;
    while i < 3 { r = r + apply(ops[i], 10); i = i + 1; }
    if r != 19 { return 1; }
    0
}
