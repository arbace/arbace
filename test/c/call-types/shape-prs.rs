#![no_std]
use core::ffi::{c_char, c_int, c_void};
#[repr(C)] #[derive(Clone, Copy)] pub struct Pt { x: f32, y: f32, z: f32 }
#[repr(C)] #[derive(Clone, Copy)] pub struct Rgb { r: u8, g: u8, b: u8 }
#[repr(C)] #[derive(Clone, Copy)] pub struct Mix { n: i64, w: f64 }
type Move = extern "C" fn(Pt, *mut c_void) -> Pt; type Weigh = extern "C" fn(Mix, Rgb) -> f64;
extern "C" { fn each(p: *mut Pt, n: c_int, f: Move, ctx: *mut c_void); fn total(m: *const Mix, n: c_int, f: Weigh) -> f64; fn pick(k: c_int) -> Option<Move>; fn printf(f: *const c_char, ...) -> c_int; }
extern "C" fn scale(p: Pt, ctx: *mut c_void) -> Pt { let k = unsafe { *(ctx as *const f32) }; Pt { x: p.x * k, y: p.y * k, z: p.z - k } }
extern "C" fn weigh(m: Mix, c: Rgb) -> f64 { m.n as f64 * m.w + c.r as f64 + c.g as f64 * c.b as f64 }
fn show(p: &Pt) { unsafe { printf(c"%g %g %g\n".as_ptr(), p.x as f64, p.y as f64, p.z as f64); } }
#[no_mangle] pub extern "C" fn main() -> c_int {
    let mut ps = [Pt { x: 1.0, y: 2.0, z: 3.0 }, Pt { x: 4.0, y: 5.0, z: 6.0 }]; let mut k = 2f32; let mut z: c_int = 10;
    unsafe { each(ps.as_mut_ptr(), 2, scale, &mut k as *mut f32 as *mut c_void); show(&ps[0]); show(&ps[1]);
        let ms = [Mix { n: 2, w: 1.5 }, Mix { n: 3, w: 0.5 }]; printf(c"%g\n".as_ptr(), total(ms.as_ptr(), 2, weigh));
        if let Some(f) = pick(1) { show(&f(ps[1], &mut z as *mut c_int as *mut c_void)); } }
    0
}
