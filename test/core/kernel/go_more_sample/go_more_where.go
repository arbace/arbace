// The third file of go_more_sample (go_more_where.go): frames' lines of a call in a final return (an implicit return's line its value's;
// SPEC §28.12), under //line directives too.
package main

import (
	"fmt"
	"runtime"
)

func base(s string) string {
	for i := len(s) - 1; i >= 0; i-- {
		if s[i] == '/' {
			return s[i+1:]
		}
	}
	return s
}

func where() string {
	_, f, l, _ := runtime.Caller(1)
	return base(f) + ":" + itoa(l)
}

func itoa(n int) string {
	if n < 10 {
		return string(rune('0' + n))
	}
	return itoa(n/10) + string(rune('0'+n%10))
}

type T struct{}

func (T) Where() string { return where() }

func chain() string {
	return T{}.
		Where()
}

func init() { fmt.Println(T{}.Where(), chain(), slashLine()) }

func slashLine() string {
//line slash.go:40
	a := where()
//line slash.go:90
	return a + " " + where()
}
