#ifndef HTTP_CLIENT_HPP
#define HTTP_CLIENT_HPP

#include <string>
#include <map>

namespace rolex {

struct HttpResponse {
    int statusCode{0};
    std::string body;
    std::map<std::string, std::string> headers;
    std::string errorMessage;
    bool success{false};
};

class HTTPClient {
public:
    HTTPClient();
    ~HTTPClient();

    // Perform an HTTP GET request to target URL
    HttpResponse get(const std::string& url, const std::map<std::string, std::string>& customHeaders = {});

    // Perform headless browser rendering via Chrome to bypass anti-bot / Cloudflare challenges
    HttpResponse getHeadless(const std::string& url);

    // Set connection timeout in milliseconds
    void setTimeoutMs(int timeoutMs);

    // Set custom User-Agent
    void setUserAgent(const std::string& userAgent);

private:
    int m_timeoutMs{10000};
    std::string m_userAgent{"Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/122.0.0.0 Safari/537.36"};
};

} // namespace rolex

#endif // HTTP_CLIENT_HPP
