// node:readline/promises (readline.md): readline's promise API, Interface whose question answers a promise, and Readline.
import { promises } from "node:readline";

export const Interface = promises.Interface;
export const Readline = promises.Readline;
export const createInterface = promises.createInterface;
export default { Interface, Readline, createInterface };
