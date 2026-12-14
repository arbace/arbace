// Bun's test/harness.ts and test/preload.ts loaded unchanged, read in place from Bun's tree (mounted at /work/bun by
// bin/lib/jsi/bun.bash, this directory at /work/bun/test/arbace): harness resolved by test/tsconfig.json's paths (JS10.3).
import "../preload.ts";
import { isLinux, isMusl, isCI, isASAN, isCanary, isDebug, bunEnv, bunExe } from "harness";
console.log({ isLinux, isMusl, isCI, isASAN, isCanary, isDebug });
console.log("bunExe", bunExe(), "TZ", bunEnv.TZ, "CI", process.env.CI);
