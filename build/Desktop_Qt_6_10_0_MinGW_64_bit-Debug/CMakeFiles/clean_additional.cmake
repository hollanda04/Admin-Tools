# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "AdminTools_autogen"
  "CMakeFiles\\AdminTools_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\AdminTools_autogen.dir\\ParseCache.txt"
  )
endif()
