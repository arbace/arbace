// The questions Bun's test/harness.ts asks at its top level, asked here in Arbace's own words (JS10.3): the run is linux on
// musl, a release build (not debug, not canary, not ASAN), not CI, not root. The control _control/harness-not-linux runs it
// with --platform darwin: it must fail.
const linux: boolean = process.platform === "linux";
const musl: boolean = linux && !(process.report.getReport() as any).header.glibcVersionRuntime;
const { isASANEnabled, crash_handler } = require("bun:internal-for-testing");
const facts = {
  linux,
  musl,
  arm64OrX64: ["arm64", "x64"].includes(process.arch),
  debug: Bun.version.includes("debug"),
  canary: crash_handler.getFeatureData().is_canary,
  asan: isASANEnabled(),
  ci: process.env.CI !== undefined,
  root: process.getuid?.() === 0,
  buildkite: process.env.BUILDKITE === "true",
  childProcessPrototype: typeof require("child_process").ChildProcess.prototype,
  rssIsANumber: typeof process.memoryUsage.rss() === "number",
};
console.log(facts);
const bunEnv = { ...process.env, NO_COLOR: "1", TZ: "Etc/UTC" };
for (const k in process.env) if (!(k in bunEnv)) delete process.env[k];
for (const k in bunEnv) process.env[k] = bunEnv[k] + "";
console.log("env", process.env, "Bun.$", typeof (Bun as any).$);
Object.defineProperty(globalThis, "gc", { value: (force = true) => Bun.gc(force), writable: true, configurable: true });
console.log("gc", typeof (globalThis as any).gc());
