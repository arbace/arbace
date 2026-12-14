// --conditions adds an export condition (doc/js/SPEC.md §17.2's JS10.1; Bun's --conditions): "development" matches here,
// before "bun"'s entry because the package writes it first; "production" does not match.
import flavor from "flavored";
import other from "flavored/other";
console.log("flavored: " + flavor);
console.log("flavored/other: " + other);
