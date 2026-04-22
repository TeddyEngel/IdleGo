#ifndef DESKTOP_HTTP_CLIENT_HPP
#define DESKTOP_HTTP_CLIENT_HPP

#include "IHttpClient.hpp"

class DesktopHttpClient : public IHttpClient
{
public:
    DesktopHttpClient() = default;

    void get(const std::string& url, const HttpHeaders& headers, HttpCallback callback) override;
    void post(const std::string& url, const std::string& body, const HttpHeaders& headers, HttpCallback callback) override;
    void update(float deltaTime) override;
};

#endif
