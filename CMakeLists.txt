cmake_minimum_required(VERSION 3.16)
project(native_webgpu_samples)

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Default build type if not specified
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type (Debug or Release)" FORCE)
endif()

message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

# Check if we're building with Emscripten
if(EMSCRIPTEN)
    message(STATUS "Building with Emscripten")

    # Set output suffix (.html)
    set(CMAKE_EXECUTABLE_SUFFIX ".html")

    # Common Emscripten flags
    set(EM_FLAGS "-sUSE_WEBGPU=1 -sALLOW_MEMORY_GROWTH=1 -sFORCE_FILESYSTEM=1")

    # Debug-specific flags
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        message(STATUS "Emscripten Debug build enabled")
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${EM_FLAGS} -sASSERTIONS=2 -gsource-map --source-map-base http://localhost:8080/")
        set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${EM_FLAGS} -sASSERTIONS=2 -gsource-map --source-map-base http://localhost:8080/")
    else()
        message(STATUS "Emscripten Release build enabled")
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${EM_FLAGS} -O3 -DNDEBUG")
        set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${EM_FLAGS} -O3 -DNDEBUG")
    endif()

else()
    message(STATUS "Building for native platform (not Emscripten)")

    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        add_compile_definitions(DEBUG)
    else()
        add_compile_definitions(NDEBUG)
    endif()
endif()

# Define the executable
add_executable(main main.cpp)
