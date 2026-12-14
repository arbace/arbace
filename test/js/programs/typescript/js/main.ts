import { Stack, type Pair } from "./stack.ts";

function sum(xs: readonly number[]): number {
  let t: number = 0;
  for (const x of xs) t += x;
  return t;
}
const s = new Stack<number>().push(1, 2, 3);
const p: Pair<number | undefined, number> = s.peekPair();
console.log("peek", p[0], "size", p[1]);
console.log("popped", s.pop()!, "size", s.size);
const total = sum([s.pop() as number, 10, 20]);
console.log("sum", total);
const label = <T,>(v: T, f: (x: T) => string): string => f(v);
console.log(label<number>(total, n => `n=${n}`));
let maybe: string | null = null;
console.log(maybe ?? "nothing", typeof (maybe satisfies string | null));
