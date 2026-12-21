# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\MyQColorDialog_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\MyQColorDialog_autogen.dir\\ParseCache.txt"
  "MyQColorDialog_autogen"
  )
endif()
