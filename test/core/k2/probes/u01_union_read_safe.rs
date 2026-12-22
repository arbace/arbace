#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// u01 (queue 827, E0133): a union field read in a safe fn outside an unsafe block, which rustc refuses (check_unsafety's
// AccessToUnionField); its positive twin u02.
// expect: refused E0133: access to union field is unsafe and requires unsafe block
#[repr(C)]
#[derive(Clone, Copy)]
union W { all: u32, lo: u16 }
fn lo_of(v: u32) -> i32 { let w = W { all: v }; w.lo as i32 }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { if lo_of(0x12345678) == 0x5678 { 0 } else { 1 } }
