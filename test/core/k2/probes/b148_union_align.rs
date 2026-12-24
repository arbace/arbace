// expect: ready
// expect: prints 16 16 |8 8 |4 1 |10 2 |32 |70000 0 |
// rust-silent-1224: a union's repr(align) counts, and its repr(packed)
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
macro_rules! p { ($($x:expr),*) => { unsafe { $( printf(b"%d \0".as_ptr(), ($x) as i32); )* printf(b"\n\0".as_ptr()); } } }
use core::mem::{size_of, align_of, offset_of}; 
#[repr(align(16))] #[derive(Clone, Copy)] union U1 { a: u8, b: u32 } #[repr(C, align(8))] union U2 { a: u8 } #[repr(packed)] union U3 { a: u8, b: u32 } #[repr(C, packed(2))] union U4 { a: u8, b: u64, c: [u8; 9] } struct H { a: u8, u: U1 } static US: [U1; 2] = [U1 { a: 5 }, U1 { b: 70000 }];
#[unsafe(no_mangle)] pub extern "C" fn main(c: i32, _v: *const *const u8) -> i32 { let i = c as usize; p!(size_of::<U1>(), align_of::<U1>()); p!(size_of::<U2>(), align_of::<U2>()); p!(size_of::<U3>(), align_of::<U3>()); p!(size_of::<U4>(), align_of::<U4>()); p!(size_of::<H>()); p!(unsafe { US[i].b }, &US as *const _ as usize % 16); 0 }
