;; binary-trees over gc's structs, wasm-managed-exc-1223's speed measure (doc/core/SPEC.md §32.51: CR11-W51 (b), CR11-W56;
;; not in managed-wasm.txt). make builds a tree of depth d by struct.new; check counts its nodes by struct.get and ref.is_null;
;; run makes n trees and checks each k times (16, 8, 40 here), the sum of the counts.
;; wai's store collects nothing (CR11-W47), so the trees made are kept: 8 of depth 16, about a million structs
(module
  (type $node (struct (field $l (ref null $node)) (field $r (ref null $node))))
  (func $make (param $d i32) (result (ref $node))
    (if (result (ref $node)) (i32.eqz (local.get $d))
      (then (struct.new $node (ref.null $node) (ref.null $node)))
      (else (struct.new $node (call $make (i32.sub (local.get $d) (i32.const 1)))
                              (call $make (i32.sub (local.get $d) (i32.const 1)))))))
  (func $check (param $t (ref null $node)) (result i32)
    (if (result i32) (ref.is_null (struct.get $node $l (local.get $t)))
      (then (i32.const 1))
      (else (i32.add (i32.const 1)
                     (i32.add (call $check (struct.get $node $l (local.get $t)))
                              (call $check (struct.get $node $r (local.get $t))))))))
  (func (export "run") (param $d i32) (param $n i32) (param $k i32) (result i32)
    (local $s i32) (local $t (ref null $node)) (local $j i32)
    (block $done
      (loop $l
        (br_if $done (i32.eqz (local.get $n)))
        (local.set $t (call $make (local.get $d)))
        (local.set $j (local.get $k))
        (block $checked
          (loop $c
            (br_if $checked (i32.eqz (local.get $j)))
            (local.set $s (i32.add (local.get $s) (call $check (local.get $t))))
            (local.set $j (i32.sub (local.get $j) (i32.const 1)))
            (br $c)))
        (local.set $n (i32.sub (local.get $n) (i32.const 1)))
        (br $l)))
    (local.get $s)))
(assert_return (invoke "run" (i32.const 16) (i32.const 8) (i32.const 40)) (i32.const 41942720))
