// JS11.4 STREAM (node:stream/iter, in part): with --experimental-stream-iter the module is a builtin and warns at its first load;
// each consumer over a source, an unknown encoding refused; what Arbace does not provide refuses by name. Without the flag it is
// not a builtin.
if (!process.execArgv.includes("--experimental-stream-iter")) {
  const paths = require.resolve.paths("stream/iter");
  let without = "";
  try { require("node:stream/iter"); } catch (e: any) { without = e.message; }
  console.log("without the flag:", Array.isArray(paths) ? "a package" : "a builtin", "|", without);
  const child = Bun.spawnSync({ cmd: [process.execPath, "--experimental-stream-iter", import.meta.path], stdout: "pipe", stderr: "pipe" });
  console.log(child.stdout.toString().trimEnd());
  console.log("stderr:", child.stderr.toString().trimEnd().replace(/node:\d+/, "node:PID"));
} else {
  console.log("with it:", require.resolve.paths("stream/iter"));
  const it = require("node:stream/iter");
  const chunks = async function* () { yield "he"; yield [new Uint8Array([108, 108]), "o"]; };
  const fails = async (f: () => any) => { try { await f(); return "none"; } catch (e: any) { return [e.name, e.code, e.message].join("|"); } };
  console.log("text:", await it.text(it.from(chunks())), it.textSync(["a", ["b", "c"]]), await it.text("hé".normalize(), { encoding: "utf-8" }));
  console.log("bytes:", await it.bytes(chunks()), it.bytesSync("hi"));
  console.log("array:", (await it.array(chunks())).length, it.arraySync(["a", "b"]).length);
  console.log("arrayBuffer:", (await it.arrayBuffer(chunks())).byteLength, it.arrayBufferSync("abc").byteLength);
  console.log("encoding:", await fails(() => it.text(it.from("x"), { encoding: "nope" })));
  console.log("limit:", await fails(() => it.bytesSync("12345", { limit: 4 })));
  console.log("input:", await fails(() => it.from(null)));
  console.log("refused:", await fails(() => it.pull("x")));
}
