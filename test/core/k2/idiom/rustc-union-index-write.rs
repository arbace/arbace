#[repr(C)]
#[derive(Clone, Copy)]
pub struct In { pub f: i32 }
#[repr(C)]
pub union U { pub a: i32, pub b: [i32; 2], pub s: In }
pub fn index_write(u: &mut U) { u.b[1] = 7; }
pub fn field_write(u: &mut U) { u.s.f = 7; }
pub fn index_write_unsafe(u: &mut U) { unsafe { u.b[1] = 7 } }
pub fn index_compound(u: &mut U) { u.b[1] += 7; }
