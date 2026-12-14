// Bun.file and Bun.write over the mounts (JS10.5): a read-only /app, a writable /tmp
const notes = Bun.file("data/notes.txt");
console.log(notes instanceof Blob, notes.name, notes.type, notes.size, await notes.exists());
console.log(JSON.stringify(await notes.text()), (await notes.bytes()).length, (await notes.arrayBuffer()).byteLength);
console.log(await notes.slice(5, 8).text(), await notes.slice(-4).text(), notes.slice(0, 4).size);
console.log(JSON.stringify(await Bun.file("data/conf.json").json()), Bun.file("data/conf.json").type);
console.log(Bun.file("x.css").type, Bun.file("x.unknownext").type, Bun.file("x", { type: "text/markdown" }).type);
const missing = Bun.file("data/none.txt");
console.log(await missing.exists(), missing.size);
try { await missing.text(); } catch (e) { console.log("missing", e.code); }
console.log("written", await Bun.write("/tmp/out/a.txt", "alpha"), await Bun.write("/tmp/out/b.bin", new Uint8Array([1, 2, 3])));
console.log(await Bun.write("/tmp/out/c.txt", new Blob(["from ", "a blob"])), await Bun.write("/tmp/out/d.txt", new Response("from a response")));
console.log(await Bun.write(Bun.file("/tmp/out/e.txt"), notes), await Bun.file("/tmp/out/e.txt").text() === await notes.text());
for (const n of ["a.txt", "c.txt", "d.txt"]) console.log(n, await Bun.file("/tmp/out/" + n).text());
const reader = Bun.file("/tmp/out/c.txt").stream().getReader();
let got = "";
for (let r = await reader.read(); !r.done; r = await reader.read()) got += new TextDecoder().decode(r.value);
console.log("stream", got);
console.log("response", await new Response(Bun.file("/tmp/out/d.txt")).text());
const w = Bun.file("/tmp/out/w.txt").writer();
w.write("one ");
w.write(new TextEncoder().encode("two "));
w.flush();
w.write("three");
w.end();
console.log("writer", await Bun.file("/tmp/out/w.txt").text());
await Bun.file("/tmp/out/a.txt").delete();
console.log("deleted", await Bun.file("/tmp/out/a.txt").exists());
try { await Bun.write("/app/data/new.txt", "no"); console.log("read-only write allowed"); } catch (e) { console.log("read-only", e.code); }
try { await Bun.write("/elsewhere/x.txt", "no"); console.log("outside allowed"); } catch (e) { console.log("outside", e.code); }
