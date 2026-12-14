const xs: number[] = [1, 2];
let n = 0;
for (const x of xs) n += await (await Promise.resolve({ t: () => x })).t();
while (n < 3) await (n += 1);
console.log("ts top-level await", n);
