cmake_minimum_required(VERSION 3.16)
project(native_webgpu_samples)

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Check if we're building with Emscripten
if(EMSCRIPTEN)
    message(STATUS "Building with Emscripten")
    # Set output to .html
    set(CMAKE_EXECUTABLE_SUFFIX ".html")
    # Add required Emscripten flags
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -sUSE_WEBGPU=1 -sASSERTIONS=1 -sALLOW_MEMORY_GROWTH=1 -sFORCE_FILESYSTEM=1")
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -sUSE_WEBGPU=1 -sASSERTIONS=1 -sALLOW_MEMORY_GROWTH=1 -sFORCE_FILESYSTEM=1")
    
else()
    message(STATUS "Building for native platform (not Emscripten)")
endif()

# Define the executable
add_executable(main main.cpp)