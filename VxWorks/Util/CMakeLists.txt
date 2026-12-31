# Allow config to be included regardless of platform
restrict_platforms(vxworks)
add_fprime_subdirectory("${CMAKE_CURRENT_LIST_DIR}/TaskUpdater")
add_fprime_subdirectory("${CMAKE_CURRENT_LIST_DIR}/TaskLister")
add_fprime_subdirectory("${CMAKE_CURRENT_LIST_DIR}/MemUtils")
