// The page world's second demo (doc/js/SPEC.md §16.2, JS7.2): a textured quad, Arbace's own. Its textures are a PNG and a
// JPEG fetched beside the page and decoded by createImageBitmap, uploaded by copyExternalImageToTexture; its settings
// (settings.json, the zoom's step) are fetched from /data/, a directory the run mounts; its run count is kept in
// localStorage; a ResizeObserver sizes the canvas in device pixels; the pointer moves the quad, the wheel zooms it by the
// step, R resets both. Each frame writes the uniform [zoom, x, y, aspect] and draws the quad.

/** the page's console: each line into the <pre> and the browser's console */
const pre = document.getElementById("console") as HTMLPreElement | null;

function log(line: string): void {
  if (pre) {
    pre.textContent += line + "\n";
  }
  console.log(line);
}

type Settings = { zoomStep: number; title: string };

async function bitmap(path: string): Promise<ImageBitmap> {
  const r = await fetch(new URL(path, import.meta.url));
  return createImageBitmap(await r.blob());
}

async function main(): Promise<void> {
  const runs = Number(localStorage.getItem("quad.runs") ?? "0") + 1;
  localStorage.setItem("quad.runs", String(runs));
  log(`quad: run ${runs}`);

  const settings = (await (await fetch("/data/settings.json")).json()) as Settings;
  log(`quad: settings ${settings.title}, zoom step ${settings.zoomStep}`);
  const missing = await fetch(new URL("./textures/missing.png", import.meta.url));
  log(`quad: missing.png ${missing.status} ${missing.statusText}`);
  const raw = await (await fetch(new URL("./textures/checker.png", import.meta.url))).arrayBuffer();
  const sig = Array.from(new Uint8Array(raw, 0, 4), (b: number) => b.toString(16).padStart(2, "0")).join(" ");
  log(`quad: checker.png ${raw.byteLength} bytes, signature ${sig}`);
  const [checker, photo] = await Promise.all([bitmap("./textures/checker.png"), bitmap("./textures/photo.jpg")]);
  log(`quad: checker ${checker.width}x${checker.height}, photo ${photo.width}x${photo.height}`);

  const canvas = document.getElementById("screen") as HTMLCanvasElement;
  const adapter = await navigator.gpu.requestAdapter();
  if (!adapter) {
    log("quad: no adapter");
    return;
  }
  const device = await adapter.requestDevice();
  const context = canvas.getContext("webgpu") as GPUCanvasContext;
  const format = navigator.gpu.getPreferredCanvasFormat();
  context.configure({ device, format, alphaMode: "opaque" });

  const textures = [checker, photo].map((b: ImageBitmap) => {
    const texture = device.createTexture({
      size: [b.width, b.height],
      format: "rgba8unorm",
      usage: GPUTextureUsage.TEXTURE_BINDING | GPUTextureUsage.COPY_DST | GPUTextureUsage.RENDER_ATTACHMENT,
    });
    device.queue.copyExternalImageToTexture({ source: b }, { texture }, [b.width, b.height]);
    return texture;
  });
  const code = await (await fetch(new URL("./shaders/quad.wgsl", import.meta.url))).text();
  const module = device.createShaderModule({ code });
  const sampler = device.createSampler({ magFilter: "nearest", minFilter: "nearest" });
  const ubuf = device.createBuffer({ size: 16, usage: GPUBufferUsage.UNIFORM | GPUBufferUsage.COPY_DST });
  const pipeline = device.createRenderPipeline({
    layout: "auto",
    vertex: { module, entryPoint: "vs" },
    fragment: { module, entryPoint: "fs", targets: [{ format }] },
    primitive: { topology: "triangle-list" },
  });
  const bind = device.createBindGroup({
    layout: pipeline.getBindGroupLayout(0),
    entries: [
      { binding: 0, resource: { buffer: ubuf } },
      { binding: 1, resource: sampler },
      { binding: 2, resource: textures[0].createView() },
    ],
  });

  const u = new Float32Array(4);
  let zoom = 1;
  let x = 0;
  let y = 0;
  let aspect = canvas.width / canvas.height;
  new ResizeObserver((entries: ResizeObserverEntry[]) => {
    for (const e of entries) {
      const box = e.devicePixelContentBoxSize[0];
      canvas.width = Math.round(box.inlineSize);
      canvas.height = Math.round(box.blockSize);
      aspect = canvas.width / canvas.height;
      log(`quad: canvas ${canvas.width}x${canvas.height}`);
    }
  }).observe(canvas);
  canvas.addEventListener("pointermove", (e: PointerEvent) => {
    x = e.clientX / canvas.clientWidth * 2 - 1;
    y = 1 - e.clientY / canvas.clientHeight * 2;
  });
  canvas.addEventListener("wheel", (e: WheelEvent) => {
    zoom = e.deltaY > 0 ? zoom / settings.zoomStep : zoom * settings.zoomStep;
  });
  addEventListener("keydown", (e: KeyboardEvent) => {
    if (e.code === "KeyR") {
      zoom = 1;
      x = 0;
      y = 0;
      log("quad: reset");
    }
  });

  const tick = (): void => {
    u.set([zoom, x, y, aspect]);
    device.queue.writeBuffer(ubuf, 0, u);
    const encoder = device.createCommandEncoder();
    const pass = encoder.beginRenderPass({
      colorAttachments: [{
        view: context.getCurrentTexture().createView(),
        loadOp: "clear",
        storeOp: "store",
        clearValue: { r: 0, g: 0, b: 0, a: 1 },
      }],
    });
    pass.setPipeline(pipeline);
    pass.setBindGroup(0, bind);
    pass.draw(6);
    pass.end();
    device.queue.submit([encoder.finish()]);
    requestAnimationFrame(tick);
  };
  requestAnimationFrame(tick);
  log("quad: running");
}

main().catch((e: unknown) => log(`quad: ${e instanceof Error ? e.message : String(e)}`));
