// async on the core's threads (doc/core/SPEC.md §35.13): a coroutine's closure of each kind of value (an index, a float, a
// vector, a memref), a value of a vector, a chain of dependencies, a group's ranks and its error state; the control async-error
// leaves a failed coroutine's results available
// RUN: mlir-runner %s -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils,%mlir_async_runtime | FileCheck %s
func.func @main() {
  %i1 = arith.constant 1 : index
  %i2 = arith.constant 2 : index
  %f = arith.constant 2.5 : f32
  %v = arith.constant dense<[1.0, 2.0, 3.0, 4.0]> : vector<4xf32>
  %m = memref.alloc() : memref<4xf32>
  %false = arith.constant 0 : i1
  // the closure: an index, a float, a vector and a memref; the result a value of a vector
  %t0, %r0 = async.execute -> !async.value<vector<4xf32>> {
    %s = vector.broadcast %f : f32 to vector<4xf32>
    %w = arith.addf %v, %s : vector<4xf32>
    vector.store %w, %m[%i1] : memref<4xf32>, vector<4xf32>
    async.yield %w : vector<4xf32>
  }
  %w0 = async.await %r0 : !async.value<vector<4xf32>>
  // CHECK: ( 3.5, 4.5, 5.5, 6.5 )
  vector.print %w0 : vector<4xf32>
  // a chain: each waits for the one before, and sees its store
  %t1 = async.execute [%t0] {
    %x = memref.load %m[%i1] : memref<4xf32>
    %y = arith.mulf %x, %f : f32
    memref.store %y, %m[%i2] : memref<4xf32>
    async.yield
  }
  %t2, %r2 = async.execute [%t1] -> !async.value<f32> {
    %z = memref.load %m[%i2] : memref<4xf32>
    async.yield %z : f32
  }
  %z = async.await %r2 : !async.value<f32>
  // CHECK-NEXT: 8.75
  vector.print %z : f32
  // a group: its ranks, and the error state of one of its tokens
  %g = async.create_group %i2 : !async.group
  %ok = async.execute { async.yield }
  %bad = async.execute {
    cf.assert %false, "a coroutine's failure"
    async.yield
  }
  %k0 = async.add_to_group %ok, %g : !async.token
  %k1 = async.add_to_group %bad, %g : !async.token
  // CHECK-NEXT: 0
  // CHECK-NEXT: 1
  vector.print %k0 : index
  vector.print %k1 : index
  async.runtime.await %g : !async.group
  %e = async.runtime.is_error %g : !async.group
  %e0 = async.runtime.is_error %ok : !async.token
  // CHECK-NEXT: 1
  // CHECK-NEXT: 0
  vector.print %e : i1
  vector.print %e0 : i1
  memref.dealloc %m : memref<4xf32>
  return
}
