#include "../include/api_client.h"
#include <stdexcept>
#include <sstream>
#include <iomanip>
#include <cctype>
#include <algorithm>

// Callback функция для записи ответа
size_t ApiClient::write_callback(void* contents, size_t size, size_t nmemb, std::string* response) {
    size_t total_size = size * nmemb;
    response->append((char*)contents, total_size);
    return total_size;
}

ApiClient::ApiClient(const std::string& base_url) : base_url_(base_url) {
    curl_global_init(CURL_GLOBAL_DEFAULT);
}

ApiClient::~ApiClient() {
    curl_global_cleanup();
}

std::string ApiClient::make_request(const std::string& endpoint, int timeout_seconds) {
    CURL* curl = curl_easy_init();
    if (!curl) {
        throw std::runtime_error("Failed to initialize CURL");
    }
    
    std::string url = base_url_ + endpoint;
    std::string response;
    
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "ApiClient/1.0");
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, timeout_seconds);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    
    CURLcode res = curl_easy_perform(curl);
    
    if (res != CURLE_OK) {
        std::string error_msg = "HTTP request failed: ";
        error_msg += curl_easy_strerror(res);
        curl_easy_cleanup(curl);
        throw std::runtime_error(error_msg);
    }
    
    long http_code = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
    
    curl_easy_cleanup(curl);
    
    if (http_code != 200) {
        std::stringstream ss;
        ss << "HTTP error: " << http_code << ", Response: " << response;
        throw std::runtime_error(ss.str());
    }
    
    return response;
}

// Вспомогательная функция для трима строк
std::string trim(const std::string& str) {
    size_t start = str.find_first_not_of(" \t\n\r\"");
    size_t end = str.find_last_not_of(" \t\n\r\"");
    if (start == std::string::npos || end == std::string::npos) {
        return "";
    }
    return str.substr(start, end - start + 1);
}

std::string ApiClient::extract_json_value(const std::string& json, const std::string& key) {
    std::string search_pattern = "\"" + key + "\":";
    size_t pos = json.find(search_pattern);
    
    if (pos == std::string::npos) {
        throw std::runtime_error("Key '" + key + "' not found in JSON");
    }
    
    // Пропускаем ключ и двоеточие
    pos += search_pattern.length();
    
    // Ищем начало значения
    while (pos < json.length() && (json[pos] == ' ' || json[pos] == ':' || json[pos] == '\t')) {
        pos++;
    }
    
    if (pos >= json.length()) {
        throw std::runtime_error("Invalid JSON format after key '" + key + "'");
    }
    
    // Определяем тип значения
    size_t value_start = pos;
    size_t value_end = std::string::npos;
    
    if (json[pos] == '"') { // Строка
        value_start = pos + 1;
        value_end = json.find('"', value_start);
        if (value_end == std::string::npos) {
            throw std::runtime_error("Unterminated string value for key '" + key + "'");
        }
    } else if (std::isdigit(json[pos]) || json[pos] == '-') { // Число
        value_end = json.find_first_not_of("0123456789-", value_start);
        if (value_end == std::string::npos) {
            value_end = json.length();
        }
    } else {
        throw std::runtime_error("Unsupported value type for key '" + key + "'");
    }
    
    if (value_end == std::string::npos) {
        throw std::runtime_error("Could not find end of value for key '" + key + "'");
    }
    
    return json.substr(value_start, value_end - value_start);
}

int ApiClient::extract_json_int(const std::string& json, const std::string& key) {
    std::string value_str = extract_json_value(json, key);
    try {
        return std::stoi(value_str);
    } catch (const std::exception& e) {
        throw std::runtime_error("Invalid integer value for key '" + key + "': " + value_str);
    }
}

std::string ApiClient::extract_json_string(const std::string& json, const std::string& key) {
    std::string value_str = extract_json_value(json, key);
    return trim(value_str);
}

SeedAndId ApiClient::parse_seed_response(const std::string& json_response) {
    try {
        // Упрощенный парсинг JSON
        SeedAndId result;
        
        // Извлекаем id
        result.id = extract_json_int(json_response, "id");
        
        // Извлекаем seed
        result.seed = extract_json_string(json_response, "seed");
        
        // Проверяем что seed не пустой
        if (result.seed.empty()) {
            throw std::runtime_error("Empty seed received from API");
        }
        
        return result;
    } catch (const std::exception& e) {
        std::stringstream ss;
        ss << "JSON parse error: " << e.what() << ", Response: " << json_response;
        throw std::runtime_error(ss.str());
    }
}

SeedAndId ApiClient::get_seed() {
    return get_seed_with_timeout(10);
}

SeedAndId ApiClient::get_seed_with_timeout(int timeout_seconds) {
    std::string response = make_request("", timeout_seconds);
    return parse_seed_response(response);
}

std::string ApiClient::url_encode(const std::string& value) {
    CURL* curl = curl_easy_init();
    if (!curl) {
        return value;
    }
    
    char* encoded = curl_easy_escape(curl, value.c_str(), value.length());
    std::string result(encoded);
    curl_free(encoded);
    curl_easy_cleanup(curl);
    
    return result;
}