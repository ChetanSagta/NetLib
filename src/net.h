#include <cstring>
#include <curl/curl.h>
#include <iostream>
#include <string>
#include <sys/types.h>

enum RequestMethods {
  GET,
  POST,
  PUT,
  DELETE,
};

struct memory {
  std::string response;
  size_t size;
};

class HttpRequest {
private:
  std::string m_url;
  CURL *m_curl = nullptr;
  char *curl_errbuf;
  curl_mime *m_mime;
  curl_mimepart *m_part;
  memory m_response;

  void create_mime();
  static size_t cb(char *data, size_t size, size_t nmemb, void *clientp);

public:
  void handle_request();
  void create_request(std::string, RequestMethods, std::string = "");
  void reset_request(); // maybe required
  struct memory read_response();
  HttpRequest();
};

struct memory HttpRequest::read_response() { return m_response; }

size_t HttpRequest::cb(char *data, size_t size, size_t nmemb,
                       void *callback_data) {
  size_t realsize = size * nmemb;
  memory *clientp = static_cast<memory *>(callback_data);
  clientp->response.append(data, realsize);
  clientp->size += realsize;
  return realsize;
}

HttpRequest::HttpRequest() {
  m_curl = curl_easy_init();
}

void HttpRequest::create_mime() {
  m_mime = curl_mime_init(m_curl);
  m_part = curl_mime_addpart(m_mime);
  // Fix below code
  curl_mime_data(m_part, "This is the field data", CURL_ZERO_TERMINATED);
  curl_mime_name(m_part, "data");
}

void HttpRequest::create_request(std::string url, RequestMethods request_method,
                                 std::string body) {
  m_url = url;
  curl_easy_setopt(m_curl, CURLOPT_URL, m_url.c_str());
  curl_easy_setopt(m_curl, CURLOPT_FOLLOWLOCATION, 1L);
  curl_easy_setopt(m_curl, CURLOPT_SSL_OPTIONS, CURLSSLOPT_NATIVE_CA);
  curl_easy_setopt(m_curl, CURLOPT_WRITEFUNCTION, cb);
  curl_easy_setopt(m_curl, CURLOPT_WRITEDATA, (void *)&m_response);
  switch (request_method) {
  case RequestMethods::GET:
    curl_easy_setopt(m_curl, CURLOPT_HTTPGET, 1L);
    break;
  case RequestMethods::POST:
    create_mime();
    curl_easy_setopt(m_curl, CURLOPT_MIMEPOST, m_mime);
    break;
  default:
    break;
  }
}

void HttpRequest::handle_request() {

  // curl_easy_setopt(m_curl, CURLOPT_ERRORBUFFER, curl_errbuf);
  int err = curl_easy_perform(m_curl);
  if (err) {
    std::cout << "Error Code: {} \n " << err;
  }
}
