// Bun.stdout and Bun.stderr as files Bun.write and a writer write to (JS10.5)
console.log(Bun.stdout instanceof Blob, Bun.stdout.name, Bun.stderr.name);
console.log("wrote", await Bun.write(Bun.stdout, "to standard output\n"));
await Bun.write(Bun.stdout, new TextEncoder().encode("bytes to standard output\n"));
await Bun.write(Bun.stderr, "to standard error\n");
const w = Bun.stdout.writer();
w.write("a writer's ");
w.write("lines\n");
w.end();
console.log("last");
