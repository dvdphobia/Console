cmake_minimum_required(VERSION 3.20)
project(ConsoleEngine VERSION 1.0.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Options
option(BUILD_SHARED_LIBS "Build shared libraries" OFF)
option(ENGINE_BUILD_EXAMPLES "Build example game" ON)
option(ENGINE_ENABLE_EDITOR "Enable editor UI for development" ON)

# ============================================
# Vendor Libraries
# ============================================

# SDL3
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST OFF CACHE BOOL "" FORCE)
add_subdirectory(vendor/sdl)

# bgfx.cmake
set(BGFX_BUILD_TOOLS OFF CACHE BOOL "" FORCE)
set(BGFX_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BGFX_INSTALL OFF CACHE BOOL "" FORCE)
set(BGFX_CUSTOM_TARGETS OFF CACHE BOOL "" FORCE)
add_subdirectory(vendor/bgfx)

# ImGui (as library)
add_library(imgui STATIC
    vendor/imgui/imgui.cpp
    vendor/imgui/imgui_demo.cpp
    vendor/imgui/imgui_draw.cpp
    vendor/imgui/imgui_tables.cpp
    vendor/imgui/imgui_widgets.cpp
    # Backend implementations
    vendor/imgui/backends/imgui_impl_sdl3.cpp
    vendor/imgui/backends/imgui_impl_sdlrenderer3.cpp
)
target_include_directories(imgui PUBLIC 
    vendor/imgui
    vendor/imgui/backends
)
target_link_libraries(imgui PUBLIC SDL3::SDL3)

# ============================================
# Engine Library
# ============================================
add_library(ConsoleEngine STATIC
    src/engine/core/Application.cpp
    src/engine/core/Window.cpp
    src/engine/core/Logger.cpp
    src/engine/core/Timer.cpp
    src/engine/input/InputManager.cpp
    src/engine/graphics/Renderer.cpp
    src/engine/graphics/ImGuiBgfx.cpp
    src/engine/graphics/ShapeRenderer.cpp
)

target_include_directories(ConsoleEngine PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/vendor/imgui
    ${CMAKE_CURRENT_SOURCE_DIR}/vendor/imgui/backends
    ${CMAKE_CURRENT_SOURCE_DIR}/vendor/bgfx/bgfx/examples/common/imgui
)

target_link_libraries(ConsoleEngine PUBLIC
    SDL3::SDL3
    bgfx
    bx
    imgui
)

# Platform-specific libraries
if(WIN32)
    target_link_libraries(ConsoleEngine PUBLIC
        opengl32
        gdi32
        user32
    )
endif()

# ============================================
# Game Framework
# ============================================
add_library(GameFramework STATIC
    src/framework/Scene.cpp
    src/framework/Entity.cpp
    src/framework/Component.cpp
    src/framework/GameLoop.cpp
    src/framework/physics/collision2d/Collider2D.cpp
    src/framework/physics/collision2d/CircleCollider2D.cpp
    src/framework/physics/collision2d/BoxCollider2D.cpp
)

target_include_directories(GameFramework PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(GameFramework PUBLIC
    ConsoleEngine
)

# ============================================
# Editor Library
# ============================================
if(ENGINE_ENABLE_EDITOR)
    add_library(Editor STATIC
        src/editor/EditorUI.cpp
    )

    target_include_directories(Editor PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/src
    )

    target_link_libraries(Editor PUBLIC
        GameFramework
    )
    
    target_compile_definitions(Editor PUBLIC ENABLE_EDITOR=1)
endif()

# ============================================
# Example Game
# ============================================
if(ENGINE_BUILD_EXAMPLES)
    add_executable(Game
        src/game/main.cpp
        src/game/Game.cpp
    )
    
    if(ENGINE_ENABLE_EDITOR)
        target_link_libraries(Game PRIVATE
            Editor
            GameFramework
        )
        target_compile_definitions(Game PRIVATE ENABLE_EDITOR=1)
    else()
        target_link_libraries(Game PRIVATE
            GameFramework
        )
    endif()
    
    # Copy assets to output directory
    add_custom_command(TARGET Game POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:Game>/assets
    )
endif()
