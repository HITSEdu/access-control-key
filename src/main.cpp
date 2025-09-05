#include <iostream>
#include <string>
#include <vector>

#include "../include/api_client.h"
#include "../include/hash.h"

int main() {
    try {
        std::cout << "=== Seed Hash Generator ===\n" << std::endl;

        // 1. ПОЛУЧАЕМ SEED ИЗ API
        std::cout
            << "1. Getting seed from http://localhost:8080/api/v1/seed/create-_seed"
            << std::endl;

        ApiClient api_client("http://localhost:8080/api/v1/seed/get_seed");
        SeedAndId seed_data = api_client.get_seed();

        std::cout << "✓ Received from API:" << std::endl;
        std::cout << "   ID: " << seed_data.id << std::endl;
        std::cout << "   Seed: " << seed_data.seed << std::endl;

        // 2. ПРОГОНЯЕМ SEED ЧЕРЕЗ HASHER
        std::cout << "\n2. Processing seed through hasher..." << std::endl;

        // Конвертируем строку в байты
        std::vector<uint8_t> seed_key(seed_data.seed.begin(),
                                      seed_data.seed.end());

        // Создаем хэшер с погрешностью 1 секунда
        Hasher hasher(seed_key, 1000);

        // Генерируем хэш
        auto time_hash = hasher.compute_time_hash(32);
        std::string hex_hash = Hasher::bytes_to_hex(time_hash);

        // 3. ВЫВОДИМ РЕЗУЛЬТАТ В КОНСОЛЬ
        std::cout << "✓ Hash generated successfully:" << std::endl;
        std::cout << "   Hash: " << hex_hash << std::endl;
        std::cout << "   Length: " << time_hash.size() << " bytes" << std::endl;

        // 4. ПРОВЕРЯЕМ ВАЛИДНОСТЬ
        std::cout << "\n3. Verifying hash..." << std::endl;
        bool is_valid = hasher.verify_time_hash(time_hash, 60000);
        std::cout << "   Verification: " << (is_valid ? "SUCCESS" : "FAILED")
                  << std::endl;

        std::cout << "\n=== Process completed ===" << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "\n✗ Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}