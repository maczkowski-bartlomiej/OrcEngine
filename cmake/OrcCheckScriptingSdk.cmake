# Fails when the build of a game's scripts project did not bring the C# SDK:
#   cmake -DDEPLOY_DIR=<dir> -DPROJECT=<csproj> -P OrcCheckScriptingSdk.cmake

cmake_minimum_required(VERSION 3.25)

# The two files that Scripting.cpp loads at startup.
foreach(file IN ITEMS OrcEngine.Scripting.dll OrcEngine.Scripting.runtimeconfig.json)
    if(NOT EXISTS "${DEPLOY_DIR}/${file}")
        message(FATAL_ERROR
            "The scripts project did not deploy ${file}: ${PROJECT}\n"
            "It must have a ProjectReference to OrcEngine.Scripting.csproj."
        )
    endif()
endforeach()
