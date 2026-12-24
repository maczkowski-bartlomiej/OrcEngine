# Makes one folder equal to another:
#   cmake -DSOURCE=<dir> -DDESTINATION=<dir> -P OrcMirrorDirectory.cmake
#
# `cmake -E copy_directory_if_different` needs CMake 3.26 and deletes nothing.

cmake_minimum_required(VERSION 3.25)

if(NOT IS_DIRECTORY "${SOURCE}")
    message(FATAL_ERROR "SOURCE is not a folder: '${SOURCE}'")
endif()
if("${DESTINATION}" STREQUAL "")
    message(FATAL_ERROR "DESTINATION is empty")
endif()

# Both lists hold paths relative to their folder, so the folders must not end with a slash.
foreach(folder IN ITEMS SOURCE DESTINATION)
    cmake_path(ABSOLUTE_PATH ${folder} NORMALIZE)
    if(NOT ${folder} MATCHES "^([A-Za-z]:)?/$")
        string(REGEX REPLACE "/$" "" ${folder} "${${folder}}")
    endif()
endforeach()

file(GLOB_RECURSE source_paths LIST_DIRECTORIES true RELATIVE "${SOURCE}" "${SOURCE}/*")
file(GLOB_RECURSE deployed_paths LIST_DIRECTORIES true RELATIVE "${DESTINATION}" "${DESTINATION}/*")

# Remove before the copy: on Windows a file renamed only in its case would keep the old name.
# The copy also cannot replace a file with a folder of the same name, or a folder with a file.
foreach(path IN LISTS deployed_paths)
    if(NOT path IN_LIST source_paths
        OR (IS_DIRECTORY "${SOURCE}/${path}" AND NOT IS_DIRECTORY "${DESTINATION}/${path}")
        OR (IS_DIRECTORY "${DESTINATION}/${path}" AND NOT IS_DIRECTORY "${SOURCE}/${path}"))
        file(REMOVE_RECURSE "${DESTINATION}/${path}")
    endif()
endforeach()

file(COPY "${SOURCE}/" DESTINATION "${DESTINATION}")

# file(COPY) skips a changed file whose timestamp differs by less than a second, so compare contents.
foreach(path IN LISTS source_paths)
    if(NOT IS_DIRECTORY "${SOURCE}/${path}")
        file(COPY_FILE "${SOURCE}/${path}" "${DESTINATION}/${path}" ONLY_IF_DIFFERENT)
    endif()
endforeach()
