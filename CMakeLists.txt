cmake_minimum_required(VERSION 3.16)
project(native_webgpu_samples)

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Check if we're building with Emscripten
if(EMSCRIPTEN)
    message(STATUS "Building with Emscripten")
    
    # Use the newer Dawn WebGPU port
    # Set output to .html
    set(CMAKE_EXECUTABLE_SUFFIX ".html")
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} --use-port=emdawnwebgpu")
    
else()
    message(STATUS "Building for native platform (not Emscripten)")
endif()

# Define the executable
add_executable(${PROJECT_NAME} main.cpp)