cmake_minimum_required(VERSION 3.12)
project(RedisCppClient VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Поиск зависимостей
find_package(PkgConfig REQUIRED)

# Поиск hiredis
pkg_check_modules(HIREDIS REQUIRED hiredis)

# Поиск OpenSSL
find_package(OpenSSL REQUIRED)

# Проверка поддержки SSL в hiredis
include(CheckSymbolExists)
check_symbol_exists(redisConnectSSL "hiredis/hiredis.h" HAVE_REDIS_SSL)
if(NOT HAVE_REDIS_SSL)
    message(WARNING "hiredis does not have SSL support. SSL connections will not be available.")
endif()

# Основная библиотека
add_library(RedisClient 
    src/RedisClient.cpp
    src/RedisException.cpp
    src/RedisSSL.cpp
)

target_include_directories(RedisClient
    PUBLIC 
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(RedisClient
    PUBLIC 
        ${HIREDIS_LIBRARIES}
        OpenSSL::SSL
        OpenSSL::Crypto
)

target_include_directories(RedisClient
    PUBLIC 
        ${HIREDIS_INCLUDE_DIRS}
)

# Основное приложение
add_executable(redis_example src/main.cpp)
target_link_libraries(redis_example RedisClient)

# Тесты
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# Информация о сборке
message(STATUS "OpenSSL version: ${OPENSSL_VERSION}")
message(STATUS "hiredis SSL support: ${HAVE_REDIS_SSL}")