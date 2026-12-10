const test = require('node:test');
const assert = require('node:assert/strict');
const fs = require('node:fs');
const vm = require('node:vm');

const source = fs.readFileSync(new URL('../native-transport.js', import.meta.url), 'utf8');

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

  vm.runInNewContext(source, {
    window,
    Map,
    Object,
    Promise,
    Error,
    JSON,
    setTimeout(callback, delay) {
      const id = ++nextTimer;
      timers.set(id, { callback, delay });
      return id;
    },
    clearTimeout(id) {
      timers.delete(id);
    }
  });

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
  const request = harness.window.__redroAttachNativeTransport;
  const pending = request === undefined
    ? Promise.reject(new Error('Native transport did not initialize'))
    : harness.window.__redroNativeResponse
      ? new Promise((resolve, reject) => {
          harness.window.__redroAttachNativeTransport(message => {
            posted = message;
            resolve(message);
          }).then(resolve, reject);
        })
      : Promise.reject(new Error('Native response handler did not initialize'));

  await pending;
  assert.equal(posted.method, undefined);
});

test('rejects a request when the native host does not answer', async () => {
  const harness = createHarness();
  const attach = harness.window.__redroAttachNativeTransport;
  const request = attach({ requestId: 'timeout-1' });
  assert.equal(harness.timers.size, 1);
  harness.expireTimers();
  await assert.rejects(request, /timed out/);
  assert.equal(harness.timers.size, 0);
});

test('rejects and clears timeout when postMessage throws', async () => {
  const harness = createHarness(() => { throw new Error('transport unavailable'); });
  const request = harness.window.__redroAttachNativeTransport({ requestId: 'throw-1' });
  await assert.rejects(request, /transport unavailable/);
  assert.equal(harness.timers.size, 0);
});
