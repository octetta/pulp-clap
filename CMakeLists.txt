cmake_minimum_required(VERSION 3.14)
project(pulp-clap LANGUAGES C CXX)

# Suppress FetchContent timestamp warning (CMP0135)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

include(FetchContent)

# 1. Fetch CLAP Headers
FetchContent_Declare(
    clap
    GIT_REPOSITORY https://github.com/free-audio/clap.git
    GIT_TAG        main
)
FetchContent_MakeAvailable(clap)

# 2. Fetch SKRED API Archive
# Using 0.56.11 as the expected next release version
set(SKRED_VERSION "0.56.11")

# Change this if you are compiling on macOS/Windows
set(SKRED_PLATFORM_ASSET "skred-${SKRED_VERSION}-maxed-linux-x86_64.tar.gz")

option(USE_LOCAL_PULP "Use local pulp repo instead of downloading release" OFF)

if(USE_LOCAL_PULP)
    set(SKRED_ROOT "${CMAKE_SOURCE_DIR}/../pulp/parts/dist/linux-x86_64/skred-${SKRED_VERSION}-maxed")
else()
    FetchContent_Declare(
        skred_api
        URL "https://github.com/octetta/pulp/releases/download/v${SKRED_VERSION}/${SKRED_PLATFORM_ASSET}"
    )
    FetchContent_MakeAvailable(skred_api)
    set(SKRED_ROOT "${skred_api_SOURCE_DIR}")
endif()

# 3. Create Plugin Shared Library
add_library(pulp-clap SHARED src/plugin.c)

# CLAP plugins must have the .clap extension
set_target_properties(pulp-clap PROPERTIES
    PREFIX ""
    SUFFIX ".clap"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)

# 6. Add utility script for generating Opcode Chart
add_executable(dump_params utils/dump_params.c)
target_include_directories(dump_params PRIVATE
    ${SKRED_ROOT}/include
)
target_link_directories(dump_params PRIVATE
    ${SKRED_ROOT}/lib
)
target_link_libraries(dump_params PRIVATE api m)

target_include_directories(pulp-clap PRIVATE 
    ${clap_SOURCE_DIR}/include
    ${SKRED_ROOT}/include
)

# 7. Extract Documentation
add_custom_command(
    TARGET pulp-clap POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
    "${SKRED_ROOT}/include/skred/SKODE_DOCS.md"
    "${CMAKE_BINARY_DIR}/SKODE_DOCS.md"
    COMMENT "Extracting SKODE_DOCS.md to build directory..."
)

# We link the static libapi.a
find_library(SKRED_LIB NAMES libapi.a api PATHS ${SKRED_ROOT}/lib ${SKRED_ROOT}/lib64 NO_DEFAULT_PATH)

if(NOT SKRED_LIB AND USE_LOCAL_PULP)
    message(FATAL_ERROR "Could not find libapi.a in local pulp repo. Did you run 'make -C ../pulp/parts dist-api'?")
endif()

# Link ALSA, Math, Pthread which Skred requires on Linux
target_link_libraries(pulp-clap PRIVATE 
    ${SKRED_LIB}
    asound
    m
    pthread
)
