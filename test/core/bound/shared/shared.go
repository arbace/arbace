// The Go side of the shared places' litmus programs (doc/core/SPEC.md §20.7.1), its other side shared.c: Go's goroutine and C's
// thread run at the same time. shared UNIT ROUNDS [TEST]: UNIT is the lowered flat unit (bin/core-kernel shared), TEST one
// test alone. Each test is run in batches of ROUNDS rounds against each order C asks for (batches, below); it names its allowed
// outcomes, every other refused, and those only bodies that ran at the same time can give, which it must see. stdout holds the
// verdicts, stderr the outcomes' counts, which differ by run.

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

// meet moves delay towards the round's order: later when Go was first, earlier when C was, never past maxDelay.
func meet(goFirst, cFirst bool) {
	switch {
	case goFirst && delay < maxDelay:
		delay += 1 + delay/64
	case cFirst && delay > 0:
		delay -= 1 + delay/64
	}
}

// maxDelay holds delay where C's thread is late for being slow, not for being off its processor (shared-wait-1223): on a loaded host
// C is first less often than Go, and delay grew round by round past 200000 turns (together met 20 times in 10000 rounds, a batch
// 33 s), where the evaluator's runs meet at 500 to 1000 and the compiled one at 140.
const maxDelay = 1 << 14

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

// The batches (shared-wait-1223): a test runs batches of n rounds until its sides have met as often as it needs, a batch finds a
// fault, or its bound has passed. That the sides met is chance, rare on a loaded host: n rounds alone failed runs in which nothing
// went wrong (wait's late 0 to 11 of the 27 needed at 5000 rounds on four busy cores, together, sb, mp and add the same). A fault is
// each batch's own verdict, never a reason for another batch: a forbidden outcome, updates or turns lost end the test there.

// envInt is the environment's variable name as a number, def when it is unset or not a positive one.
func envInt(name string, def int) int {
	k, err := strconv.Atoi(os.Getenv(name))
	if err != nil || k <= 0 {
		return def
	}
	return k
}

// bound is how long a test runs batches: CORE_SHARED_BOUND_S seconds, default 60. Measured on arm64 at four cores (shared-wait-1223,
// three runs and ref): a batch of 5000 rounds on the evaluator took 0.1 to 3.4 s, up to 20 s on a loaded host; one of 200000 rounds
// compiled 0.0 to 4.9 s. The bound allows some three of the slowest batches. A test whose sides met at once runs one batch.
func bound() time.Duration { return time.Duration(envInt("CORE_SHARED_BOUND_S", 60)) * time.Second }

// batches runs batch until the meetings it counts reach need, it gives a fault, or bound has passed; the meetings, the fault (empty:
// none), the batches run and how long they took. Two controls' bounds: CORE_SHARED_BATCHES_MIN batches at least (default 1: a fault
// held for a later batch) and CORE_SHARED_BATCHES_MAX at most (one processor's: wait's moment comes by preemption too, 3 times in
// 16700 rounds there, so that control holds each test to one batch, as the tests were before the batches).
func batches(need int, batch func() (int, string)) (int, string, int, time.Duration) {
	t0, met, k, least, most := time.Now(), 0, 0, envInt("CORE_SHARED_BATCHES_MIN", 1), maxBatches()
	for {
		k++
		m, fault := batch()
		met += m
		if fault != "" || (met >= need && k >= least) || k >= most || time.Since(t0) > bound() {
			return met, fault, k, time.Since(t0)
		}
	}
}

// maxBatches is the most batches a test runs: CORE_SHARED_BATCHES_MAX, unbounded but by the bound when unset.
func maxBatches() int { return envInt("CORE_SHARED_BATCHES_MAX", 1<<30) }

// verdict prints a batched test's verdict: its fault, else the sides' meetings against need (short: the batches at their most,
// or the bound passed, the host's load the likely cause), else pass.
func verdict(name string, met, need int, fault string, k int, n int32, took time.Duration, unmet, pass string) {
	fmt.Fprintf(os.Stderr, "%s: met %d times of %d needed, %d batches of %d rounds in %.1f s\n", name, met, need, k, n, took.Seconds())
	switch {
	case fault != "":
		fail(name, fault)
	case met < need && k >= maxBatches():
		fail(name, fmt.Sprintf("%s (met %d times of %d needed in %d batches, %.0f s: the batches at their most, CORE_SHARED_BATCHES_MAX)", unmet, met, need, k, took.Seconds()))
	case met < need:
		fail(name, fmt.Sprintf("%s (met %d times of %d needed in %d batches, %.0f s: the bound passed, the host's load the likely cause)", unmet, met, need, k, took.Seconds()))
	default:
		fmt.Printf("%s: %s\n", name, pass)
	}
}

// judge runs C's fn beside body in batches (rounds) and prints the verdict: each outcome one of allowed, or of met, those only bodies
// that ran at the same time can give, which must be seen floor times; one outcome of neither in a batch ends the test.
func judge(name string, n int32, fn, reads string, body func(r int32) (int32, int32), allowed, met []string) {
	seen := map[string]int{}
	together, fault, k, took := batches(floor(n), func() (int, string) {
		m, bad := 0, 0
		for o, j := range rounds(fn, n, reads, body) {
			seen[o] += j
			switch {
			case slices.Contains(met, o):
				m += j
			case !slices.Contains(allowed, o):
				bad += j
			}
		}
		if bad > 0 {
			return m, "a forbidden outcome"
		}
		return m, ""
	})
	keys := []string{}
	for o := range seen {
		keys = append(keys, o)
	}
	sort.Strings(keys)
	for _, o := range keys {
		mark := ""
		if !slices.Contains(met, o) && !slices.Contains(allowed, o) {
			mark = " FORBIDDEN"
		}
		fmt.Fprintf(os.Stderr, "%s: %s: %d%s\n", name, o, seen[o], mark)
	}
	fmt.Fprintf(os.Stderr, "%s: met in %d of %d\n", name, together, int64(k)*int64(n))
	verdict(name, together, floor(n), fault, k, n, took, "the sides did not meet", "only allowed outcomes, the sides met")
}

func sb(n int32) {
	for _, o := range []string{"rlx", "ar", "sc"} {
		judge("sb "+o, n, "sb_"+o, "both", func(r int32) (int32, int32) {
			atomic.StoreInt32(y, 1)
			return atomic.LoadInt32(x), 0
		}, []string{"0 0 1 0", "1 0 0 0"}, []string{"1 0 1 0"})
	}
}

func lb(n int32) {
	for _, o := range []string{"rlx", "ar"} {
		judge("lb "+o, n, "lb_"+o, "both", func(r int32) (int32, int32) {
			a := atomic.LoadInt32(x)
			atomic.StoreInt32(y, 1)
			return a, 0
		}, []string{"0 0 1 0", "1 0 0 0"}, []string{"0 0 0 0"})
	}
}

func mp(n int32) {
	for _, o := range []string{"rlx", "ar"} {
		judge("mp C writes "+o, n, "mpw_"+o, "go", func(r int32) (int32, int32) {
			a := atomic.LoadInt32(x)
			return a, *d
		}, []string{"0 0 0 p", "0 0 r r"}, []string{"0 0 0 r"})
		judge("mp C reads "+o, n, "mpr_"+o, "c", func(r int32) (int32, int32) {
			*d = r
			atomic.StoreInt32(x, r)
			return 0, 0
		}, []string{"0 p 0 0", "r r 0 0"}, []string{"0 r 0 0"})
	}
}

func co(n int32) {
	judge("co C writes", n, "cow_rlx", "go", func(r int32) (int32, int32) {
		a := atomic.LoadInt32(x)
		return a, atomic.LoadInt32(x)
	}, []string{"0 0 0 0", "0 0 2 2"}, []string{"0 0 0 1", "0 0 0 2", "0 0 1 1", "0 0 1 2"})
	judge("co C reads", n, "cor_rlx", "c", func(r int32) (int32, int32) {
		atomic.StoreInt32(x, 1)
		atomic.StoreInt32(x, 2)
		return 0, 0
	}, []string{"0 0 0 0", "2 2 0 0"}, []string{"0 1 0 0", "0 2 0 0", "1 1 0 0", "1 2 0 0"})
}

// add adds from both sides, until C has added n times a batch. pace, the turns between two adds of Go's, is held where C's add comes
// between them as often as not: a read-modify-write that is not one loses updates there. The sides met when C's adds came between two
// of Go's floor times; a batch whose sum is short ends the test.
func add(n int32) {
	for _, f := range []string{"add_rlx", "add_sc", "add_cas"} {
		pace, mine, sumGot, sumWant := int32(0), int64(0), int64(0), int64(0)
		between, fault, k, took := batches(floor(n), func() (int, string) {
			atomic.StoreInt64(sum, 0)
			end := begin(f, n)
			for atomic.LoadInt32(ready) != 4 {
			}
			atomic.StoreInt32(start, 4)
			m, last, b := int64(0), int64(0), 0
			for atomic.LoadInt32(done) != 4 {
				s := atomic.AddInt64(sum, 5)
				m++
				if s != last+5 {
					b++
					if pace > 0 {
						pace -= 1 + pace/64
					}
				} else {
					pace += 1 + pace/64
				}
				last = s
				spin(pace)
			}
			<-end
			got, want := atomic.LoadInt64(sum), m*5+int64(n)*3
			mine, sumGot, sumWant = mine+m, sumGot+got, sumWant+want
			if got != want {
				return b, "updates lost"
			}
			return b, ""
		})
		fmt.Fprintf(os.Stderr, "%s: C's adds between two of Go's %d times, Go's adds %d, sum %d of %d\n", f, between, mine, sumGot, sumWant)
		verdict(f, between, floor(n), fault, k, n, took, "the sides did not meet", "the sum exact, the sides met")
	}
}

// waitNeed is how many times wait's moment must be seen, whatever the rounds (shared-wait-1223): the proof that the path a lost wake
// takes was taken does not grow with them. 27 is what 5000 rounds asked before (floor(n)/4+2); n/200 asked 1002 of the compiled
// run's 200000, seen there about 45 times a batch on a loaded host (410 in 9 batches, 72 s), where the evaluator's sees 30 in 6 to 9
// batches of 5000 loaded and 909 in one unloaded.
const waitNeed = 27

// wait hands turn over n times a batch: C's when odd. In one round of two Go watches for its turn and stores pace turns after C's
// store, held where C is about to wait: its value changes before it has the lock as often as not. In the other round Go waits too.
// The sides met when late, the waits that found the value changed when they took the lock (the moment a lost wake would need), reaches
// waitNeed; turns lost end the test, and a lost wake is a side waiting for ever (the run's limit).
func wait(n int32) {
	need := waitNeed
	pace := int32(0)
	late, fault, k, took := batches(need, func() (int, string) {
		before := c.Late("turn")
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
		m := int(c.Late("turn") - before)
		if atomic.LoadInt32(turn) != 2*n {
			return m, "turns lost"
		}
		return m, ""
	})
	fmt.Fprintf(os.Stderr, "wait: the value changed between a side's read and its wait %d times of %d, Go's store %d turns after C's\n",
		late, int64(k)*int64(n), pace)
	verdict("wait", late, need, fault, k, n, took, "the sides did not meet", "no wake lost, the sides met")
}

// together counts the rounds with both sides inside at once, n rounds a batch: the proof that no lock is between them.
func together(n int32) {
	all, fault, k, took := batches(floor(n), func() (int, string) {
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
		return mine + int(<-both), ""
	})
	fmt.Fprintf(os.Stderr, "together: both sides inside at once in %d of %d rounds, C %d turns after Go\n", all, int64(k)*int64(n), delay)
	verdict("together", all, floor(n), fault, k, n, took, "the sides did not run at the same time", "the sides ran at the same time")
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
	judge("race of a word", n, "word", "go", func(r int32) (int32, int32) {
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
	}, []string{"0 0 0 0", "0 0 2 0"}, []string{"0 0 1 0"})
	torn := 0
	judge("race of two words", n, "words", "go", func(r int32) (int32, int32) {
		k := *wide
		lo, hi := which(r, int32(k[0])), which(r, int32(k[1]))
		if lo != hi {
			torn++
		}
		return lo, hi
	}, []string{"0 0 0 0", "0 0 2 2"}, []string{"0 0 0 1", "0 0 0 2", "0 0 1 0", "0 0 1 1", "0 0 1 2", "0 0 2 0", "0 0 2 1"})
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
