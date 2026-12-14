// node:os (doc/js/SPEC.md §17.2's JS10.4): fixed answers, the same on every host; arch and platform process's (JS10.3).
import os from "node:os";
console.log(os.platform(), os.type(), os.arch() === process.arch, ["x86_64", "aarch64"].includes(os.machine()), os.endianness(), JSON.stringify(os.EOL), os.devNull);
console.log(os.hostname(), os.homedir(), os.tmpdir(), os.userInfo().username, os.cpus().length, os.availableParallelism());
console.log(os.totalmem(), os.freemem() <= os.totalmem(), os.uptime() > 0, os.loadavg().length, Object.keys(os.networkInterfaces()).join(","));
console.log(os.constants.signals.SIGINT, os.constants.signals.SIGKILL, os.constants.errno.ENOENT, os.constants.errno.EACCES, os.constants.priority.PRIORITY_HIGH);
os.setPriority(5); console.log(os.getPriority());
