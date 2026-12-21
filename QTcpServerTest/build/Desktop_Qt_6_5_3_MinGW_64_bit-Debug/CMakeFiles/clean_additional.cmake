# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\QTcpServerTest_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\QTcpServerTest_autogen.dir\\ParseCache.txt"
  "QTcpServerTest_autogen"
  )
endif()
