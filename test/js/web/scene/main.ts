// The page build's demo (doc/js/SPEC.md §10; doc/js/JS-SURVEY.md §11's first pitch): WA12's scene (wasm/demo/scene/main.go)
// in TypeScript and WGSL for the browser's own WebGPU. A lit cube turning about y (one render pass a frame, a depth buffer) and
// a compute pass over a field of 256 particles; the arrow keys change the spin; a fixed 60 Hz step.
//
// ?replay=wa12 replays WA12's headless run (test/wasm/js/scene): the canvas 800 by 600, frame k at k * 1000/60 ms of a virtual
// clock, ArrowRight pressed before frame 31 and released before frame 32 (input.txt), the keyboard ignored. The console then
// prints want.out's lines (`scene: ...`) and, as `frames: K write N [...]`, the first 16 float32s of each queue.writeBuffer of
// the frames expected/frames.edn states.
import { log } from "./log.ts";
import { cube, particles, perspective, rotY } from "./math.ts";

/** the steps a whole turn takes at speed 1 (the panel's slider edits it in the forms; WA12's is 120) */
export const STEPS_PER_TURN = 120;

/** the particles the compute pass moves, 64 a workgroup */
const PARTICLES = 256;

type Key = { type: "keydown" | "keyup"; code: string };

const replay: boolean = new URLSearchParams(location.search).get("replay") === "wa12";

/** WA12's input script, by frame */
const SCRIPT: ReadonlyMap<number, Key> = new Map([
  [31, { type: "keydown", code: "ArrowRight" }],
  [32, { type: "keyup", code: "ArrowRight" }],
]);

/** the frames expected/frames.edn states (0 is the setup) */
const STATED: ReadonlySet<number> = new Set([0, 1, 15, 30, 31, 45, 60, 90]);

let frame = 0;
let writes = 0;

/** a float32 as frames.edn writes it: at most 7 decimals, no trailing zeros, no negative zero */
function fmt(x: number): string {
  return String(Number(x.toFixed(7)) + 0);
}

/** queue.writeBuffer, stated on the console in the replay's stated frames */
function write(device: GPUDevice, buffer: GPUBuffer, offset: number, data: Float32Array): void {
  if (replay && STATED.has(frame)) {
    log(`frames: ${frame} write ${writes} [${Array.from(data.subarray(0, 16), fmt).join(" ")}]`);
  }
  writes++;
  device.queue.writeBuffer(buffer, offset, data);
}

async function wgsl(path: string): Promise<string> {
  const r = await fetch(new URL(path, import.meta.url));
  if (!r.ok) {
    throw new Error(`${path}: ${r.status} ${r.statusText}`);
  }
  return r.text();
}

async function main(): Promise<void> {
  log("scene: start");
  const canvas = document.getElementById("screen") as HTMLCanvasElement;
  if (replay) {
    canvas.width = 800;
    canvas.height = 600;
  } else {
    canvas.width = Math.trunc(canvas.clientWidth * devicePixelRatio);
    canvas.height = Math.trunc(canvas.clientHeight * devicePixelRatio);
  }
  const gpu: GPU | undefined = navigator.gpu;
  if (!gpu) {
    log("scene: this browser has no WebGPU");
    return;
  }
  const adapter = await gpu.requestAdapter();
  if (!adapter) {
    log("scene: no adapter");
    return;
  }
  const device = await adapter.requestDevice();
  device.lost.then((info: GPUDeviceLostInfo) => log(`scene: device lost: ${info.message}`));
  device.addEventListener("uncapturederror", (e: Event) => log(`scene: ${(e as GPUUncapturedErrorEvent).error.message}`));
  const context = canvas.getContext("webgpu") as GPUCanvasContext;
  const format = gpu.getPreferredCanvasFormat();
  context.configure({ device, format, alphaMode: "opaque" });

  const [shader, compute] = await Promise.all([wgsl("./shaders/cube.wgsl"), wgsl("./shaders/particles.wgsl")]);
  const module = device.createShaderModule({ code: shader });
  const cmodule = device.createShaderModule({ code: compute });
  const verts = cube();
  const uni = new Float32Array(32);
  const parts = particles(PARTICLES);
  const vbuf = device.createBuffer({ size: verts.byteLength, usage: GPUBufferUsage.VERTEX | GPUBufferUsage.COPY_DST });
  const ubuf = device.createBuffer({ size: uni.byteLength, usage: GPUBufferUsage.UNIFORM | GPUBufferUsage.COPY_DST });
  const pbuf = device.createBuffer({ size: parts.byteLength, usage: GPUBufferUsage.STORAGE | GPUBufferUsage.COPY_DST });
  const depth = device.createTexture({
    size: [canvas.width, canvas.height],
    format: "depth24plus",
    usage: GPUTextureUsage.RENDER_ATTACHMENT,
  });
  const pipeline = device.createRenderPipeline({
    layout: "auto",
    vertex: {
      module,
      entryPoint: "vs",
      buffers: [{
        arrayStride: 24,
        attributes: [
          { shaderLocation: 0, offset: 0, format: "float32x3" },
          { shaderLocation: 1, offset: 12, format: "float32x3" },
        ],
      }],
    },
    fragment: { module, entryPoint: "fs", targets: [{ format }] },
    primitive: { topology: "triangle-list", cullMode: "back" },
    depthStencil: { format: "depth24plus", depthWriteEnabled: true, depthCompare: "less" },
  });
  const cpipeline = device.createComputePipeline({ layout: "auto", compute: { module: cmodule, entryPoint: "step" } });
  const bind = device.createBindGroup({
    layout: pipeline.getBindGroupLayout(0),
    entries: [{ binding: 0, resource: { buffer: ubuf } }],
  });
  const cbind = device.createBindGroup({
    layout: cpipeline.getBindGroupLayout(0),
    entries: [{ binding: 0, resource: { buffer: pbuf } }],
  });

  const model = uni.subarray(16);
  uni.set(perspective(Math.PI / 3, canvas.width / canvas.height, 0.1, 100));
  rotY(model, 0);
  write(device, vbuf, 0, verts);
  write(device, ubuf, 0, uni);
  write(device, pbuf, 0, parts);

  const keys: Key[] = [];
  if (!replay) {
    addEventListener("keydown", (e: KeyboardEvent) => {
      if (!e.repeat) {
        keys.push({ type: "keydown", code: e.code });
      }
    });
  }
  let speed = 1;
  let steps = 0;
  let angle = 0;
  const tick = (now: number): void => {
    frame++;
    writes = 0;
    const t = replay ? frame * 1000 / 60 : now;
    const scripted = replay ? SCRIPT.get(frame) : undefined;
    if (scripted) {
      keys.push(scripted);
    }
    for (const k of keys.splice(0)) {
      if (k.type === "keydown") {
        if (k.code === "ArrowRight") {
          speed++;
        } else if (k.code === "ArrowLeft") {
          speed--;
        }
      }
    }
    // the fixed step: every 1/60 s due by t, each turning the cube by speed * 2π / STEPS_PER_TURN
    for (const due = Math.floor(t * 60 / 1000 + 1e-9); steps < due; steps++) {
      angle += speed * 2 * Math.PI / STEPS_PER_TURN;
      if ((steps + 1) % 60 === 0) {
        log(`scene: step ${steps + 1} angle ${angle.toFixed(4)}`);
      }
    }
    rotY(model, angle);
    const encoder = device.createCommandEncoder();
    write(device, ubuf, 64, model);
    const cpass = encoder.beginComputePass();
    cpass.setPipeline(cpipeline);
    cpass.setBindGroup(0, cbind);
    cpass.dispatchWorkgroups(PARTICLES / 64, 1, 1);
    cpass.end();
    const pass = encoder.beginRenderPass({
      colorAttachments: [{
        view: context.getCurrentTexture().createView(),
        loadOp: "clear",
        storeOp: "store",
        clearValue: { r: 0.05, g: 0.05, b: 0.1, a: 1 },
      }],
      depthStencilAttachment: { view: depth.createView(), depthLoadOp: "clear", depthStoreOp: "store", depthClearValue: 1 },
    });
    pass.setPipeline(pipeline);
    pass.setBindGroup(0, bind);
    pass.setVertexBuffer(0, vbuf);
    pass.draw(verts.length / 6, 1, 0, 0);
    pass.end();
    device.queue.submit([encoder.finish()]);
    requestAnimationFrame(tick);
  };
  requestAnimationFrame(tick);
  log("scene: running");
}

main().catch((e: unknown) => log(`scene: ${e instanceof Error ? e.message : String(e)}`));
