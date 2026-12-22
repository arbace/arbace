#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// u23 (queue 827's fix round, M2; the review's p08): u22's inline const inside an `unsafe` block takes the block's context
// (visit_inner_body): the unsafety check passes it, and codegen refuses it (rust-front evaluates no inline const in a
// record-less run: a gap of its own, not the check's); twin u22.
// expect: line codegen refused (unsupported const unevaluated const main::{constant#0})
#[repr(C)]
#[derive(Clone, Copy)]
union W { all: u32, lo: u16 }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { let v = unsafe { const { let w = W { all: 0x12345678 }; w.lo } }; if v == 0x5678 { 0 } else { 1 } }
