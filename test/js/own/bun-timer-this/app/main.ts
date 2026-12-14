// JS11.4: a timer's callback is called on its handle, as in Node and Bun: this is the Timeout (the Immediate), so a callback
// clears, refreshes or marks its own timer; an arrow function keeps the this around it. Timers due at once fire in the order
// they were set, those of many more than one tick by their times.
const log: string[] = [];
const done = (name: string) => new Promise<void>(resolve => {
  if (name === "timeout") {
    const t = setTimeout(function (this: any, ...a: any[]) { log.push(name, String(this === t), this.constructor.name, a.join()); resolve(); }, 1, "a", "b");
  } else if (name === "immediate") {
    const t = setImmediate(function (this: any, ...a: any[]) { log.push(name, String(this === t), this.constructor.name, a.join()); resolve(); }, "c");
  } else if (name === "interval") {
    let n = 0;
    const t = setInterval(function (this: any) {
      this.count = (this.count ?? 0) + 1;
      if (++n < 3) return;
      clearInterval(this);
      log.push(name, String(this === t), String((t as any).count));
      resolve();
    }, 1);
  } else {
    let n = 0;
    setTimeout(function (this: any) {
      if (++n < 3) return void this.refresh();
      log.push(name, String(n));
      resolve();
    }, 1);
  }
});
for (const name of ["timeout", "immediate", "interval", "refreshed"]) {
  await done(name);
  console.log(log.splice(0).join(" "));
}
const outer = (function (this: any) { return new Promise(r => setTimeout(() => r(this), 1)); }).call("outer");
console.log("arrow:", String(await outer));

// order: 300 timers set with the delays 30 down to 1, ten of each
const fired: [number, number][] = [];
await new Promise<void>(resolve => {
  let left = 300;
  for (let i = 0; i < 300; i++) setTimeout(() => { fired.push([30 - Math.floor(i / 10), i]); if (--left === 0) resolve(); }, 30 - Math.floor(i / 10));
});
console.log("in order:", fired.every(([d, i], k) => k === 0 || fired[k - 1][0] < d || fired[k - 1][0] === d && fired[k - 1][1] < i), fired.length);
