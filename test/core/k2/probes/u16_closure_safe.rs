#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// u16 (queue 827, E0133): a closure dereferencing a raw pointer, the closure outside any unsafe block (a closure is checked
// with its owner's context: visit_inner_body); twin u17.
// expect: refused E0133: dereference of raw pointer is unsafe and requires unsafe block
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { let a = 7; let p = &raw const a; let f = || *p; if f() == 7 { 0 } else { 1 } }
