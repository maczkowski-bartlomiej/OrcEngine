# FindFMOD.cmake
#
# Locates the FMOD Engine SDK (Core + Studio API). The SDK must be downloaded
# manually from https://www.fmod.com/download (its licence prevents distribution
# through package managers).
#
# Point CMake at the SDK root (the directory that contains "api/") with either:
#   -DFMOD_ROOT=/path/to/fmodstudioapi<ver>linux      (cache variable, e.g. CMakeUserPresets.json)
#   export FMOD_ROOT=/path/to/fmodstudioapi<ver>linux (environment variable)
#
# Result:
#   FMOD::Core, FMOD::Studio  imported shared-library targets
#   FMOD_VERSION              e.g. "2.03.07"

set(FMOD_ROOT "${FMOD_ROOT}" CACHE PATH "Root directory of the FMOD Engine SDK (contains api/)")

set(_fmod_hints "${FMOD_ROOT}" "$ENV{FMOD_ROOT}")

if(WIN32)
    list(APPEND _fmod_hints
        "$ENV{ProgramFiles}/FMOD SoundSystem/FMOD Studio API Windows"
        "$ENV{ProgramFiles\(x86\)}/FMOD SoundSystem/FMOD Studio API Windows"
        "C:/Program Files/FMOD SoundSystem/FMOD Studio API Windows"
        "C:/Program Files (x86)/FMOD SoundSystem/FMOD Studio API Windows"
        "$ENV{USERPROFILE}/fmod"
        "$ENV{USERPROFILE}/dev/libs/cpp/fmod"
    )
    set(_fmod_arch "x64")
    set(_fmod_core_names fmod_vc fmod fmodL_vc)
    set(_fmod_studio_names fmodstudio_vc fmodstudio fmodstudioL_vc)
else()
    list(APPEND _fmod_hints
        "/opt/fmod"
        "/usr/local/fmod"
        "/usr/local/opt/fmod"
        "$ENV{HOME}/fmod"
        "$ENV{HOME}/dev/libs/cpp/fmod"
    )
    set(_fmod_arch "x86_64")
    set(_fmod_core_names fmod)
    set(_fmod_studio_names fmodstudio)
endif()

find_path(FMOD_CORE_INCLUDE_DIR
    NAMES fmod.hpp fmod_common.h fmod_errors.h
    HINTS ${_fmod_hints}
    PATH_SUFFIXES api/core/inc
)

find_path(FMOD_STUDIO_INCLUDE_DIR
    NAMES fmod_studio.hpp fmod_studio_common.h
    HINTS ${_fmod_hints}
    PATH_SUFFIXES api/studio/inc
)

find_library(FMOD_CORE_LIBRARY
    NAMES ${_fmod_core_names}
    HINTS ${_fmod_hints}
    PATH_SUFFIXES api/core/lib/${_fmod_arch}
)

find_library(FMOD_STUDIO_LIBRARY
    NAMES ${_fmod_studio_names}
    HINTS ${_fmod_hints}
    PATH_SUFFIXES api/studio/lib/${_fmod_arch}
)

if(WIN32)
    find_file(FMOD_CORE_DLL
        NAMES fmod.dll fmodL.dll
        HINTS ${_fmod_hints}
        PATH_SUFFIXES api/core/lib/${_fmod_arch}
    )

    find_file(FMOD_STUDIO_DLL
        NAMES fmodstudio.dll fmodstudioL.dll
        HINTS ${_fmod_hints}
        PATH_SUFFIXES api/studio/lib/${_fmod_arch}
    )
endif()

# FMOD_VERSION is encoded as 0xaaaabbcc -> aaaa.bb.cc
if(FMOD_CORE_INCLUDE_DIR AND EXISTS "${FMOD_CORE_INCLUDE_DIR}/fmod_common.h")
    file(STRINGS "${FMOD_CORE_INCLUDE_DIR}/fmod_common.h" _fmod_version_line
        REGEX "^#define[ \t]+FMOD_VERSION[ \t]+0x[0-9A-Fa-f]+"
    )
    if(_fmod_version_line MATCHES "0x([0-9A-Fa-f][0-9A-Fa-f][0-9A-Fa-f][0-9A-Fa-f])([0-9A-Fa-f][0-9A-Fa-f])([0-9A-Fa-f][0-9A-Fa-f])")
        set(_fmod_minor "${CMAKE_MATCH_2}")
        set(_fmod_patch "${CMAKE_MATCH_3}")
        math(EXPR _fmod_major "0x${CMAKE_MATCH_1}")
        set(FMOD_VERSION "${_fmod_major}.${_fmod_minor}.${_fmod_patch}")
    endif()
endif()

include(FindPackageHandleStandardArgs)

set(_fmod_required_vars
    FMOD_CORE_LIBRARY
    FMOD_STUDIO_LIBRARY
    FMOD_CORE_INCLUDE_DIR
    FMOD_STUDIO_INCLUDE_DIR
)
if(WIN32)
    list(APPEND _fmod_required_vars FMOD_CORE_DLL FMOD_STUDIO_DLL)
endif()

find_package_handle_standard_args(FMOD
    REQUIRED_VARS ${_fmod_required_vars}
    VERSION_VAR FMOD_VERSION
)

# GLOBAL: a game that includes the engine as a subfolder must see the targets, because
# orc_deploy runs in the game's folder.
if(FMOD_FOUND AND NOT TARGET FMOD::Core)
    foreach(_fmod_api IN ITEMS Core Studio)
        string(TOUPPER "${_fmod_api}" _fmod_prefix)
        set(_fmod_prefix "FMOD_${_fmod_prefix}")

        add_library(FMOD::${_fmod_api} SHARED IMPORTED GLOBAL)
        set_target_properties(FMOD::${_fmod_api} PROPERTIES
            INTERFACE_INCLUDE_DIRECTORIES "${${_fmod_prefix}_INCLUDE_DIR}"
        )
        if(WIN32)
            set_target_properties(FMOD::${_fmod_api} PROPERTIES
                IMPORTED_LOCATION "${${_fmod_prefix}_DLL}"
                IMPORTED_IMPLIB "${${_fmod_prefix}_LIBRARY}"
            )
        else()
            # Resolve "libfmod.so" -> "libfmod.so.14.x" and derive the soname "libfmod.so.14",
            # which is the file the dynamic loader actually looks for at runtime.
            file(REAL_PATH "${${_fmod_prefix}_LIBRARY}" _fmod_file)
            cmake_path(GET _fmod_file FILENAME _fmod_file)
            string(REGEX REPLACE "(\\.so\\.[0-9]+).*$" "\\1" _fmod_soname "${_fmod_file}")
            set_target_properties(FMOD::${_fmod_api} PROPERTIES
                IMPORTED_LOCATION "${${_fmod_prefix}_LIBRARY}"
                IMPORTED_SONAME "${_fmod_soname}"
            )
        endif()
    endforeach()

    set_target_properties(FMOD::Studio PROPERTIES INTERFACE_LINK_LIBRARIES FMOD::Core)
endif()

mark_as_advanced(
    FMOD_CORE_INCLUDE_DIR
    FMOD_STUDIO_INCLUDE_DIR
    FMOD_CORE_LIBRARY
    FMOD_STUDIO_LIBRARY
    FMOD_CORE_DLL
    FMOD_STUDIO_DLL
)
