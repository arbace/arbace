#[repr(C)]
#[derive(Clone, Copy)]
pub struct In { pub f: i32, pub p: [u8; 4] }
#[repr(C)]
pub union U { pub a: i32, pub b: [i32; 2], pub s: In }
pub struct W { pub u: U }
pub fn var_index(u: &mut U, i: usize) { u.b[i] = 7; }
pub fn nested(w: &mut W, i: usize) { w.u.s.p[i] = 7; }
pub fn direct_unsafe(u: &mut U) { unsafe { u.a = 7 } }
pub fn field_unsafe(u: &mut U) { unsafe { u.s.f = 7 } }
pub unsafe fn through_ptr(u: *mut U) { unsafe { (*u).b[1] = 7 } }
pub fn through_ptr_bare(u: *mut U) { (*u).b[1] = 7; }
