(() => {
  "use strict";

  const handler = window.webkit?.messageHandlers?.redro;
  if (!handler || typeof handler.postMessage !== "function") {
    return;
  }

  const pending = new Map();
  const REQUEST_TIMEOUT_MS = 15000;

  Object.defineProperty(window, "__redroNativeResponse", {
    configurable: false,
    enumerable: false,
    writable: false,
    value: response => {
      if (!response || response.version !== 1 ||
          typeof response.requestId !== "string") {
        return;
      }

      const entry = pending.get(response.requestId);
      if (!entry) {
        return;
      }

      pending.delete(response.requestId);
      clearTimeout(entry.timeout);

      if (response.ok === true) {
        entry.resolve(response.result);
      } else {
        const message = response.error && typeof response.error.message === "string"
          ? response.error.message
          : "Native request failed";
        entry.reject(new Error(message));
      }
    }
  });

  window.__redroAttachNativeTransport(message => new Promise((resolve, reject) => {
    const requestId = message.requestId;

    if (pending.has(requestId)) {
      reject(new Error("Duplicate native request identifier"));
      return;
    }

    const timeout = setTimeout(() => {
      if (!pending.has(requestId)) return;
      pending.delete(requestId);
      reject(new Error("Native request timed out"));
    }, REQUEST_TIMEOUT_MS);
    pending.set(requestId, { resolve, reject, timeout });

    try {
      handler.postMessage(JSON.stringify(message));
    } catch (error) {
      pending.delete(requestId);
      clearTimeout(timeout);
      reject(error);
    }
  }));
})();
