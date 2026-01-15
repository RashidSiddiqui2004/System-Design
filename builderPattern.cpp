#include <iostream>
#include <map>
#include <stdexcept>
using namespace std;

class HttpRequest {
    string url;
    string method;
    map<string, string> header;
    map<string, string> queryParams;
    string body;
    int timeout = -1;

    // private constructor
    HttpRequest() = default;
 
    friend class HttpRequestBuilder;

public:
    void execute() const {
        cout << "HTTP Request\n";
        cout << "URL: " << url << "\n";
        cout << "HTTP Method: " << method << "\n";

        if (!header.empty()) {
            cout << "Headers:\n";
            for (auto &h : header) {
                cout << "  " << h.first << " -> " << h.second << "\n";
            }
        }

        if (!queryParams.empty()) {
            cout << "Query Params:\n";
            for (auto &q : queryParams) {
                cout << "  " << q.first << " -> " << q.second << "\n";
            }
        }

        if (!body.empty()) {
            cout << "Body:\n" << body << "\n";
        }

        if (timeout != -1) {
            cout << "Timeout: " << timeout << " ms\n";
        }
    }
};

class HttpRequestBuilder {
    HttpRequest req;

public:
    // method chaining
    HttpRequestBuilder &withUrl(const string &url) {
        req.url = url;
        return *this;
    }

    HttpRequestBuilder &withHttpMethod(const string &method) {
        req.method = method;
        return *this;
    }

    HttpRequestBuilder &withHeader(const string &key, const string &value) {
        req.header[key] = value;
        return *this;
    }

    HttpRequestBuilder &withQueryParam(const string &key, const string &value) {
        req.queryParams[key] = value;
        return *this;
    }

    HttpRequestBuilder &withBody(const string &body) {
        req.body = body;
        return *this;
    }

    HttpRequestBuilder &withTimeout(int ms) {
        req.timeout = ms;
        return *this;
    }

    // terminating method (terminator)
    HttpRequest build() {
        if (req.url.empty())
            throw runtime_error("URL not specified!");
        if (req.method.empty())
            throw runtime_error("Method not specified!");
        return std::move(req);
    }
};

int main() {
    try {
        HttpRequest request = HttpRequestBuilder()
            .withUrl("http://www.google.com")
            .withHttpMethod("GET")
            .withBody("Have a nice day")
            .withQueryParam("tag", "newday")
            .withHeader("Authorization", "Bearer <JWT>")
            .withTimeout(5000)
            .build();

        request.execute();

        // Example: invalid request (missing method)
        HttpRequest invalid = HttpRequestBuilder()
            .withUrl("http://www.google.com")
            .withBody("Test Body")
            .build();

        invalid.execute();
    } catch (const exception &e) {
        cerr << "Error: " << e.what() << endl;
    } 

    return 0;
}
