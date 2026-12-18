
cmake_minimum_required(VERSION 4.1)

set(CMAKE_CXX_MODULE_STD ON)

set(CMAKE_CXX_STDLIB_MODULES_JSON
    "/opt/homebrew/opt/llvm/lib/c++/libc++.modules.json")

set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD
    f35a9ac6-8463-4d38-8eec-5d6008153e7d)

project("aisd-lab-3")

set(CMAKE_OSX_SYSROOT
    "/Library/Developer/CommandLineTools/SDKs/MacOSX26.5.sdk")

if(CMAKE_CXX_COMPILER_ID STREQUAL "Clang" OR
   CMAKE_CXX_COMPILER_ID STREQUAL "GNU")

    set(CMAKE_CXX_FLAGS
        "${CMAKE_CXX_FLAGS} -Wall -Wconversion -Wextra -Wpedantic")

elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")

    if(CMAKE_CXX_FLAGS MATCHES "/W[0-4]")
        string(REGEX REPLACE
            "/W[0-4]"
            ""
            CMAKE_CXX_FLAGS
            "${CMAKE_CXX_FLAGS}")
    endif()

    set(CMAKE_CXX_FLAGS
        "${CMAKE_CXX_FLAGS} /utf-8 /W4")

endif()

add_executable("${PROJECT_NAME}" main.cpp)

target_compile_features("${PROJECT_NAME}" PUBLIC cxx_std_23)

target_sources("${PROJECT_NAME}"
    PUBLIC
        FILE_SET CXX_MODULES FILES
        node.cppm
        linked_list.cppm
        stats.cppm
        insertion_sort.cppm
        shaker_sort.cppm
        natural_merge_sort.cppm
        experiments.cppm
)
