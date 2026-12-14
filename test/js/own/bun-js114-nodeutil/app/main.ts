// node:util's members that Bun's util.test.js states (JS11.4, UTIL): parseEnv (Node's dotenv parser), styleText (the order of the
// codes, hex colours, "none", the stream check), getCallSites' shape, isBuffer, _extend, isError against types.isNativeError,
// inspect.defaultOptions as an accessor, libuv's error table, and bun:internal-for-testing's exposedInternals["internal/validators"].
import util from "node:util";
import { exposedInternals } from "bun:internal-for-testing";

const err = (f: () => unknown) => {
  try {
    f();
    return "no error";
  } catch (e: any) {
    return e.name + " " + e.code + ": " + e.message;
  }
};

// parseEnv
console.log("parseEnv:", JSON.stringify(util.parseEnv("BASIC=basic\n# C=1\nexport EXP = yes\nEQ=a==b\nQ1='single # kept' # c\nQ2=\"two\\nlines\"\nQ3=`back'tick\"`\nINL=value # comment\nEMPTY=\n  SP =  x y  \nML=\"a\nb\"\nBAD=\"open\nNEXT=1\nBASIC=again\n")));
console.log("parseEnv indices:", JSON.stringify(util.parseEnv("A=1\n0=zero\n2023=y\n4294967295=notidx\n")), JSON.stringify(Object.keys(util.parseEnv("b=1\n7=2\na=3\n"))));
console.log("parseEnv String object:", JSON.stringify(util.parseEnv(new String("FOO=bar") as any)), "| empty:", JSON.stringify(util.parseEnv("")));
console.log("parseEnv errors:", err(() => util.parseEnv(1 as any)), "|", err(() => util.parseEnv(null as any)));

// styleText: codes open in order and close in reverse, hex colours 24-bit and reopened after an inner close, "none" nothing
const nv = { validateStream: false };
console.log("styleText:", JSON.stringify(util.styleText(["bold", "red"], "t", nv)), JSON.stringify(util.styleText("#fc0", "t", nv)), JSON.stringify(util.styleText(["none", "#AABBCC"], "t", nv)));
console.log("styleText nest:", JSON.stringify(util.styleText("#ff0000", "a" + util.styleText("#0000ff", "b", nv) + "c", nv)));
console.log("styleText errors:", err(() => util.styleText("#ggg", "t", nv)).slice(0, 62), "|", err(() => util.styleText("red", 1 as any)), "|", err(() => util.styleText("red", "t", { stream: {} } as any)));
console.log("styleText bigint:", err(() => util.styleText(5n as any, "t")).slice(-14));
console.log("styleText not a terminal:", JSON.stringify(util.styleText("red", "t", { stream: { isTTY: false, write() {} } } as any)), JSON.stringify(util.styleText("red", "t", { stream: { isTTY: true, getColorDepth: () => 8, write() {} } } as any)));

// getCallSites, isBuffer, _extend
function here() {
  return util.getCallSites(2);
}
const sites = here();
console.log("getCallSites:", sites.length > 0, Object.keys(sites[0]).join(","), sites[0].scriptName.endsWith("main.ts"), sites[0].column === sites[0].columnNumber, err(() => util.getCallSites(0)).slice(0, 40));
console.log("isBuffer:", util.isBuffer(Buffer.from("a")), util.isBuffer(new Uint8Array(1)), util.isBuffer("foo"));
console.log("_extend:", JSON.stringify(util._extend({ a: 1 }, { b: 2 })), JSON.stringify(util._extend({ a: 1 }, null as any)), JSON.stringify(util._extend({ a: 1 }, [] as any)));

// isError and isNativeError
const fake = Object.create(Error.prototype);
console.log("isError:", util.isError(new TypeError()), util.isError(fake), util.types.isNativeError(fake), util.isError({ name: "Error" }), util.isError({ [Symbol.toStringTag]: "Error" }));
const { proxy, revoke } = Proxy.revocable({}, {});
revoke();
console.log("isError revoked:", err(() => util.isError(proxy)));

// inspect.defaultOptions
const saved = { ...util.inspect.defaultOptions };
util.inspect.defaultOptions = { depth: 0 };
console.log("defaultOptions:", util.inspect({ a: { b: 1 } }), err(() => ((util.inspect as any).defaultOptions = [])), "|", err(() => util.formatWithOptions(null as any, "x")), "|", util.formatWithOptions([] as any, "%s", 1));
util.inspect.defaultOptions = saved;

// libuv's table
const map = util.getSystemErrorMap();
console.log("errors:", map.size > 80, JSON.stringify(map.get(-2)), JSON.stringify(map.get(-3008)), util.getSystemErrorName(-4095), util.getSystemErrorName(-4034), err(() => util.getSystemErrorName(-0)).slice(-12));

// exposedInternals["internal/validators"]
const { validateObject, kValidateObjectAllowNullable, kValidateObjectAllowArray, kValidateObjectAllowFunction } = exposedInternals["internal/validators"];
const fn = function fn() {};
console.log("validateObject:", err(() => validateObject([], "foo")), "|", err(() => validateObject(null, "foo", kValidateObjectAllowArray | kValidateObjectAllowFunction)), "|", err(() => validateObject(fn, "foo", kValidateObjectAllowNullable | kValidateObjectAllowArray)), "|", err(() => validateObject([], "foo", kValidateObjectAllowNullable | kValidateObjectAllowFunction)));
console.log("validateObject allowed:", [validateObject(null, "foo", kValidateObjectAllowNullable), validateObject([], "foo", kValidateObjectAllowArray), validateObject(fn, "foo", kValidateObjectAllowFunction)].length, Object.keys(exposedInternals).join(","));
