# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\QGraphicViewSceneItem_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\QGraphicViewSceneItem_autogen.dir\\ParseCache.txt"
  "QGraphicViewSceneItem_autogen"
  )
endif()
