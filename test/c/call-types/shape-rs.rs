use std::ffi::c_char;
#[repr(C)] #[derive(Clone, Copy)] pub struct F3 { x: f32, y: f32, z: f32 }
#[repr(C)] #[derive(Clone, Copy)] pub struct Df { d: f64, f: f32 }
#[repr(C)] #[derive(Clone, Copy)] pub struct C9 { c: [c_char; 9] }
#[repr(C)] #[derive(Clone, Copy)] pub struct IntF { i: i32, f: f32 }
#[repr(C)] #[derive(Clone, Copy)] pub struct Big { a: i64, b: f64, c: i32 }
#[repr(C)] #[derive(Clone, Copy)] pub struct S16 { a: i64, b: f64 }
#[repr(C)] #[derive(Clone, Copy)] pub struct One { f: f32 }
#[repr(C)] #[derive(Clone, Copy)] pub struct Nest { o: One, q: IntF }
#[repr(C)] #[derive(Clone, Copy)] pub union Num { i: i32, f: f32 }
extern "C" {
    fn c_f3(a: F3, k: i32) -> F3; fn c_df(p: c_char, a: Df, q: f32) -> Df; fn c_c9(a: C9) -> C9; fn c_intf(a: IntF, b: IntF) -> IntF;
    fn c_big(k: i32, a: Big) -> Big; fn c_s16(a: S16, b: S16, c: S16, d: S16) -> S16; fn c_one(a: One) -> One; fn c_nest(n: Nest) -> Nest; fn c_num(u: Num, f: i32) -> Num;
}
#[no_mangle] pub extern "C" fn x_f3(a: F3, k: i32) -> F3 { unsafe { c_f3(a, k + 1) } }
#[no_mangle] pub extern "C" fn x_c9(a: C9) -> C9 { unsafe { c_c9(c_c9(a)) } }
#[no_mangle] pub extern "C" fn x_big(k: i32, mut a: Big) -> Big { a.b = -a.b; unsafe { c_big(k * 2, a) } }
#[no_mangle] pub extern "C" fn x_s16(a: S16, b: S16, c: S16, d: S16) -> S16 { unsafe { c_s16(d, c, b, a) } }
#[no_mangle] pub extern "C" fn x_nest(mut n: Nest) -> Nest { n.q.i *= 2; n }
#[no_mangle] pub extern "C" fn x_num(u: Num, f: i32) -> Num { unsafe { c_num(c_num(u, f), f) } }
#[no_mangle] pub extern "C" fn rust_drives(out: &mut [f64; 12]) {
    unsafe {
        let a = c_f3(F3 { x: 1., y: 2., z: 3. }, 4); out[0] = (a.x + a.y * 10. + a.z * 100.) as f64;
        let b = c_df(3, Df { d: 1.5, f: 2.5 }, 0.25); out[1] = b.d; out[2] = b.f as f64;
        let c = c_c9(C9 { c: [1, 2, 3, 4, 5, 6, 7, 8, 127] }); out[3] = c.c[8] as f64;
        let d = c_intf(IntF { i: 1, f: 1.5 }, IntF { i: 2, f: 4. }); out[4] = d.i as f64; out[5] = d.f as f64;
        let e = c_big(7, Big { a: 1, b: 2.5, c: 3 }); out[6] = e.a as f64 + e.b * 100. + e.c as f64 * 10000.;
        let s = |i: i64| S16 { a: i, b: i as f64 }; let f = c_s16(s(1), s(2), s(3), s(4)); out[7] = f.a as f64; out[8] = f.b;
        out[9] = c_one(One { f: 5. }).f as f64;
        let h = c_nest(Nest { o: One { f: 1. }, q: IntF { i: 2, f: 3. } }); out[10] = h.o.f as f64 * 10. + h.q.i as f64;
        out[11] = c_num(Num { f: 2.5 }, 1).f as f64;
    }
}
