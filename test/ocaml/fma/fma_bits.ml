(* Queue 675 (674-Q3 (a), 674-Q4 (b)): oi's floats at full precision, the reference's on every host. OCaml on Alpine is C:
   unfused arithmetic and musl's libm, so each caml_*_float transcendental is go/arbace/libm's (musl 1.2.6) and no product of
   oi's runtime fuses with a sum. Each line: a name, the value with %h (its bits) and with %.17g. 674's six inputs first, then
   one argument for each function where go1.27.1's math on arm64 and musl differ, then products feeding sums (OCaml's own
   Complex over the runtime's primitives, and Float.fma, the one fused operation). The expected output, fma_bits.out, is derived
   (not run) by fma_bits_derive.go.txt from go/arbace/libm until the oracle tier records the pinned OCaml's over it (bin/oi
   fma-check --record); bin/oi fma-check checks both. *)
let p name x = Printf.printf "%s %h %.17g\n" name x x
let c name (z : Complex.t) = p (name ^ ".re") z.re; p (name ^ ".im") z.im

let () =
  p "sin(-6.975216737651786)" (Float.sin (-6.975216737651786));
  p "atan(2.0415188436342513)" (Float.atan 2.0415188436342513);
  p "asin(0.6669098803912634)" (Float.asin 0.6669098803912634);
  p "log1p(4.540215212262185)" (Float.log1p 4.540215212262185);
  p "expm1(1.6054763628966084)" (Float.expm1 1.6054763628966084);
  p "atan2(9.763006047407835,14.753874424874187)" (Float.atan2 9.763006047407835 14.753874424874187);
  p "exp(8.8710708860371)" (Float.exp 8.8710708860371);
  p "exp2(-17.45019046364724)" (Float.exp2 (-17.45019046364724));
  p "expm1(-0.41097832930443723)" (Float.expm1 (-0.41097832930443723));
  p "log(12.337016040976827)" (Float.log 12.337016040976827);
  p "log10(94.07030497861084)" (Float.log10 94.07030497861084);
  p "log2(19.404573121562905)" (Float.log2 19.404573121562905);
  p "log1p(0.6453068295132057)" (Float.log1p 0.6453068295132057);
  p "cbrt(19.082793648883523)" (Float.cbrt 19.082793648883523);
  p "sin(-6.991052276826407)" (Float.sin (-6.991052276826407));
  p "cos(-3.236269415944272)" (Float.cos (-3.236269415944272));
  p "tan(6.044833636975218)" (Float.tan 6.044833636975218);
  p "asin(0.8491152729510516)" (Float.asin 0.8491152729510516);
  p "acos(0.7405579222655259)" (Float.acos 0.7405579222655259);
  p "atan(-3.8439228600741915)" (Float.atan (-3.8439228600741915));
  p "sinh(0.00589679501953988)" (Float.sinh 0.00589679501953988);
  p "cosh(3.251162864426387)" (Float.cosh 3.251162864426387);
  p "tanh(-0.23753584030415265)" (Float.tanh (-0.23753584030415265));
  p "asinh(-2.554867850124938)" (Float.asinh (-2.554867850124938));
  p "acosh(11.746934898758933)" (Float.acosh 11.746934898758933);
  p "atanh(0.15949237964462037)" (Float.atanh 0.15949237964462037);
  p "erf(0.9897660928719736)" (Float.erf 0.9897660928719736);
  p "erfc(2.633065888401691)" (Float.erfc 2.633065888401691);
  p "pow(16.631751715038494,3.260921942730227)" (Float.pow 16.631751715038494 3.260921942730227);
  p "atan2(18.230687143363312,5.428666393637206)" (Float.atan2 18.230687143363312 5.428666393637206);
  p "hypot(3.5368782148238767,14.875717428326958)" (Float.hypot 3.5368782148238767 14.875717428326958);
  let a = 0x1.0000002p+0 and b = 0x1.0000004p+0 in
  p "a*a-b" (a *. a -. b);
  p "fma(a,a,-b)" (Float.fma a a (-. b));
  p "rem(10.0,0.1)" (Float.rem 10.0 0.1);
  c "mul(a+ai,a+ai)" (Complex.mul { re = a; im = a } { re = a; im = a });
  c "div(1+2i,3+4i)" (Complex.div { re = 1.0; im = 2.0 } { re = 3.0; im = 4.0 });
  c "exp(1+2i)" (Complex.exp { re = 1.0; im = 2.0 });
  c "log(1+2i)" (Complex.log { re = 1.0; im = 2.0 });
  c "pow(1+2i,0.5+0.25i)" (Complex.pow { re = 1.0; im = 2.0 } { re = 0.5; im = 0.25 });
  c "sqrt(1+2i)" (Complex.sqrt { re = 1.0; im = 2.0 })
