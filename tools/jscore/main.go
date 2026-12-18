// EXPERIMENTAL: the JavaScript pilot's twin (doc/core/JS-BRIEF.md, queue 758), not a stage of the plan. jsi's command (its
// package main printed as the library aotjsi, as bin/lib/jsi/aot.bash makes it for js2g's programs) with the core units of
// arbace.kernel.js (arbace/kernel/js.ae, J-S1, queue 782) attached through jsi's AOT registry (rt.AOTRegister,
// rt.AOTRegisterShape): a registered unit's functions run on this evaluator of the core's operations, every other unit on
// jsi's machine. As CR11's twins: the dataflow (the SSA values in the frame's registers), the control (scf.if, scf.and,
// scf.or, scf.elvis, scf.loop, scf.block, scf.break, scf.continue, scf.switch, dc.prompt, dc.wind, dc.abort, core.return,
// scf.yield) and the constants' and places' choice are the evaluator's, read from the core unit; each other operation is a
// leaf, jsi's case for the js op its `:js` names (rt's exported entry AOTCase_NAME, its statics made from the core
// operation's attributes, never from jsi's own IR).
//
// Usage: jscore jsi's arguments (run FILE, run-batch ...), with JSCORE_UNITS naming an index, a line a unit:
// SOURCE<TAB>GOAL<TAB>CORE-FILE (GOAL script, strict or module). On stderr: `jscore: registered NAME N functions`, or
// `jscore: refused NAME CLASS WHY` (the unit left to jsi's machine); jsi's `jsi aot: interp-static N` counts the functions of
// registered units that ran on the machine (0: all on the core). JSCORE_TRACE=1: a line a function entered on the core.
package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
	"strings"
	"sync"

	"arbace/aotjsi"
	"arbace/js"
	"arbace/js/ir"
	"arbace/js/lower"
	"arbace/js/rt"
)

// ---------------------------------------------------------------------------------------------------------------
// the core unit's text: a small reader of the kernel's forms (lists, vectors, maps, strings, keywords, symbols, integers)

type list []any
type vec []any
type kmap []any // key, value, ...
type kw string
type sym string

type reader struct {
	s string
	i int
}

func (r *reader) ws() {
	for r.i < len(r.s) {
		c := r.s[r.i]
		if c == ';' {
			for r.i < len(r.s) && r.s[r.i] != '\n' {
				r.i++
			}
			continue
		}
		if c == ' ' || c == '\n' || c == '\t' || c == '\r' || c == ',' {
			r.i++
			continue
		}
		return
	}
}

func (r *reader) items(end byte) []any {
	var xs []any
	for {
		r.ws()
		if r.i >= len(r.s) {
			panic("jscore: the text ends inside a form")
		}
		if r.s[r.i] == end {
			r.i++
			return xs
		}
		xs = append(xs, r.read())
	}
}

func (r *reader) read() any {
	r.ws()
	c := r.s[r.i]
	switch c {
	case '(':
		r.i++
		return list(r.items(')'))
	case '[':
		r.i++
		return vec(r.items(']'))
	case '{':
		r.i++
		return kmap(r.items('}'))
	case '"':
		r.i++
		var b strings.Builder
		for {
			c := r.s[r.i]
			r.i++
			switch c {
			case '"':
				return b.String()
			case '\\':
				e := r.s[r.i]
				r.i++
				switch e {
				case 'n':
					b.WriteByte('\n')
				case 't':
					b.WriteByte('\t')
				case 'r':
					b.WriteByte('\r')
				case 'b':
					b.WriteByte('\b')
				case 'f':
					b.WriteByte('\f')
				case 'u':
					n, _ := strconv.ParseUint(r.s[r.i:r.i+4], 16, 32)
					r.i += 4
					b.WriteRune(rune(n))
				default:
					b.WriteByte(e)
				}
			default:
				b.WriteByte(c)
			}
		}
	}
	j := r.i
	for r.i < len(r.s) && !strings.ContainsRune(" \n\t\r,()[]{}\"", rune(r.s[r.i])) {
		r.i++
	}
	t := r.s[j:r.i]
	switch {
	case t == "nil":
		return nil
	case t == "true":
		return true
	case t == "false":
		return false
	case t[0] == ':':
		return kw(t[1:])
	case (t[0] >= '0' && t[0] <= '9') || (t[0] == '-' && len(t) > 1 && t[1] >= '0' && t[1] <= '9'):
		n, err := strconv.ParseInt(t, 10, 64)
		if err != nil {
			panic("jscore: a number " + t)
		}
		return n
	}
	return sym(t)
}

func (m kmap) get(k string) any {
	for i := 0; i+1 < len(m); i += 2 {
		if x, ok := m[i].(kw); ok && string(x) == k {
			return m[i+1]
		}
	}
	return nil
}

// an operation: (op [RES] NAME [ARGS] :regions [...] :attrs {...} :loc [...] :id N)
type op struct {
	res   []int
	name  string
	args  []int
	attrs kmap
	loc   vec
	regs  []block // each region's one block
}

type block struct {
	args []int
	ops  []*op
}

func vnum(x any) int {
	s := string(x.(sym))
	n, err := strconv.Atoi(s[1:])
	if err != nil || s[0] != '%' {
		panic("jscore: not a value " + s)
	}
	return n
}

func vnums(v any) []int {
	var ns []int
	for _, x := range v.(vec) {
		ns = append(ns, vnum(x))
	}
	return ns
}

// blockOps a block's operations, its keys (:id, :from) left out
func blockOps(b list) []any {
	var xs []any
	for j := 3; j < len(b); j++ {
		if k, ok := b[j].(kw); ok && (k == "id" || k == "from") {
			j++
			continue
		}
		xs = append(xs, b[j])
	}
	return xs
}

// suspendArgs a suspension's operands: its capture's region holds one dc.abort whose region's first operation is the
// obj.new packing the continuation and the js op's operands
func suspendArgs(rs vec) []int {
	bad := refusal{"shape", "a suspension not a capture, an abort and an obj.new"}
	if len(rs) != 1 {
		panic(bad)
	}
	first := func(r any, name string) list {
		rl, ok := r.(list)
		if !ok || len(rl) != 2 {
			panic(bad)
		}
		xs := blockOps(rl[1].(list))
		if len(xs) == 0 {
			panic(bad)
		}
		o := xs[0].(list)
		if string(o[2].(sym)) != name {
			panic(bad)
		}
		return o
	}
	ab := first(rs[0], "dc.abort")
	var ars vec
	for i := 4; i+1 < len(ab); i += 2 {
		if ab[i].(kw) == "regions" {
			ars = ab[i+1].(vec)
		}
	}
	if len(ars) != 1 {
		panic(bad)
	}
	pk := first(ars[0], "obj.new")
	return vnums(pk[3].(vec)[1:])
}

func parseOp(x any) *op {
	l := x.(list)
	if len(l) < 4 || l[0] != sym("op") {
		panic("jscore: not an operation")
	}
	o := &op{res: vnums(l[1]), name: string(l[2].(sym)), args: vnums(l[3])}
	for i := 4; i+1 < len(l); i += 2 {
		switch l[i].(kw) {
		case "attrs":
			o.attrs = l[i+1].(kmap)
		case "loc":
			o.loc = l[i+1].(vec)
		case "regions":
			if o.name == "dc.capture" {
				// a suspension (SPEC §29.2): its operands the packed value's after the continuation, the region (the
				// suspend's capture, abort and obj.new) jsi's case itself
				o.args = suspendArgs(l[i+1].(vec))
				continue
			}
			for _, r := range l[i+1].(vec) {
				rl := r.(list)
				if len(rl) != 2 {
					panic("jscore: a region of " + strconv.Itoa(len(rl)-1) + " blocks")
				}
				b := rl[1].(list)
				var blk block
				for _, a := range b[2].(vec) {
					blk.args = append(blk.args, vnum(a.(vec)[0]))
				}
				for j := 3; j < len(b); j++ {
					if k, ok := b[j].(kw); ok && (k == "id" || k == "from") {
						j++
						continue
					}
					blk.ops = append(blk.ops, parseOp(b[j]))
				}
				o.regs = append(o.regs, blk)
			}
		}
	}
	return o
}

// ---------------------------------------------------------------------------------------------------------------
// the table, as arbace.kernel.js's (arbace/kernel/js.ae): the core operation each js op is lowered to (a core unit whose operation
// is not its :js's is refused)

var coreOf = map[string]string{
	"const": "core.const", "concat": "str.concat", "get-local": "place.get", "set-local": "place.set", "init-local": "place.set",
	"new-cell": "place.cell", "get-cell": "place.cell-get", "set-cell": "place.cell-set", "init-cell": "place.cell-set",
	"get-captured": "place.cell-get", "set-captured": "place.cell-set", "global-declare": "unit.global-declare",
	"global-get": "unit.global-get", "global-set": "unit.global-set", "global-typeof": "unit.global-get",
	"global-init": "unit.global-set", "name-ref": "place.lookup", "ref-get": "place.lookup", "ref-set": "place.lookup",
	"binary": "obj.send", "unary": "obj.send", "typeof": "obj.tag", "to-numeric": "obj.send", "inc": "num.generic",
	"dec": "num.generic", "to-string": "obj.send", "to-property-key": "obj.send", "require-object-coercible": "obj.send",
	"and": "scf.and", "or": "scf.or", "coalesce": "scf.elvis", "cond": "scf.if", "default": "scf.elvis",
	"get-named": "obj.send", "get": "obj.send", "set-named": "obj.send", "set": "obj.send", "object": "obj.new",
	"define-field": "obj.property", "array": "obj.new", "array-append": "obj.send", "if": "scf.if", "loop": "scf.loop",
	"for-in": "scf.loop", "switch": "scf.switch", "label": "scf.block", "break": "scf.break", "continue": "scf.continue",
	"block": "scf.scope", "throw": "dc.abort", "throw-error": "dc.abort", "return": "core.return", "result": "scf.yield",
	"completion": "place.set", "closure": "obj.closure", "call": "core.call-indirect", "new": "core.call-indirect",
	"this": "place.get", "param": "place.get", "rest": "place.get",
	// added after the first runs: the rest of the leaves that neither suspend nor reach the module loader
	"regexp": "obj.new", "template-object": "obj.new", "scope-record": "scf.scope", "with": "scf.scope",
	"name-get": "place.lookup", "name-set": "place.lookup", "name-init": "place.lookup", "name-typeof": "place.lookup",
	"name-delete": "place.lookup", "name-callee": "place.lookup", "var-set": "place.lookup", "annexb-set": "place.lookup",
	"eval-declare": "core.eval", "eval": "core.eval", "delete-named": "obj.send", "delete": "obj.send",
	"super-base": "obj.proto", "super-get-named": "obj.send", "super-get": "obj.send", "super-set-named": "obj.send",
	"super-set": "obj.send", "optional": "scf.elvis", "define-method": "obj.property", "set-prototype": "obj.proto",
	"copy-data-properties": "obj.send", "object-rest": "obj.send", "array-spread": "obj.send", "array-hole": "obj.send",
	"get-iterator": "obj.send", "iterator-step": "obj.send", "iterator-rest": "obj.send", "iterator-close": "obj.send",
	"iterator-guard": "dc.wind", "for-of": "scf.loop", "derived-return": "core.return", "debugger": "core.hint",
	"method": "obj.closure", "set-function-name": "obj.property", "super-constructor": "obj.proto",
	"super-call": "core.call-indirect", "init-fields": "obj.send", "new-target": "place.get", "callee": "place.get",
	"arguments": "obj.new", "class": "obj.class", "class-extends": "obj.class", "class-fields": "obj.property",
	"private-name": "obj.new", "private-get": "obj.get", "private-set": "obj.set", "private-in": "obj.send",
	"private-field-add": "obj.set", "private-method-add": "obj.set", "private-accessor-add": "obj.set",
	"using": "obj.send", "dispose-scope": "dc.wind",
	// suspension: dc.capture :shots :one
	"generator-start": "dc.capture", "yield": "dc.capture", "await": "dc.capture",
}

// ---------------------------------------------------------------------------------------------------------------
// an operation's js op rebuilt from the core's attributes, for its case's statics (rt.AOTStatic_NAME) and its location

func attrValue(kind string, v any) any {
	switch kind {
	case "int", "id", "target", "slot", "capture":
		return int(v.(int64))
	case "bool":
		return v.(bool)
	case "string":
		return ir.S(v.(string))
	case "sym":
		return v.(string)
	case "keyword":
		return ir.Kw(string(v.(kw)))
	case "strings", "nstrings":
		var ss []ir.Str
		for _, x := range v.(vec) {
			if x == nil {
				ss = append(ss, nil)
			} else {
				ss = append(ss, ir.S(x.(string)))
			}
		}
		return ss
	case "ints", "slots":
		var ns []int
		for _, x := range v.(vec) {
			ns = append(ns, int(x.(int64)))
		}
		return ns
	case "range":
		r := v.(vec)
		return ir.Range{int(r[0].(int64)), int(r[1].(int64))}
	case "captures":
		var cs []ir.Capture
		for _, x := range v.(vec) {
			c := x.(vec)
			cs = append(cs, ir.Capture{Captured: c[0] == kw("captured"), Index: int(c[1].(int64))})
		}
		return cs
	case "value":
		switch x := v.(type) {
		case list: // (float "TEXT" f64)
			t := x[1].(string)
			switch t {
			case "##NaN":
				return nan()
			case "##Inf":
				return inf(1)
			case "##-Inf":
				return inf(-1)
			}
			f, err := strconv.ParseFloat(t, 64)
			if err != nil {
				panic("jscore: a float " + t)
			}
			return f
		case string:
			return ir.S(x)
		case bool:
			return x
		case kw:
			return ir.Kw(string(x))
		case kmap:
			return ir.BigInt(x.get("bigint").(string))
		}
	}
	panic("jscore: an attribute of kind " + kind)
}

func nan() float64 {
	z := 0.0
	return z / z
}

func inf(s float64) float64 {
	z := 0.0
	return s / z
}

var labelKey = map[string]string{"label": "id", "loop": "id", "for-in": "id", "for-of": "id", "switch": "id", "break": "target", "continue": "target"}

// jsOp is the core operation o as its js op NAME: the attributes the js op's table declares (the core's own dropped, a
// control op's :label its :id or :target), its values, its location
func jsOp(o *op, name string) *ir.Op {
	code, ok := ir.Lookup("js." + name)
	if !ok {
		panic(refusal{"op", "no js op " + name})
	}
	spec := ir.Table[code]
	jo := &ir.Op{Code: code, Start: -1, End: -1}
	for _, r := range o.res {
		jo.Res = append(jo.Res, ir.Value(r))
	}
	for _, a := range o.args {
		jo.Args = append(jo.Args, ir.Value(a))
	}
	if len(o.loc) == 3 {
		jo.Start, jo.End = int(o.loc[1].(int64)), int(o.loc[2].(int64))
	}
	for _, as := range spec.Attrs {
		key := as.Key
		if lk, ok := labelKey[name]; ok && lk == key {
			key = "label"
		}
		if v := o.attrs.get(key); v != nil {
			jo.Attrs = append(jo.Attrs, ir.Attr{Key: as.Key, Val: attrValue(as.Kind, v)})
		}
	}
	return jo
}

// ---------------------------------------------------------------------------------------------------------------
// the evaluator: each operation a step over the frame (its registers the SSA values), each region a rt.Region

type step func(f *rt.Frame) (rt.Value, rt.Ctl)

const ctlYield rt.Ctl = 250 // a region's scf.yield: the value its owner takes

type refusal struct{ class, why string }

type comp struct{ nregs int }

func (c *comp) region(b block) rt.Region {
	steps := make([]step, len(b.ops))
	for i, o := range b.ops {
		steps[i] = c.op(o)
	}
	arg := -1
	if len(b.args) == 1 {
		arg = b.args[0]
		c.use(arg)
	} else if len(b.args) > 1 {
		panic(refusal{"shape", "a block of " + strconv.Itoa(len(b.args)) + " arguments"})
	}
	return func(f *rt.Frame, a rt.Value) (rt.Value, rt.Ctl) {
		if arg >= 0 {
			f.Regs[arg] = a
		}
		for _, s := range steps {
			if v, ctl := s(f); ctl != rt.CtlNormal {
				if ctl == ctlYield {
					return v, rt.CtlNormal
				}
				return nil, ctl
			}
		}
		return nil, rt.CtlNormal
	}
}

func (c *comp) use(v int) {
	if v >= c.nregs {
		c.nregs = v + 1
	}
}

func (c *comp) op(o *op) step {
	j, _ := o.attrs.get("js").(kw)
	name := string(j)
	if name == "try" || name == "try-catch" {
		return c.try(o)
	}
	want, ok := coreOf[name]
	if !ok {
		panic(refusal{"op", "js." + name + " (" + o.name + ") not in the pilot's evaluator"})
	}
	if want != o.name {
		panic(refusal{"op", "js." + name + " as " + o.name + ", the pilot's table's " + want})
	}
	for _, v := range o.res {
		c.use(v)
	}
	for _, v := range o.args {
		c.use(v)
	}
	jo := jsOp(o, name)
	A := func(i int) int { return o.args[i] }
	res := -1
	if len(o.res) > 0 {
		res = o.res[0]
	}
	rest := func(from int) []int { return o.args[from:] }
	vals := func(f *rt.Frame, idx []int) []rt.Value {
		vs := make([]rt.Value, len(idx))
		for i, k := range idx {
			vs[i] = f.Regs[k]
		}
		return vs
	}
	// a leaf: jsi's case at the op's location, its throw tested, its value in the result's register
	L := func(call func(ag *rt.Agent, f *rt.Frame) rt.Value) step {
		return func(f *rt.Frame) (rt.Value, rt.Ctl) {
			ag := f.Agent()
			f.AOTAt(jo)
			v := call(ag, f)
			if ag.Abrupt() {
				return nil, rt.CtlThrow
			}
			if res >= 0 {
				f.Regs[res] = v
			}
			return nil, rt.CtlNormal
		}
	}
	R := func(i int) rt.Region { return c.region(o.regs[i]) }
	// a region's op run by jsi's case: its control, a throw the case leaves in the register
	RC := func(jo *ir.Op, call func(ag *rt.Agent, f *rt.Frame) rt.Ctl) step {
		return func(f *rt.Frame) (rt.Value, rt.Ctl) {
			ag := f.Agent()
			f.AOTAt(jo)
			ctl := call(ag, f)
			if ctl == rt.CtlNormal && ag.Abrupt() {
				return nil, rt.CtlThrow
			}
			return nil, ctl
		}
	}
	switch name {
	// leaves
	case "const":
		s := rt.AOTStatic_const(jo)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_const(ag, f, &s) })
	case "concat":
		s := rt.AOTStatic_concat(jo)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_concat(ag, f, &s, vals(f, o.args)) })
	case "get-local":
		s := rt.AOTStatic_get_local(jo)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_get_local(ag, f, &s) })
	case "set-local":
		s, a := rt.AOTStatic_set_local(jo), A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { rt.AOTCase_set_local(ag, f, &s, f.Regs[a]); return nil })
	case "init-local":
		s, a := rt.AOTStatic_init_local(jo), A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { rt.AOTCase_init_local(ag, f, &s, f.Regs[a]); return nil })
	case "new-cell":
		s := rt.AOTStatic_new_cell(jo)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { rt.AOTCase_new_cell(ag, f, &s); return nil })
	case "get-cell":
		s := rt.AOTStatic_get_cell(jo)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_get_cell(ag, f, &s) })
	case "set-cell":
		s, a := rt.AOTStatic_set_cell(jo), A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { rt.AOTCase_set_cell(ag, f, &s, f.Regs[a]); return nil })
	case "init-cell":
		s, a := rt.AOTStatic_init_cell(jo), A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { rt.AOTCase_init_cell(ag, f, &s, f.Regs[a]); return nil })
	case "get-captured":
		s := rt.AOTStatic_get_captured(jo)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_get_captured(ag, f, &s) })
	case "set-captured":
		s, a := rt.AOTStatic_set_captured(jo), A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { rt.AOTCase_set_captured(ag, f, &s, f.Regs[a]); return nil })
	case "global-declare":
		s := rt.AOTStatic_global_declare(jo)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value {
			rt.AOTCase_global_declare(ag, f, &s, vals(f, o.args))
			return nil
		})
	case "global-get":
		s := rt.AOTStatic_global_get(jo)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_global_get(ag, f, &s) })
	case "global-typeof":
		s := rt.AOTStatic_global_typeof(jo)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_global_typeof(ag, f, &s) })
	case "global-set":
		s, a := rt.AOTStatic_global_set(jo), A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { rt.AOTCase_global_set(ag, f, &s, f.Regs[a]); return nil })
	case "global-init":
		s, a := rt.AOTStatic_global_init(jo), A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { rt.AOTCase_global_init(ag, f, &s, f.Regs[a]); return nil })
	case "name-ref":
		s := rt.AOTStatic_name_ref(jo)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_name_ref(ag, f, &s) })
	case "ref-get":
		s, a := rt.AOTStatic_ref_get(jo), A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_ref_get(ag, f, &s, f.Regs[a]) })
	case "ref-set":
		s, a, b := rt.AOTStatic_ref_set(jo), A(0), A(1)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value {
			rt.AOTCase_ref_set(ag, f, &s, f.Regs[a], f.Regs[b])
			return nil
		})
	case "binary":
		s, a, b := rt.AOTStatic_binary(jo), A(0), A(1)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_binary(ag, f, &s, f.Regs[a], f.Regs[b]) })
	case "unary":
		s, a := rt.AOTStatic_unary(jo), A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_unary(ag, f, &s, f.Regs[a]) })
	case "typeof":
		a := A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_typeof(ag, f, f.Regs[a]) })
	case "to-numeric":
		a := A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_to_numeric(ag, f, f.Regs[a]) })
	case "inc":
		a := A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_inc(ag, f, f.Regs[a]) })
	case "dec":
		a := A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_dec(ag, f, f.Regs[a]) })
	case "to-string":
		a := A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_to_string(ag, f, f.Regs[a]) })
	case "to-property-key":
		a := A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_to_property_key(ag, f, f.Regs[a]) })
	case "require-object-coercible":
		a := A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value {
			rt.AOTCase_require_object_coercible(ag, f, f.Regs[a])
			return nil
		})
	case "get-named":
		s, a := rt.AOTStatic_get_named(jo), A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_get_named(ag, f, &s, f.Regs[a]) })
	case "get":
		a, b := A(0), A(1)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_get(ag, f, f.Regs[a], f.Regs[b]) })
	case "set-named":
		s, a, b := rt.AOTStatic_set_named(jo), A(0), A(1)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value {
			rt.AOTCase_set_named(ag, f, &s, f.Regs[a], f.Regs[b])
			return nil
		})
	case "set":
		s, a, b, d := rt.AOTStatic_set(jo), A(0), A(1), A(2)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value {
			rt.AOTCase_set(ag, f, &s, f.Regs[a], f.Regs[b], f.Regs[d])
			return nil
		})
	case "object":
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_object(ag, f) })
	case "array":
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_array(ag, f) })
	case "define-field":
		a, b, d := A(0), A(1), A(2)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value {
			rt.AOTCase_define_field(ag, f, f.Regs[a], f.Regs[b], f.Regs[d])
			return nil
		})
	case "array-append":
		a, b := A(0), A(1)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value {
			rt.AOTCase_array_append(ag, f, f.Regs[a], f.Regs[b])
			return nil
		})
	case "completion":
		a := A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { rt.AOTCase_completion(ag, f, f.Regs[a]); return nil })
	case "closure":
		s := rt.AOTStatic_closure(jo)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_closure(ag, f, &s) })
	case "this":
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_this(ag, f) })
	case "param":
		s := rt.AOTStatic_param(jo)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_param(ag, f, &s) })
	case "rest":
		s := rt.AOTStatic_rest(jo)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_rest(ag, f, &s) })
	case "new":
		s, a, as := rt.AOTStatic_new(jo), A(0), rest(1)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_new(ag, f, &s, f.Regs[a], vals(f, as)) })
	case "call":
		// a call: its control too (a strict tail call returns CtlTail to the machine's trampoline)
		s, a, t, as := rt.AOTStatic_call(jo), A(0), A(1), rest(2)
		return func(f *rt.Frame) (rt.Value, rt.Ctl) {
			ag := f.Agent()
			f.AOTAt(jo)
			v, ctl := rt.AOTCase_call(ag, f, &s, f.Regs[a], f.Regs[t], vals(f, as))
			if ctl != rt.CtlNormal {
				return nil, ctl
			}
			if ag.Abrupt() {
				return nil, rt.CtlThrow
			}
			f.Regs[res] = v
			return nil, rt.CtlNormal
		}
	case "regexp":
		s := rt.AOTStatic_regexp(jo)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_regexp(ag, f, &s) })
	case "template-object":
		s := rt.AOTStatic_template_object(jo)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_template_object(ag, f, &s) })
	case "name-get":
		s := rt.AOTStatic_name_get(jo)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_name_get(ag, f, &s) })
	case "name-set":
		s, a := rt.AOTStatic_name_set(jo), A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { rt.AOTCase_name_set(ag, f, &s, f.Regs[a]); return nil })
	case "name-init":
		s, a := rt.AOTStatic_name_init(jo), A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { rt.AOTCase_name_init(ag, f, &s, f.Regs[a]); return nil })
	case "name-typeof":
		s := rt.AOTStatic_name_typeof(jo)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_name_typeof(ag, f, &s) })
	case "name-delete":
		s := rt.AOTStatic_name_delete(jo)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_name_delete(ag, f, &s) })
	case "name-callee":
		s, r2 := rt.AOTStatic_name_callee(jo), o.res[1]
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value {
			v, t := rt.AOTCase_name_callee(ag, f, &s)
			f.Regs[r2] = t
			return v
		})
	case "var-set":
		s, a := rt.AOTStatic_var_set(jo), A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { rt.AOTCase_var_set(ag, f, &s, f.Regs[a]); return nil })
	case "annexb-set":
		s, a := rt.AOTStatic_annexb_set(jo), A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { rt.AOTCase_annexb_set(ag, f, &s, f.Regs[a]); return nil })
	case "eval-declare":
		s := rt.AOTStatic_eval_declare(jo)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value {
			rt.AOTCase_eval_declare(ag, f, &s, vals(f, o.args))
			return nil
		})
	case "delete-named":
		s, a := rt.AOTStatic_delete_named(jo), A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_delete_named(ag, f, &s, f.Regs[a]) })
	case "delete":
		s, a, b := rt.AOTStatic_delete(jo), A(0), A(1)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_delete(ag, f, &s, f.Regs[a], f.Regs[b]) })
	case "super-base":
		a := A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_super_base(ag, f, f.Regs[a]) })
	case "super-get-named":
		s, a, b := rt.AOTStatic_super_get_named(jo), A(0), A(1)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value {
			return rt.AOTCase_super_get_named(ag, f, &s, f.Regs[a], f.Regs[b])
		})
	case "super-get":
		a, b, d := A(0), A(1), A(2)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value {
			return rt.AOTCase_super_get(ag, f, f.Regs[a], f.Regs[b], f.Regs[d])
		})
	case "super-set-named":
		s, a, b, d := rt.AOTStatic_super_set_named(jo), A(0), A(1), A(2)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value {
			rt.AOTCase_super_set_named(ag, f, &s, f.Regs[a], f.Regs[b], f.Regs[d])
			return nil
		})
	case "super-set":
		s, a, b, d, e := rt.AOTStatic_super_set(jo), A(0), A(1), A(2), A(3)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value {
			rt.AOTCase_super_set(ag, f, &s, f.Regs[a], f.Regs[b], f.Regs[d], f.Regs[e])
			return nil
		})
	case "define-method":
		s, a, b, d := rt.AOTStatic_define_method(jo), A(0), A(1), A(2)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value {
			rt.AOTCase_define_method(ag, f, &s, f.Regs[a], f.Regs[b], f.Regs[d])
			return nil
		})
	case "set-prototype":
		a, b := A(0), A(1)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value {
			rt.AOTCase_set_prototype(ag, f, f.Regs[a], f.Regs[b])
			return nil
		})
	case "copy-data-properties":
		a, b := A(0), A(1)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value {
			rt.AOTCase_copy_data_properties(ag, f, f.Regs[a], f.Regs[b])
			return nil
		})
	case "object-rest":
		a, as := A(0), rest(1)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_object_rest(ag, f, f.Regs[a], vals(f, as)) })
	case "array-spread":
		a, b := A(0), A(1)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value {
			rt.AOTCase_array_spread(ag, f, f.Regs[a], f.Regs[b])
			return nil
		})
	case "array-hole":
		a := A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { rt.AOTCase_array_hole(ag, f, f.Regs[a]); return nil })
	case "get-iterator":
		s, a := rt.AOTStatic_get_iterator(jo), A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { rt.AOTCase_get_iterator(ag, f, &s, f.Regs[a]); return nil })
	case "iterator-step":
		s := rt.AOTStatic_iterator_step(jo)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_iterator_step(ag, f, &s) })
	case "iterator-rest":
		s := rt.AOTStatic_iterator_rest(jo)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_iterator_rest(ag, f, &s) })
	case "iterator-close":
		s := rt.AOTStatic_iterator_close(jo)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { rt.AOTCase_iterator_close(ag, f, &s); return nil })
	case "debugger":
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { rt.AOTCase_debugger(ag, f); return nil })
	case "method":
		s, a := rt.AOTStatic_method(jo), A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_method(ag, f, &s, f.Regs[a]) })
	case "set-function-name":
		s, a, b := rt.AOTStatic_set_function_name(jo), A(0), A(1)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value {
			rt.AOTCase_set_function_name(ag, f, &s, f.Regs[a], f.Regs[b])
			return nil
		})
	case "super-constructor":
		a := A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_super_constructor(ag, f, f.Regs[a]) })
	case "super-call":
		s, a, b, as := rt.AOTStatic_super_call(jo), A(0), A(1), rest(2)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value {
			return rt.AOTCase_super_call(ag, f, &s, f.Regs[a], f.Regs[b], vals(f, as))
		})
	case "init-fields":
		a, b := A(0), A(1)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value {
			rt.AOTCase_init_fields(ag, f, f.Regs[a], f.Regs[b])
			return nil
		})
	case "new-target":
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_new_target(ag, f) })
	case "callee":
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_callee(ag, f) })
	case "arguments":
		s := rt.AOTStatic_arguments(jo)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_arguments(ag, f, &s) })
	case "class":
		s, r2 := rt.AOTStatic_class(jo), o.res[1]
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value {
			c, p := rt.AOTCase_class(ag, f, &s)
			f.Regs[r2] = p
			return c
		})
	case "class-extends":
		s, a, r2 := rt.AOTStatic_class_extends(jo), A(0), o.res[1]
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value {
			c, p := rt.AOTCase_class_extends(ag, f, &s, f.Regs[a])
			f.Regs[r2] = p
			return c
		})
	case "class-fields":
		a, b := A(0), A(1)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value {
			rt.AOTCase_class_fields(ag, f, f.Regs[a], f.Regs[b])
			return nil
		})
	case "private-name":
		s := rt.AOTStatic_private_name(jo)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_private_name(ag, f, &s) })
	case "private-get":
		a, b := A(0), A(1)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_private_get(ag, f, f.Regs[a], f.Regs[b]) })
	case "private-set":
		a, b, d := A(0), A(1), A(2)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value {
			rt.AOTCase_private_set(ag, f, f.Regs[a], f.Regs[b], f.Regs[d])
			return nil
		})
	case "private-in":
		a, b := A(0), A(1)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_private_in(ag, f, f.Regs[a], f.Regs[b]) })
	case "private-field-add":
		a, b, d := A(0), A(1), A(2)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value {
			rt.AOTCase_private_field_add(ag, f, f.Regs[a], f.Regs[b], f.Regs[d])
			return nil
		})
	case "private-method-add":
		a, b, d := A(0), A(1), A(2)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value {
			rt.AOTCase_private_method_add(ag, f, f.Regs[a], f.Regs[b], f.Regs[d])
			return nil
		})
	case "private-accessor-add":
		a, b, d, e := A(0), A(1), A(2), A(3)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value {
			rt.AOTCase_private_accessor_add(ag, f, f.Regs[a], f.Regs[b], f.Regs[d], f.Regs[e])
			return nil
		})
	case "using":
		s, a := rt.AOTStatic_using(jo), A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { rt.AOTCase_using(ag, f, &s, f.Regs[a]); return nil })
	case "eval":
		// a call, as call: its control too
		s, a, t, as := rt.AOTStatic_eval(jo), A(0), A(1), rest(2)
		return func(f *rt.Frame) (rt.Value, rt.Ctl) {
			ag := f.Agent()
			f.AOTAt(jo)
			v, ctl := rt.AOTCase_eval(ag, f, &s, f.Regs[a], f.Regs[t], vals(f, as))
			if ctl != rt.CtlNormal {
				return nil, ctl
			}
			if ag.Abrupt() {
				return nil, rt.CtlThrow
			}
			f.Regs[res] = v
			return nil, rt.CtlNormal
		}
	// suspension (dc.capture :shots :one): jsi runs a generator's or an async function's whole body (here the core's region)
	// on an iter.Pull coroutine of its own (coroStart, asyncStart); its cases suspend that coroutine and resume it, the
	// value or the completion sent in as the result or the control
	case "generator-start":
		return RC(jo, func(ag *rt.Agent, f *rt.Frame) rt.Ctl { return rt.AOTCase_generator_start(ag, f) })
	case "yield":
		s, a := rt.AOTStatic_yield(jo), A(0)
		return func(f *rt.Frame) (rt.Value, rt.Ctl) {
			ag := f.Agent()
			f.AOTAt(jo)
			v, ctl := rt.AOTCase_yield(ag, f, &s, f.Regs[a])
			if ctl != rt.CtlNormal {
				return nil, ctl
			}
			if ag.Abrupt() {
				return nil, rt.CtlThrow
			}
			f.Regs[res] = v
			return nil, rt.CtlNormal
		}
	case "await":
		a := A(0)
		return L(func(ag *rt.Agent, f *rt.Frame) rt.Value { return rt.AOTCase_await(ag, f, f.Regs[a]) })
	// regions run by jsi's case with the core's region (rt.Region): scope entry and records, enumeration, iteration's
	// close, a derived constructor's exit, an optional chain, disposal
	case "scope-record":
		s, body := rt.AOTStatic_scope_record(jo), R(0)
		return RC(jo, func(ag *rt.Agent, f *rt.Frame) rt.Ctl { return rt.AOTCase_scope_record(ag, f, &s, body) })
	case "with":
		a, body := A(0), R(0)
		return RC(jo, func(ag *rt.Agent, f *rt.Frame) rt.Ctl { return rt.AOTCase_with(ag, f, f.Regs[a], body) })
	case "iterator-guard":
		// a dc.wind of three regions, the body the second (SPEC §29.2: the before and after empty)
		s, body := rt.AOTStatic_iterator_guard(jo), R(1)
		return RC(jo, func(ag *rt.Agent, f *rt.Frame) rt.Ctl { return rt.AOTCase_iterator_guard(ag, f, &s, body) })
	case "for-of":
		s, a, body := rt.AOTStatic_for_of(jo), A(0), R(0)
		return RC(jo, func(ag *rt.Agent, f *rt.Frame) rt.Ctl { return rt.AOTCase_for_of(ag, f, &s, f.Regs[a], body) })
	case "dispose-scope":
		s, body := rt.AOTStatic_dispose_scope(jo), R(1)
		return RC(jo, func(ag *rt.Agent, f *rt.Frame) rt.Ctl { return rt.AOTCase_dispose_scope(ag, f, &s, body) })
	case "derived-return":
		a, this := A(0), R(0)
		return RC(jo, func(ag *rt.Agent, f *rt.Frame) rt.Ctl { return rt.AOTCase_derived_return(ag, f, f.Regs[a], this) })
	case "optional":
		s, a, chain := rt.AOTStatic_optional(jo), A(0), R(0)
		return func(f *rt.Frame) (rt.Value, rt.Ctl) {
			ag := f.Agent()
			f.AOTAt(jo)
			v, ctl := rt.AOTCase_optional(ag, f, &s, f.Regs[a], chain)
			if ctl != rt.CtlNormal {
				return nil, ctl
			}
			f.Regs[res] = v
			return nil, rt.CtlNormal
		}
	// regions of scope entry and enumeration: jsi's case with the core's region (the slots' holes and fresh cells,
	// EnumerateObjectProperties)
	case "block":
		s, body := rt.AOTStatic_block(jo), R(0)
		return func(f *rt.Frame) (rt.Value, rt.Ctl) {
			return nil, rt.AOTCase_block(f.Agent(), f, &s, body)
		}
	case "for-in":
		s, a, body := rt.AOTStatic_for_in(jo), A(0), R(0)
		return func(f *rt.Frame) (rt.Value, rt.Ctl) {
			ag := f.Agent()
			f.AOTAt(jo)
			ctl := rt.AOTCase_for_in(ag, f, &s, f.Regs[a], body)
			if ctl == rt.CtlNormal && ag.Abrupt() {
				return nil, rt.CtlThrow
			}
			return nil, ctl
		}
	// the core's control, the evaluator's own
	case "result":
		a := A(0)
		return func(f *rt.Frame) (rt.Value, rt.Ctl) { return f.Regs[a], ctlYield }
	case "return":
		a := A(0)
		return func(f *rt.Frame) (rt.Value, rt.Ctl) { f.Ret = f.Regs[a]; return nil, rt.CtlReturn }
	case "throw":
		a := A(0)
		return func(f *rt.Frame) (rt.Value, rt.Ctl) {
			f.AOTAt(jo)
			f.Agent().ThrowValue(f.Regs[a])
			return nil, rt.CtlThrow
		}
	case "throw-error":
		s := rt.AOTStatic_throw_error(jo)
		return func(f *rt.Frame) (rt.Value, rt.Ctl) {
			f.AOTAt(jo)
			return nil, rt.AOTCase_throw_error(f.Agent(), f, &s)
		}
	case "if", "cond":
		a, th, el := A(0), R(0), R(1)
		return func(f *rt.Frame) (rt.Value, rt.Ctl) {
			r := el
			if rt.ToBoolean(f.Regs[a]) {
				r = th
			}
			v, ctl := r(f, nil)
			if ctl == rt.CtlNormal && res >= 0 {
				f.Regs[res] = v
			}
			return nil, ctl
		}
	case "and", "or", "coalesce", "default":
		a, rhs := A(0), R(0)
		return func(f *rt.Frame) (rt.Value, rt.Ctl) {
			v := f.Regs[a]
			var take bool // the operand is the value
			switch name {
			case "and":
				take = !rt.ToBoolean(v)
			case "or":
				take = rt.ToBoolean(v)
			case "coalesce":
				_, u := v.(rt.Undefined)
				_, n := v.(rt.Null)
				take = !u && !n
			case "default":
				_, u := v.(rt.Undefined)
				take = !u
			}
			if !take {
				var ctl rt.Ctl
				if v, ctl = rhs(f, nil); ctl != rt.CtlNormal {
					return nil, ctl
				}
			}
			f.Regs[res] = v
			return nil, rt.CtlNormal
		}
	case "label":
		id, body := int(o.attrs.get("label").(int64)), R(0)
		return func(f *rt.Frame) (rt.Value, rt.Ctl) {
			_, ctl := body(f, nil)
			if ctl == rt.CtlBreak && f.Target == id {
				return nil, rt.CtlNormal
			}
			return nil, ctl
		}
	case "break", "continue":
		id, ctl := int(o.attrs.get("label").(int64)), rt.CtlBreak
		if name == "continue" {
			ctl = rt.CtlContinue
		}
		return func(f *rt.Frame) (rt.Value, rt.Ctl) { f.Target = id; return nil, ctl }
	case "loop":
		if b, _ := o.attrs.get("copy-record").(bool); b {
			panic(refusal{"op", "scf.loop :copy-record (a record's per-iteration copy)"})
		}
		id := int(o.attrs.get("label").(int64))
		kind, _ := o.attrs.get("kind").(kw)
		var per []int
		if v, ok := o.attrs.get("per-iteration").(vec); ok {
			for _, x := range v {
				per = append(per, int(x.(int64)))
			}
		}
		test, body, update := R(0), R(1), R(2)
		copyCells := func(f *rt.Frame) {
			for _, s := range per {
				f.Slots[s] = &rt.Cell{V: f.Slots[s].(*rt.Cell).V}
			}
		}
		return func(f *rt.Frame) (rt.Value, rt.Ctl) {
			copyCells(f)
			for first := true; ; first = false {
				if !(first && kind == "do-while") {
					v, ctl := test(f, nil)
					if ctl != rt.CtlNormal {
						return nil, ctl
					}
					if v != nil && !rt.ToBoolean(v) {
						return nil, rt.CtlNormal
					}
				}
				_, ctl := body(f, nil)
				switch ctl {
				case rt.CtlNormal:
				case rt.CtlContinue:
					if f.Target != id {
						return nil, ctl
					}
				case rt.CtlBreak:
					if f.Target == id {
						return nil, rt.CtlNormal
					}
					return nil, ctl
				default:
					return nil, ctl
				}
				copyCells(f)
				if _, ctl := update(f, nil); ctl != rt.CtlNormal {
					return nil, ctl
				}
			}
		}
	case "switch":
		id, a := int(o.attrs.get("label").(int64)), A(0)
		def := -1
		if d, ok := o.attrs.get("default").(int64); ok {
			def = int(d)
		}
		rs := make([]rt.Region, len(o.regs))
		for i := range o.regs {
			rs[i] = R(i)
		}
		n := len(rs) / 2
		return func(f *rt.Frame) (rt.Value, rt.Ctl) {
			from := -1
			for i := 0; i < n && from < 0; i++ {
				if i == def {
					continue
				}
				v, ctl := rs[2*i](f, nil)
				if ctl != rt.CtlNormal {
					return nil, ctl
				}
				if rt.IsStrictlyEqual(f.Regs[a], v) {
					from = i
				}
			}
			if from < 0 {
				from = def
			}
			if from < 0 {
				return nil, rt.CtlNormal
			}
			for i := from; i < n; i++ {
				_, ctl := rs[2*i+1](f, nil)
				if ctl == rt.CtlBreak && f.Target == id {
					return nil, rt.CtlNormal
				}
				if ctl != rt.CtlNormal {
					return nil, ctl
				}
			}
			return nil, rt.CtlNormal
		}
	}
	panic(refusal{"op", "js." + name + " not in the pilot's evaluator"})
}

// try: dc.prompt "js" (its body, then its handler given the caught value) and dc.wind (its after region on every exit of its
// body, the pending exit resumed unless the after region exits itself: JLS's and ECMA-262's finally, CR9b-7 (a))
func (c *comp) try(o *op) step {
	j := string(o.attrs.get("js").(kw))
	if tag, _ := o.attrs.get("tag").(string); tag != "js" {
		panic(refusal{"op", o.name + " tagged " + tag})
	}
	prompt := func(p *op) step {
		if p.name != "dc.prompt" || len(p.regs) != 2 {
			panic(refusal{"shape", "a catch not a prompt of two regions"})
		}
		body, handler := c.region(p.regs[0]), c.region(p.regs[1])
		return func(f *rt.Frame) (rt.Value, rt.Ctl) {
			_, ctl := body(f, nil)
			if ctl == rt.CtlThrow {
				exc := f.Agent().Catch()
				_, ctl = handler(f, exc)
			}
			return nil, ctl
		}
	}
	if j == "try-catch" || o.name == "dc.prompt" {
		return prompt(o)
	}
	if o.name != "dc.wind" || len(o.regs) != 3 {
		panic(refusal{"shape", "a finally not a wind of three regions"})
	}
	keep, _ := o.attrs.get("keep-completion").(bool)
	var body step
	if hasCatch, _ := o.attrs.get("catch").(bool); hasCatch {
		if len(o.regs[1].ops) != 1 {
			panic(refusal{"shape", "a finally's body not its catch's prompt alone"})
		}
		body = prompt(o.regs[1].ops[0])
	} else {
		r := c.region(o.regs[1])
		body = func(f *rt.Frame) (rt.Value, rt.Ctl) { _, ctl := r(f, nil); return nil, ctl }
	}
	before, after := c.region(o.regs[0]), c.region(o.regs[2])
	return func(f *rt.Frame) (rt.Value, rt.Ctl) {
		ag := f.Agent()
		if _, ctl := before(f, nil); ctl != rt.CtlNormal {
			return nil, ctl
		}
		_, ctl := body(f)
		var exc rt.Value
		if ctl == rt.CtlThrow {
			exc = ag.Catch()
		}
		target, ret, completion := f.Target, f.Ret, f.Completion
		if keep {
			f.Completion = rt.Undefined{}
		}
		if _, fctl := after(f, nil); fctl != rt.CtlNormal {
			return nil, fctl
		}
		f.Target, f.Ret = target, ret
		if keep {
			f.Completion = completion
		}
		if ctl == rt.CtlThrow {
			ag.ThrowValue(exc)
		}
		return nil, ctl
	}
}

// ---------------------------------------------------------------------------------------------------------------
// the units: registered by their key and their functions' shapes; a function's body found at its first entry by its unit's
// key and its symbol

type fnCore struct {
	body  rt.Region
	nregs int
}

var (
	mu     sync.Mutex
	units  = map[rt.UnitKey]map[string]*fnCore{}
	byCode = map[*rt.FuncCode]*fnCore{}
	trace  = os.Getenv("JSCORE_TRACE") != ""
)

func dispatch(f *rt.Frame, a rt.Value) (rt.Value, rt.Ctl) {
	mu.Lock()
	fc := byCode[f.Code]
	if fc == nil {
		u := units[rt.AOTUnitKey(f.Code.Unit.Unit, f.Code.Unit.Src)]
		s := symOf(f.Code.Op)
		fc = u[s]
		if fc == nil {
			mu.Unlock()
			panic(&rt.Abort{Reason: "jscore: no core function for " + s})
		}
		byCode[f.Code] = fc
		if trace {
			fmt.Fprintf(os.Stderr, "jscore: core %s\n", s)
		}
	}
	mu.Unlock()
	return fc.body(f, a)
}

// symOf is a js.func's symbol (a Go string in jsi's IR, a JavaScript string by the table's kind)
func symOf(fn *ir.Op) string {
	switch s := fn.Attr("sym").(type) {
	case string:
		return s
	case ir.Str:
		return rt.StringFromUnits(s).GoString()
	}
	return ""
}

func attach(ops []*ir.Op) rt.Region { return dispatch }

func register(src, goal, corePath string) (err error) {
	defer func() {
		if r := recover(); r != nil {
			if rf, ok := r.(refusal); ok {
				err = fmt.Errorf("%s %s", rf.class, rf.why)
			} else {
				err = fmt.Errorf("fault %v", r)
			}
		}
	}()
	text, e := os.ReadFile(src)
	if e != nil {
		return e
	}
	module, strict := goal == "module", goal == "strict"
	prog, _, perr := js.Parse(string(text), js.Options{Module: module, Strict: strict})
	if perr != nil {
		return fmt.Errorf("front %s", perr.Msg)
	}
	u, e := lower.Lower(string(text), prog, lower.Options{Module: module, Strict: strict})
	if e != nil {
		return e
	}
	ct, e := os.ReadFile(corePath)
	if e != nil {
		return e
	}
	r := &reader{s: string(ct)}
	fns := map[string]*fnCore{}
	var order, refused []string
	header := false
	for {
		r.ws()
		if r.i >= len(r.s) {
			break
		}
		x := r.read()
		l, ok := x.(list)
		if ok && len(l) == 2 && l[0] == sym("core/unit") {
			// the header: the unit lowered with the goal and strictness of jsi's unit for this run (its key's), else the
			// core's functions would be attached to a unit of other semantics (a strict run's of a sloppy lowering)
			src, _ := l[1].(kmap).get("source").(kmap)
			wantGoal, wantStrict := kw(u.Goal), kw("sloppy")
			if u.Strict {
				wantStrict = "strict"
			}
			if g, st := src.get("goal"), src.get("strictness"); g != wantGoal || st != wantStrict {
				panic(refusal{"key", fmt.Sprintf("the unit is %v %v, the run %v %v", g, st, wantGoal, wantStrict)})
			}
			header = true
			continue
		}
		if !ok || len(l) == 0 || l[0] != sym("op") {
			continue // the type alias
		}
		o := parseOp(x)
		if o.name != "unit.js" {
			panic(refusal{"shape", "a top-level " + o.name})
		}
		s := o.attrs.get("sym").(string)
		c := &comp{}
		var body rt.Region
		func() {
			defer func() {
				if r := recover(); r != nil {
					rf, ok := r.(refusal)
					if !ok {
						panic(r)
					}
					refused = append(refused, s+" "+rf.class+" "+rf.why)
				}
			}()
			body = c.region(o.regs[0])
		}()
		fns[s] = &fnCore{body: body, nregs: c.nregs}
		order = append(order, s)
	}
	if !header {
		panic(refusal{"key", "no core/unit header"})
	}
	if len(refused) > 0 {
		panic(refusal{"functions", fmt.Sprintf("%d of %d: %s", len(refused), len(order), strings.Join(refused, "; "))})
	}
	if len(order) != len(u.Funcs) {
		panic(refusal{"shape", fmt.Sprintf("%d core functions, jsi's unit %d", len(order), len(u.Funcs))})
	}
	shapes := make([]rt.AOTShapeKey, len(u.Funcs))
	for i, fn := range u.Funcs {
		s := symOf(fn)
		fc := fns[s]
		if fc == nil || order[i] != s {
			panic(refusal{"shape", "no core function " + s + " in jsi's order"})
		}
		if fc.nregs > fn.Int("regs", 0) {
			panic(refusal{"shape", fmt.Sprintf("%s uses %d values, its frame holds %d", s, fc.nregs, fn.Int("regs", 0))})
		}
		_, shapes[i] = rt.AOTFuncShape(fn, true)
	}
	key := rt.AOTUnitKey(u, string(text))
	mu.Lock()
	units[key] = fns
	mu.Unlock()
	rt.AOTRegister(key, &rt.AOTUnit{Name: src, Shapes: shapes})
	for _, k := range shapes {
		rt.AOTRegisterShape(rt.AOTShapeText(k), attach)
	}
	fmt.Fprintf(os.Stderr, "jscore: registered %s %d functions\n", src, len(order))
	return nil
}

func main() {
	if idx := os.Getenv("JSCORE_UNITS"); idx != "" {
		f, err := os.Open(idx)
		if err != nil {
			fmt.Fprintln(os.Stderr, "jscore:", err)
			os.Exit(1)
		}
		sc := bufio.NewScanner(f)
		for sc.Scan() {
			fs := strings.Split(sc.Text(), "\t")
			if len(fs) != 3 {
				continue
			}
			if err := register(fs[0], fs[1], fs[2]); err != nil {
				fmt.Fprintf(os.Stderr, "jscore: refused %s %v\n", fs[0], err)
			}
		}
		f.Close()
	}
	aotjsi.Main()
}
