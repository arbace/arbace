// JS10.9: Bun.spawn and Bun.spawnSync of the child bun's -e (bunExe(), process.execPath: Arbace's Bun driver), its output
// read back as pipes, its status, its arguments, its environment as given, its standard input from a pipe, bytes, a Blob and a
// Response, onExit and resourceUsage.
const bun = process.execPath;
console.log("execPath", bun);

const p = Bun.spawn({ cmd: [bun, "-e", "console.log('out', process.argv.length > 0); console.error('err'); process.exit(7)"], stderr: "pipe" });
const [out, err, code] = await Promise.all([p.stdout.text(), p.stderr.text(), p.exited]);
console.log("spawn", JSON.stringify(out), JSON.stringify(err), code, p.exitCode, p.signalCode, typeof p.pid, p.killed);

const s = Bun.spawnSync([bun, "-e", "console.log(process.argv.slice(-2).join(','))", "a b", "c"]);
console.log("spawnSync", s.success, s.exitCode, JSON.stringify(s.stdout.toString()), s.stderr.length, Buffer.isBuffer(s.stdout));

const e = Bun.spawnSync({ cmd: ["bun", "-e", "console.log(Object.keys(process.env).sort().join(','), process.env.GREETING)"], env: { GREETING: "hi", B: "2" } });
console.log("env", e.stdout.toString().trim());

const f = Bun.spawnSync({ cmd: [bun, "-e", "process.exit(3)"] });
console.log("failure", f.success, f.exitCode);

const echo = "let s = ''; process.stdin.on('data', d => s += d); process.stdin.on('end', () => console.log('got', JSON.stringify(s)))";
const echoAwait = "const t = await Bun.stdin.text(); console.log('got', JSON.stringify(t))";
const piped = Bun.spawn([bun, "-e", echoAwait], { stdin: "pipe" });
piped.stdin.write("one ");
piped.stdin.write(new TextEncoder().encode("two"));
piped.stdin.end();
console.log("pipe", (await piped.stdout.text()).trim());
for (const [name, input] of [["bytes", new TextEncoder().encode("bytes!")], ["arraybuffer", new TextEncoder().encode("ab").buffer],
  ["blob", new Blob(["blob!"])], ["response", new Response("response!")]]) {
  const c = Bun.spawn([bun, "-e", name === "bytes" ? echo : echoAwait], { stdin: input });
  console.log(name, (await c.stdout.text()).trim());
}
const sync = Bun.spawnSync([bun, "-e", echoAwait], { stdin: new TextEncoder().encode("sync input") });
console.log("spawnSync stdin", sync.stdout.toString().trim());

let seen = "";
const o = Bun.spawn({ cmd: [bun, "-e", "process.exit(0)"], onExit(proc, exitCode, signalCode, error) { seen = [proc === o, exitCode, signalCode, error === undefined].join(" "); } });
await o.exited;
console.log("onExit", seen, typeof o.resourceUsage().maxRSS);

const v = Bun.spawnSync([bun, "--version"]);
console.log("version", v.stdout.toString().trim(), Bun.version);
