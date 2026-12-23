// Right code the machine code of which is the fault's (shape sign): an int16 made uint32, spilled, and widened without
// sign. On arm64 gc drops the extension after the reload, whose zeros are it; had the program asked for the sign and
// gc dropped that, the code would be the same. narrowspill flags it, on arm64 alone: its known limit
// (bin/narrowspill selftest keeps it known).
package main

var (
	s32 uint32
	x16 int16  = -2
	g64 uint64 = 1<<32 - 2
)

//go:noinline
func call() {}

//go:noinline
func twin() bool {
	u := uint32(x16)
	s32 = u
	call()
	return uint64(u) == g64
}

func main() { println(twin()) } // true
