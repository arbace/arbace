// A preload that throws: no test file is loaded, each fails with its error.
console.log("preload: ran");
throw new Error("the preload failed");
