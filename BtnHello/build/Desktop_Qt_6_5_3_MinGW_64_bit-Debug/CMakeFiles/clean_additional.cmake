# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "BtnHello_autogen"
  "CMakeFiles\\BtnHello_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\BtnHello_autogen.dir\\ParseCache.txt"
  )
endif()
