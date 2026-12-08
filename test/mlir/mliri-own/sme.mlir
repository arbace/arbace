// mliri's own test (queue 633, N8; doc/mlir/MLIRI.md §11, "ArmSME's streaming vector length"): a function in SME's streaming
// mode takes vscale from the streaming vector length (SVL / 128), every other function from SVE's (VL / 128); a call into the
// other mode switches it (SMSTART or SMSTOP around the call) and the caller's comes back after; arm_streaming_compatible runs
// in its caller's mode; arm_sme.streaming_vl reads the SVL in either mode (RDSVL, ArmSMEToLLVM's cntsd). The lengths are
// set at the start (setArmVLBits 128, setArmSVLBits 256) so that the two differ; a scalable vector<[2]xindex> holds 2 x vscale
// lanes. The CHECK lines are computed by hand (Arbace's own, LICENSE.md). The controls (test/mlir/controls-eval.edn):
// no-streaming (mliridriver --no-streaming, every function SVE's) and break-streaming-vl must fail.
//
// RUN: mlir-opt %s --pass-pipeline="builtin.module(func.func(convert-arm-sme-to-llvm),test-lower-to-llvm)" | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils,%mlir_arm_runner_utils | \
// RUN: FileCheck %s

func.func private @setArmVLBits(%bits : i32)
func.func private @setArmSVLBits(%bits : i32)

func.func @sve() {
  %v = vector.vscale
  vector.print %v : index
  %s = vector.step : vector<[2]xindex>
  vector.print %s : vector<[2]xindex>
  return
}

func.func @compatible() attributes {arm_streaming_compatible} {
  %v = vector.vscale
  vector.print %v : index
  return
}

func.func @ssve() attributes {arm_locally_streaming} {
  %v = vector.vscale
  vector.print %v : index
  %s = vector.step : vector<[2]xindex>
  vector.print %s : vector<[2]xindex>
  func.call @sve() : () -> ()
  func.call @compatible() : () -> ()
  %w = vector.vscale
  vector.print %w : index
  return
}

func.func @svl() {
  %b = arm_sme.streaming_vl <byte>
  %h = arm_sme.streaming_vl <half>
  %w = arm_sme.streaming_vl <word>
  %d = arm_sme.streaming_vl <double>
  vector.print %b : index
  vector.print %h : index
  vector.print %w : index
  vector.print %d : index
  return
}

func.func @main() {
  %c128 = arith.constant 128 : i32
  %c256 = arith.constant 256 : i32
  %c512 = arith.constant 512 : i32
  func.call @setArmVLBits(%c128) : (i32) -> ()
  func.call @setArmSVLBits(%c256) : (i32) -> ()

  // CHECK-LABEL: vl 128 svl 256
  // CHECK-NEXT: 1
  // CHECK-NEXT: ( 0, 1 )
  // CHECK-NEXT: 2
  // CHECK-NEXT: ( 0, 1, 2, 3 )
  // CHECK-NEXT: 1
  // CHECK-NEXT: ( 0, 1 )
  // CHECK-NEXT: 2
  // CHECK-NEXT: 2
  // CHECK-NEXT: 1
  // CHECK-NEXT: 32
  // CHECK-NEXT: 16
  // CHECK-NEXT: 8
  // CHECK-NEXT: 4
  vector.print str "vl 128 svl 256\n"
  func.call @sve() : () -> ()
  func.call @ssve() : () -> ()
  func.call @compatible() : () -> ()
  func.call @svl() : () -> ()

  // CHECK-LABEL: vl 128 svl 512
  // CHECK-NEXT: 1
  // CHECK-NEXT: ( 0, 1 )
  // CHECK-NEXT: 4
  // CHECK-NEXT: ( 0, 1, 2, 3, 4, 5, 6, 7 )
  // CHECK-NEXT: 1
  // CHECK-NEXT: ( 0, 1 )
  // CHECK-NEXT: 4
  // CHECK-NEXT: 4
  // CHECK-NEXT: 64
  // CHECK-NEXT: 32
  // CHECK-NEXT: 16
  // CHECK-NEXT: 8
  vector.print str "vl 128 svl 512\n"
  func.call @setArmSVLBits(%c512) : (i32) -> ()
  func.call @sve() : () -> ()
  func.call @ssve() : () -> ()
  func.call @svl() : () -> ()

  // CHECK-LABEL: vl 256 svl 512
  // CHECK-NEXT: 2
  // CHECK-NEXT: ( 0, 1, 2, 3 )
  // CHECK-NEXT: 4
  // CHECK-NEXT: ( 0, 1, 2, 3, 4, 5, 6, 7 )
  // CHECK-NEXT: 2
  // CHECK-NEXT: ( 0, 1, 2, 3 )
  // CHECK-NEXT: 4
  // CHECK-NEXT: 4
  // CHECK-NEXT: 2
  vector.print str "vl 256 svl 512\n"
  func.call @setArmVLBits(%c256) : (i32) -> ()
  func.call @sve() : () -> ()
  func.call @ssve() : () -> ()
  func.call @compatible() : () -> ()
  return
}
