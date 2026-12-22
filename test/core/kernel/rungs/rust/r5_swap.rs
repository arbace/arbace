//! rungs-by-hand, shape 5: a swap of two pointers that may be equal (../c/r5_swap.c; pass2-sample.c:22 swap, :42 swapped;
//! pairs, the fixture's: the shape of CompCert's qsort.c:16, every pair of one array swapped through swap).
//! - swapped's call `swap(&a, &b)` names two distinct own locals: `&mut i32, &mut i32` (the reference rung).
//! - pairs' `swap(&base[i], &base[j])` names one element twice when i == j: two `&mut` into one slice are refused by the
//!   borrow rules (n5_swap_alias.rs, E0499). Two forms are kept: the slice's own `swap(i, j)` (indices, equal allowed),
//!   and `&Cell<i32>` (`Cell::from_mut(..).as_slice_of_cells()`), the general form for two pointers that may be equal,
//!   which keeps the call of the program's own swap.
//! - `swap(&x, &x)`: the same object twice, through cells.
//! Expected output: ../expected/r5_swap.out.

use std::cell::Cell;

fn swap(a: &mut i32, b: &mut i32) {
    let t = *a;
    *a = *b;
    *b = t;
}

/// swap for two places that may be one: C's `t = *a; *a = *b; *b = t` read and written in C's order.
fn swap_cells(a: &Cell<i32>, b: &Cell<i32>) {
    let t = a.get();
    a.set(b.get());
    b.set(t);
}

fn second(p: &[i32]) -> i32 {
    p[1]
}

fn swapped(n: i32) -> i32 {
    let mut a = n;
    let mut b = n * 2 + 1;
    swap(&mut a, &mut b);
    let c = [a, b];
    a * 1000 + second(&c)
}

/// pairs with the slice's swap (the indices may be equal).
pub fn pairs(base: &mut [i32]) {
    let n = base.len();
    for i in 0..n {
        for j in (i..n).rev() {
            base.swap(i, j);
        }
    }
}

/// The same with the program's swap kept, through cells: the general form when two pointers may be equal.
pub fn pairs_cells(base: &[Cell<i32>]) {
    let n = base.len();
    for i in 0..n {
        for j in (i..n).rev() {
            swap_cells(&base[i], &base[j]);
        }
    }
}

fn show(v: &[i32]) {
    let s: Vec<String> = v.iter().map(|x| x.to_string()).collect();
    println!("{}", s.join(" "));
}

fn main() {
    let mut v = [5, 3, 9, 1, 0, 7, 2];
    let mut x = 4;
    println!("swapped {}", swapped(4));
    {
        let x = Cell::from_mut(&mut x);
        swap_cells(x, x); // one object twice: C swaps it with itself
    }
    println!("self {}", x);
    pairs(&mut v);
    show(&v);
    pairs_cells(Cell::from_mut(&mut v[2..5]).as_slice_of_cells()); // a window of the array
    show(&v);
}
