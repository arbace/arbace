#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// u03 (queue 827, E0133): a raw pointer dereferenced in a safe fn outside an unsafe block (DerefOfRawPointer); twin u04.
// expect: refused E0133: dereference of raw pointer is unsafe and requires unsafe block
fn get(p: *const i32) -> i32 { *p }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { let a = 7; if get(&raw const a) == 7 { 0 } else { 1 } }
