import { sep } from "path";
export const called = () => module.require("./value.cjs").value + sep;
