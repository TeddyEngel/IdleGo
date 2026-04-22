#ifndef I_HTTP_CLIENT_HPP
#define I_HTTP_CLIENT_HPP

#include <string>
#include <functional>
#include <map>
#include <optional>

struct HttpResponse
{
    int statusCode;
    std::string body;
    bool success;
    std::string error;
};

using HttpCallback = std::function<void(const HttpResponse&)>;
using HttpHeaders = std::map<std::string, std::string>;

class IHttpClient
{
public:
    virtual ~IHttpClient() = default;

    virtual void get(const std::string& url, const HttpHeaders& headers, HttpCallback callback) = 0;
    virtual void post(const std::string& url, const std::string& body, const HttpHeaders& headers, HttpCallback callback) = 0;
    virtual void update(float deltaTime) = 0;
};

#endif
