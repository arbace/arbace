// b220 (rust-small-consts-1225; rustc's output): a static that reads another one: an element, a field, the whole, a string, a function, through a reference
// expect: ready
// expect: prints 2 3 3 -9 300 -9 1 8 -9 3 98 122 5 2 6 3 3 5 8 5 3 7 7 9 12 |
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i64) { unsafe { printf(c"%lld ".as_ptr() as *const u8, x); } }
#[derive(Clone, Copy)] struct P { x: u8, y: i64, z: (i16, bool) }
static A: [i32; 3] = [1, 2, 3]; static B: i32 = A[1]; static U: i32 = B + 1; static W: [i32; 3] = A;
static Q: P = P { x: 7, y: -9, z: (300, true) }; static QY: i64 = Q.y; static QZ: i16 = Q.z.0; static QQ: P = Q;
static PS: [P; 2] = [Q, P { x: Q.x + 1, ..Q }]; static PX: u8 = PS[1].x;
static S: &str = "abc"; static T: &str = S; static N: [&str; 2] = ["x", "yz"]; static M: &str = N[1]; static L: usize = N[1].len() + S.len();
static F: fn(i32) -> i32 = dbl; static G: fn(i32) -> i32 = F; fn dbl(x: i32) -> i32 { x * 2 }
const fn sum(a: &[i32; 3]) -> i32 { a[0] + a[1] + a[2] } static SU: i32 = sum(&A);
static R: &i32 = &A[2]; static RR: i32 = *R; static O: Option<u16> = Some(5); static OO: Option<u16> = O;
static SL: &[i32] = &[4, 5, 6]; static S1: i32 = SL[1]; static SN: usize = SL.len(); static V: &i32 = &7; static X: &&i32 = &V; static Y: i32 = **X; static VT: (&i32, u8) = (&9, 3); static VV: i32 = *VT.0;
struct K; impl K { const Z: i32 = 4; } static KZ: i32 = K::Z * B;
// a `static mut` is read as it was at the start
static mut MU: i32 = 11; static RM: i32 = unsafe { MU } + 1;
#[unsafe(no_mangle)]
pub extern "C" fn main(c: i32, _v: *const *const u8) -> i32 {
    p(B as i64); p(U as i64); p(W[2] as i64); p(QY); p(QZ as i64); p(QQ.y); p(QQ.z.1 as i64); p(PX as i64); p(PS[0].y);
    p(T.len() as i64); p(T.as_bytes()[1] as i64); p(M.as_bytes()[1] as i64); p(L as i64); p(G(c) as i64); p(SU as i64); p(*R as i64); p(RR as i64);
    p(match OO { Some(x) => x as i64, None => -1 }); p(KZ as i64); p(S1 as i64); p(SN as i64); p(**X as i64); p(Y as i64); p(VV as i64); unsafe { MU = 50; } p(RM as i64); unsafe { printf(c"\n".as_ptr() as *const u8); } 0
}
