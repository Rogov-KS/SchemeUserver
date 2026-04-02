cmake_minimum_required(VERSION 3.20)
project(SchemeUserver LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(SCHEMEUSERVER_FETCH_USERVER "Download userver with FetchContent" OFF)

if(SCHEMEUSERVER_FETCH_USERVER)
    include(FetchContent)

    # Keep userver footprint small for this mini project.
    set(USERVER_FEATURE_GRPC OFF CACHE BOOL "" FORCE)
    set(USERVER_FEATURE_MONGODB OFF CACHE BOOL "" FORCE)
    set(USERVER_FEATURE_POSTGRESQL OFF CACHE BOOL "" FORCE)
    set(USERVER_FEATURE_REDIS OFF CACHE BOOL "" FORCE)
    set(USERVER_FEATURE_TESTSUITE OFF CACHE BOOL "" FORCE)
    set(USERVER_FEATURE_UTEST OFF CACHE BOOL "" FORCE)
    set(USERVER_FEATURE_CLICKHOUSE OFF CACHE BOOL "" FORCE)
    set(USERVER_BUILD_TESTS OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(
        userver
        GIT_REPOSITORY https://github.com/userver-framework/userver.git
        GIT_TAG v2.8
    )

    FetchContent_MakeAvailable(userver)
else()
    find_package(userver COMPONENTS core REQUIRED)
endif()

userver_setup_environment()

add_executable(
    scheme-userver
    backend/main.cpp
    backend/handlers/health_handler.cpp
    backend/handlers/scheme_handler.cpp
)

add_library(
    scheme-runtime-lib
    backend/scheme/scheme_runtime.cpp
    backend/scheme/tokenizer.cpp
    backend/scheme/parser.cpp
    backend/scheme/eval.cpp
)

target_include_directories(scheme-runtime-lib PUBLIC backend backend/scheme)

target_include_directories(scheme-userver PRIVATE backend)
target_link_libraries(scheme-userver PRIVATE userver::core scheme-runtime-lib)
