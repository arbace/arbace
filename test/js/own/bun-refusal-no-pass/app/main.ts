// JS11.4: the layer's refusal of an API it does not provide (ERR_BUILTIN_NOT_PROVIDED, here the parked Bun.password) is not the error
// a test waits for: a bare toThrow(), a toThrow(Error), a rejects.toThrow() and a test.failing that meet it fail with it, where they
// passed without the API being there (password.test.ts's "invalid algorithm throws"); a test that asks for the refusal passes.
const run = Bun.spawnSync([process.execPath, "test", "./refused.test.ts"], { cwd: "/app" });
for (const line of run.stderr.toString().split("\n")) if (/^\((pass|fail)\)|^error:/.test(line)) console.log(line.replace(/ \[[\d.]+m?s\]$/, ""));
console.log("exit", run.exitCode);
