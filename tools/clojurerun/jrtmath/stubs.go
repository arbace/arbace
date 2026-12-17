// Package jrtmath is jrt's java.lang.Math for CR9's pilot (queue 693, P2, ruled 2026-12-17): go/arbace/jrt/math.ae, fdlibm.ae
// and numconv.ae, printed by repr/go into this package by bin/lib/core/clojure-build (their package clause renamed), and this
// file, which gives the few names of jrt those three files use: Java's exceptions as Thrown (tools/clojurerun raises them on
// si's machine), Str, Concat and the StrOf helpers (used only in Math.clamp's messages, which arbace.math does not wrap), and
// Math.PI and Math.E as jrt/reflect.ae's constants.
package jrtmath

import "fmt"

// Throwable_I is a Java exception a static throws.
type Throwable_I interface{ JavaClass() string }

// Thrown is a Java exception: its class and message.
type Thrown struct{ Class, Msg string }

func (t *Thrown) JavaClass() string { return t.Class }

func Str(s string) string { return s }

func ArithmeticException_New_String(m string) Throwable_I {
	return &Thrown{"java.lang.ArithmeticException", m}
}

func IllegalArgumentException_New_String(m string) Throwable_I {
	return &Thrown{"java.lang.IllegalArgumentException", m}
}

func Concat(xs ...string) string {
	r := ""
	for _, x := range xs {
		r += x
	}
	return r
}

func StrOfFloat(f float32) string  { return fmt.Sprint(f) }
func StrOfInt(i int32) string      { return fmt.Sprint(i) }
func StrOfLong(i int64) string     { return fmt.Sprint(i) }
func StrOfDouble(d float64) string { return fmt.Sprint(d) }

const (
	Math_PI float64 = 3.141592653589793
	Math_E  float64 = 2.718281828459045
)
