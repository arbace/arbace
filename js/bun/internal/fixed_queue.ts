// the runtime's queue of fixed segments (bun:internal-for-testing's exposedInternals["internal/fixed_queue"], JS11.4 STREAM): a
// list of rings of 2,048 places, so that a push and a shift never move what is queued. A ring's places are all there from the
// start (an engine keeps a list without holes in its dense form: test-fixed-queue.js's statement); one place is kept free, so a
// ring whose top meets its bottom is empty. It follows Node's lib/internal/fixed_queue.js (Copyright Joyent, Inc. and other Node
// contributors, MIT: LICENSE.md, "Node.js").
const places = 2048;

class Ring {
  bottom = 0;
  top = 0;
  list: any[] = new Array(places).fill(undefined);
  next: Ring | null = null;
  isEmpty(): boolean {
    return this.top === this.bottom;
  }
  isFull(): boolean {
    return (this.top + 1) % places === this.bottom;
  }
  push(item: any): void {
    this.list[this.top] = item;
    this.top = (this.top + 1) % places;
  }
  // the oldest item, its place cleared; null when there is none
  shift(): any {
    if (this.isEmpty()) return null;
    const item = this.list[this.bottom];
    this.list[this.bottom] = undefined;
    this.bottom = (this.bottom + 1) % places;
    return item;
  }
}

export class FixedQueue {
  // items are pushed at the head's ring and taken from the tail's
  head: Ring;
  tail: Ring;
  constructor() {
    this.head = this.tail = new Ring();
  }
  isEmpty(): boolean {
    return this.head.isEmpty();
  }
  push(item: any): void {
    if (this.head.isFull()) this.head = this.head.next = new Ring();
    this.head.push(item);
  }
  shift(): any {
    const ring = this.tail;
    const item = ring.shift();
    if (ring.isEmpty() && ring.next !== null) {
      this.tail = ring.next;
      ring.next = null;
    }
    return item;
  }
}
