#include "stripe/bridges/DesktopPaymentBridge.hpp"

#ifndef __EMSCRIPTEN__
#ifdef __APPLE__
#include <cstdlib>
#elif defined(_WIN32)
#include <windows.h>
#include <shellapi.h>
#elif defined(__linux__)
#include <cstdlib>
#endif
#endif

void DesktopPaymentBridge::openCheckout(const std::string& checkoutUrl, CompletionCallback callback)
{
#ifndef __EMSCRIPTEN__
    _pendingCallback = callback;
    openUrlInBrowser(checkoutUrl);
#else
    (void)checkoutUrl;
    if (callback)
        callback(false, "");
#endif
}

void DesktopPaymentBridge::update(float deltaTime)
{
    (void)deltaTime;
}

void DesktopPaymentBridge::openUrlInBrowser(const std::string& url)
{
#ifndef __EMSCRIPTEN__
#ifdef __APPLE__
    std::string command = "open \"" + url + "\"";
    system(command.c_str());
#elif defined(_WIN32)
    ShellExecuteA(nullptr, "open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
#elif defined(__linux__)
    std::string command = "xdg-open \"" + url + "\"";
    system(command.c_str());
#endif
#else
    (void)url;
#endif
}
