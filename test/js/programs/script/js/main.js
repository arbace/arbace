// A script: closures, a class with a private field and a getter, destructuring, a tagged template, string and array methods.
function counter(start) {
  let n = start;
  return { next: () => ++n, reset() { n = start; } };
}
const c = counter(10);
c.next(); c.next();
console.log("counter", c.next());
c.reset();
console.log("after reset", c.next());

class Account {
  #balance = 0;
  constructor(owner) { this.owner = owner; }
  deposit(x) { if (x <= 0) throw new RangeError("deposit must be positive"); this.#balance += x; return this; }
  get balance() { return this.#balance; }
}
const a = new Account("ada").deposit(5).deposit(7);
console.log(a.owner, a.balance);
try { a.deposit(-1); } catch (e) { console.log(e.name + ": " + e.message); }

const { x, y = 3, ...rest } = { x: 1, z: 4, w: 5 };
console.log(x, y, JSON.stringify(rest));

function tag(strings, ...vals) { return strings.raw.join("|") + " / " + vals.join(","); }
console.log(tag`a${1}b${2}c`);

const words = "the quick brown fox".split(" ");
console.log(words.map(w => w[0].toUpperCase() + w.slice(1)).join(" "));
console.log([5, 1, 4, 2, 3].sort((p, q) => p - q).filter(v => v % 2).reduce((s, v) => s + v, 0));
print("print works too");
