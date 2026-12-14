// node:fs's behaviours of JS11.4 (nodefs-url), each against what Node's fs documentation and Linux state: the path limits
// (ENAMETOOLONG before any lookup: a path of 4096 bytes or more, a name of more than 255), the mode bits of mkdir, the Stats
// constructor, the Dir class, fs.cp's error codes and symlinks, symlink and readlink, statfs, process.chdir (a directory of a
// mount only: the sandbox refuses the rest) and the numeric open flags.
import fs from "node:fs";
import path from "node:path";

const code = (f: () => unknown) => {
  try {
    f();
    return "no error";
  } catch (e: any) {
    return String(e.code);
  }
};

const root = fs.mkdtempSync("/tmp/nodefs-");

// path limits
const longName = "a".repeat(256);
const longPath = "/tmp/" + "d/".repeat(2100) + "f";
console.log("name over 255:", code(() => fs.readFileSync(path.join(root, longName))));
console.log("path over 4095:", code(() => fs.statSync(longPath)));
console.log("path over 4095, mkdir:", code(() => fs.mkdirSync(longPath, { recursive: true })));
console.log("name of 255:", code(() => fs.readFileSync(path.join(root, "a".repeat(255)))));

// mode bits
const m = path.join(root, "sticky");
fs.mkdirSync(m, { mode: 0o1777 });
console.log("sticky bit kept:", ((fs.statSync(m).mode & 0o7777) & 0o1000) !== 0);

// Stats
console.log("Stats without new:", (fs.Stats as any)(0, 0o100644, 1, 0, 0, 0, 4096, 0, 0, 0, 0, 0).isFile());
console.log("statfs:", typeof fs.statfsSync(root).bsize, fs.statfsSync(root).bsize > 0);

// Dir
fs.writeFileSync(path.join(root, "b.txt"), "b");
fs.writeFileSync(path.join(root, "a.txt"), "a");
const dir = fs.opendirSync(root);
const names: string[] = [];
let e;
while ((e = dir.readSync())) names.push(e.name);
dir.closeSync();
console.log("dir:", names.filter((n) => n.endsWith(".txt")).sort().join(","));
console.log("dir closed twice:", code(() => dir.closeSync()));

// symlink and readlink
fs.symlinkSync("a.txt", path.join(root, "rel-link"));
console.log("readlink relative:", fs.readlinkSync(path.join(root, "rel-link")));
fs.symlinkSync(path.join(root, "b.txt"), path.join(root, "abs-link"));
console.log("readlink absolute:", fs.readlinkSync(path.join(root, "abs-link")) === path.join(root, "b.txt"));
// a link whose absolute target is outside every mount is allowed and reads as dangling (the sandbox is absent there)
const outLink = path.join(root, "out-link");
fs.symlinkSync("/etc/passwd", outLink);
console.log("outside link: readlink", fs.readlinkSync(outLink), "lstat", fs.lstatSync(outLink).isSymbolicLink(), "stat", code(() => fs.statSync(outLink)), "exists", fs.existsSync(outLink));
console.log("outside link: write through it", code(() => fs.writeFileSync(outLink, "x")), "unlink", code(() => fs.unlinkSync(outLink)), fs.existsSync(outLink));
fs.symlinkSync("../..", path.join(root, "up-link"));
console.log("link out by a relative target: stat", code(() => fs.statSync(path.join(root, "up-link", "etc"))), "mkdir", code(() => fs.mkdirSync(path.join(root, "up-link", "a", "b"), { recursive: true })));
fs.rmSync(path.join(root, "up-link"));

// the sandbox is absent outside the mounts: ENOENT, never EACCES; the root and the parents of the mounts are virtual
// read-only directories listing the mount points
console.log("outside: stat", code(() => fs.statSync("/etc/hostname")), "readFile", code(() => fs.readFileSync("/etc/passwd")), "write", code(() => fs.writeFileSync("/etc/x", "y")), "mkdir", code(() => fs.mkdirSync("/newdir")), "mkdtemp", code(() => fs.mkdtempSync("/etc/t-")), "realpath", code(() => fs.realpathSync("/etc")), "readdir", code(() => fs.readdirSync("/etc")), "access", code(() => fs.accessSync("/etc")), "exists", fs.existsSync("/etc/passwd"));
console.log("outside is not EACCES:", code(() => fs.readFileSync("/etc/passwd")) !== "EACCES", code(() => fs.openSync("/etc/passwd", "w")) !== "EACCES", code(() => process.chdir("/etc")) !== "EACCES");
console.log("outside error message:", (() => { try { fs.readFileSync("/etc/passwd"); } catch (e: any) { return e.message; } })());
console.log("virtual root:", fs.readdirSync("/").join(","), fs.statSync("/").isDirectory(), fs.existsSync("/"), fs.realpathSync("/"), fs.readdirSync("/", { withFileTypes: true }).map(d => d.name + ":" + d.isDirectory()).join(","));
console.log("virtual root is read-only:", code(() => fs.accessSync("/", fs.constants.W_OK)), code(() => fs.mkdirSync("/")), code(() => fs.readFileSync("/")), code(() => fs.readlinkSync("/")));

// cp
fs.mkdirSync(path.join(root, "src/sub"), { recursive: true });
fs.writeFileSync(path.join(root, "src/sub/x"), "x");
fs.chmodSync(path.join(root, "src/sub/x"), 0o640);
fs.symlinkSync("sub/x", path.join(root, "src/ln"));
fs.cpSync(path.join(root, "src"), path.join(root, "dst"), { recursive: true });
console.log("cp copy:", fs.readFileSync(path.join(root, "dst/sub/x"), "utf8"), (fs.statSync(path.join(root, "dst/sub/x")).mode & 0o777).toString(8));
console.log("cp symlink kept:", fs.lstatSync(path.join(root, "dst/ln")).isSymbolicLink(), fs.readlinkSync(path.join(root, "dst/ln")) === path.join(root, "src/sub/x"));
console.log("cp into itself:", code(() => fs.cpSync(path.join(root, "src"), path.join(root, "src/sub/in"), { recursive: true })));
console.log("cp directory without recursive:", code(() => fs.cpSync(path.join(root, "src"), path.join(root, "dst2"))));

// numeric open flags
const f = path.join(root, "flags.txt");
fs.writeFileSync(f, "0123456789");
fs.writeFileSync(f, "ZZ", { flag: fs.constants.O_WRONLY });
console.log("O_WRONLY keeps the tail:", fs.readFileSync(f, "utf8"));
console.log("O_WRONLY on a missing file:", code(() => fs.writeFileSync(path.join(root, "none"), "x", { flag: fs.constants.O_WRONLY })));
console.log("O_CREAT|O_EXCL on an existing file:", code(() => fs.writeFileSync(f, "x", { flag: fs.constants.O_WRONLY | fs.constants.O_CREAT | fs.constants.O_EXCL })));

// the lowest free descriptor
const fd1 = fs.openSync(f, "r");
fs.closeSync(fd1);
const fd2 = fs.openSync(f, "r");
console.log("descriptor reused:", fd1 === fd2);
fs.closeSync(fd2);

// chdir
process.chdir("/tmp");
console.log("chdir:", process.cwd());
console.log("relative path after chdir:", fs.existsSync(path.relative("/tmp", root)));
console.log("chdir to a missing directory:", code(() => process.chdir(path.join(root, "missing"))));
console.log("chdir to a file:", code(() => process.chdir(f)));
console.log("chdir outside every mount:", code(() => process.chdir("/etc")));
console.log("chdir error:", (() => { try { process.chdir("/etc"); } catch (e: any) { return e.message; } })());
console.log("cwd after the refusals:", process.cwd());
process.chdir("/");
console.log("chdir to the virtual root:", process.cwd(), fs.readdirSync(".").join(","), fs.statSync("app").isDirectory());
process.chdir("/app");
console.log("back:", process.cwd());

// readv, writev and mkdtemp
{
  const vf = path.join(root, "v.bin");
  const wfd = fs.openSync(vf, "w");
  fs.writeSync(wfd, "AAAAAAAAAA");
  console.log("writevSync:", fs.writevSync(wfd, [Buffer.from("XY"), Buffer.from("Z")]));
  for (const pos of [NaN, Infinity, 1.5, 5n, "3", null, undefined, {}]) fs.writevSync(wfd, [Buffer.from("q")], pos as any);
  fs.writevSync(wfd, [Buffer.from("__")], 2);
  fs.closeSync(wfd);
  console.log("file after writev:", fs.readFileSync(vf, "latin1"));
  const rfd = fs.openSync(vf, "r");
  fs.readSync(rfd, Buffer.alloc(3), 0, 3, null);
  const a = Buffer.alloc(2), b = Buffer.alloc(2);
  console.log("readvSync from the offset:", fs.readvSync(rfd, [a, b]), a.toString(), b.toString());
  console.log("readvSync at a position:", fs.readvSync(rfd, [a], 1.5), a.toString(), fs.readvSync(rfd, [a, b], 0), a.toString(), b.toString());
  fs.closeSync(rfd);
  const many = Array.from({ length: 2000 }, () => Buffer.alloc(1));
  const wf2 = fs.openSync(vf, "w");
  console.log("writev of 2000 buffers:", fs.writevSync(wf2, many.map(() => Buffer.from("z"))));
  fs.closeSync(wf2);
  const rf2 = fs.openSync(vf, "r");
  console.log("readv stops at IOV_MAX:", fs.readvSync(rf2, many));
  fs.closeSync(rf2);
  console.log("readv with a non-array:", code(() => fs.readvSync(0, "x" as any)));
  await new Promise<void>(res => fs.writev(fs.openSync(vf, "r+"), [Buffer.from("cb")], (e, n) => (console.log("fs.writev callback:", e, n), res())));
  const fh = await fs.promises.open(vf, "r+");
  console.log("FileHandle.writev:", (await fh.writev([Buffer.from("1"), Buffer.from("2")], 0)).bytesWritten, (await fh.readv([Buffer.alloc(3)], 0)).bytesRead);
  await fh.close();
  const t1 = fs.mkdtempSync(path.join(root, "tmp-"));
  console.log("mkdtemp: six characters", path.basename(t1).length === 10, "mode", (fs.statSync(t1).mode & 0o777).toString(8));
  console.log("mkdtemp encodings:", Buffer.isBuffer(fs.mkdtempSync(path.join(root, "b-"), "buffer")), code(() => fs.mkdtempSync(path.join(root, "b-"), "nonsense" as any)), code(() => fs.mkdtempSync("")));
  console.log("encoding checked before the path:", code(() => fs.readlinkSync(root, "nonsense" as any)), code(() => fs.realpathSync(root, "nonsense" as any)));
}

// a link of one mount that resolves into another is a link inside the mounts: read through it, realpath names the target's guest
// path, a write through it to a read-only mount is EROFS
fs.symlinkSync(path.join("/app", "main.ts"), path.join(root, "to-app"));
console.log("link into another mount:", fs.readFileSync(path.join(root, "to-app"), "utf8").length > 0, fs.realpathSync(path.join(root, "to-app")), code(() => fs.writeFileSync(path.join(root, "to-app"), "x")));

// readFileSync's flag: a write-only one cannot read, a read-write one creates the file
console.log("readFileSync flags:", code(() => fs.readFileSync(path.join(root, "rf-a"), { flag: "a" })), fs.existsSync(path.join(root, "rf-a")), JSON.stringify(fs.readFileSync(path.join(root, "rf-ap"), { flag: "a+", encoding: "utf8" })), fs.existsSync(path.join(root, "rf-ap")), code(() => fs.readFileSync(path.join(root, "rf-missing"), { flag: "r+" })));

// link, a read of no bytes, fstat's descriptor range
fs.writeFileSync(path.join(root, "l1"), "linked");
fs.linkSync(path.join(root, "l1"), path.join(root, "l2"));
console.log("link:", fs.readFileSync(path.join(root, "l2"), "utf8"), fs.statSync(path.join(root, "l1")).nlink, code(() => fs.linkSync(path.join(root, "nope"), path.join(root, "l3"))), code(() => fs.linkSync(path.join(root, "l1"), "/etc/l4")));
console.log("readSync of no bytes from a bad descriptor:", fs.readSync(2147483640, Buffer.alloc(0)), code(() => fs.fstatSync(2147483648)), code(() => fs.fstatSync(-1)), fs.fstatSync(1.0).isFile !== undefined);
console.log("stdio descriptors:", fs.fstatSync(0).size >= 0, code(() => fs.closeSync(2)), code(() => fs.closeSync(2)));

fs.rmSync(root, { recursive: true, force: true });
