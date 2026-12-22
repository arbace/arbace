#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// p06: #[repr(C)] structs and unions, a union field written and another read (C's type punning)
#[repr(C)] #[derive(Clone, Copy)] struct S { a: u8, b: u32, c: u16 }
#[repr(C)] union U { i: u32, f: f32, b: [u8; 4] }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    if core::mem::size_of::<S>() != 12 || core::mem::align_of::<S>() != 4 { return 1; }
    if core::mem::offset_of!(S, c) != 8 { return 2; }
    let mut s = S { a: 1, b: 2, c: 3 };
    s.b += s.a as u32 + s.c as u32;
    if s.b != 6 { return 3; }
    let mut u = U { f: 1.0 };
    unsafe {
        if u.i != 0x3f80_0000 { return 4; }
        u.b[0] = 1;
        if u.i != 0x3f80_0001 { return 5; }
    }
    0
}
