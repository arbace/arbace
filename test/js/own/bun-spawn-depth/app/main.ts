// JS11.4: a program whose child is the program itself ends: children start children eight deep, and the next spawn fails as it does
// where no process can be made (EAGAIN), by Bun.spawn and Bun.spawnSync alike. The program stops by itself at twelve, for the
// control that takes the bound away.
const depth = Number(process.argv[2] ?? 0);
const child = { cmd: [process.execPath, import.meta.path, String(depth + 1)] };
const refused = (how: string, f: () => unknown) => {
  try {
    f();
    console.log(how, "started");
  } catch (e: any) {
    console.log(how, e.name, e.code, e.errno, e.syscall, e.message);
  }
};
console.log("depth", depth);
if (depth < 12) {
  let r: any;
  try {
    r = Bun.spawnSync({ ...child, stderr: "inherit" });
  } catch {
    refused("spawnSync", () => Bun.spawnSync(child));
    refused("spawn", () => Bun.spawn(child));
  }
  if (r) process.stdout.write(r.stdout);
}
if (depth === 0) console.log("in the guest's environment:", "JSI_BUN_DEPTH" in process.env);
