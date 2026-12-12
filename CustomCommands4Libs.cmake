# #############################################################################
# Custom copy of shared libraries:
# Possible copy hooks are: PRE_BUILD | PRE_LINK | POST_BUILD
# Copies the Linux shared object to the runtime output directory.
# On Windows the DLL lands in ${CMAKE_RUNTIME_OUTPUT_DIRECTORY} already.
# #############################################################################
function(CopyLibToBin)
   if(UNIX AND NOT APPLE)
      add_custom_command(
         TARGET ${PROJECT_NAME} POST_BUILD
         COMMAND ${CMAKE_COMMAND} -E copy
                 ${CMAKE_LIBRARY_OUTPUT_DIRECTORY}/lib${PROJECT_NAME}.so
                 ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
      )
   endif()
endfunction()