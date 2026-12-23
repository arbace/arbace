#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// rf: overflow-checks
// v23 (doc/core/SPEC.md §15.7.2): what c2r's reference rungs call of core: Cell's from_mut, get, set and as_slice_of_cells,
// Option's as_deref and as_deref_mut, slice's from_ref and from_mut, ranges of a slice and of an array, from an index and whole
// Outside run.bash's default list (v*): the pack rust-c2r-core lacks 19 bodies it needs (15 instances here), so the front says "a local
// instance not collected" (K2_STD=1), and the no_std default stubs them to abort (134). It must exit 0 once test/core/k2/c2r-core-keys.txt
// holds, and the pack is exported and judged with:
//   cell-{impl#9}-replace cell-{impl#9}-set cell-{impl#10}-get cell-{impl#11}-from_mut cell-{impl#18}-as_slice_of_cells
//   mem-replace option-{impl#0}-as_ref option-{impl#0}-as_mut option-{impl#0}-map option-{impl#0}-as_deref
//   option-{impl#0}-as_deref_mut ops-deref-{impl#0}-deref ops-deref-{impl#2}-deref ops-deref-{impl#3}-deref_mut
//   array-from_ref array-from_mut slice-raw-from_ref slice-raw-from_mut slice-index-{impl#1}-index_mut
use core::cell::Cell;
#[derive(Clone, Copy)]
#[repr(C)]
struct P { x: i32, y: i32 }
fn swap(a: &Cell<i32>, b: &Cell<i32>) { let t = a.get(); a.set(b.get()); b.set(t); }
fn flip(p: &Cell<P>, q: &Cell<P>) -> i32 { let t = p.get(); p.set(q.get()); q.set(t); p.get().x }
fn shift(v: &[Cell<i32>], w: &[Cell<i32>]) { v[0].set(w[1].get()); }
fn total(v: &[P]) -> i32 { v[0].x.wrapping_add(v[0].y) }
fn clear(v: &mut [i32]) { v[0] = 0; }
fn fill(mut v: Option<&mut [i32]>, n: i32) -> i32 { if v.is_none() { return -1; } v.as_deref_mut().unwrap()[1] = n; v.as_deref_mut().unwrap()[1] }
fn peek(v: Option<&[i32]>) -> i32 { if v.is_some() { v.as_deref().unwrap()[1] } else { -2 } }
fn bump(mut c: Option<&mut i32>) -> i32 { *c.as_deref_mut().unwrap() = (*c.as_deref_mut().unwrap()).wrapping_add(5); *c.unwrap() }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let mut a = 1; let mut b = 2;
    swap(Cell::from_mut(&mut a), Cell::from_mut(&mut b));
    if a != 2 || b != 1 { return 1; }
    { let c = Cell::from_mut(&mut a); swap(c, c); }
    if a != 2 { return 2; }
    let mut p = P { x: 3, y: 4 }; let mut q = P { x: 5, y: 6 };
    if flip(Cell::from_mut(&mut p), Cell::from_mut(&mut q)) != 5 || q.y != 4 { return 3; }
    let mut v = [1, 2, 3, 4];
    { let c = Cell::from_mut(&mut v[..]).as_slice_of_cells(); shift(c, &c[1 ..]); swap(&c[2], &c[3]); }
    if v[0] != 3 || v[2] != 4 || v[3] != 3 { return 4; }
    if total(core::slice::from_ref(&p)) != 11 { return 5; }
    clear(core::slice::from_mut(&mut a)); if a != 0 { return 6; }
    if fill(Some(&mut v[2 ..]), 9) != 9 || v[3] != 9 || fill(None, 1) != -1 { return 7; }
    if peek(Some(&v[..])) != 2 || peek(None) != -2 { return 8; }
    if bump(Some(&mut b)) != 6 || b != 6 { return 9; }
    0
}
