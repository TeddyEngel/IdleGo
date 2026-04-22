#include "net/DesktopHttpClient.hpp"

void DesktopHttpClient::get(const std::string& url, const HttpHeaders& headers, HttpCallback callback)
{
    (void)url;
    (void)headers;

    if (callback)
        callback(HttpResponse{0, "", false, "Desktop HTTP client not implemented - requires libcurl"});
}

void DesktopHttpClient::post(const std::string& url, const std::string& body, const HttpHeaders& headers, HttpCallback callback)
{
    (void)url;
    (void)body;
    (void)headers;

    if (callback)
        callback(HttpResponse{0, "", false, "Desktop HTTP client not implemented - requires libcurl"});
}

void DesktopHttpClient::update(float deltaTime)
{
    (void)deltaTime;
}
