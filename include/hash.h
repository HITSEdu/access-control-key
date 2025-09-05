#ifndef HASH_H
#define HASH_H

#include <vector>
#include <string>
#include <cstdint>

class Hasher {
public:
    /**
     * Конструктор класса Hasher
     * @param secret_key Секретный ключ для HMAC вычислений
     * @param time_tolerance_ms Временной допуск в миллисекундах для временных слотов
     * @throws std::invalid_argument если secret_key пуст
     */
    Hasher(const std::vector<uint8_t>& secret_key, uint64_t time_tolerance_ms);

    /**
     * Деструктор - безопасно очищает секретный ключ из памяти
     */
    ~Hasher();

    /**
     * Вычисляет временной хеш на основе текущего времени
     * @param output_length Длина выходного хеша в байтах
     * @return Вектор байтов с вычисленным хешем
     */
    std::vector<uint8_t> compute_time_hash(size_t output_length);

    /**
     * Проверяет временной хеш с учетом возможного временного дрейфа
     * @param expected_hash Ожидаемый хеш для проверки
     * @param max_time_drift_ms Максимальный допустимый временной дрейф в миллисекундах
     * @return true если хеш верен, false в противном случае
     */
    bool verify_time_hash(const std::vector<uint8_t>& expected_hash, 
                         uint64_t max_time_drift_ms);

    /**
     * Генерирует криптографически безопасный случайный ключ
     * @param length Длина ключа в байтах
     * @return Вектор байтов со случайным ключом
     * @throws std::runtime_error если не удалось сгенерировать случайные данные
     */
    static std::vector<uint8_t> generate_random_key(size_t length);

    /**
     * Конвертирует байты в hex-строку
     * @param bytes Вектор байтов для конвертации
     * @return Hex-строка
     */
    static std::string bytes_to_hex(const std::vector<uint8_t>& bytes);

    /**
     * Конвертирует hex-строку в байты
     * @param hex Hex-строка для конвертации
     * @return Вектор байтов
     */
    static std::vector<uint8_t> hex_to_bytes(const std::string& hex);

    /**
     * Безопасно очищает данные из памяти (заполняет нулями)
     * @param data Данные для очистки
     */
    static void secure_erase(std::vector<uint8_t>& data);

    /**
     * Безопасно очищает строку из памяти (заполняет нулями)
     * @param data Строка для очистки
     */
    static void secure_erase(std::string& data);

private:
    std::vector<uint8_t> secret_key_;
    uint64_t time_tolerance_ms_;

    /**
     * Получает текущее время в миллисекундах
     * @return Текущее время в миллисекундах с эпохи Unix
     */
    uint64_t get_current_time_ms() const;

    /**
     * Вычисляет текущий временной слот на основе времени и допуска
     * @return Номер текущего временного слота
     */
    uint64_t get_current_time_slot() const;

    /**
     * Конвертирует uint64_t в вектор байтов (little-endian)
     * @param value Значение для конвертации
     * @return Вектор из 8 байтов
     */
    std::vector<uint8_t> uint64_to_bytes(uint64_t value) const;

    /**
     * Вычисляет HMAC-SHA256 для данных
     * @param data Данные для хеширования
     * @param output_length Желаемая длина выходного хеша
     * @return Вектор байтов с HMAC-SHA256 хешем
     * @throws std::runtime_error если вычисление HMAC не удалось
     */
    std::vector<uint8_t> compute_hmac_sha256(const std::vector<uint8_t>& data, 
                                            size_t output_length) const;
};

#endif // HASH_H