// expect: ready
// expect: prints 3 5|16 6 16|
// rust-silent-1224: the crate's own `size_of` and `align_of` in a length are not core's
#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
mod mine { pub const fn size_of<T>() -> usize { 3 } pub const fn align_of<T>() -> usize { 5 } }
static A: [u8; mine::size_of::<u64>()] = [1; 3];
static B: [u8; mine::align_of::<u64>()] = [1; 5];
#[repr(align(0x10))] struct HexAl(u8);
#[repr(C, packed(0x2))] struct HexPk(u8, u32);
#[repr(align(1_6))] struct UndAl(u8);
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    unsafe {
        printf(b"%d %d\n\0".as_ptr(), core::mem::size_of_val(&A) as i32, core::mem::size_of_val(&B) as i32);
        printf(b"%d %d %d\n\0".as_ptr(), core::mem::align_of::<HexAl>() as i32, core::mem::size_of::<HexPk>() as i32, core::mem::align_of::<UndAl>() as i32);
    }
    0
}
