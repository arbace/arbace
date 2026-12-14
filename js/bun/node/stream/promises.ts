// node:stream/promises: node:stream's finished and pipeline as promises.
import { promises } from "node:stream";
export const { finished, pipeline } = promises;
export default promises;
