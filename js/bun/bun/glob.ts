// Bun.Glob (doc/js/SPEC.md §17.2's JS10.5), as Bun's documentation states it (docs/runtime/glob.mdx): match(path) and scan /
// scanSync over a directory of the mounts (node:fs's, JS10.4) with cwd, dot, absolute, followSymlinks,
// throwErrorOnBrokenSymlink and onlyFiles. The patterns: ? * ** [ab] [a-z] [!a] [^a] {a,b} (nested) {1..3}
// {01..10} {a..e} {1..9..2}, the extended globs ?(a|b) *(a|b) +(a|b) @(a|b) !(a|b), a leading ! negating, \ escaping.
// A pattern is compiled to a nondeterministic automaton (Thompson's construction) and run over the path's code points as a
// set of states, so that a match takes time polynomial in the pattern and the path whatever their shape; !(...) is matched by
// its own automaton over each candidate span. Arbace's own, from the documentation.
import * as fs from "node:fs";
import * as pathMod from "node:path";

const CHAR = 0, SPLIT = 1, MATCH = 2, NEG = 3;
type State = { t: number; f: ((c: number) => boolean) | null; o: State | null; o2: State | null; id: number; sub?: Machine; wild?: boolean };
type Machine = { start: State; size: number };
type Out = [State, "o" | "o2"];
type Frag = { start: State; outs: Out[] };

const SLASH = 0x2f, DOT = 0x2e;

class Builder {
  n = 0;
  hasNeg = false;
  state(t: number, f: ((c: number) => boolean) | null = null): State {
    if (t === NEG) this.hasNeg = true;
    return { t, f, o: null, o2: null, id: this.n++ };
  }
  patch(outs: Out[], s: State) {
    for (const [st, k] of outs) st[k] = s;
  }
  empty(): Frag {
    const s = this.state(SPLIT);
    return { start: s, outs: [[s, "o"]] };
  }
  // wild: a wildcard's character (*, ?, a class, a globstar's): when dot is off it does not take a period that begins a segment
  char(f: (c: number) => boolean, wild = false): Frag {
    const s = this.state(CHAR, f);
    if (wild) s.wild = true;
    return { start: s, outs: [[s, "o"]] };
  }
  seq(frags: Frag[]): Frag {
    if (frags.length === 0) return this.empty();
    for (let i = 0; i + 1 < frags.length; i++) this.patch(frags[i].outs, frags[i + 1].start);
    return { start: frags[0].start, outs: frags[frags.length - 1].outs };
  }
  alt(frags: Frag[]): Frag {
    if (frags.length === 0) return this.empty();
    // a balanced tree of splits: no long chain to walk for a wide group
    const build = (lo: number, hi: number): Frag => {
      if (hi - lo === 1) return frags[lo];
      const mid = (lo + hi) >> 1;
      const a = build(lo, mid), b = build(mid, hi);
      const s = this.state(SPLIT);
      s.o = a.start;
      s.o2 = b.start;
      const outs = a.outs;
      for (const x of b.outs) outs.push(x);
      return { start: s, outs };
    };
    return build(0, frags.length);
  }
  star(f: Frag): Frag {
    const s = this.state(SPLIT);
    s.o = f.start;
    this.patch(f.outs, s);
    return { start: s, outs: [[s, "o2"]] };
  }
  plus(f: Frag): Frag {
    const s = this.state(SPLIT);
    s.o = f.start;
    this.patch(f.outs, s);
    return { start: f.start, outs: [[s, "o2"]] };
  }
  opt(f: Frag): Frag {
    const s = this.state(SPLIT);
    s.o = f.start;
    const outs = f.outs;
    outs.push([s, "o2"]);
    return { start: s, outs };
  }
}

const notSlash = (c: number) => c !== SLASH;
const anyChar = (_: number) => true;
const isSlash = (c: number) => c === SLASH;


// a pattern's code points with its brackets' partners: braces' and extended groups' closing indices (a group never closed is
// text) and classes' ends
// str: the pattern's text when no code point is a surrogate pair (its indexes are the code points'), for the natively scanned parts
type Pat = { cs: number[]; close: Int32Array; classEnd: Int32Array; str?: string };

const isExtPrefix = (c: number) => c === 0x3f || c === 0x2a || c === 0x2b || c === 0x40 || c === 0x21;

function scanPattern(s: string): Pat {
  // a pattern of code units alone (no surrogates) is read as its UTF-16 words natively, and only its special characters are visited
  const wide = !/[\ud800-\udfff]/.test(s);
  let cs: number[];
  if (wide) {
    const buf = Buffer.alloc(s.length * 2);
    buf.write(s, "utf16le");
    cs = new Uint16Array(buf.buffer, buf.byteOffset, s.length) as any;
  } else cs = Array.from(s, ch => ch.codePointAt(0)!);
  const specials = /[\\\[{}()]/g;
  const n = cs.length;
  const close = new Int32Array(n).fill(-1);
  const classEnd = new Int32Array(n).fill(-1);
  const stack: number[] = [];
  for (let i = 0; i < n; i++) {
    if (wide) {
      specials.lastIndex = i;
      const hit = specials.exec(s);
      if (hit === null) break;
      i = hit.index;
    }
    const c = cs[i];
    if (c === 0x5c) {
      i++;
      continue;
    }
    if (c === 0x5b) {
      const j = findClassEnd(cs, i);
      if (j > 0) {
        classEnd[i] = j;
        i = j;
        continue;
      }
    }
    if (c === 0x7b || (c === 0x28 && i > 0 && isExtPrefix(cs[i - 1]) && !(i > 1 && cs[i - 2] === 0x5c))) stack.push(i);
    else if (c === 0x7d || c === 0x29) {
      // the innermost open group of the same kind
      for (let k = stack.length - 1; k >= 0; k--) {
        const o = stack[k];
        if ((cs[o] === 0x7b) === (c === 0x7d)) {
          close[o] = i;
          stack.length = k;
          break;
        }
      }
    }
  }
  return wide ? { cs, close, classEnd, str: s } : { cs, close, classEnd };
}

// a backslash and the code point it escapes: n, r, t and b name their control characters (LF, CR, TAB, BS), as Bun's matcher
// reads them; any other escapes itself
function escaped(c: number): number {
  return c === 0x6e ? 10 : c === 0x72 ? 13 : c === 0x74 ? 9 : c === 0x62 ? 8 : c;
}

function findClassEnd(cs: number[], i: number): number {
  let j = i + 1;
  if (cs[j] === 0x21 || cs[j] === 0x5e) j++;
  if (cs[j] === 0x5d) j++;
  for (; j < cs.length; j++) {
    if (cs[j] === 0x5c) {
      j++;
      continue;
    }
    if (cs[j] === 0x5d) return j;
  }
  return -1;
}

function classPredicate(cs: number[], i: number, j: number): (c: number) => boolean {
  let k = i + 1;
  let neg = false;
  if (cs[k] === 0x21 || cs[k] === 0x5e) {
    neg = true;
    k++;
  }
  const ranges: number[] = [];
  while (k < j) {
    let a = cs[k];
    if (a === 0x5c && k + 1 < j) a = escaped(cs[++k]);
    k++;
    if (cs[k] === 0x2d && k + 1 < j) {
      let b = cs[k + 1];
      let step = 2;
      if (b === 0x5c && k + 2 < j) {
        b = escaped(cs[k + 2]);
        step = 3;
      }
      ranges.push(Math.min(a, b), Math.max(a, b));
      k += step;
    } else ranges.push(a, a);
  }
  return (c: number) => {
    let hit = false;
    for (let r = 0; r < ranges.length && !hit; r += 2) hit = c >= ranges[r] && c <= ranges[r + 1];
    return hit !== neg;
  };
}

function braceRange(body: string): string[] | null {
  const m = /^(-?\d+|[a-zA-Z])\.\.(-?\d+|[a-zA-Z])(?:\.\.(-?\d+))?$/.exec(body);
  if (!m) return null;
  const step = Math.abs(Number(m[3] ?? 1)) || 1;
  const out: string[] = [];
  if (/^-?\d+$/.test(m[1]) && /^-?\d+$/.test(m[2])) {
    const a = Number(m[1]), b = Number(m[2]);
    const padded = (s: string) => s.replace("-", "").length > 1 && s.replace("-", "")[0] === "0";
    const pad = padded(m[1]) || padded(m[2]) ? Math.max(m[1].length, m[2].length) : 0;
    for (let x = a; a <= b ? x <= b : x >= b; x += a <= b ? step : -step) {
      out.push((x < 0 ? "-" : "") + String(Math.abs(x)).padStart(pad - (x < 0 ? 1 : 0), "0"));
      if (out.length > 100000) break;
    }
    return out;
  }
  if (m[1].length === 1 && m[2].length === 1 && !/\d/.test(m[1] + m[2])) {
    const a = m[1].charCodeAt(0), b = m[2].charCodeAt(0);
    for (let x = a; a <= b ? x <= b : x >= b; x += a <= b ? step : -step) out.push(String.fromCharCode(x));
    return out;
  }
  return null;
}

// splitTop: the spans of p in [i, j) that sep separates at the top level (groups and classes skipped)
function splitTop(p: Pat, i: number, j: number, sep: number): [number, number][] {
  const out: [number, number][] = [];
  let s = i;
  for (let k = i; k < j; k++) {
    const c = p.cs[k];
    if (c === 0x5c) {
      k++;
      continue;
    }
    if (p.classEnd[k] > 0) {
      k = p.classEnd[k];
      continue;
    }
    if (p.close[k] > 0 && p.close[k] < j) {
      k = p.close[k];
      continue;
    }
    if (c === sep) {
      out.push([s, k]);
      s = k + 1;
    }
  }
  out.push([s, j]);
  return out;
}

function literal(b: Builder, d: number): Frag {
  return b.char(x => x === d);
}

// uniqueAlts: the comma separated alternatives of body, each once, in order of first appearance. The first few are taken off
// natively with every repeat of them (a group of ten thousand equal alternatives costs a few passes over its text), the rest
// by a set.
function uniqueAlts(body: string): string[] {
  const out: string[] = [];
  let rest = "," + body + ",";
  for (let n = 0; n < 32 && rest.length > 1; n++) {
    const u = rest.slice(1, rest.indexOf(",", 1));
    out.push(u);
    // runs of the alternative taken off in halving sizes, then one by one while any is left
    let copies = 1;
    while (copies * 2 * (u.length + 1) < rest.length / 2) copies *= 2;
    for (; copies >= 1; copies = Math.floor(copies / 2)) rest = rest.replaceAll("," + (u + ",").repeat(copies), ",");
    const sep = "," + u + ",";
    for (let r = rest.replaceAll(sep, ","); r !== rest; r = rest.replaceAll(sep, ",")) rest = r;
  }
  if (rest.length > 1) for (const alt of new Set(rest.slice(1, -1).split(","))) out.push(alt);
  return out;
}

// compileSeq: the fragment of p's span [i, j)
// follow: more of the pattern comes after the span (a group's alternative, whose group has a tail)
function compileSeq(b: Builder, p: Pat, i: number, j: number, follow = false): Frag {
  const cs = p.cs;
  const frags: Frag[] = [];
  for (let k = i; k < j; k++) {
    const c = cs[k];
    if (c === 0x5c && k + 1 < j) {
      frags.push(literal(b, escaped(cs[++k])));
      continue;
    }
    if (isExtPrefix(c) && cs[k + 1] === 0x28 && p.close[k + 1] > 0 && p.close[k + 1] < j) {
      const e = p.close[k + 1];
      const alts = splitTop(p, k + 2, e, 0x7c);
      if (c === 0x21) {
        const sb = new Builder();
        const f = sb.alt(alts.map(([x, y]) => compileSeq(sb, p, x, y, true)));
        const m = sb.state(MATCH);
        sb.patch(f.outs, m);
        const s = b.state(NEG);
        s.sub = { start: f.start, size: sb.n };
        // its tail: the rest of the segment once its machine has died
        const tail = b.star(b.char(notSlash));
        s.o2 = tail.start;
        frags.push({ start: s, outs: [[s, "o"] as Out].concat(tail.outs) });
      } else {
        const f = b.alt(alts.map(([x, y]) => compileSeq(b, p, x, y, true)));
        frags.push(c === 0x3f ? b.opt(f) : c === 0x2a ? b.star(f) : c === 0x2b ? b.plus(f) : f);
      }
      k = e;
      continue;
    }
    if (c === 0x2a) {
      let e = k;
      while (e < j && cs[e] === 0x2a) e++;
      // `**(a)`: the last star of a run is the prefix of an extended group that follows it
      if (e - k >= 2 && e < j && cs[e] === 0x28 && p.close[e] > 0 && p.close[e] < j) e--;
      const prev = k === i ? -1 : cs[k - 1];
      // a segment's start: the pattern's or a group's, after a slash, or after a group that closed
      const segStart = k === i || prev === SLASH || prev === 0x7d || prev === 0x29;
      // a run of two stars, or of four or more (the pairs of `**/**/`), alone in its segment is a globstar; three are a star
      const globRun = e - k === 2 || e - k >= 4;
      if (globRun && segStart && (e === j ? !follow : cs[e] === SLASH)) {
        if (e === j) {
          // a trailing globstar: anything, slashes too; before the slash that follows its group: the group's alternative
          // takes the slash with it (see the group's case)
          frags.push(b.star(b.char(anyChar, true)));
          k = e - 1;
        } else {
          // a globstar segment with its slash: none or more whole segments, each with its slash
          frags.push(b.star(b.seq([b.star(b.char(notSlash, true)), b.char(isSlash)])));
          k = e;
        }
        continue;
      }
      // a star that is the last segment after a globstar segment is not empty (`a/**/*` does not match `a/`)
      const whole = e === j && j === cs.length && k >= 3 && cs[k - 1] === SLASH && cs[k - 2] === 0x2a && cs[k - 3] === 0x2a && (k === 3 || cs[k - 4] === SLASH);
      frags.push(whole ? b.plus(b.char(notSlash, true)) : b.star(b.char(notSlash, true)));
      k = e - 1;
      continue;
    }
    if (c === 0x3f) {
      frags.push(b.char(notSlash, true));
      continue;
    }
    if (c === 0x5b && p.classEnd[k] > 0) {
      frags.push(b.char(classPredicate(cs, k, p.classEnd[k]), true));
      k = p.classEnd[k];
      continue;
    }
    if (c === 0x7b && p.close[k] > 0 && p.close[k] < j) {
      const e = p.close[k];
      const body = p.str === undefined ? null : p.str.slice(k + 1, e);
      const range = braceRange(body ?? String.fromCodePoint(...cs.slice(k + 1, e)));
      if (range) {
        frags.push(b.alt(range.map(s => b.seq(Array.from(s, ch => literal(b, ch.codePointAt(0)!))))));
      } else {
        const uniq: [number, number][] = [];
        if (body !== null && !/[\\\[({]/.test(body)) {
          // no escape, class or group inside: the alternatives are the text between commas, told apart natively
          const padded = "," + body + ",";
          for (const alt of uniqueAlts(body)) {
            const x = k + 1 + padded.indexOf("," + alt + ",");
            uniq.push([x, x + alt.length]);
          }
        } else {
          const seen = new Set<string>();
          for (const [x, y] of splitTop(p, k + 1, e, 0x2c)) {
            const key = String.fromCodePoint(...cs.slice(x, y));
            if (!seen.has(key)) {
              seen.add(key);
              uniq.push([x, y]);
            }
          }
        }
        // an alternative that ends in a globstar segment, with a slash after the group: `{a/**,b}/c` is `a/**/c` or `b/c`, so the
        // alternatives take the rest of the pattern with them (the globstar's slash is the group's)
        const globEnd = (x: number, y: number): number => {
          let r = 0;
          while (y - r > x && cs[y - r - 1] === 0x2a) r++;
          const start = y - r;
          return (r === 2 || r >= 4) && (start === x || cs[start - 1] === SLASH) ? r : 0;
        };
        if (e + 1 < j && cs[e + 1] === SLASH && uniq.some(([x, y]) => globEnd(x, y) > 0)) {
          const alts = uniq.map(([x, y]) => {
            const r = globEnd(x, y);
            if (r === 0) return b.seq([compileSeq(b, p, x, y, true), compileSeq(b, p, e + 1, j, follow)]);
            return b.seq([
              compileSeq(b, p, x, y - r, true),
              b.star(b.seq([b.star(b.char(notSlash, true)), b.char(isSlash)])),
              compileSeq(b, p, e + 2, j, follow),
            ]);
          });
          frags.push(b.alt(alts));
          k = j;
          continue;
        }
        frags.push(b.alt(uniq.map(([x, y]) => compileSeq(b, p, x, y, follow || e + 1 < j))));
      }
      k = e;
      continue;
    }
    frags.push(literal(b, c));
  }
  return b.seq(frags);
}

// whole and prefix: the answers kept by input (a scan asks the same names again and again), emptied when they grow past a bound
type Compiled = { m: Machine; neg: boolean; whole: Map<string, boolean>; prefix: Map<string, boolean>; plain: boolean; walks?: [Walk | null, Walk | null] };

const CACHE_MAX = 4096;

// matches: whether the machine of c accepts text (whole), or still has a state alive at its end (a prefix, for a directory)
function matches(c: Compiled, text: string, whole: boolean, strict = false): boolean {
  const cache = whole ? c.whole : c.prefix;
  const key = strict ? "\0" + text : text;
  let r = cache.get(key);
  if (r === undefined) {
    const input = codePoints(text);
    r = run(c.m, input, 0, input.length, whole, strict);
    if (cache.size >= CACHE_MAX) cache.clear();
    cache.set(key, r);
  }
  return r;
}

// compiledOf: compile's result kept by pattern, for the scans of a pattern repeated
const compiledByPattern = new Map<string, Compiled>();
function compiledOf(pattern: string): Compiled {
  let c = compiledByPattern.get(pattern);
  if (c === undefined) {
    c = compile(pattern);
    if (compiledByPattern.size >= 256) compiledByPattern.clear();
    compiledByPattern.set(pattern, c);
  }
  return c;
}

function compile(pattern: string): Compiled {
  let neg = false;
  let s = pattern;
  while (s[0] === "!" && s[1] !== "(") {
    neg = !neg;
    s = s.slice(1);
  }
  const p = scanPattern(s);
  const b = new Builder();
  const f = compileSeq(b, p, 0, p.cs.length);
  const m = b.state(MATCH);
  b.patch(f.outs, m);
  return { m: { start: f.start, size: b.n }, neg, whole: new Map(), prefix: new Map(), plain: !b.hasNeg };
}

// simulate: the machine m run over input from i towards j as a set of states, step(pos, states) told before each code point
// (and at j) and stopping the run when it returns false; true when every state died before j. A !(...) state, reached at
// pos, goes on at each later e of its segment where its own machine does not accept input[pos:e] (its prefixes' answers
// from one run of that machine), and once that machine dies, through its tail (any more of the segment) at once.
function simulate(m: Machine, input: number[], i: number, j: number, step: (pos: number, cur: State[]) => boolean, strict = false): boolean {
  const mark = new Int32Array(m.size).fill(-1);
  const pending = new Map<number, State[]>();
  const later = (e: number, s: State) => {
    const l = pending.get(e);
    if (l) l.push(s);
    else pending.set(e, [s]);
  };
  const add = (s0: State | null, pos: number, list: State[]) => {
    const stack: (State | null)[] = [s0];
    while (stack.length > 0) {
      const s = stack.pop();
      if (!s || mark[s.id] === pos) continue;
      mark[s.id] = pos;
      if (s.t === SPLIT) {
        stack.push(s.o2, s.o);
      } else if (s.t === NEG) {
        const acc: boolean[] = [];
        let stopped = false;
        const died = simulate(s.sub!, input, pos, j, (p, cur) => {
          acc.push(cur.some(x => x.t === MATCH));
          if (p < j && input[p] === SLASH) {
            stopped = true;
            return false;
          }
          return true;
        }, strict);
        for (let k = 0; k < acc.length; k++) {
          if (acc[k]) continue;
          if (k === 0) stack.push(s.o);
          else later(pos + k, s.o!);
        }
        const deadAt = pos + acc.length;
        if (died && !stopped && deadAt <= j && input[deadAt - 1] !== SLASH) later(deadAt, s.o2!);
      } else list.push(s);
    }
  };
  let cur: State[] = [];
  add(m.start, i, cur);
  for (let pos = i; ; pos++) {
    if (!step(pos, cur) || pos === j) return false;
    const c = input[pos];
    const next: State[] = [];
    // strict: a wildcard does not take the period that begins a segment (dot off, a pattern that names a dot segment itself)
    const hidden = strict && c === DOT && (pos === 0 || input[pos - 1] === SLASH);
    for (const s of cur) if (s.t === CHAR && s.f!(c) && !(hidden && s.wild)) add(s.o, pos + 1, next);
    const l = pending.get(pos + 1);
    if (l) {
      pending.delete(pos + 1);
      for (const s of l) add(s, pos + 1, next);
    }
    cur = next;
    if (cur.length === 0 && pending.size === 0) return true;
  }
}

// run: whether the machine m accepts input[i:j]; with whole false, whether a state is still alive at j (a prefix's test)
function run(m: Machine, input: number[], i: number, j: number, whole = true, strict = false): boolean {
  let answer = false;
  simulate(m, input, i, j, (pos, cur) => {
    if (pos === j) answer = whole ? cur.some(s => s.t === MATCH) : cur.length > 0;
    return true;
  }, strict);
  return answer;
}

// A walk of a directory tree carries the states of a machine with no !(...) in it down the tree, as a lazily built deterministic
// automaton (a node is a set of the machine's states, its moves by code point made when first asked and kept): Walk.over(node, name)
// is the node after name, the entry costs its name's length, not its path's. Its answers are run's.
interface DNode { states: State[]; match: boolean; dead: boolean; seg: boolean; next: Map<number, DNode> }
class Walk {
  private mark: Int32Array;
  private gen = 0;
  private nodes = new Map<string, DNode>();
  readonly root: DNode;
  constructor(private m: Machine, private strict: boolean) {
    this.mark = new Int32Array(m.size).fill(-1);
    this.root = this.node(this.close([m.start]), true);
  }
  private close(seeds: (State | null)[]): State[] {
    const out: State[] = [];
    const mark = this.mark;
    const g = ++this.gen;
    const stack: (State | null)[] = seeds.slice().reverse();
    while (stack.length > 0) {
      const st = stack.pop();
      if (!st || mark[st.id] === g) continue;
      mark[st.id] = g;
      if (st.t === SPLIT) stack.push(st.o2, st.o);
      else out.push(st);
    }
    return out;
  }
  private node(states: State[], seg: boolean): DNode {
    const k = (seg ? "/" : "") + states.map(st => st.id).sort((x, y) => x - y).join(",");
    let n = this.nodes.get(k);
    if (n === undefined) {
      n = { states, match: states.some(st => st.t === MATCH), dead: states.length === 0, seg, next: new Map() };
      if (this.nodes.size >= 20000) this.nodes.clear();
      this.nodes.set(k, n);
    }
    return n;
  }
  move(n: DNode, c: number): DNode {
    let r = n.next.get(c);
    if (r === undefined) {
      const seeds: State[] = [];
      const hidden = this.strict && n.seg && c === DOT;
      for (const st of n.states) if (st.t === CHAR && st.f!(c) && !(hidden && st.wild)) seeds.push(st.o!);
      r = this.node(this.close(seeds), c === SLASH);
      n.next.set(c, r);
    }
    return r;
  }
  over(n: DNode, name: string): DNode {
    for (let i = 0; i < name.length && !n.dead; i++) {
      let c = name.charCodeAt(i);
      if (c >= 0xd800 && c < 0xdc00 && i + 1 < name.length) {
        const d = name.charCodeAt(i + 1);
        if (d >= 0xdc00 && d < 0xe000) {
          c = ((c - 0xd800) << 10) + (d - 0xdc00) + 0x10000;
          i++;
        }
      }
      n = this.move(n, c);
    }
    return n;
  }
}

const codePoints = (s: string) => Array.from(s, ch => ch.codePointAt(0)!);

function invalidArg(message: string): any {
  const e: any = new TypeError(message);
  e.code = "ERR_INVALID_ARG_TYPE";
  return e;
}

const globs = new WeakMap<object, { pattern: string; compiled: Compiled | null }>();

function globOf(g: any) {
  const r = globs.get(g);
  if (!r) throw new TypeError("Expected a Glob");
  if (r.compiled === null) r.compiled = compile(r.pattern);
  return r;
}

export class Glob {
  constructor(pattern: any) {
    if (typeof pattern !== "string") throw invalidArg("pattern must be a string");
    globs.set(this, { pattern, compiled: null });
  }
  match(path: any): boolean {
    const r = globOf(this);
    if (typeof path !== "string") throw invalidArg("str must be a string");
    return matches(r.compiled!, path, true) !== r.compiled!.neg;
  }
  scanSync(opts?: any): IterableIterator<string> {
    const r = globOf(this);
    const o = checkOptions(opts);
    checkCwd(o, "scanSync", r.pattern);
    return scan(r.pattern, o)[Symbol.iterator]();
  }
  scan(opts?: any): AsyncIterableIterator<string> {
    const r = globOf(this);
    const o = checkOptions(opts);
    checkCwd(o, "scan", r.pattern);
    let items: string[] = [];
    let err: any = null;
    try {
      items = scan(r.pattern, o);
    } catch (e) {
      err = e;
    }
    let i = 0;
    const it: any = {
      next() {
        if (err) {
          const e = err;
          err = null;
          items = [];
          return Promise.reject(e);
        }
        return Promise.resolve(i < items.length ? { value: items[i++], done: false } : { value: undefined, done: true });
      },
      return() {
        i = Infinity;
        return Promise.resolve({ value: undefined, done: true });
      },
      [Symbol.asyncIterator]() {
        return this;
      },
    };
    return it;
  }
  get [Symbol.toStringTag]() {
    return "Glob";
  }
}

// the longest path Linux takes (PATH_MAX): a cwd over it, or a pattern's leading dot components that make the path longer, is ENAMETOOLONG
const MAX_PATH_BYTES = 4096;

function nameTooLong(message: string): any {
  const e: any = new Error(message);
  e.code = "ENAMETOOLONG";
  e.errno = -36;
  e.syscall = "scan";
  return e;
}

// checkOptions: the options as scan reads them, every one before the cwd's length is judged (String objects are strings, an array is
// an object, an option's ToBoolean; null reads as absent for onlyFiles)
function checkOptions(opts: any): any {
  if (opts === undefined || opts === null) return {};
  if (typeof opts === "string" || opts instanceof String) return { cwd: String(opts) };
  if (typeof opts !== "object") throw invalidArg("GlobScanOptions must be an object");
  // an option is read from the object's own properties: Object.prototype's (a polluted one) is not consulted
  const get = (k: string): any => (Object.prototype.hasOwnProperty.call(opts, k) ? opts[k] : undefined);
  const cwdRaw = get("cwd");
  if (cwdRaw !== undefined && typeof cwdRaw !== "string" && !(cwdRaw instanceof String)) throw invalidArg("GlobScanOptions.cwd must be a string");
  const o: any = {
    cwd: cwdRaw === undefined ? undefined : String(cwdRaw),
    dot: !!get("dot"),
    absolute: !!get("absolute"),
    followSymlinks: !!get("followSymlinks"),
    throwErrorOnBrokenSymlink: !!get("throwErrorOnBrokenSymlink"),
    onlyFiles: get("onlyFiles") === undefined || get("onlyFiles") === null ? true : !!get("onlyFiles"),
  };
  return o;
}

function nullByte(what: string): any {
  const e: any = new TypeError("The argument '" + what + "' must be a string without null bytes");
  e.code = "ERR_INVALID_ARG_VALUE";
  return e;
}

function checkCwd(o: any, method: string, pattern: string): void {
  if (o.cwd !== undefined && o.cwd.includes("\0")) throw nullByte("cwd");
  if (pattern.includes("\0")) throw nullByte("pattern");
  if (o.cwd !== undefined && Buffer.byteLength(o.cwd) >= MAX_PATH_BYTES) {
    throw new Error(method + ": invalid `cwd`, longer than " + MAX_PATH_BYTES + " bytes");
  }
}

// scan: the paths under cwd the pattern matches, walked from its literal leading segments, a directory entered only while the
// automaton is alive after it
function scan(pattern: string, o: any): string[] {
  const cwd = pathMod.resolve(o.cwd === undefined ? process.cwd() : o.cwd);
  const dot = !!o.dot;
  const onlyFiles = o.onlyFiles !== false;
  const follow = !!o.followSymlinks;
  const throwBroken = !!o.throwErrorOnBrokenSymlink;
  let p = pattern;
  let neg = false;
  while (p[0] === "!" && p[1] !== "(") {
    neg = !neg;
    p = p.slice(1);
  }
  let root = cwd;
  let prefix = "";
  let abs = !!o.absolute;
  if (p.startsWith("/")) {
    root = "/";
    prefix = "/";
    p = p.replace(/^\/+/, "");
    abs = false;
  }
  // the leading dot components make the path longer as text (collapseDots appends "/." or "/.." for each): past PATH_MAX it is
  // ENAMETOOLONG
  let dotBytes = Buffer.byteLength(root);
  for (;;) {
    if (p.startsWith("./")) {
      p = p.slice(2);
      prefix += "./"; // the paths keep the pattern's own leading ./ (as a shell's would)
      dotBytes += 2;
    } else if (p.startsWith("../")) {
      prefix += "../";
      root = pathMod.dirname(root);
      p = p.slice(3);
      dotBytes += 3;
    } else break;
    if (dotBytes >= MAX_PATH_BYTES) throw nameTooLong("ENAMETOOLONG: name too long, scan '" + o.cwd + "'");
  }
  const segs = p.split("/");
  let base = "";
  while (segs.length > 1 && !/[*?[\]{}()!\\]/.test(segs[0])) base += segs.shift() + "/";
  const rest = segs.join("/");
  const c = compiledOf(rest);
  // a name that begins with a period is walked only with dot, or when the pattern names one
  const dotNamed = /(^|\/)\./.test(rest);
  const deep = /\*\*|\{|\(/.test(rest);
  const maxDepth = deep ? Infinity : segs.length;
  const out: string[] = [];
  const viaLinks = new Set<string>();
  if (o.cwd !== undefined) {
    fs.statSync(cwd); // a cwd that is not there is the caller's error
  }
  const strict = !dot && dotNamed;
  // the automaton is a function of the machine alone, kept with it: a second scan of a pattern starts with the states the first made
  let walk: Walk | null = null;
  if (c.plain) {
    const ws = c.walks ?? (c.walks = [null, null]);
    walk = ws[strict ? 1 : 0] ?? (ws[strict ? 1 : 0] = new Walk(c.m, strict));
  }
  // a last segment that names one entry (no wildcard, no globstar before it): the entry is looked at in each directory the rest of the
  // pattern reaches, not found in a listing, so that what keeps it from being seen (a directory one may not search) is an error
  const lit = !neg && !deep && segs.length > 0 && segs[segs.length - 1] !== "" && !/[*?[\]{}()!\\]/.test(segs[segs.length - 1]) ? segs[segs.length - 1] : null;
  const visit = (dir: string, rel: string, depth: number, cur: DNode | null) => {
    let ents: any[];
    if (lit !== null && depth === segs.length - 1) {
      const full = dir === "/" ? "/" + lit : dir + "/" + lit;
      try {
        const st = fs.lstatSync(full);
        ents = [{ name: lit, isDirectory: () => st.isDirectory(), isFile: () => st.isFile(), isSymbolicLink: () => st.isSymbolicLink() }];
      } catch (err: any) {
        if (err && (err.code === "ENOENT" || err.code === "ENOTDIR")) return;
        const rr = rel === "" ? lit : rel + "/" + lit;
        const shown = abs ? pathMod.join(cwd, base + rr) : prefix + base + rr;
        const e: any = new Error(`${err.code}: ${err.message ? String(err.message).replace(/^[A-Z]+: /, "").replace(/,.*$/, "") : "stat failed"}, fstatat '${shown}'`);
        e.errno = err.errno;
        e.code = err.code;
        e.syscall = "fstatat";
        e.path = shown;
        throw e;
      }
    } else {
      try {
        ents = fs.readdirSync(dir, { withFileTypes: true });
      } catch {
        return;
      }
      ents.sort((a: any, b: any) => (a.name < b.name ? -1 : a.name > b.name ? 1 : 0));
    }
    for (const e of ents) {
      const name = e.name;
      if (!dot && !dotNamed && name[0] === ".") continue;
      const r = rel === "" ? name : rel + "/" + name;
      const full = dir === "/" ? "/" + name : dir + "/" + name;
      let isDir = e.isDirectory();
      let isFile = e.isFile();
      let linked: string | null = null; // a followed directory symlink's real path
      if (e.isSymbolicLink()) {
        try {
          const st = fs.statSync(full);
          isFile = st.isFile();
          isDir = st.isDirectory();
          if (isDir && !follow) {
            isDir = false;
            isFile = !onlyFiles;
          } else if (isDir) linked = fs.realpathSync(full);
        } catch (err) {
          if (throwBroken) throw err;
          isFile = !onlyFiles;
          isDir = false;
        }
      }
      const w = walk ? walk.over(cur!, name) : null;
      if (((w ? w.match : matches(c, r, true, strict)) !== neg) && (isFile || (!onlyFiles && isDir))) {
        out.push(abs ? pathMod.join(cwd, base + r) : prefix + base + r);
      }
      // a directory symlink is entered once along a path: one that resolves to a directory entered through a symlink above (or to
      // the one it is in) ends the walk there, so a symlink to "." gives its own entry and one nested visit
      if (isDir && depth + 1 < maxDepth && (linked === null || !viaLinks.has(linked))) {
        const down = w ? walk!.move(w, SLASH) : null;
        if (neg || (down ? !down.dead : matches(c, r + "/", false, strict))) {
          if (linked !== null) viaLinks.add(linked);
          visit(full, r, depth + 1, down);
          if (linked !== null) viaLinks.delete(linked);
        }
      }
    }
  };
  visit(pathMod.join(root, base), "", 0, walk ? walk.root : null);
  return out;
}

export default { Glob };
