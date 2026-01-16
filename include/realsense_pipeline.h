#ifndef PROYECTO0_REALSENSE_PIPELINE_H
#define PROYECTO0_REALSENSE_PIPELINE_H

#include <librealsense2/rs.hpp>

float get_depth_scale(const rs2::pipeline& pipe);

uint8_t normalize_depth(float depth_value);

rs2::pipeline configure_pipeline(const std::string& serial_number); //init stream color and depth

#endif //PROYECTO0_REALSENSE_PIPELINE_H
