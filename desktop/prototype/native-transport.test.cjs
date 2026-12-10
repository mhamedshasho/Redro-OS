const test = require("node:test");
const assert = require("node:assert/strict");
const fs = require("node:fs");
const vm = require("node:vm");

const bridgeSource = fs.readFileSync("desktop/prototype/bridge.js", "utf8");
const transportSource = fs.readFileSync("desktop/prototype/native-transport.js", "utf8");

function createNativeBridge(postMessage) {
  const window = {
    webkit: {
      messageHandlers: {
        redro: { postMessage }
      }
    }
  };

  vm.runInNewContext(bridgeSource, {
    window, Date, Number, Object, Promise, TypeError, Error
  });
  vm.runInNewContext(transportSource, {
    window, Map, Promise, Object, Error, JSON
  });

  return window;
}

function nextTask() {
  return new Promise(resolve => setImmediate(resolve));
}

test("native transport posts a request and resolves its matching response", async () => {
  const sent = [];
  const window = createNativeBridge(message => sent.push(JSON.parse(message)));
  const pending = window.RedroBridge.getStatus();

  await nextTask();

  assert.equal(sent.length, 1);
  assert.equal(sent[0].method, "system.getStatus");

  window.__redroNativeResponse({
    version: 1,
    requestId: sent[0].requestId,
    ok: true,
    result: { platform: "linux", nativeBridge: true }
  });

  assert.deepEqual(await pending, {
    platform: "linux",
    nativeBridge: true
  });
});

test("native transport rejects a failed native response", async () => {
  const sent = [];
  const window = createNativeBridge(message => sent.push(JSON.parse(message)));
  const pending = window.RedroBridge.listApps();

  await nextTask();

  window.__redroNativeResponse({
    version: 1,
    requestId: sent[0].requestId,
    ok: false,
    error: { code: "APP_LIST_FAILED", message: "Application catalog unavailable" }
  });

  await assert.rejects(pending, /Application catalog unavailable/);
});

test("native transport ignores responses for unknown requests", async () => {
  const sent = [];
  const window = createNativeBridge(message => sent.push(JSON.parse(message)));
  const pending = window.RedroBridge.listApps();

  await nextTask();

  window.__redroNativeResponse({
    version: 1,
    requestId: "unknown-request",
    ok: true,
    result: {}
  });

  window.__redroNativeResponse({
    version: 1,
    requestId: sent[0].requestId,
    ok: true,
    result: { apps: [] }
  });

  assert.deepEqual(await pending, { apps: [] });
});

test("native transport remains unavailable outside WebKitGTK", async () => {
  const window = {};
  vm.runInNewContext(bridgeSource, {
    window, Date, Number, Object, Promise, TypeError, Error
  });
  vm.runInNewContext(transportSource, {
    window, Map, Promise, Object, Error, JSON
  });

  assert.equal(window.RedroBridge.isAvailable(), false);
  await assert.rejects(window.RedroBridge.getStatus(), /unavailable/);
});
