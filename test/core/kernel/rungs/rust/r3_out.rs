//! rungs-by-hand, shape 3: out-parameters (../c/r3_out.c, the fixture's own code in the shapes of CompCert's bisect.c:34
//! dallocvector, :181 dbisect and musl's frexp.c:4).
//! - alloc_vec's `double **v` is written before it is read on every path that returns, and every caller passes `&x` of a
//!   local it has not read: a result. The calloc'd buffer of n doubles, freed once by the caller, is the result's `Vec<f64>`.
//! - scan's `bound` and `count` are written before they are read on every path, every caller passes `&x` of a local: results,
//!   `(bound, count)`. Its `x`, passed as `&s[-1]` (1-based): the caller's pointer is its array minus 1 at every call, so the
//!   callee indexes `x[k - 1]` and the caller passes `&mut s`.
//! - halvings' `e` is read before it is written (`+=`) and left unwritten for a NaN: in and out, `&mut i32`.
//! Expected output: ../expected/r3_out.out.

pub fn alloc_vec(n: usize) -> Vec<f64> {
    vec![0.0; n]
}

/// Writes x[m1 - 1..m2] (C's 1-based x[m1..=m2]); returns (bound, count).
pub fn scan(c: &[f64], m1: usize, m2: usize, x: &mut [f64]) -> (f64, i32) {
    let n = c.len();
    let (mut lo, mut hi) = (c[0], c[0]);
    for &ci in &c[1..] {
        if ci < lo {
            lo = ci;
        }
        if ci > hi {
            hi = ci;
        }
    }
    let bound = (hi - lo) / n as f64;
    let mut count = 0;
    for k in m1..=m2 {
        x[k - 1] = c[k - 1] - bound;
        while x[k - 1] < lo {
            x[k - 1] += bound;
            count += 1;
        }
    }
    (bound, count)
}

pub fn halvings(mut x: f64, e: &mut i32) -> i32 {
    if x.is_nan() {
        return -1;
    }
    while x >= 2.0 {
        x /= 2.0;
        *e += 1;
    }
    0
}

fn main() {
    let n = 8;

    let mut c = alloc_vec(n);
    let mut s = alloc_vec(n);
    for (i, ci) in c.iter_mut().enumerate() {
        *ci = ((i * 37 % 11) as i32) as f64 * 1.5 - 3.0;
    }
    let (bound, k) = scan(&c, 1, n, &mut s);
    for i in 0..n {
        println!("{} {:.4} {:.4}", i, c[i], s[i]);
    }
    println!("bound {:.4} count {}", bound, k);

    let mut e = 0;
    let r = halvings(10.0, &mut e);
    println!("halvings(10) {} e {}", r, e);
    e = 5;
    let r = halvings(f64::NAN, &mut e);
    println!("halvings(nan) {} e {}", r, e);
    let r = halvings(1.0, &mut e);
    println!("halvings(1) {} e {}", r, e);
}
