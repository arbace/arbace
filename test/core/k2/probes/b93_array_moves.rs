// b93 (rust-diff-1223; rustc's output): elements moved out of an array by patterns, from either end, nested, by a run `r @ ..`, on some paths
// only: what is left dropped as open_drop_for_array drops it, the last run first; and an element assigned, its old value dropped
// expect: ready
// expect: prints 300 -3 10 -4 -5 -1 -2 105 -5 -1 11 -2 -3 -4 133 -2 -3 -4 -1 12 -5 13 -5 -1 -2 -3 -4 35 -33 -34 -32 -31 1032 -32 35 -33 -34 -31 1032 -32 -33 -34 -31 14 -43 -44 -41 -42 5253 -53 -52 15 -54 -51 62 -62 -63 -61 16 -64 -65 -66 17 -71 -85 18 -84 -83 -82 -81 920 -92 19 -91 102 -2 -3 -4 20 -5 -1 
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! {
    loop {}
}
unsafe extern "C" {
    fn printf(f: *const u8, ...) -> i32;
}
fn p(x: i64) {
    unsafe {
        printf(c"%lld ".as_ptr() as *const u8, x);
    }
}
struct D(i64); impl Drop for D { fn drop(&mut self) { p(-self.0); } } fn five() -> [D; 5] { [D(1), D(2), D(3), D(4), D(5)] } fn cond(k: i64) { let a = [D(31), D(32), D(33), D(34)]; if k > 0 { let [_, x, ..] = a; p(x.0 + 1000); if k > 1 { return; } } p(35); }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
 { let a = five(); { let [_, _, z, ..] = a; p(z.0 * 100); } p(10); } { let a = five(); { let [x, _, _, _, y] = a; p(x.0 * 100 + y.0); } p(11); } { let a = five(); { let [x, r @ .., _] = a; p(x.0 * 100 + r.len() as i64 * 10 + r[1].0); } p(12); } { let a = five(); let [.., y] = a; p(13); } cond(0); cond(1); cond(2);
 { let a = [[D(41), D(42)], [D(43), D(44)]]; let [_, [q, _]] = a; p(14); } { let a = [(D(51), D(52)), (D(53), D(54))]; { let [(_, u), (v, _)] = a; p(u.0 * 100 + v.0); } p(15); } { let mut a = [D(61), D(62), D(63)]; { let [_, m, _] = a; p(m.0); } a = [D(64), D(65), D(66)]; p(16); } { let a = [D(71)]; let [o] = a; p(17); }
 { let [a, b, c] = [D(81), D(82), D(83)]; let [d, ..] = [D(84), D(85)]; p(18); } { let a = Some([D(91), D(92)]); if let Some([_, h]) = a { p(h.0 * 10); } p(19); } { let a = five(); match a { [D(1), .., w] if w.0 == 9 => p(0), [_, w @ .., _] if w.len() == 3 => { p(w[0].0 + 100); } _ => p(1) } p(20); }
    0
}
