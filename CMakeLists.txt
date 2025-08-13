cmake_minimum_required(VERSION 3.16)

project(game)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
set(FETCHCONTENT_QUIET NO)

set(RAYLIB_VERSION 5.5)
FetchContent_Declare(
    raylib
    DOWNLOAD_EXTRACT_TIMESTAMP OFF
    URL https://github.com/raysan5/raylib/archive/refs/tags/${RAYLIB_VERSION}.tar.gz
)

set(RAYGUI_VERSION 4.0)
FetchContent_Declare(
    raygui
    DOWNLOAD_EXTRACT_TIMESTAMP OFF
    URL https://github.com/raysan5/raygui/archive/refs/tags/${RAYGUI_VERSION}.tar.gz
)

FetchContent_MakeAvailable(raylib raygui)

include_directories(${raygui_SOURCE_DIR}/src)

set(SOURCES
    src/main.cpp
    src/game.cpp

    src/raygui.c
)

add_executable(${PROJECT_NAME} ${SOURCES})

set_property(TARGET ${PROJECT_NAME} PROPERTY CXX_STANDARD 20)
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra)
endif()

target_include_directories(${PROJECT_NAME} PRIVATE ./src)

if(EMSCRIPTEN)
    set_target_properties(${PROJECT_NAME} PROPERTIES SUFFIX ".html")
    target_link_options(${PROJECT_NAME} PRIVATE
        "SHELL:-s USE_GLFW=3"
        "SHELL:-s ASSERTIONS=1"
        "SHELL:-s WASM=1"
        "SHELL:-s ASYNCIFY"
        "SHELL:-s GL_ENABLE_GET_PROC_ADDRESS=1"
        "SHELL:-s --preload-file ${CMAKE_CURRENT_SOURCE_DIR}/assets@/assets"
        "SHELL:--shell-file ${CMAKE_CURRENT_SOURCE_DIR}/src/shell.html"
    )

    add_custom_command(
        TARGET game POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E rename game.html index.html
    )
endif()

target_link_libraries(${PROJECT_NAME} PUBLIC raylib)
