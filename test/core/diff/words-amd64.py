#!/usr/bin/env python3
"""Random amd64 instructions, this processor beside the meaning table (doc/core/SPEC.md §46.10); bin/lib/core/mach-words runs it.
  gen COUNT SEED                 COUNT lines "HEX FLAGS", the same for a seed. No SYSCALL, SYSENTER or INT, and nothing that loads a segment or its base
  run PROC OURS WORDS CPU KEPT   the processor's program PROC over OURS' instructions, cut to their length; a string that ends PROC is lost, by name
  compare KEPT CPU               what differs, a line a kind with its first case, and the counts; status 1 when anything differs"""
import collections, random, subprocess, sys

def gen(count, seed):
    rnd = random.Random(seed)
    prefixes = [[], [0x66], [0xf2], [0xf3], [0x67], [0xf0], [0x2e], [0x3e], [0x66, 0xf2], [0x66, 0xf3], [0xf2, 0x66], [0xf3, 0x66], [0xf2, 0xf3],
                [0xf3, 0xf2], [0x67, 0x66], [0xf0, 0x66], [0xf0, 0xf3], [0xf0, 0xf2], [0x67, 0xf3], [0x67, 0xf2], [0x66, 0x66], [0xf0, 0x67], [0x26, 0x36]]
    weights = [8, 3, 3, 3, 4] + [1] * 18
    rex = [None] * 6 + [0x40, 0x41, 0x42, 0x44, 0x45, 0x48, 0x48, 0x48, 0x49, 0x4a, 0x4c, 0x4d, 0x4f]
    seen = {}
    while len(seen) < count:
        p, r, m = rnd.choices(prefixes, weights)[0], rnd.choice(rex), rnd.random()
        if m < .3: o = [rnd.randrange(256)]
        elif m < .85: o = [0x0f, rnd.randrange(256)]
        elif m < .95: o = [0x0f, 0x38, rnd.choice(list(range(0x40)) + [0xf0, 0xf1] * 4)]
        else: o = [0x0f, 0x3a, rnd.randrange(0x64)]
        # 0f alone would take the ModRM byte for its opcode; 0f 00, 01 the system's; 0f a1, a9, b2, b4, b5, 0f ae, 8e a segment or its base, or fxrstor
        if o[0] in (0x0f, 0x64, 0x65, 0xc4, 0xc5, 0x62, 0x8f, 0xd5, 0xcd, 0xcc, 0x8e) and len(o) == 1: continue
        if len(o) == 2 and o[1] in (0x00, 0x01, 0x05, 0x34, 0xa1, 0xa9, 0xb2, 0xb4, 0xb5, 0xae): continue
        mod, rm = rnd.choice([0, 1, 1, 2, 3, 3]), rnd.randrange(8)
        t = [mod << 6 | rnd.randrange(8) << 3 | rm]
        if mod != 3 and rm == 4: t.append(rnd.choice([0x24, 0x25, 0x65, 0x64]) if rnd.random() < .4 else rnd.randrange(256))
        if mod == 1: t.append(rnd.choice([0, 8, 0xf8, 16, 1, 0xff]))
        if mod == 2: t += [rnd.choice([0, 8, 24]), 0, 0, 0]
        t += [rnd.choice([0, 1, 2, 5, 8, 0x1f, 0x21, 0x40, 0x80, 0xff]) for _ in range(9)]
        seen[bytes((p + ([r] if r else []) + o + t)[:15]).hex(), '%x' % (0x202 | (rnd.randrange(1 << 12) & 0x8d5))] = 1
    for x in seen: print(*x)

def run(proc, ours, words, cpu, kept):
    s = open(ours).read().splitlines()
    t = [(o[0] if o[2] == 'NONE' else o[0][:2 * int(o[3])]) + ' ' + o[1] for o in map(str.split, s)]
    out, keep, lost, i = [], [], [], 0
    while i < len(t):
        r = subprocess.run([proc], input='\n'.join(t[i:]) + '\n', capture_output=True, text=True, errors='replace').stdout.split('\n')[:-1]
        out += r; keep += s[i:i + len(r)]; i += len(r)
        if i < len(t): lost.append(t[i]); i += 1
    for f, x in ((words, t), (cpu, out), (kept, keep)): open(f, 'w').write('\n'.join(x) + '\n')
    print('   lost, the processor\'s program ended by it: %d %s' % (len(lost), ' '.join(x.split()[0] for x in lost[:8])))

REGS = 'RAX RCX RDX RBX RSP RBP RSI RDI R8 R9 R10 R11 R12 R13 R14 R15'.split()
FLAGS = [('CF', 0), ('PF', 2), ('AF', 4), ('ZF', 6), ('SF', 7), ('OF', 11), ('DF', 10)]
PLACE = 0x50000800

def mapped(a): return 0x10000000 <= a < 0x10002000 or 0x110000000 <= a < 0x110002000 or 0x50000000 <= a < 0x50001000

def compare(kept, cpufile):
    ours, cpu = ([l.split() for l in open(f)] for f in (kept, cpufile))
    assert len(ours) == len(cpu), 'as many lines on both sides'
    kinds, n = collections.OrderedDict(), collections.Counter()
    for o, p in zip(ours, cpu):
        assert p[0] == o[0][:len(p[0])], 'the same instruction on both sides: %s %s' % (o[0], p[0])
        add = lambda *k: kinds.setdefault(k[:3], []).append(' '.join(o[:4]) + ' ' + ' '.join(k[3:]))
        if o[2] == 'NONE': n['no instruction'] += 1; continue
        sig, how, name = int(p[2]), o[4], o[2].split('_')[0]
        if how == 'REFUSED': n['no row'] += 1; continue
        if how in ('TRAP', 'RUN'):
            # by name on our side: the processor must not go on, but where the bytes lie in no page of ours
            # an x87 exception unmasked and pending is the next waiting instruction's fault, and an INT3 does not wait: the table says so at once
            if 'is_left_to_the_next' in o[5]: n['an x87 fault still to come, by name'] += 1; continue
            n['a trap by name'] += 1
            if sig == 5 and 'no_byte' not in o[5]: add('ours stops, the processor goes on', name, o[5][:60])
            continue
        goes = int(o[5], 16)
        if not (goes < 1 << 47 or goes >= (1 << 64) - (1 << 47)): n['to no address there is'] += 1; continue
        if PLACE <= goes < PLACE + int(o[3]): n['into itself'] += 1; continue
        if sig != 5:
            touched = [int(x[1:].split('=')[0], 16) for x in o[40:]]
            if sig == 11 and (int(p[3], 16) == goes or not all(map(mapped, touched))): n['out of the pages'] += 1
            else: add('the processor stops, signal %d' % sig, name, '')
            continue
        n['compared'] += 1
        bad = []
        if int(p[3], 16) != goes: bad.append('RIP %s, ours %s' % (p[3], o[5]))
        bad += ['%s %s, ours %s' % (g, a, b) for g, a, b in zip(REGS, p[4:20], o[6:22]) if b != '?' and int(a, 16) != int(b, 16)]
        fl = int(p[20], 16)
        bad += ['%s %d, ours %s' % (g, fl >> b & 1, x) for x, (g, b) in zip(o[22], FLAGS) if x != '?' and int(x) != fl >> b & 1]
        if o[23] != '?' and int(o[23], 16) != int(p[21], 16) & 63: bad.append('MXCSR %s, ours %s' % (p[21], o[23]))
        for i in range(16):
            v = int(p[23 + 2 * i], 16) << 64 | int(p[22 + 2 * i], 16)
            if o[24 + i] != '?' and int(o[24 + i], 16) != v: bad.append('XMM%d %x, ours %s' % (i, v, o[24 + i]))
        mine = dict(x[1:].split('=') for x in o[40:])
        its = {'%x' % ((0x10000000 if x[0] == 'L' else 0x110000000) + int(x[1:].split('=')[0], 16)): '%x' % int(x.split('=')[1], 16) for x in p[54:]}
        bad += ['memory %s: %s, ours %s' % (a, its.get(a), mine.get(a)) for a in sorted(set(mine) | set(its)) if mine.get(a) != '?' and mine.get(a) != its.get(a)][:4]
        if bad: n['differ'] += 1; add('differs', name, bad[0].split()[0], '; '.join(bad)[:300])
    for k, v in kinds.items(): print('   FAIL %s: %d, the first %s' % (' '.join(k), len(v), v[0]))
    print('core.asm amd64 words: ' + ', '.join('%d %s' % (c, k) for k, c in sorted(n.items(), key=lambda x: -x[1])) + '; %d kinds that fail' % len(kinds))
    return 1 if kinds or not n['compared'] else 0

if __name__ == '__main__':
    verb, a = sys.argv[1], sys.argv[2:]
    if verb == 'gen': gen(int(a[0]), int(a[1]))
    elif verb == 'run': run(*a)
    else: sys.exit(compare(*a))
