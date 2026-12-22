#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// u13 (queue 827, E0133): inline assembly outside an unsafe block (UseOfInlineAssembly); twin u14. Its place the macro
// call's, as rustc's InlineAsm expression's (the fix round's L2).
// expect: refused E0133: use of inline assembly is unsafe and requires unsafe block --> test/core/k2/probes/u13_asm_safe.rs:9:14
fn pause() { core::arch::asm!("nop") }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { pause(); 0 }
