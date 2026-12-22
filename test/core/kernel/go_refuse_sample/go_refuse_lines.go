// The refusals' sample's second file: /*line directives, which make goi's lines keys of positions within a line (the
// frames' lines the directives'), the unit's locations the source's lines: its functions and initializers goi's.
package main

func pick(xs []uint16, i uint8) (r uint16) {
	defer func() {
		if recover() != nil {
			r = 99
		}
	}()
	return xs /*line :999:1*/ [i]
}

var picked = pick([]uint16{1, 2}, 5)
