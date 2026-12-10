(() => {
  "use strict";

  const handler = window.webkit?.messageHandlers?.redro;
  if (!handler || typeof handler.postMessage !== "function") {
    return;
  }

  const pending = new Map();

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

    pending.set(requestId, { resolve, reject });

    try {
      handler.postMessage(JSON.stringify(message));
    } catch (error) {
      pending.delete(requestId);
      reject(error);
    }
  }));
})();
