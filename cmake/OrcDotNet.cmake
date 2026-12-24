# Finds the .NET CLI and the host pack that belongs to it.
#   DOTNET_EXECUTABLE   the `dotnet` command; set it to use another installation
#   DotNet::Nethost     the nethost library and the hosting headers

find_program(DOTNET_EXECUTABLE
    NAMES dotnet
    HINTS
        "$ENV{DOTNET_ROOT}"
        "$ENV{ProgramFiles}/dotnet"
        "/usr/share/dotnet"
        "$ENV{HOME}/.local/share/JetBrains/Toolbox/apps/rider/lib/ReSharperHost/linux-x64/dotnet"
        "$ENV{HOME}/.local/share/JetBrains/Toolbox/apps/clion/plugins/clion-radler/DotFiles/linux-x64/dotnet"
        "/usr/bin"
        "/usr/local/bin"
)

if(NOT DOTNET_EXECUTABLE)
    message(FATAL_ERROR ".NET CLI executable 'dotnet' not found. Ensure .NET 10 SDK is installed and available in PATH.")
endif()

if(WIN32)
    set(_ORC_DOTNET_RID "win-x64")
else()
    set(_ORC_DOTNET_RID "linux-x64")
endif()

# The packs are next to the real executable: /usr/bin/dotnet is often a symlink.
file(REAL_PATH "${DOTNET_EXECUTABLE}" _ORC_DOTNET_REAL_EXECUTABLE)
cmake_path(GET _ORC_DOTNET_REAL_EXECUTABLE PARENT_PATH _ORC_DOTNET_HOME)
set(_ORC_HOST_PACKS "${_ORC_DOTNET_HOME}/packs/Microsoft.NETCore.App.Host.${_ORC_DOTNET_RID}")

# The C# projects target .NET 10: take the highest 10.x pack, never another major version.
file(GLOB _ORC_HOST_VERSIONS RELATIVE "${_ORC_HOST_PACKS}" "${_ORC_HOST_PACKS}/[0-9]*")
# The natural sort puts 10.0.0-rc.2 above 10.0.0. A "~" sorts after the "-", so releases carry one meanwhile.
list(TRANSFORM _ORC_HOST_VERSIONS REPLACE "^([^-]+)$" "\\1~")
list(SORT _ORC_HOST_VERSIONS COMPARE NATURAL ORDER DESCENDING)
list(TRANSFORM _ORC_HOST_VERSIONS REPLACE "~$" "")
set(_ORC_HOST_VERSIONS_10 ${_ORC_HOST_VERSIONS})
list(FILTER _ORC_HOST_VERSIONS_10 INCLUDE REGEX "^10\\.")

if(NOT _ORC_HOST_VERSIONS_10)
    if(_ORC_HOST_VERSIONS)
        list(JOIN _ORC_HOST_VERSIONS ", " _ORC_HOST_VERSIONS_FOUND)
    else()
        set(_ORC_HOST_VERSIONS_FOUND "none")
    endif()
    message(FATAL_ERROR
        "No .NET 10 host pack found.\n"
        "  Searched: ${_ORC_HOST_PACKS}\n"
        "  Versions found: ${_ORC_HOST_VERSIONS_FOUND}\n"
        "Install the .NET 10 SDK, or set DOTNET_EXECUTABLE to the 'dotnet' of another installation."
    )
endif()

list(GET _ORC_HOST_VERSIONS_10 0 _ORC_HOST_VERSION)
set(_ORC_HOST_NATIVE_DIR "${_ORC_HOST_PACKS}/${_ORC_HOST_VERSION}/runtimes/${_ORC_DOTNET_RID}/native")
message(STATUS "Found .NET host pack: ${_ORC_HOST_NATIVE_DIR}")

# Not cached, so that a newer pack is taken without deleting the build folder. The name
# must differ from the variable that older build folders still have in their cache.
find_library(_ORC_HOST_LIBRARY
    NAMES nethost
    PATHS "${_ORC_HOST_NATIVE_DIR}"
    NO_CACHE
    NO_DEFAULT_PATH
    REQUIRED
)

# GLOBAL: a game that includes the engine as a subfolder must see the target too.
add_library(DotNet::Nethost SHARED IMPORTED GLOBAL)
set_target_properties(DotNet::Nethost PROPERTIES
    INTERFACE_INCLUDE_DIRECTORIES "${_ORC_HOST_NATIVE_DIR}"
)

if(WIN32)
    set(_ORC_HOST_DLL "${_ORC_HOST_NATIVE_DIR}/nethost.dll")
    if(NOT EXISTS "${_ORC_HOST_DLL}")
        message(FATAL_ERROR "The .NET host pack has no nethost.dll: ${_ORC_HOST_DLL}")
    endif()
    set_target_properties(DotNet::Nethost PROPERTIES
        IMPORTED_IMPLIB "${_ORC_HOST_LIBRARY}"
        IMPORTED_LOCATION "${_ORC_HOST_DLL}"
    )
else()
    set_target_properties(DotNet::Nethost PROPERTIES
        IMPORTED_LOCATION "${_ORC_HOST_LIBRARY}"
    )
endif()
