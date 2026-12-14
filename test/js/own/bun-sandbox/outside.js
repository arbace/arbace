// Beside the mount, never read: the sandbox refuses it (doc/js/SPEC.md §17.2's JS10.1).
console.log("outside.js loaded: the sandbox leaked");
export default "outside";
