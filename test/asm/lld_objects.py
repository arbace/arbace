# bin/repr-asm --arch riscv64 lld-objects (RV6), the oracle tier's, by hand: each test's RUN lines run with the host's LLVM 23 tools
# (llvm-mc, ld.lld, ...) in WORK/<test>/ as lit runs them: llvm-mc's objects (lld-check's development inputs, REPR_ASM_LLD_OBJS) and lld's
# outputs (to compare by hand). Never in a check.
import os, re, subprocess, sys
src, work = sys.argv[1], sys.argv[2]
tests = sys.argv[3:] or sorted(f for f in os.listdir(src) if f.startswith('riscv') or (src.rstrip('/').endswith('lld-riscv64') and f.endswith('.s')))
env = dict(os.environ, PATH=(os.environ.get('REPR_ASM_LLVM_BIN') or os.environ.get('REPR_LLVM_BIN') or '/usr/lib/llvm23/bin') + ':' + os.environ['PATH'])  # the user, 2026-12-10: the pinned 23.1.5's wrappers when taken
for t in tests:
    p = os.path.join(src, t)
    lines, cur = [], ''
    for l in open(p, encoding='latin1'):
        m = re.search(r'RUN:(.*)$', l)
        if not m: continue
        s = m.group(1).rstrip()
        if s.endswith('\\'): cur += s[:-1] + ' '; continue
        lines.append((cur + s).strip()); cur = ''
    w = os.path.join(work, t)
    os.makedirs(w, exist_ok=True)
    tt = os.path.join(w, 't')
    def sub(s):
        s = s.replace('%s', p).replace('%S', src).replace('%p', src).replace('%t', tt)
        s = re.sub(r'\bnot ', '! ', s)
        return s
    script = '\n'.join(sub(l) + '  # RUNLINE' for l in lines)
    r = subprocess.run(['bash', '-c', script], cwd=w, env=env, capture_output=True, text=True)
    open(os.path.join(w, 'script.sh'), 'w').write(script)
    open(os.path.join(w, 'log'), 'w').write(r.stdout + r.stderr)
    print(t, r.returncode)
