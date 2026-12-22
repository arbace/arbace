//! rungs-by-hand, shape 1: a scan over an array with a length (../c/r1_scan.c, the fixture's own code in the shape of
//! CompCert's bisect.c:44 sturm and :319 test_matrix). The length parameter is folded into the slices: every caller passes
//! arrays of at least n elements and n itself, so the call passes `&a[..n]` and the callee's `n` is `c.len()`.
//! Expected output: ../expected/r1_scan.out (ci's run of the C).

/// How many of the running quotients fall below zero: `c`, `b` and `w` read only (`&[f64]`), of one length.
pub fn below(c: &[f64], b: &[f64], w: &[f64], x: f64) -> i32 {
    let mut k = 0;
    let mut q = 1.0;
    for (i, &ci) in c.iter().enumerate() {
        if q != 0.0 {
            q = (ci - x) - w[i] / q;
        } else {
            q = (ci - x) - b[i] * 4.0;
        }
        if q < 0.0 {
            k += 1;
        }
    }
    k
}

/// The test matrix: written only (`&mut [f64]`), the two slices of one length and distinct.
pub fn diag(c: &mut [f64], b: &mut [f64]) {
    for (i, ci) in c.iter_mut().enumerate() {
        b[i] = i as f64 * 0.5;
        *ci = (i + 1) as f64 * (i + 2) as f64;
    }
}

fn main() {
    const N: usize = 12;
    let mut c = [0.0f64; N];
    let mut b = [0.0f64; N];
    let mut w = [0.0f64; N];

    diag(&mut c, &mut b);
    for i in 0..N {
        w[i] = b[i] * b[i];
    }
    for j in 0..=8 {
        let x = j as f64 * 20.0 - 1.0;
        println!("below({}) = {}", j, below(&c, &b, &w, x));
    }
    // a prefix: the length is the caller's, smaller than the arrays
    println!("below prefix 5 = {}", below(&c[..5], &b[..5], &w[..5], 30.0));
    println!("c[{}] {:.1} b[{}] {:.1}", N - 1, c[N - 1], N - 1, b[N - 1]);
}
