// Bun.JSONC.parse's errors in Bun's lexer's words for a word that is no value ("Unexpected WORD": src/parsers/json.rs's tests at
// bun-v1.4.5, "nul", "truex", "truthy"), and a native error whose message is past Bun's synthetic allocation limit thrown with Bun's
// fallback message (BunString__toErrorInstance: "The error message exceeds the maximum string length"), Bun.JSONC.parse's
// SyntaxError and Bun.listen's Error (error-message-string-length-limit.test.ts; doc/js/SPEC.md §17.4, JS11.4 U).
import { setSyntheticAllocationLimitForTesting } from "bun:internal-for-testing";

const out: string[] = [];
const run = (name: string, f: () => unknown) => {
  try {
    f();
    out.push(name + ": did not throw");
  } catch (e) {
    const m = (e as Error).message;
    out.push(name + ": " + (e as Error).name + ": " + (m.length > 200 ? m.slice(0, 60) + "... (" + m.length + " characters)" : m));
  }
};
for (const text of ["nul", "[truex]", "[truthy]", '{"a": tru}', "aaaa"]) run("JSONC " + JSON.stringify(text), () => Bun.JSONC.parse(text));
run("JSONC true", () => out.push("true -> " + JSON.stringify(Bun.JSONC.parse("[true, false, null, /* c */ 1,]"))));
const long = Buffer.alloc(1024 * 1024 - 16, "a").toString();
run("JSONC long, no limit", () => Bun.JSONC.parse(long));
setSyntheticAllocationLimitForTesting(1024 * 1024);
run("JSONC long", () => Bun.JSONC.parse(long));
run("JSONC short", () => Bun.JSONC.parse("nul"));
run("Bun.listen long", () => Bun.listen({ unix: long, socket: { data() {} } }));
console.log(out.join("\n"));
