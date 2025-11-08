cmake_minimum_required(VERSION 3.26)

project(CTJSON
		VERSION 0.1.0
		LANGUAGES CXX
)

# Enable both C and C++ - we'll prefer C++26 and offer optional C23 features
project(CTJSON
	VERSION 0.1.0
	LANGUAGES C CXX
)

# Require C++26
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Prefer C23 for C sources when enabled
set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Default to Release if not specified
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
	message(STATUS "Setting build type to 'Release' as none was specified.")
	set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Build type" FORCE)
endif()

# Helpful CMake options
option(CTJSON_ENABLE_TESTS "Enable building tests" ON)
option(CTJSON_BUILD_EXAMPLES "Build example/demo executable" ON)

option(CTJSON_ENABLE_C23 "Enable checks and flags for C23 features (e.g. #embed)" ON)

# Enable compile commands for editors/clang tooling
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Compiler warnings: prefer high warnings on non-MSVC compilers
if(MSVC)
	add_compile_options(/W4 /permissive-)
else()
	add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Primary executable (default demo). If you have a library split later, create a library target and link it here.
if(EXISTS "${CMAKE_SOURCE_DIR}/src/main.cpp" AND CTJSON_BUILD_EXAMPLES)
	add_executable(CTJSON
		src/main.cpp
	)

	target_include_directories(CTJSON PRIVATE
		${CMAKE_SOURCE_DIR}/src
	)

	target_compile_features(CTJSON PRIVATE cxx_std_26)
endif()

if(CTJSON_ENABLE_TESTS)
	enable_testing()
	# Tests can be added here (e.g., using FetchContent to bring in a test framework)
endif()
