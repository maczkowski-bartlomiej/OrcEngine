cmake_minimum_required(VERSION 3.25)

if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
	if(DEFINED ENV{VCPKG_ROOT} AND EXISTS "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake")
		set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake" CACHE FILEPATH "vcpkg toolchain")
	elseif(EXISTS "$ENV{HOME}/vcpkg/scripts/buildsystems/vcpkg.cmake")
		set(CMAKE_TOOLCHAIN_FILE "$ENV{HOME}/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE FILEPATH "vcpkg toolchain")
	endif()
endif()

project(OrcEngine LANGUAGES CXX)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(OrcWarnings)
include(OrcDeploy)

# Off by default in a game that adds the engine as a subfolder.
option(ORC_BUILD_TEST_PROJECT "Build TestProject demo" ${PROJECT_IS_TOP_LEVEL})

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --- Dependencies -----------------------------------------------------------
# vcpkg (vcpkg.json)
find_package(glfw3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(fmt CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(tinyxml2 CONFIG REQUIRED)
find_package(Freetype REQUIRED)
find_package(imgui CONFIG REQUIRED)
find_path(STB_INCLUDE_DIRS stb_image.h REQUIRED)

# System
find_package(OpenGL REQUIRED)

# Manually installed SDKs (cmake/FindFMOD.cmake)
find_package(FMOD REQUIRED)

# .NET CLI and hosting library (cmake/OrcDotNet.cmake)
include(OrcDotNet)

# --- OrcEngine --------------------------------------------------------------
set(ORC_ENGINE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/OrcEngine")

file(GLOB_RECURSE ORC_ENGINE_SOURCES CONFIGURE_DEPENDS
    "${ORC_ENGINE_DIR}/source/Orc/*.cpp"
    "${ORC_ENGINE_DIR}/source/Orc/*.inl"
    "${ORC_ENGINE_DIR}/include/Orc/*.hpp"
    "${ORC_ENGINE_DIR}/include/Orc/*.inl"
)

add_library(OrcEngine STATIC ${ORC_ENGINE_SOURCES})

target_include_directories(OrcEngine
    PUBLIC
        "${ORC_ENGINE_DIR}/include"
        "${ORC_ENGINE_DIR}/include/Orc"
    PRIVATE
        "${ORC_ENGINE_DIR}/source/Orc"
)

target_include_directories(OrcEngine SYSTEM PRIVATE "${STB_INCLUDE_DIRS}")

target_link_libraries(OrcEngine
    PUBLIC
        glm::glm
        fmt::fmt
        imgui::imgui
    PRIVATE
        FMOD::Studio
        FMOD::Core
        glfw
        glad::glad
        spdlog::spdlog
        tinyxml2::tinyxml2
        Freetype::Freetype
        OpenGL::GL
        DotNet::Nethost
)

# CMAKE_CXX_STANDARD holds only for this folder, and a game compiles the engine's headers.
target_compile_features(OrcEngine PUBLIC cxx_std_20)

# PUBLIC: Core/Platform.hpp (a public header) branches on ORC_DEBUG, so the engine and
# every consumer must agree on it. Every config without it counts as release.
target_compile_definitions(OrcEngine
    PUBLIC
        $<$<CONFIG:Debug>:ORC_DEBUG>
        FMT_USE_OPTIMIZE_PRAGMA=0
)

target_precompile_headers(OrcEngine PRIVATE "${ORC_ENGINE_DIR}/include/Orc/OrcPch.hpp")
target_compile_options(OrcEngine
    PUBLIC
        $<$<CXX_COMPILER_ID:MSVC>:/Zc:preprocessor>
)
orc_enable_warnings(OrcEngine)

# --- TestProject ------------------------------------------------------------
if(ORC_BUILD_TEST_PROJECT)
    set(TEST_PROJECT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/TestProject")

    file(GLOB_RECURSE TEST_PROJECT_SOURCES CONFIGURE_DEPENDS
        "${TEST_PROJECT_DIR}/source/*.cpp"
        "${TEST_PROJECT_DIR}/include/*.hpp"
    )

    add_executable(TestProject ${TEST_PROJECT_SOURCES})

    target_include_directories(TestProject PRIVATE "${TEST_PROJECT_DIR}/include")
    target_link_libraries(TestProject PRIVATE OrcEngine)
    orc_enable_warnings(TestProject)

    orc_deploy(TestProject
        SCRIPTS TestProject/TestProject.Scripts/TestProject.Scripts.csproj
        ASSETS TestProject/assets
    )
endif()
