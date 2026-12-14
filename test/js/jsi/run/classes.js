// §15.7 classes: methods non-enumerable on the prototype, static methods, accessors, fields initialized per instance before
// the base constructor's body, super property access, derived construction through super(), new.target.
class A {
  x = 1;
  constructor(y) { this.y = y + this.x; }
  get sum() { return this.x + this.y; }
  static make() { return new this(10); }
  who() { return 'A'; }
}
class B extends A {
  z = this.y * 2;
  constructor() { super(5); print(new.target === B); }
  who() { return super.who() + 'B'; }
}
var b = new B();
print(b.x + ',' + b.y + ',' + b.z + ',' + b.sum + ',' + b.who());
print(A.make().y);
print(Object.getOwnPropertyDescriptor(A.prototype, 'who').enumerable);
print(Object.getPrototypeOf(B) === A);
try { A(); } catch (e) { print(e.constructor === TypeError); }
class C extends B { constructor() { return { own: true }; } }
print(new C().own);
class D extends A { constructor() { } }
try { new D(); } catch (e) { print(e.constructor === ReferenceError); }
