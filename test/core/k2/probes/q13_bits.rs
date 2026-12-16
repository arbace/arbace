#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// q13: f64/u64 bit casts by core::mem::transmute (an intrinsic, no library body) and by a #[repr(C)] union
#[repr(C)] union FB { f: f32, u: u32 }
#[inline(never)] fn id(x: f64) -> f64 { x }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let b: u64 = unsafe { core::mem::transmute::<f64, u64>(id(1.0)) };
    if b != 0x3ff0_0000_0000_0000 { return 1; }
    let x = FB { u: 0x4049_0fdb };
    if unsafe { x.f } != 3.14159274f32 { return 2; }
    let nan: f64 = unsafe { core::mem::transmute::<u64, f64>(0x7ff8_0000_0000_0001) };
    if nan == nan { return 3; }
    0
}
