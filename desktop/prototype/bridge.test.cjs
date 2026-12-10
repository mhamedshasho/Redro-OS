const test = require("node:test");
const assert = require("node:assert/strict");
const fs = require("node:fs");
const vm = require("node:vm");

const source = fs.readFileSync("desktop/prototype/bridge.js", "utf8");

function createBridge() {
  const window = {};
  vm.runInNewContext(source, { window, Date, Number, Object, Promise, TypeError, Error });
  return window;
}

test("bridge starts unavailable and rejects requests", async () => {
  const window = createBridge();
  assert.equal(window.RedroBridge.isAvailable(), false);
  await assert.rejects(window.RedroBridge.getStatus(), /unavailable/);
});

test("status and app listing use the versioned protocol", async () => {
  const window = createBridge();
  const messages = [];
  window.__redroAttachNativeTransport(async message => {
    messages.push(message);
    return { ok: true };
  });

  assert.equal((await window.RedroBridge.getStatus()).ok, true);
  assert.equal((await window.RedroBridge.listApps()).ok, true);
  assert.equal(window.RedroBridge.isAvailable(), true);
  assert.equal(messages.length, 2);

  for (const message of messages) {
    assert.equal(message.version, 1);
    assert.match(message.requestId, /^redro-[a-z0-9]+-[a-z0-9]+$/);
    assert.ok(message.requestId.length <= 64);
    assert.ok(Object.isFrozen(message));
    assert.deepEqual(Object.keys(message.params), []);
  }

  assert.equal(messages[0].method, "system.getStatus");
  assert.equal(messages[1].method, "apps.list");
});

test("launch accepts only a desktop entry identifier", async () => {
  const window = createBridge();
  const messages = [];
  window.__redroAttachNativeTransport(message => {
    messages.push(message);
    return true;
  });

  await window.RedroBridge.launchApp("org.example.Editor.desktop");
  assert.equal(messages.length, 1);
  assert.equal(messages[0].method, "apps.launch");
  assert.equal(messages[0].params.desktopId, "org.example.Editor.desktop");

  for (const value of ["../../bin/sh.desktop", "editor", "", "x".repeat(256)]) {
    assert.throws(() => window.RedroBridge.launchApp(value), /Invalid desktop/);
  }
  assert.equal(messages.length, 1);
});

test("transport can only be attached once and must be callable", () => {
  const window = createBridge();
  assert.throws(() => window.__redroAttachNativeTransport({}), /must be a function/);
  window.__redroAttachNativeTransport(() => true);
  assert.throws(() => window.__redroAttachNativeTransport(() => true), /already attached/);
});

test("transport failures propagate to callers", async () => {
  const window = createBridge();
  window.__redroAttachNativeTransport(() => {
    throw new Error("native failure");
  });
  await assert.rejects(window.RedroBridge.listApps(), /native failure/);
});

test("public bridge cannot be replaced", () => {
  const window = createBridge();
  assert.equal(Object.isFrozen(window.RedroBridge), true);
  assert.equal(Object.getOwnPropertyDescriptor(window, "RedroBridge").writable, false);
  assert.equal(Object.getOwnPropertyDescriptor(window, "RedroBridge").configurable, false);
});
