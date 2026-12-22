#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// u22 (queue 827's fix round, M2; the review's n21): an inline const in a safe fn takes its context (visit_inner_body); a
// mutant: inline-const; twin u23.
// expect: refused E0133: access to union field is unsafe and requires unsafe block
#[repr(C)]
#[derive(Clone, Copy)]
union W { all: u32, lo: u16 }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { let v = const { let w = W { all: 0x12345678 }; w.lo }; if v == 0x5678 { 0 } else { 1 } }
