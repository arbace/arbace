// §11.7.3 since JS6.5: rt has built every standard global of ECMA-262; Intl is ECMA-402's, which jsi does not build (§12.3,
// JSS8 (a)), so it is absent as any unresolved name is, and a run that reads it is not noted (Intl was JS6's until JS6.5;
// DisposableStack JS5's until JS5.8).
print(typeof Intl);
print('Intl' in globalThis);
print(Object.getOwnPropertyNames(globalThis).indexOf('Intl'));
try { Intl.DateTimeFormat; } catch (e) { print(e.constructor === ReferenceError); }
