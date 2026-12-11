// §10.2.2 [[Construct]] steps 10-12 decide at the derived constructor's exit: a finally may still call super(); a return of
// a non-object other than undefined is a TypeError thrown outside the constructor's try.
class Base {}
class F extends Base { constructor() { try { return; } finally { super(); } } }
print(typeof new F());
class G extends Base { constructor() { super(); try { return 0; } catch (e) { return; } } }
try { new G(); print('no'); } catch (e) { print(e.constructor === TypeError); }
class H extends Base { constructor() { return undefined; } }
try { new H(); } catch (e) { print(e.constructor === ReferenceError); }
