#ifndef PROYECTO0_REALSENSE_PIPELINE_H
#define PROYECTO0_REALSENSE_PIPELINE_H

#include <librealsense2/rs.hpp>

rs2::pipeline configure_pipeline(const std::string& serial_number); //init stream color and depth

float get_depth_scale(const rs2::pipeline& pipe);

uint8_t normalize_depth(float depth_value);

uint16_t normalize_depth_color(float depth_value);

#endif //PROYECTO0_REALSENSE_PIPELINE_H
