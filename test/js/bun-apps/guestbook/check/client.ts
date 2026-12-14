// The guestbook's check client (doc/js/SPEC.md §17.2's JS11.3; bin/lib/jsi/program-bun.bash): run on the Bun driver
// (`bun run`) against the guestbook's executable on the loopback, a line a fact, judged by bin/jsi program --check against
// want-PHASE.out. JS3's page build is mounted at /scene (its expected.sha256).
//
//   client.ts first URL      the page's files fetched and their digests compared with expected.sha256, the panel's page,
//                            entries posted and read, an external fetch made by the app, a missing file, the server stopped
//   client.ts second URL     after the restart on the same database: the entries kept, one more posted, the server stopped
//   client.ts external URL   the app's external fetch alone (a control: judged as if the network were open), then stopped
import { readFileSync } from "node:fs";
import { createHash } from "node:crypto";

type Row = { id: number; name: string; message: string; at: string };
const [phase, base] = process.argv.slice(2);
const at = (p: string) => new URL(p, base);
const iso = /^\d{4}-\d\d-\d\dT\d\d:\d\d:\d\d\.\d{3}Z$/;

async function entries(note = ""): Promise<void> {
  const rows: Row[] = await (await fetch(at("/api/entries"))).json();
  console.log("entries:", rows.length + note);
  for (const r of rows) console.log(`  ${r.id} ${r.name}: ${r.message}` + (iso.test(r.at) ? "" : " (bad time " + r.at + ")"));
}

async function post(name: string, message: string): Promise<void> {
  const r = await fetch(at("/api/entries"), {
    method: "POST",
    headers: { "Content-Type": "application/json" },
    body: JSON.stringify({ name, message }),
  });
  const j = await r.json();
  console.log("post:", r.status, j.error ?? `${j.id} ${j.name}: ${j.message}`);
}

async function external(): Promise<void> {
  const x = await (await fetch(at("/api/external?url=" + encodeURIComponent("http://192.0.2.1:9/")))).json();
  console.log("external:", x.fetched ? "fetched, status " + x.status : `refused, ${x.error} ${x.code}`);
}

async function stop(): Promise<void> {
  const s = await fetch(at("/api/stop"), { method: "POST" });
  console.log("stop:", s.status);
}

async function page(): Promise<void> {
  const lines = readFileSync("/scene/expected.sha256", "utf8").split("\n").filter(l => l !== "");
  let same = 0;
  for (const l of lines) {
    const [want, file] = l.split(/ +/);
    const r = await fetch(at("/" + file));
    const got = createHash("sha256").update(new Uint8Array(await r.arrayBuffer())).digest("hex");
    if (r.status === 200 && got === want) same++;
    else console.log("page: differs:", file, r.status, got);
  }
  console.log(`page: ${same} of ${lines.length} files as expected.sha256 has them`);
  const index = createHash("sha256").update(new Uint8Array(await (await fetch(at("/"))).arrayBuffer())).digest("hex");
  console.log("page: / is index.html:", lines.some(l => l.startsWith(index + "  index.html")));
  const g = await fetch(at("/guestbook.html"));
  const text = await g.text();
  console.log("panel:", g.status, g.headers.get("content-type"), text.includes('fetch("api/entries"'));
}

if (phase === "first") {
  await page();
  await entries();
  await post("Ada", "Hello from the guestbook.");
  await post(" Grace ", "Two entries now.");
  await post("", "no name");
  await entries();
  await external();
  const m = await fetch(at("/no/such/file.js"));
  console.log("missing:", m.status);
  await stop();
} else if (phase === "second") {
  await entries(" after the restart");
  await post("Linus", "Signed after the restart.");
  await entries();
  await stop();
} else if (phase === "external") {
  await external();
  await stop();
} else {
  console.log("client: phase first, second or external");
  process.exit(2);
}
