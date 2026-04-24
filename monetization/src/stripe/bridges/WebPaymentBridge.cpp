#include "stripe/bridges/WebPaymentBridge.hpp"

#include "UrlUtils.hpp"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>

EM_JS(void, js_openStripeCheckout, (const char* url), {
    var checkoutUrl = UTF8ToString(url);
    window.location.href = checkoutUrl;
});

EM_JS(char*, js_getUrlParameter, (const char* param), {
    var paramName = UTF8ToString(param);
    var urlParams = new URLSearchParams(window.location.search);
    var value = urlParams.get(paramName);
    if (value === null) return 0;
    var lengthBytes = lengthBytesUTF8(value) + 1;
    var stringOnWasmHeap = _malloc(lengthBytes);
    stringToUTF8(value, stringOnWasmHeap, lengthBytes);
    return stringOnWasmHeap;
});

EM_JS(void, js_clearUrlParameters, (), {
    var url = window.location.origin + window.location.pathname;
    window.history.replaceState({}, document.title, url);
});
#endif

void WebPaymentBridge::openCheckout(const std::string& checkoutUrl, CompletionCallback callback)
{
#ifdef __EMSCRIPTEN__
    if (!UrlUtils::isValidStripeUrl(checkoutUrl))
    {
        if (callback)
            callback(false, "");
        return;
    }
    _pendingCallback = callback;
    js_openStripeCheckout(checkoutUrl.c_str());
#else
    (void)checkoutUrl;
    if (callback)
        callback(false, "");
#endif
}

void WebPaymentBridge::update(float deltaTime)
{
    (void)deltaTime;

#ifdef __EMSCRIPTEN__
    if (!_pendingCallback)
        return;

    char* sessionId = js_getUrlParameter("session_id");
    if (sessionId != nullptr)
    {
        std::string sessionIdStr(sessionId);
        free(sessionId);
        js_clearUrlParameters();

        auto callback = std::move(_pendingCallback);
        _pendingCallback = nullptr;
        callback(true, sessionIdStr);
    }
#endif
}
