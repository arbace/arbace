#![no_std]
#![no_main]
static mut S: i32 = 0;
#[repr(C)]
#[derive(Clone, Copy)]
struct P {
    f: i32,
    a: [i32; 2],
}
static mut Q: P = P { f: 0, a: [0, 0] };
#[repr(C)]
#[derive(Clone, Copy)]
union U {
    a: i32,
    b: u32,
}
#[repr(C)]
#[derive(Clone, Copy)]
struct In {
    f: i32,
    p: [i32; 2],
}
#[repr(C)]
#[derive(Clone, Copy)]
union V {
    a: i32,
    b: [i32; 2],
    s: In,
}
#[repr(C)]
#[derive(Clone, Copy)]
struct W {
    u: V,
}
fn uu_pos(x: i32) -> i32 {
    unsafe { x.wrapping_add(1) }
}
unsafe fn uu_neg() -> i32 {
    unsafe { S }
}
fn uu_union(u: U) -> i32 {
    unsafe { u.a }
}
fn uu_asm() {
    unsafe { core::arch::asm!("nop") }
}
fn uu_method(o: Option<i32>) -> i32 {
    unsafe { o.unwrap_unchecked() }
}
fn prim_unchecked(a: i32) -> i32 {
    unsafe { a.unchecked_add(1) }
}
fn prim_safe(a: i32) -> i32 {
    unsafe { a.max(3) }
}
fn raw_static() -> *const i32 {
    unsafe { &raw const S }
}
fn raw_static_mut() -> *mut i32 {
    unsafe { &raw mut S }
}
fn raw_static_field() -> *const i32 {
    unsafe { &raw const Q.f }
}
fn raw_deref(p: *const P) -> *const P {
    unsafe { &raw const *p }
}
fn raw_deref_field(p: *const P) -> *const i32 {
    unsafe { &raw const (*p).f }
}
fn raw_deref_index(p: *const P) -> *const i32 {
    unsafe { &raw const (*p).a[1] }
}
fn union_write() -> U {
    let mut u: U = U { a: 0 };
    unsafe {
        u.a = 1;
    }
    u
}
fn union_raw(mut u: U) -> *mut i32 {
    unsafe { &raw mut u.a }
}
fn ui_index(mut v: V) -> V {
    unsafe { v.b[1] = 7 }
    v
}
fn ui_field(mut v: V) -> V {
    unsafe { v.s.f = 7 }
    v
}
fn ui_compound(mut v: V) -> V {
    unsafe { v.b[1] += 7 }
    v
}
fn ui_var_index(mut v: V, i: usize) -> V {
    unsafe { v.b[i] = 7 }
    v
}
fn ui_nested(mut w: W, i: usize) -> W {
    unsafe { w.u.s.p[i] = 7 }
    w
}
fn ui_direct(mut v: V) -> V {
    unsafe { v.a = 7 }
    v
}
fn ui_raw(v: *mut V) {
    unsafe { (*v).b[1] = 7 }
}
fn raw_u_index(mut v: V) -> *mut i32 {
    unsafe { &raw mut v.b[1] }
}
fn raw_u_var_index(mut v: V, i: usize) -> *mut i32 {
    unsafe { &raw mut v.b[i] }
}
fn raw_u_field(mut v: V) -> *mut i32 {
    unsafe { &raw mut v.s.f }
}
fn raw_u_nested_index(mut v: V, i: usize) -> *mut i32 {
    unsafe { &raw mut v.s.p[i] }
}
fn sc_pos(x: i32) -> i32 {
    x as i32
}
fn sc_neg(p: *mut i32) -> *mut u8 {
    p as *mut u8
}
fn ul_pos(n: i32) -> i32 {
    let mut i: i32 = 0;
    'a: while i < n {
        i = i.wrapping_add(1);
    }
    i
}
fn ul_neg(n: i32) -> i32 {
    let mut i: i32 = 0;
    'b: loop {
        i = i.wrapping_add(1);
        if i < n {
            continue 'b;
        }
        return i;
    }
}
fn zp_pos() -> *const i32 {
    0 as *const i32
}
fn zp_neg() -> *mut u8 {
    1 as *mut u8
}
fn nr_pos(x: i32) -> i32 {
    if x > 0 {
        return 1;
    } else {
        return 2;
    }
}
fn nr_neg(x: i32) -> i32 {
    if x > 0 {
        return 1;
    }
    2
}
unsafe fn smr_pos() -> i32 {
    let r: &i32 = unsafe { &S };
    *r
}
unsafe fn smr_neg() -> *mut i32 {
    &raw mut S
}
