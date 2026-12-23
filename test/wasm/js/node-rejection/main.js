// node-rejection: a promise rejected with nobody to handle it ends the run as an uncaught exception does, status 1 (Node's
// documentation, "Command-line API", --unhandled-rejections: throw is the default); one handled before the job queue is empty does
// not. The statement is written from that documentation; the error's first line is Arbace's own form.
const late = Promise.reject(new Error("handled"));
(async () => {
  await null;
  await late.catch((e) => console.log(e.message));
  setTimeout(() => console.log("never reached"), 10);
  throw new TypeError("nobody's");
})();
