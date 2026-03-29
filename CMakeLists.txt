cmake_minimum_required(VERSION 3.16)

project(raytracer
    VERSION 0.1.0
    LANGUAGES CXX
)

# ---- Options ----
option(USE_CUDA "Enable CUDA renderer" ON)
option(USE_SDL "Enable SDL viewer" OFF)
option(USE_OMP "Enable OpenMP" OFF)
option(DEBUG "Enable Unit Tests" OFF)

# ---- C++ standard ----
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# =========================================================
# ---- Core library (shared between app and tests) ----
# =========================================================

set(CORE_SOURCES)

if (USE_CUDA AND NOT DEBUG AND NOT USE_OMP)
    enable_language(CUDA)

    set(CMAKE_CUDA_STANDARD 17)
    set(CMAKE_CUDA_STANDARD_REQUIRED ON)

    list(APPEND CORE_SOURCES src/view_gpu.cu)

    add_compile_definitions(USE_CUDA)
    message(STATUS "CUDA enabled")
else()
    list(APPEND CORE_SOURCES src/view_cpu.cpp)
    message(STATUS "CUDA disabled: CPU renderer")
endif()

add_library(raytracer_core ${CORE_SOURCES})

target_include_directories(raytracer_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# CUDA-specific settings for the library
if (USE_CUDA)
    set_target_properties(raytracer_core PROPERTIES
        CUDA_SEPARABLE_COMPILATION ON
    )

    target_compile_options(raytracer_core PRIVATE
        $<$<COMPILE_LANGUAGE:CUDA>:-Xcudafe "--diag_suppress=declared_but_not_referenced">
        $<$<COMPILE_LANGUAGE:CUDA>:-diag-suppress 20054>
    )
endif()

# =========================================================
# ---- Main executable ----
# =========================================================

add_executable(raytracer src/main.cpp)

target_link_libraries(raytracer PRIVATE raytracer_core)

target_include_directories(raytracer PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# ---- SDL (optional) ----
if (USE_SDL)
    find_package(PkgConfig)
    if (PkgConfig_FOUND)
        pkg_check_modules(SDL2 sdl2)
        pkg_check_modules(SDL2_TTF SDL2_ttf)
    endif()

    if (SDL2_FOUND AND SDL2_TTF_FOUND)
        message(STATUS "SDL2 found: enabling viewer")

        target_compile_definitions(raytracer PRIVATE USE_SDL)

        target_include_directories(raytracer PRIVATE
            ${SDL2_INCLUDE_DIRS}
            ${SDL2_TTF_INCLUDE_DIRS}
        )

        target_link_libraries(raytracer PRIVATE
            ${SDL2_LIBRARIES}
            ${SDL2_TTF_LIBRARIES}
        )
    else()
        message(WARNING "SDL2 not found: building without viewer")
    endif()
endif()

# ---- OpenMP (optional) ----
if (USE_OMP)
    find_package(OpenMP REQUIRED)
    if(OpenMP_CXX_FOUND)
        target_link_libraries(raytracer_core PUBLIC OpenMP::OpenMP_CXX)
        target_compile_options(raytracer_core PUBLIC ${OpenMP_CXX_FLAGS})
        target_link_options(raytracer_core PUBLIC ${OpenMP_CXX_FLAGS})
        target_compile_definitions(raytracer_core PUBLIC USE_OMP)
    endif()
endif()

# =========================================================
# ---- Unit Tests ----
# =========================================================

if(DEBUG)
    enable_testing()

    add_executable(raytracer_tests
        tests/main.cpp
        tests/test_plane.cpp
        tests/test_sphere.cpp
        tests/test_vector.cpp

        tests/test_hit.cpp

        src/view_cpu.cpp
    )

    target_link_libraries(raytracer_tests PRIVATE raytracer_core)

    target_include_directories(raytracer_tests PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    )

    add_test(NAME raytracer_tests COMMAND raytracer_tests)
endif()

# =========================================================
# ---- Warnings ----
# =========================================================


if(DEBUG)
target_compile_options(raytracer_tests PRIVATE -Wall -Wextra -Wno-missing-field-initializers)
else()
target_compile_options(raytracer PRIVATE -Wall -Wextra)
endif()

