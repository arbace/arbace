// JavaScriptCore's frame positions as Bun prints them (JS11.4 H): a new expression of a built-in error at its callee, of a
// derived error class at its new keyword (the frame below the subclass's constructors, which the stack leaves out), and in
// a TypeScript unit, its throw statements among them, as in JavaScript's (pos.ts; under bun test a throw's is its closing
// parenthesis: bun-apps/tests/throwpos.test.ts).
import { tsError, tsNamed, tsThrown, tsArgument } from "./pos.ts";
class NamedError extends Error {
  constructor(message) {
    super(message);
    this.name = "NamedError";
  }
}
class Implicit extends Error {}
class Deeper extends NamedError {}
function base() { return new Error("base"); }
function named() { return new NamedError("named"); }
console.log(base().stack);
console.log(named().stack);
console.log(new Implicit("implicit").stack);
console.log(new Deeper("deeper").stack);
console.log(tsError().stack);
console.log(tsNamed().stack);
console.log(tsThrown().stack);
console.log(tsArgument().stack);
console.error(new NamedError("printed"));
console.error(tsError());
