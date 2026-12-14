// The guestbook's self test (doc/js/SPEC.md §17.2's JS11.3): the app run from its sources on the Bun driver (the row
// app/guestbook of test/js/bun-results.edn, `bin/jsi bun --check`), the API exercised over the loopback, then the server
// stopped through the check's route.
type Row = { id: number; name: string; message: string; at: string };

export async function selftest(base: string): Promise<void> {
  const at = (p: string) => new URL(p, base);
  const show = (rows: Row[]) => {
    console.log("entries:", rows.length);
    for (const r of rows) console.log(`  ${r.id} ${r.name}: ${r.message}` + (/^\d{4}-\d\d-\d\dT\d\d:\d\d:\d\d\.\d{3}Z$/.test(r.at) ? "" : " (bad time)"));
  };
  show(await (await fetch(at("/api/entries"))).json());
  for (const body of [{ name: "Ada", message: "Hello from the guestbook." }, { name: " Grace ", message: "Two entries now." }, { name: "", message: "x" }]) {
    const r = await fetch(at("/api/entries"), { method: "POST", headers: { "Content-Type": "application/json" }, body: JSON.stringify(body) });
    const j = await r.json();
    console.log("post:", r.status, j.error ?? `${j.id} ${j.name}: ${j.message}`);
  }
  show(await (await fetch(at("/api/entries"))).json());
  const x = await (await fetch(at("/api/external?url=" + encodeURIComponent("http://192.0.2.1:9/")))).json();
  console.log("external:", JSON.stringify(x));
  const m = await fetch(at("/no/such/file.js"));
  console.log("missing:", m.status, await m.text());
  const s = await fetch(at("/api/stop"), { method: "POST" });
  console.log("stop:", s.status, JSON.stringify(await s.json()));
}
