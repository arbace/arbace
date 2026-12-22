// the Tracing class below follows Node's lib/trace_events.js (nodejs/node), whose notice follows (LICENSE.md, "Node.js").
/*
 * Copyright Joyent, Inc. and other Node contributors.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a
 * copy of this software and associated documentation files (the
 * "Software"), to deal in the Software without restriction, including
 * without limitation the rights to use, copy, modify, merge, publish,
 * distribute, sublicense, and/or sell copies of the Software, and to permit
 * persons to whom the Software is furnished to do so, subject to the
 * following conditions:
 *
 * The above copyright notice and this permission notice shall be included
 * in all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
 * OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN
 * NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
 * DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
 * OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE
 * USE OR OTHER DEALINGS IN THE SOFTWARE.
 */
// node:trace_events (trace_events.md): createTracing and getEnabledCategories over a record of the categories enabled by the Tracing
// objects; no trace is written (the sandbox has no trace file: Node's own build without tracing answers
// ERR_TRACE_EVENTS_UNAVAILABLE).
import { argType, nodeError } from "arbace:layer/internal/errors";
import { inspect } from "arbace:layer/internal/inspect";

const enabledBy = new Map<Tracing, string[]>();

// the state sits in symbol-keyed own properties, as Node's Tracing kept it (kCategories, kEnabled; v26.3.0 holds private fields,
// #categories and #enabled): an instance shows as [Tracing] past the depth option
const kCategories = Symbol("kCategories");
const kEnabled = Symbol("kEnabled");
class Tracing {
  [kCategories]: string[];
  [kEnabled]: boolean;
  constructor(categories: string[]) {
    this[kCategories] = categories;
    this[kEnabled] = false;
  }
  get enabled(): boolean {
    return this[kEnabled];
  }
  get categories(): string {
    return this[kCategories].join(",");
  }
  enable(): void {
    if (this[kEnabled]) return;
    this[kEnabled] = true;
    enabledBy.set(this, this[kCategories]);
  }
  disable(): void {
    if (!this[kEnabled]) return;
    this[kEnabled] = false;
    enabledBy.delete(this);
  }
  [inspect.custom](depth: any, opts: any): any {
    if (typeof depth === "number" && depth < 0) return this;
    const obj = { enabled: this.enabled, categories: this.categories };
    return this.constructor.name + " " + inspect(obj, { ...opts, depth: opts.depth === null ? null : opts.depth - 1 });
  }
}

export function createTracing(options: any): Tracing {
  if (typeof options !== "object" || options === null) throw argType("options", "of type object", options);
  const categories = options.categories;
  if (!Array.isArray(categories)) throw argType("options.categories", "an instance of Array", categories);
  if (categories.length === 0) throw nodeError(TypeError, "ERR_TRACE_EVENTS_CATEGORY_REQUIRED", "At least one category is required");
  for (const c of categories) if (typeof c !== "string") throw argType("options.categories[0]", "of type string", c);
  return new Tracing(categories.slice());
}

export function getEnabledCategories(): string | undefined {
  const all = new Set<string>();
  for (const cs of enabledBy.values()) for (const c of cs) all.add(c);
  return all.size === 0 ? undefined : [...all].join(",");
}

export default { createTracing, getEnabledCategories };
