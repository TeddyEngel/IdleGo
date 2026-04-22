#ifndef WEB_HTTP_CLIENT_HPP
#define WEB_HTTP_CLIENT_HPP

#include "IHttpClient.hpp"

#include <vector>
#include <memory>

struct PendingRequest;

class WebHttpClient : public IHttpClient
{
public:
    WebHttpClient();
    ~WebHttpClient() override;

    void get(const std::string& url, const HttpHeaders& headers, HttpCallback callback) override;
    void post(const std::string& url, const std::string& body, const HttpHeaders& headers, HttpCallback callback) override;
    void update(float deltaTime) override;

private:
    std::vector<std::unique_ptr<PendingRequest>> _pendingRequests;
};

#endif
