#include <emscripten.h>
#include <emscripten/html5.h>
#include <emscripten/html5_webgpu.h>
#include <webgpu/webgpu_cpp.h>

#include <iostream>
#include <cstdio>
#include <memory>

int main() {
    std::cout << "Hello, WebGPU World!" << std::endl;
}