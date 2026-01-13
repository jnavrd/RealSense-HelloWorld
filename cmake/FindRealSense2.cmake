# RealSense finder
# Variable de entorno definida: REALSENSE_ROOT D:\instalaciones\Intel RealSense SDK 2.0

if(NOT DEFINED ENV{REALSENSE_ROOT})
    message(FATAL_ERROR "REALSENSE_ROOT environment variable not found")
endif ()

find_path(REALSENSE2_INCLUDE_DIR
        NAMES librealsense2/rs.hpp
        HINTS $ENV{REALSENSE_ROOT}/include
        NO_DEFAULT_PATH
)
find_library(REALSENSE2_LIBRARY
        NAMES realsense2
        HINTS $ENV{REALSENSE_ROOT}/lib/x64
        NO_DEFAULT_PATH
)
find_file(REALSENSE2_DLL
        NAMES realsense2.dll
        HINTS $ENV{REALSENSE_ROOT}/bin/x64
        NO_DEFAULT_PATH
)

include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(Realsense2
        REQUIRED_VARS REALSENSE2_LIBRARY REALSENSE2_INCLUDE_DIR REALSENSE2_DLL
)

if(REALSENSE2_FOUND)
    set(REALSENSE2_INCLUDE_DIRS ${REALSENSE2_INCLUDE_DIR})
    set(REALSENSE2_LIBRARIES ${REALSENSE2_LIBRARY})
endif()