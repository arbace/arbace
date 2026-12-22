// The box sample of CR11's Go slice 2 (doc/core/SPEC.md §28.10, CR11-G25 (b)): several values of one operation (a call's
// results, a comma-ok pair) passed, returned or assigned to interface targets, each boxed by the unit's obj.box {:ifaces}.
package main

import "fmt"

type celsius int

func (c celsius) String() string { return fmt.Sprintf("%d°C", int(c)) }

func two() (celsius, string) { return 21, "a" }

func pair() (fmt.Stringer, any) { return two() }

func main() {
	fmt.Println(two())
	s := fmt.Sprint(two())
	fmt.Println(s)
	var x, y any
	x, y = two()
	fmt.Println(x, y)
	a, b := pair()
	fmt.Println(a, b)
	c := make(chan celsius, 1)
	c <- 7
	var ok bool
	x, ok = <-c
	fmt.Println(x, ok)
	m := map[string]celsius{"k": 3}
	y, ok = m["k"]
	fmt.Println(y, ok)
	var i any = celsius(9)
	var st fmt.Stringer
	st, ok = i.(celsius)
	fmt.Println(st, ok)
}
