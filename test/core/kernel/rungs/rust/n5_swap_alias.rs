//! rungs-by-hand, a negative: what breaks shape 5's reference rung. The C (r5_swap.c) calls swap(&x, &x) and
//! swap(&base[i], &base[j]) with i == j; printed with `&mut` both are refused by the borrow checker.
//! Expected from rustc 1.99.1 (--edition 2024 --crate-type lib): error[E0499] twice (two mutable borrows of one place), no
//! other error.

pub fn swap(a: &mut i32, b: &mut i32) {
    let t = *a;
    *a = *b;
    *b = t;
}

pub fn self_swap(mut x: i32) -> i32 {
    swap(&mut x, &mut x);
    x
}

pub fn pair(base: &mut [i32], i: usize, j: usize) {
    swap(&mut base[i], &mut base[j]);
}
