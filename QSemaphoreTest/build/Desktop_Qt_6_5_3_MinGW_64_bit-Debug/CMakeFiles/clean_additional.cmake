# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\QSemaphoreTest_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\QSemaphoreTest_autogen.dir\\ParseCache.txt"
  "QSemaphoreTest_autogen"
  )
endif()
