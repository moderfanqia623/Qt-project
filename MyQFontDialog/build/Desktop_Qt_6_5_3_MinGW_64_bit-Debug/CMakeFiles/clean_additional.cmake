# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\MyQFontDialog_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\MyQFontDialog_autogen.dir\\ParseCache.txt"
  "MyQFontDialog_autogen"
  )
endif()
