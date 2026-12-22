//! rungs-by-hand, shape 4: a struct walked by pointer (../c/r4_struct.c, the fixture's own code in the shape of the
//! Benchmarks Game's binary-trees.c).
//! - weigh's and count's `const struct node *` is only used by `->` (and compared with NULL), never stored, offset or kept:
//!   `&Node` (count takes C's NULL too: `Option<&Node>`); release frees what it is given: it takes the tree by value, Rust's
//!   drop.
//! - The fields `l` and `r` hold the only pointer to a node malloc'd by make, freed once by release, NULL or a node:
//!   `Option<Box<Node>>`. That is a fact of the type (every store into the field), not of a parameter.
//! Expected output: ../expected/r4_struct.out.

pub struct Node {
    l: Option<Box<Node>>,
    r: Option<Box<Node>>,
    v: i32,
}

pub fn make(depth: i32, v: i32) -> Box<Node> {
    Box::new(Node {
        v,
        l: if depth > 0 { Some(make(depth - 1, 2 * v)) } else { None },
        r: if depth > 0 { Some(make(depth - 1, 2 * v + 1)) } else { None },
    })
}

pub fn weigh(t: &Node) -> i64 {
    let mut w = i64::from(t.v);
    if let Some(l) = &t.l {
        w += weigh(l);
    }
    if let Some(r) = &t.r {
        w += 2 * weigh(r);
    }
    w
}

pub fn count(t: Option<&Node>) -> i32 {
    match t {
        None => 0,
        Some(t) => 1 + count(t.l.as_deref()) + count(t.r.as_deref()),
    }
}

fn main() {
    let keep = make(5, 1);
    for d in 0..=4 {
        let t = make(d, d + 1);
        println!("depth {} nodes {} weight {}", d, count(Some(&t)), weigh(&t));
        // release(t): dropped here
    }
    println!("kept nodes {} weight {}", count(Some(&keep)), weigh(&keep));
}
