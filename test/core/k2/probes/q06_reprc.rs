#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// q06: #[repr(C)] structs and unions without a library constant: fields, a struct copied, a union punned
#[repr(C)] #[derive(Clone, Copy)] struct S { a: u8, b: u32, c: u16 }
#[repr(C)] union U { i: u32, f: f32, b: [u8; 4] }
#[inline(never)] fn mk(a: u8) -> S { S { a, b: 2, c: 3 } }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let mut s = mk(1);
    s.b = s.b + s.a as u32 + s.c as u32;
    let t = s;
    if t.b != 6 { return 3; }
    let mut u = U { f: 1.0 };
    unsafe {
        if u.i != 0x3f80_0000 { return 4; }
        u.b[0] = 1;
        if u.i != 0x3f80_0001 { return 5; }
    }
    0
}
