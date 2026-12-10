const test = require('node:test');
const assert = require('node:assert/strict');
const fs = require('node:fs');
const vm = require('node:vm');
const path = require('node:path');

const bridgeSource = fs.readFileSync(path.join(__dirname, '..', 'bridge.js'), 'utf8');
const transportSource = fs.readFileSync(path.join(__dirname, '..', 'native-transport.js'), 'utf8');

function createHarness(postMessage = () => {}) {
  const timers = new Map();
  let nextTimer = 0;
  const window = {
    webkit: {
      messageHandlers: {
        redro: { postMessage }
      }
    }
  };

  const context = {
    window,
    Map,
    Object,
    Promise,
    Error,
    JSON,
    Date,
    Number,
    TypeError,
    setTimeout(callback, delay) {
      const id = ++nextTimer;
      timers.set(id, { callback, delay });
      return id;
    },
    clearTimeout(id) {
      timers.delete(id);
    }
  };
  vm.runInNewContext(bridgeSource, context);
  vm.runInNewContext(transportSource, context);

  return {
    window,
    timers,
    expireTimers() {
      const active = [...timers.values()];
      timers.clear();
      active.forEach(timer => timer.callback());
    }
  };
}

test('resolves a native response and clears its timeout', async () => {
  let posted;
  const harness = createHarness(message => { posted = JSON.parse(message); });
  const request = harness.window.RedroBridge.getStatus();
  await Promise.resolve();
  assert.equal(harness.timers.size, 1);
  harness.window.__redroNativeResponse({
    version: 1,
    requestId: posted.requestId,
    ok: true,
    result: { nativeBridge: true }
  });
  assert.deepEqual(await request, { nativeBridge: true });
  assert.equal(harness.timers.size, 0);
});

test('rejects a request when the native host does not answer', async () => {
  const harness = createHarness();
  const request = harness.window.RedroBridge.getStatus();
  await Promise.resolve();
  assert.equal(harness.timers.size, 1);
  harness.expireTimers();
  await assert.rejects(request, /timed out/);
  assert.equal(harness.timers.size, 0);
});

test('rejects and clears timeout when postMessage throws', async () => {
  const harness = createHarness(() => { throw new Error('transport unavailable'); });
  const request = harness.window.RedroBridge.getStatus();
  await assert.rejects(request, /transport unavailable/);
  assert.equal(harness.timers.size, 0);
});
