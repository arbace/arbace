// Temporal.Now on the page world's clock (doc/js/SPEC.md §16, "As built: Temporal.Now on the page clock"): Date.now and
// Temporal.Now read one clock, the page's. Frame 0 (the setup) and each animation frame k read Temporal.Now.instant(),
// Temporal.Now.zonedDateTimeISO("UTC"), Temporal.Now.plainDateTimeISO() and then Date.now(), and write six float32s:
//   [k, Date.now's ms, the instant's ms, the zoned date-time's ms, the plain date-time's ms (each since the page's epoch,
//    2026-01-01T00:00:00Z), the instant's tenths of a millisecond past its whole milliseconds],
// which expected/frames.edn states from the clock's arithmetic. The console counts the frames whose four readings agree.
const EPOCH_MS = Date.UTC(2026, 0, 1);
const FRAMES = 30;

const out = document.getElementById("console") as HTMLPreElement;
const log = (s: string): void => {
  out.textContent += s + "\n";
  console.log(s);
};

/** the readings of one frame: Temporal.Now's three, then Date.now */
function read(k: number): number[] {
  const instant = Temporal.Now.instant();
  const zoned = Temporal.Now.zonedDateTimeISO("UTC");
  const plain = Temporal.Now.plainDateTimeISO();
  const date = Date.now() - EPOCH_MS;
  const since = plain.since(Temporal.PlainDateTime.from("2026-01-01T00:00"), { largestUnit: "milliseconds" });
  const tenths = Number(instant.epochNanoseconds % 1000000n / 100000n);
  return [k, date, instant.epochMilliseconds - EPOCH_MS, zoned.epochMilliseconds - EPOCH_MS, since.milliseconds, tenths];
}

async function main(): Promise<void> {
  const adapter = await navigator.gpu.requestAdapter();
  const device = await adapter!.requestDevice();
  const buf = device.createBuffer({ size: 24, usage: GPUBufferUsage.UNIFORM | GPUBufferUsage.COPY_DST });
  let agree = 0;
  let k = 0;
  const frame = (): void => {
    const r = read(k);
    if (r[1] === r[2] && r[2] === r[3] && r[3] === r[4]) agree++;
    device.queue.writeBuffer(buf, 0, new Float32Array(r));
    if (k === FRAMES) {
      log(`clock: ${agree} of ${FRAMES + 1} frames, Date.now and Temporal.Now on one clock`);
      return;
    }
    k++;
    requestAnimationFrame(frame);
  };
  log("clock: start");
  frame();
}

main().catch((e: unknown) => log(`clock: ${e instanceof Error ? e.message : String(e)}`));
