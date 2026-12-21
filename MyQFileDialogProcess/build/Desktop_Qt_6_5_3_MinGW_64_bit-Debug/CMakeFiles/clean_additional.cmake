# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\MyQFileDialogProcess_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\MyQFileDialogProcess_autogen.dir\\ParseCache.txt"
  "MyQFileDialogProcess_autogen"
  )
endif()
