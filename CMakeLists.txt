cmake_minimum_required(VERSION 3.16)
project(SistemAnggotaHimpunanKenegaraan LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(keanggotaan
    benua.cpp
    negara.cpp
    organisasi.cpp
    keanggotaan.cpp
)
target_include_directories(keanggotaan PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

add_executable(kenegaraan main.cpp)
target_link_libraries(kenegaraan PRIVATE keanggotaan)

include(CTest)
if(BUILD_TESTING)
    add_executable(uji_mll tests/uji_mll.cpp)
    target_link_libraries(uji_mll PRIVATE keanggotaan)
    add_test(NAME operasi_mll COMMAND uji_mll)
endif()
