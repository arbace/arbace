// Four CPU programs for managed-js speed (doc/core/SPEC.md §32.42): calls, arrays and integers, objects and floats, strings with closures and a
// generator. Each prints its result, then its milliseconds on a line of its own that begins with "time".
const part = (name, f) => { const t = Date.now(), r = f(); print(name + " " + r); print("time " + name + " " + (Date.now() - t)); };
part("calls", () => { function fib(n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); } return fib(27); });
part("sieve", () => { let n = 0; for (let round = 0; round < 3; round++) { const a = []; for (let i = 0; i <= 100000; i++) a[i] = true; n = 0; for (let i = 2; i <= 100000; i++) if (a[i]) { n++; for (let j = i * 2; j <= 100000; j += i) a[j] = false; } } return n; });
part("bodies", () => {
  class Body { constructor(x, y, vx, vy, m) { this.x = x; this.y = y; this.vx = vx; this.vy = vy; this.m = m; } move(d) { this.x += this.vx * d; this.y += this.vy * d; } }
  const bs = [new Body(0, 0, 0, 0, 40), new Body(5, 0, 0, 2.5, 1), new Body(0, 9, -2, 0, 1), new Body(-14, 0, 0, -1.6, 0.5)];
  for (let s = 0; s < 12000; s++) { for (const a of bs) for (const b of bs) if (a !== b) { const dx = b.x - a.x, dy = b.y - a.y, d2 = dx * dx + dy * dy + 0.01, k = b.m * 0.001 / (d2 * Math.sqrt(d2)); a.vx += dx * k; a.vy += dy * k; } for (const b of bs) b.move(0.001); }
  return bs.map((b) => b.x.toFixed(6)).join();
});
part("words", () => {
  function* words(n) { let x = 7; for (let i = 0; i < n; i++) { x = (x * 1103515245 + 12345) % 2147483648; yield "w" + (x % 997); } }
  const count = new Map(); for (const w of words(120000)) count.set(w, (count.get(w) || 0) + 1);
  return [...count].sort((a, b) => b[1] - a[1] || (a[0] < b[0] ? -1 : 1)).slice(0, 3).map(([w, n]) => w + "=" + n).join();
});
