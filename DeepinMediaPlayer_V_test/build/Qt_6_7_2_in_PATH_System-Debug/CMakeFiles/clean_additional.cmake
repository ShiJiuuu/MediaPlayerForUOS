# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles/DeepinMediaPlayer_V_test_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/DeepinMediaPlayer_V_test_autogen.dir/ParseCache.txt"
  "DeepinMediaPlayer_V_test_autogen"
  )
endif()
