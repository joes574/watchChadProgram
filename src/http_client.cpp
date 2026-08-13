#include "http_client.hpp"
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#include <wininet.h>
#pragma comment(lib, "wininet.lib")
#endif

namespace rolex {

HTTPClient::HTTPClient() {}

HTTPClient::~HTTPClient() {}

void HTTPClient::setTimeoutMs(int timeoutMs) {
    m_timeoutMs = timeoutMs;
}

void HTTPClient::setUserAgent(const std::string& userAgent) {
    m_userAgent = userAgent;
}

HttpResponse HTTPClient::getHeadless(const std::string& url) {
    HttpResponse response;
    std::cout << "    [Anti-Bot Engine] Launching Headless Chrome render pipeline for: " << url << std::endl;

    std::string chromePath = "C:\\Program Files\\Google\\Chrome\\Application\\chrome.exe";
    std::string edgePath   = "C:\\Program Files (x86)\\Microsoft\\Edge\\Application\\msedge.exe";

    std::string binPath;
    DWORD attribsChrome = GetFileAttributesA(chromePath.c_str());
    if (attribsChrome != INVALID_FILE_ATTRIBUTES && !(attribsChrome & FILE_ATTRIBUTE_DIRECTORY)) {
        binPath = chromePath;
    } else {
        DWORD attribsEdge = GetFileAttributesA(edgePath.c_str());
        if (attribsEdge != INVALID_FILE_ATTRIBUTES && !(attribsEdge & FILE_ATTRIBUTE_DIRECTORY)) {
            binPath = edgePath;
        }
    }

    if (binPath.empty()) {
        response.statusCode = 0;
        response.errorMessage = "No headless Chrome/Edge browser binary found on system.";
        response.success = false;
        return response;
    }

    std::string command = "cmd.exe /c \"\"" + binPath + "\" --headless=new --disable-gpu --dump-dom \"" + url + "\" 2>NUL\"";
    FILE* pipe = _popen(command.c_str(), "r");
    if (!pipe) {
        response.statusCode = 0;
        response.errorMessage = "Failed to launch headless browser process pipe.";
        response.success = false;
        return response;
    }

    char buffer[4096];
    std::string htmlOutput;
    while (fgets(buffer, sizeof(buffer), pipe) != NULL) {
        htmlOutput.append(buffer);
    }
    _pclose(pipe);

    if (htmlOutput.empty() || htmlOutput.length() < 50) {
        response.statusCode = 403;
        response.errorMessage = "Headless browser returned empty DOM.";
        response.success = false;
    } else {
        response.statusCode = 200;
        response.body = htmlOutput;
        response.success = true;
        std::cout << "    [Anti-Bot Engine ✔] Rendered DOM successfully extracted (" << htmlOutput.length() << " bytes)." << std::endl;
    }

    return response;
}

HttpResponse HTTPClient::get(const std::string& url, const std::map<std::string, std::string>& customHeaders) {
    HttpResponse response;

#ifdef _WIN32
    HINTERNET hInternet = InternetOpenA(
        m_userAgent.c_str(),
        INTERNET_OPEN_TYPE_PRECONFIG,
        NULL, NULL, 0
    );

    if (!hInternet) {
        std::cout << "    [WinINet Warning] Connection failed. Falling back to Headless Chrome engine..." << std::endl;
        return getHeadless(url);
    }

    // Set connection timeout options
    DWORD dwTimeout = static_cast<DWORD>(m_timeoutMs);
    InternetSetOptionA(hInternet, INTERNET_OPTION_CONNECT_TIMEOUT, &dwTimeout, sizeof(dwTimeout));
    InternetSetOptionA(hInternet, INTERNET_OPTION_RECEIVE_TIMEOUT, &dwTimeout, sizeof(dwTimeout));

    DWORD flags = INTERNET_FLAG_RELOAD | INTERNET_FLAG_PRAGMA_NOCACHE | INTERNET_FLAG_NO_CACHE_WRITE;
    if (url.rfind("https://", 0) == 0) {
        flags |= INTERNET_FLAG_SECURE | INTERNET_FLAG_IGNORE_CERT_CN_INVALID | INTERNET_FLAG_IGNORE_CERT_DATE_INVALID;
    }

    HINTERNET hUrl = InternetOpenUrlA(hInternet, url.c_str(), NULL, 0, flags, 0);
    if (!hUrl) {
        InternetCloseHandle(hInternet);
        std::cout << "    [Notice] Direct WinINet connection restricted. Invoking Anti-Bot Headless Browser..." << std::endl;
        return getHeadless(url);
    }

    // Read HTTP status code
    DWORD statusCode = 0;
    DWORD statusCodeLen = sizeof(statusCode);
    HttpQueryInfoA(hUrl, HTTP_QUERY_STATUS_CODE | HTTP_QUERY_FLAG_NUMBER, &statusCode, &statusCodeLen, NULL);
    response.statusCode = static_cast<int>(statusCode);

    char buffer[4096];
    DWORD bytesRead = 0;
    std::string responseBody;

    while (InternetReadFile(hUrl, buffer, sizeof(buffer), &bytesRead) && bytesRead > 0) {
        responseBody.append(buffer, bytesRead);
    }

    response.body = responseBody;
    response.success = (response.statusCode >= 200 && response.statusCode < 300);

    InternetCloseHandle(hUrl);
    InternetCloseHandle(hInternet);

    // If HTTP 403 / anti-bot block returned, automatically fallback to Headless Browser rendering
    if (response.statusCode == 403 || response.statusCode == 429 || !response.success) {
        std::cout << "    [HTTP " << response.statusCode << " Restricted] Triggering Headless Chrome DOM rendering..." << std::endl;
        return getHeadless(url);
    }
#else
    // Fallback stub for non-Windows builds if compiled on POSIX
    response.statusCode = 200;
    response.success = true;
    response.body = "<html><body>Standard POSIX HTTP placeholder</body></html>";
#endif

    return response;
}

} // namespace rolex
