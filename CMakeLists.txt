cmake_minimum_required(VERSION 3.24)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# GCC/Clang-compatible build — no ARMCC required
# For ARMCC builds, use the original CMakeLists.txt (requires licensed ARM toolchain)

project(RedPepper C CXX ASM)

set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE csourcefiles "Source/*.c")
file(GLOB_RECURSE cxxsourcefiles "Source/*.cpp")

set(sead_sources
    Library/sead/Source/container/seadListImpl.cpp
    Library/sead/Source/container/seadPtrArray.cpp
    Library/sead/Source/heap/seadHeapMgr.cpp
    Library/sead/Source/math/seadMatrix.cpp
    Library/sead/Source/math/seadQuat.cpp
    Library/sead/Source/math/seadVector.cpp
)

add_executable(RedPepper ${csourcefiles} ${cxxsourcefiles} ${sead_sources})

target_include_directories(RedPepper PUBLIC 
    ${CMAKE_SOURCE_DIR}/Include
    ${CMAKE_SOURCE_DIR}/Library/RedPepper-Headers/Include
    ${CMAKE_SOURCE_DIR}/Library/sead/Include
    ${CMAKE_SOURCE_DIR}/Library/nnsdk/Include
)

target_compile_definitions(RedPepper PUBLIC NON_MATCHING=)

target_compile_options(RedPepper PUBLIC 
    $<$<COMPILE_LANGUAGE:CXX>:
        -Wall -Wno-macro-redefined -Wno-unused-parameter
        -fno-rtti -fno-exceptions -fno-strict-aliasing
    >
    $<$<COMPILE_LANGUAGE:C>:
        -Wall -Wno-macro-redefined -Wno-unused-parameter
        -fno-strict-aliasing
    >
)

target_link_options(RedPepper PUBLIC
    -Wl,--allow-multiple-definition
)
