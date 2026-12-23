#[repr(C)]
#[derive(Clone, Copy)]
pub struct In { pub f: i32, pub p: [u8; 4] }
#[repr(C)]
pub union U { pub a: i32, pub b: [i32; 2], pub s: In }
pub fn raw_index(u: &mut U) -> *mut i32 { &raw mut u.b[1] }
pub fn raw_var_index(u: &mut U, i: usize) -> *mut i32 { &raw mut u.b[i] }
pub fn raw_field(u: &mut U) -> *mut i32 { &raw mut u.s.f }
pub fn raw_nested(u: &mut U, i: usize) -> *mut u8 { &raw mut u.s.p[i] }
