# orc_deploy(<target> [SCRIPTS <csproj>] [ASSETS <folder>])
#
# Puts what a game needs at run time next to its executable, on every build of <target>.
# Relative paths start at the folder of the caller.
#
# Always: the FMOD libraries, nethost.dll (Windows), the engine's shaders in shaders/ and the
# C# SDK (OrcEngine.Scripting).
# SCRIPTS: the C# project of the game. It must reference OrcEngine.Scripting.csproj, because the
# SDK is then built only as its project reference; without the reference the build fails.
# ASSETS: a folder that is deployed as assets/, whatever its own name is.
#
# assets/ and shaders/ are made equal to their source: any other file in them is deleted.
#
# Both deploy targets build the SDK in the same obj/ folder, so two deployed targets in one
# build must not run at the same time. Order them with
#     add_dependencies(<second>Deploy <first>Deploy)

# Runs in the scope of the game: use no normal variable of the engine's folder here, only global
# targets and cache variables.
function(orc_deploy target)
    cmake_parse_arguments(PARSE_ARGV 1 arg "" "SCRIPTS;ASSETS" "")
    if(arg_UNPARSED_ARGUMENTS)
        message(FATAL_ERROR "orc_deploy(${target}): unknown argument: ${arg_UNPARSED_ARGUMENTS}")
    endif()
    foreach(keyword IN ITEMS SCRIPTS ASSETS)
        if(keyword IN_LIST ARGN AND "${arg_${keyword}}" STREQUAL "")
            message(FATAL_ERROR "orc_deploy(${target}): ${keyword} has no value")
        endif()
    endforeach()

    cmake_path(GET CMAKE_CURRENT_FUNCTION_LIST_DIR PARENT_PATH engine_dir)
    set(deploy_dir "$<TARGET_FILE_DIR:${target}>")
    set(mirror_script "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/OrcMirrorDirectory.cmake")

    set(remove_old_sdk)
    set(check_sdk)
    if(arg_SCRIPTS)
        set(csharp_project "${arg_SCRIPTS}")
        cmake_path(ABSOLUTE_PATH csharp_project NORMALIZE)
        if(NOT EXISTS "${csharp_project}" OR IS_DIRECTORY "${csharp_project}")
            message(FATAL_ERROR "orc_deploy(${target}): SCRIPTS is not a file: ${csharp_project}")
        endif()
        # An SDK left by an earlier build would hide a missing reference.
        set(remove_old_sdk
            COMMAND "${CMAKE_COMMAND}" -E rm -f
                "${deploy_dir}/OrcEngine.Scripting.dll" "${deploy_dir}/OrcEngine.Scripting.runtimeconfig.json"
        )
        set(check_sdk
            COMMAND "${CMAKE_COMMAND}"
                "-DDEPLOY_DIR=${deploy_dir}" "-DPROJECT=${csharp_project}"
                -P "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/OrcCheckScriptingSdk.cmake"
        )
    else()
        set(csharp_project "${engine_dir}/OrcEngine.Scripting/OrcEngine.Scripting.csproj")
    endif()

    set(mirror_assets)
    if(arg_ASSETS)
        set(assets_dir "${arg_ASSETS}")
        cmake_path(ABSOLUTE_PATH assets_dir NORMALIZE)
        if(NOT IS_DIRECTORY "${assets_dir}")
            message(FATAL_ERROR "orc_deploy(${target}): ASSETS is not a folder: ${assets_dir}")
        endif()
        set(mirror_assets
            COMMAND "${CMAKE_COMMAND}"
                "-DSOURCE=${assets_dir}" "-DDESTINATION=${deploy_dir}/assets" -P "${mirror_script}"
        )
    endif()

    if(WIN32)
        set(fmod_core_name "$<TARGET_FILE_NAME:FMOD::Core>")
        set(fmod_studio_name "$<TARGET_FILE_NAME:FMOD::Studio>")
        set(copy_nethost
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE:DotNet::Nethost>" "${deploy_dir}"
        )
    else()
        # The loader looks for the soname, next to the executable.
        set(fmod_core_name "$<TARGET_SONAME_FILE_NAME:FMOD::Core>")
        set(fmod_studio_name "$<TARGET_SONAME_FILE_NAME:FMOD::Studio>")
        set(copy_nethost)
        set_property(TARGET ${target} APPEND PROPERTY BUILD_RPATH "$ORIGIN")
    endif()

    # A custom target runs on every build. A post-build step runs only when the executable links.
    add_custom_target(${target}Deploy
        # The folder may not exist before the first link.
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${deploy_dir}"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "$<TARGET_FILE:FMOD::Core>" "${deploy_dir}/${fmod_core_name}"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "$<TARGET_FILE:FMOD::Studio>" "${deploy_dir}/${fmod_studio_name}"
        ${copy_nethost}
        COMMAND "${CMAKE_COMMAND}"
            "-DSOURCE=${engine_dir}/OrcEngine/shaders" "-DDESTINATION=${deploy_dir}/shaders" -P "${mirror_script}"
        ${mirror_assets}
        ${remove_old_sdk}
        COMMAND "${DOTNET_EXECUTABLE}" build "${csharp_project}"
            -c "$<IF:$<CONFIG:Debug>,Debug,Release>"
            -o "${deploy_dir}"
        ${check_sdk}
        COMMENT "Deploying the runtime files of ${target}"
        VERBATIM
    )
    add_dependencies(${target} ${target}Deploy)
endfunction()
