# Native WebGPU Samples

A simple repository with C++ WebGPU examples using Emscripten.

## Prerequisites

- **Emscripten SDK**: Download from https://emscripten.org/docs/getting_started/downloads.html
- **CMake**: Version 3.16 or higher

## Building

```bash
mkdir -p build
cd build
emcmake cmake ..
make
```

## Running

The build creates `native_webgpu_samples.js` and `native_webgpu_samples.html` files. To run:

```bash
# From the build directory
python3 -m http.server 8000
# Open http://localhost:8000/native_webgpu_samples.html
```

## Project Structure


```
├── CMakeLists.txt    # CMake configuration
├── main.cpp         # Main source file
└── README.md        # This file
```

## VS Code: Fixing Include Path Issues

When using Emscripten and WebGPU, VS Code may not recognize system headers like:

- `<emscripten.h>`
- `<emscripten/html5.h>`
- `<emscripten/html5_webgpu.h>`
- `<webgpu/webgpu_cpp.h>`

To solve this, you need to add Emscripten's include directories to your `.vscode/c_cpp_properties.json`.

### How to Find Emscripten's Include Paths

You can use the following commands to discover the correct include paths:

1. `emcc --show-include-paths`
	- **Purpose:** Intended to print Emscripten's default include paths.
	- **Why it may not work:** This command requires at least one input file. If run without arguments, it errors out with "no input files".

2. `emcc -v`
	- **Purpose:** Shows Emscripten version and some environment info, but does **not** list include paths.

3. `emcc -E -x c++ - -v < /dev/null`
	- **Purpose:** Runs the preprocessor in verbose mode, printing the full include search path list.
	- **Why it works:** This command simulates preprocessing an empty C++ file, so the compiler prints all directories it searches for headers. This is the most reliable way to get the actual include paths used by Emscripten.

### Example Output

You should see output like:

```
#include <...> search starts here:
/opt/homebrew/Cellar/emscripten/4.0.15/libexec/cache/sysroot/include
/opt/homebrew/Cellar/emscripten/4.0.15/libexec/cache/sysroot/include/compat
/opt/homebrew/Cellar/emscripten/4.0.15/libexec/cache/sysroot/include/fakesdl
/opt/homebrew/Cellar/emscripten/4.0.15/libexec/cache/sysroot/include/webgpu
```

### How to Fix in VS Code

Add these paths to the `includePath` array in `.vscode/c_cpp_properties.json`:

```
"includePath": [
	 "${workspaceFolder}/**",
	 "/opt/homebrew/Cellar/emscripten/4.0.15/libexec/cache/sysroot/include",
	 "/opt/homebrew/Cellar/emscripten/4.0.15/libexec/cache/sysroot/include/compat",
	 "/opt/homebrew/Cellar/emscripten/4.0.15/libexec/cache/sysroot/include/fakesdl",
	 "/opt/homebrew/Cellar/emscripten/4.0.15/libexec/cache/sysroot/include/webgpu"
]
```

This will enable VS Code IntelliSense to find Emscripten and WebGPU headers.



### devContainer test

To test if devcontainer environment works, run this commands bellow:


```bash
emcc --version
em++ --version
emrun --version
```

```bash
echo '#include <emscripten.h> \
int main() { EM_ASM({ console.log("Hello from WASM!"); }); return 0; }' > test.cpp

emcc test.cpp -o test.html
```


## experimental command

```bash
em++ main.cpp -o main.html -sUSE_WEBGPU=1 -sASSERTIONS=1 -sALLOW_MEMORY_GROWTH=1 -sFORCE_FILESYSTEM=1
```

rm -rf build/* && \
emcmake cmake -S . -B build && \
cd build && \
make