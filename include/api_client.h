#ifndef API_CLIENT_H
#define API_CLIENT_H

#include <curl/curl.h>

#include <iostream>
#include <memory>
#include <string>

struct SeedAndId {
    int id;
    std::string seed;

    SeedAndId() : id(0) {}
    SeedAndId(int id, const std::string& seed) : id(id), seed(seed) {}
};

class ApiClient {
   public:
    ApiClient(const std::string& base_url = "http://localhost:8080");
    ~ApiClient();

    SeedAndId get_seed();
    SeedAndId get_seed_with_timeout(int timeout_seconds = 10);

    static std::string url_encode(const std::string& value);

   private:
    std::string base_url_;

    static size_t write_callback(void* contents, size_t size, size_t nmemb,
                                 std::string* response);
    std::string make_request(const std::string& endpoint,
                             int timeout_seconds = 10);
    SeedAndId parse_seed_response(const std::string& json_response);

    std::string extract_json_value(const std::string& json,
                                   const std::string& key);
    int extract_json_int(const std::string& json, const std::string& key);
    std::string extract_json_string(const std::string& json,
                                    const std::string& key);
};

#endif  