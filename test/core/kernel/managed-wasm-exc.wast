;; Wasm's handlers in compiled units (bin/core-kernel managed-compile wasm; doc/core/SPEC.md §32.50, CR11-W51 (b)): an exception
;; caught by reference and thrown on by throw_ref keeps its values (the mutant wasm-ref-bare drops them), and a catch takes only
;; its own tag (the mutant wasm-any-tag takes every one)
(module
  (tag $e (param i32))
  (tag $f (param i32))
  (func (export "relay") (param i32) (result i32)
    (block $h (result i32)
      (try_table (catch $e $h)
        (block $r (result i32 exnref)
          (try_table (catch_ref $e $r) (throw $e (local.get 0)))
          (unreachable))
        (throw_ref))
      (i32.const -1)))
  (func (export "other") (param i32) (result i32)
    (block $h (result i32)
      (block $g (result i32)
        (try_table (catch $f $g) (catch $e $h) (throw $e (local.get 0)))
        (i32.const -1))
      (i32.const 1000)
      (i32.add))))
(assert_return (invoke "relay" (i32.const 42)) (i32.const 42))
(assert_return (invoke "other" (i32.const 7)) (i32.const 7))
;; two catches that both take the exception: the first in order wins (the reading's finding 3, af98's mx-exc2.wast); the mutant
;; wasm-catch-order tests the catches last to first
(module
  (tag $e (param i32))
  (func (export "first") (param i32) (result i32)
    (block $b
      (block $a (result i32)
        (try_table (catch $e $a) (catch_all $b) (throw $e (local.get 0)))
        (return (i32.const -1)))
      (return))
    (i32.const 1000))
  (func (export "all") (param i32) (result i32)
    (block $b
      (block $a (result i32)
        (try_table (catch_all $b) (catch $e $a) (throw $e (local.get 0)))
        (return (i32.const -1)))
      (return))
    (i32.const 1000)))
(assert_return (invoke "first" (i32.const 5)) (i32.const 5))
(assert_return (invoke "all" (i32.const 5)) (i32.const 1000))
