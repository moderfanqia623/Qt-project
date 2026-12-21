# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\QTextSteamFile1_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\QTextSteamFile1_autogen.dir\\ParseCache.txt"
  "QTextSteamFile1_autogen"
  )
endif()
