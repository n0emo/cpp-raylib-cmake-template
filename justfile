py := if os_family() == "windows" { "py" } else { "python3" }

[private]
@default:
    just --list

# Configure CMake cache using default compiler in debug mode
configure *args:
    cmake -S . -B build -G Ninja {{ args }}

# Configure CMake cache using default compiler in release mode
@configure-release *args:
    just configure -DCMAKE_BUILD_TYPE=Release {{ args }}

# Configure CMake cache using emscripten in debug mode
configure-web *args:
    emcmake cmake -S . -B build -G Ninja -DPLATFORM=Web {{ args }}

# Configure CMake cache using emscripten in release mode
@configure-web-release *args:
    just configure-web -DCMAKE_BUILD_TYPE=Release {{ args }}

# Serve build directory using Python HTTP server
serve:
    {{ py }} -m http.server -d build

# Run CMake build
build *args:
    cmake --build build {{ args }}

# Build and run desktop game
run: build
    ./build/game

# Publish game for desktop platform
publish: clean configure build
    mkdir -p dist
    cp -r assets dist/
    cp build/game dist/

# Publish game for web platform
publish-web: clean configure-web build
    mkdir -p dist
    cp build/game.js build/game.wasm build/game.data build/index.html dist/

# Format source files using clang-format
format:
    find src -type f \
        \( -name "*.cpp" -o -name "*.hpp" -o -name "*.h" -o -name "*.c" \) -print0 \
        | xargs -0 clang-format -i
# Remove build artifacts
clean:
    rm -rf build
    rm -rf dist
