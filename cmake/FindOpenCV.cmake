if(NOT DEFINED ENV{OPENCV_ROOT})
    message(FATAL_ERROR "OPENCV_ROOT environment variable not found")
endif()

find_path(OPENCV_INCLUDE_DIR
        NAMES opencv2/opencv.hpp
        HINTS
        $ENV{OPENCV_ROOT}/build/include/opencv4
        $ENV{OPENCV_ROOT}/build/include
        NO_DEFAULT_PATH
)

find_library(OPENCV_LIBRARY
        NAMES opencv_world4120d opencv_world4120
        HINTS $ENV{OPENCV_ROOT}/build/x64/vc16/lib
        NO_DEFAULT_PATH
)

find_file(OPENCV_DLL
        NAMES opencv_world4120d.dll opencv_world4120.dll
        HINTS $ENV{OPENCV_ROOT}/build/x64/vc16/bin
        NO_DEFAULT_PATH
)

include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(OpenCV
        REQUIRED_VARS OPENCV_LIBRARY OPENCV_INCLUDE_DIR OPENCV_DLL
)

if(OPENCV_FOUND)
    set(OPENCV_INCLUDE_DIRS ${OPENCV_INCLUDE_DIR})
    set(OPENCV_LIBRARIES ${OPENCV_LIBRARY})
endif()
