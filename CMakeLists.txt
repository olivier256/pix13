cmake_minimum_required(VERSION 3.16)

project(pix13 C CXX)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Infos de débogage par défaut (-g), pour le débogueur de VS Code (F5)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# build/compile_commands.json : dit à VS Code comment chaque fichier est
# compilé (chemins des #include...), pour l'analyse du code
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(MINIFB_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(MINIFB_BUILD_TESTS OFF CACHE BOOL "" FORCE)

add_subdirectory(minifb)

add_executable(pix13 pix13.c vga.c)

# Menus Mac (Cmd+W, Cmd+Q) et barre de titre, en Objective-C
if(APPLE)
    enable_language(OBJC)
    target_sources(pix13 PRIVATE macos_app.m)
    target_link_libraries(pix13 PRIVATE "-framework Cocoa")
endif()

target_compile_options(pix13 PRIVATE -Wall -Wextra)

# MiniFB lie a sa place les frameworks Apple (Cocoa, Metal...)
target_link_libraries(pix13 PRIVATE minifb)

# MiniFB contient un fichier C++ : l'edition de liens se fait en C++
set_target_properties(pix13 PROPERTIES LINKER_LANGUAGE CXX)
