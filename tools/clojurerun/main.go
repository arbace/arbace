// Command clojurerun runs a Clojure namespace's core unit (doc/core/SPEC.md §21, CR9's pilot, queue 693) on CR7's evaluator,
// go/arbace/coremanaged over si's machine (P1, ruled 2026-12-17), and probes its globals: for each line of PROBES (ID TAB V TAB
// NAME, a global's value; or ID TAB C TAB NAME TAB ARG..., the global called, each ARG D:HEX a double's bits or J:N a long), a
// fresh machine runs the unit's forms, then the probe, and its result is printed as ID TAB TEXT: D HEX (a double's bits), J N (a
// long), I N (an Integer), E CLASS MESSAGE (a Java exception the call threw), T MESSAGE (a trap of the dialects or of a JVM
// member's operands), X TYPE (another value). Usage: clojurerun UNIT PROBES. Status 0, 3 a unit refused, 70 an internal failure.
//
// The JVM members a unit names by `core.fn-ref {:prim ["jvm" MEMBER DESC]}` (CR9-5 (b): the pilot's stopgap only; CR9 proper
// calls them by the managed obj.call, CR9-5 (a)) are registered here. Their code is jrt's own (P2): java.lang.Math's statics
// from go/arbace/jrt/math.ae, fdlibm.ae and numconv.ae, printed by repr/go into the package arbace/jrtmath beside this tool
// (bin/lib/core/clojure-build, with jrtmath_stubs.go for the few jrt names those three files use). RT's casts are
// arbace/lang/RT.ae's longCast, doubleCast and intCast over si's values (int64 as Long, float64 as Double, JInt as Integer),
// their messages Java's; a Go run-time division by zero is ArithmeticException("/ by zero"), as jrt's FromRuntimeError makes it.
package main

import (
	"bufio"
	"fmt"
	"math"
	"os"
	"runtime"
	"strconv"
	"strings"

	"arbace/coremanaged"
	"arbace/jrtmath"
	"arbace/scm"
)

// JInt is a java.lang.Integer in si's world: si has one exact integer type, Java two.
type JInt int32

// JavaThrow is a Java exception a JVM member threw, raised on si's machine.
type JavaThrow struct{ Class, Msg string }

func trap(format string, a ...any) { panic(&coremanaged.Trap{Msg: fmt.Sprintf(format, a...)}) }

func throw(class, msg string) { scm.RaiseObj(&JavaThrow{class, msg}) }

// javaDouble is Double.toString's text of d (for the casts' messages).
func javaDouble(d float64) string {
	switch {
	case math.IsNaN(d):
		return "NaN"
	case math.IsInf(d, 1):
		return "Infinity"
	case math.IsInf(d, -1):
		return "-Infinity"
	case d == 0:
		if math.Signbit(d) {
			return "-0.0"
		}
		return "0.0"
	}
	a := math.Abs(d)
	sign := ""
	if d < 0 {
		sign = "-"
	}
	if a >= 1e-3 && a < 1e7 {
		s := strconv.FormatFloat(a, 'f', -1, 64)
		if !strings.Contains(s, ".") {
			s += ".0"
		}
		return sign + s
	}
	s := strconv.FormatFloat(a, 'e', -1, 64)
	i := strings.IndexByte(s, 'e')
	m, e := s[:i], s[i+1:]
	if !strings.Contains(m, ".") {
		m += ".0"
	}
	if e[0] == '+' {
		e = e[1:]
	}
	e = strings.TrimLeft(e, "0")
	if strings.HasPrefix(e, "-") {
		e = "-" + strings.TrimLeft(e[1:], "0")
	}
	if e == "" {
		e = "0"
	}
	return sign + m + "E" + e
}

// guard runs a JVM member's Go code: jrt's exceptions raised as Java's on si's machine.
func guard(f func() any) (v any) {
	defer func() {
		if r := recover(); r != nil {
			switch x := r.(type) {
			case *jrtmath.Thrown:
				throw(x.Class, x.Msg)
			case runtime.Error:
				if strings.Contains(x.Error(), "integer divide by zero") {
					throw("java.lang.ArithmeticException", "/ by zero")
				}
				panic(r)
			default:
				panic(r)
			}
		}
	}()
	return f()
}

func dArg(m string, x any) float64 {
	if d, ok := x.(float64); ok {
		return d
	}
	trap("jvm %s: a double operand expected, %T given", m, x)
	return 0
}

func jArg(m string, x any) int64 {
	if n, ok := x.(int64); ok {
		return n
	}
	trap("jvm %s: a long operand expected, %T given", m, x)
	return 0
}

func iArg(m string, x any) int32 {
	if n, ok := x.(int64); ok && n == int64(int32(n)) {
		return int32(n)
	}
	trap("jvm %s: an int operand expected, %T %v given", m, x, x)
	return 0
}

func def(key string, n int, f func(a []any) any) {
	coremanaged.JVMStatics[key] = &scm.Prim{Name: key, Min: n, Max: n, Fn: func(a []any) any { return guard(func() any { return f(a) }) }}
}

func longCastD(x float64) int64 {
	if x < -9.223372036854775808e18 || x > 9.223372036854775807e18 {
		throw("java.lang.IllegalArgumentException", "Value out of range for long: "+javaDouble(x))
	}
	return jrtmath.D2L(x)
}

// RT.longCast(Object): arbace/lang/RT.ae's, over si's numbers.
func longCast(x any) int64 {
	switch v := x.(type) {
	case int64:
		return v
	case JInt:
		return int64(v)
	case float64:
		return longCastD(v)
	}
	trap("jvm RT/longCast: no number: %T", x)
	return 0
}

func toIntExact(n int64) int64 {
	if n != int64(int32(n)) {
		throw("java.lang.ArithmeticException", "integer overflow")
	}
	return n
}

func register() {
	d1 := map[string]func(float64) float64{
		"acos": jrtmath.Math_Acos_D__D, "asin": jrtmath.Math_Asin_D__D, "atan": jrtmath.Math_Atan_D__D, "cbrt": jrtmath.Math_Cbrt_D__D,
		"ceil": jrtmath.Math_Ceil_D__D, "cos": jrtmath.Math_Cos_D__D, "cosh": jrtmath.Math_Cosh_D__D, "exp": jrtmath.Math_Exp_D__D,
		"expm1": jrtmath.Math_Expm1_D__D, "floor": jrtmath.Math_Floor_D__D, "log": jrtmath.Math_Log_D__D, "log10": jrtmath.Math_Log10_D__D,
		"log1p": jrtmath.Math_Log1p_D__D, "nextDown": jrtmath.Math_NextDown_D__D, "nextUp": jrtmath.Math_NextUp_D__D,
		"rint": jrtmath.Math_Rint_D__D, "signum": jrtmath.Math_Signum_D__D, "sin": jrtmath.Math_Sin_D__D, "sinh": jrtmath.Math_Sinh_D__D,
		"sqrt": jrtmath.Math_Sqrt_D__D, "tan": jrtmath.Math_Tan_D__D, "tanh": jrtmath.Math_Tanh_D__D,
		"toDegrees": jrtmath.Math_ToDegrees_D__D, "toRadians": jrtmath.Math_ToRadians_D__D, "ulp": jrtmath.Math_Ulp_D__D,
	}
	for nm, f := range d1 {
		nm, f := "java.lang.Math/"+nm, f
		def(nm+" (D)D", 1, func(a []any) any { return f(dArg(nm, a[0])) })
	}
	d2 := map[string]func(float64, float64) float64{
		"IEEEremainder": jrtmath.Math_IEEEremainder_D_D__D, "atan2": jrtmath.Math_Atan2_D_D__D, "copySign": jrtmath.Math_CopySign_D_D__D,
		"hypot": jrtmath.Math_Hypot_D_D__D, "nextAfter": jrtmath.Math_NextAfter_D_D__D, "pow": jrtmath.Math_Pow_D_D__D,
	}
	for nm, f := range d2 {
		nm, f := "java.lang.Math/"+nm, f
		def(nm+" (DD)D", 2, func(a []any) any { return f(dArg(nm, a[0]), dArg(nm, a[1])) })
	}
	j2 := map[string]func(int64, int64) int64{
		"addExact": jrtmath.Math_AddExact_J_J__J, "subtractExact": jrtmath.Math_SubtractExact_J_J__J,
		"multiplyExact": jrtmath.Math_MultiplyExact_J_J__J, "floorDiv": jrtmath.Math_FloorDiv_J_J__J, "floorMod": jrtmath.Math_FloorMod_J_J__J,
	}
	for nm, f := range j2 {
		nm, f := "java.lang.Math/"+nm, f
		def(nm+" (JJ)J", 2, func(a []any) any { return f(jArg(nm, a[0]), jArg(nm, a[1])) })
	}
	j1 := map[string]func(int64) int64{
		"incrementExact": jrtmath.Math_IncrementExact_J__J, "decrementExact": jrtmath.Math_DecrementExact_J__J,
		"negateExact": jrtmath.Math_NegateExact_J__J,
	}
	for nm, f := range j1 {
		nm, f := "java.lang.Math/"+nm, f
		def(nm+" (J)J", 1, func(a []any) any { return f(jArg(nm, a[0])) })
	}
	def("java.lang.Math/scalb (DI)D", 2, func(a []any) any { return jrtmath.Math_Scalb_D_I__D(dArg("scalb", a[0]), iArg("scalb", a[1])) })
	def("java.lang.Math/random ()D", 0, func(a []any) any { return jrtmath.Math_Random__D() })
	def("java.lang.Math/getExponent (D)I", 1, func(a []any) any { return int64(jrtmath.Math_GetExponent_D__I(dArg("getExponent", a[0]))) })
	def("java.lang.Math/round (D)J", 1, func(a []any) any { return jrtmath.Math_Round_D__J(dArg("round", a[0])) })
	def("java.lang.Math/E D", 0, func(a []any) any { return jrtmath.Math_E })
	def("java.lang.Math/PI D", 0, func(a []any) any { return jrtmath.Math_PI })
	// RT's casts of an Object (arbace/lang/RT.ae) and of a long
	def("arbace.lang.RT/doubleCast (Ljava/lang/Object;)D", 1, func(a []any) any {
		switch v := a[0].(type) {
		case float64:
			return v
		case int64:
			return float64(v)
		case JInt:
			return float64(v)
		}
		trap("jvm RT/doubleCast: no number: %T", a[0])
		return nil
	})
	def("arbace.lang.RT/longCast (Ljava/lang/Object;)J", 1, func(a []any) any { return longCast(a[0]) })
	def("arbace.lang.RT/intCast (Ljava/lang/Object;)I", 1, func(a []any) any {
		if v, ok := a[0].(JInt); ok {
			return int64(v)
		}
		return toIntExact(longCast(a[0]))
	})
	def("arbace.lang.RT/intCast (J)I", 1, func(a []any) any { return toIntExact(jArg("RT/intCast", a[0])) })
	// the boxes (c2j's box: valueOf) and the int's widening
	def("java.lang.Double/valueOf (D)Ljava/lang/Double;", 1, func(a []any) any { return dArg("Double/valueOf", a[0]) })
	def("java.lang.Long/valueOf (J)Ljava/lang/Long;", 1, func(a []any) any { return jArg("Long/valueOf", a[0]) })
	def("java.lang.Integer/valueOf (I)Ljava/lang/Integer;", 1, func(a []any) any { return JInt(iArg("Integer/valueOf", a[0])) })
	def("i2l (I)J", 1, func(a []any) any { return int64(iArg("i2l", a[0])) })
}

func text(v any) string {
	switch x := v.(type) {
	case float64:
		return fmt.Sprintf("D %x", math.Float64bits(x))
	case int64:
		return fmt.Sprintf("J %d", x)
	case JInt:
		return fmt.Sprintf("I %d", x)
	case *JavaThrow:
		return "E " + x.Class + " " + x.Msg
	}
	return fmt.Sprintf("X %T", v)
}

func arg(s string) any {
	switch {
	case strings.HasPrefix(s, "D:"):
		b, err := strconv.ParseUint(s[2:], 16, 64)
		if err == nil {
			return math.Float64frombits(b)
		}
	case strings.HasPrefix(s, "J:"):
		n, err := strconv.ParseInt(s[2:], 10, 64)
		if err == nil {
			return n
		}
	}
	fmt.Fprintf(os.Stderr, "clojurerun: internal: an argument %q\n", s)
	os.Exit(70)
	return nil
}

// probe runs the unit on a fresh machine, then one probe: its result's text.
func probe(u *coremanaged.Unit, kind, name string, args []any) (out string) {
	defer func() {
		if r := recover(); r != nil {
			switch x := r.(type) {
			case *scm.Uncaught:
				out = text(x.Obj)
			case *coremanaged.Trap:
				out = "T " + x.Msg
			default:
				out = fmt.Sprintf("T internal: %v", r)
			}
		}
	}()
	m := scm.NewM()
	coremanaged.RunUnits(m, u)
	v := coremanaged.Global(m, name)
	if kind == "V" {
		return text(v)
	}
	return text(m.Call(v, args...))
}

func main() {
	if len(os.Args) != 3 {
		fmt.Fprintln(os.Stderr, "usage: clojurerun UNIT PROBES")
		os.Exit(70)
	}
	register()
	b, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Fprintf(os.Stderr, "clojurerun: internal: %v\n", err)
		os.Exit(70)
	}
	u, err := coremanaged.Load(string(b))
	if err != nil {
		fmt.Fprintf(os.Stderr, "clojurerun: refused: %v\n", err)
		os.Exit(3)
	}
	pf, err := os.Open(os.Args[2])
	if err != nil {
		fmt.Fprintf(os.Stderr, "clojurerun: internal: %v\n", err)
		os.Exit(70)
	}
	defer pf.Close()
	w := bufio.NewWriter(os.Stdout)
	defer w.Flush()
	sc := bufio.NewScanner(pf)
	sc.Buffer(make([]byte, 1<<20), 1<<20)
	for sc.Scan() {
		f := strings.Split(sc.Text(), "\t")
		if len(f) < 3 {
			continue
		}
		var args []any
		for _, a := range f[3:] {
			args = append(args, arg(a))
		}
		fmt.Fprintf(w, "%s\t%s\n", f[0], probe(u, f[1], strings.TrimPrefix(f[2], "#'"), args))
	}
}
