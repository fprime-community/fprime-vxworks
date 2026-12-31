####
# F prime CMakeLists.txt:
#
# SOURCE_FILES: combined list of source and autocoding files
# MOD_DEPS: (optional) module dependencies
#
####
restrict_platforms(vxworks)

register_fprime_module(
  SOURCES
    "${CMAKE_CURRENT_LIST_DIR}/MemUtils.c"
  HEADERS
    "${CMAKE_CURRENT_LIST_DIR}/MemUtils.h"
)
