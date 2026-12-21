# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\QDirTest_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\QDirTest_autogen.dir\\ParseCache.txt"
  "QDirTest_autogen"
  )
endif()
