#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// w2 (review of item 424, the words): an inner block's value with drop glue dropped (a Drop terminator) between the use
// and the later assignment: different blocks, rustc's `isn't initialized on any path leading to this point`.
// expect: refused E0381: used binding `x` isn't initialized on any path leading to this point --> test/core/k2/probes/b35_scope_drop.rs:14:13
struct G(i32);
impl Drop for G { fn drop(&mut self) {} }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 {
    let x: i32;
    let a = x;
    { let _g = G(argc); }
    x = 5;
    a + x
}
