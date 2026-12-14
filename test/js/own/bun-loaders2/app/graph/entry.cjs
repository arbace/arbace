globalThis.counter = (globalThis.counter ?? 0) + 1;
module.exports = {
  where: Bun.ModuleGraph.current !== undefined,
  main: require.main === module,
  counter: globalThis.counter,
  inCache: __filename in require.cache,
  cacheKeys: Object.keys(require.cache).map(k => k.split("/").pop()),
};
