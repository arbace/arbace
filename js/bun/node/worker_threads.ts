// node:worker_threads (doc/js/SPEC.md §17.2's JS10.13): Worker is parked (survey §10.2, §17.4's "What stays out": one agent a
// process), so the module answers as the main thread with no worker: isMainThread true, parentPort and workerData null,
// threadId 0, the environment data as a map, MessageChannel, MessagePort and BroadcastChannel the realm's; constructing a
// Worker and receiveMessageOnPort are refused naming the parking, so a file that imports the module loads and only the
// tests that start a worker fail (classed :parked). Arbace's own, from Node's documentation (worker_threads.md).
import { nodeError } from "arbace:layer/internal/errors";

function parked(what: string): any {
  return nodeError(Error, "ERR_BUILTIN_NOT_PROVIDED", "Arbace's Bun layer does not provide node:worker_threads's " + what + " (parked: survey §10.2, Worker)");
}

export class Worker {
  constructor(..._args: any[]) {
    throw parked("Worker");
  }
}

export const isMainThread = true;
export const isInternalThread = false;
export const parentPort = null;
export const workerData = null;
export const threadId = 0;
export const resourceLimits = {};
export const SHARE_ENV = Symbol.for("nodejs.worker_threads.SHARE_ENV");
const G: any = globalThis;
export const MessageChannel = G.MessageChannel;
export const MessagePort = G.MessagePort;
export const BroadcastChannel = G.BroadcastChannel;

const envData = new Map<any, any>();
export function getEnvironmentData(key: any): any {
  return envData.get(key);
}
export function setEnvironmentData(key: any, value: any): void {
  if (value === undefined) envData.delete(key);
  else envData.set(key, value);
}
export function markAsUntransferable(_o: any): void {}
export function isMarkedAsUntransferable(_o: any): boolean {
  return false;
}
export function markAsUncloneable(_o: any): void {}
export function moveMessagePortToContext(..._a: any[]): never {
  throw parked("moveMessagePortToContext");
}
export function receiveMessageOnPort(..._a: any[]): never {
  throw parked("receiveMessageOnPort");
}
export function postMessageToThread(..._a: any[]): never {
  throw parked("postMessageToThread");
}

const exportsObj: any = {
  Worker, isMainThread, isInternalThread, parentPort, workerData, threadId, resourceLimits, SHARE_ENV, MessageChannel,
  MessagePort, BroadcastChannel, getEnvironmentData, setEnvironmentData, markAsUntransferable, isMarkedAsUntransferable,
  markAsUncloneable, moveMessagePortToContext, receiveMessageOnPort, postMessageToThread,
};
export default exportsObj;
