# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\QGetFileInfoTest_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\QGetFileInfoTest_autogen.dir\\ParseCache.txt"
  "QGetFileInfoTest_autogen"
  )
endif()
