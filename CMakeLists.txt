cmake_minimum_required(VERSION 3.16)

project(TelemetryFileStorage
    VERSION 1.0
    LANGUAGES CXX
)

add_executable(telemetry_file_storage
    src/main.cpp
    src/TelemetryRecord.cpp
    src/TelemetryParser.cpp
    src/TelemetryStorage.cpp
)

target_include_directories(telemetry_file_storage
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(telemetry_file_storage
    PRIVATE
    cxx_std_20   
)

set_target_properties(telemetry_file_storage
    PROPERTIES
    CXX_EXTENSIONS OFF
)

if(MSVC)
    target_compile_options(telemetry_file_storage
        PRIVATE
        /w4
        /permissive-
    )
else()
    target_compile_options(telemetry_file_storage
        PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wshadow
    )
endif()