# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\MyQCustomMessageBox_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\MyQCustomMessageBox_autogen.dir\\ParseCache.txt"
  "MyQCustomMessageBox_autogen"
  )
endif()
