// Which argument a macro's parameter gets, and where a text ends: a bracket is closed by its own sign alone; the sign `=` gives a value to a name
// where nothing but the name stands before it; an empty value is the default. Arbace's own, EPL-1.0.
	.macro loom warp, weft=twill, edge = [3 ends] selvage, dye:vararg = plain
	.ascii "{\warp/\weft/\edge/\dye}"
	.endm
	.macro bobbin, thread colour=(sea green] sky), turns
	.ascii "{\thread/\colour/\turns}"
	.endm
	.data
	loom wool [2 up) 2 down] herring bone
	loom (1 over] 1 under) satin
	loom )3 ends( 4 ends) hem
	loom ([) dark warp] pale weft) hem
	loom wool, edge=(a b), dye=madder
	loom (weft=9)  weft=8
	loom wool(weft=9) sateen
	loom [2, edge=raw]
	loom weft=rib=2+edge=1, warp=
	loom warp="", edge=, weft==
	loom linen,
	loom linen, , , ,
	loom linen, "", 5, "" , weft=7 ]
	loom linen,,,woad,edge=1 + 2=3,
	loom "a b", dye=
	bobbin silk colour= turns=4,
	bobbin 1 2 3,
	bobbin 'q 'r' , ? ` 5
	.macro heddle shaft=-1 + (2 up, tie:req, reed="8 dents"beam
	.ascii "{\shaft/\tie/\reed/\beam}"
	.endm
	heddle tie=x
	heddle , [ y beam=z ]
	.irp pick (over under] over) under, "", {left right} (1 2,
	.ascii "{\pick}"
	.endr
	.irp pick,,shed
	.ascii "{\pick}"
	.endr
	.irpc pick+12 ?'a
	.ascii "{\pick}"
	.endr
	.ifc 'a ? (b , 97?(b
	.byte 1
	.endif
	.altmacro
	loom <plain weave>"!, "<twice> [2 up) 2 down]
	loom <>, <>, <3 ends, 4
	loom warp=5 a!b <c
	.irp pick & <one <two>>"three", <>
	.ascii "{\pick}"
	.endr
	.macro reel & yarn & skein
	.ascii "{\yarn/\skein}"
	.endm
	reel 1 2
	.noaltmacro
