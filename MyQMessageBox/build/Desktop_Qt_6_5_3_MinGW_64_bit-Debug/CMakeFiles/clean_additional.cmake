# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\MyQMessageBox_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\MyQMessageBox_autogen.dir\\ParseCache.txt"
  "MyQMessageBox_autogen"
  )
endif()
