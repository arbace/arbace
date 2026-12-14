// HTML's MessageEvent and BroadcastChannel within one process (one agent): a message posted on a channel is serialized
// once (structured clone), then for each other open channel of the same name, in creation order, a task is queued that
// deserializes it (each receiver its own copy) and fires a message event; a message that cannot be cloned throws
// DataCloneError at postMessage; a closed channel refuses postMessage with InvalidStateError and receives nothing.

class MessageEvent extends Event {
  #data: any;
  #origin: string;
  #lastEventId: string;
  #source: any;
  #ports: any[];
  constructor(type: any, init: any = undefined) {
    if (arguments.length === 0) throw new $TypeError("Failed to construct 'MessageEvent': 1 argument required, but only 0 present.");
    super(type, init);
    const i = init || {};
    this.#data = i.data === undefined ? null : i.data;
    this.#origin = i.origin === undefined ? "" : toUSVString(i.origin);
    this.#lastEventId = i.lastEventId === undefined ? "" : toDOMString(i.lastEventId);
    this.#source = i.source === undefined ? null : i.source;
    this.#ports = i.ports === undefined ? [] : [...i.ports];
    Object.freeze(this.#ports);
  }
  get data() {
    if (!(#data in this)) illegal("MessageEvent");
    return this.#data;
  }
  get origin() {
    if (!(#data in this)) illegal("MessageEvent");
    return this.#origin;
  }
  get lastEventId() {
    if (!(#data in this)) illegal("MessageEvent");
    return this.#lastEventId;
  }
  get source() {
    if (!(#data in this)) illegal("MessageEvent");
    return this.#source;
  }
  get ports() {
    if (!(#data in this)) illegal("MessageEvent");
    return this.#ports;
  }
}
idlEnumerable(MessageEvent);
setToStringTag(MessageEvent, "MessageEvent");

// the WebSocket's CloseEvent and HTML's ErrorEvent (the Bun host's alone, JS11.4 INSPECT)
class CloseEvent extends Event {
  #wasClean: boolean;
  #code: number;
  #reason: string;
  constructor(type: any, init: any = undefined) {
    if (arguments.length === 0) throw new $TypeError("Failed to construct 'CloseEvent': 1 argument required, but only 0 present.");
    super(type, init);
    const i = init || {};
    this.#wasClean = !!i.wasClean;
    this.#code = i.code === undefined ? 0 : Number(i.code) & 0xffff;
    this.#reason = i.reason === undefined ? "" : toUSVString(i.reason);
  }
  get wasClean() {
    if (!(#code in this)) illegal("CloseEvent");
    return this.#wasClean;
  }
  get code() {
    if (!(#code in this)) illegal("CloseEvent");
    return this.#code;
  }
  get reason() {
    if (!(#code in this)) illegal("CloseEvent");
    return this.#reason;
  }
}
class ErrorEvent extends Event {
  #message: string;
  #filename: string;
  #lineno: number;
  #colno: number;
  #error: any;
  constructor(type: any, init: any = undefined) {
    if (arguments.length === 0) throw new $TypeError("Failed to construct 'ErrorEvent': 1 argument required, but only 0 present.");
    super(type, init);
    const i = init || {};
    this.#message = i.message === undefined ? "" : toDOMString(i.message);
    this.#filename = i.filename === undefined ? "" : toUSVString(i.filename);
    this.#lineno = i.lineno === undefined ? 0 : Number(i.lineno) >>> 0;
    this.#colno = i.colno === undefined ? 0 : Number(i.colno) >>> 0;
    this.#error = i.error === undefined ? null : i.error;
  }
  get message() {
    if (!(#message in this)) illegal("ErrorEvent");
    return this.#message;
  }
  get filename() {
    if (!(#message in this)) illegal("ErrorEvent");
    return this.#filename;
  }
  get lineno() {
    if (!(#message in this)) illegal("ErrorEvent");
    return this.#lineno;
  }
  get colno() {
    if (!(#message in this)) illegal("ErrorEvent");
    return this.#colno;
  }
  get error() {
    if (!(#message in this)) illegal("ErrorEvent");
    return this.#error;
  }
}
for (const [C, n] of [[CloseEvent, "CloseEvent"], [ErrorEvent, "ErrorEvent"]] as [any, string][]) {
  idlEnumerable(C);
  setToStringTag(C, n);
}

// the channels of the process in creation order: {obj, name, closed}
const channels: any[] = [];
const channelSlot = new WeakMap<object, any>();

function channelOf(o: any): any {
  const c = channelSlot.get(o);
  if (!c) illegal("BroadcastChannel");
  return c;
}

class BroadcastChannel extends EventTarget {
  constructor(name: any) {
    if (arguments.length === 0) throw new $TypeError("Failed to construct 'BroadcastChannel': 1 argument required, but only 0 present.");
    super();
    const c = { obj: this, name: toDOMString(name), closed: false };
    channelSlot.set(this, c);
    channels.push(c);
  }
  get name() {
    return channelOf(this).name;
  }
  postMessage(message: any) {
    const c = channelOf(this);
    if (arguments.length === 0) throw new $TypeError("Failed to execute 'postMessage' on 'BroadcastChannel': 1 argument required, but only 0 present.");
    if (c.closed) throw domException("Failed to execute 'postMessage' on 'BroadcastChannel': Channel is closed", "InvalidStateError");
    const serialized = structuredCloneInternal(message);
    const origin = host.origin ? host.origin() : "";
    for (const d of channels) {
      if (d === c || d.closed || d.name !== c.name) continue;
      queueMacrotask(() => {
        if (d.closed) return;
        let data: any;
        try {
          data = structuredCloneInternal(serialized);
        } catch {
          fire(d.obj, "messageerror", { origin }, MessageEvent);
          return;
        }
        fire(d.obj, "message", { data, origin }, MessageEvent);
      });
    }
  }
  close() {
    const c = channelOf(this);
    if (c.closed) return;
    c.closed = true;
    const i = channels.indexOf(c);
    if (i >= 0) channels.splice(i, 1);
  }
  // Node's and Bun's: a channel keeps no event loop alive here (no I/O is ever outstanding), so ref and unref change nothing
  ref() {
    channelOf(this);
    return this;
  }
  unref() {
    channelOf(this);
    return this;
  }
}
defineHandler(BroadcastChannel, "message");
defineHandler(BroadcastChannel, "messageerror");
idlEnumerable(BroadcastChannel);
setToStringTag(BroadcastChannel, "BroadcastChannel");

// HTML's MessageChannel and MessagePort within one process: two entangled ports; a message posted on one is serialized
// with its transfer list (each ArrayBuffer in it detached, the message holding its transferred copy; JS11.4), and queued on
// the other port's message queue, which dispatches once the port is started (start(), or onmessage set); a closed port
// sends and receives nothing.
const portSlot = new WeakMap<object, any>();
let portToken = false;

function portOf(o: any): any {
  const p = portSlot.get(o);
  if (!p) illegal("MessagePort");
  return p;
}

// transferList: postMessage's second argument, a sequence or StructuredSerializeOptions' transfer
function transferList(t: any): any[] {
  if (t === undefined || t === null) return [];
  if (typeof t === "object" && !(Symbol.iterator in t)) t = t.transfer;
  if (t === undefined) return [];
  if (!isObject(t) || !(Symbol.iterator in t)) throw new $TypeError("Failed to execute 'postMessage' on 'MessagePort': The provided value cannot be converted to a sequence.");
  return [...t];
}

function portDeliver(p: any) {
  if (!p.started || p.closed) return;
  while (p.queue.length > 0) {
    const data = p.queue.shift();
    queueMacrotask(() => {
      if (!p.closed) fire(p.obj, "message", { data }, MessageEvent);
    });
  }
}

class MessagePort extends EventTarget {
  constructor() {
    if (!portToken) throw new $TypeError("Illegal constructor");
    super();
    portSlot.set(this, { obj: this, other: null, queue: [], started: false, closed: false });
  }
  postMessage(message: any, transfer: any = undefined) {
    const p = portOf(this);
    if (arguments.length === 0) throw new $TypeError("Failed to execute 'postMessage' on 'MessagePort': 1 argument required, but only 0 present.");
    const list = transferList(transfer);
    const memory = new Map<any, any>();
    for (const t of list) {
      if (!isArrayBuffer(t)) throw domException("Value at index 0 does not have a transferable type.", "DataCloneError");
      if (memory.has(t)) throw domException("ArrayBuffer at index 1 is a duplicate of an earlier ArrayBuffer.", "DataCloneError");
      if (isDetached(t)) throw domException("An ArrayBuffer is detached and could not be cloned.", "DataCloneError");
      memory.set(t, null);
    }
    for (const t of list) memory.set(t, $apply($abTransfer, t, []));
    const data = structuredCloneInternal(message, memory);
    const q = p.other;
    if (p.closed || !q || q.closed) return;
    q.queue.push(data);
    portDeliver(q);
  }
  start() {
    const p = portOf(this);
    if (p.started) return;
    p.started = true;
    portDeliver(p);
  }
  close() {
    const p = portOf(this);
    p.closed = true;
    if (p.other) p.other.other = null;
    p.other = null;
  }
  // Node's and Bun's: a port keeps no event loop alive here, so ref and unref change nothing
  ref() {
    portOf(this);
    return this;
  }
  unref() {
    portOf(this);
    return this;
  }
}
defineHandler(MessagePort, "message");
defineHandler(MessagePort, "messageerror");
{
  // setting onmessage starts the port (HTML's "message port's port message queue" is enabled by the setter)
  const d: any = Object.getOwnPropertyDescriptor(MessagePort.prototype, "onmessage");
  const set = d.set;
  d.set = function (this: any, v: any) {
    $apply(set, this, [v]);
    if (portSlot.has(this)) MessagePort.prototype.start.call(this);
  };
  $defineProperty(MessagePort.prototype, "onmessage", d);
}
idlEnumerable(MessagePort);
setToStringTag(MessagePort, "MessagePort");

class MessageChannel {
  #port1: any;
  #port2: any;
  constructor() {
    portToken = true;
    try {
      this.#port1 = new MessagePort();
      this.#port2 = new MessagePort();
    } finally {
      portToken = false;
    }
    const a = portSlot.get(this.#port1), b = portSlot.get(this.#port2);
    a.other = b;
    b.other = a;
  }
  get port1() {
    if (!(#port1 in this)) illegal("MessageChannel");
    return this.#port1;
  }
  get port2() {
    if (!(#port1 in this)) illegal("MessageChannel");
    return this.#port2;
  }
}
idlEnumerable(MessageChannel);
setToStringTag(MessageChannel, "MessageChannel");

exported("MessageEvent", MessageEvent);
if (host.bun) {
  exported("CloseEvent", CloseEvent);
  exported("ErrorEvent", ErrorEvent);
}
exported("BroadcastChannel", BroadcastChannel);
exported("MessagePort", MessagePort);
exported("MessageChannel", MessageChannel);
