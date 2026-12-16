// Queue 675 (674-Q4 (b)): Math's functions and ** as V8 gives them, bit for bit on every host. Each line is the expression,
// the binary64's bits and String of it; the inputs are where arm64's Go math (jsi's before 675) differs from the pinned V8's
// functions (arbace/js/jsmath: llvm-libc's correctly rounded ones, its atan and atan2, V8's fdlibm acosh, asinh and atanh,
// musl's pow behind V8's math::pow, Math.hypot's Torque builtin). math-bits.out is derived by math-bits-derive.go.txt
// (bin/jsi fma-check), to be recorded from the pinned Chromium in the oracle tier (bin/jsi fma-check --record).
const f64 = new Float64Array(1), u64 = new BigUint64Array(f64.buffer);
function show(label, x) {
  f64[0] = x;
  print(label + " " + u64[0].toString(16).padStart(16, "0") + " " + String(x));
}
show("Math.sin(8.37784318505527)", Math.sin(8.37784318505527));
show("Math.sin(-6.975216737651786)", Math.sin(-6.975216737651786));
show("Math.sin(1e+300)", Math.sin(1e+300));
show("Math.cos(-5.172248658694045)", Math.cos(-5.172248658694045));
show("Math.tan(-0.8235085313963852)", Math.tan(-0.8235085313963852));
show("Math.asin(0.3913781495298361)", Math.asin(0.3913781495298361));
show("Math.asin(0.6669098803912634)", Math.asin(0.6669098803912634));
show("Math.acos(-0.7397965655358953)", Math.acos(-0.7397965655358953));
show("Math.atan(12.087941524054404)", Math.atan(12.087941524054404));
show("Math.atan(2.0415188436342513)", Math.atan(2.0415188436342513));
show("Math.atan2(-17.00433713622204, 8.743269597585236)", Math.atan2(-17.00433713622204, 8.743269597585236));
show("Math.atan2(9.763006047407835, 14.753874424874187)", Math.atan2(9.763006047407835, 14.753874424874187));
show("Math.exp(16.993736485331034)", Math.exp(16.993736485331034));
show("Math.expm1(-1.806527723437115)", Math.expm1(-1.806527723437115));
show("Math.expm1(1.6054763628966084)", Math.expm1(1.6054763628966084));
show("Math.log(91.72889531109833)", Math.log(91.72889531109833));
show("Math.log1p(0.705863925065885)", Math.log1p(0.705863925065885));
show("Math.log1p(4.540215212262185)", Math.log1p(4.540215212262185));
show("Math.log2(90.96515257549834)", Math.log2(90.96515257549834));
show("Math.log10(56.202589056702145)", Math.log10(56.202589056702145));
show("Math.cbrt(-99.00299670077436)", Math.cbrt(-99.00299670077436));
show("Math.sinh(-1.1184951489958999)", Math.sinh(-1.1184951489958999));
show("Math.cosh(-1.3053155413947437)", Math.cosh(-1.3053155413947437));
show("Math.tanh(-0.6816842750290945)", Math.tanh(-0.6816842750290945));
show("Math.asinh(-2.700223376315148)", Math.asinh(-2.700223376315148));
show("Math.acosh(6.163937313608086)", Math.acosh(6.163937313608086));
show("Math.atanh(-0.8600826893907527)", Math.atanh(-0.8600826893907527));
show("Math.pow(17.585479866660748, -1.219810480018243)", Math.pow(17.585479866660748, -1.219810480018243));
show("5.359844253687176 ** 7.999394420583221", 5.359844253687176 ** 7.999394420583221);
show("11.269494484049785 ** 7.643748313391772", 11.269494484049785 ** 7.643748313391772);
show("1.1 ** 2", 1.1 ** 2);
show("Math.pow(2, 0.5)", Math.pow(2, 0.5));
show("Math.hypot(15.754843800395816, 19.697602911157276)", Math.hypot(15.754843800395816, 19.697602911157276));
show("Math.hypot(10.970226556517357, 14.415465111186192)", Math.hypot(10.970226556517357, 14.415465111186192));
show("Math.hypot(1.1, 2.2, 3.3)", Math.hypot(1.1, 2.2, 3.3));
show("Math.hypot(0.1, 0.2, 0.3, 0.4, 0.5)", Math.hypot(0.1, 0.2, 0.3, 0.4, 0.5));
