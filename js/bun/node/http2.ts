// node:http2 (doc/js/SPEC.md §17.2's JS10.13): HTTP/2 is parked (§17.4's "What stays out": HTTP/2 and HTTP/3, node:http2),
// so the module's functions and classes refuse naming the parking and its constants are Node's documented ones a file reads
// at its top level; a file that imports it loads, and only the tests that speak HTTP/2 fail (classed :parked). Arbace's own,
// from Node's documentation (http2.md).
import { nodeError } from "arbace:layer/internal/errors";

function parked(what: string): any {
  return function () {
    throw nodeError(Error, "ERR_BUILTIN_NOT_PROVIDED", "Arbace's Bun layer does not provide node:http2's " + what + " (parked: §17.4, HTTP/2)");
  };
}

export const constants: any = Object.freeze({
  NGHTTP2_SESSION_SERVER: 0, NGHTTP2_SESSION_CLIENT: 1, NGHTTP2_NO_ERROR: 0, NGHTTP2_PROTOCOL_ERROR: 1,
  NGHTTP2_INTERNAL_ERROR: 2, NGHTTP2_FLOW_CONTROL_ERROR: 3, NGHTTP2_SETTINGS_TIMEOUT: 4, NGHTTP2_STREAM_CLOSED: 5,
  NGHTTP2_FRAME_SIZE_ERROR: 6, NGHTTP2_REFUSED_STREAM: 7, NGHTTP2_CANCEL: 8, NGHTTP2_COMPRESSION_ERROR: 9,
  NGHTTP2_CONNECT_ERROR: 10, NGHTTP2_ENHANCE_YOUR_CALM: 11, NGHTTP2_INADEQUATE_SECURITY: 12, NGHTTP2_HTTP_1_1_REQUIRED: 13,
  NGHTTP2_DEFAULT_WEIGHT: 16, HTTP2_HEADER_STATUS: ":status", HTTP2_HEADER_METHOD: ":method", HTTP2_HEADER_AUTHORITY: ":authority",
  HTTP2_HEADER_SCHEME: ":scheme", HTTP2_HEADER_PATH: ":path", HTTP2_HEADER_PROTOCOL: ":protocol",
  HTTP2_HEADER_CONTENT_TYPE: "content-type", HTTP2_HEADER_CONTENT_LENGTH: "content-length", HTTP2_METHOD_GET: "GET",
  HTTP2_METHOD_POST: "POST", HTTP_STATUS_OK: 200, HTTP_STATUS_NOT_FOUND: 404,
});
export const createServer = parked("createServer");
export const createSecureServer = parked("createSecureServer");
export const connect = parked("connect");
export const getDefaultSettings = parked("getDefaultSettings");
export const getPackedSettings = parked("getPackedSettings");
export const getUnpackedSettings = parked("getUnpackedSettings");
export const performServerHandshake = parked("performServerHandshake");
export const Http2ServerRequest = parked("Http2ServerRequest");
export const Http2ServerResponse = parked("Http2ServerResponse");
export const sensitiveHeaders = Symbol.for("nodejs.http2.sensitiveHeaders");

const exportsObj: any = {
  constants, createServer, createSecureServer, connect, getDefaultSettings, getPackedSettings, getUnpackedSettings,
  performServerHandshake, Http2ServerRequest, Http2ServerResponse, sensitiveHeaders,
};
export default exportsObj;
