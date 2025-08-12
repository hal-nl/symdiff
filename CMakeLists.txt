cmake_minimum_required (VERSION 3.26)

project(SymDiff)

# #################################################################################################
# Global output directories
# #################################################################################################
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/libStatic/ )
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib/ )
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin/ )


# #################################################################################################
# SET C++ VERSION
# #################################################################################################
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++20")
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# #################################################################################################
# ADD MACROS
# #################################################################################################
add_definitions(
  -DLINUX
)

# #############################################################################
# SET C++ FLAGS
# #############################################################################
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-deprecated")


# #############################################################################
# INCLUDE HEADER DIRECTORIES
# #############################################################################
include_directories(
   include
)

# #############################################################################
# DECLARE ALL THE USED SOURCES
# #############################################################################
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

# #############################################################################
# CREATE STATIC / SHARED LIBRARIES
# #############################################################################
add_library( ${PROJECT_NAME}Static STATIC ${SOURCES})
add_library( ${PROJECT_NAME} SHARED ${SOURCES})

# #############################################################################
# LINK LIBRARIES TO TARGET
# #############################################################################
target_link_libraries(${PROJECT_NAME}
  ${GCOV_LIB}
  fmt
)

# #############################################################################
# Test application
# #############################################################################
add_executable(MathSymDiffExec MathSymDiffExec.cpp)
target_link_libraries(MathSymDiffExec
   ${PROJECT_NAME}
)

# #############################################################################
# Add GOOGLE TEST PREFIX
# #############################################################################
set(GPREFIX gtest_)
enable_testing()

# Add GoogleTest from submodule
add_subdirectory(external/googletest)


# #############################################################################
# ENABLE GOOGLE TESTING
# #############################################################################
add_executable (gtest_symdiff
   GTESTS/differentiator_test.cpp
   GTESTS/differentiator_primitives_test.cpp
)

set(TEST_LIB_COMMON
  gtest_main
  ${PROJECT_NAME}Static
)

target_link_libraries (gtest_symdiff
   ${TEST_LIB_COMMON}
   fmt
)

include(GoogleTest)
gtest_discover_tests(gtest_symdiff)

# #################################################################################################
# COPY TARGET TO BIN
# #################################################################################################
include(${CMAKE_CURRENT_SOURCE_DIR}/CustomCommands4Libs.cmake)
CopyLibToBin()