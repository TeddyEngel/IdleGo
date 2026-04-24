#include "net/WebHttpClient.hpp"

#ifdef __EMSCRIPTEN__
#include <emscripten/fetch.h>
#endif

struct PendingRequest
{
    HttpCallback callback;
    bool completed = false;
    HttpResponse response;

#ifdef __EMSCRIPTEN__
    emscripten_fetch_t* fetch = nullptr;
#endif
};

#ifdef __EMSCRIPTEN__
static void onFetchSuccess(emscripten_fetch_t* fetch)
{
    auto* request = static_cast<PendingRequest*>(fetch->userData);
    if (request)
    {
        request->response.statusCode = fetch->status;
        request->response.body = std::string(fetch->data, fetch->numBytes);
        request->response.success = (fetch->status >= 200 && fetch->status < 300);
        request->completed = true;
    }
    emscripten_fetch_close(fetch);
}

static void onFetchError(emscripten_fetch_t* fetch)
{
    auto* request = static_cast<PendingRequest*>(fetch->userData);
    if (request)
    {
        request->response.statusCode = fetch->status;
        request->response.success = false;
        request->response.error = "HTTP request failed";
        request->completed = true;
    }
    emscripten_fetch_close(fetch);
}
#endif

WebHttpClient::WebHttpClient() = default;

WebHttpClient::~WebHttpClient() = default;

void WebHttpClient::get(const std::string& url, const HttpHeaders& headers, HttpCallback callback)
{
#ifdef __EMSCRIPTEN__
    auto request = std::make_unique<PendingRequest>();
    request->callback = callback;

    emscripten_fetch_attr_t attr;
    emscripten_fetch_attr_init(&attr);
    strncpy(attr.requestMethod, "GET", sizeof(attr.requestMethod) - 1);
    attr.requestMethod[sizeof(attr.requestMethod) - 1] = '\0';
    attr.attributes = EMSCRIPTEN_FETCH_LOAD_TO_MEMORY;
    attr.onsuccess = onFetchSuccess;
    attr.onerror = onFetchError;
    attr.userData = request.get();

    std::vector<const char*> headerPtrs;
    for (const auto& [key, value] : headers)
    {
        headerPtrs.push_back(key.c_str());
        headerPtrs.push_back(value.c_str());
    }
    headerPtrs.push_back(nullptr);
    attr.requestHeaders = headerPtrs.data();

    request->fetch = emscripten_fetch(&attr, url.c_str());
    _pendingRequests.push_back(std::move(request));
#else
    (void)url;
    (void)headers;
    if (callback)
        callback(HttpResponse{0, "", false, "Not supported on this platform"});
#endif
}

void WebHttpClient::post(const std::string& url, const std::string& body, const HttpHeaders& headers, HttpCallback callback)
{
#ifdef __EMSCRIPTEN__
    auto request = std::make_unique<PendingRequest>();
    request->callback = callback;

    emscripten_fetch_attr_t attr;
    emscripten_fetch_attr_init(&attr);
    strncpy(attr.requestMethod, "POST", sizeof(attr.requestMethod) - 1);
    attr.requestMethod[sizeof(attr.requestMethod) - 1] = '\0';
    attr.attributes = EMSCRIPTEN_FETCH_LOAD_TO_MEMORY;
    attr.onsuccess = onFetchSuccess;
    attr.onerror = onFetchError;
    attr.userData = request.get();
    attr.requestData = body.c_str();
    attr.requestDataSize = body.size();

    std::vector<const char*> headerPtrs;
    for (const auto& [key, value] : headers)
    {
        headerPtrs.push_back(key.c_str());
        headerPtrs.push_back(value.c_str());
    }
    headerPtrs.push_back(nullptr);
    attr.requestHeaders = headerPtrs.data();

    request->fetch = emscripten_fetch(&attr, url.c_str());
    _pendingRequests.push_back(std::move(request));
#else
    (void)url;
    (void)body;
    (void)headers;
    if (callback)
        callback(HttpResponse{0, "", false, "Not supported on this platform"});
#endif
}

void WebHttpClient::update(float deltaTime)
{
    (void)deltaTime;

    for (auto it = _pendingRequests.begin(); it != _pendingRequests.end();)
    {
        if ((*it)->completed)
        {
            if ((*it)->callback)
                (*it)->callback((*it)->response);
            it = _pendingRequests.erase(it);
        }
        else
        {
            ++it;
        }
    }
}
