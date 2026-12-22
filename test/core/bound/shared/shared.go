// The Go side of the shared places' litmus programs (doc/core/SPEC.md §20.7.1), its other side shared.c: Go's goroutine and C's
// thread run at the same time. shared UNIT ROUNDS [TEST [CONTROL]]: UNIT is the lowered flat unit (bin/core-kernel shared), TEST
// one test alone (all: every one). Each test is run ROUNDS times against each order C asks for; stdout holds the verdicts, stderr
// the outcomes' counts, which differ by run.

package main

import (
	"fmt"
	"os"
	"sort"
	"strconv"
	"sync/atomic"

	"arbace/coreshared"
)

var c = coreshared.Open(os.Args[1])

var (
	ready  = c.Int32("ready")
	start  = c.Int32("start")
	done   = c.Int32("done")
	r1     = c.Int32("r1")
	r2     = c.Int32("r2")
	x      = c.Int32("x")
	y      = c.Int32("y")
	inside = c.Int32("inside")
	turn   = c.Int32("turn")
	sum    = c.Int64("sum")
	d      = c.Int32("d")
	v      = c.Int32("v")
	wide   = c.Pair("wide")
)

var (
	spun  int
	delay int32 // the turns of spin by which C's body begins after start, followed round by round (meet)
)

// spin passes i turns.
func spin(i int32) {
	for ; i > 0; i-- {
		spun++
	}
}

// meet moves delay towards the round's order: later when Go was first, earlier when C was.
func meet(goFirst, cFirst bool) {
	switch {
	case goFirst:
		delay += 1 + delay/64
	case cFirst && delay > 0:
		delay -= 1 + delay/64
	}
}

// rounds runs C's fn for n rounds beside body, which gives what this side read; seen counts the outcomes. reads names the side that
// reads what the other writes (c, go or both): a side that read the other's write came second.
func rounds(fn string, n int32, reads string, body func(r int32) (int32, int32)) map[string]int {
	seen := map[string]int{}
	atomic.StoreInt32(ready, 0)
	atomic.StoreInt32(start, 0)
	atomic.StoreInt32(done, 0)
	end := make(chan bool)
	go func() {
		c.Call(fn, int64(n))
		end <- true
	}()
	for r := int32(3); r < n+3; r++ {
		atomic.StoreInt32(x, 0)
		atomic.StoreInt32(y, 0)
		for atomic.LoadInt32(ready) != r {
		}
		atomic.StoreInt32(start, r)
		spin(delay + r*7%64 - 32)
		a, b := body(r)
		for atomic.LoadInt32(done) != r {
		}
		c1 := atomic.LoadInt32(r1)
		seen[outcome(r, c1, atomic.LoadInt32(r2), a, b)]++
		meet(a == 0 && (c1 != 0 || reads == "go"), c1 == 0 && (a != 0 || reads == "c"))
	}
	<-end
	return seen
}

// outcome names what C read and what Go read; a value of round r is written r, one of an earlier round old (rounds count from 3).
func outcome(r, c1, c2, g1, g2 int32) string {
	s := ""
	for i, k := range []int32{c1, c2, g1, g2} {
		if i > 0 {
			s += " "
		}
		switch {
		case k == r:
			s += "r"
		case k > 2:
			s += "old"
		default:
			s += strconv.Itoa(int(k))
		}
	}
	return s
}

var failed bool

// judge prints a test's verdict: the forbidden outcomes' count, 0 unless the run is a control's.
func judge(name string, seen map[string]int, forbidden func(o string) bool) {
	bad := 0
	keys := []string{}
	for k := range seen {
		keys = append(keys, k)
	}
	sort.Strings(keys)
	for _, k := range keys {
		mark := ""
		if forbidden(k) {
			bad += seen[k]
			mark = " FORBIDDEN"
		}
		fmt.Fprintf(os.Stderr, "%s: %s: %d%s\n", name, k, seen[k], mark)
	}
	if bad > 0 {
		failed = true
		fmt.Printf("%s: a forbidden outcome\n", name)
		return
	}
	fmt.Printf("%s: forbidden 0\n", name)
}

func is(os ...string) func(string) bool {
	return func(o string) bool {
		for _, k := range os {
			if o == k {
				return true
			}
		}
		return false
	}
}

func sb(n int32) {
	for _, o := range []string{"rlx", "ar", "sc"} {
		judge("sb "+o, rounds("sb_"+o, n, "both", func(r int32) (int32, int32) {
			atomic.StoreInt32(y, 1)
			return atomic.LoadInt32(x), 0
		}), is("0 0 0 0"))
	}
}

func lb(n int32) {
	for _, o := range []string{"rlx", "ar"} {
		judge("lb "+o, rounds("lb_"+o, n, "both", func(r int32) (int32, int32) {
			a := atomic.LoadInt32(x)
			atomic.StoreInt32(y, 1)
			return a, 0
		}), is("1 0 1 0"))
	}
}

func mp(n int32) {
	for _, o := range []string{"rlx", "ar"} {
		judge("mp C writes "+o, rounds("mpw_"+o, n, "go", func(r int32) (int32, int32) {
			a := atomic.LoadInt32(x)
			return a, *d
		}), is("0 0 r old", "0 0 r 0"))
		judge("mp C reads "+o, rounds("mpr_"+o, n, "c", func(r int32) (int32, int32) {
			*d = r
			atomic.StoreInt32(x, r)
			return 0, 0
		}), is("r old 0 0", "r 0 0 0"))
	}
}

func co(n int32) {
	judge("co C writes", rounds("cow_rlx", n, "go", func(r int32) (int32, int32) {
		a := atomic.LoadInt32(x)
		return a, atomic.LoadInt32(x)
	}), is("0 0 1 0", "0 0 2 0", "0 0 2 1"))
	judge("co C reads", rounds("cor_rlx", n, "c", func(r int32) (int32, int32) {
		atomic.StoreInt32(x, 1)
		atomic.StoreInt32(x, 2)
		return 0, 0
	}), is("1 0 0 0", "2 0 0 0", "2 1 0 0"))
}

func add(n int32) {
	for _, f := range []string{"add_rlx", "add_sc", "add_cas"} {
		atomic.StoreInt64(sum, 0)
		end := make(chan bool)
		go func() {
			c.Call(f, int64(n))
			end <- true
		}()
		for i := int32(0); i < n; i++ {
			atomic.AddInt64(sum, 5)
		}
		<-end
		got := atomic.LoadInt64(sum)
		if got != int64(n)*8 {
			failed = true
			fmt.Fprintf(os.Stderr, "%s: %d for %d\n", f, got, int64(n)*8)
			fmt.Printf("%s: updates lost\n", f)
			continue
		}
		fmt.Printf("%s: the sum exact\n", f)
	}
}

func wait(n int32) {
	atomic.StoreInt32(turn, 0)
	end := make(chan bool)
	go func() {
		c.Call("pingpong", int64(n))
		end <- true
	}()
	for i := int32(0); i < n; i++ {
		t := atomic.LoadInt32(turn)
		for t&1 == 1 {
			c.Wait32(turn, t)
			t = atomic.LoadInt32(turn)
		}
		atomic.StoreInt32(turn, t+1)
		c.Wake32(turn)
	}
	<-end
	fmt.Printf("wait: %v\n", atomic.LoadInt32(turn) == 2*n)
}

// together finds the delay at which C and Go enter as often first as second, then counts the rounds with both inside at once.
func together(n int32) {
	mine := 0
	both := make(chan int64, 1)
	atomic.StoreInt32(ready, 0)
	atomic.StoreInt32(start, 0)
	atomic.StoreInt32(done, 0)
	go func() { both <- c.Call("together", int64(n)) }()
	for r := int32(3); r < n+3; r++ {
		for atomic.LoadInt32(ready) != r {
		}
		atomic.StoreInt32(inside, 0)
		atomic.StoreInt32(start, r)
		spin(delay)
		in := atomic.AddInt32(inside, 1)
		for i := 0; i < 4; i++ {
			atomic.LoadInt32(x)
		}
		atomic.AddInt32(inside, 16)
		meet(in == 1, in != 1)
		if in == 2 {
			mine++
		}
		for atomic.LoadInt32(done) != r {
		}
	}
	all := mine + int(<-both)
	fmt.Fprintf(os.Stderr, "together: both sides inside at once in %d of %d rounds, C %d turns after Go\n", all, n, delay)
	if all*10 < int(n) {
		failed = true
		fmt.Println("together: the sides did not run at the same time")
		return
	}
	fmt.Println("together: the sides ran at the same time")
}

// race reads what C writes with no order: a word is one some round wrote, two words may be of two rounds.
func race(n int32) {
	judge("race of a word", rounds("word", n, "go", func(r int32) (int32, int32) {
		k := *v
		switch k {
		case r * 0x10001:
			return r, 0
		case (r - 1) * 0x10001:
			return 0, 0
		}
		if r == 3 && k == 0 {
			return 0, 0
		}
		return 1, 0
	}), is("0 0 1 0"))
	torn := 0
	judge("race of two words", rounds("words", n, "go", func(r int32) (int32, int32) {
		k := *wide
		lo, hi := int32(k[0]), int32(k[1])
		if lo != hi {
			torn++
		}
		if r > 3 && (lo < r-1 || lo > r || hi < r-1 || hi > r) {
			return 1, 0
		}
		if lo == r {
			return r, 0
		}
		return 0, 0
	}), is("0 0 1 0"))
	fmt.Fprintf(os.Stderr, "race of two words: torn %d\n", torn)
}

type test struct {
	name string
	run  func(int32)
}

// The first test finds the delay the others begin with.
var tests = []test{{"together", together}, {"sb", sb}, {"mp", mp}, {"lb", lb}, {"co", co}, {"add", add}, {"wait", wait}, {"race", race}}

func main() {
	k, err := strconv.Atoi(os.Args[2])
	if err != nil {
		panic(err)
	}
	n := int32(k)
	only := "all"
	if len(os.Args) > 3 {
		only = os.Args[3]
	}
	if len(os.Args) > 4 {
		coreshared.Control = os.Args[4]
	}
	for _, t := range tests {
		if only == "all" || only == t.name {
			t.run(n)
		}
	}
	if failed {
		os.Exit(1)
	}
}
