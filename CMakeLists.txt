cmake_minimum_required(VERSION 3.20)
project(ratelimiter CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(core_lib STATIC
    src/server/connectionpool.cpp
    src/server/server.cpp
)

target_include_directories(core_lib PUBLIC src)

add_executable(main src/main.cpp)
target_link_libraries(main PRIVATE core_lib)

enable_testing()
add_executable(tests tests/connectionpool_test.cpp)
target_link_libraries(tests PRIVATE core_lib)

add_test(NAME RunTests COMMAND tests)