#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// u24 (queue 827's fix round, M2; the review's n22): a const item's initializer is a safe context (a body with no fn
// signature); a mutant: const-init.
// expect: refused E0133: access to union field is unsafe and requires unsafe block
#[repr(C)]
#[derive(Clone, Copy)]
union W { all: u32, lo: u16 }
const C: u16 = { let w = W { all: 0x12345678 }; w.lo };
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { if C == 0x5678 { 0 } else { 1 } }
