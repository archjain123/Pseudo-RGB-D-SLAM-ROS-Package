# Find ORB-SLAM3 library
# Sets ORB_SLAM3_FOUND, ORB_SLAM3_INCLUDE_DIRS, ORB_SLAM3_LIBRARIES

find_path(ORB_SLAM3_INCLUDE_DIR
  NAMES System.h
  PATHS
    ${ORB_SLAM3_ROOT}/include
    ${ORB_SLAM3_ROOT}
    ~/ORB_SLAM3/include
    /usr/local/include/ORB_SLAM3
    /usr/include/ORB_SLAM3
  PATH_SUFFIXES ORB_SLAM3
)

find_library(ORB_SLAM3_LIBRARY
  NAMES ORB_SLAM3 libORB_SLAM3
  PATHS
    ${ORB_SLAM3_ROOT}/lib
    ${ORB_SLAM3_ROOT}/build/lib
    ~/ORB_SLAM3/lib
    ~/ORB_SLAM3/build/lib
    /usr/local/lib
    /usr/lib
)

# Handle the QUIETLY and REQUIRED arguments
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(ORB_SLAM3
  FOUND_VAR ORB_SLAM3_FOUND
  REQUIRED_VARS ORB_SLAM3_INCLUDE_DIR ORB_SLAM3_LIBRARY
)

if(ORB_SLAM3_FOUND)
  set(ORB_SLAM3_LIBRARIES ${ORB_SLAM3_LIBRARY})
  set(ORB_SLAM3_INCLUDE_DIRS ${ORB_SLAM3_INCLUDE_DIR})
  message(STATUS "Found ORB-SLAM3: ${ORB_SLAM3_LIBRARY}")
else()
  message(STATUS "ORB-SLAM3 not found. Fallback to internal SLAMManager will be used.")
endif()

mark_as_advanced(ORB_SLAM3_INCLUDE_DIR ORB_SLAM3_LIBRARY)
