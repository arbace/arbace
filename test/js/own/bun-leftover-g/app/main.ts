// JS11.4 leftover slice G (doc/js/SPEC.md §17.2): Bun's own tests' leftovers, written from their behaviour.
// console.group: an Error printed by console.warn is a warning without a source excerpt ("warn: MESSAGE"), by console.error the
// excerpt then the message; the group's indentation goes before an Error's first line only (stderr, want.err).
console.group("group");
console.warn(new Error("warned"));
console.error(new Error("errored"));
class NamedError extends Error {
  constructor(m: string) {
    super(m);
    this.name = "NamedError";
  }
}
console.warn(new NamedError("warned named"));
console.groupEnd();

// Bun.inspect of a Response and a Blob: the size as Bun writes it (bytes under 512, else the 1000-based unit, one decimal near
// a whole number), a file's body as FileRef.
console.log(Bun.inspect(new Blob(["123"])), Bun.inspect(new Blob(["123".repeat(900)])), Bun.inspect(new Blob(["x".repeat(8026)])));
console.log(Bun.inspect(Bun.file("/app/main.ts")).split("\n")[0], Bun.inspect(Bun.file(5)));
console.log(Bun.inspect(new Response(Bun.file("/app/main.ts"))).replace(/^Response \([^)]*\)/, "Response (SIZE)").replace(/\("\/app\/main.ts"\)/, "(PATH)"));
console.log(Bun.inspect(new Response("hi")).split("\n")[0], Bun.inspect(new Response(null)).split("\n")[0]);

// a Listener's getsockname refuses a target that rejects writes: a frozen object keeps its keys, a WebAssembly GC object throws
// (JavaScriptCore's words)
// (module (type $s (struct (field (mut i32)))) (func (export "mk") (result (ref null $s)) struct.new_default $s))
const gcBytes = new Uint8Array([0, 0x61, 0x73, 0x6d, 1, 0, 0, 0, 1, 10, 2, 0x5f, 1, 0x7f, 1, 0x60, 0, 1, 0x63, 0, 3, 2, 1, 1, 7,
  6, 1, 2, 0x6d, 0x6b, 0, 0, 10, 7, 1, 5, 0, 0xfb, 1, 0, 0x0b]);
const struct = (new WebAssembly.Instance(new WebAssembly.Module(gcBytes)).exports as any).mk();
{
  using listener = Bun.listen({ hostname: "127.0.0.1", port: 0, socket: { data() {} } });
  const frozen = Object.freeze({});
  console.log("frozen", (listener as any).getsockname(frozen), Reflect.ownKeys(frozen).length);
  try {
    (listener as any).getsockname(struct);
    console.log("gc object: no throw");
  } catch (e: any) {
    console.log("gc object", e.name, e.message);
  }
}

// --fetch-preconnect=URL: the child connects to the URL before its script runs
{
  let connections = 0;
  const { promise, resolve } = Promise.withResolvers<void>();
  using listener = Bun.listen({
    hostname: "127.0.0.1",
    port: 0,
    socket: {
      open(socket) {
        connections++;
        socket.end();
        resolve();
      },
      data() {},
      close() {},
    },
  });
  const child = Bun.spawn({ cmd: [process.execPath, `--fetch-preconnect=http://127.0.0.1:${listener.port}`, "-e", "Bun.sleep(64)"], stdio: ["inherit", "inherit", "inherit"] });
  console.log("child exit", await child.exited);
  await Promise.race([promise, Bun.sleep(1000)]);
  console.log("preconnected", connections);
}

// AbortSignal.timeout: a signal something observes is held by its timer until it fires, one dropped without a listener is
// collectable (its timer cleared with it)
{
  const fired: string[] = [];
  (() => {
    AbortSignal.timeout(40).addEventListener("abort", () => fired.push("listener"));
    AbortSignal.any([AbortSignal.timeout(40)]).addEventListener("abort", () => fired.push("any"));
  })();
  Bun.gc(true);
  await new Promise(r => setTimeout(r, 120));
  console.log("fired", fired.sort().join());
  const kept = AbortSignal.timeout(20);
  Bun.gc(true);
  await new Promise(r => setTimeout(r, 80));
  console.log("kept", kept.aborted, kept.reason.name);
}
