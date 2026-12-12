# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "")
  file(REMOVE_RECURSE
  "CMakeFiles/redro-shell_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/redro-shell_autogen.dir/ParseCache.txt"
  "CMakeFiles/redro-widget_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/redro-widget_autogen.dir/ParseCache.txt"
  "redro-shell_autogen"
  "redro-widget_autogen"
  )
endif()
