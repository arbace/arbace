# The engine switch on the Mac (JS8.3, doc/js/SPEC.md §16.2; JSS70 (c))

By hand, in Chrome and in Safari on the Mac (Metal), on test/js/web/scene's page with the engine switch. The headless rows
(`bin/jsi wasm --check`'s engine/scene and its controls) hold the same page on jsi's page world; this is the browsers' half.
Write what you see into `test/js/mac/engine-results.edn` (one map per browser and engine; leave a field `nil` when you did
not look). Nothing here is run by a check.

## Serve the page (on the VM)

    bin/js page test/js/web/scene                 # the page into .tmp/repr-js/page/scene (make js-page DIR=test/js/web/scene)
    bin/wasm serve .tmp/repr-js/page/scene 8080   # http://127.0.0.1:8080/, loopback only

WebGPU needs a secure context, which `http://localhost` is: on the Mac, forward the port and open it as localhost
(`ssh -L 8080:127.0.0.1:8080 HOST`, HOST the VM), not by the VM's address and not as a `file://` page (the module
scripts and `fetch` need HTTP).

## In each browser (Chrome, then Safari), each engine

1. Open `http://localhost:8080/`. Top left: "engine: browser | Arbace", **browser** bold. The scene draws; the console
   at the bottom left prints the app's lines.
2. Note: does it draw (yes/no), the console's first and last lines, the frame rate as it feels (smooth, stutters, slow).
3. Click the canvas, then press ArrowRight and ArrowLeft (the keys the app reads): note how the rotation changes.
4. Open the developer console (Chrome: Cmd-Opt-J; Safari: Cmd-Opt-C, with Develop enabled): note any error or warning.
5. Click **Arbace**: the URL ends `?engine=arbace`, **Arbace** bold. jsi.wasm (about 13 MB) loads first, then the same
   scene runs on Arbace's engine: the browser's engine runs only boot.js, loader.js and wasm_exec.js. Repeat 2 to 4.
6. In the developer console's Network tab (reload once): note that `engine/jsi.wasm` was fetched as `application/wasm`
   and that `app/main.js` was fetched by the loader (fetch) and not as a script.
7. Click **browser** to come back; note that the page is as in step 1.

The panel (the toggle, top right) runs the browser's engine: use it only with **browser**.

## The guestbook (JS11.3, doc/js/SPEC.md §17.2; by hand, as above)

On the VM: `bin/jsi program --bun test/js/bun-apps/guestbook`, `mkdir -p .tmp/guestbook-data`, then
`.tmp/jsi/programs/guestbook/guestbook --mount /data=$PWD/.tmp/guestbook-data --env PORT=8081` (loopback only; forward it,
`ssh -L 8081:127.0.0.1:8081 HOST`). In Chrome, then Safari, open `http://localhost:8081/guestbook.html`: the scene draws in
the frame on the left (engine **browser**: the guestbook serves the page build's recorded files, not `engine/jsi.wasm`), the
panel on the right lists the entries; sign it twice (one with an empty name: the panel shows the 400's message), stop the
program (Ctrl-C), start it again and reload: the entries are still there. Note in `test/js/mac/engine-results.edn` a map
`{:browser ... :app :guestbook ...}`: draws, signed, kept after the restart, any console error.
