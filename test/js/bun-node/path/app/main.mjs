// node:path (doc/js/SPEC.md §17.2's JS10.4): POSIX and Windows paths, as Node's documentation states them.
import path from "node:path";
const { posix, win32 } = path;
const p = (...xs) => console.log(xs.map((x) => (typeof x === "string" ? x : JSON.stringify(x))).join(" | "));
p(path === posix, path.sep, path.delimiter, posix.win32 === win32);
p(path.join("/a/b", "../c", "./d/"), path.join("a", "", "b//c"), path.join(""), path.join("..", "x"));
p(path.normalize("/a//b/../c/."), path.normalize("./a/../../b"), path.normalize(""), path.normalize("a/"));
p(path.resolve("/x", "y", "../z"), path.resolve("rel"), path.resolve("/a/", "/b/"));
p(path.relative("/a/b/c", "/a/d"), path.relative("/a", "/a"), path.relative("/a", "/a/b/c"));
p(path.dirname("/a/b/"), path.dirname("a"), path.basename("/a/b.txt", ".txt"), path.basename("/a/b/"), path.extname("x.tar.gz"), path.extname(".bashrc"), path.extname("a."));
p(path.parse("/home/u/file.txt"), path.format({ dir: "/d", name: "n", ext: "e" }), path.isAbsolute("a/b"), path.isAbsolute("/a"));
p(win32.join("C:\\a", "..\\b", "c"), win32.resolve("C:\\x", "y"), win32.normalize("C:/a//b\\..\\c"), win32.isAbsolute("C:\\"), win32.isAbsolute("C:"));
p(win32.parse("C:\\dir\\f.ext"), win32.relative("C:\\a\\b", "C:\\a\\c"), win32.toNamespacedPath("C:\\a"), win32.basename("C:\\a\\b.js", ".js"));
p(path.matchesGlob("/a/b/c.js", "/a/**/*.js"), path.matchesGlob("x.ts", "*.js"));
try { path.join(1) } catch (e) { p(e.name, e.code, e.message) }
