// mliri's own test (queue 633, N6; doc/mlir/MLIRI.md §9, "branches"): unstructured control flow, the cf dialect's branches
// between a function's blocks, which no file of test/mlir/mliri-files.txt has (their loops are scf's until the pipeline
// lowers them, and mliri runs the program at its own level). m2g writes cf.br and cf.cond_br as the moves of their operands
// into the successor's arguments and a jump, and cf.switch's branch, scf.execute_region's blocks and a function's several
// returns through its region's exits; the interpreter runs them as ops. The moves are parallel: @swaps passes a block's
// arguments back to itself exchanged, @fib shifts them, @collatz branches to one block from both sides of a cond_br with other
// operands. The CHECK lines are computed by hand (Arbace's own, LICENSE.md):
//   sum(10) = 1 + 2 + ... + 10 = 55; gcd(1071, 462): 1071 = 2 * 462 + 147, 462 = 3 * 147 + 21, 147 = 7 * 21, so 21;
//   fib(50), F(0) = 0, F(1) = 1: 12586269025; collatz(27): 111 steps to 1; fact(20) = 2432902008176640000;
//   swaps(3, 10, 4): three exchanges leave (4, 10), 4 - 10 = -6; swaps(4, 10, 4): (10, 4), 6;
//   pick(0) = 100 (case 0), pick(7) = 10 + 1 = 11 (case 7 passes 10), pick(3) = 3 + 1 = 4 (the default passes the value);
//   region(true) = 1, region(false) = 2.
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e entry -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s

func.func @sum(%n: i64) -> i64 {
  %c0 = arith.constant 0 : i64
  %c1 = arith.constant 1 : i64
  cf.br ^loop(%c1, %c0 : i64, i64)
^loop(%i: i64, %acc: i64):
  %done = arith.cmpi sgt, %i, %n : i64
  cf.cond_br %done, ^exit(%acc : i64), ^body
^body:
  %acc2 = arith.addi %acc, %i : i64
  %i2 = arith.addi %i, %c1 : i64
  cf.br ^loop(%i2, %acc2 : i64, i64)
^exit(%r: i64):
  return %r : i64
}

func.func @gcd(%a: i64, %b: i64) -> i64 {
  %c0 = arith.constant 0 : i64
  cf.br ^loop(%a, %b : i64, i64)
^loop(%x: i64, %y: i64):
  %z = arith.cmpi eq, %y, %c0 : i64
  cf.cond_br %z, ^done, ^step
^step:
  %r = arith.remsi %x, %y : i64
  cf.br ^loop(%y, %r : i64, i64)
^done:
  return %x : i64
}

func.func @fib(%n: i64) -> i64 {
  %c0 = arith.constant 0 : i64
  %c1 = arith.constant 1 : i64
  cf.br ^loop(%c0, %c0, %c1 : i64, i64, i64)
^loop(%i: i64, %a: i64, %b: i64):
  %done = arith.cmpi eq, %i, %n : i64
  %s = arith.addi %a, %b : i64
  %i2 = arith.addi %i, %c1 : i64
  cf.cond_br %done, ^exit(%a : i64), ^loop(%i2, %b, %s : i64, i64, i64)
^exit(%r: i64):
  return %r : i64
}

func.func @collatz(%n: i64) -> i64 {
  %c0 = arith.constant 0 : i64
  %c1 = arith.constant 1 : i64
  %c2 = arith.constant 2 : i64
  %c3 = arith.constant 3 : i64
  cf.br ^loop(%n, %c0 : i64, i64)
^loop(%x: i64, %k: i64):
  %one = arith.cmpi eq, %x, %c1 : i64
  cf.cond_br %one, ^exit(%k : i64), ^step
^step:
  %k2 = arith.addi %k, %c1 : i64
  %rem = arith.remui %x, %c2 : i64
  %even = arith.cmpi eq, %rem, %c0 : i64
  %h = arith.divui %x, %c2 : i64
  %t = arith.muli %x, %c3 : i64
  %t1 = arith.addi %t, %c1 : i64
  cf.cond_br %even, ^loop(%h, %k2 : i64, i64), ^loop(%t1, %k2 : i64, i64)
^exit(%steps: i64):
  return %steps : i64
}

func.func @fact(%n: i64) -> i64 {
  %c1 = arith.constant 1 : i64
  %le = arith.cmpi sle, %n, %c1 : i64
  cf.cond_br %le, ^base, ^rec
^base:
  return %c1 : i64
^rec:
  %m = arith.subi %n, %c1 : i64
  %f = func.call @fact(%m) : (i64) -> i64
  %p = arith.muli %n, %f : i64
  return %p : i64
}

func.func @swaps(%n: i64, %x: i64, %y: i64) -> i64 {
  %c0 = arith.constant 0 : i64
  %c1 = arith.constant 1 : i64
  cf.br ^loop(%c0, %x, %y : i64, i64, i64)
^loop(%i: i64, %p: i64, %q: i64):
  %done = arith.cmpi eq, %i, %n : i64
  %i2 = arith.addi %i, %c1 : i64
  cf.cond_br %done, ^exit(%p, %q : i64, i64), ^loop(%i2, %q, %p : i64, i64, i64)
^exit(%r: i64, %s: i64):
  %d = arith.subi %r, %s : i64
  return %d : i64
}

func.func @pick(%x: i32) -> i32 {
  %c10 = arith.constant 10 : i32
  cf.switch %x : i32, [
    default: ^other(%x : i32),
    0: ^zero,
    7: ^other(%c10 : i32)
  ]
^zero:
  %c100 = arith.constant 100 : i32
  return %c100 : i32
^other(%v: i32):
  %c1 = arith.constant 1 : i32
  %w = arith.addi %v, %c1 : i32
  return %w : i32
}

func.func @region(%c: i1) -> i64 {
  %r = scf.execute_region -> i64 {
    cf.cond_br %c, ^a, ^b
  ^a:
    %x = arith.constant 1 : i64
    scf.yield %x : i64
  ^b:
    %y = arith.constant 2 : i64
    scf.yield %y : i64
  }
  return %r : i64
}

func.func @entry() {
  %c10 = arith.constant 10 : i64
  %s = func.call @sum(%c10) : (i64) -> i64
  // CHECK: 55
  vector.print %s : i64

  %a = arith.constant 1071 : i64
  %b = arith.constant 462 : i64
  %g = func.call @gcd(%a, %b) : (i64, i64) -> i64
  // CHECK-NEXT: 21
  vector.print %g : i64

  %c50 = arith.constant 50 : i64
  %f = func.call @fib(%c50) : (i64) -> i64
  // CHECK-NEXT: 12586269025
  vector.print %f : i64

  %c27 = arith.constant 27 : i64
  %k = func.call @collatz(%c27) : (i64) -> i64
  // CHECK-NEXT: 111
  vector.print %k : i64

  %c20 = arith.constant 20 : i64
  %fa = func.call @fact(%c20) : (i64) -> i64
  // CHECK-NEXT: 2432902008176640000
  vector.print %fa : i64

  %c3 = arith.constant 3 : i64
  %c4 = arith.constant 4 : i64
  %w3 = func.call @swaps(%c3, %c10, %c4) : (i64, i64, i64) -> i64
  // CHECK-NEXT: -6
  vector.print %w3 : i64
  %w4 = func.call @swaps(%c4, %c10, %c4) : (i64, i64, i64) -> i64
  // CHECK-NEXT: 6
  vector.print %w4 : i64

  %i0 = arith.constant 0 : i32
  %i7 = arith.constant 7 : i32
  %i3 = arith.constant 3 : i32
  %p0 = func.call @pick(%i0) : (i32) -> i32
  %p7 = func.call @pick(%i7) : (i32) -> i32
  %p3 = func.call @pick(%i3) : (i32) -> i32
  // CHECK-NEXT: 100
  vector.print %p0 : i32
  // CHECK-NEXT: 11
  vector.print %p7 : i32
  // CHECK-NEXT: 4
  vector.print %p3 : i32

  %t = arith.constant true
  %fl = arith.constant false
  %r1 = func.call @region(%t) : (i1) -> i64
  %r2 = func.call @region(%fl) : (i1) -> i64
  // CHECK-NEXT: 1
  vector.print %r1 : i64
  // CHECK-NEXT: 2
  vector.print %r2 : i64
  return
}
