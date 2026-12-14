// node:https (doc/js/SPEC.md §17.2's JS10.15) as Node's documentation states it (https.md): Agent (node:http's Agent whose
// connections are node:tls's, defaultPort 443, protocol https:), globalAgent, request and get (node:http's ClientRequest
// with https:'s default agent; the request's TLS options, ca, cert, key, rejectUnauthorized, servername, checkServerIdentity
// and the rest, given to the agent's connection), Server and createServer (node:tls's Server serving HTTP/1.1 on each secure
// connection as node:http's Server does). Over node:http and node:tls: the loopback alone. Arbace's own, from the
// documentation.
import http from "node:http";
import net from "node:net";
import tls from "node:tls";
import nn from "arbace:native/nodenet";

const H: any = (http.Server as any)[Symbol.for("arbace.http.internal")];

// ---- Agent ----

export function Agent(this: any, options?: any): any {
  if (!(this instanceof Agent)) return new (Agent as any)(options);
  (http.Agent as any).call(this, options);
  this.defaultPort = 443;
  this.protocol = "https:";
  this.maxCachedSessions = this.options.maxCachedSessions ?? 100;
}
Object.setPrototypeOf(Agent.prototype, (http.Agent as any).prototype);
Object.setPrototypeOf(Agent, http.Agent);

Agent.prototype.getName = function (this: any, o: any = {}) {
  let name = (http.Agent as any).prototype.getName.call(this, o);
  for (const k of ["ca", "cert", "key", "passphrase", "servername", "rejectUnauthorized", "minVersion", "maxVersion"]) {
    name += ":" + (o[k] === undefined ? "" : typeof o[k] === "string" || typeof o[k] === "boolean" ? String(o[k]) : "[" + k + "]");
  }
  return name;
};

Agent.prototype.createConnection = function (this: any, o: any, cb?: any) {
  const opts: any = { ...this.options, ...o };
  const host = opts.host || "localhost";
  if (opts.servername === undefined && !net.isIP(host)) opts.servername = host;
  const s = tls.connect(opts);
  if (typeof cb === "function") {
    s.once("secureConnect", () => cb(null, s));
    s.once("error", (e: any) => cb(e));
  }
  return s;
};

export const globalAgent = new (Agent as any)({ keepAlive: true, scheduling: "lifo", timeout: 5000 });

// ---- request, get ----

export function request(input: any, options?: any, cb?: any): any {
  if (typeof input === "string" || input instanceof URL) {
    if (typeof options === "function") {
      cb = options;
      options = {};
    }
    return new (http.ClientRequest as any)(input, { ...(options || {}), _defaultAgent: globalAgent }, cb);
  }
  if (typeof input === "function") {
    cb = input;
    input = {};
  }
  if (typeof options === "function") {
    cb = options;
    options = undefined;
  }
  return new (http.ClientRequest as any)({ ...(input || {}), ...(options || {}), _defaultAgent: globalAgent }, cb);
}

export function get(input: any, options?: any, cb?: any): any {
  const req = request(input, options, cb);
  req.end();
  return req;
}

// ---- Server ----

export function Server(this: any, options?: any, listener?: any): any {
  if (!(this instanceof Server)) return new (Server as any)(options, listener);
  if (typeof options === "function") {
    listener = options;
    options = {};
  }
  options = { ...(options || {}) };
  if (!options.ALPNProtocols) options.ALPNProtocols = ["http/1.1"];
  (tls.Server as any).call(this, options);
  this._hotRun = nn.hotRun();
  this.timeout = 0;
  this.keepAliveTimeout = 5000;
  this.headersTimeout = 60000;
  this.requestTimeout = 300000;
  this.maxHeadersCount = null;
  this.maxRequestsPerSocket = 0;
  this._httpConns = new Set<any>();
  this._options = options;
  if (listener) this.on("request", listener);
  this.on("secureConnection", (s: any) => H.serveConnection(this, s));
}
Object.setPrototypeOf(Server.prototype, (tls.Server as any).prototype);
Object.setPrototypeOf(Server, tls.Server);
for (const m of ["setTimeout", "closeAllConnections", "closeIdleConnections", "close"]) {
  (Server.prototype as any)[m] = (http.Server as any).prototype[m];
}

export function createServer(options?: any, listener?: any): any {
  return new (Server as any)(options, listener);
}

const exportsObj: any = { Agent, Server, createServer, get, globalAgent, request };
export default exportsObj;
