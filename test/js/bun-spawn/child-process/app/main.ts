// JS10.9: node:child_process over the child bun (Arbace's Bun driver, process.execPath): spawn's events and streams,
// spawnSync, exec and execSync (the command split into words, no shell), execFile and execFileSync, a failing child's error,
// the refusals (another executable: ENOENT; fork; a shell).
import { spawn, spawnSync, exec, execSync, execFile, execFileSync, fork, ChildProcess } from "node:child_process";
import { promisify } from "node:util";
const bun = process.execPath;

const events: string[] = [];
const cp = spawn(bun, ["-e", "console.log('hello'); console.error('warn'); process.exit(2)"]);
let out = "", err = "";
cp.stdout.setEncoding("utf8");
cp.stdout.on("data", (d: string) => { out += d; });
cp.stderr.on("data", (d: Buffer) => { err += d.toString(); });
cp.on("spawn", () => events.push("spawn"));
cp.on("exit", (code, sig) => events.push("exit " + code + " " + sig));
await new Promise(r => cp.on("close", (code, sig) => { events.push("close " + code + " " + sig); r(undefined); }));
console.log("spawn", cp instanceof ChildProcess, typeof cp.pid, events.join(", "), JSON.stringify(out), JSON.stringify(err), cp.exitCode);

const s = spawnSync(bun, ["-e", "console.log(process.argv.at(-1))", "arg"], { encoding: "utf8" });
console.log("spawnSync", s.status, s.signal, JSON.stringify(s.stdout), JSON.stringify(s.stderr), s.error);
const i = spawnSync(bun, ["-e", "console.log((await Bun.stdin.text()).toUpperCase())"], { input: "piped in" });
console.log("spawnSync input", i.stdout.toString().trim());

console.log("execSync", JSON.stringify(execSync(`${bun} -e "console.log('it' + 's ok')"`).toString()));
console.log("execFileSync", execFileSync(bun, ["-e", "console.log(6 * 7)"], { encoding: "utf8" }).trim());
try { execFileSync(bun, ["-e", "console.error('bad'); process.exit(4)"], { stdio: "pipe" }); } catch (e: any) {
  console.log("execFileSync failure", e.status, JSON.stringify(e.message), e.stderr.toString().trim());
}

await new Promise<void>(r => exec(`bun -e "console.log(1 + 1)"`, (e, stdout, stderr) => { console.log("exec", e, JSON.stringify(stdout), JSON.stringify(stderr)); r(); }));
await new Promise<void>(r => execFile(bun, ["-e", "process.exit(9)"], (e: any) => { console.log("execFile failure", e.code, e.killed, e.signal); r(); }));
const { stdout } = await promisify(execFile)(bun, ["-e", "console.log('promisified')"]);
console.log("promisify(execFile)", JSON.stringify(stdout));

const ls = spawn("ls", ["/"]);
await new Promise<void>(r => ls.on("error", (e: any) => { console.log("spawn ls", e.code, e.syscall, e.path, JSON.stringify(e.spawnargs)); r(); }));
const shs = spawnSync("/bin/sh", ["-c", "echo no"]);
console.log("spawnSync /bin/sh", shs.status, shs.error && shs.error.code, shs.error && shs.error.message);
for (const [name, f] of [["execSync ls", () => execSync("ls -l")], ["execSync pipe", () => execSync(`${bun} -e 1 | cat`)],
  ["fork", () => fork("child.js")], ["shell", () => spawnSync(bun, ["-e", "1"], { shell: true })]] as const) {
  try { f(); console.log(name, "did not refuse"); } catch (e: any) { console.log(name, e.code, e.message); }
}
