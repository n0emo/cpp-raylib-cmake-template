# C++ Raylib CMake Template

This templates includes:

- Raylib 5.5
- Raygui 4.0

Which are pulled using CMake 3.11's FetchContend.

## Supported platforms

- Linux
- MacOS
- HTML5 (via [Emscripten](https://emscripten.org/))

## Quick start

1. Clone this repo
2. Configure CMake
```console
cmake -S . -B build
```
3. Build
```console
cmake --build build
```
4. Run
```console
./build/game
```

## Using justfile

This template includes [Just](https://github.com/casey/just) recipe file to do
common tasks.

```console
$ just
Available recipes:
    build *args                 # Run CMake build
    clean                       # Remove build artifacts
    configure *args             # Configure CMake cache using default compiler in debug mode
    configure-release *args     # Configure CMake cache using default compiler in release mode
    configure-web *args         # Configure CMake cache using emscripten in debug mode
    configure-web-release *args # Configure CMake cache using emscripten in release mode
    format                      # Format source files using clang-format
    publish                     # Publish game for desktop platform
    publish-web                 # Publish game for web platform
    run                         # Build and run desktop game
    serve                       # Serve build directory using Python HTTP server
```
