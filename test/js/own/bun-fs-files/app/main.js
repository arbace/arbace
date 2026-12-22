// JS11.4 FILES (fs-stats-truncate.test.ts, fs-oom.test.ts, the Windows files of js/node/fs): bun:internal-for-testing's
// createStatsForIno gives a Stats whose ino is the unsigned 64-bit value as a double (no clamp to INT64_MAX) and a BigIntStats
// whose ino is the int64 with the same bits; translateUVErrorToE and translateNtStatusToE answer undefined off Windows; a whole
// read (readFileSync of a path, of a descriptor, Bun.file's) refuses what is past the allocation limit with ENOMEM from "read" (the
// path in the message for a path) and stops at the limit: an endless device (/dev/full reads zeros) ends in ENOMEM at jsi's one-block
// bound, the synthetic limit lowering it, Bun.file's not by the synthetic limit (arrayBuffer reads the whole file).
const fs = require("fs");
const { createStatsForIno, memfd_create, setSyntheticAllocationLimitForTesting, translateUVErrorToE, translateNtStatusToE } =
  require("bun:internal-for-testing");
const MiB = 1024 * 1024;
const code = f => {
  try {
    const v = f();
    return "ok " + v;
  } catch (e) {
    return (e.code ?? "") + " " + (e.errno ?? "") + " " + (e.syscall ?? "") + " " + e.message;
  }
};

const cases = [0n, 1n, (1n << 53n) - 1n, (1n << 63n) - 1n, 1n << 63n, 9225185599684229422n, (1n << 64n) - 1n];
console.log("number ino:", cases.map(i => createStatsForIno(i, false).ino === Number(i)).join(","));
console.log("bigint ino:", cases.map(i => createStatsForIno(i, true).ino === BigInt.asIntN(64, i)).join(","));
const s = createStatsForIno(1n << 63n, true);
console.log("kinds:", typeof createStatsForIno(1n, false).ino, typeof s.ino, typeof s.size, s instanceof fs.Stats, s.isFile());
console.log("windows hooks:", translateUVErrorToE(-4058), translateNtStatusToE(0xc0000121));

// a descriptor of 3 MiB, the limit 1 MiB: ENOMEM from read, no path; unset (the default), the whole file
const fd = memfd_create(3 * MiB);
fs.writeSync(fd, new Uint8Array(MiB).fill(7), 0, MiB, 2 * MiB);
console.log("memfd size:", fs.fstatSync(fd).size);
const before = setSyntheticAllocationLimitForTesting(1 * MiB);
console.log("fd, limit 1 MiB:", code(() => fs.readFileSync(fd)));
console.log("fd utf8:", code(() => fs.readFileSync(fd, "utf8")));
fs.closeSync(fd);
// the limit unset (the default): the whole file, from a fresh descriptor (the refused reads moved the first's position)
setSyntheticAllocationLimitForTesting(undefined);
const fd1 = memfd_create(3 * MiB);
console.log("fd, no limit:", code(() => fs.readFileSync(fd1).length));
fs.closeSync(fd1);

// a regular file: the size is known, so the refusal comes before any read; Bun.file's arrayBuffer is not bound by the synthetic limit
fs.writeFileSync("/tmp/three.bin", new Uint8Array(3 * MiB));
setSyntheticAllocationLimitForTesting(1 * MiB);
console.log("path, limit 1 MiB:", code(() => fs.readFileSync("/tmp/three.bin")));
console.log("path hex:", code(() => fs.readFileSync("/tmp/three.bin", "hex")));
Bun.file("/tmp/three.bin").arrayBuffer().then(async ab => {
  console.log("Bun.file arrayBuffer:", ab.byteLength);
  console.log("Bun.file text:", await Bun.file("/tmp/three.bin").text().then(() => "ok", e => e.code));
  // an endless device: ENOMEM at the limit, the path in the message
  console.log("/dev/full, limit 1 MiB:", code(() => fs.readFileSync("/dev/full")));
  console.log("/dev/full hex:", code(() => fs.readFileSync("/dev/full", "hex")));
  const dfd = fs.openSync("/dev/full", "r");
  console.log("/dev/full fd:", code(() => fs.readFileSync(dfd)));
  fs.closeSync(dfd);
  // no synthetic limit: the same end for a path, a descriptor and Bun.file's
  setSyntheticAllocationLimitForTesting(before);
  console.log("default, path:", code(() => fs.readFileSync("/dev/full")));
  const fd2 = fs.openSync("/dev/full", "r");
  console.log("default, fd:", code(() => fs.readFileSync(fd2)));
  fs.closeSync(fd2);
  console.log("default, Bun.file:", await Bun.file("/dev/full").text().then(() => "ok", e => e.code + " " + e.message));
  console.log("/dev/null:", code(() => fs.readFileSync("/dev/null").length));
  // queue 695: /dev/null and /dev/full are character devices to stat and fstat, with Linux's numbers (1,3 and 1,7), as /dev/zero is
  // (1,5); none is a terminal; the last, the simulated /dev/zero alone has no inode and the epoch's times (the host's has both)
  for (const p of ["/dev/null", "/dev/full", "/dev/zero"]) {
    const st = fs.statSync(p), fd = fs.openSync(p, "r"), fst = fs.fstatSync(fd), big = fs.statSync(p, { bigint: true });
    console.log("device " + p + ":", st.isCharacterDevice(), st.isFIFO(), (st.mode & 0o170000).toString(8), st.rdev >> 8, st.rdev & 255,
      fst.isCharacterDevice(), fst.rdev === st.rdev, big.isCharacterDevice(), big.rdev, require("node:tty").isatty(fd),
      st.ino === 0 && st.mtimeMs === 0);
    fs.closeSync(fd);
  }
  console.log("missing:", code(() => fs.readFileSync("/tmp/none")));
  await zero();
});

// /dev/zero (JSS104 (a)): the guest's own device, simulated: a character device of size 0 whose reads give zeros made by the
// driver (the host's device is never opened), whose writes are taken and dropped; every way to read it is bounded (a whole read
// ends in ENOMEM) or streams in chunks (a window, a stream cancelled, a child's stdin).
async function zero() {
  const zs = fs.statSync("/dev/zero");
  console.log("zero stat:", zs.isCharacterDevice(), zs.isFile(), zs.size, (zs.mode & 0o777).toString(8), fs.existsSync("/dev/zero"));
  console.log("zero dir:", fs.readdirSync("/").join(","), code(() => fs.readdirSync("/dev")), code(() => fs.accessSync("/dev/zero", fs.constants.X_OK)));
  const zfd = fs.openSync("/dev/zero", "r+");
  const zb = new Uint8Array(100).fill(9);
  console.log("zero read:", fs.readSync(zfd, zb, 0, 100, null), zb.every(b => b === 0), "write:", fs.writeSync(zfd, new Uint8Array(50)), "fstat:", fs.fstatSync(zfd).isCharacterDevice());
  console.log("zero ftruncate:", code(() => fs.ftruncateSync(zfd, 0)), "xcl:", code(() => fs.openSync("/dev/zero", "wx")));
  const open = fs.readdirSync("/proc/self/fd").length;
  fs.closeSync(zfd);
  console.log("zero fd closed:", fs.readdirSync("/proc/self/fd").length === open - 1);
  console.log("zero write:", code(() => fs.writeFileSync("/dev/zero", "abc")), await Bun.write("/dev/zero", "abcd"), code(() => fs.appendFileSync("/dev/zero", "x")));
  // whole reads: the synthetic limit lowers the bound, unset it is jsi's block bound; none reads more than the bound
  setSyntheticAllocationLimitForTesting(1 * MiB);
  console.log("whole:", code(() => fs.readFileSync("/dev/zero")));
  console.log("whole hex:", code(() => fs.readFileSync("/dev/zero", "hex")));
  console.log("promises:", await fs.promises.readFile("/dev/zero").then(() => "ok", e => e.code + " " + e.message));
  setSyntheticAllocationLimitForTesting(undefined);
  console.log("Bun.file arrayBuffer:", await Bun.file("/dev/zero").arrayBuffer().then(() => "ok", e => e.code + " " + e.message));
  console.log("Bun.write from it:", await Bun.write("/tmp/z.bin", Bun.file("/dev/zero")).then(() => "ok", e => e.code + " " + e.message));
  // partial: a window reads its bytes alone
  const win = await Bun.file("/dev/zero").slice(100, 70100).arrayBuffer();
  console.log("window:", win.byteLength, new Uint8Array(win).every(b => b === 0));
  const chunks = [];
  for await (const c of fs.createReadStream("/dev/zero", { start: 10, end: 99 })) chunks.push(c.length);
  console.log("createReadStream window:", chunks.join(","));
  // streams: a chunk a pull, cancelled after three; no descriptor left open
  const fdsBefore = fs.readdirSync("/proc/self/fd").length;
  const reader = Bun.file("/dev/zero").stream().getReader();
  let n = 0;
  for (let i = 0; i < 3; i++) n += (await reader.read()).value.length;
  console.log("stream chunks:", n, "open:", fs.readdirSync("/proc/self/fd").length - fdsBefore);
  await reader.cancel();
  console.log("stream cancelled, open:", fs.readdirSync("/proc/self/fd").length - fdsBefore);
  const rs = fs.createReadStream("/dev/zero");
  let got = 0;
  for await (const c of rs) {
    got += c.length;
    if (got >= 3 * 65536) break;
  }
  console.log("createReadStream stopped:", got, rs.destroyed);
  // a child's standard input: zeros until the child has what it wants
  const child = Bun.spawn({
    cmd: [process.execPath, "-e", "let n = 0, z = true; process.stdin.on('data', c => { n += c.length; for (const b of c) if (b) z = false; if (n >= 200000) { console.log('child read', n >= 200000, z); process.exit(0); } });"],
    stdin: Bun.file("/dev/zero"), stdout: "pipe", stderr: "pipe",
  });
  console.log("child:", (await new Response(child.stdout).text()).trim(), await child.exited);
}
