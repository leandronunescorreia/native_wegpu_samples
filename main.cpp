#include <emscripten.h>
#include <emscripten/html5.h>
#include <emscripten/html5_webgpu.h>
#include <webgpu/webgpu_cpp.h>

#include <iostream>
#include <cstdio>
#include <memory>

void adapterCallback(
    WGPURequestAdapterStatus status,
    WGPUAdapter cAdapter,
    const char* message,
    void* data) {

    wgpu::Adapter* adapter = static_cast<wgpu::Adapter*>(data);
    if (!adapter) {
        std::cout << "Adapter acquired successfully." << std::endl;
        exit(1);
    }

    if (status == WGPURequestAdapterStatus_Success) {
        std::cout << "Adapter acquired successfully." << std::endl;
        adapter = reinterpret_cast<wgpu::Adapter*>(&cAdapter);
    } else {
        std::cerr << "Failed to acquire adapter: " << (message ? message : "No message") << std::endl;
        exit(1);
    }

}

void deviceCallback(WGPURequestDeviceStatus status, 
    WGPUDevice cDevice, const char* message, void* data) {
    
    wgpu::Device* device = static_cast<wgpu::Device*>(data);
    if (!device) {
        std::cout << "Device acquired successfully." << std::endl;
        exit(1);
    }

    if (status == WGPURequestDeviceStatus_Success) {
        std::cout << "Device acquired successfully." << std::endl;
        device = reinterpret_cast<wgpu::Device*>(&cDevice);
    } else {
        std::cerr << "Failed to acquire device: " << (message ? message : "No message") << std::endl;
        exit(1);
    }
}

int main() {
    auto instance = wgpu::CreateInstance();
    wgpu::Adapter adapter = {};
    wgpu::Device device = {};

    wgpu::RequestAdapterOptions options = {};
    options.powerPreference = wgpu::PowerPreference::HighPerformance;

    instance.RequestAdapter(&options, adapterCallback, &adapter);

    adapter.RequestDevice(nullptr, deviceCallback, &device);


    return 0;
}