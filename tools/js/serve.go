// Command serve is a directory over HTTP on the loopback, for the pinned Chromium's run of a page whose modules and fetches a
// file: URL refuses (bin/jsi shim --record-api, the oracle tier): serve DIR prints http://127.0.0.1:PORT and serves until its
// standard input ends. Go's own file server: a .wasm file is application/wasm.
package main

import (
	"fmt"
	"io"
	"net"
	"net/http"
	"os"
)

func main() {
	l, err := net.Listen("tcp", "127.0.0.1:0")
	if err != nil {
		fmt.Fprintln(os.Stderr, "serve:", err)
		os.Exit(1)
	}
	fmt.Println("http://" + l.Addr().String())
	go http.Serve(l, http.FileServer(http.Dir(os.Args[1])))
	io.Copy(io.Discard, os.Stdin)
}
