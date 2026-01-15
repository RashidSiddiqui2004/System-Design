#include <iostream>
#include <map>
#include <stdexcept>
using namespace std;

class HttpRequest
{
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
    void execute() const
    {
        cout << "HTTP Request\n";
        cout << "URL: " << url << "\n";
        cout << "HTTP Method: " << method << "\n";

        if (!header.empty())
        {
            cout << "Headers:\n";
            for (auto &h : header)
            {
                cout << "  " << h.first << " -> " << h.second << "\n";
            }
        }

        if (!queryParams.empty())
        {
            cout << "Query Params:\n";
            for (auto &q : queryParams)
            {
                cout << "  " << q.first << " -> " << q.second << "\n";
            }
        }

        if (!body.empty())
        {
            cout << "Body:\n"
                 << body << "\n";
        }

        if (timeout != -1)
        {
            cout << "Timeout: " << timeout << " ms\n";
        }

        cout<<"\n ";
    }
};

class HttpRequestBuilder
{
    HttpRequest req;

public:
    // method chaining
    HttpRequestBuilder &withUrl(const string &url)
    {
        req.url = url;
        return *this;
    }

    HttpRequestBuilder &withHttpMethod(const string &method)
    {
        req.method = method;
        return *this;
    }

    HttpRequestBuilder &withHeader(const string &key, const string &value)
    {
        req.header[key] = value;
        return *this;
    }

    HttpRequestBuilder &withQueryParam(const string &key, const string &value)
    {
        req.queryParams[key] = value;
        return *this;
    }

    HttpRequestBuilder &withBody(const string &body)
    {
        req.body = body;
        return *this;
    }

    HttpRequestBuilder &withTimeout(int ms)
    {
        req.timeout = ms;
        return *this;
    }

    // terminating method (terminator)
    HttpRequest build()
    {
        if (req.url.empty())
            throw runtime_error("URL not specified!");
        if (req.method.empty())
            throw runtime_error("Method not specified!");
        return std::move(req);
    }
};

class HttpRequestDirector
{
public:
    static HttpRequest getHttpRequest(const string &url)
    {
        return HttpRequestBuilder()
            .withUrl(url)
            .withHttpMethod("GET")
            .build();
    }

    static HttpRequest postHttpRequestWithJSON(const string &url, const string &body)
    {
        return HttpRequestBuilder()
            .withUrl(url)
            .withHttpMethod("POST")
            .withHeader("Content-Type", "application/json")
            .withHeader("Accept", "application/json")
            .build();
    }
};

int main()
{
    try
    {
        HttpRequest getrequest = HttpRequestDirector::getHttpRequest("http://www.google.com");
        getrequest.execute();

        HttpRequest postrequest = HttpRequestDirector::
            postHttpRequestWithJSON("http://www.google.com", "{id: 1, name : Rashid Siddiqui}");
        postrequest.execute();
    }
    catch (const exception &e)
    {
        cerr << "Error: " << e.what() << endl;
    }

    return 0;
}
