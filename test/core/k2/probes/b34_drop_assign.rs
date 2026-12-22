#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// w1 (review of item 424, the words): a type with drop glue assigned after the use: MIR building's
// build_drop_and_replace ends the use's block with a Drop terminator and puts the init in a new block, so no init reaches
// (is_init_reachable): rustc's `isn't initialized on any path leading to this point`; rust-front counts no drop.
// expect: refused E0381: used binding `x` isn't initialized on any path leading to this point --> test/core/k2/probes/b34_drop_assign.rs:15:13
struct G(i32);
impl Drop for G { fn drop(&mut self) {} }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 {
    let x: G;
    let a = x.0;
    x = G(argc);
    a + x.0
}
