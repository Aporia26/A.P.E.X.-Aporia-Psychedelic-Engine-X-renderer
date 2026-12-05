cmake_minimum_required(VERSION 3.22)
project(APEX_Editor VERSION 1.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# =========================================================================
#  PERFORMANCE & COMPILER CONFIGURATIONS
# =========================================================================
add_compile_definitions(GLFW_INCLUDE_NONE)
add_compile_definitions(GLFW_INCLUDE_NONE SPDLOG_ACTIVE_LEVEL=0)

if(NOT MSVC)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -Wl,-subsystem,console")
else()
    add_compile_options(/MP)
endif()


# Forces the final executable binary directly into your main project workspace folder
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")

# =========================================================================
#  CENTRALIZED ECOSYSTEM LOCATION MAPPING
# =========================================================================
set(GRAPHICS_ROOT "C:/Developer")
set(DEVELOPER_SRC_DIR "${GRAPHICS_ROOT}/src")
set(DEVELOPER_INC_DIR "${GRAPHICS_ROOT}/include")
set(DEVELOPER_LIB_DIR "${GRAPHICS_ROOT}/lib")
set(DEVELOPER_BIN_DIR "${GRAPHICS_ROOT}/bin")

# =========================================================================
#  AUTOMATED MULTI-STAGE SOURCE CODE TRACKING
# =========================================================================
# 1. Automatically scans your entire src directory structure recursively
file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS
    "src/*.cpp"
    "src/*.hpp"
    "src/*.h"
    "src/*.c"
)

# 2. Centralized ImGui Source Files (Docking Branch Layout)
set(IMGUI_SOURCES
    "${DEVELOPER_SRC_DIR}/imgui/imgui.cpp"
    "${DEVELOPER_SRC_DIR}/imgui/imgui_draw.cpp"
    "${DEVELOPER_SRC_DIR}/imgui/imgui_tables.cpp"
    "${DEVELOPER_SRC_DIR}/imgui/imgui_widgets.cpp"
    "${DEVELOPER_SRC_DIR}/imgui/backends/imgui_impl_glfw.cpp"
    "${DEVELOPER_SRC_DIR}/imgui/backends/imgui_impl_opengl3.cpp"
)

# 3. Centralized Glad Loader file
set(GLAD_SOURCE "${DEVELOPER_SRC_DIR}/glad.c")

# =========================================================================
#  CONSTRUCT UNIFIED STANDALONE EXECUTABLE
# =========================================================================

add_executable(${PROJECT_NAME}
    ${PROJECT_SOURCES}
    ${IMGUI_SOURCES}
    ${GLAD_SOURCE}
    "assets/res/app.rc"
)

set_source_files_properties("${GLAD_SOURCE}" ${IMGUI_SOURCES} PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
target_precompile_headers(${PROJECT_NAME} PRIVATE "src/app/pch.h")


# =========================================================================
#  TARGET INCLUDE & LINK DIRECTORIES
# =========================================================================
target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
    "${CMAKE_CURRENT_SOURCE_DIR}/vendor"
    "${DEVELOPER_INC_DIR}"
    "${DEVELOPER_INC_DIR}/imgui"
    "${DEVELOPER_INC_DIR}/imgui/backends"
)

target_link_directories(${PROJECT_NAME} PRIVATE
    "${DEVELOPER_LIB_DIR}"
)

# =========================================================================
#  THE LINKER STACK (OpenGL, ImGui, OpenAL, Assimp)
# =========================================================================
set(WINDOWS_DRIVERS gdi32 user32 kernel32 shell32 winmm)
set(CORE_GRAPHICS glfw3 opengl32 assimp)
set(AUDIO_ENGINE OpenAL32)

target_link_libraries(${PROJECT_NAME} PRIVATE
    ${CORE_GRAPHICS}
    ${AUDIO_ENGINE}
    ${WINDOWS_DRIVERS}
)

# =========================================================================
#  AUTO-COPY RUNTIME DLLs NEXT TO THE EXECUTABLE
# =========================================================================
file(GLOB RUNTIME_DLLS
    "${DEVELOPER_BIN_DIR}/*.dll"
    "${DEVELOPER_LIB_DIR}/*.dll"
)

if(RUNTIME_DLLS)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${RUNTIME_DLLS}
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
        COMMENT "Copying runtime DLLs next to ${PROJECT_NAME}.exe..."
    )
endif()

message(STATUS "Build configured cleanly at Root Workspace. Output: ${PROJECT_NAME}.exe")
