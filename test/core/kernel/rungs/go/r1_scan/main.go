// rungs-by-hand, shape 1: a scan over an array with a length (../../c/r1_scan.c, the fixture's own code and task). The three
// arrays read and the two written are slices, the length theirs; a prefix is cut at the call.
// Expected output: ../../expected/r1_scan.out.
package main

import "fmt"

func shortDays(shelf, sold, broken []float64, mark float64) int {
	days := 0
	for i, morning := range shelf {
		if morning-sold[i]-broken[i] < mark {
			days++
		}
	}
	return days
}

func fill(shelf, sold []float64) {
	for i := range shelf {
		shelf[i] = float64(40 - i*7%23)
		sold[i] = float64(i%4)*2.5 + 3
	}
}

func main() {
	const days = 12
	var shelf, sold, broken [days]float64

	fill(shelf[:], sold[:])
	for i := range broken {
		broken[i] = sold[i] * 0.125
	}
	for mark := 5; mark <= 35; mark += 5 {
		fmt.Printf("under %d: %d days\n", mark, shortDays(shelf[:], sold[:], broken[:], float64(mark)))
	}
	fmt.Printf("the first 5 days: %d\n", shortDays(shelf[:5], sold[:5], broken[:5], 22.5))
	fmt.Printf("the last: %.1f less %.1f\n", shelf[days-1], sold[days-1])
}
