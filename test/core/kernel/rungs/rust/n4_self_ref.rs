//! rungs-by-hand, a negative beside shape 4: a list of stack structs walked by pointer (test/core/kernel/c2r-pointers.c:64
//! and :80, `for (struct node *n = &n1; n; n = n->next) t += n->v * n->tag;`). The nodes n1 -> n2 are own locals that no
//! pointer outlives: `Option<&'a Node<'a>>` and a walk over `&Node`. The third, `self = {5, &self, 3}`, points at itself:
//! no reference form exists (U: `*mut Node`).
//! Expected from rustc 1.99.1 (--edition 2024 --crate-type lib): error[E0425] (no value `s` in scope) in `self_ref` alone;
//! `walk` and `caller` accepted.

pub struct Node<'a> {
    v: i64,
    next: Option<&'a Node<'a>>,
    tag: i16,
}

pub fn walk(first: &Node) -> i64 {
    let mut t = 0;
    let mut n = Some(first);
    while let Some(m) = n {
        t += m.v * i64::from(m.tag);
        n = m.next;
    }
    t
}

pub fn caller() -> i64 {
    let n2 = Node { v: 2, next: None, tag: 9 };
    let n1 = Node { v: 1, next: Some(&n2), tag: 8 };
    walk(&n1)
}

pub fn self_ref() -> i64 {
    let s = Node { v: 5, next: Some(&s), tag: 3 };
    walk(&s)
}
