# #############################################################################
# Coverage for the SymDiff project (GCC / Clang, Linux).
#
# Instruments line and branch coverage with --coverage (gcov) and generates
# reports with gcovr after the GoogleTest suite runs.
#
# Enable with:
#   cmake -DSYMDIFF_ENABLE_COVERAGE=ON -DCMAKE_BUILD_TYPE=Debug ...
#
# Generate reports:
#   cmake --build <build-dir> --target coverage
#
# Reports are written to the build directory:
#   coverage.txt               Text summary (terminal friendly)
#   coverage.xml               Cobertura XML (CI tools, VS Code extensions)
#   coverage-html/index.html   Detailed HTML with line and branch hits
# #############################################################################

option(SYMDIFF_ENABLE_COVERAGE "Build with line and branch coverage instrumentation" OFF)

# #############################################################################
# Compiler instrumentation.
# --coverage = -fprofile-arcs -ftest-coverage at compile time and
#              -lgcov at link time (libgcov is linked automatically,
#              no manual ${GCOV_LIB} is needed anymore).
# -O0 -g     : keep the machine code close to the source lines.
# #############################################################################
if(SYMDIFF_ENABLE_COVERAGE)
   if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
      add_compile_options(--coverage -g -O0)
      add_link_options(--coverage)
   else()
      message(WARNING
         "Coverage instrumentation is only supported by GCC and Clang; "
         "SYMDIFF_ENABLE_COVERAGE is ignored for ${CMAKE_CXX_COMPILER_ID}. "
         "On MSVC use OpenCppCoverage instead.")
   endif()
endif()

# #############################################################################
# Report target. Runs the full test suite first so the .gcda counters
# reflect the latest state.
# #############################################################################
function(symdiff_add_coverage_target)
   if(NOT SYMDIFF_ENABLE_COVERAGE)
      return()
   endif()

   find_program(GCOVR_EXECUTABLE gcovr)
   if(NOT GCOVR_EXECUTABLE)
      message(FATAL_ERROR "gcovr not found. Install it, e.g.: sudo apt install gcovr")
   endif()

   # Stale .gcda files accumulate counters across runs; start clean.
   # 'find ... -delete' is used deliberately: coverage is Linux only.

   add_custom_target(coverage
      COMMAND ${CMAKE_COMMAND} -E echo "Removing stale coverage counters..."
      COMMAND find ${CMAKE_BINARY_DIR} -name "*.gcda" -type f -delete
      COMMAND ${CMAKE_COMMAND} -E echo "Running test suite..."
      COMMAND ${CMAKE_CTEST_COMMAND} --test-dir ${CMAKE_BINARY_DIR} --output-on-failure
      COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/coverage-html
      COMMAND ${CMAKE_COMMAND} -E echo "Generating coverage reports..."
      COMMAND ${GCOVR_EXECUTABLE}
              --root ${CMAKE_SOURCE_DIR}
              --filter ${CMAKE_SOURCE_DIR}/src
              --filter ${CMAKE_SOURCE_DIR}/include
              --txt-metric branch
              # Remove phantom arms that no input can reach:
              #  - exception-handling branches (allocation failure, throw paths)
              #  - unreachable branches outside any responsible line
              --exclude-throw-branches
              --exclude-unreachable-branches
              --print-summary
              --txt ${CMAKE_BINARY_DIR}/coverage.txt
              --xml ${CMAKE_BINARY_DIR}/coverage.xml
              --html-details ${CMAKE_BINARY_DIR}/coverage-html/index.html
      WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
      COMMENT "Running tests and generating line/branch coverage reports"
      VERBATIM
   )
endfunction()