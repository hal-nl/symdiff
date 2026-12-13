cmake_minimum_required(VERSION 3.26)

project(SymDiff LANGUAGES CXX)

include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/SymdiffCoverage.cmake)

# #################################################################################################
# Global output directories
# #################################################################################################
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/libStatic/)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib/)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin/)

# #################################################################################################
# SET C++ VERSION - pure C++20
# CMake passes the right flag per compiler (MSVC: /std:c++20, GCC: -std=c++20)
# #################################################################################################
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# #################################################################################################
# WARNINGS per compiler (generator expressions keep it portable)
# #################################################################################################
add_compile_options(
   $<$<CXX_COMPILER_ID:MSVC>:/W4>
   $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall>
   $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wextra>
)

# #################################################################################################
# OS detection (replaces the old hardcoded -DLINUX)
# #################################################################################################
if(UNIX AND NOT APPLE)
   add_compile_definitions(HALNL_LINUX)
elseif(WIN32)
   add_compile_definitions(HALNL_WINDOWS)
elseif(APPLE)
   add_compile_definitions(HALNL_MACOS)
endif()

# #################################################################################################
# INCLUDE HEADER DIRECTORIES
# #################################################################################################
include_directories(include)

# #################################################################################################
# fmt dependency (replaces the bare "fmt" link name).
# Uses an installed fmt; if none is installed use FetchContent instead
# (comment block at the bottom of this file).
# #################################################################################################
find_package(fmt 10 CONFIG QUIET)
if(NOT fmt_FOUND)
   message(FATAL_ERROR "fmt not found. Install fmt or use the FetchContent variant noted in this file.")
endif()

# #################################################################################################
# DECLARE ALL THE USED SOURCES (unchanged from original)
# #################################################################################################
set(SOURCES
   src/simplifier.cpp
   src/postcleaner.cpp
   src/symdiff.cpp
   src/lexer.cpp
   src/helper.cpp
   src/node_constant.cpp
   src/node_unary.cpp
   src/node_binary.cpp
   src/node_variable.cpp
   src/rules_derivative.cpp
)

# #################################################################################################
# CREATE STATIC / SHARED LIBRARIES
# SYMDIFF_EXPORTS : shared lib build     -> DLL_PUBLIC == dllexport
# SYMDIFF_STATIC  : static lib + users   -> no import machinery
# #################################################################################################
add_library(${PROJECT_NAME}Static STATIC ${SOURCES})
target_compile_definitions(${PROJECT_NAME}Static PUBLIC SYMDIFF_STATIC)
target_link_libraries(${PROJECT_NAME}Static PUBLIC fmt::fmt)

add_library(${PROJECT_NAME} SHARED ${SOURCES})
target_compile_definitions(${PROJECT_NAME} PRIVATE SYMDIFF_EXPORTS)
target_link_libraries(${PROJECT_NAME} PUBLIC fmt::fmt)

# #################################################################################################
# Test application (consumer of the shared library / SDK)
# #################################################################################################
add_executable(MathSymDiffExec MathSymDiffExec.cpp)
target_link_libraries(MathSymDiffExec PRIVATE ${PROJECT_NAME})

# #################################################################################################
# GOOGLE TEST (vendored submodule, as in the original)
# #################################################################################################
set(GPREFIX gtest_)
enable_testing()

option(SYMDIFF_USE_SYSTEM_GTEST "Use an installed GoogleTest instead of the vendored copy" OFF)
if(SYMDIFF_USE_SYSTEM_GTEST)
   find_package(GTest CONFIG REQUIRED)
   set(SYMDIFF_GTEST_TARGET GTest::gtest_main)
else()
   # Keep the submodule aligned with the parent project on MSVC
   # (shared CRT, no install rules, no override of our flags).
   set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
   set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
   add_subdirectory(external/googletest EXCLUDE_FROM_ALL)
   set(SYMDIFF_GTEST_TARGET gtest_main)
endif()

add_executable(gtest_symdiff
   GTESTS/differentiator_test.cpp
   GTESTS/differentiator_primitives_test.cpp
   GTESTS/coverage_error_paths_test.cpp
   GTESTS/coverage_nodes_test.cpp
   GTESTS/coverage_postcleaner_test.cpp
   GTESTS/coverage_preprocessing_test.cpp
   GTESTS/coverage_power_rules_test.cpp
   GTESTS/coverage_simplifier_test.cpp
   GTESTS/coverage_unary_constant_fold_test.cpp
   GTESTS/coverage_helper_precedence_test.cpp
   GTESTS/coverage_postcleaner_full_test.cpp
   GTESTS/coverage_simplifier_direct_test.cpp
   GTESTS/coverage_branch_edges_test.cpp
)

target_link_libraries(gtest_symdiff
   PRIVATE
   ${SYMDIFF_GTEST_TARGET}
   ${PROJECT_NAME}Static
   fmt::fmt
)

include(GoogleTest)
gtest_discover_tests(gtest_symdiff)

symdiff_add_coverage_target()

# #################################################################################################
# COPY TARGET TO BIN (Linux-only behaviour inside)
# #################################################################################################
include(${CMAKE_CURRENT_SOURCE_DIR}/CustomCommands4Libs.cmake)
CopyLibToBin()
