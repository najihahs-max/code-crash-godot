cmake_minimum_required(VERSION 3.20)
project(CodeCrash LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

include(FetchContent)
FetchContent_Declare(
    godot-cpp
    GIT_REPOSITORY https://github.com/godotengine/godot-cpp.git
    GIT_TAG 4.5
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(godot-cpp)

add_library(code_crash SHARED
    src/register_types.cpp
    src/code_crash_game.cpp
)

target_include_directories(code_crash PRIVATE src)
target_link_libraries(code_crash PRIVATE godot-cpp)
target_compile_definitions(code_crash PRIVATE CODE_CRASH_BUILD)

set_target_properties(code_crash PROPERTIES
    OUTPUT_NAME "code_crash"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin/windows"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin/windows"
)

foreach(config DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
    set_target_properties(code_crash PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY_${config} "${CMAKE_SOURCE_DIR}/bin/windows/${config}"
        LIBRARY_OUTPUT_DIRECTORY_${config} "${CMAKE_SOURCE_DIR}/bin/windows/${config}"
    )
endforeach()
