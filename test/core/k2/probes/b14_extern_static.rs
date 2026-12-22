#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// b14 (item 312, E0596; main's rustc 1.99.1 2026-12-22, data/rf312's m2: 15:13): `&raw mut` of an immutable static of an
// extern block (static_ptr_ty's `*const T`, its deref not mutable; the temporary's LocalInfo::StaticRef).
// expect: refused E0596: cannot borrow immutable static item `environ` as mutable
unsafe extern "C" {
    static environ: *mut *mut i8;
}
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let p = &raw mut environ;
    if p.is_null() { 1 } else { 0 }
}
