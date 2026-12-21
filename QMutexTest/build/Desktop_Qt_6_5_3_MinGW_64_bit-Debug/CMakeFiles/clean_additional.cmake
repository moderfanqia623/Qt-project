# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\QMutexTest_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\QMutexTest_autogen.dir\\ParseCache.txt"
  "QMutexTest_autogen"
  )
endif()
