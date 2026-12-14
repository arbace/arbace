// The child: its arguments, working directory, environment, the parent's mounts (a file read, a path outside refused) and a
// grandchild of its own.
import { readFileSync } from "node:fs";
const [, , ...args] = process.argv;
console.log("child args", JSON.stringify(args), "cwd", process.cwd(), "env", JSON.stringify(process.env));
console.log("child reads", readFileSync("/app/data.txt", "utf8").trim());
try { readFileSync("/etc/hostname", "utf8"); console.log("child read outside"); } catch (e) { console.log("child refused", e.code); }
const g = Bun.spawnSync([process.execPath, "-e", "console.log('grandchild', process.cwd())"], { cwd: "/app/sub" });
console.log("child's child", g.stdout.toString().trim(), g.exitCode);
if (args[0] === "throw") throw new TypeError("thrown by the child");
