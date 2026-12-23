// The Go side of the shared places' litmus programs (doc/core/SPEC.md §20.7.1), its other side shared.c: Go's goroutine and C's
// thread run at the same time. shared UNIT ROUNDS [TEST]: UNIT is the lowered flat unit (bin/core-kernel shared), TEST one
// test alone. Each test is run ROUNDS times against each order C asks for; it names its allowed outcomes, every other refused, and
// those only bodies that ran at the same time can give, which it must see. stdout holds the verdicts, stderr the outcomes' counts,
// which differ by run.

package main

import (
	"fmt"
	"os"
	"slices"
	"sort"
	"strconv"
	"sync/atomic"
	"time"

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

// begin lets fn's C thread and this goroutine go on together, once: C's MEET of the round 4.
func begin(fn string, n int32) chan int64 {
	atomic.StoreInt32(ready, 0)
	atomic.StoreInt32(start, 0)
	atomic.StoreInt32(done, 0)
	end := make(chan int64, 1)
	go func() { end <- c.Call(fn, int64(n)) }()
	return end
}

// rounds runs C's fn for n rounds beside body, which gives what this side read; seen counts the outcomes. reads names the side that
// reads what the other writes (c, go or both): a side that read the other's write came second.
func rounds(fn string, n int32, reads string, body func(r int32) (int32, int32)) map[string]int {
	seen := map[string]int{}
	*d = 3
	end := begin(fn, n)
	for r := int32(4); r < n+4; r++ {
		for atomic.LoadInt32(ready) != r {
		}
		atomic.StoreInt32(x, 0)
		atomic.StoreInt32(y, 0)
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

// outcome names what C read (two values) and what Go read; the value of round r is written r, the round's before p.
func outcome(r, c1, c2, g1, g2 int32) string {
	s := ""
	for i, k := range []int32{c1, c2, g1, g2} {
		if i > 0 {
			s += " "
		}
		switch k {
		case r:
			s += "r"
		case r - 1:
			s += "p"
		default:
			s += strconv.Itoa(int(k))
		}
	}
	return s
}

var failed bool

func fail(name, why string) {
	failed = true
	fmt.Printf("%s: %s\n", name, why)
}

// floor is how many of n rounds must show that the sides met.
func floor(n int32) int { return int(n)/50 + 2 }

// judge prints a test's verdict: each outcome one of allowed, or of met, those only bodies that ran at the same time can give, which
// must be seen floor times.
func judge(name string, n int32, seen map[string]int, allowed, met []string) {
	bad, together := 0, 0
	keys := []string{}
	for k := range seen {
		keys = append(keys, k)
	}
	sort.Strings(keys)
	for _, k := range keys {
		mark := ""
		switch {
		case slices.Contains(met, k):
			together += seen[k]
		case !slices.Contains(allowed, k):
			bad += seen[k]
			mark = " FORBIDDEN"
		}
		fmt.Fprintf(os.Stderr, "%s: %s: %d%s\n", name, k, seen[k], mark)
	}
	fmt.Fprintf(os.Stderr, "%s: met in %d of %d\n", name, together, n)
	if bad > 0 {
		fail(name, "a forbidden outcome")
		return
	}
	if together < floor(n) {
		fail(name, "the sides did not meet")
		return
	}
	fmt.Printf("%s: only allowed outcomes, the sides met\n", name)
}

func sb(n int32) {
	for _, o := range []string{"rlx", "ar", "sc"} {
		judge("sb "+o, n, rounds("sb_"+o, n, "both", func(r int32) (int32, int32) {
			atomic.StoreInt32(y, 1)
			return atomic.LoadInt32(x), 0
		}), []string{"0 0 1 0", "1 0 0 0"}, []string{"1 0 1 0"})
	}
}

func lb(n int32) {
	for _, o := range []string{"rlx", "ar"} {
		judge("lb "+o, n, rounds("lb_"+o, n, "both", func(r int32) (int32, int32) {
			a := atomic.LoadInt32(x)
			atomic.StoreInt32(y, 1)
			return a, 0
		}), []string{"0 0 1 0", "1 0 0 0"}, []string{"0 0 0 0"})
	}
}

func mp(n int32) {
	for _, o := range []string{"rlx", "ar"} {
		judge("mp C writes "+o, n, rounds("mpw_"+o, n, "go", func(r int32) (int32, int32) {
			a := atomic.LoadInt32(x)
			return a, *d
		}), []string{"0 0 0 p", "0 0 r r"}, []string{"0 0 0 r"})
		judge("mp C reads "+o, n, rounds("mpr_"+o, n, "c", func(r int32) (int32, int32) {
			*d = r
			atomic.StoreInt32(x, r)
			return 0, 0
		}), []string{"0 p 0 0", "r r 0 0"}, []string{"0 r 0 0"})
	}
}

func co(n int32) {
	judge("co C writes", n, rounds("cow_rlx", n, "go", func(r int32) (int32, int32) {
		a := atomic.LoadInt32(x)
		return a, atomic.LoadInt32(x)
	}), []string{"0 0 0 0", "0 0 2 2"}, []string{"0 0 0 1", "0 0 0 2", "0 0 1 1", "0 0 1 2"})
	judge("co C reads", n, rounds("cor_rlx", n, "c", func(r int32) (int32, int32) {
		atomic.StoreInt32(x, 1)
		atomic.StoreInt32(x, 2)
		return 0, 0
	}), []string{"0 0 0 0", "2 2 0 0"}, []string{"0 1 0 0", "0 2 0 0", "1 1 0 0", "1 2 0 0"})
}

// add adds from both sides, until C has added n times. pace, the turns between two adds of Go's, is held where C's add comes between
// them as often as not: a read-modify-write that is not one loses updates there.
func add(n int32) {
	for _, f := range []string{"add_rlx", "add_sc", "add_cas"} {
		atomic.StoreInt64(sum, 0)
		end := begin(f, n)
		for atomic.LoadInt32(ready) != 4 {
		}
		atomic.StoreInt32(start, 4)
		mine, between, last, pace := int64(0), 0, int64(0), int32(0)
		for atomic.LoadInt32(done) != 4 {
			k := atomic.AddInt64(sum, 5)
			mine++
			if k != last+5 {
				between++
				if pace > 0 {
					pace -= 1 + pace/64
				}
			} else {
				pace += 1 + pace/64
			}
			last = k
			spin(pace)
		}
		<-end
		got, want := atomic.LoadInt64(sum), mine*5+int64(n)*3
		fmt.Fprintf(os.Stderr, "%s: C's adds between two of Go's %d times, Go's adds %d, sum %d of %d\n", f, between, mine, got, want)
		switch {
		case got != want:
			fail(f, "updates lost")
		case between < floor(n):
			fail(f, "the sides did not meet")
		default:
			fmt.Printf("%s: the sum exact, the sides met\n", f)
		}
	}
}

// wait hands turn over n times a batch: C's when odd. In one round of two Go watches for its turn and stores pace turns after C's
// store, held where C is about to wait: its value changes before it has the lock as often as not. In the other round Go waits too.
// The sides have met when late, the waits that found the value changed when they took the lock (the moment a lost wake would need),
// reaches need: batches of n rounds run until it does, or until waitBound has passed (shared-wait-1223: a fixed n rounds failed runs
// in which nothing went wrong, late 0 to 11 of the 27 needed at 5000 rounds on four loaded cores, no turn lost). A lost wake is a
// side waiting for ever (the run's limit) or turns lost; a moment never met is the bound passed with late short.
func wait(n int32) {
	need := int64(floor(n)/4 + 2) // the moment is short, seen less often than the others' (none on one processor)
	t0 := time.Now()
	pace := int32(0)
	batches := 0
	lost := false
	for {
		batches++
		atomic.StoreInt32(turn, 0)
		end := make(chan int64, 1)
		go func() { end <- c.Call("pingpong", int64(n)) }()
		for i := int32(0); i < n; i++ {
			t := atomic.LoadInt32(turn)
			for k := 0; t&1 == 1; k++ {
				if i&1 == 1 || k > 100000 {
					c.Wait32(turn, t)
				}
				t = atomic.LoadInt32(turn)
			}
			spin(pace)
			atomic.StoreInt32(turn, t+1)
			switch woken := c.Wake32(turn); {
			case i&1 == 1:
			case woken == 0:
				pace += 1 + pace/64
			case pace > 0:
				pace -= 1 + pace/64
			}
		}
		<-end
		if atomic.LoadInt32(turn) != 2*n {
			lost = true
		}
		if lost || c.Late("turn") >= need || time.Since(t0) > waitBound() {
			break
		}
	}
	late := c.Late("turn")
	fmt.Fprintf(os.Stderr, "wait: the value changed between a side's read and its wait %d times of %d (%d needed), %d batches of %d rounds in %.0f s, Go's store %d turns after C's\n",
		late, int64(batches)*int64(n), need, batches, n, time.Since(t0).Seconds(), pace)
	switch {
	case lost:
		fail("wait", "turns lost")
	case late < need:
		fail("wait", "the sides did not meet")
	default:
		fmt.Println("wait: no wake lost, the sides met")
	}
}

// waitBound is how long wait runs batches for the sides to meet: CORE_SHARED_WAIT_S seconds, default 240 (a loaded host's runs met
// within a few batches of 5000 rounds, about 10 s each on the evaluator; the run's limit, bin/lib/core/shared's, is 600 s and more).
func waitBound() time.Duration {
	s, err := strconv.Atoi(os.Getenv("CORE_SHARED_WAIT_S"))
	if err != nil || s <= 0 {
		s = 240
	}
	return time.Duration(s) * time.Second
}

// together counts the rounds with both sides inside at once: the proof that no lock is between them.
func together(n int32) {
	mine := 0
	both := begin("together", n)
	for r := int32(4); r < n+4; r++ {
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
	if all < floor(n) {
		fail("together", "the sides did not run at the same time")
		return
	}
	fmt.Println("together: the sides ran at the same time")
}

// race reads what C writes with no order, twice a round, the values 2r and 2r+1: 0 is the round's before, 1 the first, 2 the second,
// -1 one no write wrote. A word is of one write, each half of two words is; the halves may be of two (torn).
func race(n int32) {
	which := func(r, k int32) int32 {
		switch k {
		case 2*r - 1:
			return 0
		case 2 * r:
			return 1
		case 2*r + 1:
			return 2
		}
		if r == 4 && k == 0 {
			return 0
		}
		return -1
	}
	judge("race of a word", n, rounds("word", n, "go", func(r int32) (int32, int32) {
		k := uint32(*v)
		for i := int32(-1); i < 2; i++ {
			if k == uint32(2*r+i)*0x10001 {
				return i + 1, 0
			}
		}
		if r == 4 && k == 0 {
			return 0, 0
		}
		return -1, 0
	}), []string{"0 0 0 0", "0 0 2 0"}, []string{"0 0 1 0"})
	torn := 0
	judge("race of two words", n, rounds("words", n, "go", func(r int32) (int32, int32) {
		k := *wide
		lo, hi := which(r, int32(k[0])), which(r, int32(k[1]))
		if lo != hi {
			torn++
		}
		return lo, hi
	}), []string{"0 0 0 0", "0 0 2 2"}, []string{"0 0 0 1", "0 0 0 2", "0 0 1 0", "0 0 1 1", "0 0 1 2", "0 0 2 0", "0 0 2 1"})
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
	for _, t := range tests {
		if only == "all" || only == t.name {
			t.run(n)
		}
	}
	if failed {
		os.Exit(1)
	}
}
