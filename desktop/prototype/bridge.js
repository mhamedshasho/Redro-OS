(() => {
  "use strict";

  const VERSION = 1;
  const MAX_REQUEST_ID_LENGTH = 64;
  const METHODS = Object.freeze({
    GET_STATUS: "system.getStatus",
    LIST_APPS: "apps.list",
    LAUNCH_APP: "apps.launch"
  });

  let transport = null;
  let sequence = 0;

  function makeRequestId() {
    sequence = (sequence + 1) % Number.MAX_SAFE_INTEGER;
    return "redro-" + Date.now().toString(36) + "-" + sequence.toString(36);
  }

  function validateRequest(method, params) {
    if (!Object.values(METHODS).includes(method)) {
      throw new TypeError("Unsupported bridge method");
    }

    if (method === METHODS.LAUNCH_APP) {
      if (!params || Object.keys(params).length !== 1 ||
          typeof params.desktopId !== "string" ||
          params.desktopId.length > 255 ||
          !/^[A-Za-z0-9._+-]+\.desktop$/.test(params.desktopId)) {
        throw new TypeError("Invalid desktop application identifier");
      }
      return;
    }

    if (!params || Object.keys(params).length !== 0) {
      throw new TypeError("This method does not accept parameters");
    }
  }

  function request(method, params = {}) {
    validateRequest(method, params);

    if (typeof transport !== "function") {
      return Promise.reject(new Error("Redro native bridge is unavailable"));
    }

    const message = Object.freeze({
      version: VERSION,
      requestId: makeRequestId(),
      method,
      params
    });

    return Promise.resolve().then(() => transport(message));
  }

  function attachNativeTransport(candidate) {
    if (transport !== null) {
      throw new Error("Native transport is already attached");
    }
    if (typeof candidate !== "function") {
      throw new TypeError("Native transport must be a function");
    }
    transport = candidate;
  }

  Object.defineProperty(window, "RedroBridge", {
    configurable: false,
    enumerable: false,
    writable: false,
    value: Object.freeze({
      methods: METHODS,
      getStatus: () => request(METHODS.GET_STATUS),
      listApps: () => request(METHODS.LIST_APPS),
      launchApp: desktopId => request(METHODS.LAUNCH_APP, { desktopId }),
      isAvailable: () => transport !== null
    })
  });

  Object.defineProperty(window, "__redroAttachNativeTransport", {
    configurable: false,
    enumerable: false,
    writable: false,
    value: attachNativeTransport
  });
})();
