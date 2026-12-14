// Web IDL's DOMException; the DOM standard's Event, CustomEvent, EventTarget (no tree: a target is its event's only
// path), AbortController and AbortSignal (abort, timeout, any).

const domErrorCodes: Record<string, number> = {
  IndexSizeError: 1, HierarchyRequestError: 3, WrongDocumentError: 4, InvalidCharacterError: 5, NoModificationAllowedError: 7,
  NotFoundError: 8, NotSupportedError: 9, InUseAttributeError: 10, InvalidStateError: 11, SyntaxError: 12,
  InvalidModificationError: 13, NamespaceError: 14, InvalidAccessError: 15, TypeMismatchError: 17, SecurityError: 18,
  NetworkError: 19, AbortError: 20, URLMismatchError: 21, QuotaExceededError: 22, TimeoutError: 23,
  InvalidNodeTypeError: 24, DataCloneError: 25,
};

class DOMException extends Error {
  #name: string;
  #message: string;
  constructor(message: any = "", options: any = "Error") {
    super();
    this.#message = toDOMString(message);
    if (isObject(options)) {
      const cause = options.cause;
      this.#name = "name" in options ? toDOMString(options.name) : "Error";
      if ("cause" in options) {
        $defineProperty(this, "cause", { value: cause, writable: true, configurable: true });
      }
    } else {
      this.#name = toDOMString(options);
    }
  }
  get name(): string {
    if (!(#name in this)) illegal("DOMException");
    return this.#name;
  }
  get message(): string {
    if (!(#name in this)) illegal("DOMException");
    return this.#message;
  }
  get code(): number {
    if (!(#name in this)) illegal("DOMException");
    return domErrorCodes[this.#name] || 0;
  }
  static isDOMException(v: any): boolean {
    return isObject(v) && #name in v;
  }
}
{
  const legacy: [string, number][] = [["INDEX_SIZE_ERR", 1], ["DOMSTRING_SIZE_ERR", 2], ["HIERARCHY_REQUEST_ERR", 3],
    ["WRONG_DOCUMENT_ERR", 4], ["INVALID_CHARACTER_ERR", 5], ["NO_DATA_ALLOWED_ERR", 6], ["NO_MODIFICATION_ALLOWED_ERR", 7],
    ["NOT_FOUND_ERR", 8], ["NOT_SUPPORTED_ERR", 9], ["INUSE_ATTRIBUTE_ERR", 10], ["INVALID_STATE_ERR", 11], ["SYNTAX_ERR", 12],
    ["INVALID_MODIFICATION_ERR", 13], ["NAMESPACE_ERR", 14], ["INVALID_ACCESS_ERR", 15], ["VALIDATION_ERR", 16],
    ["TYPE_MISMATCH_ERR", 17], ["SECURITY_ERR", 18], ["NETWORK_ERR", 19], ["ABORT_ERR", 20], ["URL_MISMATCH_ERR", 21],
    ["QUOTA_EXCEEDED_ERR", 22], ["TIMEOUT_ERR", 23], ["INVALID_NODE_TYPE_ERR", 24], ["DATA_CLONE_ERR", 25]];
  for (const [k, v] of legacy) {
    $defineProperty(DOMException, k, { value: v, enumerable: true });
    $defineProperty(DOMException.prototype, k, { value: v, enumerable: true });
  }
  const isDE = DOMException.isDOMException;
  delete (DOMException as any).isDOMException;
  (DOMException as any).$is = isDE;
  idlEnumerable(DOMException);
  setToStringTag(DOMException, "DOMException");
}
const isDOMException: (v: any) => boolean = (DOMException as any).$is;
delete (DOMException as any).$is;

function domException(message: string, name: string): DOMException {
  return new DOMException(message, name);
}

// Event's internal state, kept by the event (a WeakMap: subclasses and user objects alike)
const eventState = new WeakMap<object, any>();

function eventOf(e: any, what = "Event"): any {
  const s = eventState.get(e);
  if (!s) illegal(what);
  return s;
}

// an Event made without its init dictionary reads its members from this one (frozen, no prototype: every member undefined)
const noInit = Object.freeze(Object.create(null));

class Event {
  constructor(type: any, init: any = undefined) {
    if (arguments.length === 0) {
      throw new $TypeError("Failed to construct 'Event': 1 argument required, but only 0 present.");
    }
    if (init !== undefined && init !== null && !isObject(init)) {
      throw new $TypeError("Failed to construct 'Event': The provided value is not of type 'EventInit'.");
    }
    const i = init || noInit;
    eventState.set(this, {
      type: toDOMString(type), target: null, currentTarget: null, phase: 0, stop: false, stopNow: false, canceled: false,
      inPassive: false, bubbles: !!i.bubbles, cancelable: !!i.cancelable, composed: !!i.composed, initialized: true,
      dispatching: false, timeStamp: host.bun ? 0 : typeof performance !== "undefined" ? performance.now() : Date.now(),
    });
    $defineProperty(this, "isTrusted", isTrustedDesc);
  }
  // the members in the order Bun.inspect lists them (Bun's inspect.test.js, "CustomEvent"), the attributes first; Bun's timeStamp
  // is 0
  get type() { return eventOf(this).type; }
  get target() { return eventOf(this).target; }
  get currentTarget() { return eventOf(this).currentTarget; }
  get eventPhase() { return eventOf(this).phase; }
  get cancelBubble() { return eventOf(this).stop; }
  set cancelBubble(v) { if (v) eventOf(this).stop = true; }
  get bubbles() { return eventOf(this).bubbles; }
  get cancelable() { return eventOf(this).cancelable; }
  get defaultPrevented() { return eventOf(this).canceled; }
  get composed() { return eventOf(this).composed; }
  get timeStamp() { return eventOf(this).timeStamp; }
  get srcElement() { return eventOf(this).target; }
  get returnValue() { return !eventOf(this).canceled; }
  set returnValue(v) {
    const s = eventOf(this);
    if (!v && s.cancelable && !s.inPassive) s.canceled = true;
  }
  composedPath() {
    const s = eventOf(this);
    return s.currentTarget ? [s.currentTarget] : [];
  }
  stopPropagation() { eventOf(this).stop = true; }
  stopImmediatePropagation() {
    const s = eventOf(this);
    s.stop = s.stopNow = true;
  }
  preventDefault() {
    const s = eventOf(this);
    if (s.cancelable && !s.inPassive) s.canceled = true;
  }
  initEvent(type: any, bubbles = false, cancelable = false) {
    const s = eventOf(this);
    if (s.dispatching) return;
    s.type = toDOMString(type);
    s.bubbles = !!bubbles;
    s.cancelable = !!cancelable;
    s.stop = s.stopNow = s.canceled = false;
    s.target = null;
  }
}
const isTrustedGetter = function isTrusted(this: any) {
  return !!eventOf(this).trusted;
};
// isTrusted's descriptor, one for every event (defineProperty reads it; nothing else sees it)
const isTrustedDesc = { __proto__: null, get: isTrustedGetter, enumerable: true, configurable: false };
for (const [k, v] of [["NONE", 0], ["CAPTURING_PHASE", 1], ["AT_TARGET", 2], ["BUBBLING_PHASE", 3]] as [string, number][]) {
  $defineProperty(Event, k, { value: v, enumerable: true });
  $defineProperty(Event.prototype, k, { value: v, enumerable: true });
}
idlEnumerable(Event);
setToStringTag(Event, "Event");

class CustomEvent extends Event {
  #detail: any;
  constructor(type: any, init: any = undefined) {
    if (arguments.length === 0) {
      throw new $TypeError("Failed to construct 'CustomEvent': 1 argument required, but only 0 present.");
    }
    super(type, init);
    this.#detail = init && init.detail !== undefined ? init.detail : null;
  }
  get detail() {
    if (!(#detail in this)) illegal("CustomEvent");
    return this.#detail;
  }
  initCustomEvent(type: any, bubbles = false, cancelable = false, detail: any = null) {
    if (eventOf(this).dispatching) return;
    this.initEvent(type, bubbles, cancelable);
    this.#detail = detail;
  }
}
idlEnumerable(CustomEvent);
setToStringTag(CustomEvent, "CustomEvent");

// a listener: {type, callback, capture, passive, once, removed}
const targetListeners = new WeakMap<object, any[]>();

function listenersOf(t: any): any[] {
  let l = targetListeners.get(t);
  if (!l) {
    if (t === undefined || t === null) illegal("EventTarget");
    if (t !== host.global) throw new $TypeError("Can only call EventTarget.prototype method on instances of EventTarget");
    l = [];
    targetListeners.set(t, l);
  }
  return l;
}

// events.addAbortListener's listener runs even when an earlier listener stopped the event's propagation
const kResistStopPropagation = $Symbol.for("nodejs.kResistStopPropagation");

function flattenOptions(o: any): any {
  if (isObject(o)) {
    return { capture: !!o.capture, once: !!o.once, passive: o.passive === undefined ? null : !!o.passive, signal: o.signal, resist: o[kResistStopPropagation] === true };
  }
  return { capture: !!o, once: false, passive: null, signal: undefined, resist: false };
}

class EventTarget {
  constructor() {
    targetListeners.set(this, []);
  }
  addEventListener(type: any, callback: any, options: any = undefined) {
    if (arguments.length < 2) {
      throw new $TypeError("Failed to execute 'addEventListener' on 'EventTarget': 2 arguments required, but only " + arguments.length + " present.");
    }
    const ls = listenersOf(this === undefined ? host.global : this);
    const o = flattenOptions(options);
    type = toDOMString(type);
    if (callback !== null && !isObject(callback)) {
      throw new $TypeError("Failed to execute 'addEventListener' on 'EventTarget': The callback provided as parameter 2 is not an object.");
    }
    if (o.signal !== undefined && !isAbortSignal(o.signal)) {
      throw new $TypeError("Failed to execute 'addEventListener' on 'EventTarget': member signal is not of type AbortSignal.");
    }
    if (o.signal && signalOf(o.signal).aborted) return;
    if (callback === null) return;
    for (let i = 0; i < ls.length; i++) {
      const l = ls[i];
      if (l.type === type && l.callback === callback && l.capture === o.capture) return;
    }
    const l = { type, callback, capture: o.capture, passive: o.passive === null ? false : o.passive, once: o.once, removed: false, resist: o.resist };
    ls.push(l);
    if (this !== undefined && isObject(this) && signalState.has(this)) pinSignal(this);
    if (o.signal) {
      addAbortAlgorithm(o.signal, () => removeListener(ls, l));
    }
  }
  removeEventListener(type: any, callback: any, options: any = undefined) {
    if (arguments.length < 2) {
      throw new $TypeError("Failed to execute 'removeEventListener' on 'EventTarget': 2 arguments required, but only " + arguments.length + " present.");
    }
    const ls = listenersOf(this === undefined ? host.global : this);
    const capture = isObject(options) ? !!options.capture : !!options;
    type = toDOMString(type);
    for (const l of ls) {
      if (l.type === type && l.callback === callback && l.capture === capture) {
        removeListener(ls, l);
        if (this !== undefined && isObject(this) && signalState.has(this)) unpinSignal(this);
        return;
      }
    }
  }
  dispatchEvent(event: any) {
    listenersOf(this === undefined ? host.global : this);
    const s = eventState.get(event);
    if (!s) {
      throw new $TypeError("Failed to execute 'dispatchEvent' on 'EventTarget': parameter 1 is not of type 'Event'.");
    }
    if (s.dispatching || !s.initialized) {
      throw domException("Failed to execute 'dispatchEvent' on 'EventTarget': The event is already being dispatched.", "InvalidStateError");
    }
    s.trusted = false;
    return dispatch(this === undefined ? host.global : this, event);
  }
}
idlEnumerable(EventTarget);
setToStringTag(EventTarget, "EventTarget");

function removeListener(ls: any[], l: any) {
  l.removed = true;
  const i = ls.indexOf(l);
  if (i >= 0) ls.splice(i, 1);
}

// dispatch: the DOM's dispatch over a path of one target (AT_TARGET: the capturing listeners, then the others)
function dispatch(target: any, event: any): boolean {
  const s = eventState.get(event);
  s.dispatching = true;
  s.target = target;
  s.currentTarget = target;
  s.phase = 2;
  // the listeners as they are when the dispatch starts (a copy by hand: Array.prototype.slice's species lookup is on every abort's
  // path)
  const all = listenersOf(target);
  const ls: any[] = [];
  for (let i = 0; i < all.length; i++) ls[i] = all[i];
  // the capturing listeners, then the others (indexed loops: dispatch is on every abort's path)
  for (let p = 0; p < 2; p++) {
    const pass = p === 0;
    if (s.stop && !s.stopNow) break;
    for (let i = 0; i < ls.length; i++) {
      const l = ls[i];
      if (l.removed || l.capture !== pass || l.type !== s.type) continue;
      if (s.stopNow && !l.resist) continue;
      if (l.once) removeListener(listenersOf(target), l);
      if (l.passive) s.inPassive = true;
      try {
        const cb = l.callback;
        if (typeof cb === "function") {
          $apply(cb, target, [event]);
        } else {
          const h = cb.handleEvent;
          if (typeof h !== "function") throw new $TypeError("'handleEvent' property of the event listener is not callable");
          $apply(h, cb, [event]);
        }
      } catch (e) {
        report(e);
      }
      s.inPassive = false;
    }
  }
  s.dispatching = false;
  s.phase = 0;
  s.currentTarget = null;
  s.stop = s.stopNow = false;
  return !s.canceled;
}

// fire: a trusted event of the class (Event when none) dispatched at the target, init's members set
function fire(target: any, type: string, init?: any, Cls: any = Event): boolean {
  const e = new Cls(type, init);
  eventState.get(e).trusted = true;
  return dispatch(target, e);
}

// event handler attributes (onabort, onmessage...): a listener per target and name
const handlers = new WeakMap<object, Record<string, any>>();

function defineHandler(c: any, name: string) {
  $defineProperty(c.prototype, "on" + name, {
    get(this: any) {
      const h = handlers.get(this);
      return (h && h[name] && h[name].fn) || null;
    },
    set(this: any, v: any) {
      let h = handlers.get(this);
      if (!h) {
        h = Object.create(null);
        handlers.set(this, h);
      }
      const slot = h[name];
      if (typeof v !== "function" && !isObject(v)) v = null;
      if (slot) {
        slot.fn = v;
        return;
      }
      if (v === null) return;
      const rec = { fn: v };
      h[name] = rec;
      const self = this;
      EventTarget.prototype.addEventListener.call(this, name, function (this: any, e: any) {
        const f = rec.fn;
        if (typeof f === "function") {
          const r = $apply(f, self, [e]);
          if (r === false) e.preventDefault();
        }
      });
    },
    enumerable: true,
    configurable: true,
  });
}

// AbortSignal's state: aborted, reason, the algorithms, the dependents (AbortSignal.any's: those something observes, held), the
// sources (a dependent's, held by it), seq (the order of the aborts: a dependent takes the reason of its source aborted first)
const signalState = new WeakMap<object, any>();
(host as any).signals = signalState;
let constructingSignal = false;
let abortSeq = 0;

function isAbortSignal(v: any): boolean {
  return isObject(v) && signalState.has(v);
}

function signalOf(v: any): any {
  const s = signalState.get(v);
  if (!s) illegal("AbortSignal");
  if (s.dependent && !s.aborted && !s.held) syncDependent(s);
  return s;
}

// syncDependent: a dependent signal that nothing observes is not among its sources' dependents (a source that outlives a million
// of them, one request's signal behind a million clones, holds none): it learns of their aborts when it is read, the reason of
// the source aborted first, as the standard's signal abort would have given it
function syncDependent(s: any) {
  const srcs = s.sources;
  if (!srcs) return;
  let first: any = null;
  for (let i = 0; i < srcs.length; i++) {
    const ss = signalState.get(srcs[i]);
    if (ss.aborted && (first === null || ss.seq < first.seq)) first = ss;
  }
  if (first === null) return;
  s.aborted = true;
  s.reason = first.reason;
  s.seq = first.seq;
  s.sources = null;
}

function newSignal(): any {
  // no try/finally (on every signal's path): the constructor below throws nothing once constructingSignal is set
  constructingSignal = true;
  const sig = new AbortSignal();
  constructingSignal = false;
  return sig;
}

// pinSignal: a signal that something observes (an abort listener or algorithm, a dependent signal that is observed) is kept: a
// timeout's (made by AbortSignal.timeout) by its timer until it fires, one nothing observes held weakly there (the DOM standard's
// garbage collection of signals: it can be collected, and its timer freed with it); a dependent's (AbortSignal.any's) by its
// sources, among their dependents, while they can still abort it (the standard's: "A non-aborted dependent AbortSignal object
// must not be garbage collected while its source signal list is non-empty and it has registered event listeners for its abort
// event or its abort algorithms is non-empty"), its sources pinned in turn
function pinSignal(signal: any) {
  const s = signalState.get(signal);
  if (!s) return;
  if (s.timer) s.timer.strong = signal;
  if (!s.dependent || s.held) return;
  if (!s.aborted) syncDependent(s);
  if (s.aborted || !s.sources) return;
  s.held = true;
  for (let i = 0; i < s.sources.length; i++) {
    const src = s.sources[i];
    (signalState.get(src).dependents ||= []).push(signal);
    pinSignal(src);
  }
}

// unpinSignal: a signal that nothing observes any more (no abort listener, no abort algorithm, and for a timeout's no observed
// dependent) is let go: a timeout's held weakly by its timer again, so that it can be collected and its timer cleared with it
// (Bun's AbortSignal.timeout: the timer is released when the wrapper is collected); a dependent's dropped from its sources'
// dependents (it holds them still, and reads their aborts when it is read), which are unpinned in turn
function unpinSignal(signal: any) {
  const s = signalState.get(signal);
  if (!s) return;
  const timed = s.timer && s.timer.strong;
  if (!timed && !s.held) return;
  if (s.algorithms && s.algorithms.size > 0) return;
  const ls = targetListeners.get(signal);
  if (ls) for (let i = 0; i < ls.length; i++) if (ls[i].type === "abort") return;
  if (s.held) leaveSources(signal, s);
  if (!timed) return;
  if (s.dependents && s.dependents.length > 0) return;
  s.timer.strong = null;
}

// leaveSources: a held dependent signal dropped from its sources' dependents, each source unpinned
function leaveSources(d: any, ds: any) {
  ds.held = false;
  const srcs = ds.sources;
  if (!srcs) return;
  for (let n = 0; n < srcs.length; n++) {
    const src = srcs[n];
    const deps = signalState.get(src).dependents;
    if (deps) {
      const i = deps.indexOf(d);
      if (i >= 0) deps.splice(i, 1);
    }
    unpinSignal(src);
  }
}

// detachDependent: an aborted dependent signal (AbortSignal.any's) leaves its sources, which no longer keep it alive nor are kept
// by it
function detachDependent(d: any) {
  const ds = signalState.get(d);
  leaveSources(d, ds);
  ds.sources = null;
}

function addAbortAlgorithm(signal: any, f: () => void) {
  const s = signalOf(signal);
  if (!s.aborted) {
    (s.algorithms ||= new Set()).add(f);
    pinSignal(signal);
  }
  return f;
}

function removeAbortAlgorithm(signal: any, f: () => void) {
  const algorithms = signalOf(signal).algorithms;
  if (algorithms) algorithms.delete(f);
  unpinSignal(signal);
}

function abortReason(reason: any): any {
  return reason === undefined ? domException("The operation was aborted.", "AbortError") : reason;
}

function signalAbort(signal: any, reason: any) {
  const s = signalOf(signal);
  if (s.aborted) return;
  s.aborted = true;
  s.seq = ++abortSeq;
  s.reason = abortReason(reason);
  const deps: any[] = [];
  const dependents = s.dependents;
  if (dependents) for (let i = 0; i < dependents.length; i++) {
    const d = dependents[i];
    const ds = signalState.get(d);
    if (!ds.aborted) {
      ds.aborted = true;
      ds.reason = s.reason;
      ds.seq = s.seq;
      deps.push(d);
    }
  }
  // an aborted signal propagates no more: its dependents are dropped, and each aborted dependent leaves its other sources
  s.dependents = null;
  for (let i = 0; i < deps.length; i++) detachDependent(deps[i]);
  runAbortSteps(signal);
  for (let i = 0; i < deps.length; i++) runAbortSteps(deps[i]);
}

function runAbortSteps(signal: any) {
  const s = signalOf(signal);
  if (s.algorithms && s.algorithms.size > 0) {
    const algs = [...s.algorithms];
    s.algorithms.clear();
    for (let i = 0; i < algs.length; i++) algs[i]();
  }
  // an event dispatched at a signal with no listener is observed by nothing: it is not made
  const ls = targetListeners.get(signal);
  if (ls && ls.length > 0) fire(signal, "abort");
}

const timeoutTimers = new FinalizationRegistry((handle: any) => $clearTimeout(handle));

class AbortSignal extends EventTarget {
  constructor() {
    if (!constructingSignal) throw new $TypeError("Illegal constructor");
    super();
    signalState.set(this, { aborted: false, reason: undefined, algorithms: null, dependents: null, sources: null, dependent: false, held: false, seq: 0 });
  }
  get aborted() { return signalOf(this).aborted; }
  get reason() { return signalOf(this).reason; }
  throwIfAborted() {
    const s = signalOf(this);
    if (s.aborted) throw s.reason;
  }
  static abort(reason: any = undefined) {
    const sig = newSignal();
    const s = signalOf(sig);
    s.aborted = true;
    s.seq = ++abortSeq;
    s.reason = abortReason(reason);
    return sig;
  }
  static timeout(ms: any) {
    const t = enforceRange(ms, Number.MAX_SAFE_INTEGER, "The 'milliseconds' argument");
    const sig = newSignal();
    // the timer holds the signal weakly while nothing observes it (pinSignal), and is cleared when the signal is collected
    const timer: any = { ref: $weak(sig), strong: null as any };
    const due = () => {
      const x = $target(timer.ref);
      timer.strong = null;
      if (x) signalAbort(x, domException("The operation timed out.", "TimeoutError"));
    };
    const handle = $timer ? $timer(t, due, false) : $setTimeout(due, t);
    signalOf(sig).timer = timer;
    timeoutTimers.register(sig, handle);
    return sig;
  }
  static any(signals: any) {
    const list = [...signals];
    for (let i = 0; i < list.length; i++) {
      const x = list[i];
      if (!isAbortSignal(x)) {
        // Node's words and code, as Bun refuses a non-signal
        const recv = x === null ? "null" : typeof x === "object" || typeof x === "function" ? "an instance of " + (x.constructor && x.constructor.name || "Object") : "type " + typeof x + " (" + (typeof x === "string" ? "'" + x + "'" : String(x)) + ")";
        const e: any = new $TypeError("The \"signals[" + i + "]\" argument must be an instance of AbortSignal. Received " + recv);
        e.code = "ERR_INVALID_ARG_TYPE";
        throw e;
      }
    }
    const sig = newSignal();
    const s = signalOf(sig);
    for (let i = 0; i < list.length; i++) {
      const xs = signalOf(list[i]);
      if (xs.aborted) {
        s.aborted = true;
        s.reason = xs.reason;
        s.seq = xs.seq;
        return sig;
      }
    }
    // the sources, each once: a dependent signal's own sources in its place. The new signal holds them; they hold it (among
    // their dependents) once something observes it (pinSignal, from its first abort listener or algorithm)
    const srcs: any[] = [];
    for (let i = 0; i < list.length; i++) {
      const x = list[i];
      const xs = signalOf(x);
      if (!xs.dependent) {
        if (srcs.indexOf(x) < 0) srcs.push(x);
        continue;
      }
      const rs = xs.sources || [];
      for (let j = 0; j < rs.length; j++) if (srcs.indexOf(rs[j]) < 0) srcs.push(rs[j]);
    }
    s.dependent = true;
    s.sources = srcs;
    return sig;
  }
}
defineHandler(AbortSignal, "abort");
idlEnumerable(AbortSignal);
setToStringTag(AbortSignal, "AbortSignal");

class AbortController {
  #signal: any;
  constructor() {
    this.#signal = newSignal();
  }
  get signal() {
    if (!(#signal in this)) illegal("AbortController");
    return this.#signal;
  }
  abort(reason: any = undefined) {
    if (!(#signal in this)) illegal("AbortController");
    signalAbort(this.#signal, reason);
  }
}
idlEnumerable(AbortController);
setToStringTag(AbortController, "AbortController");

exported("DOMException", DOMException);
exported("Event", Event);
exported("CustomEvent", CustomEvent);
exported("EventTarget", EventTarget);
exported("AbortSignal", AbortSignal);
exported("AbortController", AbortController);
// events.getEventListeners(target, type): the callbacks of an EventTarget's listeners of that type (node:events', JS11.4)
exported("$eventListeners", (t: any, type: any): any[] => {
  const ls = targetListeners.get(t);
  if (!ls) return [];
  const out: any[] = [];
  for (const l of ls) if (l.type === type && !l.removed) out.push(l.callback);
  return out;
});
